#!/usr/bin/env python3
"""tools/timeline.py <log> <from s> <to s> [--mean]   a PWR_GX_TIMELINE=1 log's pictures: the game thread's (k0) work and waits, the
GX thread's commands and the VBlanks, in ms from each picture's first trigger. --mean: the averages over that time only"""
import re, sys
f, a, b = sys.argv[1], float(sys.argv[2]), float(sys.argv[3])
text = open(f, errors='replace').read()
ev = []; base = None
for l in text.split('\n'):
    m = re.search(r'\+([\d.]+)\]', l)
    wall = float(m[1]) if m else None
    for m in re.finditer(r'gxt: ([\d.]+) ((?:(?!gxt: ).)*)', l):
        if m[2].strip(): ev.append((float(m[1]), m[2].strip(), wall))
near = sorted(t - w for t, _, w in ev if w and a <= w <= b) or [0]; off = near[len(near) // 2]   # (the log's own clock)
ev = sorted((t - off, e) for t, e, _ in ev)
ev = [(t, e) for t, e in ev if a <= t <= b]
start = None; cmds = []; waits = []; vb = []
for t, e in ev:
    m = re.match(r'start (\d\d) (\w+) (\w+)', e)
    if m: start = (t, m[1], int(m[3], 16)); continue
    m = re.match(r'end (\d\d)', e)
    if m and start and start[1] == m[1]: cmds.append((start[0], t, m[1], start[2])); start = None; continue
    m = re.match(r'k0 back from svc (\w+) \(r0 (\w+)[^,]*, lr (\w+)\) after ([\d.]+) ms', e)
    if m: waits.append((t - float(m[4]) / 1000, t, m[3])); continue
    if e.startswith('vblank'): vb.append((t, e))
big = [c for c in cmds if c[2] == '01' and c[1] - c[0] > .008]   # each picture's main list
if '--mean' not in sys.argv:
    for t, e in sorted([(c[0], 'GX  %s size %5x  %6.2f ms' % (c[2], c[3], (c[1] - c[0]) * 1e3)) for c in cmds if c[1] - c[0] > .0002] +
                       [(w[0], '                                 game waits %6.2f ms (lr %s)' % ((w[1] - w[0]) * 1e3, w[2])) for w in waits] + [(v[0], '                                                                       ' + v[1]) for v in vb]):
        print('%9.2f  %s' % ((t - a) * 1e3, e))
n = max(1, len(big)); d = b - a
print('main lists %d (%.1f a second), their mean %.2f ms; GX busy %.1f%%; game thread waiting %.1f%%' % (len(big), len(big) / d,
      sum(c[1] - c[0] for c in big) / n * 1e3, sum(c[1] - c[0] for c in cmds) / d * 100, sum(w[1] - w[0] for w in waits) / d * 100))
kinds = {}
for c in cmds: kinds.setdefault(c[2], []).append((c[1] - c[0]) * 1e3)
print('  '.join('%s: %d, %.2f ms' % (k, len(v), sum(v) / n) for k, v in sorted(kinds.items())), '(ms a picture)')
