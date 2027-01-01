#!/bin/bash
# tools/mesa.sh [--stock]
# Builds the Switch's OpenGL driver (Mesa: libEGL.a, libGLESv2.a, libglapi.a) with a shader cache on the SD card, into
# .deps/mesa/prefix (build-switch links it when it is there: repo/native/CMakeLists.txt, NL_SWITCH_MESA). devkitPro's
# package has none: each start makes every shader again (about 100 ms each on the console).
# The recipe is devkitPro's switch-mesa 20.1.0-5 (Mesa 20.1.0-rc3 with its three patches). On top come tools/mesa/*.patch,
# from SwitchWaker (MIT, github.com/centollOS/SwitchWaker, its switch/mesa before 2026-10-09):
#   0001 a clash with the newer newlib    0002 counters for the log    0003 the shader cache, one file    0004 the finished
#   machine code through it
#   --stock   devkitPro's package again, without the cache, into .deps/mesa-stock (to tell the recipe from the patches)
set -euo pipefail
P=$(cd "$(dirname "$0")/.." && pwd); D=$P/.deps/mesa/downloads; V=20.1.0-rc3; W=$P/.deps/mesa; ours=("$P"/tools/mesa/*.patch)
[ "${1:-}" != --stock ] || { W=$P/.deps/mesa-stock; ours=("$P"/tools/mesa/0001-*.patch); }
mkdir -p "$D" "$W"
dkp=https://raw.githubusercontent.com/devkitPro/pacman-packages/f103fe88e37180ecd0b7a9173b52b7580a54f71a/switch/mesa
files="https://archive.mesa3d.org/older-versions/20.x/mesa-$V.tar.xz c90b75ea34302ebde9b81b87c5642fa864c40fe9c4ad34ce0793170c1413168d
$dkp/switch-mesa-20.1.0-5.patch 950f93d3e5b6ae9c5a42c2918623fe9a80d7ee398d92d2e73abec86b62d75916
$dkp/gl_XML.py.patch a9bc326195b3fe29709e079466a8b2162a2ac9409f694eaad5494490155e2dd4
$dkp/glX_XML.py.patch 1475defcdf8600690eaddeee28d8f01310635c1273fb541f668e8789714d36ca"
while read -r url sum; do
    f=$D/${url##*/}; [ -f "$f" ] || { curl -fsSL -o "$f.part" "$url"; mv "$f.part" "$f"; }
    echo "$sum  $f" | sha256sum -c --quiet
done <<< "$files"
# the driver's name in the cache file: another build's cache is thrown away, not read
id=switch-mesa-20.1.0-5+$(cat "$D"/*.patch "${ours[@]}" "$0" | sha256sum | cut -c1-16)
S=$W/mesa-$V
if [ "$(cat "$W/source.stamp" 2>/dev/null)" != "$id" ]; then
    rm -rf "$S" "$W/prefix"; tar -xf "$D/mesa-$V.tar.xz" -C "$W"
    for p in "$D"/switch-mesa-20.1.0-5.patch "$D"/gl_XML.py.patch "$D"/glX_XML.py.patch "${ours[@]}"; do patch -d "$S" -p1 -s -i "$p"; done
    sed -i 's/^from distutils.version import StrictVersion$/StrictVersion = lambda v: tuple(int(x) for x in v.split(".")[:3])/' "$S/meson.build"   # (no distutils since Python 3.12)
    printf '/* tools/mesa.sh: the name of this build of the driver */\n#define MESA_SWITCH_CACHE_ID "%s"\n' "$id" > "$S/include/mesa_switch_cache_id.h"
    echo "$id" > "$W/source.stamp"
fi
cd "$S"
[ -f build/build.ninja ] || /opt/devkitpro/meson-cross.sh switch ../crossfile.txt build -Db_ndebug=true > ../meson.log 2>&1 || { tail -40 ../meson.log; exit 1; }
ninja -C build > ../ninja.log 2>&1 || { grep -A25 '^FAILED' ../ninja.log | cut -c1-400 | head -80; exit 1; }
rm -rf ../install ../prefix; DESTDIR=$W/install ninja -C build install > /dev/null
mkdir ../prefix; mv ../install/opt/devkitpro/portlibs/switch/{lib,include} ../prefix/; rm -rf ../install
mkdir ../prefix/include/nl; [ ! -f include/mesa_switch.h ] || cp include/mesa_switch.h ../prefix/include/nl/
echo "$id" > ../prefix/id.txt; ls -la ../prefix/lib; echo "built $W/prefix ($id)"
