/* Structures shared by the kernel program and by the service. Plain C. */
#ifndef NETGUARD_BPF_SHARED_H
#define NETGUARD_BPF_SHARED_H

#include <linux/types.h>

#define NETGUARD_MAX_RULES 64
#define NETGUARD_SAMPLE 192

enum netguard_action { NETGUARD_ALLOW = 0, NETGUARD_BLOCK = 1 };

/* Addresses are always 16 bytes. IPv4 uses the first four. */
struct netguard_rule
{
    __u8 source[16];
    __u8 source_mask[16];
    __u8 destination[16];
    __u8 destination_mask[16];
    __u16 source_low, source_high;
    __u16 destination_low, destination_high;
    __u32 uid;
    __u32 interface;
    __u8 has_uid;
    __u8 egress;
    __u8 family;   /* 0, 4 or 6 */
    __u8 protocol; /* 0 for any */
    __u8 action;
    __u8 padding[3];
};

struct netguard_config
{
    __u32 count;
    __u32 bank; /* Half of the array that is active: a change is atomic. */
    __u8 audit;
    __u8 default_in;
    __u8 default_out;
    __u8 allow_ping;
    __u8 allow_discovery;
    __u8 padding[3];
};

struct netguard_flow
{
    __u8 local[16];
    __u8 remote[16];
    __u16 local_port, remote_port;
    __u8 protocol;
    __u8 padding[3];
};

struct netguard_event
{
    __u32 length;
    __u32 captured;
    __u32 interface;
    __u32 uid;
    __u8 egress;
    __u8 audit;
    __u8 padding[2];
    __u8 data[NETGUARD_SAMPLE];
};

#endif
