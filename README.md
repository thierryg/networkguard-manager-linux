# NetworkGuard Manager

NetworkGuard Manager shows and controls what enters and leaves a Linux computer. It lists the ports that others can reach, asks what to do with a blocked flow, recognizes network attacks, follows the vulnerabilities of your packages and hardens the system. It is written in C++23 with Qt 6, and drives **nftables, iptables, UFW, firewalld or eBPF**.

![Dashboard](docs/images/dashboard.png)

## What it does

- **Ports seen from outside**: every listening program, tested through the firewall from an isolated network of the computer.
- **Firewall you can try safely**: an activation that nobody confirms within 60 seconds is undone, so a remote server stays reachable.
- **Decision about blocked flows**: *OK, I accept it*, *Refuse and block*, or *More information*. The window gives the protocol (TCP, UDP, QUIC…), IPv4 or IPv6, the source with its name and probable system, the program, the OSI layer, and the decoded content of the packet.
- **Whitelist and blacklist**: by address, network, port, protocol, interface or local account, permanent or temporary.
- **Five filtering engines**: the best one for your distribution is proposed, and a missing one is installed when you choose it.
- **Access log**: who connected, in both directions, accepted or blocked, with search and export.
- **Attack detection**: 84 detectors from layer 2 to layer 7, such as ping of death, SYN flood, ARP spoofing, port scans, Log4Shell or EternalBlue. [Complete list](docs/detections.md).
- **Vulnerabilities**: CVEs of the installed packages that use the network, sorted by real risk (CISA KEV and EPSS), updated as often as you want.
- **Port knocking**: a secret sequence, or one signed packet, opens a port for its sender or starts your program.
- **Hardening**: 22 controls of the network, SSH and USB, with corrections that can be undone.
- **SSH notice**: tells people before and after the login that the computer is monitored and protected in real time.
- **Twelve languages**: English, French, German, Dutch, Spanish, Italian, Portuguese, Indonesian, Traditional Chinese, Japanese, Russian and Korean.

> [!IMPORTANT]
> A firewall on the computer cannot read encrypted traffic, stop a flood that already fills your connection, or replace updates. See [the limits](#limits).

## Install

```bash
git clone https://github.com/thierryg/networkguard-manager-linux.git
cd networkguard-manager-linux
scripts/install.sh
```

Run the script as a regular user: it calls `sudo` when needed. It detects the distribution and the desktop, installs the dependencies after your confirmation, builds the program and starts the service. It then asks about the firewall, the SSH notice and the tray icon. **The firewall stays off until you activate it.**

| Family | Distributions | Proposed engine |
|---|---|---|
| Debian | Debian 12+ | nftables |
| Ubuntu | Ubuntu 22.04+, Linux Mint 21+ | UFW |
| Fedora | Fedora, RHEL, Rocky Linux, AlmaLinux 9+ | firewalld |
| Gentoo | OpenRC or systemd | nftables |

An engine that already filters is always preferred. When the usual one is not installed, nftables is proposed.

[docs/installation.md](docs/installation.md) gives the options, the packages, what was tested, and the solutions to common problems.

To undo everything that the installation did:

```bash
/usr/local/share/networkguard-manager-linux/uninstall.sh
```

## Use

Open *Rules* and activate the firewall. Keep the services that others need, check that your connections still work, then confirm. The icon in the tray stays active and asks about each new blocked flow.

| | |
|---|---|
| ![Blocked flow](docs/images/decision-outgoing.png) | ![Introspection](docs/images/introspection.png) |
| **Blocked flow.** The reasons of the risk come first. | **More information.** Each layer, then the bytes. |
| ![Ports](docs/images/ports.png) | ![Access log](docs/images/access-log.png) |
| **Ports.** What the firewall says, and what was measured. | **Access log.** Both directions, accepted or blocked. |
| ![Threats](docs/images/threats.png) | ![Vulnerabilities](docs/images/vulnerabilities.png) |
| **Attacks.** Explanation, CVE, layer, and whether the address is real. | **Vulnerabilities.** Those that attackers use come first. |
| ![Engines](docs/images/engines.png) | ![Computer](docs/images/computer.png) |
| **Engines.** Changed without any unprotected moment. | **Computer.** Network and USB, with corrections. |
| ![Port knocking](docs/images/knock-edit.png) | ![Activation](docs/images/activation.png) |
| **Port knocking.** A port to open, a program to start, or both. | **Activation.** Undone without your confirmation. |

<details>
<summary>More images</summary>

| | |
|---|---|
| ![Dark theme](docs/images/dashboard-dark.png) | ![Traffic](docs/images/traffic.png) |
| ![Rules](docs/images/rules.png) | ![Connections](docs/images/connections.png) |
| ![History](docs/images/history.png) | ![Settings](docs/images/settings.png) |
| ![French](docs/images/dashboard-fr.png) | ![Japanese](docs/images/dashboard-ja.png) |
| ![About](docs/images/about.png) | ![Narrow window](docs/images/dashboard-narrow.png) |

</details>

The images come from the real program with simulated data (`make screenshots`). Their addresses are reserved for documentation.

### Command line

```bash
networkguard-manager-cli status
networkguard-manager-cli ports --probe                  # Ports measured from outside
networkguard-manager-cli firewall on --keep tcp:22      # Then: firewall confirm
networkguard-manager-cli blocked                        # Refused flows, with their number
networkguard-manager-cli inspect 12                     # Everything about one of them
networkguard-manager-cli allow 12 --minutes 60
networkguard-manager-cli rule add block in any --from 203.0.113.0/24
networkguard-manager-cli engine iptables                # Installed when it is missing
networkguard-manager-cli log --search 192.0.2.33
networkguard-manager-cli knock server.example tcp:41207,udp:18833,tcp:52910
networkguard-manager-cli check                          # Exit code 3 when something needs attention
```

`--help` lists the other commands and `--json` prints data for scripts. Exit codes: 0 success, 1 failure, 2 invalid command, 3 something needs attention.

## Limits

- **Encrypted traffic** (HTTPS, SSH, QUIC) is recognized but not read. An attack inside it is invisible.
- **Known attacks only**: a signature recognizes a published technique. A new or modified one can escape, and an attack attempt does not mean that it succeeded.
- **Floods**: the computer can refuse the packets, but not empty a saturated connection. Only your provider or router can.
- **"From outside" means outside of this computer**, not the Internet: your router may block more. For a real external view, run `networkguard-manager-cli probe HOST --port 1-1000` from another computer.
- **The system of a remote computer** is guessed from its packets, with a degree of confidence. A router or a VPN can change them.
- **Forged addresses**: the automatic blocking only concerns a source that completed a connection, and is off by default.
- **USB**: the controls only evaluate and harden. To authorize each device, use [USBGuard Manager](https://github.com/thierryg/usbguard-manager-linux).
- **The engines are not equal.** UFW has no audit mode and cannot filter by account, firewalld neither by interface nor by account, and eBPF accepts 64 rules in each direction and also filters containers.
- **Privacy**: on Debian, Ubuntu, Mint, Rocky and Alma, the names and versions of the network packages are sent to osv.dev. One setting disables it.

## Documentation

| Document | Content |
|---|---|
| [Installation](docs/installation.md) | Packages, options, tested systems, problems |
| [Architecture](docs/architecture.md) | Threat model, processes, classes, sequences, data |
| [Detections](docs/detections.md) | Every attack that is recognized, with its CVE |
| [Development](docs/development.md) | Build, tests, attack laboratory, translations |
| [D-Bus interface](docs/dbus-api.md) | Requests, permissions, signals |
| [Security policy](SECURITY.md) | How to report a vulnerability |
| [Dependencies](THIRD_PARTY_LICENSES.md) | Libraries, programs and licenses |

## License

[MIT](LICENSE). nftables, iptables, UFW, firewalld and libbpf are independent projects with their own licenses.
