#!/bin/bash
# Builds 3DSwitchLand (Super Mario 3D Land for the Switch 1 or the Switch 2) on a Mac, from your own copy of the game.
# Start it in Terminal:  bash build-macos.command        (bash build-macos.command --help shows the options)
#
# This part installs Python, Apple's Rosetta where it is needed, and devkitPro's package manager. tools/switch_build.py
# does the rest. It has to run with the bash 3.2 that macOS comes with.
export NL_STARTED_IN="${NL_STARTED_IN:-$PWD}"  # paths in the options are meant from there
cd "$(dirname "$0")" || exit 1

DOWNLOADS=.deps/downloads
PYTHON=.deps/python/bin/python3
PYTHON_RELEASE="https://github.com/astral-sh/python-build-standalone/releases/download/20261009/cpython-3.12.15%2B20261009"
DEVKITPRO_URL="https://github.com/devkitPro/pacman/releases/download/v6.0.2/devkitpro-pacman-installer.pkg"
DEVKITPRO_SHA256="da74156211cd3d8664ba7fb95544fbc0a2fbef1dd87b1a6bfafb30d2d446cd30"

[ "$(uname -s)" = Darwin ] || { echo "This script is for macOS. On Linux, start build-linux.sh."; exit 1; }
system=$(sw_vers -productVersion)
if [ "${system%%.*}" -lt 13 ]; then
    echo "This needs macOS 13 or newer, and this Mac has macOS $system."
    exit 1
fi
# A Terminal that runs under Rosetta says x86_64 on an Apple processor, too.
if [ "$(sysctl -n hw.optional.arm64 2>/dev/null)" = 1 ]; then
    APPLE_PROCESSOR=yes; PYTHON_KIND=aarch64; PYTHON_SHA256="233f8e15255b3e1d1fd47ea5dd5230dfed803f371138e896e54d98c60ae19f6f"
else
    APPLE_PROCESSOR=; PYTHON_KIND=x86_64; PYTHON_SHA256="fb3187d95334813b88940db0f1ca57b84cedfd552739c3a5771c3ea0e49988c9"
fi

YES=no
ONLY_LOOKING=
for argument in "$@"; do
    case "$argument" in
        --yes) YES=yes ;;
        --help|-h|--check) ONLY_LOOKING=yes ;;
    esac
done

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

# download <address> <file> <sha256> <name>
download() {
    mkdir -p "$DOWNLOADS"
    curl -fL --retry 3 --progress-bar -o "$2" "$1" || stop "$4 could not be downloaded. Check the internet connection and start the script again."
    if [ "$(shasum -a 256 "$2" | cut -d ' ' -f 1)" != "$3" ]; then
        rm -f "$2"
        stop "$4 did not arrive as expected (wrong checksum), so it was deleted. Start the script again."
    fi
}

# Whether programs for Intel processors run here.
intel_programs_run() {
    [ -z "$APPLE_PROCESSOR" ] || arch -x86_64 /usr/bin/true >/dev/null 2>&1
}

# devkitPro's installer names this folder for new windows only.
PATH="$PATH:/usr/local/bin"
export PATH

if [ -z "$ONLY_LOOKING" ]; then
    echo "Super Mario 3D Land for the Switch: first what this Mac needs."
fi

if ! "$PYTHON" -c 'import ctypes, lzma, zipfile' >/dev/null 2>&1; then
    [ -z "$ONLY_LOOKING" ] || stop "Nothing is installed yet. Start the script without options to begin."
    echo
    echo "This script is written in Python. A copy of it (25 MB) goes into the project's own folder .deps."
    agree "Download it now?" || stop "Nothing was downloaded. The build needs Python."
    download "$PYTHON_RELEASE-$PYTHON_KIND-apple-darwin-install_only_stripped.tar.gz" "$DOWNLOADS/python.tar.gz" "$PYTHON_SHA256" "Python"
    rm -rf .deps/python
    tar -xzf "$DOWNLOADS/python.tar.gz" -C .deps && rm -f "$DOWNLOADS/python.tar.gz"
    "$PYTHON" -c 'import ctypes, lzma, zipfile' || stop "The downloaded Python does not run on this Mac. The lines above say why."
fi

if [ -z "$ONLY_LOOKING" ]; then
    if ! intel_programs_run; then
        echo
        echo "devkitPro makes its compiler for Macs with Intel processors. On yours it needs Rosetta, a part of macOS that runs such"
        echo "programs. Apple shows its license; type A and press Enter to agree to it. (The first versions of macOS 27 removed Rosetta, so"
        echo "it can be missing even if you had it before.)"
        agree "Install Rosetta now?" || stop "Nothing was installed. The build needs Rosetta."
        softwareupdate --install-rosetta
        intel_programs_run || stop "Rosetta is still missing, so the compiler cannot run. The lines above say why. Rosetta exists up to macOS 27."
    fi

    if ! command -v dkp-pacman >/dev/null 2>&1; then
        echo
        echo "The compiler for the Switch comes from devkitPro. Its package manager (65 MB) is installed in /opt/devkitpro."
        echo "Your Mac asks for your password for this. Nothing appears while you type it."
        agree "Install it now?" || stop "Nothing was installed. The build needs devkitPro."
        download "$DEVKITPRO_URL" "$DOWNLOADS/devkitpro-pacman-installer.pkg" "$DEVKITPRO_SHA256" "devkitPro's package manager"
        sudo installer -pkg "$DOWNLOADS/devkitpro-pacman-installer.pkg" -target / || stop "devkitPro's package manager could not be installed. The lines above say why."
        rm -f "$DOWNLOADS/devkitpro-pacman-installer.pkg"
        command -v dkp-pacman >/dev/null 2>&1 || stop "devkitPro's package manager is still missing. Restart the Mac, then start the script again."
    fi
fi

exec "$PYTHON" tools/switch_build.py "$@"
