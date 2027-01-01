#!/bin/bash
# tools/emulator.sh <nro> <seconds> <tag> [NAME=value ...]
# Runs the Switch build in Ryujinx without a window. The test switches (PWR_...) go into user/env.txt on the emulator's
# SD card; the program's log and pictures are copied to .deps/emu/runs/<tag>/.
#   ARGS="--mute --scale=1"   more start arguments for the game        LAUNCHER=1   start the launcher instead of the game
#   TITLE=1   started as the console starts it: no arguments, the settings there, past the title by itself (without it the
#             title waits: the other tests press their buttons at set times)
#   CS=PWR_X=1   read-backs by the port's own compute shader, as on the console (Ryujinx cannot run it: some pictures
#                come out wrong), in place of the slower glReadPixels
#   In the hand (1280x720), as Wonders Beyond's tests; DOCKED=1: in the dock (1920x1080). The emulator gives neither the
#   console's speed: it has no clocks, its processor and graphics are this PC's.
#   CARD=dist/<name>   a finished SD card folder as it is (a copy; its own program, settings and code), <nro> ignored,
#                      started as the console starts it
set -u
P=$(cd "$(dirname "$0")/.." && pwd); E=$P/.deps/emu; D=$E/data
if [ -n "${CARD:-}" ]; then
    D=$E/data-card; rm -rf "$D"; mkdir -p "$D/sdcard"; cp -r "$E"/data/{Config.json,bis,games,profiles,system} "$D/"
    cp -r "$P/$CARD/switch" "$D/sdcard/"; set -- "$D/sdcard/switch/3dnewland/3dnewland.nro" "${@:2}"; TITLE=1
fi
APP=$D/sdcard/switch/3dnewland; U=$APP/user
nro=$(readlink -f "$1"); secs=$2; tag=$3; shift 3
rom=$(ls "$U"/*.3ds "$U"/*.cci "$U"/*.zcci 2>/dev/null | head -1)
[ -n "$rom" ] || { echo "no game file in $U"; exit 1; }
out=$E/runs/$tag; rm -rf "$out"; mkdir -p "$out" "$U/logs"
if [ -z "${CARD:-}" ]; then
    rm -f "$U"/logs/*.log "$U"/gl-shot-*.ppm "$U/env.txt" "$U/switch-args.txt"
    cp "$nro" "$APP/3dnewland.nro"
    mkdir -p "$U/nl/recomp-android"; cp -u "$P"/user/nl/recomp-android/* "$U/nl/recomp-android/"
fi
[ -n "${TITLE:-}" ] || set -- NL_TITLE_START=0 "$@"
for e in PWR_NX_NO_FONT=1 PWR_GL_SHOT_WIDE=1 ${CS:-PWR_GL_READPIXELS=1} "$@"; do echo "$e"; done >> "$U/env.txt"
if [ -n "${LAUNCHER:-}" ]; then echo --launcher > "$U/switch-args.txt"
elif [ -z "${TITLE:-}" ]; then
    { echo --direct; echo "--game=user/$(basename "$rom")"; for a in ${ARGS:-}; do echo "$a"; done; } > "$U/switch-args.txt"
fi
export SDL_VIDEODRIVER=offscreen SDL_VIDEO_DRIVER=offscreen SDL_AUDIO_DRIVER=dummy SDL_AUDIODRIVER=dummy
timeout -k 5 "$secs" "$E/app/publish/Ryujinx" --no-gui --root-data-dir "$D" --graphics-backend Vulkan \
    $([ -n "${DOCKED:-}" ] || echo --disable-docked-mode) --ignore-missing-services ${EMU:-} "$APP/3dnewland.nro" > "$out/ryujinx.txt" 2>&1
echo "emulator exit $?"
cp "$U"/logs/*.log "$U"/gl-shot-*.ppm "$out/" 2>/dev/null
for f in "$out"/*.ppm; do [ -f "$f" ] && python3 -I -c "import sys; from PIL import Image; (lambda i: i.resize((960,540)) if i.width==1920 else i)(Image.open(sys.argv[1])).save(sys.argv[1][:-3]+'png')" "$f" && rm "$f"; done
ls -la "$out"
