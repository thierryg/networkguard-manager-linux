#!/usr/bin/env python3
"""Tests of the vulnerability update, without any network access."""

import importlib.util
import pathlib
import unittest

PATH = pathlib.Path(__file__).resolve().parents[2] / "tools/update-vulnerabilities.py"
SPEC = importlib.util.spec_from_file_location("updater", PATH)
updater = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(updater)


class Score(unittest.TestCase):
    def test_known_vectors(self):
        for vector, expected in {
            "CVSS:3.1/AV:N/AC:L/PR:N/UI:N/S:U/C:H/I:H/A:H": 9.8,
            "CVSS:3.1/AV:N/AC:L/PR:N/UI:N/S:C/C:H/I:H/A:H": 10.0,
            "CVSS:3.1/AV:N/AC:H/PR:N/UI:N/S:U/C:H/I:H/A:H": 8.1,
            "CVSS:3.0/AV:L/AC:L/PR:L/UI:N/S:U/C:N/I:N/A:N": 0.0,
            "CVSS:4.0/AV:N": 0.0,
            "CVSS:3.1/AV:X": 0.0,
        }.items():
            self.assertEqual(updater.cvss_score(vector), expected, vector)

    def test_levels(self):
        self.assertEqual([updater.level(score) for score in (0, 3.9, 4, 7, 9)], ["medium", "low", "medium", "high", "critical"])


class Distribution(unittest.TestCase):
    def test_ecosystem(self):
        for release, expected in (
            ({"ID": "debian", "VERSION_ID": "12"}, "Debian:12"),
            ({"ID": "ubuntu", "VERSION_ID": "22.04"}, "Ubuntu:22.04:LTS"),
            ({"ID": "ubuntu", "VERSION_ID": "25.10"}, "Ubuntu:25.10"),
            ({"ID": "linuxmint", "VERSION_ID": "22", "UBUNTU_CODENAME": "noble"}, "Ubuntu:24.04:LTS"),
            ({"ID": "linuxmint", "VERSION_ID": "6", "DEBIAN_CODENAME": "bookworm"}, "Debian:12"),
            ({"ID": "rocky", "VERSION_ID": "9.4"}, "Rocky Linux:9"),
            ({"ID": "fedora", "VERSION_ID": "43"}, None),
            ({"ID": "gentoo"}, None),
        ):
            self.assertEqual(updater.ecosystem(release), expected)


class Choice(unittest.TestCase):
    def test_exploited_first_then_probable(self):
        names = ["UBUNTU-CVE-2025-0001", "UBUNTU-CVE-2017-0144", "UBUNTU-CVE-2020-0002", "UBUNTU-CVE-2026-0003"]
        chosen = updater.most_important(names, {"CVE-2017-0144"}, {"CVE-2020-0002": 0.9}, maximum=3)
        self.assertEqual(chosen, ["UBUNTU-CVE-2017-0144", "UBUNTU-CVE-2020-0002", "UBUNTU-CVE-2026-0003"])

    def test_correction_of_this_release_only(self):
        def affected(ecosystem, version):
            return {"package": {"name": "curl", "ecosystem": ecosystem}, "ranges": [{"events": [{"introduced": "0"}, {"fixed": version}]}]}
        data = {"affected": [affected("Ubuntu:Pro:22.04:LTS", "1"), affected("Ubuntu:24.04:LTS", "2"), affected("Ubuntu:22.04:LTS", "3")]}
        self.assertEqual(updater.correction(data, "curl", "Ubuntu:22.04:LTS"), "3")
        self.assertEqual(updater.correction(data, "curl", "Debian:12"), "")
        self.assertEqual(updater.correction(data, "wget", "Ubuntu:22.04:LTS"), "")

    def test_network_packages(self):
        for name in ("openssh-server", "linux-image-6.8.0-1", "nginx", "curl", "systemd"):
            self.assertTrue(updater.NETWORK_PACKAGES.match(name), name)
        for name in ("gimp", "libreoffice-core", "vim"):
            self.assertFalse(updater.NETWORK_PACKAGES.match(name), name)


if __name__ == "__main__":
    unittest.main()
