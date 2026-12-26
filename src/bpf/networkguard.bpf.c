// SPDX-License-Identifier: MIT OR GPL-2.0-only
// Filter attached to the root control group. It sees the packets of the local
// sockets, on every interface, but not the traffic that is only routed.
#include <linux/bpf.h>
#include <linux/in.h>
#include <bpf/bpf_endian.h>
#include <bpf/bpf_helpers.h>

#include "shared.h"

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 2 * NETGUARD_MAX_RULES);
    __type(key, __u32);
    __type(value, struct netguard_rule);
} rules SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 1);
    __type(key, __u32);
    __type(value, struct netguard_config);
} config SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_LRU_HASH);
    __uint(max_entries, 65536);
    __type(key, struct netguard_flow);
    __type(value, __u64);
} flows SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_RINGBUF);
    __uint(max_entries, 1 << 19);
} events SEC(".maps");

struct packet {
    __u8 source[16];
    __u8 destination[16];
    __u16 source_port, destination_port;
    __u8 family;
    __u8 protocol;
    __u8 flags; /* TCP flags, or type of ICMP. */
};

#define ICMPV6 58

static __always_inline int parse(struct __sk_buff *skb, struct packet *p)
{
    __u8 head[40];
    __u32 offset;

    if (skb->protocol == bpf_htons(0x0800)) {
        if (bpf_skb_load_bytes(skb, 0, head, 20) < 0)
            return -1;
        p->family = 4;
        p->protocol = head[9];
        __builtin_memcpy(p->source, head + 12, 4);
        __builtin_memcpy(p->destination, head + 16, 4);
        offset = (head[0] & 0x0f) * 4;
    } else if (skb->protocol == bpf_htons(0x86dd)) {
        if (bpf_skb_load_bytes(skb, 0, head, 40) < 0)
            return -1;
        p->family = 6;
        p->protocol = head[6];
        __builtin_memcpy(p->source, head + 8, 16);
        __builtin_memcpy(p->destination, head + 24, 16);
        offset = 40;
    } else {
        return -1;
    }
    if (p->protocol == IPPROTO_TCP || p->protocol == IPPROTO_UDP || p->protocol == IPPROTO_SCTP) {
        __be16 ports[2];
        if (bpf_skb_load_bytes(skb, offset, ports, 4) < 0)
            return -1;
        p->source_port = bpf_ntohs(ports[0]);
        p->destination_port = bpf_ntohs(ports[1]);
        if (p->protocol == IPPROTO_TCP)
            bpf_skb_load_bytes(skb, offset + 13, &p->flags, 1);
    } else if (p->protocol == IPPROTO_ICMP || p->protocol == ICMPV6) {
        bpf_skb_load_bytes(skb, offset, &p->flags, 1);
    }
    return 0;
}

static __always_inline int same(const __u8 *address, const __u8 *wanted, const __u8 *mask)
{
    const __u32 *a = (const __u32 *)address, *w = (const __u32 *)wanted, *m = (const __u32 *)mask;
    return !(((a[0] & m[0]) ^ w[0]) | ((a[1] & m[1]) ^ w[1]) | ((a[2] & m[2]) ^ w[2]) | ((a[3] & m[3]) ^ w[3]));
}

/* Returns the action of the first rule that matches, or -1. The service writes the
 * blacklist before the whitelist. */
static __always_inline int search(struct __sk_buff *skb, const struct packet *p, const struct netguard_config *c, int egress)
{
    for (__u32 i = 0; i < NETGUARD_MAX_RULES; i++) {
        __u32 key = (c->bank & 1) * NETGUARD_MAX_RULES + i;
        const struct netguard_rule *r;

        if (i >= c->count)
            break;
        r = bpf_map_lookup_elem(&rules, &key);
        if (!r)
            break;
        if (r->egress != egress || (r->family && r->family != p->family) || (r->protocol && r->protocol != p->protocol))
            continue;
        if (r->interface && r->interface != skb->ifindex)
            continue;
        if (r->has_uid && r->uid != bpf_get_socket_uid(skb))
            continue;
        if (p->source_port < r->source_low || p->source_port > r->source_high ||
            p->destination_port < r->destination_low || p->destination_port > r->destination_high)
            continue;
        if (same(p->source, r->source, r->source_mask) && same(p->destination, r->destination, r->destination_mask))
            return r->action;
    }
    return -1;
}

static __always_inline void report(struct __sk_buff *skb, const struct netguard_config *c, int egress)
{
    struct netguard_event *event = bpf_ringbuf_reserve(&events, sizeof(*event), 0);
    __u32 size = skb->len;

    if (!event)
        return;
    __builtin_memset(event, 0, sizeof(*event));
    event->length = skb->len;
    event->interface = skb->ifindex;
    event->uid = egress ? bpf_get_socket_uid(skb) : (__u32)-1;
    event->egress = egress;
    event->audit = c->audit;
    if (size > NETGUARD_SAMPLE)
        size = NETGUARD_SAMPLE;
    if (size > 0 && bpf_skb_load_bytes(skb, 0, event->data, size) == 0)
        event->captured = size;
    bpf_ringbuf_submit(event, 0);
}

static __always_inline int filter(struct __sk_buff *skb, int egress)
{
    struct packet p = {};
    struct netguard_flow flow = {};
    const struct netguard_config *c;
    __u32 zero = 0;
    __u64 now = 1;
    int verdict;

    c = bpf_map_lookup_elem(&config, &zero);
    if (!c || skb->ifindex == 1 || parse(skb, &p) < 0)
        return 1; /* The loopback interface always has the number 1. */

    verdict = search(skb, &p, c, egress);
    if (verdict == NETGUARD_BLOCK)
        goto refuse;

    flow.protocol = p.protocol;
    __builtin_memcpy(flow.local, egress ? p.source : p.destination, 16);
    __builtin_memcpy(flow.remote, egress ? p.destination : p.source, 16);
    flow.local_port = egress ? p.source_port : p.destination_port;
    flow.remote_port = egress ? p.destination_port : p.source_port;

    if (verdict == NETGUARD_ALLOW)
        goto accept;
    /* Everything except the first packet of a TCP connection belongs to an existing one. */
    if (p.protocol == IPPROTO_TCP && (p.flags & 0x12) != 0x02)
        return 1;
    if (bpf_map_lookup_elem(&flows, &flow))
        return 1;
    if (p.protocol == ICMPV6 && p.flags != 128)
        return 1; /* Neighbor discovery and errors. */
    if (p.protocol == IPPROTO_ICMP && p.flags != 8)
        return 1;
    if (c->allow_ping && (p.protocol == IPPROTO_ICMP || p.protocol == ICMPV6))
        goto accept;
    if (p.protocol == IPPROTO_UDP) {
        if (p.destination_port == 67 || p.destination_port == 68 || p.destination_port == 546 || p.destination_port == 547)
            goto accept;
        if (c->allow_discovery && (p.destination_port == 5353 || p.destination_port == 1900))
            goto accept;
    }
    if ((egress ? c->default_out : c->default_in) == NETGUARD_BLOCK)
        goto refuse;
accept:
    bpf_map_update_elem(&flows, &flow, &now, BPF_ANY);
    return 1;
refuse:
    report(skb, c, egress);
    return c->audit ? 1 : 0;
}

SEC("cgroup_skb/ingress")
int netguard_in(struct __sk_buff *skb)
{
    return filter(skb, 0);
}

SEC("cgroup_skb/egress")
int netguard_out(struct __sk_buff *skb)
{
    return filter(skb, 1);
}

char LICENSE[] SEC("license") = "Dual MIT/GPL";
