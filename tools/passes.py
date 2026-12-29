#!/usr/bin/env python3
"""tools/passes.py <log>...   the opening's pictures a second in a run made with PWR_STATS_EVERY=2 PWR_HITCH=40, each time it
starts: the first pass (the emulator still translating code) and, with a state saved in the menu before it
(tools/twice.sh), the same scenes again. A run with a state saved within the opening: the second pass from its load"""
import re, sys
for f in sys.argv[1:]:
    on = 0; rates = {1: [], 2: []}; late = {1: [], 2: []}; size = mode = ''; in_opening = second = 0
    for l in open(f, errors='replace'):
        m = re.search(r'\+([\d.]+)\]', l); t = float(m[1]) if m else 0
        if 'video: display' in l: size = re.search(r'screen, (\d+x\d+)', l)[1]
        if 'clocks:' in l: mode = l.strip().split(', ')[-1]
        if re.search(r'state: .*loaded', l, re.I): on = 2 if in_opening else 0; second = 1
        if '[state] place: ' in l:
            in_opening = 'the opening' in l
            if in_opening: on = 2 if second else 1
            if in_opening and second: rates[2].clear(); late[2].clear()   # (from the opening's own start, not the menu)
        m = re.search(r'threads: ([\d.]+) pictures a second', l)
        if m and on: rates[on].append((t, float(m[1])))
        m = re.search(r'hitch: .* took ([\d.]+) ms', l)
        if m and on: late[on].append((t, float(m[1])))
    print('==', f.split('/')[-2], mode, size)
    for k in (1, 2):
        if rates[k]:
            r = [x for _, x in rates[k]]
            print('  pass %d: mean %.1f, lowest %.1f, %d of %d blocks at 29 or more; frames over 40 ms: %d, over 60 ms: %d' % (k, sum(r) / len(r), min(r), sum(x >= 29 for x in r), len(r), len(late[k]), sum(x > 60 for _, x in late[k])))
            print('    ' + ' '.join('%.0f:%.1f' % x for x in rates[k]))
