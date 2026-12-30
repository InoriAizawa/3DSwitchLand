#!/bin/bash
# tools/sdcard.sh <name> [--sound]
# Puts together everything the SD card needs in dist/<name>/ (copy its "switch" folder to the top of the card), and
# keeps the matching .elf in dist/<name>-symbols/ for reading crash reports. Without --sound the game starts silent:
# the graphics-only step. It holds the player's own game file and the code made from it: for their own console only.
set -eu
P=$(cd "$(dirname "$0")/.." && pwd); name=$1; sound=${2:-}
out=$P/dist/$name; app=$out/switch/3dnewland
[ ! -e "$out" ] || { echo "$out is there already: choose a new name (a build handed out is never overwritten)"; exit 1; }
rom=$(ls "$P"/.deps/emu/data/sdcard/switch/3dnewland/user/game.3ds)
mkdir -p "$app/user/nl/recomp-android" "$out-symbols"
cp "$P/build-switch/3dnewland.nro" "$app/"
cp "$P/build-switch/3dnewland.elf" "$out-symbols/"
cp "$P"/user/nl/recomp-android/{libnl_aot.so,module.json} "$app/user/nl/recomp-android/"
cp "$rom" "$app/user/game.3ds"
# the shaders the game used in the emulator (which ones, not the console's own code for them): made at the start, before
# they are wanted. In a file of its own: the console keeps its list of those it used itself in pwr_gl_programs.bin, which
# copying a new build over the old one must not replace. Made from the game: like the rest here, not for the repository
[ ! -f "$P/.deps/seen-programs.bin" ] || cp "$P/.deps/seen-programs.bin" "$app/pwr_gl_programs.start.bin"
if [ "$sound" != --sound ]; then
    echo '{ "mute": true }' > "$app/user/graphics-only.json"
    { echo "# graphics only: no sound. Delete the next line to have sound."; echo "PWR_SETTINGS=user/graphics-only.json"; } > "$app/user/env.txt"
fi
{ echo "# the pictures a second in the log every 2 s (else 30)"; echo "PWR_STATS_EVERY=2"; } >> "$app/user/env.txt"
(cd "$out" && find . -type f -exec sha256sum {} +) | tee "$out-symbols/sha256.txt"
du -sh "$out"
