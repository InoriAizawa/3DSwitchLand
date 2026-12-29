#!/bin/bash
# tools/pictures.sh <tag> ...   each run's pictures a second in the opening (its first 45 s), 2-10 s apiece, and the last timings
P=$(cd "$(dirname "$0")/.." && pwd)
for t in "$@"; do L=$(ls "$P"/.deps/emu/runs/$t/*.log); echo "== $t"
awk '/place: the opening/{on=1} on && /pictures a second/{for(i=1;i<=NF;i++)if($i=="pictures")printf "%s ", $(i-1)} END{print ""}' "$L"
awk '/place: the opening/{on=1} on' "$L" | grep 'of command lists' | tail -2 | cut -c26-; grep 'write-backs [0-9]' "$L" | tail -1 | cut -c26-330; done
