# Contributing

1. Open an issue first for a large change.
2. Read [docs/development.md](docs/development.md) and [docs/architecture.md](docs/architecture.md).
3. Add a test that fails without your change.
4. Run `make test` and `make lint`. Run `make network` when an engine, a detector or the sensor changes.
5. A new attack needs a public reference, a test packet without a harmful payload, and a test of similar but legitimate traffic.
6. Never include a working exploit, a real capture or a real address. Use the ranges reserved for documentation.

By contributing you accept that your work is published under the MIT license.
