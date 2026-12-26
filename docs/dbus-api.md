# D-Bus interface

| | |
|---|---|
| Bus | system |
| Name | `io.github.thierryg.NetworkGuardManager1` |
| Object | `/io/github/thierryg/NetworkGuardManager1` |
| Interface | `io.github.thierryg.NetworkGuardManager1` |

## Method

`Execute(s name, s arguments) → s reply`

`arguments` and the reply are JSON objects. A success returns `{"result": …}`. A failure is a D-Bus error with the message and its
details.

```bash
busctl call io.github.thierryg.NetworkGuardManager1 /io/github/thierryg/NetworkGuardManager1 \
    io.github.thierryg.NetworkGuardManager1 Execute ss status '{}'
```

## Requests

| Name | Arguments | Permission |
|---|---|---|
| `status` | – | view |
| `ports` | – | view |
| `connections` | – | view |
| `blocked` | `limit` | view |
| `flow` | `id`: one blocked flow with its layers and content | view |
| `accesses` | `limit`, `before`, `direction` (`in`, `out`), `verdict` (`accepted`, `blocked`), `search` | view |
| `attacks` | `limit` | view |
| `vulnerabilities` | – | view |
| `events` | `limit`, `before` | view |
| `audit` | – | view |
| `rules` | – | view |
| `preview` | – | view |
| `decide` | `id`, `allow`, `scope`: `{address, port, lifetime, minutes}` | decide |
| `clearBlocked` | – | decide |
| `probe` | – | decide |
| `update` | – | decide |
| `enableFirewall` | `keep`: ports that stay open, as `["tcp:22"]` | configure |
| `confirmFirewall` | – | configure |
| `disableFirewall` | – | disable |
| `selectBackend` | `backend`: `nftables`, `iptables`, `ufw`, `firewalld` or `ebpf` | configure |
| `addRule` | Fields of `FirewallRule` in `src/core/Types.h` | configure |
| `removeRule` | `id` | configure |
| `setRuleEnabled` | `id`, `enabled` | configure |
| `setPolicy` | `policy`: every field of `Policy` in `src/core/Policy.h` | configure |
| `fix` | `fix`, `apply` (`false` to undo) | configure |
| `knocks` | – (the sequences are secret) | configure |
| `saveKnock` | Fields of `KnockSequence` in `src/core/Types.h` | configure |
| `removeKnock` | `id` | configure |

`selectBackend`, `probe` and `update` answer when the work is finished: use a long timeout.

## Permissions

The service asks polkit about the caller for each request.

| Action | Active session | Other sessions |
|---|---|---|
| `io.github.thierryg.networkguardmanager.view` | `yes` | `auth_admin_keep` |
| `io.github.thierryg.networkguardmanager.decide` | `auth_admin_keep` | `auth_admin_keep` |
| `io.github.thierryg.networkguardmanager.configure` | `auth_admin_keep` | `auth_admin_keep` |
| `io.github.thierryg.networkguardmanager.disable` | `auth_admin` | `auth_admin` |

## Signal

`Changed(s topic, x id)` announces new data, never its content. The topics are `state`, `flow` (blocked flow), `attack` and `event`. Similar
signals are grouped.
