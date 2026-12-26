#!/usr/bin/env python3
"""Writes docs/detections.md and the texts to translate from the catalog of attacks. With --check, only verifies them."""

import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LAYERS = {2: "2 data link", 3: "3 network", 4: "4 transport", 5: "5 session", 6: "6 presentation", 7: "7 application"}


def table(entries):
    lines = ["| Attack | Layer | Severity | CVE | Meaning |", "|---|---|---|---|---|"]
    for entry in sorted(entries, key=lambda entry: (entry["osi"], entry["id"])):
        cves = ", ".join(f"[{cve}](https://www.cve.org/CVERecord?id={cve})" for cve in entry["cves"]) or "–"
        lines.append(f"| {entry['name']}<br>`{entry['id']}` | {LAYERS[entry['osi']]} | {entry['severity']} | {cves} | {entry['description']} |")
    return "\n".join(lines)


def texts(catalog):
    def noop(text):
        return f'QT_TRANSLATE_NOOP("netguard::Catalog", {json.dumps(text, ensure_ascii=False)})'

    lines = "".join(f'    {{"{entry["id"]}", {noop(entry["name"])}, {noop(entry["description"])}}},\n'
                    for entry in catalog["detectors"] + catalog["signatures"])
    return f"""/// @file CatalogTexts.h
/// Names and explanations of the attacks. Written by tools/detections.py from
/// data/catalog/attacks.json.
#pragma once

#include <QtGlobal>

namespace netguard {{

struct CatalogText
{{
    const char* id;
    const char* name;
    const char* explanation;
}};

// clang-format off
inline constexpr CatalogText kCatalogTexts[] = {{
{lines}}};
// clang-format on

}} // namespace netguard
"""


def document(catalog):
    return f"""# Detections

<!-- Written by tools/detections.py from data/catalog/attacks.json. -->

A detection means that somebody tried, not that the attack succeeded. Encrypted content cannot be examined.

## Behavior and structure of the packets

These {len(catalog["detectors"])} detectors are programs with thresholds. They work without reading any content, except for the DNS, DHCP, NTP,
memcached and TLS messages.

{table(catalog["detectors"])}

## Signatures of the content

These {len(catalog["signatures"])} signatures search for the characteristic text of a published attack in unencrypted traffic. The setting *Examine
the content of the unencrypted connections* controls those that use TCP.

{table(catalog["signatures"])}
"""


def main():
    catalog = json.loads((ROOT / "data/catalog/attacks.json").read_text(encoding="utf-8"))
    files = {ROOT / "docs/detections.md": document(catalog), ROOT / "src/gui/CatalogTexts.h": texts(catalog)}
    for path, content in files.items():
        if sys.argv[1:] != ["--check"]:
            path.write_text(content, encoding="utf-8")
        elif path.read_text(encoding="utf-8") != content:
            return f"{path.relative_to(ROOT)} is outdated: run tools/detections.py"
    return 0


if __name__ == "__main__":
    sys.exit(main())
