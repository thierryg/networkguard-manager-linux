#!/usr/bin/env bash
# Installs, uses and removes NetworkGuard Manager as root in a disposable container. The
# container has its own network: the firewall of the computer cannot change. The engines
# and the attacks are tested by tests/network.
#
# Usage: tests/scripts/test_container.sh IMAGE [install.sh options...]
# The variable CPUS limits the processors, for example CPUS=0-3.
set -Eeuo pipefail

if [[ "${1:-}" != --inside ]]; then
    IMAGE="${1:?Usage: $0 IMAGE [install.sh options]}"
    shift
    cd "$(dirname "$0")/../.."
    # The sources are sent through a pipe: the Docker service cannot always read
    # the file system of the user (sshfs, NFS).
    tar -c --exclude=.git --exclude='./build*' --exclude=./docs --exclude=__pycache__ . |
        docker run --rm -i --cap-add NET_ADMIN --cap-add NET_RAW --cap-add SYS_ADMIN --security-opt apparmor=unconfined ${CPUS:+--cpuset-cpus "$CPUS"} \
            "$IMAGE" bash -c '
                command -v tar >/dev/null || dnf install -y -q tar >/dev/null
                mkdir -p /work && tar -x -C /work && cd /work &&
                exec bash tests/scripts/test_container.sh --inside "$@"' _ "$@"
    exit
fi
shift
# shellcheck source=scripts/lib/common.sh
source scripts/lib/common.sh
trap 'printf "FAIL line %s\n" "$LINENO"; tail -n 25 /tmp/install.log /tmp/service.log 2>/dev/null' ERR

ok() { printf 'ok   %s\n' "$*"; }
cli() { /usr/local/bin/networkguard-manager-cli "$@"; }
eventually() {
    local attempt
    for ((attempt = 0; attempt < 60; attempt++)); do
        "$@" >/dev/null 2>&1 && return 0
        sleep 0.5
    done
    "$@"
}
inventory() { # Files outside of the package manager.
    find /usr/local /etc /usr/share/polkit-1/actions /usr/share/dbus-1 /var/lib /run \
        -iname '*networkguard*' 2>/dev/null | sort
    grep -rls networkguard /etc/motd /etc/ssh /etc/issue.net 2>/dev/null || true
}

detect_distribution
if [[ "$DISTRO_FAMILY" == gentoo && ! -d /var/db/repos/gentoo/dev-vcs ]]; then
    # The images have no package tree. Binary packages avoid hours of compilation.
    emerge-webrsync -q >/dev/null 2>&1
    getuto >/dev/null 2>&1 || true
    # Portage cannot create its namespaces in a container.
    export FEATURES="getbinpkg -ipc-sandbox -network-sandbox -pid-sandbox -mount-sandbox -sandbox -usersandbox"
fi
if [[ "$DISTRO_FAMILY" == fedora ]]; then
    # The default bus of Fedora only works with systemd.
    dnf install -y -q dbus-daemon dbus-tools >/dev/null 2>&1
fi
# The OpenSSH server receives the notice, and nft verifies the rules after the removal.
case "$DISTRO_FAMILY" in
    debian) { apt-get update -qq && apt-get install -y -qq openssh-server nftables; } >/dev/null 2>&1 ;;
    fedora) dnf install -y -q openssh-server nftables >/dev/null 2>&1 ;;
    gentoo) emerge --quiet --noreplace net-firewall/nftables >/dev/null 2>&1 ;;
esac
PACKAGES_BEFORE="$(list_installed_packages)"
scripts/install.sh --yes --tray no --autostart yes "$@" >/tmp/install.log 2>&1 </dev/null
grep '^Warning' /tmp/install.log || true
ok "installation on $DISTRO_NAME"
PACKAGES_INSTALLED="$(list_installed_packages)"
PACKAGES_ON_DEMAND=""
id networkguard >/dev/null
ok "the account of the sensor exists"
mkdir -p /run/dbus
dbus-uuidgen --ensure
[[ -S /run/dbus/system_bus_socket ]] || dbus-daemon --system --fork
for polkitd in /usr/lib/polkit-1/polkitd /usr/libexec/polkitd /usr/libexec/polkit-1/polkitd; do
    if [[ -x "$polkitd" ]]; then
        "$polkitd" --no-debug >/tmp/polkit.log 2>&1 &
        break
    fi
done
# As the bus does, without /usr/sbin.
PATH=/usr/bin:/bin /usr/local/sbin/networkguard-managerd >/tmp/service.log 2>&1 &
eventually cli status
# The bus may have started it first: only one instance stays.
SERVICE="$(pgrep -o -f "^/usr/local/sbin/networkguard-managerd")"
ok "the service answers on the system bus"
cli audit >/tmp/audit.txt || [[ $? == 3 ]] # 3: something can be improved.
[[ -s /tmp/audit.txt ]]
ok "the computer is evaluated"

useradd -m alice
if su alice -s /bin/bash -c "/usr/local/bin/networkguard-manager-cli firewall on" >/tmp/denied 2>&1; then
    echo "FAIL a regular user changed the protection without a password"
    exit 1
fi
ok "a regular user cannot change the protection without a password"

cli fix usb-modules >/dev/null
[[ -e /etc/modprobe.d/networkguard-manager-usb.conf ]] || compgen -G '/etc/modprobe.d/*networkguard*' >/dev/null
ok "a correction is applied"

nft add table inet administrator
cli firewall on --keep tcp:22 >/dev/null
cli firewall confirm
nft list table inet networkguard | grep 'dport 22' >/dev/null
ok "the firewall is active"
if command -v apt-get >/dev/null; then ENGINE=iptables; elif [[ "$DISTRO_FAMILY" == gentoo ]]; then ENGINE=nftables; else ENGINE=iptables; fi
cli engine "$ENGINE"
if [[ "$ENGINE" == iptables ]]; then
    iptables-save | grep NETGUARD-IN >/dev/null
    ! nft list table inet networkguard >/dev/null 2>&1
    # This package was installed on demand by the service, not by install.sh.
    PACKAGES_ON_DEMAND="$(LC_ALL=C comm -13 <(printf '%s\n' "$PACKAGES_INSTALLED") <(list_installed_packages))"
fi
ok "another engine is installed and used"

if command -v sshd >/dev/null || [[ -x /usr/sbin/sshd ]]; then
    cli notice on
    ssh-keygen -A >/dev/null
    mkdir -p /run/sshd
    /usr/sbin/sshd -T 2>/dev/null | grep -i '^banner /etc/networkguard-manager/issue.net' >/dev/null
    ok "the SSH notice is announced before the login"
    { cat /etc/motd /etc/motd.d/* 2>/dev/null || true; } | grep 'monitored and protected in real time' >/dev/null
    ok "and after it"
fi

for language in en fr ja; do
    status=0
    mkdir -p "$HOME/.config/networkguard-manager-linux"
    printf '[General]\nlanguage=%s\n' "$language" >"$HOME/.config/networkguard-manager-linux/networkguard-manager.conf"
    QT_QPA_PLATFORM=offscreen timeout 4 /usr/local/bin/networkguard-manager >/tmp/gui.log 2>&1 || status=$?
    [[ "$status" == 124 ]] || { cat /tmp/gui.log; exit 1; }
done
ok "the interface starts"

kill "$SERVICE"
while kill -0 "$SERVICE" 2>/dev/null && [[ "$(ps -o stat= -p "$SERVICE")" != Z* ]]; do sleep 0.2; done
ok "the service stops"

/usr/local/share/networkguard-manager-linux/uninstall.sh --yes >/tmp/uninstall.log 2>&1 </dev/null ||
    { cat /tmp/uninstall.log; exit 1; }
grep '^Warning' /tmp/uninstall.log || true
[[ -z "$(inventory)" ]] || { inventory; exit 1; }
[[ ! -e "$HOME/.config/autostart/networkguard-manager.desktop" ]]
! id networkguard >/dev/null 2>&1
nft list table inet administrator >/dev/null
! { nft list ruleset; iptables-save 2>/dev/null; } | grep -i netguard >/dev/null
PACKAGES_KEPT="$(sed -n 's/^Warning: Other software now needs these packages, which are kept: //p' /tmp/uninstall.log)"
ok "nothing remains after the removal: files, firewall rules, correction, SSH notice"
DIFFERENCE="$(LC_ALL=C comm -3 <(printf '%s\n' "$PACKAGES_BEFORE" $PACKAGES_ON_DEMAND $PACKAGES_KEPT | LC_ALL=C sort -u) <(list_installed_packages))"
[[ -z "$DIFFERENCE" ]] || { printf 'Packages that differ:\n%s\n' "$DIFFERENCE"; exit 1; }
ok "the packages are the same as before, except those of the engine that was added in the program"
