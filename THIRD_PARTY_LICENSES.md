# Dependencies and licenses

NetworkGuard Manager is published under the MIT license. It contains no source code of the projects below. The libraries are linked
dynamically from the packages of the distribution, and the programs are started as separate processes.

## Libraries

| Name | Use | License |
|---|---|---|
| Qt 6 (Core, DBus, Gui, Widgets, Network, Svg) | Service and interface | LGPL-3.0 |
| SQLite | Rules, flows and history | Public domain |
| libbpf | Loads the eBPF engine | LGPL-2.1 or BSD-2-Clause |
| GNU C++ library | Runtime | GPL-3.0 with the runtime exception |

## Programs

| Name | Use | License | Required |
|---|---|---|---|
| polkit | Authorizations | LGPL-2.0-or-later | Yes |
| nftables | Engine, and tracking of the connections | GPL-2.0 | Yes |
| iproute2 | Isolated network of the port measure | GPL-2.0-or-later | Yes |
| Python 3 | Update of the vulnerabilities | PSF-2.0 | Recommended |
| iptables | Engine | GPL-2.0 | When chosen |
| UFW | Engine | GPL-3.0 | When chosen |
| firewalld | Engine | GPL-2.0-or-later | When chosen |
| clang | Compiles the eBPF engine | Apache-2.0 with LLVM exceptions | When chosen |
| OpenSSH server | Notice before and after the login | BSD | Optional |

## Data

Nothing is included in the program. The service downloads:

| Source | Content | Terms |
|---|---|---|
| CISA | Known Exploited Vulnerabilities | [CC0](https://www.cisa.gov/known-exploited-vulnerabilities-catalog) |
| FIRST | EPSS probabilities | [EPSS](https://www.first.org/epss/) |
| OSV | Vulnerabilities of the packages | [Depends on each source](https://google.github.io/osv.dev/data/) |

## Development only

GoogleTest and GoogleMock (BSD-3-Clause), Scapy (GPL-2.0) and Docker are not distributed with the program.
