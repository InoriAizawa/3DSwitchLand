"""The library's functions for texts (include/System/SafeString.hpp), which the compiler puts whole into those that use them:
found in a function's flow and written as calls again.
"""
import collections

import flow
from arm import c, plus
from game import CONFIG

OLD = CONFIG.get('texts') == 'old'                                          # the library's first version
LIMIT, IN, OUT = (0x10000, 'lt', 'ge') if OLD else (0x40000, 'le', 'gt')    # how long a text may be, and how a count is compared with that
CSTR, LENGTH, COPY, APPEND, EQUAL, LENGTH_OF, COPY_N, APPEND_N, COPY_AT, COPY_AT_N, COMPARE, INCLUDE, TRIM, APPEND_ONE, CHOP = (0xD0000030 + 4 * i for i in range(15))      # what stands for their addresses, for they have none
SKIP = ('set', [])


def swap(e, f):
    """An expression with some of its parts replaced, from outside in."""
    x = f(e)
    return x if x is not None else flow.fold((e[0], *(swap(y, f) if isinstance(y, tuple) else y for y in e[1:]))) if e[0] not in ('w', 'c', 'buf', 'r', 's', 'k') else e


def functions():
    """{what stands for its address: a function's declaration}"""
    out = {}
    for d, w, ch in ((0, '', ('int', 1, False, 'char')), (0x100, 'W', ('int', 2, False, 'char16'))):
        text, a = f'sead::{w}SafeString', {'m': '', 'fixed': [], 'static': False, 'virtual': False, 'kind': '', 'const': False, 'inline': True, 'variadic': False, 'file': 'System/SafeString.hpp'}
        other = [('other', ('ref', ('class', text)))]
        out.update({CSTR + d: {**a, 'cls': text, 'name': 'cstr', 'ps': [], 'ret': ('ptr', ch)},
                    LENGTH + d: {**a, 'cls': text, 'name': 'calcLength', 'ps': [], 'ret': ('int', 4, True, 's32')},
                    LENGTH_OF + d: {**a, 'cls': text, 'name': 'calcLength', 'static': True, 'ps': [('string', ('ptr', ch))], 'ret': ('int', 4, True, 's32')},
                    COPY + d: {**a, 'cls': f'sead::{w}BufferedSafeString', 'name': 'copy', 'ps': other, 'fixed': [True], 'ret': ('void',)},
                    APPEND + d: {**a, 'cls': f'sead::{w}BufferedSafeString', 'name': 'append', 'ps': other, 'fixed': [True], 'ret': ('void',)},
                    EQUAL + d: {**a, 'cls': text, 'name': 'isEqual', 'ps': other, 'fixed': [True], 'ret': ('int', 1, False, 'bool')}})
        if OLD:                                                             # these say how much they copied, and may be told how much
            s32, buffered = ('int', 4, True, 's32'), {**a, 'cls': f'sead::{w}BufferedSafeString', 'ret': ('int', 4, True, 's32')}
            at, some = [('at', s32)], [('length', s32)]
            for x, name, ps in ((COPY, 'copy', other), (COPY_N, 'copy', other + some), (APPEND, 'append', other), (APPEND_N, 'append', other + some),
                                (COPY_AT, 'copyAt', at + other), (COPY_AT_N, 'copyAt', at + other + some)):
                out[x + d] = {**buffered, 'name': name, 'ps': ps, 'fixed': [t[0] == 'ref' for _, t in ps]}
            for x, name, ps, what in ((COMPARE, 'isEqual', other + some, a), (INCLUDE, 'include', [('character', ch)], a),
                                      (TRIM, 'trim', some, buffered), (APPEND_ONE, 'append', [('character', ch)], buffered), (CHOP, 'chop', some, buffered)):
                out[x + d] = {**what, 'cls': what.get('cls', text), 'name': name, 'ps': ps, 'fixed': [t[0] == 'ref' for _, t in ps], 'ret': what.get('ret', ('int', 1, False, 'bool'))}
    return out


class Different(Exception):
    """It isn't what it looked like."""


def need(x):
    if not x:
        raise Different
    return x


def parts(e):
    """A sum: {what is in it: how often}, its number under 1."""
    out = collections.Counter()

    def add(e, n):
        if e[0] in ('+', '-') and len(e) == 3:
            add(e[1], n)
            add(e[2], n if e[0] == '+' else -n)
        elif e[0] == 'neg':
            add(e[1], -n)
        elif e[0] == '<<' and e[2][0] == 'c' and e[2][1] < 8:
            add(e[1], n << e[2][1])
        elif e[0] == 'c':
            out[1] += n * ((e[1] ^ 1 << 31) - (1 << 31))
        else:
            out[e] += n
    add(e, 1)
    return {k: v for k, v in out.items() if v}


def total(*l):
    """The sum of several: (how often, parts)..."""
    out = collections.Counter()
    for n, x in l:
        for k, v in x.items():
            out[k] += n * v
    return {k: v for k, v in out.items() if v}


class Finder:
    def __init__(self, w):
        self.w = w
        self.ends = {a for a, f in w.db.at.items() if f['name'] == 'assureTermination' and f['cls'].startswith('sead::')}
        self.tables = {t for t, n in w.db.table.items() if 'SafeString' in n}

    def full(self, e, n=0):
        """A value as far as it is known: through variables that are set once."""
        if e[0] == 'w' and n < 12:
            x = self.w.one(e)
            return self.full(x, n + 1) if x and x[0] in ('w', 'c', 'buf', '+', 'ld') else e
        if e[0] == '+' and n < 12:
            a, b = self.full(e[1], n + 1), self.full(e[2], n + 1)
            if a[0] == 'c':
                a, b = b, a
            return plus(a, b[1]) if b[0] == 'c' else ('+', a, b)
        if e[0] == 'ld' and n < 12:
            return 'ld', e[1], self.full(e[2], n + 1)
        return e

    def test(self, b):
        """(condition, left, right) that a block ends with."""
        if b.term[0] != 'if' or not b.ops or b.ops[-1][0] != 'set':
            return None
        s = {v[1][2]: e for v, e in b.ops[-1][1] if v[1][2][0] == 'F'}
        return (b.term[1], s[('F', 0)], s[('F', 1)]) if len(b.ops[-1][1]) == 2 and ('F', 0) in s and ('F', 1) in s else None

    def ending(self, o):
        """The object, if this asks a text to end itself."""
        if o[0] != 'call' or not o[2]:
            return None
        t = self.full(o[1])
        if t[0] == 'c' and t[1] & ~1 in self.ends or t[0] == 'ld' and t[2][0] == 'c' and t[2][1] - 8 in self.tables:
            return self.full(o[2][0])
        x = self.full(o[2][0])
        return x if t == ('ld', 'w', plus(('ld', 'w', x), 8)) else None

    def length(self, h):
        """The loop that counts a text's characters, from its head: (before, blocks, after, count, text, size of a character)."""
        w, t = self.w, self.test(h)
        if not t or t[0] not in ('eq', 'ne') or self.full(t[2]) != c(0) or any(o[0] != 'set' for o in h.ops):
            return None
        ch = self.known(t[1])
        if ch[0] != 'ld' or ch[1] not in ('u8', 's8', 'u16'):
            return None
        done, step = h.term[2:] if t[0] == 'eq' else h.term[:1:-1]
        s = w.blocks[step]
        u = self.test(s)
        if not u or u[0] not in (IN, OUT) or self.full(u[2]) != c(LIMIT) or len(s.ops) != 2:
            return None
        again, over = s.term[2:] if u[0] == IN else s.term[:1:-1]
        i, wide = u[1], ch[1] == 'u16'
        if again != h.key or s.ops[0] != ('set', [(i, ('+', i, c(1)))]):
            return None
        at = self.known(ch[2])
        step = ('<<', i, c(1)) if wide else i
        p = next((x for x in at[1:] if x != step), None) if at[0] == '+' and step in at[1:] else None
        if p is None:
            return None
        zero, l = w.blocks[over], w.blocks[done]
        v, r = self.test(l), i
        if OLD and not v:
            v, r = self.handed(l, i)
        if v and v[0] in (IN, OUT) and v[1] == i and self.full(v[2]) == c(LIMIT) and len(l.ops) == 1 + (r != i):
            after, z = l.term[2:] if v[0] == IN else l.term[:1:-1]
            if z != over:
                return None
        else:
            return None
        before = [b for b in h.preds if b is not s]
        if len(before) != 1 or len(zero.ops) != 1 or zero.term != ('go', after) or zero.ops[0][0] != 'set' or zero.ops[0][1][0][0] != r or not self.zero(zero.ops[0][1][0][1], zero, 0):
            return None
        if r != i and self.needed([i], [before[0], h, s, l, zero]):
            return None
        return before[0], [h, s, l, zero], after, i, p, wide, r

    def handed(self, b, i):
        """What a block asks that also puts a count into another variable: ((condition, left, right), variable)."""
        flags = [o for o in b.ops if o[0] == 'set' and any(v[1][2][0] == 'F' for v, _ in o[1])]
        others = [o for o in b.ops if o not in flags]
        if b.term[0] != 'if' or len(flags) != 1 or len(others) != 1 or others[0][0] != 'set' or len(others[0][1]) != 1 or others[0][1][0][1] != i:
            return None, i
        s = {v[1][2]: e for v, e in flags[0][1]}
        return ((b.term[1], s['F', 0], s['F', 1]), others[0][1][0][0]) if len(s) == 2 and ('F', 0) in s and ('F', 1) in s else (None, i)

    def zero(self, e, b, n, seen=()):
        """Whether a value is always 0 before operation n of a block. (The first version's functions often share a register that holds one.)"""
        if self.full(e) == c(0):
            return True
        if not OLD or e[0] != 'w' or (e, b.key, n) in seen:
            return OLD and e[0] == 'w'
        seen, todo, been = (*seen, (e, b.key, n)), [(b, n)], set()
        while todo:                                                         # back to all that may have set it
            b, n = todo.pop()
            i = next((i for i in range(n - 1, -1, -1) if e in sets_of(b.ops[i])), None)
            if i is not None:
                if b.ops[i][0] != 'set' or not self.zero(dict(b.ops[i][1])[e], b, i, seen):
                    return False
                continue
            if not b.preds or b.key == self.w.order[0]:
                return False
            todo += [(q, len(q.ops)) for q in b.preds if q.key not in been]
            been |= {q.key for q in b.preds}
        return True

    def needed(self, vs, blocks):
        """Whether any of these is read outside of some blocks."""
        ks = {b.key for b in blocks}
        return any(k not in ks for v in vs for _, k in self.w.uses.get(v, ()))

    def known(self, e):
        """The expression behind a variable that is set once, and nothing deeper."""
        while e[0] == 'w' and (x := self.w.one(e)):
            e = x
        return e

    def equal(self, h):
        """The loop that compares two texts, from its head: (before, blocks, both, yes, no)."""
        w, t = self.w, self.test(h)
        if not t or t[0] not in ('eq', 'ne') or any(o[0] != 'set' for o in h.ops):
            return None
        x, y = self.known(t[1]), self.known(t[2])
        if x[0] != 'ld' or y[0] != 'ld' or x[1] not in ('u8', 's8') or x[2][0] != '+' or y[2][0] != '+':
            return None
        no, on = h.term[2:] if t[0] == 'ne' else h.term[:1:-1]
        m = w.blocks[on]
        u = self.test(m)
        if not u or u[0] not in ('eq', 'ne') or self.full(u[2]) != c(0) or self.known(u[1]) not in (x, y) or any(o[0] != 'set' for o in m.ops):
            return None
        yes, step = m.term[2:] if u[0] == 'eq' else m.term[:1:-1]
        s = w.blocks[step]
        v = self.test(s)
        if not v or v[0] not in (IN, OUT) or self.full(v[2]) != c(LIMIT) or len(s.ops) != 2:
            return None
        again, over = s.term[2:] if v[0] == IN else s.term[:1:-1]
        i = v[1]
        if again != h.key or over != no or s.ops[0] != ('set', [(i, ('+', i, c(1)))]) or i not in x[2][1:] or i not in y[2][1:]:
            return None
        both = [next(a for a in e[2][1:] if a != i) for e in (x, y)]
        before = [b for b in h.preds if b is not s]
        return (before[0], [h, m, s], both, yes, no) if len(before) == 1 else None

    def quiet(self, b, i, j):
        """Nothing between two operations of a block changes memory that isn't on the stack."""
        return all(o[0] == 'set' or o[0] == 'st' and self.full(o[2])[0] == 'buf' or o == SKIP for o in b.ops[i + 1:j])

    def asked(self, b, p, end):
        """(index, object) of the call after which a text was read whose characters start at p."""
        e = self.full(p)
        if e[0] != 'ld' or e[1] != 'w':
            return None
        for i in range(end - 1, -1, -1):
            o = b.ops[i]
            if o[0] == 'set' or o == SKIP:
                continue
            if o[0] == 'st' and self.full(o[2]) != e[2]:
                continue
            x = self.ending(o)
            return (i, x, o[2][0]) if x is not None and plus(x, 4) == e[2] else None
        return None

    def rewrite(self):
        w, some = self.w, True
        while some:
            some = False
            for h in list(w.each()):
                if h.key not in w.blocks:
                    continue
                if hit := self.length(h):
                    b, gone, after, i, p, wide, r = hit
                    k = next((k for k in range(len(b.ops) - 1, -1, -1) if b.ops[k][0] == 'set' and any(x == i for x, _ in b.ops[k][1])), None)
                    if k is None or b.term[0] != 'go' or not self.zero(dict(b.ops[k][1])[i], b, k) or any(o[0] in ('call', 'raw') for o in b.ops[k + 1:]):
                        continue
                    asked = self.asked(b, p, len(b.ops))
                    b.ops[k] = ('set', [x for x in b.ops[k][1] if x[0] != i])
                    if OLD:                                                 # who takes the 0 from there takes one of its own
                        b.ops[k + 1:] = [('set', [(v, swap(e, lambda x: c(0) if x == i else None)) for v, e in o[1]]) if o[0] == 'set' else o for o in b.ops[k + 1:]]
                    if asked:
                        b.ops[asked[0]] = SKIP
                        new = ('call', c(LENGTH + 0x100 * wide), [asked[2]], 1, {('r', 0): r})
                    else:
                        new = ('call', c(LENGTH_OF + 0x100 * wide), [p], 1, {('r', 0): r})
                    b.ops.append(new)
                    b.term, b.cond = ('go', after), None
                    self.leave(gone)
                    some = True
                elif hit := self.equal(h):
                    b, gone, (p, q), yes, no = hit
                    if self.same(b, gone, p, q, yes, no):
                        some = True
        if OLD:
            self.loops()
            self.pieces()
            self.changes()
        else:
            self.copies()
            self.appends()
        self.asks()
        for b in w.each():
            b.ops = [o for o in b.ops if o != SKIP]
        w.scan()

    def leave(self, gone):
        w = self.w
        seen, todo = {w.order[0]}, [w.order[0]]                             # only what is still come to
        while todo:
            for k in w.blocks[todo.pop()].next():
                if k not in seen:
                    seen.add(k)
                    todo.append(k)
        for k in [k for k in w.blocks if k not in seen]:
            del w.blocks[k]
        flow.preds(w.blocks)
        w.order = [k for k in w.order if k in w.blocks]
        w.scan()

    def same(self, b, gone, p, q, yes, no):
        """a.isEqual(b), with the question in front whether both are one."""
        w = self.w
        if b.term != ('go', gone[0].key) or len(b.preds) != 1 or any(o[0] != 'set' for o in b.ops):
            return False
        f = b.preds[0]
        t = self.test(f)
        if not t or t[0] not in ('eq', 'ne') or f.term[2 if t[0] == 'eq' else 3] != yes or f.term[3 if t[0] == 'eq' else 2] != b.key:
            return False
        x, y = self.full(t[1]), self.full(t[2])
        if {x, y} != {self.full(p), self.full(q)} or x[0] != 'ld' or y[0] != 'ld':
            return False
        return self.asked_both(f, x, y, yes, no, EQUAL, [], [b, *gone])

    def asked_both(self, f, x, y, yes, no, what, more, gone):
        """The call instead, if both texts have been asked to end themselves in front of it."""
        calls = []
        for i in range(len(f.ops) - 2, -1, -1):
            o = f.ops[i]
            if (e := self.ending(o)) is not None:
                calls.append((i, e, o))
                if len(calls) == 3:
                    break
            elif o[0] not in ('set', 'st') and o != SKIP or o[0] == 'st' and self.full(o[2])[0] != 'buf' and self.full(o[2])[0] != '+':
                return False
        if len(calls) != 3 or {plus(e, 4) for _, e, _ in calls[:2]} != {x[2], y[2]} or calls[2][1] not in (calls[0][1], calls[1][1]):
            return False
        r = calls[0][2][4][('r', 0)]
        for i, _, _ in calls:
            f.ops[i] = SKIP
        one, two = (o for _, _, o in sorted(calls[:2], key=lambda x: x[1] != calls[2][1]))      # the first call is for the object itself
        ask = f.ops.pop()
        f.ops.append(('call', c(what), [one[2][0], two[2][0], *more], 1, {('r', 0): r}))
        f.ops.append(('set', [(v, r if v[1][2] == ('F', 0) else c(0)) for v, _ in ask[1]]))
        f.term = ('if', 'ne', yes, no)
        flag = {v[1][2]: v for v, _ in ask[1]}
        f.cond = ('cond', 'ne', 'cmp', flag[('F', 0)], flag[('F', 1)])
        self.leave(gone)
        return True

    def live(self, v, k):
        """Whether somebody from a block on reads what a variable holds there."""
        w, todo, been = self.w, [k], {k}
        while todo:
            b, over = w.blocks[todo.pop()], False
            for o in b.ops:
                if any(v in flow.leaves(e, ('w',)) for e in (o[2:] if o[0] == 'copy' else flow.exprs(o))):
                    return True
                if v in sets_of(o):
                    over = True
                    break
            if not over:
                if any(v in flow.leaves(e, ('w',)) for e in (b.cond if isinstance(b.cond, list) else [b.cond] if b.cond else ())):
                    return True
                todo += [t for t in b.next() if t not in been]
                been |= set(b.next())
        return False

    # ---- the first version: loops, told by what they do with a few small texts

    def loop(self, k):
        """The blocks of a loop that only works out values, and where it leads to."""
        w, seen = self.w, [k]
        for x in seen:
            seen += [t for t in w.blocks[x].next() if t not in seen and values(w.blocks[t])] if len(seen) < 60 else []
        back, some = set(), True
        while some:
            new = {x for x in seen if x not in back and any(t == k or t in back for t in w.blocks[x].next())}
            some = bool(new)
            back |= new
        need(k in back and values(w.blocks[k]))
        blocks = [w.blocks[x] for x in seen if x in back]
        return blocks, sorted({t for b in blocks for t in b.next()} - back)

    def loops(self):
        w = self.w
        for h in list(w.each()):
            if h.key in w.blocks and h.term[0] == 'if':
                try:
                    blocks, out = self.loop(h.key)
                    if len(out) == 1:
                        self.uncounted(h, blocks, out[0])
                    elif len(out) == 2 and [x for x in h.preds if x not in blocks] and not self.included(h, blocks, out):
                        self.compared(h, blocks, out)
                except Different:
                    pass

    def characters(self, blocks):
        """Where the texts begin whose characters a loop reads, and whether these are wide."""
        inside, tops, kinds = sets(blocks), set(), set()
        for y in [y for b in blocks for o in b.ops for e in flow.all_exprs(o) for y in flow.walk(e) if y[0] == 'ld']:
            a = self.known(y[2])
            if any(v in inside for v in flow.leaves(a, ('w',))):
                need(y[1] in ('u8', 's8', 'u16') and a[0] == '+')
                tops.add(only(x for x in a[1:] if not any(v in inside for v in flow.leaves(x, ('w',)))))
                kinds.add(y[1] == 'u16')
        return tops, only(kinds)

    def begin(self, h, blocks):
        """The block in front of a loop, and the variable that counts."""
        b = only(x for x in h.preds if x not in blocks)
        need(b.term == ('go', h.key) and all(p in blocks for x in blocks if x is not h for p in x.preds))
        i = only({v for n, o in enumerate(b.ops) if o[0] == 'set' for v, e in o[1] if self.zero(e, b, n)} & sets(blocks))
        need(not self.needed(sets(blocks), [b, *blocks]))
        return b, i

    def uncounted(self, h, blocks, out):
        """calcLength(), of which nobody wants to know the result."""
        tops, wide = self.characters(blocks)
        b, i = self.begin(h, blocks)
        p = only(tops)
        for text in TEXTS:
            t = Trial(self, {self.full(p): 0x1000}, {0x1000: text}, wide)
            t.env[i] = 0
            t.run(h.key, {out})
            need(t.env[i] == (len(text) - 1 if text[-1] == 0 and len(text) <= FEW else FEW))
        asked = need(self.asked(b, p, len(b.ops)))
        b.ops[asked[0]] = SKIP
        b.ops.append(('call', c(LENGTH + 0x100 * wide), [asked[2]], 0, {}))
        b.term, b.cond = ('go', out), None
        self.leave(blocks)

    def included(self, h, blocks, out):
        """include(character)"""
        tops, wide = self.characters(blocks)
        if len(tops) != 1:
            return False
        b, i = self.begin(h, blocks)
        p, inside, found = only(tops), sets(blocks), set()
        for x in blocks:                                                    # what the characters are compared with
            need(x.cond and x.cond[0] == 'cond' and x.cond[2] == 'cmp')
            l = [self.known(e) for e in x.cond[3:5]]
            read = [e for e in l if e[0] == 'ld' and any(v in inside for v in flow.leaves(self.known(e[2]), ('w',)))]
            found |= {e for e in l if e not in read and self.full(e) != c(0)} if len(read) == 1 else set()
        ch = only(found)
        need(not any(v in inside for v in flow.leaves(ch, ('w',))))
        size = next(y[1] for x in blocks for o in x.ops for e in flow.exprs(o) for y in flow.walk(e) if y[0] == 'ld')
        known, ends = self.full(ch), set()
        for n in [known[1]] if known[0] == 'c' else [1, 2, {'s8': -1, 'u8': 0xFF, 'u16': 0xFFFF}[size]]:
            for text in (*TEXTS, [n, 0], [1, n, 0], [1, 2, 3, n, 0], [1, 2, 3, 1, 2, 3, 1, n]):
                t = Trial(self, {self.full(p): 0x1000, known: n, ch: n}, {0x1000: text}, wide)
                t.env[i] = 0
                is_in = any(x == n for x in text[:text.index(0) if 0 in text else FEW][:FEW])
                ends.add((is_in, t.run(h.key, set(out))))
        need(len(ends) == 2)
        yes, no = dict(ends)[True], dict(ends)[False]
        asked = need(self.asked(b, p, len(b.ops)))
        b.ops = [('set', [x for x in o[1] if x[0] != i]) if o[0] == 'set' else o for o in b.ops]
        b.ops[asked[0]] = SKIP
        f0, f1 = h.cond[3:5]
        b.ops += [('call', c(INCLUDE + 0x100 * wide), [asked[2], ch], 1, {('r', 0): i}), ('set', [(f0, i), (f1, c(0))])]
        b.term, b.cond = ('if', 'ne', yes, no), ('cond', 'ne', 'cmp', f0, f1)
        self.leave(blocks)
        return True

    def compared(self, h, blocks, out):
        """isEqual(other, length), with the question in front whether both are one."""
        w, all_, front = self.w, list(blocks), set()
        for x in all_:                                                      # back to that question
            for q in x.preds:
                if q not in all_:
                    if values(q):
                        all_.append(q)
                    else:
                        front.add(q.key)
        f = w.blocks[only(front)]
        t = self.test(f)
        need(t and t[0] in ('eq', 'ne') and not self.needed(sets(all_) - sets([f]), all_))
        yes, start = f.term[2:] if t[0] == 'eq' else f.term[:1:-1]
        x, y = self.full(t[1]), self.full(t[2])
        need(x[0] == y[0] == 'ld' and yes in out and w.blocks[start] in all_)
        no = only(k for k in out if k != yes)
        need({k for q in all_ for k in q.next()} <= {q.key for q in all_} | {yes, no})
        tops, wide = self.characters(blocks)
        need({self.full(e) for e in tops} == {x, y})
        q = w.blocks[start]
        n = only(e for o in q.ops if o[0] == 'set' for v, e in o[1] if v == q.cond[3] and v[1][2][0] == 'F')
        need(self.full(q.cond[4]) == c(LIMIT))
        texts = (*TEXTS, [-1, 0], [1, -1, 0], [1, 2, 4, 0], [1, 2, 3, 1, 2, 3, 1, 1])
        for one in texts:
            for two in texts:
                for many in (-1, 0, 1, 2, 3, FEW - 1, FEW, FEW + 2):
                    t = Trial(self, {x: 0x1000, y: 0x3000, self.full(n): many, n: many}, {0x1000: one, 0x3000: two}, wide)
                    ends = [e[:e.index(0) + 1] if 0 in e else e for e in (one, two)]
                    size = FEW - 1 if many >= FEW else max(many, 0)
                    need(t.run(start, {yes, no}) == (yes if ends[0][:size] == ends[1][:size] else no))
        need(self.asked_both(f, x, y, yes, no, COMPARE + 0x100 * wide, [n], all_))

    # ---- what is done with a buffer: told in the same way

    def changes(self):
        w, some = self.w, True
        while some:
            some = False
            for b in list(w.each()):
                if b.key in w.blocks and b.ops and b.ops[-1][0] == 'call' and b.ops[-1][1] in (c(LENGTH), c(LENGTH + 0x100)) and b.term[0] == 'go':
                    for f in (self.trimmed,) if not b.ops[-1][4] else (self.one_more, self.chopped):
                        try:
                            f(b, b.ops[-1][1] != c(LENGTH))
                            some = True
                            break
                        except Different:
                            pass

    def acts(self, start, end, known, wide, env=()):
        """What some blocks write into a buffer until they come to an end: ({where: what}, whether they counted, the blocks)."""
        t = Trial(self, known, {}, wide)
        t.env.update(env)
        t.run(start, {end})
        return t.stores, t.counted, t.seen

    def trimmed(self, b, wide):
        """trim(length): if (length < size) { if (length < 0) length = 0; buffer[length] = 0; } else calcLength();"""
        f, to, after = only(b.preds), self.known(b.ops[-1][2][0]), b.term[1]
        x = self.full(to)
        need(f.term[0] == 'if' and f.cond and f.cond[2] == 'cmp' and values(b, 1) and not any(v in sets([b]) for v in flow.leaves(to, ('w',))))
        size, s = ('ld', 'w', plus(x, 8)), {v: e for o in f.ops if o[0] == 'set' for v, e in o[1]}
        n = only(e for e in (s.get(v, v) for v in f.cond[3:5]) if self.full(e) != size)
        const, seen = self.full(n)[0] == 'c', set()
        for room in (1, 3, 5):
            for many in [self.full(n)[1]] if const else (-3, -1, 0, 1, 2, 3, 4, 5, 9):
                known = {size: room, ('ld', 'w', plus(x, 4)): 0x1000, **({} if const else {self.full(n): many, n: many})}
                t = Trial(self, known, {}, wide)
                t.sets(f)
                stores, counted, on = self.acts(t.way(f), after, known, wide, t.env)
                need((stores, counted) == (({max(many, 0): 0}, False) if many < room else ({}, True)))
                seen |= on
        self.instead(f, len(f.ops), TRIM + 0x100 * wide, [to, n], after, [self.w.blocks[k] for k in seen])

    def one_more(self, b, wide):
        """append(character): n = calcLength(); if (n < size - 1) { buffer[n] = character; buffer[n + 1] = 0; }"""
        to, n, j = b.ops[-1][2][0], b.ops[-1][4]['r', 0], self.w.blocks[b.term[1]]
        x = self.full(to)
        need(j.term[0] == 'if' and len(j.preds) == 1)
        do = only(k for k in j.term[2:] if self.w.blocks[k].term[0] == 'go' and self.w.blocks[k].term[1] in j.term[2:])
        after = only(k for k in j.term[2:] if k != do)
        ch = only({o[3] for o in self.w.blocks[do].ops if o[0] == 'st' and self.full(o[3]) != c(0)})
        seen = set()
        for room in (1, 3, 5):
            for many in range(7):
                stores, _, on = self.acts(j.key, after, {('ld', 'w', plus(x, 8)): room, ('ld', 'w', plus(x, 4)): 0x1000, self.full(ch): 7, ch: 7}, wide, {n: many})
                need(stores == ({many: 7, many + 1: 0} if many < room - 1 else {}))
                seen |= on
        need(not any(v in sets([self.w.blocks[k] for k in seen]) for v in flow.leaves(ch, ('w',))))
        self.instead(b, len(b.ops) - 1, APPEND_ONE + 0x100 * wide, [to, ch], after, [self.w.blocks[k] for k in seen], [n])

    def chopped(self, b, wide):
        """chop(length): end = calcLength(); if (length >= 0) { if (length > end) length = end; buffer[end - length] = 0; }"""
        to, end, j = b.ops[-1][2][0], b.ops[-1][4]['r', 0], self.w.blocks[b.term[1]]
        x = self.full(to)
        need(j.term[0] == 'if' and j.cond and j.cond[2] == 'cmp' and len(j.preds) == 1 and j.term[1] in ('lt', 'ge'))
        s = {v: e for o in j.ops if o[0] == 'set' for v, e in o[1]}
        n, z = (s.get(v, v) for v in j.cond[3:5])
        need(self.full(z) == c(0) and n[0] == 'w')
        after, seen = j.term[2 if j.term[1] == 'lt' else 3], set()
        for size in range(5):
            for many in (-3, -1, 0, 1, 2, 3, 4, 9):
                stores, _, on = self.acts(j.key, after, {('ld', 'w', plus(x, 4)): 0x1000, self.full(n): many, n: many}, wide, {end: size})
                need(stores == ({size - min(many, size): 0} if many >= 0 else {}))
                seen |= on
        self.instead(b, len(b.ops) - 1, CHOP + 0x100 * wide, [to, n], after, [self.w.blocks[k] for k in seen], [end])

    def instead(self, b, i, what, ps, after, gone, results=()):
        """A call instead of some blocks, if nobody needs what they have worked out."""
        need(b not in gone and not any(self.live(v, after) for v in sets(gone) | set(results)))
        b.ops[i:] = [('call', c(what), ps, 0, {})]
        b.term, b.cond = ('go', after), None
        self.leave(gone)

    # ---- the first version: copy() is  if (this != &from) { clear; copyAt(0, from, length); },  append() is copyAt(-1, ...)

    def pieces(self):
        w, some = self.w, True
        while some:
            some = False
            for b in list(w.each()):
                if b.key in w.blocks and b.ops and b.ops[-1][0] == 'call' and b.ops[-1][1] in (c(LENGTH), c(LENGTH + 0x100)) and b.ops[-1][4] and b.term[0] == 'go':
                    try:
                        Copy(self, b).put()
                        some = True
                    except Different:
                        pass

    def copies(self):
        """to.copy(from) and to.append(from): what is done with a length right after it has been counted."""
        w = self.w
        for b in list(w.each()):
            if b.key not in w.blocks or not b.ops or b.ops[-1][0] != 'call' or b.ops[-1][1] != c(LENGTH) or b.term[0] != 'go':
                continue
            source, n = b.ops[-1][2][0], b.ops[-1][4][('r', 0)]
            j = w.blocks[b.term[1]]
            if len(j.preds) != 1:
                continue
            t = self.test(j)                                                # if (size <= n) n = size - 1;
            if not t or any(o[0] != 'set' for o in j.ops) or n not in t[1:]:
                continue
            size = t[2] if t[1] == n else t[1]
            less = {'le': t[2] == n, 'ge': t[1] == n, 'gt': None, 'lt': None}.get(t[0])
            if not less:
                continue
            cut, on = w.blocks[j.term[2]], w.blocks[j.term[3]]
            if cut.term != ('go', on.key) or len(cut.ops) != 1 or cut.ops[0] != ('set', [(n, ('+', size, c(0xFFFFFFFF)))]) or len(on.preds) != 2:
                continue
            full = self.full(size)
            if full[0] == 'ld' and full[1] == 'w':                          # nothing is in it yet
                to = plus(full[2], -8)
            elif full[0] == 'c':
                to = None
            else:
                continue
            k = [i for i, o in enumerate(on.ops) if o[0] not in ('set',)][:3]
            if len(k) < 3 or self.ending(on.ops[k[0]]) != self.full(source):
                continue
            m, z = on.ops[k[1]], on.ops[k[2]]
            if m[0] != 'call' or m[1][0] != 'c' or w.game.helpers.get(m[1][1] & ~1) != 'copy' or len(m[2]) != 3 or self.known(m[2][2]) != n:
                continue
            start = self.full(m[2][0])
            if to is None:
                to = plus(start, -12)
                if (to[0] != 'buf' or w.solid.get(to[1]) != 12 + (full[1] + 3 & ~3)):
                    continue
            elif start != ('ld', 'w', plus(to, 4)) and not (start == plus(to, 12) and to[0] == 'buf'):
                continue
            if self.full(m[2][1]) != ('ld', 'w', plus(self.full(source), 4)) or z[0] != 'st' or z[1] != 'u8' or self.full(z[3]) != c(0) or self.full(z[2]) != self.full(('+', m[2][0], n)):
                continue
            after = [on.ops[k[2] + 1:], *(x.ops for x in w.each() if x not in (b, j, cut, on))]
            if any(n in flow.leaves(e, ('w',)) for ops in after for o in ops for e in flow.all_exprs(o)):
                continue
            b.ops[-1] = ('call', c(COPY), [to, source], 0, {})
            for i in range(len(b.ops) - 2, -1, -1):                         # right after it was made: with that text from the start
                o = b.ops[i]
                if o[0] == 'call' and o[1][0] == 'c' and o[1][1] >> 24 == 0xD1 and o[2] == [to]:
                    b.ops[i], b.ops[-1] = SKIP, ('call', c(o[1][1] + 0x1000000), [to, source], 0, {})
                    break
                if o[0] != 'set' and not (o[0] == 'call' and o[1][0] == 'c' and o[1][1] >> 28 == 13):
                    break
            rest = [o for o in j.ops[:-1] + on.ops[:k[2]] if o[0] == 'set'] + on.ops[k[2] + 1:]
            on.ops = rest
            b.term = ('go', on.key)
            self.leave([j, cut])

    def appends(self):
        """to.append(from) and to.append(character)."""
        w = self.w
        at = lambda k: w.blocks[k]
        for b in list(w.each()):
            if b.key not in w.blocks or not b.ops or b.ops[-1][0] != 'call' or b.ops[-1][1] != c(LENGTH) or b.term[0] != 'go':
                continue
            to, end = self.full(b.ops[-1][2][0]), b.ops[-1][4][('r', 0)]
            # if (at < 0) at = 0;
            j = at(b.term[1])
            t = self.test(j)
            if len(j.preds) != 1 or not t:
                continue
            here = {end} | {v for o in j.ops if o[0] == 'set' for v, e in o[1] if self.full(e) == end}
            if t[0] in ('lt', 'ge') and self.full(t[2]) == c(0) and t[1] in here:
                zero, on = (at(j.term[2]), at(j.term[3])) if t[0] == 'lt' else (at(j.term[3]), at(j.term[2]))
                if len(zero.ops) != 1 or zero.term != ('go', on.key) or zero.ops[0][0] != 'set' or len(zero.ops[0][1]) != 1 or self.full(zero.ops[0][1][0][1]) != c(0) or len(on.preds) != 2:
                    continue
                start, blocks = zero.ops[0][1][0][0], [j, zero, on]
            else:
                start, on, blocks = None, j, [j]
            if start is None or not on.ops or on.ops[-1][0] != 'call' or on.ops[-1][1] != c(LENGTH) or on.term[0] != 'go' or any(o[0] not in ('set',) for o in j.ops + on.ops[:-1]):
                continue
            source, n = on.ops[-1][2][0], on.ops[-1][4][('r', 0)]
            k = at(on.term[1])
            t = self.test(k)                                                # if (room <= n) n = room - 1;
            if not t or len(k.preds) != 1 or t[0] not in ('le', 'ge') or any(o[0] != 'set' for o in k.ops):
                continue
            room = t[1] if t[0] == 'le' else t[2]
            size = self.known(room)
            if (t[2] if t[0] == 'le' else t[1]) != n or size[0] != '-' or size[2] != start or self.full(size[1]) != ('ld', 'w', plus(to, 8)):
                continue
            cut, go = at(k.term[2]), at(k.term[3])
            if len(cut.ops) != 1 or cut.ops[0] != ('set', [(n, ('+', room, c(0xFFFFFFFF)))]) or cut.term != ('go', go.key) or len(go.preds) != 2:
                continue
            t = self.test(go)                                               # if (n > 0)
            if not t or t[0] not in ('gt', 'le') or t[1] != n or self.full(t[2]) != c(0) or len(go.ops) != 1:
                continue
            do, out = (at(go.term[2]), go.term[3]) if t[0] == 'gt' else (at(go.term[3]), go.term[2])
            t = self.test(do)
            calls = [o for o in do.ops if o[0] != 'set']
            if not t or len(do.preds) != 1 or len(calls) != 2 or self.ending(calls[0]) != self.full(source):
                continue
            m = calls[1]
            if m[1][0] != 'c' or w.game.helpers.get(m[1][1] & ~1) != 'copy' or len(m[2]) != 3 or self.known(m[2][2]) != n or self.full(m[2][1]) != ('ld', 'w', plus(self.full(source), 4)):
                continue
            base = self.known(m[2][0])
            if base[0] != '+' or start not in base[1:] or self.full(next(x for x in base[1:] if x != start)) != ('ld', 'w', plus(to, 4)):
                continue
            if t[0] not in ('gt', 'le') or self.full(t[2]) != end or self.known(t[1]) not in (('+', start, n), ('+', n, start)):
                continue
            last, away = (at(do.term[2]), do.term[3]) if t[0] == 'gt' else (at(do.term[3]), do.term[2])
            if away != out or last.term != ('go', out) or [o[0] for o in last.ops if o[0] != 'set'] != ['st'] or len(last.preds) != 1:
                continue
            z = last.ops[-1]
            if z[0] != 'st' or z[1] != 'u8' or self.full(z[3]) != c(0):
                continue
            gone = [j, *blocks[1:], k, cut, go, do, last]
            inside = {v for x in gone for o in x.ops for v in ([v for v, _ in o[1]] if o[0] == 'set' else o[4].values() if o[0] == 'call' else ())} | {end}
            if any(v in inside for x in w.each() if x not in gone and x is not b for o in x.ops for e in flow.all_exprs(o) for v in flow.leaves(e, ('w',))):
                continue                                                    # something that was worked out in between is needed later
            moved = [o for x in (j, on) for o in x.ops if o[0] == 'set' and any(v in flow.leaves(source, ('w',)) for v, _ in o[1])]
            b.ops[-1:] = [*moved, ('call', c(APPEND), [b.ops[-1][2][0], source], 0, {})]
            b.term = ('go', out)
            self.leave(gone)

    def asks(self):
        """cstr(): a text that is asked to end itself, and then for its first character."""
        w = self.w
        for b in w.each():
            for i, o in enumerate(b.ops):
                if o[0] != 'call' or (x := self.ending(o)) is None:
                    continue
                r, want, some = o[4].get(('r', 0)), ('ld', 'w', plus(x, 4)), False
                if r is None or w.uses.get(r):
                    continue

                def put(e):
                    return r if e[0] == 'ld' and e[1] == 'w' and self.full(e) == want else None
                for j in range(i + 1, len(b.ops)):
                    q = b.ops[j]
                    if q[0] == 'set':
                        new = ('set', [(v, swap(e, put)) for v, e in q[1]])
                    elif q[0] == 'st':
                        new = ('st', q[1], swap(q[2], put), swap(q[3], put))
                    elif q[0] == 'call':
                        new = ('call', swap(q[1], put), [swap(e, put) for e in q[2]], *q[3:])
                    else:
                        break
                    if new != q:
                        b.ops[j], some = new, True
                    if q[0] == 'call' or q[0] == 'st' and self.full(q[2])[0] != 'buf' and self.full(q[2]) == want[2]:
                        break
                if some:
                    b.ops[i] = ('call', c(CSTR + (0x100 if self.wide(o) else 0)), [o[2][0]], 1, {('r', 0): r})

    def wide(self, o):
        return False


FEW = 7                                                                     # what stands for the limit when a loop is tried out
TEXTS = [0], [1, 0], [2, 0], [1, 2, 0], [1, 2, 3, 0], [1, 2, 3, 1, 2, 3, 0], [1, 2, 3, 1, 2, 3, 1, 2, 3, 1]


def only(l):
    l = list(l)
    need(len(l) == 1)
    return l[0]


def values(b, calls=0):
    """Whether a block only works out values (and makes so many calls at its end)."""
    return b.term[0] in ('go', 'if') and all(o[0] == 'set' for o in b.ops[:len(b.ops) - calls])


def sets(blocks):
    """The variables that some blocks set."""
    return {v for b in blocks for o in b.ops for v in ([v for v, _ in o[1]] if o[0] == 'set' else o[4].values() if o[0] == 'call' else ())}


class Trial:
    """Some blocks, run with numbers: what is known already, and texts at their addresses."""

    def __init__(self, finder, known, texts, wide):
        self.finder, self.known, self.one, self.env = finder, known, 1 + wide, {}
        self.memory = {a + i * self.one: n for a, t in texts.items() for i, n in enumerate(t)}
        self.stores, self.counted, self.seen = {}, False, set()

    def value(self, e):
        k = e[0]
        if k == 'w' and e in self.env:
            need(self.env[e] is not None)
            return self.env[e]
        for x in (e, self.finder.full(e)):
            if x in self.known:
                return self.known[x]
        if k == 'c':
            return {0x10000: FEW, 0xFFFF: FEW - 1}.get(e[1], (e[1] ^ 1 << 31) - (1 << 31))
        if k == 'w':
            return self.value(need(self.finder.w.one(e)))
        if k == 'ld':
            need(e[1] in ('u8', 's8', 'u16'))
            v = self.memory.get(self.value(e[2]))
            need(v is not None)
            return v & {'u8': 0xFF, 'u16': 0xFFFF}[e[1]] if e[1] != 's8' else v
        need(k in ('+', '-', '<<', 'neg'))
        a = [self.value(x) for x in e[1:]]
        return -a[0] if k == 'neg' else a[0] + a[1] if k == '+' else a[0] - a[1] if k == '-' else a[0] << a[1]

    def sets(self, b):
        """What a block in front works out, as far as it can be told. (What is known is so at its end.)"""
        for o in b.ops:
            self.set(o)
            self.env.update({v: self.known[v] for v in sets_of(o) if v in self.known})

    def set(self, o):
        new = {}
        for v in sets_of(o):
            try:
                new[v] = self.value(dict(o[1])[v]) if o[0] == 'set' else None
            except Different:
                new[v] = None                                               # it matters only if somebody asks for it
        self.env.update(new)

    def way(self, b):
        if b.term[0] == 'go':
            return b.term[1]
        need(b.term[0] == 'if' and b.cond and b.cond[0] == 'cond' and b.cond[2] == 'cmp')
        x, y = (self.value(e) for e in b.cond[3:5])
        how = {'eq': x == y, 'ne': x != y, 'lt': x < y, 'le': x <= y, 'gt': x > y, 'ge': x >= y}
        need(b.term[1] in how)
        return b.term[2 if how[b.term[1]] else 3]

    def run(self, k, ends):
        for _ in range(200):
            if k in ends:
                return k
            b = self.finder.w.blocks[k]
            self.seen.add(k)
            for o in b.ops:
                if o[0] == 'set':
                    self.set(o)
                elif o[0] == 'st':
                    need(o[1] == ('u8' if self.one == 1 else 'u16'))
                    at = self.value(o[2]) - 0x1000
                    need(at % self.one == 0)
                    self.stores[at // self.one] = self.value(o[3])
                else:
                    need(o[0] == 'call' and o[1] == c(LENGTH + 0x100 * (self.one - 1)) and not o[4])
                    self.counted = True
            k = self.way(b)
        raise Different


def sets_of(o):
    return [v for v, _ in o[1]] if o[0] == 'set' else list(o[4].values()) if o[0] == 'call' else []


class Copy:
    """copyAt() of the first version, from the place on where it has counted what is there."""
    END, AT, N, M = (('k', i) for i in ('end', 'at', 'n', 'm'))             # what is there already, where the text goes, how much is wanted, how much fits

    def __init__(self, finder, b):
        self.finder, self.w, self.b = finder, finder.w, b
        call = b.ops[-1]
        self.wide = call[1] == c(LENGTH + 0x100)
        self.to, self.env, self.gone, self.inside = call[2][0], {call[4]['r', 0]: self.END}, [], {call[4]['r', 0]}
        self.object = finder.full(self.to)
        self.at = self.n = self.text = None
        self.here, self.i = b, len(b.ops)
        self.kept, self.had = {}, {}                                        # what waits on the stack: {where: what}, put there on the way and before
        self.front()
        self.sizes, self.tops = ({('ld', 'w', plus(self.object, n)), self.value(('ld', 'w', ('+', self.to, c(n))))} for n in (8, 4))
        self.bare = None                                                    # a text on the stack whose characters are known at once: (its table, the characters)
        self.shared = []                                                    # blocks where others come, too
        self.read()

    # ---- going along

    def front(self):
        """What the block itself has put into variables that others set, too, and on the stack."""
        for o in self.b.ops[:-1]:
            if o[0] == 'set':
                self.env.update({v: self.value(e) for v, e in o[1] if len(self.w.defs.get(v, ())) > 1})
            elif o[0] == 'st' and o[1] == 'w' and self.stacked(p := self.finder.full(o[2])):
                self.had[p] = self.value(o[3])
            elif o[0] != 'st':
                self.had = {}
                for v in sets_of(o):
                    self.env.pop(v, None)

    def value(self, e, n=0):
        """A value at this point, in terms of those before the call."""
        if e[0] == 'ld' and e[1] == 'w' and ((p := self.finder.full(e[2])) in self.kept or p in self.had and self.stacked(p)):
            return self.kept[p] if p in self.kept else self.had[p]
        if e[0] == 'w':
            if e in self.env:
                return self.env[e]
            x = self.w.one(e) if n < 12 else None
            return self.value(x, n + 1) if x and x[0] in ('w', 'c', 'buf', '+', '-', '<<', 'ld') else e
        return e if e[0] in ('c', 'buf', 'k') else flow.fold((e[0], *(self.value(x, n) if isinstance(x, tuple) else x for x in e[1:])))

    def sets(self):
        """Goes on to the next thing that isn't only a value, or to a question."""
        while True:
            for o in self.here.ops[self.i:]:
                if o[0] == 'set':
                    new = {v: self.value(e) for v, e in o[1]}
                    self.env.update(new)
                    self.inside |= set(new)
                elif o[0] == 'st' and o[1] == 'w' and self.stacked(p := self.finder.full(o[2])):
                    self.kept[p] = self.value(o[3])
                elif o != SKIP:
                    return o
                self.i += 1
            if self.here.term[0] != 'go' or len(self.w.blocks[self.here.term[1]].preds) != 1:
                return None
            self.enter(self.here.term[1], 1)

    def stacked(self, p):
        """Whether something is on the stack, and no part of the texts."""
        at = p if p[0] == 'buf' else p[1]
        return at[0] == 'buf' and not any(p == plus(x, i) for x, n in ((self.object, 12), (self.text and self.finder.full(self.text), 8)) if x for i in range(0, n, 4))

    def enter(self, k, preds):
        self.here, self.i = self.w.blocks[k], 0
        need(len(self.here.preds) == preds)
        self.gone.append(self.here)

    def question(self):
        """What a block ends with: (a, b, where to if a <= b, where to if not)."""
        need(self.sets() is None and self.here.term[0] == 'if' and self.here.term[1] in ('le', 'gt', 'ge', 'lt'))
        t, (_, how, yes, no) = self.here.cond, self.here.term
        need(t and t[:3] == ('cond', how, 'cmp'))
        a, b = self.value(t[3]), self.value(t[4])
        return {'le': (a, b, yes, no), 'gt': (a, b, no, yes), 'ge': (b, a, yes, no), 'lt': (b, a, no, yes)}[how]

    def aside(self, k, on):
        """A block that only sets something and goes on: what it sets."""
        b = self.w.blocks[k]
        need(b.term == ('go', on) and len(b.preds) == 1 and all(o[0] == 'set' or o == SKIP for o in b.ops))
        self.gone.append(b)
        before, out = dict(self.env), {}
        for o in b.ops:
            new = {v: self.value(e) for v, e in o[1]}
            self.env.update(new)
            out.update(new)
        self.env = before
        self.inside |= set(out)
        return out

    def only(self, l):
        l = list(l)
        need(len(l) == 1)
        return l[0]

    # ---- what it does

    def read(self):
        w, zero = self.w, c(0)
        # if (at < 0) { at = end + at + 1; if (at < 0) at = 0; }
        o = self.sets()
        if o is None:
            a, x, on, less = self.question()
            if a == zero and x == self.END:                                 # at is -1
                v = self.only(v for v, x in self.aside(less, on).items() if x == zero and self.env.get(v) == self.END)
                self.at = c(-1)
                self.enter(on, 2)
                self.env[v] = self.AT
            elif a == zero and self.steps(less, on, x):
                pass
            o = self.sets()
        # if (length < 0) length = from.calcLength();
        if o is not None:
            self.count(o)
        else:
            a, x, on, less = self.question()
            if a == zero:
                here = self.here
                self.enter(less, 1)
                v = self.count(need(self.sets()))
                need(self.here.term == ('go', on))
                was = self.env.copy()
                need(self.before(here, v) == x)
                self.n = x
                self.env = was
                self.enter(on, 2)
        # if (at + length >= mBufferSize) length = mBufferSize - at - 1;
        a, x, less, on = self.question()
        full = parts(a)
        need(a in self.sizes or a[0] == 'c')
        found, cuts, b = [], None, w.blocks[on]
        if b.term[0] == 'go' and b.term == w.blocks[less].term and len(b.preds) == 1:      # what fits is handed on, too
            cuts, on = self.aside(less, b.term[1]), b.term[1]
            fits = self.aside(b.key, on)
            self.env.update({v: x if v in cuts else ('k', 'one way') for v, x in fits.items()})
        for v, cut in (self.aside(less, on) if cuts is None else cuts).items():
            at = total((1, full), (-1, parts(cut)), (-1, {1: 1}))
            n = total((1, parts(x)), (-1, at))
            if parts(self.value(v)) == n:
                found.append((v, at, n))
        at, n = need(found)[0][1:]
        need(all(x[1:] == (at, n) for x in found))
        if self.AT in self.env.values():
            need(at == {self.AT: 1})
        else:
            self.at = need(self.single(at))
        if self.N in self.env.values():
            need(n == {self.N: 1})
        else:
            self.n = need(self.single(n))
        self.enter(on, 2)
        self.env.update({v: self.M for v, _, _ in found})
        # if (length <= 0) return 0;
        a, x, out, do = self.question()
        need(a == self.M and x == zero)
        nothing = dict(self.env)
        # memcpy(buffer + at, from.cstr(), length);
        self.enter(do, 1)
        o = need(self.sets())
        top = need(self.asks(o))
        text = self.finder.full(top)
        need(self.text is None or self.finder.full(self.text) == text)
        self.text = self.text or top
        self.i += 1
        o = need(self.sets())
        need(o[0] == 'call' and o[1][0] == 'c' and w.game.helpers.get(o[1][1] & ~1) == 'copy' and len(o[2]) == 3)
        to, from_, n = (parts(self.value(x)) for x in o[2])
        one = 2 if self.wide else 1
        top = [*map(parts, self.tops), parts(plus(self.object, 12))]      # a buffer behind its object is known at once
        there = lambda x: any(total((1, x), (-1, t)) == total((one, at)) for t in top)
        need(there(to) and from_ == parts(self.bare[1] if self.bare else ('ld', 'w', plus(text, 4))) and n == {self.M: one})
        self.inside |= set(o[4].values())
        self.i += 1
        # if (at + length > end) buffer[at + length] = '\0';
        a, x, done, more = self.question()
        end = total((1, at), (1, {self.M: 1}))
        need(parts(a) == end and x == self.END)
        something = dict(self.env)
        o = None
        while o is None:                                                    # another copy may end there, too
            self.enter(more, len(w.blocks[more].preds))
            self.shared.append(self.here)
            o = self.sets()
            more = need(o or self.here.term[0] == 'go') and self.here.term[1]
        need(o[0] == 'st' and o[1] == ('u16' if self.wide else 'u8') and self.value(o[3]) == zero)
        need(any(total((1, parts(self.value(o[2]))), (-1, t)) == total((one, end)) for t in top))
        self.i += 1
        need(self.i == len(self.here.ops) and self.here.term == ('go', done))
        self.leave(out, done, nothing, something)

    def single(self, x):
        """A sum as an expression, if it is one thing."""
        if not x or set(x) == {1}:
            return c(x.get(1, 0))
        return next(iter(x)) if len(x) == 1 and next(iter(x.values())) == 1 else None

    def before(self, b, v):
        """What a variable was before the way divided: count() has given it a new value since."""
        return self.env.get(('was', v)) or need(None)

    def count(self, o):
        """length = from.calcLength(); the variable."""
        text = None
        if o[0] == 'call' and o[1] != c(LENGTH + 0x100 * self.wide):        # where the text is waits on the stack, too
            text, table = need(self.asks(o)), self.finder.full(o[1])        # w[table + 8] is what it calls
            self.i += 1
            o = need(self.sets())
            need(o[0] == 'call' and o[1] == c(LENGTH_OF + 0x100 * self.wide))
            top, x = self.value(o[2][0]), self.finder.full(text)
            if top != ('ld', 'w', plus(x, 4)):
                need(x[0] == 'buf' and not self.kept and table[0] == 'ld' and table[2][0] == 'c' and table[2][1] - 8 in self.finder.tables)
                self.bare = c(table[2][1] - 8), top
        need(o[0] == 'call' and (text or o[1] == c(LENGTH + 0x100 * self.wide)) and self.i == len(self.here.ops) - 1 and self.here.term[0] == 'go')
        v = o[4]['r', 0]
        self.env['was', v] = self.value(v)
        self.text, self.env[v] = text or self.value(o[2][0]), self.N
        self.inside.add(v)
        self.i += 1
        return v

    def asks(self, o):
        """The text that is asked to end itself."""
        if self.finder.ending(o):
            return self.value(o[2][0])
        x = self.value(o[2][0]) if o[0] == 'call' and o[2] else None
        return x if x and self.value(o[1]) == ('ld', 'w', plus(('ld', 'w', self.finder.full(x)), 8)) else None

    def steps(self, less, on, x):
        """at = end + at + 1; if (at < 0) at = 0;"""
        w = self.w
        b = w.blocks[less]
        need(len(b.preds) == 1)
        if any(o[0] == 'call' for o in b.ops):                              # that is about the length
            return False
        here, was = self.here, dict(self.env)
        self.enter(less, 1)
        a, y, on_, less_ = self.question()
        need(a == c(0) and on_ == on and parts(y) == total((1, parts(x)), (1, {self.END: 1, 1: 1})))
        v = self.only(v for v, z in self.aside(less_, on).items() if z == c(0) and self.env.get(v) == y)
        self.env = was
        need(self.value(v) == x)
        self.at = x
        self.enter(on, 3)
        self.env[v] = self.AT
        return True

    def leave(self, out, done, nothing, something):
        """Where both ways go on, and what holds the result there."""
        w = self.w
        ways = []
        for k, env, others in ((out, nothing, 1), (done, something, 2)):
            b, self.env = w.blocks[k], dict(env)
            l = [(k, env, [])]
            if b.term[0] == 'go' and all(o[0] == 'set' or o == SKIP for o in b.ops):
                self.here, self.i = b, 0
                for o in b.ops:
                    self.env.update({v: self.value(e) for v, e in o[1]})
                l.append((b.term[1], self.env, [b]))
            ways.append(l)
        self.exit, a, b, gone = next(((x[0], x[1], y[1], x[2] + y[2]) for x in ways[0] for y in ways[1] if x[0] == y[0]), (None,) * 4)
        need(self.exit)
        self.results = {v for v in {*a, *b} if a.get(v, v) == c(0) and b.get(v, v) == self.M}
        self.same = {v: x for v, x in a.items() if x == b.get(v)}
        self.ends = gone
        self.inside |= {v for x in gone for o in x.ops for v, _ in o[1]}

    # ---- the call instead

    def put(self):
        w, b, finder = self.w, self.b, self.finder
        n, start, first, before = self.n, len(b.ops) - 1, None, None
        if self.at == c(0):                                                 # is it all of copy()?
            for i in range(len(b.ops) - 2, -1, -1):
                o = b.ops[i]
                if o[0] == 'st' and o[1] == ('u16' if self.wide else 'u8') and finder.full(o[3]) == c(0) and finder.full(o[2]) in (('ld', 'w', plus(self.object, 4)), plus(self.object, 12)):
                    first = i
                if o[0] != 'set' and not (o[0] == 'st' and o[1] == 'w' and self.stacked(finder.full(o[2]))):
                    break
        ends = {x.key for x in self.ends}
        if first is not None:
            f = b.preds[0] if len(b.preds) == 1 else None
            t = f.cond if f and f.term[0] == 'if' and f.term[1] in ('eq', 'ne') else None
            if t and t[2] == 'cmp' and {finder.full(t[3]), finder.full(t[4])} == {self.object, finder.full(self.text)}:
                same, other = f.term[2:] if f.term[1] == 'eq' else f.term[:1:-1]
                if other == b.key and (same == self.exit or same in ends) and all(o[0] == 'set' or o == SKIP for o in b.ops[:first]):
                    before = f
                    if same in ends:
                        need(all(finder.full(e) == c(0) and v in self.results for o in w.blocks[same].ops for v, e in o[1]))
            if not before and finder.full(self.text)[0] not in ('buf', 'c') and self.object[0] != 'buf':
                first = None                                                # nobody asked whether both are one
        gone = {x.key for x in self.gone} | ends
        for k in ends:                                                      # nothing else comes there
            need({p.key for p in w.blocks[k].preds} <= gone | ({before.key} if before else set()))
        for x in self.gone:
            need(x in self.shared or {p.key for p in x.preds} <= gone | {b.key})
        for x in w.each() if self.kept else ():                             # and nobody reads later what waited on the stack
            known = set()
            for o in x.ops if x.key not in gone else ():
                need(not any(y[0] == 'ld' and finder.full(y[2]) in self.kept.keys() - known for e in flow.all_exprs(o) for y in flow.walk(e)))
                if o[0] == 'st' and o[1] == 'w':
                    known.add(finder.full(o[2]))
        inside = self.inside - self.results
        needed = {v for v in self.inside if finder.live(v, self.exit)}
        after = []
        for v in needed & inside:                                           # worked out in between, but needed later
            x = need(self.same.get(v))
            after.append((v, self.plain(x)))
        results = [v for v in self.results if v in needed]
        need(len(results) < 2)
        plain, text, d = self.plain, self.text, 0x100 * self.wide
        if first is not None:
            what, ps = (COPY, [self.to, text]) if n is None else (COPY_N, [self.to, text, plain(n)])
        elif self.at == c(-1):
            what, ps = (APPEND, [self.to, text]) if n is None else (APPEND_N, [self.to, text, plain(n)])
        else:
            what, ps = (COPY_AT, [self.to, plain(self.at), text]) if n is None else (COPY_AT_N, [self.to, plain(self.at), text, plain(n)])
        if first is not None:
            b.ops[first] = SKIP
        if self.bare:
            x = finder.full(text)
            b.ops[-1:-1] = [('st', 'w', x, self.bare[0]), ('st', 'w', plus(x, 4), plain(self.bare[1]))]
        new = {v for v, _ in after}
        need(not any(v in new for e in (*ps, *(x for _, x in after)) for v in flow.leaves(e, ('w',))))
        b.ops[-1:] = [('set', after)] * bool(after) + [('call', c(what + d), ps, 1 if results else 0, {('r', 0): results[0]} if results else {})]
        if before:
            before.term, before.cond = ('go', b.key), None
        b.term, b.cond = ('go', self.exit), None
        if what == COPY and not results:
            self.made()
        finder.leave(self.gone)

    def plain(self, e):
        """An expression that says nothing about what happened in between."""
        need(not any(x[0] == 'k' for x in flow.walk(e)))
        return e

    def made(self):
        """Right after an object was made: with that text from the start."""
        b, (_, _, ps, *_) = self.b, self.b.ops[-1]
        for i in range(len(b.ops) - 2, -1, -1):
            o = b.ops[i]
            if o[0] == 'call' and o[1][0] == 'c' and o[1][1] >> 24 == 0xD1 and o[2] == [self.object]:
                b.ops[i], b.ops[-1] = SKIP, ('call', c(o[1][1] + 0x1000000), [self.object, ps[1]], 0, {})
                break
            if o[0] != 'set' and not (o[0] == 'call' and o[1][0] == 'c' and o[1][1] >> 28 == 13):
                break


def rewrite(w):
    Finder(w).rewrite()
