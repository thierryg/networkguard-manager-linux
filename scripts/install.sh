#!/usr/bin/env bash
# Installs NetworkGuard Manager: detects the system, installs the dependencies, builds
# and installs the program, starts the service, then configures the SSH notice, the
# firewall and the tray icon. Every action is recorded in a journal that uninstall.sh
# uses to undo it.
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
SOURCE_DIR="$(dirname -- "$SCRIPT_DIR")"
# shellcheck source=scripts/lib/common.sh
source "$SCRIPT_DIR/lib/common.sh"

usage() {
    cat <<'TEXT'
Usage: scripts/install.sh [options]

Options:
  --prefix DIR      Install in another directory than /usr/local
  --no-deps         Do not install any package
  --ebpf yes|no     Build the eBPF engine, without asking (it needs clang)
  --firewall yes|no Activate the firewall at the end, without asking
  --ssh-notice yes|no  Tell the SSH users that the computer is monitored
  --tray yes|no     Start the tray icon at the end, without asking
  --autostart yes|no  Start the tray icon at login, without asking
  --deps-only       Install the packages, then exit (to develop the program)
  --with-tests      Build and run the tests before installing
  --yes             Accept the default answer to every question
  --dry-run         Show the commands without running them
  --detect          Show the detected system, then exit
  --help            Show this help
TEXT
}

PREFIX=/usr/local
WITH_DEPS=1
GROUPS_WANTED=(build runtime)
EBPF=ask
FIREWALL=ask
SSH_NOTICE=ask
TRAY=ask
AUTOSTART=ask
WITH_TESTS=0
DETECT_ONLY=0
DEPS_ONLY=0
BUILD_DIR=""

parse_arguments() {
    while (($#)); do
        case "$1" in
            --prefix)
                [[ "${2:-}" == /?* && "$2" != *[[:space:]]* ]] ||
                    die "--prefix needs an absolute path without spaces."
                PREFIX="${2%/}"
                shift ;;
            --no-deps) WITH_DEPS=0 ;;
            --tray | --autostart | --ebpf | --firewall | --ssh-notice)
                [[ "${2:-}" == yes || "${2:-}" == no ]] || die "$1 needs yes or no."
                case "$1" in
                    --tray) TRAY="$2" ;;
                    --autostart) AUTOSTART="$2" ;;
                    --ebpf) EBPF="$2" ;;
                    --firewall) FIREWALL="$2" ;;
                    --ssh-notice) SSH_NOTICE="$2" ;;
                esac
                shift ;;
            --deps-only) DEPS_ONLY=1 ;;
            --with-tests) WITH_TESTS=1 ;;
            --yes | -y) ASSUME_YES=1 ;;
            --dry-run) DRY_RUN=1 ;;
            --detect) DETECT_ONLY=1 ;;
            --help | -h)
                usage
                exit 0 ;;
            *) die "Unknown option: $1 (see --help)" ;;
        esac
        shift
    done
}

cleanup() {
    [[ -z "$BUILD_DIR" ]] || rm -rf -- "$BUILD_DIR"
}

on_error() {
    printf 'Error: the installation stopped (%s, line %s).\n' "$1" "$2" >&2
    printf 'Run scripts/uninstall.sh to undo the steps already done.\n' >&2
}

# RHEL, Rocky Linux and AlmaLinux provide Qt 6 headers in optional repositories.
enable_enterprise_repositories() {
    is_enterprise_linux || return 0
    if ! dnf -q repolist --enabled | grep -E '^(crb|codeready-builder)' >/dev/null; then
        info "Enabling the CodeReady Builder repository"
        if [[ "$DISTRO_ID" == rhel ]]; then
            as_root subscription-manager repos --enable \
                "codeready-builder-for-rhel-${DISTRO_VERSION%%.*}-$(uname -m)-rpms"
        else
            package_installed dnf-plugins-core || install_packages dnf-plugins-core
            as_root dnf config-manager --set-enabled crb
            record repository crb
        fi
    fi
    if ! package_installed epel-release; then
        info "Enabling the EPEL repository"
        if [[ "$DISTRO_ID" == rhel ]]; then
            install_packages "https://dl.fedoraproject.org/pub/epel/epel-release-latest-${DISTRO_VERSION%%.*}.noarch.rpm"
        else
            install_packages epel-release
        fi
    fi
}

# Qt needs these USE flags. The desktop profiles already enable them.
configure_portage() {
    [[ "$DISTRO_FAMILY" == gentoo ]] || return 0
    local directory=/etc/portage/package.use
    local flags="dev-qt/qtbase dbus gui network widgets"$'\n'"dev-qt/qttools linguist"
    [[ -e "$directory/$APP_ID" ]] && return 0
    if [[ -f "$directory" ]]; then
        warn "$directory is a file, so it was not modified. Check that it contains: $flags"
        return 0
    fi
    info "Setting USE flags in $directory/$APP_ID"
    if [[ "$DRY_RUN" == 1 ]]; then
        detail "[dry-run] $flags"
        return 0
    fi
    record file "$directory/$APP_ID"
    "${SUDO[@]}" mkdir -p "$directory"
    printf '%s\n' "$flags" | "${SUDO[@]}" tee "$directory/$APP_ID" >/dev/null
}

install_dependencies() {
    if [[ "$WITH_DEPS" == 0 ]]; then
        info "Skipping the packages (--no-deps)"
        return 0
    fi
    if [[ "$DISTRO_FAMILY" == unknown ]]; then
        warn "This distribution is not supported by the automatic installation of packages."
        detail "Install polkit, nftables, iproute2, Python 3, a C++23 compiler, CMake 3.22, Qt 6.2"
        detail "(Widgets, DBus, Network, Svg, Linguist) and SQLite with their headers. clang and libbpf"
        detail "are optional. Then run this script again with --no-deps."
        exit 1
    fi

    # Portage compiles clang during hours, so the default is different there.
    if [[ "$EBPF" == ask ]]; then
        local default=y
        [[ "$DISTRO_FAMILY" == gentoo ]] && default=n
        if ask "Also build the eBPF filtering engine (installs clang and libbpf)?" "$default"; then EBPF=yes; else EBPF=no; fi
    fi
    [[ "$EBPF" == no ]] || GROUPS_WANTED+=(ebpf)

    local before after
    before="$(list_installed_packages)"
    info "Searching for packages"
    enable_enterprise_repositories
    configure_portage
    refresh_packages
    resolve_packages "${GROUPS_WANTED[@]}"
    local entry
    for entry in "${PACKAGES_UNAVAILABLE[@]}"; do
        warn "Not available in the repositories: $entry"
    done
    if ((${#PACKAGES_MISSING[@]} == 0)); then
        detail "Every available dependency is already installed."
    else
        detail "To install: ${PACKAGES_MISSING[*]}"
        ask "Install these ${#PACKAGES_MISSING[@]} packages?" y || die "Cancelled."
        local -a kept
        mapfile -t kept < <(list_kept_configurations)
        record configuration "${kept[@]}"
        install_packages "${PACKAGES_MISSING[@]}"
    fi
    if [[ "$DRY_RUN" == 0 ]]; then
        after="$(list_installed_packages)"
        local -a added
        mapfile -t added < <(LC_ALL=C comm -13 <(printf '%s\n' "$before") <(printf '%s\n' "$after"))
        record package "${added[@]}"
    fi
}

check_build_requirements() {
    detect_build_environment
    [[ "$DRY_RUN" == 1 ]] && return 0
    [[ -n "$CXX_COMPILER" ]] || die "No compiler supports C++23. GCC 12 or later is required."
    version_at_least "$CMAKE_VERSION" 3.22 ||
        die "CMake 3.22 or later is required (found: ${CMAKE_VERSION:-none})."
    version_at_least "$QT_VERSION" 6.2 ||
        die "Qt 6.2 or later is required (found: ${QT_VERSION:-none})."
    local free
    free="$(df -Pm "${TMPDIR:-/tmp}" | awk 'NR == 2 { print $4 }')"
    ((free > 500)) || die "The build needs 500 MB in ${TMPDIR:-/tmp} (available: $free MB)."
}

build_and_install() {
    info "Building with ${CXX_COMPILER:-the default compiler}, $BUILD_JOBS jobs"
    BUILD_DIR="$(mktemp -d)"
    local tests=OFF
    [[ "$WITH_TESTS" == 1 ]] && tests=ON
    run cmake -S "$SOURCE_DIR" -B "$BUILD_DIR" -G "$BUILD_GENERATOR" \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PREFIX" \
        ${CXX_COMPILER:+-DCMAKE_CXX_COMPILER="$CXX_COMPILER"} \
        -DNETGUARD_BUILD_TESTS="$tests" -DNETGUARD_INIT="$INIT_SYSTEM" \
        -DNETGUARD_EBPF="$([[ "$EBPF" == no ]] && echo OFF || echo ON)"
    run cmake --build "$BUILD_DIR" --parallel "$BUILD_JOBS"
    if [[ "$WITH_TESTS" == 1 ]]; then
        run ctest --test-dir "$BUILD_DIR" --parallel "$BUILD_JOBS" --output-on-failure
    fi

    info "Installing in $PREFIX"
    local share="$PREFIX/share/$APP_ID"
    # The sources can be on a file system that root cannot read, such as sshfs or
    # NFS. The user therefore prepares every file in the build directory, and
    # administrator rights are only used to copy from there.
    local stage="$BUILD_DIR/stage" file
    run env DESTDIR="$stage" cmake --install "$BUILD_DIR"
    run install -Dm755 "$SCRIPT_DIR/uninstall.sh" "$stage$share/uninstall.sh"
    run install -Dm644 "$SCRIPT_DIR/lib/common.sh" "$stage$share/lib/common.sh"
    if [[ "$DRY_RUN" == 1 ]]; then
        detail "[dry-run] copy the prepared files to $PREFIX"
    else
        local -a files
        mapfile -t files < <(cd "$stage" && find . -type f | sed 's/^\.//')
        # Record before copying: an interrupted copy can then be undone too.
        record prefix "$PREFIX"
        record file "${files[@]}"
        stop_service
        create_user
        for file in "${files[@]}"; do
            "${SUDO[@]}" install -D -m "$(stat -c %a "$stage$file")" "$stage$file" "$file"
        done
    fi

    if command -v update-desktop-database >/dev/null; then
        run "${SUDO[@]}" update-desktop-database -q "$PREFIX/share/applications" || true
    fi
    if command -v gtk-update-icon-cache >/dev/null && [[ -e "$PREFIX/share/icons/hicolor/index.theme" ]]; then
        run "${SUDO[@]}" gtk-update-icon-cache -qtf "$PREFIX/share/icons/hicolor" || true
    fi
}

# An upgrade replaces the program while it does not run. The firewall stays active meanwhile.
stop_service() {
    [[ "$INIT_RUNNING" == 1 ]] || return 0
    if [[ "$INIT_SYSTEM" == systemd ]] && systemctl is-active --quiet networkguard-managerd.service; then
        as_root systemctl stop networkguard-managerd.service
    elif [[ "$INIT_SYSTEM" == openrc && -e /etc/init.d/networkguard-managerd ]]; then
        as_root rc-service --ifstarted networkguard-managerd stop
    fi
}

# The packets are decoded, and the vulnerabilities downloaded, by an account that owns
# nothing.
create_user() {
    id -u networkguard >/dev/null 2>&1 && return 0
    info "Creating the account networkguard"
    local shell=/usr/sbin/nologin
    [[ -x "$shell" ]] || shell=/sbin/nologin
    record user networkguard
    as_root useradd --system --user-group --no-create-home --home-dir /nonexistent \
        --shell "$shell" --comment "NetworkGuard Manager" networkguard
}

start_service() {
    case "$INIT_SYSTEM" in
        systemd)
            info "Enabling the service"
            record service networkguard-managerd.service
            if [[ "$INIT_RUNNING" == 1 ]]; then
                as_root systemctl daemon-reload
                reload_bus
                as_root systemctl enable --now networkguard-managerd.service
            else
                as_root systemctl enable networkguard-managerd.service
            fi ;;
        openrc)
            info "Enabling the service"
            record openrc networkguard-managerd
            if ! rc-update show default | grep -w dbus >/dev/null; then
                as_root rc-update add dbus default
                record openrc dbus
            fi
            as_root rc-update add networkguard-managerd default
            if [[ "$INIT_RUNNING" == 1 ]]; then
                as_root rc-service --ifstopped dbus start
                reload_bus
                as_root rc-service networkguard-managerd start
            fi ;;
        *)
            warn "No service manager was found. Start $PREFIX/sbin/networkguard-managerd as root at boot." ;;
    esac
    [[ "$INIT_SYSTEM" == none || "$INIT_RUNNING" == 1 ]] ||
        detail "$INIT_SYSTEM is not running here: the protection starts at the next boot."
}

manager() { "${SUDO[@]}" "$PREFIX/bin/networkguard-manager-cli" "$@"; }

ssh_server_installed() { command -v sshd >/dev/null || [[ -x /usr/sbin/sshd ]]; }

# The firewall is never activated without a question: a mistake can cut the access to a
# remote computer. The service undoes the activation when nobody confirms it.
configure_protection() {
    if [[ "$DRY_RUN" == 1 || "$INIT_RUNNING" == 0 ]]; then
        [[ "$FIREWALL" != yes && "$SSH_NOTICE" != yes ]] ||
            detail "Once the service runs: networkguard-manager-cli firewall on, or notice on"
        return 0
    fi
    local attempt
    for ((attempt = 0; attempt < 40; attempt++)); do
        manager status >/dev/null 2>&1 && break
        sleep 0.5
    done
    info "State of the protection"
    if ! manager status; then
        warn "The service does not answer yet. Look at its journal if this lasts."
        return 0
    fi
    if ssh_server_installed; then
        if [[ "$SSH_NOTICE" == ask ]]; then
            if ask "Tell the SSH users, before and after their login, that this computer is monitored?" y; then
                SSH_NOTICE=yes
            else
                SSH_NOTICE=no
            fi
        fi
        [[ "$SSH_NOTICE" == no ]] || manager notice on || warn "The SSH notice could not be installed."
    fi
    if [[ "$FIREWALL" == ask ]]; then
        if ask "Activate the firewall now? Incoming connections will be refused, except SSH if its server is installed." n; then
            FIREWALL=yes
        else
            FIREWALL=no
        fi
    fi
    [[ "$FIREWALL" == yes ]] || return 0
    local -a keep=()
    if ssh_server_installed; then
        local ports
        ports="$("${SUDO[@]}" "$(command -v sshd || echo /usr/sbin/sshd)" -T 2>/dev/null | awk '$1 == "port" { printf "%stcp:%s", sep, $2; sep = "," }')"
        keep=(--keep "${ports:-tcp:22}")
    fi
    manager firewall on "${keep[@]}" || return 0
    if [[ -t 0 ]] && ask "Does your connection still work? Without an answer, the firewall is undone." y; then
        manager firewall confirm
    elif [[ ! -t 0 && "$ASSUME_YES" == 1 ]]; then
        # The option was explicit, and nobody can answer.
        manager firewall confirm
    fi
}

configure_tray() {
    local program="$PREFIX/bin/networkguard-manager"
    if [[ "$DRY_RUN" == 0 ]] && pgrep -u "$(id -u)" -f "^$program( |\$)" >/dev/null 2>&1; then
        warn "An earlier version is still running. Quit it (Ctrl+Q) to use the new one."
    fi
    if [[ "$DESKTOP_NAME" == none && "$TRAY" == ask && "$AUTOSTART" == ask ]]; then
        detail "No desktop session: the tray icon can be enabled later in the settings."
        return 0
    fi
    if [[ "$DESKTOP_NAME" == GNOME ]] && command -v gnome-extensions >/dev/null &&
        ! gnome-extensions list --enabled 2>/dev/null | grep appindicator >/dev/null; then
        warn "GNOME displays tray icons only with the AppIndicator extension:"
        detail "https://extensions.gnome.org/extension/615/appindicator-support/"
    fi

    # Decide first and act afterwards, so that both questions come together.
    if [[ "$TRAY" == ask ]]; then
        if ask "Add NetworkGuard Manager to the system tray now?" y; then TRAY=yes; else TRAY=no; fi
    fi
    if [[ "$AUTOSTART" == ask ]]; then
        if ask "Start the tray icon each time you log in?" y; then AUTOSTART=yes; else AUTOSTART=no; fi
    fi
    if [[ "$AUTOSTART" == yes ]]; then
        local file="${XDG_CONFIG_HOME:-$HOME/.config}/autostart/networkguard-manager.desktop"
        info "Enabling the tray icon at login"
        if [[ "$DRY_RUN" == 0 ]]; then
            mkdir -p "$(dirname "$file")"
            cat >"$file" <<ENTRY
[Desktop Entry]
Type=Application
Name=NetworkGuard Manager
Comment=Network traffic manager (tray icon)
Exec="$program" --tray
Icon=networkguard-manager
Terminal=false
X-GNOME-Autostart-enabled=true
ENTRY
        fi
        record autostart "$file"
    fi
    if [[ "$TRAY" == yes ]]; then
        if [[ "$SESSION_TYPE" == none ]]; then
            warn "No graphical session is available, so the tray icon was not started."
        else
            info "Starting the tray icon"
            if [[ "$DRY_RUN" == 0 ]]; then
                setsid "$program" --tray >/dev/null 2>&1 </dev/null &
            fi
        fi
    fi
}

main() {
    parse_arguments "$@"
    trap cleanup EXIT
    detect_distribution
    detect_desktop
    detect_init
    detect_build_environment
    print_detection
    [[ "$DETECT_ONLY" == 1 ]] && return 0

    trap 'on_error "${BASH_SOURCE[0]##*/}" "$LINENO"' ERR
    setup_privileges
    set_journal
    install_dependencies
    [[ "$DEPS_ONLY" == 0 ]] || return 0
    check_build_requirements
    build_and_install
    start_service
    configure_protection
    configure_tray

    info "NetworkGuard Manager is installed"
    detail "Start it from the application menu, or run: $PREFIX/bin/networkguard-manager"
    detail "To remove it, run: $PREFIX/share/$APP_ID/uninstall.sh"
}

main "$@"
