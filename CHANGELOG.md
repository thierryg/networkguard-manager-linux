# Changelog

## 1.0.0

First version.

- Firewall with five engines (nftables, iptables, UFW, firewalld, eBPF), installed on demand, with automatic undo of an activation that nobody confirms.
- Decision about each blocked flow, with decoding of its layers, whitelist and blacklist.
- Listening ports measured from an isolated network, connections in progress, access log in both directions.
- 84 detectors of network attacks, and optional automatic blocking of a verified source.
- Vulnerabilities of the installed packages from OSV or the package manager, with the priorities of CISA and FIRST.
- Port knocking by sequence or by signed packet.
- Controls of the network, SSH and USB with reversible corrections.
- Notice before and after an SSH login.
- Interface in twelve languages, tray icon, light and dark themes, command line.
- Installation and removal on Debian, Ubuntu, Linux Mint, Fedora, RHEL, Rocky Linux, AlmaLinux and Gentoo.
