# Architecture

## Goals and threat model

The program must stay reliable while somebody attacks the computer, and must never become the weakness.

| Threat | Answer |
|---|---|
| A forged packet exploits an error of the decoder | The sensor is a separate process without privileges, confined by seccomp, with checked reads |
| A flood fills the memory, the disk or the screen | Bounded tables, grouped messages, counters for the excess, limits in the database, one window every 20 seconds |
| A local program disables the protection | Every request is authorized by polkit. Disabling the firewall always needs the password |
| A name from the network becomes a command | No shell anywhere. Programs start with a list of arguments, rules are normalized before any engine sees them |
| A mistake closes a remote server | Activation with confirmation, automatic undo, SSH proposed among the services to keep |
| A forged address makes the program block the router | Automatic blocking only after a completed connection, never for the router and the name servers |
| Somebody repeats an observed knock | Signed packets have a time and are accepted once. A sequence can be repeated: the interface says so |
| The rules of another tool are lost | Own tables, chains and policies. The removal only deletes those |

An attacker who already is root on the computer can stop everything. This is outside of the model.

## Processes

```mermaid
flowchart LR
    subgraph user[Session of the user]
        GUI[networkguard-manager<br>window and tray]
        CLI[networkguard-manager-cli]
    end
    subgraph root[root, confined by systemd]
        D[networkguard-managerd<br>decisions, rules, history]
    end
    subgraph low[account networkguard, seccomp]
        S[networkguard-sensor<br>decodes and detects]
        U[update-vulnerabilities.py]
    end
    K[(Linux kernel)]
    GUI & CLI -- D-Bus and polkit --> D
    D -- settings --> S
    S -- JSON lines --> D
    D --> U
    K -- AF_PACKET, NFLOG, conntrack, ring buffer --> S
    D -- nft, iptables, ufw, firewall-cmd, bpf --> K
```

| Process | Rights | Role |
|---|---|---|
| Interface and command line | Those of the user | Display, questions. They never touch the firewall |
| Service | root with a reduced list of capabilities | The only one that changes the system |
| Sensor | Opens its sources, then changes its account, forbids new privileges and installs a seccomp filter | Reads hostile data. It can only write messages |
| Update | Account `networkguard` | The only one that contacts Internet services |

The detection, the decision and the enforcement are separate: a wrong detection cannot change a rule by itself, except with the optional
automatic blocking.

## A blocked flow

```mermaid
sequenceDiagram
    participant K as Kernel
    participant S as Sensor
    participant D as Service
    participant G as Interface
    actor A as User
    K->>S: refused packet (NFLOG or ring buffer)
    S->>S: decode the layers, group for 500 ms
    S->>D: blocked {addresses, layers, content}
    D->>D: program, name, system, risk
    D-->>G: Changed("flow", id)
    G->>D: flow {id}
    G->>A: question with the reasons
    A->>G: OK, I accept it
    G->>D: decide {id, allow, scope}
    D->>D: polkit, normalization, rule
    D->>K: apply every rule in one operation
    D-->>G: result
```

The packet that caused the question is already refused. The programs usually try again, and the next attempt passes. A firewall that keeps the packet while the
user thinks would let an attacker fill the queue.

## Activation of the firewall

```mermaid
stateDiagram-v2
    [*] --> Off
    Off --> Waiting: enableFirewall
    Waiting --> Active: confirmFirewall within 60 s
    Waiting --> Off: no answer, or the service stops
    Active --> Off: disableFirewall (password)
    Active --> Active: rule, setting or engine changed
```

The firewall stays active when the service stops or restarts. With another engine, the new rules are applied before the old ones are deleted.

## Engines

`IFirewallBackend` hides the engines (strategy). `FirewallCatalog` lists them, recommends one and installs a missing package. All of them receive
the same `RuleSet`, already normalized.

| Engine | How it applies the rules | How it reports a refusal |
|---|---|---|
| nftables | Table `inet networkguard`, replaced in one transaction | NFLOG, group 24 |
| iptables | Chains `NETGUARD-IN` and `NETGUARD-OUT`, loaded by `iptables-restore` | NFLOG, group 24 |
| UFW | Commands of `ufw`, with a comment that identifies them | Kernel log |
| firewalld | Two policies | NFLOG, group 24 |
| eBPF | Programs of the root control group, with their maps | Ring buffer |

The order is always the same: established connections, blacklist, whitelist, necessary protocols (ICMPv6, DHCP), then the default action. A small
table `networkguard_monitor` keeps the connection tracking of the kernel active for the access log, even without a firewall.

## Sensor

`Packet.cpp` decodes Ethernet, ARP, IPv4, IPv6, TCP, UDP, ICMP and the visible part of HTTP, TLS, QUIC, DNS, DHCP, SSH and others. Each read is
checked against the length. `Detectors.cpp` contains detectors with a state for each source, in tables of limited size, and `SignatureCatalog`
searches the content of the beginning of the connections. The thresholds are in one structure. [The complete list](detections.md) is generated from the catalog.

The system of the remote computer comes from the initial TTL, the window and the options of its TCP packets. It has a confidence, because these values can be
changed.

## Ports seen from outside

The service creates a network namespace and a virtual cable, and connects to each listening port through the interface of the computer. The
packets pass the real input rules, as those of a neighbor. The namespace disappears afterwards. UDP does not acknowledge anything: a silent port is shown as filtered.

## Classes

| Class | Pattern | Role |
|---|---|---|
| `ManagerService` | Facade | Every operation of the domain, on one thread |
| `IFirewallBackend` | Strategy | One filtering engine |
| `IProcessRunner`, `ISensorLink`, `IExposureProbe`, `IProcessTable` | Dependency injection | Surroundings that the tests replace |
| `RequestDispatcher` | Command | One entry for each request, with its permission |
| `Store` | Repository | SQLite, prepared statements only |
| `ManagerClient`, `DbusClient` | Proxy | Service seen from the interface |
| `AppContext` | Observer | State shared by the pages |
| `Result<T>` | `std::expected` | Errors without exceptions |

## Data

| Place | Content |
|---|---|
| `/var/lib/networkguard-manager/manager.db` | Rules, settings, flows, attacks, accesses, events. Readable by root only |
| `/var/lib/networkguard-manager-feeds/vulnerabilities.json` | Last update |
| `/var/log/networkguard-manager/access.log` | Access log in text, five files of 10 MB |
| `/etc/networkguard-manager/issue.net`, sshd drop-in, `/etc/motd.d` | SSH notice, only while the service runs |
| `/usr/local/share/networkguard-manager` | Catalog, eBPF programs, update script |

The history keeps at most 5,000 blocked flows, 20,000 attacks and 1,000,000 accesses, and nothing older than the chosen duration. The content of a
packet is only kept for a blocked flow or an attack, and only its beginning.

## Vulnerabilities

The update reads the packages that contain a network program, and the running kernel. On Debian, Ubuntu, Mint, Rocky and Alma it asks OSV, elsewhere the
package manager. It then adds the CISA list of attacks in progress and the EPSS probability. The order is: used by attackers, correctable,
listening on a port, severity. Only the correctable ones are counted as something to do.

## Limits

- The content of encrypted connections, and an attack that is not in the catalog, are not seen.
- The sensor reads the beginning of a packet (2,048 bytes) and does not reassemble the TCP stream. A signature cut between two packets can escape.
- At a very high speed the kernel drops packets for the sensor. The number is displayed. The firewall itself is not concerned.
- The computer sees the packets only after they used its connection: it cannot stop a distributed flood.
- The program that owns a very short connection may already have ended when the service looks for it.
- Raw `AF_PACKET` programs of an administrator receive packets before any firewall.
- The rules are loaded when the service starts, before the network. A failure of the engine at this moment leaves the computer without these rules: it is
  recorded as a critical event and displayed.
- The rules of the eBPF engine disappear with a power cut, as those of nftables, and return with the service.
- The details of a few technical errors come from the system and stay in English.
