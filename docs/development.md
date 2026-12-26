# Development

## Build

```bash
scripts/install.sh --deps-only      # Packages
make                                # Build in build/
make test                           # Every test that needs no privilege
make help                           # Other targets
```

A compiler with `std::expected` is needed (GCC 12 or later). `make sanitize` uses AddressSanitizer and UBSan, and `make coverage` measures the
coverage. On another distribution, `tests/docker/development.Dockerfile` creates an environment with every dependency.

## Tests

| Level | Command | What it proves |
|---|---|---|
| Unit | `make test` | Packets, detectors, rules of each engine, service with simulated surroundings |
| Interface | `make test` | Pages, dialogs, 12 languages, narrow windows |
| Scripts | `make test` | Detection of the system, packages, journal, update of the vulnerabilities |
| Containers | `make container IMAGE=fedora:latest` | Installation, use, removal without any trace |
| Laboratory | `make network` | Real packets and attacks against each engine |

### Attack laboratory

`tests/network/run.sh` starts containers **without any network**. Inside, `lab.py` creates two network namespaces connected by a virtual cable: the
target, with the service, and an attacker that uses [Scapy](https://scapy.net/). No packet can reach another computer.

```bash
make network                                                  # Everything on Debian
tests/network/run.sh netguard-dev:debian attacks nftables     # A part
```

| Test | Content |
|---|---|
| `attacks` | Legitimate traffic, which must raise no alarm. Then attacks of layers 2 to 7, automatic blocking, and port knocking with a wrong, a correct and a repeated packet |
| One engine | TCP, UDP, ICMP, IPv4 and IPv6 in both directions; whitelist, blacklist, networks, ranges, audit, undo without confirmation, rules of another tool that stay intact |

The laboratory sends only what a detector recognizes, never a working exploit. It prints the signatures that are only covered by the unit tests.

> [!WARNING]
> Never run `lab.py` directly on a computer: it changes the firewall.

## Add something

- **A signature**: add it to `data/catalog/attacks.json` with its reference, run `tools/detections.py`, then add a positive and a negative test.
- **A detector**: a function of `src/sensor/Detectors.cpp` with its entry in the catalog. Count per source, use a threshold, and bound the memory.
- **An engine**: implement `IFirewallBackend`, register it in `FirewallCatalog`, and run every test of the laboratory with it.
- **A request**: `src/core/Requests.cpp`, with the smallest sufficient permission, then `docs/dbus-api.md`.
- **A control or a correction**: `src/core/HostAudit.cpp`, then its text in `src/gui/Texts.cpp`. A test fails when a text is missing.
- **A text**: write it in English with `tr()`, run `tools/translations.py update`, translate the new entries with Qt Linguist or
  `tools/translations.py import`, then `tools/translations.py check`.
- **A language**: add its code in `src/gui/Languages.cpp` and in `tools/translations.py`.

## Rules

US English in the code and in the documents. No warning. `Result<T>` for an operation that can fail. A comment explains a reason, not a
syntax. `clang-format` defines the layout. No command line is built from a text of the user or of the network.
