#!/usr/bin/env bash
# Functions shared by install.sh and uninstall.sh: messages, detection of the
# system, package management and installation journal. This file is sourced.

readonly APP_ID="networkguard-manager-linux"
OS_RELEASE_FILE="${OS_RELEASE_FILE:-/etc/os-release}" # Replaced by the tests.
DRY_RUN="${DRY_RUN:-0}"
ASSUME_YES="${ASSUME_YES:-0}"
SUDO=()

# ---- Messages ---------------------------------------------------------------

info() { printf '==> %s\n' "$*"; }
detail() { printf '    %s\n' "$*"; }
warn() { printf 'Warning: %s\n' "$*" >&2; }
die() {
    printf 'Error: %s\n' "$*" >&2
    exit 1
}

# ask QUESTION DEFAULT(y|n): returns 0 for yes. Uses the default when the
# session is not interactive or when --yes was given.
ask() {
    local question="$1" default="$2" answer hint="[y/N]"
    [[ "$default" == y ]] && hint="[Y/n]"
    if [[ "$ASSUME_YES" == 1 || ! -t 0 ]]; then
        answer="$default"
    else
        read -r -p "$question $hint " answer || answer="$default"
        answer="${answer:-$default}"
    fi
    [[ "$answer" =~ ^[YyOo] ]]
}

# run COMMAND...: executes a command, or displays it in dry-run mode.
run() {
    if [[ "$DRY_RUN" == 1 ]]; then
        printf '    [dry-run]'
        printf ' %q' "$@"
        printf '\n'
    else
        "$@"
    fi
}

# as_root COMMAND...: same as run, with administrator rights.
as_root() { run "${SUDO[@]}" "$@"; }

setup_privileges() {
    if ((EUID == 0)); then
        if [[ -n "${SUDO_USER:-}" && "${SUDO_USER}" != root ]]; then
            die "Run this script as a regular user. It calls sudo only when needed, and the tray icon belongs to you, not to root."
        fi
        SUDO=()
    elif command -v sudo >/dev/null; then
        SUDO=(sudo)
    elif command -v doas >/dev/null; then
        SUDO=(doas)
    else
        SUDO=(false) # Every privileged step then fails with a clear message.
        warn "Neither sudo nor doas is installed. Run this script as root."
    fi
}

# ---- Detection --------------------------------------------------------------

# Sets DISTRO_ID, DISTRO_NAME, DISTRO_VERSION, DISTRO_CODENAME and
# DISTRO_FAMILY (debian, fedora, gentoo or unknown).
detect_distribution() {
    DISTRO_ID=unknown DISTRO_NAME=Linux DISTRO_VERSION="" DISTRO_CODENAME="" DISTRO_FAMILY=unknown
    local key value like="" id
    if [[ -r "$OS_RELEASE_FILE" ]]; then
        # The file is parsed, not sourced: it must not run code.
        while IFS='=' read -r key value; do
            value="${value%\"}" value="${value#\"}"
            value="${value%\'}" value="${value#\'}"
            case "$key" in
                ID) DISTRO_ID="$value" ;;
                ID_LIKE) like="$value" ;;
                PRETTY_NAME) DISTRO_NAME="$value" ;;
                VERSION_ID) DISTRO_VERSION="$value" ;;
                VERSION_CODENAME) DISTRO_CODENAME="$value" ;;
            esac
        done <"$OS_RELEASE_FILE"
    fi
    for id in $DISTRO_ID $like; do
        case "$id" in
            debian | ubuntu | linuxmint) DISTRO_FAMILY=debian ;;
            fedora | rhel | centos) DISTRO_FAMILY=fedora ;;
            gentoo) DISTRO_FAMILY=gentoo ;;
            *) continue ;;
        esac
        break
    done
}

# True for Red Hat Enterprise Linux and its rebuilds, which need extra
# repositories and a newer compiler.
is_enterprise_linux() {
    [[ "$DISTRO_FAMILY" == fedora && "$DISTRO_ID" != fedora ]]
}

# Sets DESKTOP_NAME and SESSION_TYPE. When the variables of the session are
# missing (SSH, console), running processes and installed sessions are used.
detect_desktop() {
    local name="${XDG_CURRENT_DESKTOP:-${DESKTOP_SESSION:-}}" pair
    if [[ -z "$name" ]] && command -v pgrep >/dev/null; then
        for pair in gnome-shell:GNOME plasmashell:KDE cinnamon:X-Cinnamon xfce4-session:XFCE \
            mate-session:MATE lxqt-session:LXQt budgie-panel:Budgie sway:sway Hyprland:Hyprland; do
            if pgrep -u "$(id -u)" -x "${pair%%:*}" >/dev/null 2>&1; then
                name="${pair##*:}"
                break
            fi
        done
    fi
    case "${name,,}" in
        *gnome* | *unity*) DESKTOP_NAME=GNOME ;;
        *kde* | *plasma*) DESKTOP_NAME=KDE ;;
        *cinnamon*) DESKTOP_NAME=Cinnamon ;;
        *xfce*) DESKTOP_NAME=XFCE ;;
        *mate*) DESKTOP_NAME=MATE ;;
        *lxqt*) DESKTOP_NAME=LXQt ;;
        *budgie*) DESKTOP_NAME=Budgie ;;
        "") DESKTOP_NAME=none ;;
        *) DESKTOP_NAME="$name" ;;
    esac
    SESSION_TYPE="${XDG_SESSION_TYPE:-}"
    if [[ -z "$SESSION_TYPE" ]]; then
        if [[ -n "${WAYLAND_DISPLAY:-}" ]]; then
            SESSION_TYPE=wayland
        elif [[ -n "${DISPLAY:-}" ]]; then
            SESSION_TYPE=x11
        else
            SESSION_TYPE=none
        fi
    fi
}

# Sets INIT_SYSTEM (systemd, openrc or none) and INIT_RUNNING (1 when services
# can be started now, which is not the case in a chroot or in a container).
detect_init() {
    INIT_SYSTEM=none INIT_RUNNING=0
    if [[ -d /run/systemd/system ]]; then
        INIT_SYSTEM=systemd INIT_RUNNING=1
    elif [[ -e /run/openrc/softlevel ]]; then
        INIT_SYSTEM=openrc INIT_RUNNING=1
    elif command -v rc-update >/dev/null; then
        INIT_SYSTEM=openrc
    elif command -v systemctl >/dev/null; then
        INIT_SYSTEM=systemd
    fi
}

# compiler_works COMMAND: checks that it compiles C++23 with std::expected.
compiler_works() {
    local compiler="$1" directory status=1
    command -v "$compiler" >/dev/null || return 1
    directory="$(mktemp -d)"
    printf '#include <expected>\nint main() { std::expected<int, int> v = 0; return *v; }\n' \
        >"$directory/test.cpp"
    "$compiler" -std=c++23 -fsyntax-only "$directory/test.cpp" 2>/dev/null && status=0
    rm -rf -- "$directory"
    return "$status"
}

# Sets CXX_COMPILER to the first usable compiler, or to an empty string.
detect_compiler() {
    local candidate
    CXX_COMPILER=""
    for candidate in ${CXX:+"$CXX"} g++ g++-15 g++-14 g++-13 g++-12 \
        /opt/rh/gcc-toolset-{15,14,13,12}/root/usr/bin/g++; do
        if compiler_works "$candidate"; then
            CXX_COMPILER="$(command -v "$candidate")"
            return 0
        fi
    done
    return 1
}

# Sets MACHINE, CPU_COUNT, MEMORY_MB, BUILD_JOBS, CMAKE_VERSION, QT_VERSION and
# BUILD_GENERATOR.
detect_build_environment() {
    MACHINE="$(uname -m)"
    CPU_COUNT="$(nproc 2>/dev/null || echo 1)"
    MEMORY_MB="$(awk '/MemAvailable/ { print int($2 / 1024) }' /proc/meminfo 2>/dev/null || echo 2048)"
    MEMORY_MB="${MEMORY_MB:-2048}"
    # One compiler process needs up to 1.5 GB: too many would exhaust the memory.
    BUILD_JOBS=$((MEMORY_MB / 1536))
    ((BUILD_JOBS > CPU_COUNT)) && BUILD_JOBS="$CPU_COUNT"
    ((BUILD_JOBS < 1)) && BUILD_JOBS=1
    CMAKE_VERSION=""
    if command -v cmake >/dev/null; then
        CMAKE_VERSION="$(cmake --version | awk 'NR == 1 { print $3 }')"
    fi
    local qmake
    QT_VERSION=""
    for qmake in qmake6 qmake-qt6 /usr/lib/qt6/bin/qmake /usr/lib64/qt6/bin/qmake; do
        if command -v "$qmake" >/dev/null; then
            QT_VERSION="$("$qmake" -query QT_VERSION 2>/dev/null || true)"
            break
        fi
    done
    BUILD_GENERATOR="Unix Makefiles"
    if command -v ninja >/dev/null || command -v ninja-build >/dev/null; then
        BUILD_GENERATOR=Ninja
    fi
    detect_compiler || true
}

# version_at_least ACTUAL REQUIRED
version_at_least() {
    [[ -n "$1" && "$(printf '%s\n%s\n' "$2" "$1" | sort -V | head -n 1)" == "$2" ]]
}

print_detection() {
    info "Detected system"
    detail "Distribution : $DISTRO_NAME (family: $DISTRO_FAMILY)"
    detail "Desktop      : $DESKTOP_NAME ($SESSION_TYPE session)"
    if [[ "$INIT_RUNNING" == 1 ]]; then
        detail "Services     : $INIT_SYSTEM"
    else
        detail "Services     : $INIT_SYSTEM (not running)"
    fi
    detail "Machine      : $MACHINE, $CPU_COUNT processors, $MEMORY_MB MB of memory available"
    detail "C++ compiler : ${CXX_COMPILER:-none with C++23 support}"
    detail "CMake        : ${CMAKE_VERSION:-not installed}"
    detail "Qt 6         : ${QT_VERSION:-not installed}"
    detail "Build        : $BUILD_GENERATOR, $BUILD_JOBS parallel jobs"
}

# ---- Packages ---------------------------------------------------------------

# package_list GROUP: prints the packages of a group (build, runtime or ebpf), one per
# line. "a|b" accepts any of the names that is already installed, "a>b" always prefers
# the first name that the distribution has.
package_list() {
    local group="$1"
    case "$DISTRO_FAMILY:$group" in
        debian:build) echo build-essential "g++-14>g++-13>g++-12" cmake ninja-build pkg-config \
            qt6-base-dev "qt6-svg-dev|libqt6svg6-dev" qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
            libgl-dev libsqlite3-dev ;;
        debian:runtime) echo dbus "polkitd|policykit-1" "pkexec|policykit-1" udev kmod procps iproute2 \
            nftables xdg-utils python3 ca-certificates "qt6-svg-plugins|libqt6svg6" \
            "qt6-translations-l10n" ;;
        debian:ebpf) echo clang libbpf-dev ;;

        fedora:build)
            is_enterprise_linux && [[ "${DISTRO_VERSION%%.*}" == 9 ]] &&
                echo "gcc-toolset-14-gcc-c++>gcc-toolset-13-gcc-c++>gcc-toolset-12-gcc-c++"
            echo gcc-c++ cmake "ninja-build|make" pkgconf-pkg-config qt6-qtbase-devel \
                qt6-qtsvg-devel qt6-qttools-devel sqlite-devel ;;
        fedora:runtime) echo dbus polkit systemd-udev kmod procps-ng iproute nftables xdg-utils python3 \
            qt6-qtsvg qt6-qttranslations shadow-utils ;;
        fedora:ebpf) echo clang libbpf-devel ;;

        gentoo:build) echo "dev-build/cmake|dev-util/cmake" "dev-build/ninja|dev-util/ninja" \
            virtual/pkgconfig dev-qt/qtbase dev-qt/qtsvg:6 dev-qt/qttools:6 dev-db/sqlite ;;
        gentoo:runtime) echo sys-apps/dbus sys-auth/polkit sys-apps/kmod sys-apps/iproute2 \
            net-firewall/nftables x11-misc/xdg-utils dev-lang/python app-portage/gentoolkit \
            dev-qt/qttranslations:6 ;;
        gentoo:ebpf) echo llvm-core/clang dev-libs/libbpf ;;
    esac | tr ' ' '\n' | sed '/^$/d'
}

# Refreshes the package index when the package manager does not do it itself.
refresh_packages() {
    [[ "$DISTRO_FAMILY" == debian ]] || return 0
    as_root apt-get update || warn "Some repositories could not be refreshed."
}

package_installed() {
    case "$DISTRO_FAMILY" in
        debian) [[ "$(dpkg-query -W -f '${db:Status-Status}' "$1" 2>/dev/null)" == installed ]] ;;
        fedora) rpm -q --whatprovides "$1" >/dev/null 2>&1 ;;
        gentoo)
            local atom="${1%%:*}"
            compgen -G "/var/db/pkg/${atom}-[0-9]*" >/dev/null ;;
        *) return 1 ;;
    esac
}

package_available() {
    case "$DISTRO_FAMILY" in
        debian)
            # apt reads "g++-14" as a regular expression, so the name is compared.
            LC_ALL=C apt-cache policy "$1" 2>/dev/null | awk -v name="$1:" '
                /^[^ ]/ { current = $0 }
                current == name && $1 == "Candidate:" { found = ($2 != "(none)") }
                END { exit !found }' ;;
        fedora)
            # The first query downloads the index: a network error is retried.
            local found
            found="$(dnf -q repoquery --whatprovides "$1" 2>/dev/null)" ||
                found="$(dnf -q repoquery --whatprovides "$1")" || return 1
            [[ -n "$found" ]] ;;
        # A package that is masked or not marked as stable would stop emerge.
        gentoo) [[ -n "$(portageq best_visible / "$1" 2>/dev/null)" ]] ;;
        *) return 1 ;;
    esac
}

# resolve_packages GROUP...: sets PACKAGES_MISSING and PACKAGES_UNAVAILABLE.
resolve_packages() {
    PACKAGES_MISSING=() PACKAGES_UNAVAILABLE=()
    local group entry name found
    local -a names
    for group in "$@"; do
        while IFS= read -r entry; do
            # A versioned compiler is useless when an installed one is suitable.
            [[ "$entry" == *g++*">"* || "$entry" == *c++*">"* ]] && [[ -n "${CXX_COMPILER:-}" ]] && continue
            IFS='|>' read -r -a names <<<"$entry"
            found=0
            if [[ "$entry" == *">"* ]]; then
                for name in "${names[@]}"; do
                    if package_installed "$name"; then
                        found=1
                    elif package_available "$name"; then
                        PACKAGES_MISSING+=("$name")
                        found=1
                    fi
                    ((found)) && break
                done
                ((found)) || PACKAGES_UNAVAILABLE+=("$entry")
                continue
            fi
            for name in "${names[@]}"; do
                if package_installed "$name"; then
                    found=1
                    break
                fi
            done
            ((found)) && continue
            for name in "${names[@]}"; do
                if package_available "$name"; then
                    PACKAGES_MISSING+=("$name")
                    found=1
                    break
                fi
            done
            ((found)) || PACKAGES_UNAVAILABLE+=("$entry")
        done < <(package_list "$group")
    done
}

install_packages() {
    case "$DISTRO_FAMILY" in
        debian) as_root env DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends "$@" ;;
        fedora) as_root dnf install -y "$@" ;;
        gentoo) as_root emerge --noreplace --quiet-build "$@" ;;
        *) return 1 ;;
    esac
}

# Prints the installed packages. The difference before and after an
# installation also contains the dependencies that were pulled in.
list_installed_packages() {
    case "$DISTRO_FAMILY" in
        debian) dpkg-query -W -f '${db:Status-Status} ${binary:Package}\n' | sed -n 's/^installed //p' ;;
        fedora) rpm -qa --qf '%{NAME}.%{ARCH}\n' ;;
        gentoo) (cd /var/db/pkg && printf '=%s\n' */*) ;;
    esac | LC_ALL=C sort -u
}

# Packages of Debian that were removed earlier without their configuration.
list_kept_configurations() {
    [[ "$DISTRO_FAMILY" == debian ]] || return 0
    dpkg-query -W -f '${db:Status-Status} ${Package}\n' | sed -n 's/^config-files //p'
}

# needed_packages PACKAGE...: prints those that other installed software now needs.
needed_packages() {
    local others capability kept attempt
    local -a remaining=("$@")
    case "$DISTRO_FAMILY" in
        debian)
            others="$(LC_ALL=C apt-get -s remove "$@" 2>/dev/null | awk '/^Remv/ { print $2 }' |
                LC_ALL=C sort -u | LC_ALL=C comm -23 - <(printf '%s\n' "${@%%:*}" | LC_ALL=C sort -u))"
            [[ -n "$others" ]] || return 0
            # shellcheck disable=SC2086 # One package for each word.
            others="$(apt-cache depends --recurse --installed --no-recommends --no-suggests --no-conflicts \
                --no-breaks --no-replaces --no-enhances $others | sed -n 's/^\([a-z0-9][^ ]*\)$/\1/p')"
            for capability in "$@"; do
                if grep -qxF -e "$capability" -e "${capability%%:*}" <<<"$others"; then
                    printf '%s\n' "$capability"
                fi
            done ;;
        fedora)
            # Each kept package can need another one: repeat until nothing is missing.
            for ((attempt = 0; attempt < 30; attempt++)); do
                ((${#remaining[@]})) || return 0
                kept="$(LC_ALL=C rpm -e --test "${remaining[@]}" 2>&1 | sed -n 's/^[[:space:]]*\(.*\) is needed by .*/\1/p' |
                    while IFS= read -r capability; do
                        rpm -q --whatprovides "$capability" --qf '%{NAME}.%{ARCH}\n' || true
                    done | LC_ALL=C sort -u | LC_ALL=C comm -12 - <(printf '%s\n' "${remaining[@]}" | LC_ALL=C sort -u))"
                [[ -n "$kept" ]] || return 0
                printf '%s\n' "$kept"
                mapfile -t remaining < <(printf '%s\n' "${remaining[@]}" | grep -vxF -- "$kept")
            done ;;
    esac
}

# remove_packages PACKAGE...: keeps what something else needs. Portage does it alone.
remove_packages() {
    local needed
    needed="$(needed_packages "$@")"
    if [[ -n "$needed" ]]; then
        warn "Other software now needs these packages, which are kept: ${needed//$'\n'/ }"
        local -a removable=()
        mapfile -t removable < <(printf '%s\n' "$@" | grep -vxF -- "$needed")
        ((${#removable[@]})) || return 0
        set -- "${removable[@]}"
    fi
    case "$DISTRO_FAMILY" in
        debian)
            # Their configuration did not exist before, except when the package had been
            # removed earlier and its files kept.
            local package
            local -a purged=() removed=()
            for package in "$@"; do
                if [[ -n "$(recorded configuration | grep -xF -- "${package%%:*}")" ]]; then
                    removed+=("$package")
                else
                    purged+=("$package")
                fi
            done
            ((${#removed[@]} == 0)) || as_root apt-get remove -y "${removed[@]}"
            ((${#purged[@]} == 0)) || as_root env DEBIAN_FRONTEND=noninteractive apt-get purge -y "${purged[@]}" ;;
        fedora) as_root rpm -e "$@" ;;
        gentoo) as_root emerge --depclean "$@" ;;
        *) return 1 ;;
    esac
}

# ---- Installation journal ---------------------------------------------------

# The journal is separate from the data of the service, which only root can read.
set_journal() {
    STATE_DIR="${NETGUARD_INSTALL_STATE:-/var/lib/networkguard-manager-install}"
    JOURNAL="$STATE_DIR/journal"
}

# record KIND VALUE...: adds lines to the journal at once, so an interrupted
# installation can still be undone.
record() {
    local kind="$1" value
    shift
    (($#)) || return 0
    if [[ "$DRY_RUN" == 1 ]]; then
        return 0
    fi
    "${SUDO[@]}" install -d -m 755 "$STATE_DIR"
    for value in "$@"; do
        if ! grep -qxF -- "$kind $value" "$JOURNAL" 2>/dev/null; then
            printf '%s %s\n' "$kind" "$value"
        fi
    done | "${SUDO[@]}" tee -a "$JOURNAL" >/dev/null
    "${SUDO[@]}" chmod 644 "$JOURNAL"
}

# recorded KIND: prints the recorded values.
recorded() {
    [[ -r "$JOURNAL" ]] || return 0
    sed -n "s/^$1 //p" "$JOURNAL"
}

# D-Bus reads its access policy again. polkit detects its changes alone.
reload_bus() {
    [[ "$INIT_RUNNING" == 1 ]] || return 0
    # Fedora does not install dbus-send with its bus, and OpenRC has no busctl.
    if command -v busctl >/dev/null; then
        as_root busctl call org.freedesktop.DBus / org.freedesktop.DBus ReloadConfig || true
    elif command -v dbus-send >/dev/null; then
        as_root dbus-send --system --type=method_call --dest=org.freedesktop.DBus / \
            org.freedesktop.DBus.ReloadConfig || true
    fi
}
