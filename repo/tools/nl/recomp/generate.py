"""Generates the ahead-of-time recompiled Samus Returns code (C++) from code.bin.

One C++ function per region: the code reachable from a function entry without crossing calls.
A call is a call of the next region's function and a return a return, with the guest's state in
the context; what does not come back where the call left (a system call, the end of the time slice)
returns all the way to the dispatcher (native/runtime/dispatch.cpp), which goes on from there: a
function resumes at its entry, after each call or system call, at loop heads (where it yields when
the time slice ends) and at switch targets.
Instructions the translator does not handle exit to the interpreter for that one instruction.
Instructions listed in patchable.txt, which the player rewrites in memory (the frame limit,
src/nl/frame_rate.h), first check their word and run on the interpreter when it changed.

Usage: python tools/nl/recomp/generate.py <dir from ctr.py> --out <generated dir>
Needs capstone (for the analysis). The output is game code: keep it out of Git and packages.
"""
import argparse
import collections
import hashlib
import json
import pathlib
import random
import re
import struct
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import analyze  # noqa: E402
import emit_arm  # noqa: E402
import emit_thumb  # noqa: E402
from emit_arm import Unsupported  # noqa: E402
import decomp_code  # noqa: E402


class Region:
    def __init__(self, entry, thumb):
        self.entry, self.thumb = entry, thumb
        self.insns = {}       # address -> analyzer record
        self.resume = {entry}
        self.gotos = set()
        self.interpret = {}   # address -> reason
        self.name = 'R_%08X_%d' % (entry, thumb)
        # A decompiled function's (decomp_code.py): the analyzer its code is in, the game's functions it stands for
        # (address, thumb), the first one's address and the recompiled regions it takes the place of
        self.an, self.aliases, self.game, self.old = None, [], None, []


class Flow:
    def __init__(self, region, pc):
        self.region, self.pc = region, pc

    def jump(self, target, thumb, call=False):
        region = self.region
        if not call and bool(thumb) == bool(region.thumb) and target in region.insns:
            region.gotos.add(target)
            if target <= self.pc:  # loop: yield when the time slice is used up
                region.resume.add(target)
                return 'if (c.ticks >= c.budget) { c.r[15] = 0x%08Xu; return; } goto L_%08X;' % (target, target)
            return 'goto L_%08X;' % target
        return 'c.r[15] = 0x%08Xu; c.thumb = %d; return;' % (target, 1 if thumb else 0)

    def exit(self, call=False):
        return 'return;'

    def dispatch(self):
        return 'goto dispatch;'

    def literal(self, address):
        return self.region.an.literal(address) if self.region.an else None


def build_region(an, entry, thumb):
    region = Region(entry, thumb)
    work = [entry]
    while work:
        a = work.pop()
        if a in region.insns:
            continue
        rec = an.insns.get((a, thumb))
        if rec is None:
            continue
        region.insns[a] = rec
        for t, target_thumb in rec['targets']:
            if target_thumb != thumb or ((t, thumb) in an.entries and t != entry):
                continue  # mode switch or tail call: leaves the region
            work.append(t)
        nxt = a + rec['size']
        if (a, thumb) in getattr(an, 'patchable', ()):
            region.resume.add(nxt)  # back from the interpreter right after it
        if rec['kind'] in ('call', 'icall', 'svc'):
            region.resume.add(nxt)
            work.append(nxt)
        elif not rec['ends']:
            work.append(nxt)
        for t, target_thumb in an.table_targets.get((a, thumb), ()):
            if target_thumb == thumb:
                region.resume.add(t)
                work.append(t)
    return region


def instruction_body(an, region, a):
    an = region.an or an
    rec = region.insns[a]
    flow = Flow(region, a)
    raw = an.word(a) if not region.thumb else struct.unpack_from('<H', an.code, a - an.base)[0]
    raw2 = None
    try:
        if region.thumb:
            if rec['size'] == 4:
                raw2 = struct.unpack_from('<H', an.code, a + 2 - an.base)[0]
            body = emit_thumb.emit(a, raw, raw2, flow)
        else:
            body = emit_arm.emit(a, raw, flow)
        if rec['kind'] in ('table_ldr', 'table_add') and not region.thumb:
            # Computed jumps into the switch: continue through the function's own dispatch.
            body = [l.replace('return;', 'goto dispatch;') if 'c.r[15] = (' in l or l.strip() == 'return;' else l
                    for l in body]
        body = direct_memory(raw, region.thumb, body)
        body = leaving(an, region, a, rec, body)
        if (a, region.thumb) in getattr(an, 'patchable', ()):
            word = raw if raw2 is None else raw | (raw2 << 16)
            read = 'R32' if rec['size'] == 4 else 'R16'
            body = ['if (%s(c, 0x%08Xu) != 0x%08Xu) { c.r[15] = 0x%08Xu; c.thumb = %d; c.exit = Exit::Patched; NL_RETURN; }'
                    % (read, a, word, a, region.thumb)] + body
        return body
    except Unsupported as error:
        region.interpret[a] = str(error)
        region.resume.add(a + rec['size'])
        return ['c.r[15] = 0x%08Xu; c.thumb = %d; c.exit = Exit::Interpret; NL_RETURN;' % (a, region.thumb)]


FMSTAT = 'SetCpsrFlags(c, (c.fpscr & 0xF0000000u) | (Cpsr(c) & 0x0FFFFFFFu), false);'
FCMP = re.compile(r'^Compare<(float|double)>\(c, (.*)\);$')


def compare_flags(order, bodies, labels):
    """A float comparison and the FMSTAT right after it, which is how compilers use them: straight into the CPU's flags.
    FPSCR's own copy of the flags is written only in a function with an FMSTAT that stands elsewhere."""
    pairs, alone = [], []
    for i, a in enumerate(order):
        if bodies[a] == [FMSTAT]:
            before = order[i - 1] if i else None
            if before is not None and before + 4 == a and a not in labels and len(bodies[before]) == 1 and FCMP.match(bodies[before][0]):
                pairs.append((before, a))
            else:
                alone.append(a)
    for before, a in pairs:
        compare = bodies[before][0]
        m = FCMP.match(compare)
        bodies[before] = ([compare] if alone else []) + ['CompareFlagsL<%s>(c.n, c.z, c.c, c.v, %s);' % m.groups()]
        bodies[a] = []
    for a in alone:
        bodies[a] = ['{ const u32 f = c.fpscr >> 28; c.n = f >> 3; c.z = (f >> 2) & 1; c.c = (f >> 1) & 1; c.v = f & 1; }']
    return len(alone)


FLOAT_LOAD = re.compile(r'\bc\.s\[(\d+)\] = R32([LBS])\((.*)\);$')
FLOAT_SET = re.compile(r'\bSetF\(c, (\d+), (.*)\);$')
FLOAT_BITS = re.compile(r'\bc\.s\[(\d+)\] = ([^;]*);')
FLOAT_USE = re.compile(r'\b(?:SetF\(c, |F\(c, |c\.s\[)(\d+)')


def float_locals(body, calls):
    """The single-precision registers in locals too, where that saves more memory accesses than it costs at the calls
    (each stores them and loads them again). Returns the new body, the registers and those it changes."""
    text = '\n'.join(body)
    uses = [int(m) for m in FLOAT_USE.findall(text)]
    if not uses or re.search(r'\b(?:D|SetD)\(c, |c\.s\[[^\d]', text):
        return body, [], []
    regs = sorted(set(uses))
    changed = sorted({int(a or b) for a, b in re.findall(r'\bSetF\(c, (\d+)|\bc\.s\[(\d+)\] = ', text)})
    if len(uses) <= (len(regs) + len(changed)) * (1 + calls):
        return body, [], []
    out = []
    for line in body:
        line = FLOAT_LOAD.sub(lambda m: 'fp%s = R32%sF(%s);' % m.groups(), line)
        line = FLOAT_SET.sub(lambda m: 'fp%s = %s;' % m.groups(), line)
        line = re.sub(r'\bc\.s\[(\d+)\] = c\.s\[(\d+)\];', r'fp\1 = fp\2;', line)
        line = FLOAT_BITS.sub(lambda m: 'fp%s = AsF(%s);' % m.groups(), line)
        line = re.sub(r'(?<![\w])F\(c, (\d+)\)', r'fp\1', line)
        line = re.sub(r'\bc\.s\[(\d+)\]', r'AsU(fp\1)', line)
        out.append(line)
    return out, regs, changed


MEMORY = re.compile(r'\b([RW](?:8|16|32))\(c, ')
BLOCK = re.compile(r'\b([RW]32)\(c, a\b')


def direct_memory(raw, thumb, body):
    """The memory accesses of one instruction that need no look at the table for each: those from the stack pointer or the
    PC by a constant (the stack and a function's constants are there), and transfers of several registers (one look)."""
    text = ' '.join(body)
    if thumb or not MEMORY.search(text) or 'Exclusive' in text:
        return body
    rn, op = (raw >> 16) & 15, (raw >> 25) & 7
    constant = op in (2, 4, 6) or (op == 0 and (raw >> 22) & 1)   # an immediate offset, or a block transfer
    if rn in (13, 15) and constant:
        return [MEMORY.sub(lambda m: m.group(1) + 'S(mb, ', line) for line in body]
    count = len(BLOCK.findall(text))
    if count < 2 or op not in (4, 6):
        return body
    out = []
    for line in body:
        out.append(BLOCK.sub(lambda m: m.group(1) + 'B(c, ok, mb, a', line))
        if re.match(r'\s*(const )?u32 a = ', line):
            out.append('    const bool ok = There(th, a, %du);' % (4 * count))
    return out


STATIC_CALL = re.compile(r'^(\s*)c\.r\[15\] = 0x([0-9A-F]+)u; c\.thumb = 0; return;$')


def leaving(an, region, a, rec, body):
    """How the instruction leaves the function: a call goes on after it when the function called comes back there; a
    return returns. What stays "return;" is a jump into another function (NL_NEXT, at the end)."""
    kind = rec['kind']
    back = a + rec['size']
    if kind in ('call', 'icall') and back not in region.insns:
        return body   # nothing after it (a function that never comes back): as a jump there
    if kind in ('call', 'icall'):
        out = []
        for line in body:
            m = STATIC_CALL.match(line)
            target = int(m.group(2), 16) if m else 0
            if m and an.base <= target < an.text_end and not target & 3:
                # (the table starts at the game's first address, for the decompiled functions' calls of one another too)
                out.append('%sNL_CALL(0x%08Xu, 0x%Xu, 0x%08Xu);' % (m.group(1), target, (target - getattr(an, 'table', an.base)) >> 2, back))
            elif line.strip() == 'return;' and 'c.r[15] = 0x' not in line:
                out.append(line.replace('return;', 'NL_CALL_AT(0x%08Xu);' % back))
            else:
                out.append(line.replace('return;', 'NL_RETURN;'))
        return out
    if kind in ('return', 'svc'):
        return [line.replace('return;', 'NL_RETURN;') for line in body]
    return body


def written(text, regs, flags):
    """The registers and flags the function's code changes: the others need not be stored when it leaves."""
    changed = {int(m) for m in re.findall(r'\br(\d+) (?:[-+*/&|^]|<<|>>)?=(?!=)', text)}
    set_flags = set(re.findall(r'\bf([nzcv]) (?:[-+*/&|^]|<<|>>)?=(?!=)', text))
    for name, which in (('AddFlagsL(', 'nzcv'), ('CompareFlagsL<', 'nzcv'), ('LogicalL(', 'nzc'), ('NZL(', 'nz')):
        if name in text:
            set_flags |= set(which)
    return [r for r in regs if r in changed], [f for f in flags if f in set_flags]


def render_region(an, region):
    an = region.an or an
    order = sorted(region.insns)
    bodies = {a: instruction_body(an, region, a) for a in order}
    compare_flags(order, bodies, region.resume | region.gotos)
    # Fallthrough into an address emitted elsewhere (or outside the region).
    tails = {}
    for i, a in enumerate(order):
        rec = region.insns[a]
        nxt = a + rec['size']
        following = order[i + 1] if i + 1 < len(order) else None
        if not rec['ends'] and following != nxt:
            tails[a] = Flow(region, a).jump(nxt, region.thumb)
    labels = region.resume | region.gotos
    body = []
    for i, a in enumerate(order):
        if a in labels:
            k = 1
            while i + k < len(order) and order[i + k] not in labels:
                k += 1
            costs = getattr(an, 'ticks', None)
            cost = sum(costs.get((order[i + j], region.thumb), 1) for j in range(k)) if costs else k
            body.append('L_%08X: c.ticks += %d;' % (a, cost))
        body += ['    ' + line for line in bodies[a]]
        if a in tails:
            body.append('    ' + tails[a])
    body = [localize(line) for line in body]
    # Registers, flags and the tick count live in locals: loaded once, stored at the one exit.
    text = '\n'.join(body)
    regs = sorted({int(m) for m in LOCAL_REGISTER.findall(text)})
    flags = [f for f in 'nzcv' if re.search(r'\bf%s\b' % f, text)]
    calls = text.count('NL_CALL')
    body, floats, set_floats = float_locals(body, calls)
    text = '\n'.join(body)
    set_regs, set_flags = written(text, regs, flags)
    # (without calls, what the code is taken not to change is const: the compiler says if it does)
    const = lambda name, changed: 'const u32 ' if not calls and name not in changed else 'u32 '
    out = ['static void %s(Ctx& c) {' % region.name]
    out += ['    %sr%d = c.r[%d];' % (const(r, set_regs), r, r) for r in regs]
    out += ['    %sf%s = c.%s;' % (const(f, set_flags), f, f) for f in flags]
    out += ['    float fp%d = F(c, %d);' % (n, n) for n in floats]
    out.append('    u64 tk = c.ticks;')
    if 'th, ' in text:
        out.append('    const u8* const th = c.there;')
    if 'mb, ' in text:
        out.append('    u8* const mb = c.base;')
    stores = ' '.join(['c.r[%d] = r%d;' % (r, r) for r in set_regs] + ['c.%s = f%s;' % (f, f) for f in set_flags] +
                      ['SetF(c, %d, fp%d);' % (n, n) for n in set_floats] + ['c.ticks = tk;'])
    loads = ' '.join(['r%d = c.r[%d];' % (r, r) for r in regs] + ['f%s = c.%s;' % (f, f) for f in flags] +
                     ['fp%d = F(c, %d);' % (n, n) for n in floats] + ['tk = c.ticks;'])
    # (back in the caller: straight on, unless the program has a hook there: NlAot::Goes)
    call = lambda head, handler, back: ('%s%s if (const Handler h = %s) { h(c); if (__builtin_expect(c.r[15] == 0x%su && Goes(c, 0x%su, 0x%Xu), 1)) { %s goto L_%s; } } return;'
                                        % (head, stores, handler, back, back, (int(back, 16) - getattr(an, 'table', an.base)) // 4, loads, back))
    body = [re.sub(r'NL_CALL_AT\(0x(\w+)u\);', lambda m: call('', 'NlNext(c, tk)', m.group(1)), line) for line in body]
    body = [re.sub(r'NL_CALL\((0x\w+u), (0x\w+u), 0x(\w+)u\);', lambda m: call('c.r[15] = %s; c.thumb = 0; ' % m.group(1),
                   'MayCall(c, tk) ? c.chain[%s] : nullptr' % m.group(2), m.group(3)), line) for line in body]
    if region.entry in region.insns:   # nearly always there
        out.append('    if (__builtin_expect(c.r[15] == 0x%08Xu, 1)) goto L_%08X;' % (region.entry, region.entry))
    out += ['dispatch:', '    switch (c.r[15]) {']
    for pc, thumb in region.aliases:   # called at its address in the game (Thumb code there is ARM code here)
        out.append('    case 0x%08Xu: %sgoto L_%08X;' % (pc, 'c.thumb = 0; ' if thumb else '', region.entry))
    for pc in sorted(region.resume):
        if pc in region.insns:
            out.append('    case 0x%08Xu: goto L_%08X;' % (pc, pc))
    out += ['    default: goto out;', '    }']
    out += body
    out += ['out:', '    ' + stores, '    NL_TAIL(NlNext(c, tk))', '    return;']
    if 'goto ret;' in text:
        out += ['ret:', '    ' + stores]
    out.append('}')
    return out


LOCAL_REGISTER = re.compile(r'\br(\d+)\b')
FLAG_SYNC_OUT = 'c.n = fn; c.z = fz; c.c = fc; c.v = fv; '
FLAG_SYNC_IN = ' fn = c.n; fz = c.z; fc = c.c; fv = c.v;'


def localize(line):
    """Rewrites a generated line from the context to the function's locals."""
    sync = 'Cpsr(c)' in line or 'SetCpsrFlags(c' in line
    line = line.replace('AddFlags(c, ', 'AddFlagsL(fn, fz, fc, fv, ')
    line = line.replace('Logical(c, ', 'LogicalL(fn, fz, fc, ')
    line = line.replace('NZ(c, ', 'NZL(fn, fz, ')
    line = re.sub(r'\bc\.r\[(\d+)\]', lambda m: m.group(0) if m.group(1) == '15' else 'r' + m.group(1), line)
    line = re.sub(r'\bc\.([nzcv])\b', r'f\1', line)
    line = line.replace('c.ticks', 'tk').replace('return;', 'goto out;').replace('NL_RETURN;', 'goto ret;')
    line = MEMORY.sub(lambda m: m.group(1) + 'L(c, th, mb, ', line)
    if sync:
        # MRS, MSR and FMSTAT read or write the whole CPSR: flags through the context.
        stripped = line.lstrip()
        indent = line[:len(line) - len(stripped)]
        line = indent + FLAG_SYNC_OUT + stripped + (FLAG_SYNC_IN if 'SetCpsrFlags' in stripped else '')
    return line


REPO = HERE.parents[2]
# The compiler for the timing helper; build_module.py sets the player's (Zig from the kit).
TICKS_COMMAND = ['g++']


def instruction_ticks(an, work_dir):
    """Cycle cost of every instruction from the emulator's ARM11 timing model (ticks.cpp), so
    the recompiled code advances emulated time exactly like the JIT."""
    work_dir.mkdir(parents=True, exist_ok=True)
    exe = work_dir / 'ticks.exe'
    sources = [HERE / 'ticks.cpp', REPO / 'src/core/arm/dynarmic/arm_tick_counts.cpp']
    if not exe.exists() or any(src.stat().st_mtime > exe.stat().st_mtime for src in sources):
        subprocess.run(TICKS_COMMAND + ['-std=c++20', '-O1', '-I', str(REPO / 'src'), '-o', str(exe)] +
                       [str(src) for src in sources], check=True,
                       creationflags=0x08000000 if sys.platform == 'win32' else 0)
    keys = sorted(an.insns)
    words = bytearray()
    for addr, thumb in keys:
        if thumb:
            first = struct.unpack_from('<H', an.code, addr - an.base)[0]
            if an.insns[(addr, thumb)]['size'] == 4:
                second = struct.unpack_from('<H', an.code, addr + 2 - an.base)[0]
                word = (first << 16) | second
            else:
                word = first
        else:
            word = an.word(addr)
        words += struct.pack('<II', 1 if thumb else 0, word)
    (work_dir / 'ticks.in').write_bytes(bytes(words))
    subprocess.run([str(exe), str(work_dir / 'ticks.in'), str(work_dir / 'ticks.out')], check=True,
                   creationflags=0x08000000 if sys.platform == 'win32' else 0)
    costs = struct.unpack('<%dI' % len(keys), (work_dir / 'ticks.out').read_bytes())
    return dict(zip(keys, costs))


def write_if_changed(path, text):
    """Keeps unchanged shards' timestamps, so only changed ones recompile."""
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def chain_lines(an, end):
    """How a function finds the next one: in the program's table of functions (Ctx::chain, dispatch.cpp), instead of back
    in the dispatcher's loop, which was a fifth of the game thread's time in the opening (2026-12-28). Back to the loop
    for a system call or an instruction to interpret, the end of the time slice, Thumb code, and where the table has
    nothing: a function with a hook, one a mod changed, an address outside the code. A jump into another function is a
    tail call: the host stack does not grow."""
    return ['namespace {',
            'NL_AOT_INLINE NlAot::Handler NlNext(const NlAot::Ctx& c, NlAot::u64 ticks) {',
            '    const NlAot::u32 at = c.r[15] - 0x%08Xu;' % an.base,
            '    return at < 0x%Xu && !(c.thumb | (at & 3)) && NlAot::MayCall(c, ticks) ? c.chain[at >> 2] : nullptr;' % (end - an.base),
            '}', '}',
            '#if defined(__has_cpp_attribute)',
            '#if __has_cpp_attribute(clang::musttail)',
            '#define NL_TAIL(next) if (const Handler h = next) [[clang::musttail]] return h(c);',
            '#endif', '#endif', '#ifndef NL_TAIL', '#define NL_TAIL(next)', '#endif', '']


def generate(an, regions, out_dir, shard_size=6000, code_hash=None, shard_span=0):
    """shard_span > 0 groups regions by entry address (span bytes of text per shard), so a
    change to one region only rewrites its shard; otherwise shards hold shard_size instructions."""
    out_dir.mkdir(parents=True, exist_ok=True)
    # The dispatcher maps each resume PC to one function: its own entry first.
    owner = {}
    for region in regions:
        owner.setdefault((region.entry, region.thumb), region)
    for region in regions:
        if region.an:
            region.an.table = an.base
    end = max([an.text_end] + [region.an.text_end for region in regions if region.an])
    rendered = [(region, render_region(an, region)) for region in regions]
    for region, _ in rendered:
        for pc in sorted(region.resume):
            if pc in region.insns:
                owner.setdefault((pc, region.thumb), region)
        for pc, thumb in region.aliases:
            owner[(pc, bool(thumb))] = region
    shards, current, size = [], [], 0
    if shard_span:
        buckets = collections.defaultdict(list)
        after = (an.text_end - an.base) // shard_span + 1
        for item in rendered:
            region = item[0]
            if region.an is None or region.game is not None:   # (a decompiled function: where the game's is)
                key = ((region.entry if region.an is None else region.game) - an.base) // shard_span
            else:
                key = after + (region.entry - region.an.base) // shard_span % 16
            buckets[key].append(item)
        shards = [buckets[k] for k in range(max(buckets) + 1)]
    else:
        for item in rendered:
            current.append(item)
            size += len(item[0].insns)
            if size >= shard_size:
                shards.append(current)
                current, size = [], 0
        if current:
            shards.append(current)
    keep = {'aot_shard_%03d.cpp' % i for i in range(len(shards))}
    for old in out_dir.glob('aot_shard_*.cpp'):
        if old.name not in keep:
            old.unlink()
    for index, shard in enumerate(shards):
        lines = ['// Generated by tools/nl/recomp/generate.py from Samus Returns code.bin. Do not edit.',
                 '#include "aot_runtime.h"', ''] + chain_lines(an, end) + ['namespace {', 'using namespace NlAot;', '']
        entries = []
        for region, text in shard:
            lines += text
            lines.append('')
            for pc, thumb in [(pc, region.thumb) for pc in sorted(region.resume)] + region.aliases:
                if owner.get((pc, bool(thumb))) is region:
                    entries.append('    {0x%08Xu, %du, %s},' % (pc, thumb, region.name))
        lines += ['} // namespace', '',
                  'extern const NlAot::Entry nl_aot_shard_%d[] = {' % index] + (entries or ['    {0u, 0u, nullptr},']) + \
                 ['};', 'extern const NlAot::u32 nl_aot_shard_%d_size = %du;' % (index, len(entries)), '']
        write_if_changed(out_dir / ('aot_shard_%03d.cpp' % index), '\n'.join(lines))
    registry = ['// Generated by tools/nl/recomp/generate.py. Do not edit.', '#include "aot_generated.h"', '']
    for index in range(len(shards)):
        registry.append('extern const NlAot::Entry nl_aot_shard_%d[];' % index)
        registry.append('extern const NlAot::u32 nl_aot_shard_%d_size;' % index)
    registry += ['', 'namespace NlAot {', 'const Shard kShards[] = {']
    registry += ['    {nl_aot_shard_%d, &nl_aot_shard_%d_size},' % (i, i) for i in range(len(shards))]
    registry += ['};', 'const u32 kShardCount = %du;' % len(shards)]
    digest = code_hash or bytes(32)
    registry.append('const u8 kCodeSha256[32] = {%s};' % ', '.join('0x%02X' % b for b in digest))
    registry.append('const u32 kTextBase = 0x%08Xu;' % an.base)
    registry.append('const u32 kTextSize = 0x%Xu;' % (an.text_end - an.base))
    patches = []
    for address, thumb in sorted(getattr(an, 'patchable', ())):
        size = an.insns[(address, thumb)]['size']
        original = struct.unpack_from('<I' if size == 4 else '<H', an.code, address - an.base)[0]
        patches.append('    {0x%08Xu, %du, 0x%08Xu},' % (address, size, original))
    registry += ['const Patchable kPatchable[] = {'] + (patches or ['    {0u, 0u, 0u},']) + ['};']
    registry.append('const u32 kPatchableCount = %du;' % len(patches))
    # Each function's code by its entry, as runs of nearby instructions (a function may jump to code far
    # away, a shared tail, so one range would take in much of the game): 3dnewland interprets the
    # functions a game mod's code patch changes (native/runtime/dispatch.cpp).
    # A decompiled function has the runs of the game's own code that it stands for, and the texts it has copies of.
    spans = []
    for region in [r for q in regions for r in (q.old if q.an else [q])]:
        lo = hi = None
        for a in sorted(region.insns):
            end = a + region.insns[a]['size']
            if lo is not None and a <= hi + 0x100:
                hi = max(hi, end)
                continue
            if lo is not None:
                spans.append('    {0x%08Xu, %du, 0x%08Xu, 0x%08Xu},' % (region.entry, region.thumb, lo, hi))
            lo, hi = a, end
        if lo is not None:
            spans.append('    {0x%08Xu, %du, 0x%08Xu, 0x%08Xu},' % (region.entry, region.thumb, lo, hi))
    for region in regions:
        if region.an and region.aliases:
            spans += ['    {0x%08Xu, %du, 0x%08Xu, 0x%08Xu},' % (*region.aliases[0], lo, hi)
                      for lo, hi in decomp_code.text_spans(an, region)]
    registry += ['const RegionSpan kRegionSpans[] = {'] + (spans or ['    {0u, 0u, 0u, 0u},']) + ['};']
    registry.append('const u32 kRegionSpanCount = %du;' % len(spans))
    registry.append('} // namespace NlAot')
    write_if_changed(out_dir / 'aot_registry.cpp', '\n'.join(registry) + '\n')
    write_if_changed(out_dir / 'aot_decomp.cpp', decompiled(regions))

    reasons = collections.Counter()
    for region in regions:
        reasons.update(region.interpret.values())
    stats = {
        'regions': len(regions),
        'shards': len(shards),
        'instructions_emitted': sum(len(r.insns) for r in regions),
        'unique_instructions': len({(a, r.thumb) for r in regions for a in r.insns}),
        'resume_points': sum(1 for r in owner.values()),
        'interpreted_instructions': sum(len(r.interpret) for r in regions),
        'interpreted_by_reason': reasons.most_common(),
        'decompiled': sum(len(r.aliases) for r in regions if r.an),
        'recompiled': sum(1 for r in regions if not r.an),
    }
    (out_dir / 'stats.json').write_text(json.dumps(stats, indent=1))
    return stats


def decompiled(regions):
    """aot_decomp.cpp: what the decompiled functions need besides their code (aot_generated.h, Decomp)."""
    code = next((r.an for r in regions if r.an), None)
    out = ['// Generated by tools/nl/recomp/generate.py. Do not edit.', '#include "aot_generated.h"', '', 'namespace NlAot {']
    if code is None:
        return '\n'.join(out + ['const Decomp kDecomp = {};', '} // namespace NlAot', ''])
    words, runs = [], []
    for address, size in code.constants:
        size = size + 3 & ~3
        runs.append('    {0x%08Xu, %du},' % (address, size // 4))
        words += struct.unpack_from('<%dI' % (size // 4), code.code + bytes(4), address - code.base)
    pieces = decomp_code.functions(code, regions)
    out += ['static const u32 words[] = {'] + ['    ' + ', '.join('0x%Xu' % w for w in words[i:i + 16]) + ','
                                                for i in range(0, len(words), 16)] + ['    0u};']
    out += ['static const DecompRun runs[] = {'] + runs + ['    {0u, 0u}};']
    out += ['static const DecompPiece pieces[] = {'] + ['    {0x%08Xu, %du, 0x%08Xu},' % p for p in pieces] + ['    {0u, 0u, 0u}};']
    out.append('const Decomp kDecomp = {0x%08Xu, 0x%Xu, words, runs, %du, pieces, %du, %du};' % (
        code.base, code.text_end - code.base, len(runs), len(pieces), sum(len(r.aliases) for r in regions if r.an)))
    return '\n'.join(out + ['} // namespace NlAot', ''])


def patchable_instructions(an):
    """patchable.txt: one address per line (odd for Thumb), # comments."""
    found = set()
    for line in (HERE / 'patchable.txt').read_text().splitlines():
        line = line.split('#')[0].strip()
        if not line:
            continue
        listed = int(line, 0)
        value = an.here(listed)   # (the North American game's address, this program's: analyze.py)
        if value is None:
            print('patchable.txt: 0x%08X has no counterpart in this program' % listed, file=sys.stderr)
            continue
        key = (value & ~1, value & 1)
        if key not in an.insns:
            print('patchable.txt: no instruction at 0x%08X in this program' % value, file=sys.stderr)
            continue
        found.add(key)
    return found


def all_regions(an):
    return [build_region(an, entry, thumb) for (entry, thumb) in sorted(an.entries)]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('directory')
    parser.add_argument('--out', required=True)
    parser.add_argument('--shard-size', type=int, default=6000)
    parser.add_argument('--shard-span', type=lambda v: int(v, 0), default=0x4000,
                        help='bytes of text per shard (0: by --shard-size)')
    parser.add_argument('--sample', type=int, default=0, help='only this many random regions')
    parser.add_argument('--extra', action='append', default=[],
                        help='more entry points: user/nl/recomp-jit-entries-core*.txt from a run')
    parser.add_argument('--seed', type=int, default=1)
    args = parser.parse_args()
    directory = pathlib.Path(args.directory)
    code = (directory / 'code.bin').read_bytes()
    layout = json.loads((directory / 'layout.json').read_text())
    an = analyze.Analyzer(code, layout)
    an.extra_files = args.extra
    an.run()
    an.ticks = instruction_ticks(an, pathlib.Path(args.out).parent / 'ticks')
    an.patchable = patchable_instructions(an)
    regions = all_regions(an)
    if args.sample:
        regions = sorted(random.Random(args.seed).sample(regions, args.sample), key=lambda r: (r.entry, r.thumb))
    text = code[:layout['text']['size']]
    stats = generate(an, regions, pathlib.Path(args.out), args.shard_size, hashlib.sha256(text).digest(),
                     args.shard_span)
    print(json.dumps(stats, indent=1))


if __name__ == '__main__':
    main()
