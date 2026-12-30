"""bounds.py: where the list of functions is wrong. Pieces of one function (they jump into each other's middle) and functions
that stand inside another (only pointed to, called or jumped to from elsewhere). Writes build/bounds.json: {join: [[A, B...]], split: [[A, B]]}"""
import bisect, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import the_game, CONFIG, ROOT
g = the_game()
base, end = int(CONFIG['base'], 16), int(CONFIG['text_end'], 16)
fs = sorted((f.addr, f.size) for f in g.functions if not f.thumb)
starts, known = [a for a, _ in fs], {f.addr for f in g.functions}
def owner(x):
    i = bisect.bisect_right(starts, x) - 1
    return i if i >= 0 and x < fs[i][0] + fs[i][1] else None
def target(a, w):
    return a + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4
def code(a):
    """Whether a word is a part of the code, not a constant: whoever uses it as one loads it relative to pc."""
    return a not in consts
consts = set()
for a in range(base, end, 4):
    w = g.u32(a)
    if w & 0x0F7F0000 == 0x051F0000 and w >> 28 != 15:
        consts.add((a + 8 + (w & 0xFFF) * (1 if w >> 23 & 1 else -1)) & ~3)
    elif w & 0x0F3F0E00 == 0x0D1F0A00 and w >> 28 != 15:
        n = a + 8 + (w & 0xFF) * 4 * (1 if w >> 23 & 1 else -1)
        consts.update((n, n + 4) if w >> 8 & 1 else (n,))
refs = {}
for a in range(base, int(CONFIG['data_end'], 16), 4):
    v = g.u32(a)
    if base <= v < end and not v & 3 and (a >= end or a in consts or True):
        refs.setdefault(v, []).append(('p', a))
    if a < end and a not in consts and v >> 28 != 15 and v >> 24 & 0xF in (0xA, 0xB) and base <= target(a, v) < end and owner(a) is not None:
        refs.setdefault(target(a, v), []).append(('c' if v >> 24 & 1 else 'j', a))
def ends(x):
    """Whether what stands before can't go on to here."""
    if x - 4 in consts:
        return True
    w = g.u32(x - 4)
    return w == 0xE12FFF1E or w >> 16 == 0xE8BD and w & 0x8000 or w >> 24 == 0xEA or w == 0xE49DF004
# Pieces of one function.
up = list(range(len(fs)))
def root(i):
    while up[i] != i:
        i = up[i]
    return i
split, odd = [], []
for x, l in sorted(refs.items()):
    o = owner(x)
    if o is None or x in known or x in consts:
        continue
    outside = [(k, a) for k, a in l if k != 'p' and owner(a) != o]
    inside = [(k, a) for k, a in l if k == 'j' and owner(a) == o]
    points = [a for k, a in l if k == 'p']
    push = g.u32(x) >> 16 == 0xE92D or g.u32(x) == 0xE52DE004
    near = [(k, a) for k, a in outside if k == 'j' and abs(owner(a) - o) <= 2]
    if near and not push and not [1 for k, a in outside if (k, a) not in near]:      # into the middle of a neighbor
        for k, a in near:
            i, j = sorted((owner(a), o))
            odd.append((f'{fs[i][0]:08X}', f'{fs[j][0]:08X}', f'{a:08X}->{x:08X}'))
        continue
    if inside or not (outside or points):
        continue
    if push and (outside or points) or outside and ends(x):
        if not outside and not push:
            continue
        split.append((f'{fs[o][0]:08X}', f'{x:08X}', ''.join(k for k, _ in l)[:6], 'end' if ends(x) else 'falls', f'{g.u32(x):08X}'))
join = {}
for a, b, why in odd:
    join.setdefault((a, b), []).append(why)
out = []
for (a, b), why in sorted(join.items()):
    i, j = starts.index(int(a, 16)), starts.index(int(b, 16))
    others = [(k, f'{x:08X}') for q in range(i + 1, j + 1) for k, x in refs.get(fs[q][0], ()) if not (k == 'j' and i <= owner(x) <= j)]
    out.append((a, b, why[:3], others[:4]))
print('JOIN')
for x in out:
    print(*x)
print('SPLIT', len(split))
for x in split:
    print(*x)
json.dump({'join': out, 'split': split}, open(ROOT + '/build/bounds.json', 'w'), indent=0)
