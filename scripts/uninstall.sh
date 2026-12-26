#!/usr/bin/env bash
# Undoes the actions of install.sh, which are recorded in a journal, and the changes
# that the service made to the system. The firewall rules of the administrator are kept.
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/lib/common.sh
source "$SCRIPT_DIR/lib/common.sh"

usage() {
    cat <<'TEXT'
Usage: uninstall.sh [options]

Options:
  --keep-data       Keep the rules, the history and the logs
  --keep-packages   Keep the packages added by the installation
  --yes             Do not ask for a confirmation
  --dry-run         Show the commands without running them
  --help            Show this help
TEXT
}

readonly DATA_DIR="${NETGUARD_DATA:-/var/lib/networkguard-manager}" LOG_DIR="${NETGUARD_LOG:-/var/log/networkguard-manager}"
KEEP_PACKAGES=0
KEEP_DATA=0

parse_arguments() {
    while (($#)); do
        case "$1" in
            --keep-data) KEEP_DATA=1 ;;
            --keep-packages) KEEP_PACKAGES=1 ;;
            --yes | -y) ASSUME_YES=1 ;;
            --dry-run) DRY_RUN=1 ;;
            --help | -h)
                usage
                exit 0 ;;
            *) die "Unknown option: $1 (see --help)" ;;
        esac
        shift
    done
}

# is_safe_path PATH PREFIX: the journal must not lead outside of the prefix. The
# system services only read fixed directories, so these files are listed here.
is_safe_path() {
    [[ "$1" != *"/../"* && "$1" != *"/.." ]] || return 1
    case "$1" in
        "$2"/* | \
            /etc/systemd/system/networkguard-managerd.service | \
            /etc/init.d/networkguard-managerd | \
            /etc/portage/package.use/networkguard-manager-linux | \
            /usr/share/dbus-1/system.d/io.github.thierryg.NetworkGuardManager1.conf | \
            /usr/share/dbus-1/system-services/io.github.thierryg.NetworkGuardManager1.service | \
            /usr/share/polkit-1/actions/io.github.thierryg.networkguardmanager.policy) return 0 ;;
        *) return 1 ;;
    esac
}

stop_program() {
    local prefix="$1" pid
    while IFS= read -r pid; do
        # Only this installation is concerned, not a development build.
        if [[ "$(readlink "/proc/$pid/exe" 2>/dev/null)" == "$prefix/bin/networkguard-manager"* ]]; then
            info "Stopping NetworkGuard Manager"
            run kill "$pid" || true
        fi
    done < <(pgrep -u "$(id -u)" -f "^$prefix/bin/networkguard-manager" 2>/dev/null || true)
}

remove_files() {
    local prefix="$1" file directory
    info "Removing the files"
    while IFS= read -r file; do
        if ! is_safe_path "$file" "$prefix"; then
            warn "Ignoring an unexpected path: $file"
            continue
        fi
        [[ -e "$file" || -L "$file" ]] && run "${SUDO[@]}" rm -f -- "$file"
        # Only the directories named after the application are ours.
        directory="$(dirname -- "$file")"
        while [[ "$directory" == *"/networkguard-manager"* ]]; do
            run "${SUDO[@]}" rmdir -- "$directory" 2>/dev/null || break
            directory="$(dirname -- "$directory")"
        done
    done < <(recorded file)
    if ! compgen -G "$prefix/share/applications/*.desktop" >/dev/null; then
        # The cache was created by the installation and nothing uses it anymore.
        run "${SUDO[@]}" rm -f -- "$prefix/share/applications/mimeinfo.cache"
    elif command -v update-desktop-database >/dev/null; then
        run "${SUDO[@]}" update-desktop-database -q "$prefix/share/applications" 2>/dev/null || true
    fi
}

remove_integration() {
    local file service
    # The settings page can create the same entry after the installation.
    file="${XDG_CONFIG_HOME:-$HOME/.config}/autostart/networkguard-manager.desktop"
    if [[ -e "$file" ]]; then
        info "Disabling the start at login"
        run rm -f -- "$file"
    fi
    while IFS= read -r service; do
        info "Disabling $service"
        if [[ "$INIT_RUNNING" == 1 ]]; then
            as_root systemctl disable --now "$service" || true
        else
            as_root systemctl disable "$service" || true
        fi
    done < <(recorded service)
    while IFS= read -r service; do
        info "Disabling $service at boot"
        # Other programs of the current session can use D-Bus.
        if [[ "$service" == networkguard-managerd && "$INIT_RUNNING" == 1 ]]; then
            as_root rc-service --ifstarted "$service" stop || true
        fi
        as_root rc-update del "$service" default || true
    done < <(recorded openrc)
}

# Removes the firewall rules, the corrections and the SSH notice. This happens after the
# end of the service and before the removal of the program.
release_system() {
    [[ -x "$1/sbin/networkguard-managerd" ]] || return 0
    info "Removing the firewall rules, the corrections and the SSH notice"
    as_root "$1/sbin/networkguard-managerd" --release ||
        warn "Some changes could not be undone. The rules of nftables and iptables disappear at the next boot."
}

remove_data() {
    if [[ "$KEEP_DATA" == 0 ]] &&
        ! ask "Delete the rules, the history and the logs? This cannot be undone." y; then
        KEEP_DATA=1
    fi
    if [[ "$KEEP_DATA" == 1 ]]; then
        info "Keeping the data: a new installation will use them"
        return 0
    fi
    info "Deleting the data"
    as_root rm -rf -- "$DATA_DIR" "$DATA_DIR-feeds" "$LOG_DIR"
}

remove_user() {
    [[ "$KEEP_DATA" == 0 && -n "$(recorded user)" ]] || return 0
    id -u networkguard >/dev/null 2>&1 || return 0
    info "Removing the account networkguard"
    as_root userdel networkguard || warn "The account networkguard could not be removed."
}

remove_recorded_packages() {
    local -a packages=() installed=()
    local package
    mapfile -t packages < <(recorded package)
    ((${#packages[@]})) || return 0
    if [[ "$KEEP_PACKAGES" == 1 ]]; then
        info "Keeping the ${#packages[@]} packages added by the installation"
        return 0
    fi
    mapfile -t installed < <(LC_ALL=C comm -12 <(printf '%s\n' "${packages[@]}" | LC_ALL=C sort -u) \
        <(list_installed_packages))
    ((${#installed[@]})) || return 0
    info "Packages added by the installation:"
    for package in "${installed[@]}"; do
        detail "$package"
    done
    if ask "Remove these ${#installed[@]} packages?" y; then
        remove_packages "${installed[@]}" ||
            warn "Some packages could not be removed."
    fi
}

disable_repositories() {
    local repository
    while IFS= read -r repository; do
        info "Disabling the $repository repository"
        as_root dnf config-manager --set-disabled "$repository" || true
    done < <(recorded repository)
}

remove_preferences() {
    run rm -rf -- "${XDG_CONFIG_HOME:-$HOME/.config}/$APP_ID"
}

main() {
    parse_arguments "$@"
    detect_distribution
    detect_init
    setup_privileges
    set_journal
    [[ -r "$JOURNAL" ]] || die "No installation was found (missing journal: $JOURNAL)."
    local prefix
    prefix="$(recorded prefix | tail -n 1)"
    if [[ -n "$prefix" ]]; then
        info "Removing NetworkGuard Manager from $prefix"
    else
        info "Undoing an incomplete installation"
        prefix=/nonexistent
    fi
    ask "Continue?" y || die "Cancelled."

    stop_program "$prefix"
    remove_integration
    release_system "$prefix"
    remove_data
    remove_user
    remove_recorded_packages
    disable_repositories
    remove_files "$prefix"
    remove_preferences
    if [[ "$INIT_SYSTEM" == systemd && "$INIT_RUNNING" == 1 ]]; then
        as_root systemctl daemon-reload
    fi
    reload_bus
    run "${SUDO[@]}" rm -f -- "$JOURNAL"
    run "${SUDO[@]}" rmdir -- "$STATE_DIR" 2>/dev/null || true
    info "NetworkGuard Manager was removed."
}

main "$@"
exit 0
