"""missed.py: functions that the list has as a part of the one before: something points to or calls them, but the one before never gets there."""
import bisect, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import the_game, CONFIG
g = the_game()
base, end = int(CONFIG['base'], 16), int(CONFIG['text_end'], 16)
fs = sorted((f.addr, f.size) for f in g.functions if not f.thumb)
starts = [a for a, _ in fs]
known = set(starts) | {f.addr for f in g.functions}
def owner(x):
    i = bisect.bisect_right(starts, x) - 1
    return fs[i] if i >= 0 and x < fs[i][0] + fs[i][1] else None
def target(a, w):
    return a + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4
to = {}
for a in range(base, int(CONFIG['data_end'], 16), 4):
    v = g.u32(a)
    if base <= v < end and not v & 3 and v not in known:
        to.setdefault(v, []).append(('p', a))
    if a < end and v >> 24 & 0xF == 0xB and v >> 28 != 0xF and base <= target(a, v) < end and target(a, v) not in known:
        to.setdefault(target(a, v), []).append(('c', a))
    if a < end and v >> 24 & 0xF == 0xA and v >> 28 != 0xF and base <= target(a, v) < end and target(a, v) not in known and owner(a) != owner(target(a, v)) and owner(a):
        to.setdefault(target(a, v), []).append(('j', a))
def ends(x):
    """Whether what stands before can't go on to here."""
    w = g.u32(x - 4)
    return w == 0xE12FFF1E or w >> 16 == 0xE8BD and w & 0x8000 or w >> 24 == 0xEA or w >> 28 not in (0xE,) or w >> 12 == 0xE59FF
out = []
for x, l in sorted(to.items()):
    o = owner(x)
    if not o:
        continue
    w = g.u32(x)
    if w >> 16 == 0xE92D or (any(k in 'cj' for k, _ in l) and ends(x)) or w == 0xE12FFF1E or ends(x) and w >> 28 == 0xE and g.u32(x + 4) >> 28 == 0xE:
        if not (o[0] <= l[0][1] < o[0] + o[1] and l[0][0] == 'p' and w >> 16 != 0xE92D):
            out.append((x, o, l, w))
for x, o, l, w in out:
    print(f'{x:08X} in {o[0]:08X}+{o[1]:X}', [f'{k}{a:08X}' for k, a in l][:3], f'{w:08X}', 'end' if ends(x) else '-')
print(len(out))
