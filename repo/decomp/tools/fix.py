"""fix.py: for functions whose draft doesn't come out right.

  fix.py show ADDRESS...     the function as it is now (by hand or from the draft), its grade, and the game's instructions
  fix.py check ADDRESS...    compiles config/bodies/ADDRESS.cpp (or the draft) and runs it next to the game's function
  fix.py hand ADDRESS...     writes the draft to config/bodies/ADDRESS.cpp, to start from
"""
import json, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check, draft, translate as T
from game import ROOT, the_game


def thumb_listing(f):
    import capstone
    game = the_game()
    lo, hi = f.addr & ~3, (f.addr + f.size + 3) & ~3
    code = b''.join(game.u32(a).to_bytes(4, 'little') for a in range(lo, hi, 4))[f.addr - lo:][:f.size]
    md, out, a, consts = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB), [], f.addr, set()
    while a < f.addr + f.size:
        i = None if a in consts else next(md.disasm(code[a - f.addr:a - f.addr + 4], a), None)
        if not i:
            v = int.from_bytes(code[a - f.addr:a - f.addr + 4], 'little')
            out.append(f'{a:08X}  .word {v:08X}  {game.name_of(v & ~1) or ""}')
            a += 4
            continue
        s = f'{i.mnemonic} {i.op_str}'
        if m := re.search(r'\[pc, #(0x[0-9a-f]+|\d+)\]', s):
            at = (a + 4 & ~3) + int(m[1], 0)
            consts.add(at)
            s += f'    ; {game.u32(at):08X} {game.name_of(game.u32(at) & ~1) or ""}'
        elif m := re.match(r'(b\w*) #(0x[0-9a-f]+)', s):
            s += f'    ; {game.name_of(int(m[2], 16) & ~1) or ""}'
        out.append(f'{a:08X}  {s}')
        a += i.size
    return out


def listing(f):
    if f.thumb:
        return thumb_listing(f)
    code, out = the_game().bytes(f.addr, f.size) if hasattr(the_game(), 'bytes') else b''.join(the_game().u32(a).to_bytes(4, 'little') for a in range(f.addr, f.addr + f.size, 4)), []
    game, consts = the_game(), set()
    seen = list(check.MD.disasm(code, f.addr))
    by = {i.address: i for i in seen}
    a = f.addr
    while a < f.addr + f.size:
        i = by.get(a)
        if not i:
            got = next(check.MD.disasm(game.u32(a).to_bytes(4, 'little'), a), None)
            i = got
        if a in consts or not i:
            v = game.u32(a)
            out.append(f'{a:08X}  .word {v:08X}  {game.name_of(v) or ""}')
            a += 4
            continue
        s = f'{i.mnemonic} {i.op_str}'
        if m := re.search(r'\[pc, #(-?0x[0-9a-f]+|-?\d+)\]', s):
            at = a + 8 + int(m[1], 0)
            consts.add(at)
            if 'd' in i.op_str.split(',')[0][:1] and i.mnemonic.startswith('vldr'):
                consts.add(at + 4)
            v = game.u32(at)
            import struct
            fl = struct.unpack('<f', v.to_bytes(4, 'little'))[0]
            s += f'    ; {v:08X} {game.name_of(v) or ""}' + (f' {fl:.7g}' if 1e-6 < abs(fl) < 1e9 else '')
        elif m := re.match(r'(bl?\w*) #(0x[0-9a-f]+)', s):
            s += f'    ; {game.name_of(int(m[2], 16)) or ""}'
        out.append(f'{a:08X}  {s}')
        a += 4
    return out


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    what, fs = sys.argv[1], [int(x, 16) for x in sys.argv[2:]]
    db, game = draft.database(), the_game()
    T.note_down = lambda *a: None
    bad = ('WRONG', 'error', 'untested', 'hard', 'crash', 'partial')
    for a in fs:
        hand, got = a in draft.bodies(), {}
        for policy in ('',) if hand or game.at[a].thumb else ('', 'rooms', 'whole', 'plain'):
            got[policy] = draft.attempt([a], policy, f'fix{os.getpid()}')[a]
            if got[policy][0] not in bad:
                break
        best = min(got, key=lambda p: T.ORDER.index(got[p][0]))
        head = f'==== {a:08X} {game.name_of(a) or ""} [{game.at[a].size} bytes]'
        print(f'{head} {"by hand" if hand else "typed draft"}: {got[""][0]}: {got[""][1]}')
        if what == 'show':
            print(got[''][2])
            if best and T.ORDER.index(got[best][0]) < T.ORDER.index(got[''][0]) and got[best][0] not in bad:
                print(f'---- another form of it ({ {"plain": "without types", "rooms": "stack in rooms", "whole": "stack as a whole"}[best]}): {got[best][0]}: {got[best][1][:200]}')
                print(got[best][2])
            print('---- the game')
            print('\n'.join(listing(game.at[a])))
        if what == 'hand':
            if hand:
                print('is there already')
                continue
            for style in ('', 'flat', 'plain'):
                try:
                    ls, fs_, vs = draft.draft(a, db, None, style)
                    break
                except Exception as e:  # noqa: BLE001
                    ls = None
            if ls is None:
                print('no draft: write it from the instructions')
                continue
            os.makedirs(draft.BODIES, exist_ok=True)
            with open(f'{draft.BODIES}/{a:08X}.cpp', 'w', encoding='utf-8', newline='\n') as f:
                f.write('\n'.join(ls) + '\n')
            print('written to', f'config/bodies/{a:08X}.cpp', '- declared for it:', *draft.externs(fs_, vs), sep='\n')


if __name__ == '__main__':
    main()
