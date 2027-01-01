#!/bin/bash
# tools/pc-reference.sh <seconds> <tag> [NAME=value ...]   the same version on this PC, without a window, to compare with
P=$(cd "$(dirname "$0")/.." && pwd); H=$P/.deps/pc; secs=$1; tag=$2; shift 2
out=$H/runs/$tag; rm -rf "$out"; mkdir -p "$out"; rm -f "$H"/user/logs/*.log "$H"/user/gl-shot-*.ppm
cd "$H" || exit 1
# without a window SDL's contexts share one surface, which EGL gives to one thread: the 3D would quietly be drawn on the CPU,
# which the Switch never does (tools/surfaceless.c). SOFTWARE=1: on the CPU all the same
gl=$H/surfaceless.so; [ "$gl" -nt "$P/tools/surfaceless.c" ] || gcc -O1 -shared -fPIC -o "$gl" "$P/tools/surfaceless.c" -ldl || exit 1
[ -n "$SOFTWARE" ] && gl=
env SDL_VIDEODRIVER=${VIDEO:-offscreen} SDL_AUDIODRIVER=dummy PWR_GL_SHOT_TARGET=1 LD_PRELOAD="$gl" "$@" timeout -k 5 "$secs" "${BIN:-$P/build-pc/3dnewland}" --dump "$P/.deps/emu/data/sdcard/switch/3dnewland/user/game.3ds" --renderer=opengl --fps=30 --scale=1 ${ARGS:-} > "$out/out.txt" 2>&1
echo "exit $?"
grep -q 'using the software renderer' "$out/out.txt" && echo "NOTE: the 3D was drawn on the CPU, not with OpenGL as on the Switch"
cp user/logs/*.log user/gl-shot-*.ppm "$out/" 2>/dev/null
upright=; case " $* " in *" PWR_GL_SHOT_MENU="*) upright=1;; esac   # (with the menu drawn in they come the right way up, without it upside down)
for f in "$out"/*.ppm; do [ -f "$f" ] && python3 -I -c "import sys; from PIL import Image; i=Image.open(sys.argv[1]); i=i if sys.argv[2] else i.transpose(1); i.thumbnail((960,960)); i.save(sys.argv[1][:-3]+'png')" "$f" "$upright" && rm "$f"; done
ls -la "$out"
