#!/bin/bash
# tools/pc-ab.sh <folder>...   compares versions on this PC: each folder has a program (3dnewland) and its libnl_aot.so + module.json. The
# game thread's processor time over the same 30 s of course 1-1 and of the opening, the least of RUNS (3) runs each
P=$(cd "$(dirname "$0")/.." && pwd); U=$P/.deps/pc/user/nl/recomp; mkdir -p "$P/.deps/keep/now"; cp "$U"/* "$P/.deps/keep/now/"
for s in w1-1 opening; do for r in $(seq "${RUNS:-3}"); do for d in "$@"; do
    cp "$d"/libnl_aot.so "$d"/module.json "$U/"; t=ab-$(basename "$d")
    ms=$(STATE=$s BIN=$d/3dnewland "$P/tools/pc-w11.sh" "$t" 2>/dev/null | awk '/== /{ms=$4} /CRASH/{print "CRASH"; exit} ms && /libnl_aot/{if(!d) print ms; d=1}' | tail -1); echo "$s $(basename "$d") $ms"
done; done; done | tee "$P/.deps/ab.txt" | sort | awk '{k=$1" "$2; if(!(k in m)||$3<m[k]) m[k]=$3; a[k]=a[k]" "$3} END{for(k in m) print k": least "m[k]" ms of"a[k]}' | sort
cp "$P"/.deps/keep/now/{libnl_aot.so,module.json} "$U/"
