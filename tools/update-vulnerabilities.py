#!/usr/bin/env python3
"""Finds the known vulnerabilities of the installed packages that use the network.

The service starts this script with an account that has no rights. Sources:

* CISA KEV    vulnerabilities that attackers really use;
* FIRST EPSS  probability of exploitation within 30 days;
* OSV         vulnerabilities of the packages of Debian, Ubuntu and the rebuilds of RHEL;
* dnf         security updates of Fedora and Red Hat Enterprise Linux;
* glsa-check  security advisories of Gentoo.

OSV receives the names and the versions of the packages, and nothing else. The option
--no-packages disables it.
"""

import argparse
import concurrent.futures
import datetime
import json
import math
import os
import platform
import re
import subprocess
import sys
import tempfile
import urllib.request

KEV_URL = "https://www.cisa.gov/sites/default/files/feeds/known_exploited_vulnerabilities.json"
EPSS_URL = "https://api.first.org/data/v1/epss?cve="
OSV_URL = "https://api.osv.dev/v1/"
CVE = re.compile(r"CVE-\d{4}-\d{4,}")
MAXIMUM_ANSWER = 64 * 1024 * 1024
LEVELS = ("info", "low", "medium", "high", "critical")

# Packages that read data from the network. The libraries are listed too, because a
# server is often vulnerable through one of them.
NETWORK_PACKAGES = re.compile(
    r"^(linux-image-.*|kernel|kernel-core|openssh.*|openssl.*|libssl.*|gnutls.*|libgnutls.*|curl|libcurl.*|wget.*|"
    r"apache2.*|httpd.*|nginx.*|lighttpd.*|bind9?.*|unbound.*|dnsmasq.*|systemd.*|network-?manager.*|NetworkManager.*|"
    r"wpa-?supplicant|wpasupplicant|hostapd|dhcpcd.*|isc-dhcp.*|avahi-.*|cups.*|samba.*|libsmbclient.*|nfs-.*|rpcbind|"
    r"openvpn|strongswan.*|wireguard.*|postfix.*|exim4.*|dovecot.*|sendmail.*|vsftpd|proftpd.*|rsync|telnetd.*|inetutils.*|"
    r"mariadb-server.*|mysql-server.*|postgresql(-\d+|-server)?|redis.*|valkey.*|memcached|mongodb.*|docker.*|containerd.*|runc|"
    r"php.*|tomcat.*|squid.*|haproxy.*|varnish.*|snmpd|net-snmp.*|ntp.*|chrony|xrdp|tigervnc.*|libvncserver.*|freerdp.*|"
    r"firefox.*|chromium.*|thunderbird.*|libssh.*|libnghttp2.*|nghttp2.*|expat|libexpat1|libxml2.*|zlib.*|ufw|firewalld|nftables|iptables)$"
)


def fetch(url, data=None):
    """Downloads a JSON document over HTTPS, with a bounded size."""
    request = urllib.request.Request(
        url,
        data=json.dumps(data).encode() if data is not None else None,
        headers={"User-Agent": "networkguard-manager", "Content-Type": "application/json"},
    )
    with urllib.request.urlopen(request, timeout=60) as answer:
        content = answer.read(MAXIMUM_ANSWER + 1)
    if len(content) > MAXIMUM_ANSWER:
        raise ValueError(f"the answer of {url} is too large")
    return json.loads(content)


def command(*arguments, codes=(0,)):
    result = subprocess.run(arguments, capture_output=True, text=True, timeout=600, check=False)
    if result.returncode not in codes:
        raise RuntimeError(f"{arguments[0]}: {result.stderr.strip()[-300:]}")
    return result.stdout


def os_release(path="/etc/os-release"):
    values = {}
    with open(path, encoding="utf-8") as file:
        for line in file:
            key, _, value = line.strip().partition("=")
            values[key] = value.strip("\"'")
    return values


def ecosystem(release):
    """Name of the distribution for OSV, or None when it does not know it."""
    identifier, version = release.get("ID", ""), release.get("VERSION_ID", "")
    major = version.split(".")[0]
    ubuntu = {"focal": "20.04", "jammy": "22.04", "noble": "24.04"}
    if identifier == "debian" and major:
        return f"Debian:{major}"
    if identifier == "ubuntu":
        year = int(major) if major.isdigit() else 1
        return f"Ubuntu:{version}:LTS" if year % 2 == 0 and version.endswith(".04") else f"Ubuntu:{version}"
    if identifier == "linuxmint":
        base = ubuntu.get(release.get("UBUNTU_CODENAME", ""))
        debian = {"bookworm": "12", "trixie": "13"}.get(release.get("DEBIAN_CODENAME", ""))
        return f"Ubuntu:{base}:LTS" if base else f"Debian:{debian}" if debian else None
    if identifier == "rocky":
        return f"Rocky Linux:{major}"
    if identifier == "almalinux":
        return f"AlmaLinux:{major}"
    return None


def owners(paths):
    """Packages that contain these programs: they listen on a port."""
    names = set()
    for path in paths:
        for candidate in {path, path.removeprefix("/usr")}:
            for query in (("dpkg-query", "-S", candidate), ("rpm", "-qf", "--qf", "%{NAME}:", candidate), ("equery", "-q", "belongs", candidate)):
                try:
                    names.add(command(*query).split(":")[0].strip())
                except (OSError, RuntimeError, subprocess.TimeoutExpired):
                    continue
    return names - {""}


def installed():
    """Yields (package, source package, version) for the packages of the network."""
    try:
        text = command("dpkg-query", "-W", "-f", "${db:Status-Status}\t${Package}\t${source:Package}\t${source:Version}\n")
    except OSError:
        text = command("rpm", "-qa", "--qf", "installed\t%{NAME}\t%{NAME}\t%{EPOCHNUM}:%{VERSION}-%{RELEASE}\n")
        text = text.replace("\t0:", "\t")
    for line in text.splitlines():
        status, package, source, version = line.split("\t")
        if status != "installed":
            continue
        if package.startswith("linux-image-"):
            # Only the running kernel matters, and the signed package has no entry.
            if platform.release() not in package:
                continue
            source = "linux" if source.startswith("linux-signed-amd64") or source.startswith("linux-signed-arm64") else source.replace("linux-signed", "linux")
        yield package, source, version


def cvss_score(vector):
    """Base score of a CVSS 3 vector. 0 for the other versions."""
    if not vector.startswith("CVSS:3"):
        return 0.0
    metrics = dict(item.split(":") for item in vector.split("/")[1:])
    changed = metrics.get("S") == "C"
    try:
        impact = 1 - math.prod(1 - {"H": 0.56, "L": 0.22, "N": 0}[metrics[key]] for key in "CIA")
        impact = 7.52 * (impact - 0.029) - 3.25 * (impact - 0.02) ** 15 if changed else 6.42 * impact
        privileges = {"N": 0.85, "L": 0.68 if changed else 0.62, "H": 0.5 if changed else 0.27}[metrics["PR"]]
        exploitability = (
            8.22 * {"N": 0.85, "A": 0.62, "L": 0.55, "P": 0.2}[metrics["AV"]]
            * {"L": 0.77, "H": 0.44}[metrics["AC"]] * privileges * {"N": 0.85, "R": 0.62}[metrics["UI"]]
        )
    except KeyError:
        return 0.0
    if impact <= 0:
        return 0.0
    return math.ceil(min((1.08 if changed else 1) * (impact + exploitability), 10) * 10 - 1e-9) / 10


def level(score):
    return LEVELS[(score >= 9) + (score >= 7) + (score >= 4) + 1] if score > 0 else "medium"


def most_important(identifiers, exploited, epss, maximum=1500):
    """Chooses what is read in detail: the kernel or a browser can have thousands of
    entries, and must not hide the vulnerabilities that attackers use."""
    def importance(identifier):
        cve = CVE.search(identifier)
        name = cve[0] if cve else ""
        return name in exploited, epss.get(name, 0.0), [int(number) for number in re.findall(r"\d+", identifier)]
    return sorted(identifiers, key=importance, reverse=True)[:maximum]


def correction(data, source, name):
    """Version of this release that corrects a vulnerability. The versions of the other
    releases, or of a paid support, cannot be installed here."""
    for affected in data.get("affected", []):
        if affected["package"]["name"] == source and affected["package"]["ecosystem"] == name:
            for group in affected.get("ranges", []):
                for event in group["events"]:
                    if "fixed" in event:
                        return event["fixed"]
    return ""


def from_osv(packages, name, exposed, exploited, epss):
    """Asks OSV about each package, then reads the details of what it found."""
    items = {}
    for package, source, version in packages:
        items.setdefault((source, version), set()).add(package)
    keys = list(items)
    found = []
    for start in range(0, len(keys), 500):
        batch = keys[start:start + 500]
        queries = [{"package": {"name": source, "ecosystem": name}, "version": version} for source, version in batch]
        for key, result in zip(batch, fetch(OSV_URL + "querybatch", {"queries": queries})["results"]):
            found += [(key, item["id"]) for item in result.get("vulns", [])]
    identifiers = {identifier for _, identifier in found}
    epss.update(probabilities({cve for identifier in identifiers for cve in CVE.findall(identifier)}))
    identifiers = most_important(identifiers, exploited, epss)

    def details(identifier):
        try:
            return identifier, fetch(OSV_URL + "vulns/" + urllib.request.quote(identifier))
        except (OSError, ValueError):
            return identifier, None

    with concurrent.futures.ThreadPoolExecutor(16) as pool:
        known = {identifier: data for identifier, data in pool.map(details, identifiers) if data}
    for (source, version), identifier in found:
        data = known.get(identifier)
        if not data or data.get("withdrawn"):
            continue
        names = [data["id"], *data.get("aliases", []), *data.get("upstream", []), *data.get("related", [])]
        cves = sorted({cve for text in names for cve in CVE.findall(text)}) or [identifier]
        score = max([cvss_score(item.get("score", "")) for item in data.get("severity", [])], default=0.0)
        fixed = correction(data, source, name)
        summary = (data.get("summary") or data.get("details", "")).strip().split("\n")[0][:300]
        for cve in cves:
            yield {"id": cve, "package": source, "installed": version, "fixed": fixed, "summary": summary, "score": score,
                   "severity": level(score), "exposed": bool(items[(source, version)] & exposed)}


def from_dnf(exposed):
    """Security updates that wait. Names and severities come from the repositories."""
    text = command("dnf", "-q", "updateinfo", "list", "--with-cve", "--setopt=cachedir=" + tempfile.mkdtemp(prefix="networkguard-"), codes=(0, 100))
    severities = {"Critical": 9.5, "Important": 7.5, "Moderate": 5.0, "Low": 2.0}
    for line in text.splitlines():
        cve = CVE.search(line)
        package = re.search(r"\s(\S+)-(\d*:?[^-\s]+-[^-\s]+)\.\w+(\s|$)", line)
        if cve and package:
            score = next((value for word, value in severities.items() if word in line), 0.0)
            yield {"id": cve[0], "package": package[1], "installed": "", "fixed": package[2], "summary": "", "score": 0.0,
                   "severity": level(score), "exposed": package[1] in exposed}


def from_glsa(exposed):
    for line in command("glsa-check", "-n", "-q", "-l", "affected", codes=(0, 6)).splitlines():
        match = re.match(r"(\d{6}-\d+) \[N\] (.*?)(?: \( (.*) \))?$", line.strip())
        if match:
            packages = (match[3] or "").split()
            yield {"id": "GLSA-" + match[1], "package": " ".join(packages), "installed": "", "fixed": "", "summary": match[2], "score": 0.0,
                   "severity": "high", "exposed": bool(set(packages) & exposed)}


def probabilities(cves):
    """Probability of exploitation of each CVE."""
    values = {}
    names = sorted(cves, reverse=True)[:12000]
    batches = [names[start:start + 80] for start in range(0, len(names), 80)]
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        for answer in pool.map(lambda batch: fetch(EPSS_URL + ",".join(batch) + "&limit=100"), batches):
            values.update({entry["cve"]: float(entry["epss"]) for entry in answer["data"]})
    return values


def package_vulnerabilities(exposed, exploited, epss):
    release = os_release()
    family = f'{release.get("ID", "")} {release.get("ID_LIKE", "")}'
    name = ecosystem(release)
    if name:
        packages = [item for item in installed() if NETWORK_PACKAGES.match(item[0]) or item[0] in exposed]
        return list(from_osv(packages, name, exposed, exploited, epss))
    if "gentoo" in family:
        return list(from_glsa(exposed))
    if "fedora" in family or "rhel" in family:
        return list(from_dnf(exposed))
    raise RuntimeError("no source of vulnerabilities is known for this distribution")


def save(path, content):
    """Replaces the file in one operation, so the service never reads half of it."""
    with tempfile.NamedTemporaryFile("w", encoding="utf-8", dir=os.path.dirname(path) or ".", delete=False) as file:
        json.dump(content, file)
        os.fchmod(file.fileno(), 0o644)
    os.replace(file.name, path)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n", maxsplit=1)[0])
    parser.add_argument("--catalog", required=True, help="catalog of attacks, whose CVE are followed")
    parser.add_argument("--output", required=True)
    parser.add_argument("--exposed", action="append", default=[], metavar="PROGRAM", help="program that listens on a port")
    parser.add_argument("--no-packages", action="store_true", help="do not send the packages to OSV")
    arguments = parser.parse_args()

    with open(arguments.catalog, encoding="utf-8") as file:
        catalog = json.load(file)
    exploited = {entry["cveID"]: entry for entry in fetch(KEV_URL)["vulnerabilities"]}
    problems = []
    vulnerabilities = []
    epss = {}
    if not arguments.no_packages:
        try:
            vulnerabilities = package_vulnerabilities(owners(arguments.exposed), exploited, epss)
        except (OSError, RuntimeError, ValueError, KeyError, subprocess.TimeoutExpired) as error:
            problems.append(f"packages: {error}")
    unique = {(item["id"], item["package"]): item for item in vulnerabilities}
    vulnerabilities = list(unique.values())
    try:
        epss.update(probabilities({item["id"] for item in vulnerabilities if item["id"].startswith("CVE-")} - epss.keys()))
    except (OSError, ValueError, KeyError) as error:
        problems.append(f"EPSS: {error}")
    for item in vulnerabilities:
        item["exploited"] = item["id"] in exploited
        item["epss"] = epss.get(item["id"], 0.0)
    vulnerabilities.sort(key=lambda item: (item["exploited"], bool(item["fixed"]), item["exposed"], item["score"], item.get("epss", 0)), reverse=True)
    followed = {cve for group in ("detectors", "signatures") for attack in catalog[group] for cve in attack["cves"]}
    save(arguments.output, {
        "date": datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds"),
        "exploited": sorted(followed & exploited.keys()),
        "vulnerabilities": vulnerabilities[:5000],
    })
    print(f"{len(vulnerabilities)} vulnerabilities, {sum(item['exploited'] for item in vulnerabilities)} of them exploited")
    for problem in problems:
        print(problem, file=sys.stderr)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
