#!/bin/bash
# Builds 3DSwitchLand (Super Mario 3D Land for the Switch 1 or the Switch 2) on Linux, from your own copy of the game.
# Start it in a terminal:  bash build-linux.sh        (bash build-linux.sh --help shows the options)
#
# This part installs Python and devkitPro's package manager, if they are missing. tools/switch_build.py does the rest:
# the other tools, the check, the game, the build and the folder for the SD card.
export NL_STARTED_IN="${NL_STARTED_IN:-$PWD}"  # paths in the options are meant from there
cd "$(dirname "$0")" || exit 1

DEVKITPRO_KEY="BC26F752D25B92CE272E0F44F7FD5492264BB9D0"
DOWNLOADS=.deps/downloads

case "$(uname -s) $(uname -m)" in
    "Linux x86_64"|"Linux aarch64") ;;
    Linux*) echo "This needs a 64-bit Intel, AMD or Arm processor."; exit 1 ;;
    *) echo "This script is for Linux. On Windows start build-windows.bat, on a Mac build-macos.command."; exit 1 ;;
esac

YES=no
ONLY_LOOKING=
for argument in "$@"; do
    case "$argument" in
        --yes) YES=yes ;;
        --help|-h|--check) ONLY_LOOKING=yes ;;
    esac
done
# Set by build-immutable.sh, which asked already.
[ -n "$NL_CONTAINER_FOLDERS" ] && YES=yes

stop() {
    printf '\n%s\n' "$1"
    exit 1
}

agree() {
    [ "$YES" = yes ] && return 0
    local answer
    read -r -p "$1 [Y/n] " answer || return 1
    case "$answer" in ""|y|Y|yes|Yes) return 0 ;; *) return 1 ;; esac
}

as_root() {
    if [ "$(id -u)" = 0 ]; then "$@"
    elif command -v sudo >/dev/null 2>&1; then sudo "$@"
    else stop "Installing needs the administrator, but there is no \"sudo\" here. Install sudo, or start this script as root."
    fi
}

# Systems where programs cannot simply be installed: Silverblue, Bazzite and others with ostree, NixOS, openSUSE's, SteamOS.
read_only_system() {
    if [ -e /run/.containerenv ] || [ -e /.dockerenv ]; then return 1; fi
    [ -e /run/ostree-booted ] || [ -e /etc/NIXOS ] || command -v transactional-update >/dev/null 2>&1 || grep -qs '^ID=steamos' /etc/os-release
}

python_fits() {
    python3 -c 'import sys; sys.exit(sys.version_info < (3, 9))' >/dev/null 2>&1
}

have_devkitpro() {
    command -v dkp-pacman >/dev/null 2>&1 && return 0
    command -v pacman >/dev/null 2>&1 && pacman -Sl dkp-libs >/dev/null 2>&1
}

# devkitPro's steps for Fedora (https://devkitpro.org/wiki/devkitPro_pacman), with Fedora's own pacman.
set_up_on_fedora() {
    local key=$DOWNLOADS/devkitpro.asc settings=/etc/pacman.conf
    as_root dnf install -y pacman || return 1
    mkdir -p "$DOWNLOADS"
    curl -fsSL --retry 3 -o "$key" "https://keyserver.ubuntu.com/pks/lookup?op=get&options=mr&search=0x$DEVKITPRO_KEY" || return 1
    # Only signs the key with exactly this fingerprint, and fails when the download held another one.
    as_root pacman-key --init && as_root pacman-key --add "$key" && as_root pacman-key --lsign-key "$DEVKITPRO_KEY" || return 1
    rm -f "$key"
    as_root pacman -U --needed --noconfirm https://pkg.devkitpro.org/devkitpro-keyring.pkg.tar.zst || return 1
    if ! grep -q '^\[dkp-libs\]' "$settings"; then
        [ -e "$settings.original" ] || as_root cp "$settings" "$settings.original" || return 1
        # Fedora's pacman comes with the sources of Arch Linux, whose packages do not belong on a Fedora system.
        as_root sed -i -e '/^\[core\]/,/^Include/ s/^/#/' -e '/^\[extra\]/,/^Include/ s/^/#/' "$settings" || return 1
        printf '\n[dkp-libs]\nServer = %s\n\n[dkp-linux]\nServer = %s\n' https://pkg.devkitpro.org/packages \
            'https://pkg.devkitpro.org/packages/linux/$arch/' | as_root tee -a "$settings" >/dev/null || return 1
    fi
    as_root pacman -Sy
}

if [ -z "$ONLY_LOOKING" ]; then
    read_only_system && stop "This Linux keeps its system read-only, so nothing can be installed the usual way. Start the script made for that:
  bash build-immutable.sh"

    echo "Super Mario 3D Land for the Switch: first what this computer needs."

    missing=""
    for program in curl tar gzip; do
        command -v "$program" >/dev/null 2>&1 || missing="$missing $program"
    done
    python_fits || missing="$missing python3"
    if ! have_devkitpro && command -v apt-get >/dev/null 2>&1; then
        command -v wget >/dev/null 2>&1 || missing="$missing wget"
        [ -e /etc/ssl/certs/ca-certificates.crt ] || missing="$missing ca-certificates"
    fi
    if [ -n "$missing" ]; then
        if command -v apt-get >/dev/null 2>&1; then installer=apt
        elif command -v dnf >/dev/null 2>&1; then installer=dnf
        else stop "Install these with your system's package manager, then start the script again:$missing"
        fi
        echo
        echo "These small programs are missing:$missing"
        agree "Install them with $installer now?" || stop "Nothing was installed. The build needs them."
        # (without the questions some packages have, such as the time zone: on a small system they would come up here)
        if [ "$installer" = apt ]; then as_root apt-get update && as_root env DEBIAN_FRONTEND=noninteractive apt-get install -y $missing
        else as_root dnf install -y $missing
        fi || stop "Installing them did not work. The lines above say why."
    fi

    if ! have_devkitpro && ! command -v apt-get >/dev/null 2>&1 && command -v dnf >/dev/null 2>&1; then
        echo
        echo "The compiler for the Switch comes from devkitPro. On Fedora its packages are installed with Fedora's pacman program."
        echo "This installs pacman, trusts devkitPro's key and adds devkitPro's two sources to /etc/pacman.conf. The sources of"
        echo "Arch Linux in that file are switched off; the file as it was is kept as /etc/pacman.conf.original."
        agree "Set it up now?" || stop "Nothing was installed. The build needs devkitPro."
        set_up_on_fedora && have_devkitpro || stop "devkitPro's packages could not be set up. The lines above say why. Its own instructions are here:
  https://devkitpro.org/wiki/devkitPro_pacman"
    fi

    if ! have_devkitpro; then
        if ! command -v apt-get >/dev/null 2>&1; then
            stop "The compiler for the Switch comes from devkitPro. On this Linux its package manager has to be set up by hand:
  https://devkitpro.org/wiki/devkitPro_pacman
Do that once, then start this script again."
        fi
        echo
        echo "The compiler for the Switch comes from devkitPro. Its package manager is set up with devkitPro's own script,"
        echo "https://apt.devkitpro.org/install-devkitpro-pacman, which adds devkitPro's source to apt."
        agree "Set it up now?" || stop "Nothing was installed. The build needs devkitPro."
        mkdir -p "$DOWNLOADS"
        wget -q -U "dkp-apt" -O "$DOWNLOADS/install-devkitpro-pacman" https://apt.devkitpro.org/install-devkitpro-pacman ||
            stop "devkitPro's script could not be downloaded. Check the internet connection and start the script again."
        # Its questions ("Do you want to continue?") were answered just now.
        yes 2>/dev/null | as_root env DEBIAN_FRONTEND=noninteractive bash "$DOWNLOADS/install-devkitpro-pacman"
        rm -f "$DOWNLOADS/install-devkitpro-pacman"
        have_devkitpro || stop "devkitPro's package manager could not be set up. The lines above say why."
        # The package manager looks there for the free space; WSL and small systems have no such file.
        [ -e /etc/mtab ] || as_root ln -s /proc/self/mounts /etc/mtab
    fi
fi

python_fits || stop "Python 3.9 or newer is missing. Start this script without --check to install what the build needs."
exec python3 tools/switch_build.py "$@"
