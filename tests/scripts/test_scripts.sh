#!/usr/bin/env bash
# Tests of the installation scripts. Nothing is installed: the system is
# simulated with files, functions and a temporary home directory.
set -uo pipefail

ROOT="$1"
export TMPDIR=/tmp # The simulated sudo only accepts this directory.
WORK="$(mktemp -d)"
trap 'rm -rf -- "$WORK"' EXIT
export HOME="$WORK/home"
mkdir -p "$HOME"
unset XDG_CONFIG_HOME XDG_DATA_HOME XDG_STATE_HOME
FAILURES=0

check() { # check DESCRIPTION COMMAND...
    local description="$1"
    shift
    if "$@" >"$WORK/output" 2>&1; then
        printf 'ok   %s\n' "$description"
    else
        printf 'FAIL %s\n' "$description"
        sed 's/^/     /' "$WORK/output"
        FAILURES=$((FAILURES + 1))
    fi
}
refute() {
    local description="$1"
    shift
    check "$description" bash -c '! "$@"' _ "$@"
}
equals() { [[ "$1" == "$2" ]] || { printf 'expected "%s", got "%s"\n' "$2" "$1"; return 1; }; }

for script in install.sh uninstall.sh lib/common.sh; do
    check "syntax of $script" bash -n "$ROOT/scripts/$script"
done
if command -v shellcheck >/dev/null; then
    check "shellcheck" bash -c 'cd "$1" && shellcheck -x -S warning scripts/install.sh scripts/uninstall.sh' _ "$ROOT"
fi

# ---- Detection ----------------------------------------------------------------
family() { # family OS_RELEASE_CONTENT
    printf '%b' "$1" >"$WORK/os-release"
    OS_RELEASE_FILE="$WORK/os-release" bash -c \
        'source "$1/scripts/lib/common.sh"; detect_distribution; echo "$DISTRO_FAMILY"' _ "$ROOT"
}
while IFS='#' read -r expected content; do
    check "family of ${content%%\\n*}" equals "$(family "$content")" "$expected"
done <<'CASES'
debian#ID=debian\n
debian#ID=ubuntu\nID_LIKE=debian\n
debian#ID=linuxmint\nID_LIKE="ubuntu debian"\n
fedora#ID=fedora\n
fedora#ID="rhel"\nID_LIKE="fedora"\n
fedora#ID="rocky"\nID_LIKE="rhel centos fedora"\n
gentoo#ID=gentoo\n
unknown#ID=arch\n
unknown#ID=plan9\n
CASES
check "os-release is never executed" bash -c '
    printf "ID=debian\nX=\$(touch %s/executed)\n" "$2" >"$2/os-release"
    export OS_RELEASE_FILE="$2/os-release"
    source "$1/scripts/lib/common.sh"; detect_distribution; [[ ! -e "$2/executed" ]]' _ "$ROOT" "$WORK"

desktop() { env -u DESKTOP_SESSION XDG_CURRENT_DESKTOP="$1" bash -c \
    'source "$1/scripts/lib/common.sh"; detect_desktop; echo "$DESKTOP_NAME"' _ "$ROOT"; }
check "desktop: Ubuntu GNOME" equals "$(desktop ubuntu:GNOME)" GNOME
check "desktop: KDE Plasma" equals "$(desktop KDE)" KDE
check "desktop: Cinnamon" equals "$(desktop X-Cinnamon)" Cinnamon
check "desktop: XFCE" equals "$(desktop XFCE)" XFCE

library() { bash -c 'source "$1/scripts/lib/common.sh"; shift; "$@"' _ "$ROOT" "$@"; }
check "version 3.22.1 is enough" library version_at_least 3.22.1 3.22
check "version 3.9 is older than 3.22" bash -c '! "$@"' _ bash -c \
    'source "$1/scripts/lib/common.sh"; version_at_least 3.9 3.22' _ "$ROOT"
check "a missing version is refused" bash -c \
    'source "$1/scripts/lib/common.sh"; ! version_at_least "" 3.22' _ "$ROOT"

for name in debian fedora gentoo; do
    check "package groups of $name" bash -c '
        source "$1/scripts/lib/common.sh"
        DISTRO_FAMILY="$2" DISTRO_ID="$2" DISTRO_VERSION=1
        for group in build runtime ebpf; do
            [[ -n "$(package_list "$group")" ]] || exit 1
        done
        [[ "$(package_list runtime)" == *nftables* && "$(package_list ebpf)" == *libbpf* ]]' _ "$ROOT" "$name"
done
check "alternatives and installed packages are resolved" bash -c '
    source "$1/scripts/lib/common.sh"
    package_list() { printf "%s\n" "new|old" present "none|nothing"; }
    package_installed() { [[ "$1" == present ]]; }
    package_available() { [[ "$1" == old ]]; }
    resolve_packages any
    [[ "${PACKAGES_MISSING[*]}" == old && "${PACKAGES_UNAVAILABLE[*]}" == "none|nothing" ]]' _ "$ROOT"

check "a preferred package wins over an installed one" bash -c '
    source "$1/scripts/lib/common.sh"
    package_list() { echo "scdaemon>gnupg"; }
    package_installed() { [[ "$1" == gnupg ]]; }
    package_available() { true; }
    resolve_packages any; [[ "${PACKAGES_MISSING[*]}" == scdaemon ]]' _ "$ROOT"
check "no other compiler is installed when one is suitable" bash -c '
    source "$1/scripts/lib/common.sh"
    package_list() { echo "g++-14>g++-13"; }
    package_installed() { false; }
    package_available() { true; }
    CXX_COMPILER=/usr/bin/g++; resolve_packages any; ((${#PACKAGES_MISSING[@]} == 0)) || exit 1
    CXX_COMPILER=""; resolve_packages any; [[ "${PACKAGES_MISSING[*]}" == g++-14 ]]' _ "$ROOT"

# ---- Firewall: the remote access must survive ---------------------------------------
firewall_case() { # firewall_case FIREWALL PORTS: prints the commands sent to the service
    bash -c '
        choice="$1" server_ports="$2"
        set -- --help
        source <(sed "s|^SCRIPT_DIR=.*|SCRIPT_DIR=\"$0/scripts\"|; /^main \"/d" "$0/scripts/install.sh")
        set +e; trap - ERR
        INIT_RUNNING=1 SUDO=() ASSUME_YES=1 FIREWALL="$choice"
        manager() { echo "manager $*"; }
        ssh_server_installed() { [[ -n "$server_ports" ]]; }
        sshd() { printf "port %s\n" $server_ports; }
        configure_protection' "$ROOT" "$1" "$2" </dev/null 2>&1
}
firewall_case ask 22 >"$WORK/firewall.log"
refute "the firewall is not activated without a question" grep -q "firewall on" "$WORK/firewall.log"
check "the SSH notice is installed by default" grep -qx "manager notice on" "$WORK/firewall.log"
firewall_case yes "22 2222" >"$WORK/firewall.log"
check "every port of the SSH server stays open" grep -qx "manager firewall on --keep tcp:22,tcp:2222" "$WORK/firewall.log"
firewall_case yes "" >"$WORK/firewall.log"
check "no port is opened without an SSH server" grep -qx "manager firewall on" "$WORK/firewall.log"
refute "no notice without an SSH server" grep -q "notice" "$WORK/firewall.log"

# A new computer has neither CMake, nor Qt, nor a compiler.
mkdir "$WORK/bin"
for tool in bash env uname nproc awk sort head mktemp rm id dirname cat; do
    ln -s "$(command -v "$tool")" "$WORK/bin/$tool"
done
check "detection without any build tool" env PATH="$WORK/bin" "$ROOT/scripts/install.sh" --detect
cp "$WORK/output" "$WORK/detected"
check "the missing tools are reported" grep -q "CMake *: not installed" "$WORK/detected"

# ---- Options --------------------------------------------------------------------
check "install.sh --help" "$ROOT/scripts/install.sh" --help
check "uninstall.sh --help" "$ROOT/scripts/uninstall.sh" --help
check "install.sh --detect" "$ROOT/scripts/install.sh" --detect
refute "unknown option" "$ROOT/scripts/install.sh" --unknown
refute "relative prefix" "$ROOT/scripts/install.sh" --prefix relative
refute "prefix with a space" "$ROOT/scripts/install.sh" --prefix "/opt/my apps"
check "dry run changes nothing" bash -c '
    "$1/scripts/install.sh" --no-deps --dry-run --yes --tray no --autostart yes </dev/null &&
    [[ -z "$(find "$HOME" -type f)" ]]' _ "$ROOT"

if ((EUID == 0)); then
    printf 'skip the installation with a simulated sudo: it needs a regular user\n%s failures\n' "$FAILURES"
    exit $((FAILURES > 0))
fi

# ---- Sources that root cannot read (sshfs, NFS) --------------------------------------
mkdir "$WORK/fake"
cat >"$WORK/fake/sudo" <<FAKE
#!/usr/bin/env bash
# Runs only what stays in the temporary directory. The rest is written in a log.
case "\$*" in *"$ROOT"* | cmake*) echo "root cannot read: \$*" >&2; exit 1 ;; esac
case "\$1" in
    install | rm | rmdir | tee | chmod | grep) for argument in "\$@"; do
            [[ "\$argument" != /* || "\$argument" == "$WORK"/* || "\$argument" == /tmp/* ]] || {
                echo "\$*" >>"$WORK/privileged"; exit 0; }
        done
        exec "\$@" ;;
    find) exit 0 ;;
    *) echo "\$*" >>"$WORK/privileged" ;;
esac
FAKE
cat >"$WORK/fake/cmake" <<FAKE
#!/usr/bin/env bash
case "\$1" in
    --version) echo "cmake version 3.22.1" ;;
    --build) ;;
    --install)
        install -Dm755 /dev/null "\$DESTDIR$WORK/prefix/bin/networkguard-manager"
        install -Dm755 /dev/null "\$DESTDIR$WORK/prefix/sbin/networkguard-managerd" ;;
esac
FAKE
for tool in dbus-send busctl udevadm useradd userdel update-desktop-database gtk-update-icon-cache; do
    printf '#!/bin/sh\n' >"$WORK/fake/$tool"
done
chmod +x "$WORK"/fake/*
fake() { env PATH="$WORK/fake:$PATH" NETGUARD_INSTALL_STATE="$WORK/state" NETGUARD_DATA="$WORK/data" NETGUARD_LOG="$WORK/log" "$@"; }
check "installation without reading the sources as root" fake "$ROOT/scripts/install.sh" \
    --prefix "$WORK/prefix" --no-deps --yes --tray no --autostart yes
check "the program is installed" test -x "$WORK/prefix/bin/networkguard-manager"
if ! id -u networkguard >/dev/null 2>&1; then
    check "the account of the sensor is created" grep -q "^useradd --system .*networkguard" "$WORK/privileged"
fi
check "the tray icon starts at login" grep -q -- "--tray" "$HOME/.config/autostart/networkguard-manager.desktop"
if [[ -d /run/systemd/system ]]; then
    check "the service is enabled" grep -qx "systemctl enable --now networkguard-managerd.service" "$WORK/privileged"
fi
UNINSTALL="$WORK/prefix/share/networkguard-manager-linux/uninstall.sh"
cp -r "$WORK/prefix/share/networkguard-manager-linux" "$WORK/installed"

mkdir -p "$WORK/data" "$WORK/data-feeds" "$WORK/log"
: >"$WORK/privileged"
check "removal from the installed script" fake "$UNINSTALL" --yes
check "nothing remains" bash -c '[[ -z "$(find "$1/prefix" "$1/state" -type f 2>/dev/null)" ]]' _ "$WORK"
check "the start at login is disabled" test ! -e "$HOME/.config/autostart/networkguard-manager.desktop"
check "the changes of the system are undone" grep -qx "$WORK/prefix/sbin/networkguard-managerd --release" \
    "$WORK/privileged"
check "the data is deleted" bash -c '[[ ! -e "$1/data" && ! -e "$1/data-feeds" && ! -e "$1/log" ]]' _ "$WORK"
refute "a second removal is refused" fake "$WORK/installed/uninstall.sh" --yes

# ---- Removal with a corrupted journal ----------------------------------------------
simulate() { # simulate: writes a journal with expected and unexpected paths
    mkdir -p "$WORK/state" "$WORK/prefix/bin" "$WORK/prefix/share/networkguard-manager-linux/lib"
    touch "$WORK/prefix/bin/networkguard-manager" "$WORK/prefix/bin/other" "$WORK/precious" \
        "$WORK/prefix/share/networkguard-manager-linux/lib/common.sh"
    cat >"$WORK/state/journal" <<JOURNAL
prefix $WORK/prefix
file $WORK/prefix/bin/networkguard-manager
file $WORK/prefix/share/networkguard-manager-linux/lib/common.sh
file $WORK/prefix/bin/../../precious
file $WORK/precious
file /etc/passwd
file /etc/systemd/system/networkguard-managerd.service
JOURNAL
    : >"$WORK/privileged"
}
simulate
check "removal with unexpected paths" fake "$ROOT/scripts/uninstall.sh" --yes --keep-data
check "installed files are deleted" test ! -e "$WORK/prefix/bin/networkguard-manager"
check "own directories are deleted" test ! -e "$WORK/prefix/share/networkguard-manager-linux"
check "the journal is deleted" test ! -e "$WORK/state"
check "other programs are kept" test -e "$WORK/prefix/bin/other"
check "paths outside the prefix are kept" test -e "$WORK/precious"
refute "system files are kept" grep -q "/etc/passwd" "$WORK/privileged"
refute "--keep-data keeps the data" grep -q "rm -rf -- $WORK/data" "$WORK/privileged"
simulate
check "dry run of the removal" fake "$ROOT/scripts/uninstall.sh" --yes --dry-run
check "the dry run deletes nothing" test -e "$WORK/prefix/bin/networkguard-manager" -a -e "$WORK/state/journal"

printf '%s failures\n' "$FAILURES"
((FAILURES == 0))
