# Security policy

## Report a vulnerability

Please use the private report form: <https://github.com/thierryg/networkguard-manager-linux/security/advisories/new>. Do not open a
public issue. Describe the version, the distribution, the engine, the effect and how to reproduce it. Remove the
real addresses from the logs and the captures.

## Scope

Important examples: a packet that stops or controls the sensor, a rule that is displayed but not applied, a regular user
who changes the protection, a text of the network that reaches a command, a knocking packet that is accepted twice, a
rule of another tool that is modified or deleted.

Known limits, which are not vulnerabilities, are listed in [docs/architecture.md](docs/architecture.md#limits).

## Attacks and tests

Only run the attack laboratory as documented in [docs/development.md](docs/development.md#attack-laboratory): its containers have no network.
Never send its packets to a computer without the written permission of its owner.

## Supported versions

The last released version receives the corrections.
