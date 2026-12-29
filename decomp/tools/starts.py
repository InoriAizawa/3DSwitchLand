"""Finds where every function of the game begins, and accounts for every word of its code: config/functions.tsv.

It starts from what is certain (what calls and tables of pointers name, RedPepper's list, taken over by redpepper.py),
follows the code from each, and takes what nothing reaches for functions nobody names. ARM code only: this game has no Thumb.
"""
import bisect
import json
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')
C = json.load(open(ROOT + '/config/game.json', encoding='utf-8'))
BASE, TEXT_END, RODATA, BSS_END = (int(C[k], 16) for k in ('base', 'text_end', 'rodata', 'bss_end'))
CODE = open(ROOT + '/orig/code.bin', 'rb').read()
W = struct.unpack(f'<{len(CODE) // 4}I', CODE)
N = (TEXT_END - BASE) // 4
NOP = 0xE1A00000
INIT = [int(x, 16) for x in C['init_array']]


def target(i, w):
    return i + 2 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000)


def ends(w):
    """Whether nothing comes after an instruction."""
    return w >> 28 == 14 and (w & 0x0FFFFFF0 == 0x012FFF10 or w & 0x0E108000 == 0x08108000 or w & 0x0C10F000 == 0x0410F000 or
                              w & 0x0DEFF000 == 0x01A0F000 or w & 0x0F000000 == 0x0A000000)


class Walk:
    def __init__(self):
        self.code, self.held, self.calls, self.jumps, self.into = set(), set(), set(), {}, set()

    def follow(self, start):
        """Follows the code from a word on; what is done already isn't done again."""
        todo = [start]
        while todo:
            i, back = todo.pop(), []
            while 0 <= i < N and i not in self.code:
                w, always = W[i], W[i] >> 28 == 14
                self.code.add(i)
                back.append(w)
                k = w >> 25 & 7
                if k == 5 and w >> 28 != 15:
                    t = target(i, w)
                    if w >> 24 & 1:
                        self.calls.add(t)
                    else:
                        self.jumps.setdefault(t, set()).add(i)
                        if abs(t - i) < 0x4000:
                            todo.append(t)
                        else:
                            self.calls.add(t)
                elif w & 0x0F7F0000 == 0x051F0000 or w & 0x0F3F0E00 == 0x0D1F0A00 or w & 0x0F5F00F0 in (0x015F00B0, 0x015F00D0):      # a constant after the code
                    n = w & 0xFFF if k == 2 else (w & 0xFF) * 4 if k == 6 else (w >> 4 & 0xF0) | w & 15
                    j = i + 2 + (n if w >> 23 & 1 else -n) // 4
                    self.held.add(j)
                    if k == 6 and w >> 8 & 1 or k == 0 and w >> 4 & 15 == 13:
                        self.held.add(j + 1)
                    if w & 0x0F7FF000 == 0x051FF000 and 0 <= j < N and BASE <= W[j] < TEXT_END:      # ldr pc, =function
                        self.calls.add((W[j] - BASE) // 4)
                elif w & 0x0FFF0FF0 == 0x008F0000 or w & 0x0FF00010 == 0x07900000 and w >> 16 & 15 == 15 and w >> 12 & 15 == 15:     # a switch
                    n = next((back[j] & 0xFFF for j in range(len(back) - 2, max(len(back) - 14, -1), -1) if back[j] & 0x0FF00000 == 0x03500000), 0)
                    if w >> 12 & 15 == 15:
                        for j in range(i + 2, i + 3 + n):
                            if w >> 26 & 1:
                                self.held.add(j)
                                if j < N and BASE <= W[j] < TEXT_END and abs((W[j] - BASE) // 4 - i) < 0x2000:
                                    todo.append((W[j] - BASE) // 4)
                            else:
                                todo.append(j)
                elif w & 0x0FFF0000 == 0x028F0000:                      # adr: a constant's or a function's address
                    n = w & 0xFF
                    n = (n >> (w >> 7 & 30) | n << 32 - (w >> 7 & 30)) & 0xFFFFFFFF if w >> 7 & 30 else n
                    self.into.add(i + 2 + n // 4)
                if ends(w) and not (i and W[i - 1] & 0x0FFFFFFF == 0x01A0E00F and w & 0x0F000000 != 0x0A000000):       # after mov lr, pc it is a call
                    break
                i += 1


def plausible(i):
    """Whether a word can begin a function: valid ARM that is always done, not a constant."""
    w = W[i]
    return w >> 28 == 14 and w != 0 or w >> 28 < 14 and w & 0x0F000000 == 0x03000000


def main():
    red = json.load(open(ROOT + '/build/redpepper.json')) if os.path.exists(ROOT + '/build/redpepper.json') else {'at': {}}
    listed = {(int(k, 16) - BASE) // 4 for k in red['at']}
    named = {(int(k, 16) - BASE) // 4 for k, v in red['at'].items() if v[2] != 'U'}
    pointers = {(v - BASE) // 4 for v in W[(RODATA - BASE) // 4:] if BASE <= v < TEXT_END and v % 4 == 0}
    # The table of static initializers: each word is how far away one is.
    table = [i for i in range(N) if W[i] >> 31 and BASE <= (BASE + 4 * i + W[i] & 0xFFFFFFFF) < TEXT_END and (W[i] & 3) == 0]
    first = {(4 * i + W[i] & 0xFFFFFFFF) // 4 for i in table if INIT[0] <= BASE + 4 * i < INIT[1]}
    walk, starts, todo, tables = Walk(), {0}, {0} | listed | first, set()
    walk.held |= set(range((INIT[0] - BASE) // 4, (INIT[1] - BASE) // 4))
    while todo:                                                         # from what is certain
        for s in sorted(todo):
            starts.add(s)
            walk.follow(s)
        todo = {t for t in walk.calls if 0 <= t < N} - starts
    # Pointers in the data: a function's, or a place inside one (a switch's), or a number that only looks like it.
    for p in sorted(pointers - starts):
        if p in walk.code or p in walk.held or not plausible(p):
            tables.add(p)
            continue
        starts.add(p)
        walk.follow(p)
    lost, i = [], 0
    while True:
        todo = {t for t in walk.calls if 0 <= t < N} - starts
        for s in todo:
            starts.add(s)
            walk.follow(s)
        if todo:
            continue
        # What nothing names: the first word that no code reaches after some code, and that is no constant.
        found = False
        while i < N:
            if i not in walk.code and i not in walk.held and i not in walk.into and W[i] and plausible(i) and (W[i - 1] == NOP or i - 1 in walk.code or i - 1 in walk.held or not W[i - 1] or i - 1 in walk.into):
                before = len(walk.code)
                walk.follow(i)
                starts.add(i)
                lost.append(i)
                found = len(walk.code) > before
                i += 1
                break
            i += 1
        if not found and i >= N:
            break
    # A start that the code before runs into isn't one, unless something names it.
    order, wrong = sorted(starts), []
    for s in order:
        if s and s - 1 in walk.code and not ends(W[s - 1]) and W[s - 1] != NOP and s not in walk.calls and s not in pointers and s not in named:
            wrong.append(s)
    starts -= set(wrong)
    order = sorted(starts)
    # A function that is jumped into from another's middle, by a condition, may be a part of it.
    inside = [t for t in starts if t in walk.jumps and t not in walk.calls and t not in pointers and t not in named and any(
        bisect.bisect_right(order, j) == bisect.bisect_left(order, t) and W[j] >> 28 != 14 for j in walk.jumps[t])]
    left = [i for i in range(N) if i not in walk.code and i not in walk.held and W[i]]
    print(len(order), 'functions:', len(listed & starts), 'of RedPepper\'s', len(listed), '|', len(set(lost) & starts), 'that nothing names |', len(wrong), 'dropped |',
          len(inside), 'maybe parts of others')
    print(len(walk.code) * 4, 'bytes of code,', len(walk.held - walk.code) * 4, 'of constants,', len(left) * 4, 'unexplained of', N * 4)
    runs, last = [], -9
    for i in left:
        if i != last + 1:
            runs.append([i, 0])
        runs[-1][1] += 1
        last = i
    print('largest unexplained:', [(f'{BASE + 4 * a:08X}', 4 * n) for a, n in sorted(runs, key=lambda r: -r[1])[:12]])
    print('dropped:', [f'{BASE + 4 * a:08X}' for a in wrong][:8], 'maybe parts:', [f'{BASE + 4 * a:08X}' for a in sorted(inside)][:8])
    size = [b - a for a, b in zip(order, order[1:] + [N])]
    print('sizes', {k: sum(lo <= 4 * s < hi for s in size) for k, (lo, hi) in {'<64': (0, 64), '64-256': (64, 256), '256-1K': (256, 1024), '1K-4K': (1024, 4096), '4K+': (4096, 1 << 30)}.items()})
    print('largest', [(f'{BASE + 4 * a:08X}', 4 * s) for s, a in sorted(zip(size, order), reverse=True)[:8]])
    if '--check' not in sys.argv:
        write(zip(order, size))
        # What nothing calls or points to and can't be read as code is a string or a constant.
        import flow
        from game import the_game
        game, bad = the_game(), set()
        for a in order:
            if a not in walk.calls and a not in pointers:
                try:
                    flow.summary(game.at[BASE + 4 * a], game)
                except flow.Hard:
                    bad.add(a)
        print(len(bad), 'strings and constants taken out')
        write((a, s) for a, s in zip(order, size) if a not in bad)


def write(rows):
    with open(ROOT + '/config/functions.tsv', 'w', encoding='utf-8', newline='\n') as f:
        f.writelines(f'{BASE + 4 * a:08X}\t{4 * s}\tA\n' for a, s in rows)


if __name__ == '__main__':
    main()
