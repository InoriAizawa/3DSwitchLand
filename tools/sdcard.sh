#!/bin/bash
# tools/sdcard.sh <name> [switch2]
# Puts together everything the SD card needs in dist/<name>/ (copy its "switch" folder to the top of the card), and
# keeps the matching .elf in dist/<name>-symbols/ for reading crash reports. It holds the player's own game file and the
# code made from it: for their own console only. "switch2": the Switch 2 version (its build in BUILD, .deps/build-switch2
# otherwise; its shaders' lists, tools/vkseed.py, in .deps/seed2).
set -eu
P=$(cd "$(dirname "$0")/.." && pwd); name=$1; kind=${2:-switch}
case $kind in switch) build=${BUILD:-$P/build-switch};; switch2) build=${BUILD:-$P/.deps/build-switch2};; *) echo "switch or switch2, not $kind"; exit 1;; esac
out=$P/dist/$name; app=$out/switch/3dnewland
[ ! -e "$out" ] || { echo "$out is there already: choose a new name (a build handed out is never overwritten)"; exit 1; }
rom=$(ls "$P"/.deps/emu/data/sdcard/switch/3dnewland/user/game.3ds)
mkdir -p "$app/user/nl/recomp-android" "$out-symbols"
cp "$build/3dnewland.nro" "$app/"
cp "$build/3dnewland.elf" "$out-symbols/"
cp "$P"/user/nl/recomp-android/{libnl_aot.so,module.json} "$app/user/nl/recomp-android/"
cp "$rom" "$app/user/game.3ds"
# the shaders the game used in the emulator (which ones, not the console's own code for them): made at the start, before
# they are wanted. In a file of its own: the console keeps its list of those it used itself in pwr_gl_programs.bin, which
# copying a new build over the old one must not replace. Made from the game: like the rest here, not for the repository
if [ "$kind" = switch2 ]; then cp "$P"/.deps/seed2/pwr_{shaders,fragments}.start.bin "$app/"
elif [ -f "$P/.deps/seen-programs.bin" ]; then cp "$P/.deps/seen-programs.bin" "$app/pwr_gl_programs.start.bin"; fi
{ echo "# the pictures a second in the log every 2 s (else 30)"; echo "PWR_STATS_EVERY=2"; } > "$app/user/env.txt"
if [ "$kind" = switch2 ]; then cat >> "$app/user/env.txt" <<'END'
# what a first run on a console is to tell: each frame over 50 ms and what it waited for, the GX thread's work, every
# shader built and how long it took, the threads; the log on the SD card every half second
PWR_HITCH=50
PWR_GX_STATS=1
PWR_VK_PIPE_TRACE=1
PWR_THREAD_LOG=1
PWR_LOG_SYNC=0.5
END
fi
(cd "$out" && find . -type f -exec sha256sum {} +) | tee "$out-symbols/sha256.txt"
du -sh "$out"
