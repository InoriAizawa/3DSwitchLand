#!/bin/bash
# tools/pc-reference.sh <seconds> <tag> [NAME=value ...]   the same version on this PC, without a window, to compare with
P=$(cd "$(dirname "$0")/.." && pwd); H=$P/.deps/pc; secs=$1; tag=$2; shift 2
out=$H/runs/$tag; rm -rf "$out"; mkdir -p "$out"; rm -f "$H"/user/logs/*.log "$H"/user/gl-shot-*.ppm
cd "$H" || exit 1
env SDL_VIDEODRIVER=${VIDEO:-offscreen} SDL_AUDIODRIVER=dummy PWR_GL_SHOT_TARGET=1 "$@" timeout -k 5 "$secs" "${BIN:-$P/build-pc/3dnewland}" --dump "$P/.deps/emu/data/sdcard/switch/3dnewland/user/game.3ds" --renderer=opengl --fps=30 --scale=1 ${ARGS:-} > "$out/out.txt" 2>&1
echo "exit $?"
cp user/logs/*.log user/gl-shot-*.ppm "$out/" 2>/dev/null
for f in "$out"/*.ppm; do [ -f "$f" ] && python3 -I -c "import sys; from PIL import Image; i=Image.open(sys.argv[1]); i=i.transpose(1); i.thumbnail((960,960)); i.save(sys.argv[1][:-3]+'png')" "$f" && rm "$f"; done
ls -la "$out"
