# Installation

## What the installer does

`scripts/install.sh` runs as a regular user and calls `sudo` when needed. Its steps:

1. Detect the distribution, the desktop, the service manager, the compiler, CMake and Qt.
2. Ask whether to build the eBPF engine, then install the missing packages after your confirmation.
3. Build in a temporary directory, then copy the programs in `/usr/local`.
4. Create the account `networkguard`, which reads the packets and owns nothing.
5. Enable and start the service. It observes at once, but blocks nothing.
6. Ask whether to announce the monitoring to the SSH users.
7. Ask whether to activate the firewall. SSH stays open when its server is installed. The activation is undone when you do not
   confirm that your connection still works.
8. Ask whether to show the tray icon now, and whether to show it at each login.

Every action is written in `/var/lib/networkguard-manager-install/journal`, which the removal reads.

| Option | Effect |
|---|---|
| `--detect` | Show the detected system, then exit |
| `--dry-run` | Show the commands without running them |
| `--prefix DIR` | Install in another directory than `/usr/local` |
| `--no-deps` | Do not install any package |
| `--deps-only` | Only install the packages, to develop the program |
| `--ebpf yes\|no`, `--firewall yes\|no`, `--ssh-notice yes\|no`, `--tray yes\|no`, `--autostart yes\|no` | Answer the questions in advance |
| `--with-tests` | Build and run the tests before installing |
| `--yes` | Accept the default answers. The firewall stays off |

## Filtering engines

| Engine | Package | Audit mode | Rules by interface | Rules by account | Notes |
|---|---|---|---|---|---|
| nftables | `nftables` | Yes | Yes | Yes | One atomic change, in its own table |
| iptables | `iptables` | Yes | Yes | Yes | Own chains, called from `INPUT` and `OUTPUT` |
| UFW | `ufw` | No | Yes | No | Existing rules are kept |
| firewalld | `firewalld` | Yes | No | No | One policy for each direction. Existing zones are kept |
| eBPF | Built with clang and libbpf | Yes | Yes | Yes | Attached to the root control group |

A missing package is installed when you choose its engine. The new engine applies the rules before the previous one
stops. The eBPF engine cannot be added later without a new installation. It accepts 64 rules in each direction, blocks without sending an answer,
and also filters containers.

When UFW or firewalld already filters, its rules continue to apply. A flow then has to be accepted by both.

## Notes for each family

**Debian, Ubuntu, Linux Mint.** Ubuntu 22.04 and Mint 21 receive `g++-12`. On GNOME the tray icon needs the AppIndicator extension, which
Ubuntu already has.

**Fedora.** Every dependency is in the official repositories. On GNOME, install `gnome-shell-extension-appindicator` to see the tray icon.

**RHEL, Rocky Linux, AlmaLinux.** The script enables CodeReady Builder and EPEL, and uses a recent `gcc-toolset`.

**Gentoo.** The script writes the needed USE flags in `/etc/portage/package.use/networkguard-manager-linux`. It works with OpenRC and systemd. The kernel
needs `CONFIG_NF_TABLES`, `CONFIG_NF_CONNTRACK`, `CONFIG_NETFILTER_NETLINK_LOG` and `CONFIG_PACKET`, and `CONFIG_CGROUP_BPF` for the eBPF engine.

## What was tested

| System | Installation, use and removal | Engines and attacks |
|---|---|---|
| Debian 12 | Container | nftables, iptables, UFW, eBPF, attacks |
| Fedora 45 | Container | firewalld, nftables, eBPF, attacks |
| Ubuntu 22.04 and 24.04, Linux Mint 22, Rocky Linux 9, Gentoo with OpenRC | Container | – |

A container shares the kernel of its host and has no service manager. The start at boot, the tray of each desktop and the logs of UFW in the kernel
messages were therefore not verified. RHEL itself was not tested: Rocky Linux uses the same packages.

## Computers without network

On a connected computer **with the same packages**, create the file, then copy it to
`/var/lib/networkguard-manager-feeds/vulnerabilities.json` on the other one and restart the service:

```bash
tools/update-vulnerabilities.py --catalog data/catalog/attacks.json --output vulnerabilities.json
```
 The attack signatures are part of the program.

## Removal

```bash
/usr/local/share/networkguard-manager-linux/uninstall.sh
```

The script removes the rules of this program from every engine, undoes the corrections and the SSH notice, then removes the
service, the files, the account, the login entry and the packages that were added. The rules of other tools are not touched. `--keep-data` keeps the
rules, the history and the logs, and `--keep-packages` keeps the packages.

The package of an engine that you chose later in the program is kept, because another tool may use it by now.

## Problems

| Symptom | Solution |
|---|---|
| A service cannot be reached anymore | *Traffic*, *Blocked flows*, then accept the flow |
| No connection at all | On the computer: `networkguard-manager-cli firewall off` |
| The service does not start and the rules remain | `sudo nft delete table inet networkguard`, or restart without the service: `systemctl disable networkguard-managerd` |
| The firewall came back to its previous state | The activation was not confirmed within 60 seconds |
| A port is open but nobody reaches it | A router, or another firewall, blocks it. Look at `networkguard-manager-cli status` |
| No blocked flow with UFW | UFW writes them in the kernel log: `sudo ufw logging low` |
| The interface does not reach the service | `systemctl status networkguard-managerd`, or `rc-service networkguard-managerd status` |
| Too many questions | Disable *Open a window for each new blocked flow* in the settings |
