// Runs Samus Returns' recompiled code natively: loads the module built from the player's dump
// (nl_aot.dll / libnl_aot.so, the same library the Azahar-based build loads; see
// src/core/arm/nl_aot/aot_generated.h), looks up the function for each guest PC, and runs guest
// threads function to function. There is no emulator behind it: system calls go to the HLE kernel
// (kernel.c), and code the module lacks is reported (there is no JIT to fall back on).

#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cstring>
#include <cstddef>
#include <string>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <atomic>
#include <chrono>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif
#include "aot_generated.h"
#include "nl/nl.h"
#include "cpu.h"
#ifdef __SWITCH__
#include "nx.h"
#endif

#ifndef NL_AOT_RUNTIME_SHA256
#error "NL_AOT_RUNTIME_SHA256 must be defined (the SHA-256 of aot_runtime.h)"
#endif

// cpu.h mirrors NlAot::Ctx for the C runtime.
static_assert(sizeof(CPU) == sizeof(NlAot::Ctx));
#define SAME(a, b) static_assert(offsetof(CPU, a) == offsetof(NlAot::Ctx, b))
SAME(r, r);
SAME(n, n);
SAME(cf, c);
SAME(v, v);
SAME(q, q);
SAME(ge, ge);
SAME(cpsr_rest, cpsr_rest);
SAME(thumb, thumb);
SAME(s, s);
SAME(fpscr, fpscr);
SAME(tls, tls_ro);
SAME(tls_rw, tls_rw);
SAME(ticks, ticks);
SAME(budget, budget);
SAME(exit, exit);
SAME(svc, svc);
SAME(excl_valid, excl_valid);
SAME(excl_addr, excl_addr);
SAME(excl_value, excl_value);
SAME(there, there);
SAME(base, base);
SAME(chain, chain);
SAME(stack_limit, stack_limit);
SAME(returns, returns);
SAME(mem, mem);
#undef SAME

namespace {

const NlAot::Module* module;
bool code_modded;   // a game mod changed the code (rt_code_changed)
const NlAot::RegionSpan* spans;   // each function's addresses (nl_aot_region_spans; libraries built before it lack it)
NlAot::u32 span_count;
std::vector<NlAot::Handler> arm_handlers; // by (pc - text base) / 4
std::unordered_map<uint32_t, NlAot::Handler> thumb_handlers;
std::vector<uint8_t> there; // by 64 KiB piece of guest memory: 1, but on the Switch 0 where nothing is behind it

/// What the recompiled functions call by themselves (Ctx::chain; tools/nl/recomp/generate.py): arm_handlers without the
/// functions this program must see entered, which come back to rt_run's loop. PWR_NO_CHAIN=1: every one of them (A/B).
std::vector<NlAot::Handler> chain;
bool chaining = true;
bool Hooked(uint32_t pc);
void ChainUpdate() {   // (before the game runs, or for functions it has not reached: rt_add_call_hook)
    if (chain.empty() || !chaining) return;
    for (size_t i = 0; i < arm_handlers.size(); ++i) {
        const NlAot::Handler h = arm_handlers[i] && !Hooked(module->text_base + 4 * static_cast<uint32_t>(i)) ? arm_handlers[i] : nullptr;
        if (chain[i] != h) __atomic_store_n(&chain[i], h, __ATOMIC_RELAXED);
    }
}

/// A time slice in ARM11 cycles: long-running code returns to the dispatcher this often (at loop
/// heads), so other guest threads get a turn (kernel.c k_slice_end).
constexpr uint64_t kSlice = 268'111'856ull / 1000; // about 1 ms of the 3DS's CPU

NlAot::Handler Lookup(uint32_t pc, uint32_t thumb) {
    const uint32_t offset = pc - module->text_base;
    if (offset >= module->text_size) {
        return nullptr;
    }
    if (thumb) {
        const auto it = thumb_handlers.find(pc);
        return it != thumb_handlers.end() ? it->second : nullptr;
    }
    return (pc & 3) ? nullptr : arm_handlers[offset / 4];
}

#ifdef __SWITCH__
// An access to a place the game was never given (cpu.h): logged once per 4 KiB page, the first 24 of them, with the code
// that made it.
void NoteNothingThere(const char* what, uint32_t a, const void* from) {
    static std::mutex lock;
    static std::unordered_set<uint32_t> seen;
    std::lock_guard<std::mutex> hold(lock);
    if (seen.size() >= 24 || !seen.insert(a >> 12).second) return;
    char at[160];
    nl_nx_where(reinterpret_cast<uintptr_t>(from), at, sizeof at);
    std::fprintf(stderr, "native: the game %s %08x, where it has no memory (%s)%s\n", what, a, at,
                 seen.size() == 24 ? "; further ones are not logged" : "");
}
inline bool There(uint32_t a, uint32_t n) {
    return a <= 0u - n && nl_nx_guest_present(a) && nl_nx_guest_present(a + n - 1);
}
template <typename T>
T ReadChecked(uint32_t a, const void* from) {
    T v = 0;
    if (There(a, sizeof(T))) std::memcpy(&v, g_mem + a, sizeof(T));
    else NoteNothingThere("reads", a, from);
    return v;
}
// Memory for a place written to for the first time, as a PC has it there: what the game writes it reads back. Up to
// 16 MiB of such places; past that a write is lost.
bool ThereToWrite(uint32_t a, uint32_t n, const void* from) {
    static std::atomic<uint32_t> given{0};
    if (There(a, n)) return true;
    NoteNothingThere("writes to", a, from);
    return a <= 0u - n && given.fetch_add(1) < 256 && !nl_nx_guest_commit(a, n);
}
template <typename T>
void WriteChecked(uint32_t a, T v, const void* from) {
    if (ThereToWrite(a, sizeof(T), from)) std::memcpy(g_mem + a, &v, sizeof(T));
}
#define FROM __builtin_return_address(0)
#endif

// Slow paths: accesses across a page boundary (all memory is one block here), and on the Switch those to places with
// nothing behind them.
#ifdef __SWITCH__
uint8_t Read8(void*, uint32_t a) { return ReadChecked<uint8_t>(a, FROM); }
uint16_t Read16(void*, uint32_t a) { return ReadChecked<uint16_t>(a, FROM); }
uint32_t Read32(void*, uint32_t a) { return ReadChecked<uint32_t>(a, FROM); }
void Write8(void*, uint32_t a, uint8_t v) { WriteChecked(a, v, FROM); }
void Write16(void*, uint32_t a, uint16_t v) { WriteChecked(a, v, FROM); }
void Write32(void*, uint32_t a, uint32_t v) { WriteChecked(a, v, FROM); }
#else
uint8_t Read8(void*, uint32_t a) {
    return rd8(a);
}
uint16_t Read16(void*, uint32_t a) {
    return static_cast<uint16_t>(rd16(a));
}
uint32_t Read32(void*, uint32_t a) {
    return rd32(a);
}
void Write8(void*, uint32_t a, uint8_t v) {
    wr8(a, v);
}
void Write16(void*, uint32_t a, uint16_t v) {
    wr16(a, v);
}
void Write32(void*, uint32_t a, uint32_t v) {
    wr32(a, v);
}
#endif
bool WriteExclusive32(void*, uint32_t a, uint32_t v, uint32_t expected) {
#ifdef __SWITCH__
    if (!ThereToWrite(a, 4, FROM)) return true;
#endif
    return __atomic_compare_exchange_n(reinterpret_cast<uint32_t*>(g_mem + a), &expected, v, false,
                                       __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
}
bool WriteExclusive64(void*, uint32_t a, uint64_t v, uint64_t expected) {
#ifdef __SWITCH__
    if (!ThereToWrite(a, 8, FROM)) return true;
#endif
    return __atomic_compare_exchange_n(reinterpret_cast<uint64_t*>(g_mem + a), &expected, v, false,
                                       __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
}

[[noreturn]] void Missing(CPU* c, const char* why) {
    std::fprintf(stderr,
                 "native: %s at %08x (%s)\n"
                 "    r0=%08x r1=%08x r2=%08x r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x\n"
                 "    r8=%08x r9=%08x r10=%08x r11=%08x r12=%08x sp=%08x lr=%08x\n",
                 why, c->r[15], c->thumb ? "Thumb" : "ARM", c->r[0], c->r[1], c->r[2], c->r[3], c->r[4],
                 c->r[5], c->r[6], c->r[7], c->r[8], c->r[9], c->r[10], c->r[11], c->r[12], c->r[13],
                 c->r[14]);
    if (const char* out = std::getenv("NL_NATIVE_ENTRIES_OUT")) {
        // Like the emulator's recomp-jit-entries file: build_module.py --extra takes it.
        if (FILE* f = std::fopen(out, "a")) {
            std::fprintf(f, "0x%08X 1\n", c->r[15] | c->thumb);
            std::fclose(f);
        }
    }
    std::fflush(stderr);
    std::abort();
}

// Code the module lacks: logged once per address, to stderr and to the entries file (main.c: user/nl/
// recomp-jit-entries-core-native.txt, which the launcher's next build takes with --extra like the emulator's).
std::mutex missing_lock;
std::unordered_set<uint32_t> missing_seen;   // reported in this run
std::unordered_set<uint32_t> listed;         // already in the entries file (from earlier runs too)
std::string entries_file;
uint32_t quiet_lo, quiet_hi;
std::vector<std::pair<uint32_t, uint32_t>> quiet_spans;   // functions turned off on purpose (rt_code_patchable), at boot
// A host function called on entry to one guest function (ARM), before its code runs (rt_set_call_hook): every call goes
// through Lookup here, so this needs no change to the recompiled code.
uint32_t hook_pc = 0xFFFFFFFFu;
void (*hook_fn)(CPU*) = nullptr;   // code put in memory on purpose (Samus Returns' suit swap stub): interpreted silently
// more hooks (rt_add_call_hook): a few entries, checked only when the pc's low bits match one of them
constexpr int kMaxHooks = 64;
uint32_t hook_pcs[kMaxHooks];
void (*hook_fns[kMaxHooks])(CPU*);
int hook_count;
uint64_t hook_bits;   // bit (pc >> 2) & 63 of each hooked pc
// Those of the hooks on return addresses (a bl before them): the function that made the call goes on by itself there
// (NlAot::Goes). Without this, from the day the recompiled functions call one another (2026-12-28), none of these ran:
// a sound request queued twice froze the game again (nl/screen.cpp), and the camera's copies of its field of view
// (nl/camera_fov.cpp) took the widened one.
std::atomic<uint64_t> return_bits{0};

void NoteMissing(const CPU* c) {
    const uint32_t at = c->r[15] | c->thumb;
    if (c->r[15] >= quiet_lo && c->r[15] < quiet_hi) {
        return;
    }
    for (const auto& [lo, hi] : quiet_spans) {
        if (c->r[15] >= lo && c->r[15] < hi) return;
    }
    // With a game mod's code the interpreter runs the functions it changed and the code it added: neither belongs in
    // the list for the next build of the game's own code.
    if (code_modded) {
        return;
    }
    std::lock_guard<std::mutex> lock(missing_lock);
    if (!missing_seen.insert(at).second) {
        return;
    }
    std::fprintf(stderr, "native: interpreting %08x (%s): the native code lacks it (lr=%08x)\n", c->r[15],
                 c->thumb ? "Thumb" : "ARM", c->r[14]);
    if (std::getenv("PWR_NL_COOP_MEMLOG")) {   // (the registers as the jump was made: the interpreter changes them)
        for (int i = 0; i < 15; i++) std::fprintf(stderr, "%s r%d=%08x", i ? "" : "native: at the jump:", i, c->r[i]);
        std::fputc('\n', stderr);
    }
    const char* out = std::getenv("NL_NATIVE_ENTRIES_OUT");
    const std::string path = out ? out : entries_file;
    if (path.empty() || !listed.insert(at).second) {
        return;
    }
    const bool fresh = [&] { FILE* r = std::fopen(path.c_str(), "rb"); if (!r) return true; std::fclose(r); return false; }();
    if (FILE* f = std::fopen(path.c_str(), "a")) {
        if (fresh) {
            std::fprintf(f, "# 3dnewland: code the native code lacked (odd = Thumb), for the next build\n");
        }
        std::fprintf(f, "0x%08X 1\n", at);
        std::fclose(f);
    }
}

// Interprets (interp_full.c) until the program counter reaches code the module has: 0 there, 1 the slice ended,
// 2 a system call, -1 an instruction the interpreter does not know.
int InterpretUntilKnown(CPU* c, NlAot::Ctx& ctx) {
    for (;;) {
        const int r = rt_interpret_step(c);
        if (r < 0) {
            return -1;
        }
        if (r == 1) {
            return 2;
        }
        if (ctx.r[15] == EXIT_MAGIC || Lookup(ctx.r[15], ctx.thumb) != nullptr) {
            return 0;
        }
        if (++ctx.ticks >= ctx.budget) {
            ctx.exit = NlAot::Exit::Branch;
            return 1;
        }
    }
}

} // namespace

#ifdef __SWITCH__
extern "C" uint32_t rt_rd8(uint32_t a) { return ReadChecked<uint8_t>(a, FROM); }
extern "C" uint32_t rt_rd16(uint32_t a) { return ReadChecked<uint16_t>(a, FROM); }
extern "C" uint32_t rt_rd32(uint32_t a) { return ReadChecked<uint32_t>(a, FROM); }
extern "C" void rt_wr8(uint32_t a, uint32_t v) { WriteChecked(a, static_cast<uint8_t>(v), FROM); }
extern "C" void rt_wr16(uint32_t a, uint32_t v) { WriteChecked(a, static_cast<uint16_t>(v), FROM); }
extern "C" void rt_wr32(uint32_t a, uint32_t v) { WriteChecked(a, v, FROM); }
extern "C" void rt_pages_there(uint32_t addr, uint64_t len) {
    if (there.empty()) return;   // (not made yet: rt_module_load fills it from what is there)
    for (uint64_t a = addr & ~0xFFFFull; a < addr + len && a < (1ull << 32); a += 0x10000) {   // (nx.c GUEST_CHUNK)
        __atomic_store_n(&there[a >> 16], uint8_t{1}, __ATOMIC_RELEASE);
    }
}
#endif

namespace {
bool Hooked(uint32_t pc) {
    if (pc == hook_pc) return true;
    if (!((hook_bits >> ((pc >> 2) & 63)) & 1)) return false;
    for (int i = 0; i < hook_count; i++) if (hook_pcs[i] == pc) return true;
    return false;
}
void ChainNote(uint32_t pc) {   // a hook set or taken away there
    const uint32_t i = module ? (pc - module->text_base) / 4 : 0xFFFFFFFFu;
    if (chaining && i < chain.size() && !(pc & 3)) __atomic_store_n(&chain[i], Hooked(pc) ? nullptr : arm_handlers[i], __ATOMIC_RELAXED);
}
}  // namespace

extern "C" void rt_set_call_hook(uint32_t pc, void (*fn)(CPU*)) {
    const uint32_t before = hook_pc;
    hook_fn = fn;
    hook_pc = fn ? pc : 0xFFFFFFFFu;
    ChainNote(before);
    ChainNote(pc);
}
// another hook (on an ARM function's entry); 0 when the table is full. Set before the game runs the function.
extern "C" int rt_add_call_hook(uint32_t pc, void (*fn)(CPU*)) {
    if (hook_count == kMaxHooks || !fn) return 0;
    hook_pcs[hook_count] = pc; hook_fns[hook_count] = fn; hook_count++;
    hook_bits |= 1ull << ((pc >> 2) & 63);
    const uint32_t before = module && pc - 4 - module->text_base < module->text_size ? rd32(pc - 4) : 0;
    if ((before & 0x0F000000u) == 0x0B000000u || (before & 0x0FFFFFF0u) == 0x012FFF30u)   // bl, blx <register>
        return_bits.fetch_or(1ull << ((pc >> 2) & 63), std::memory_order_relaxed);
    ChainNote(pc);
    return 1;
}

extern "C" void rt_quiet_range(uint32_t lo, uint32_t hi) {
    quiet_lo = lo;
    quiet_hi = hi;
}

extern "C" void rt_set_entries_file(const char* path) {
    std::lock_guard<std::mutex> lock(missing_lock);
    entries_file = path ? path : "";
    if (FILE* f = path ? std::fopen(path, "rb") : nullptr) {   // the addresses listed by earlier runs are not added again
        char line[128];
        while (std::fgets(line, sizeof line, f)) {
            if (line[0] != '#') listed.insert(static_cast<uint32_t>(std::strtoul(line, nullptr, 0)));
        }
        std::fclose(f);
    }
}

extern "C" int rt_module_load(const char* path, const uint8_t text_sha256[32]) {
#ifdef _WIN32
    const int wide = MultiByteToWideChar(CP_UTF8, 0, path, -1, nullptr, 0);
    std::wstring wpath(static_cast<size_t>(wide), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, path, -1, wpath.data(), wide);
    // the whole path: a relative one is looked for beside the program first (the search order), so a user folder
    // elsewhere (NL_NATIVE_HOME, the launcher's in LOCALAPPDATA) loaded the library of the one beside the program
    if (const DWORD n = GetFullPathNameW(wpath.c_str(), 0, nullptr, nullptr)) {
        std::wstring full(n, L'\0');
        if (GetFullPathNameW(wpath.c_str(), n, full.data(), nullptr)) wpath = full.c_str();
    }
    HMODULE lib = LoadLibraryExW(wpath.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
    if (!lib) {
        std::fprintf(stderr, "native: cannot load %s (error %lu)\n", path, GetLastError());
        return -1;
    }
    auto get = reinterpret_cast<const NlAot::Module* (*)()>(GetProcAddress(lib, "nl_aot_module"));
    auto get_spans = reinterpret_cast<const NlAot::RegionSpan* (*)(NlAot::u32*)>(GetProcAddress(lib, "nl_aot_region_spans"));
#else
    void* lib = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!lib) {
        std::fprintf(stderr, "native: cannot load %s (%s)\n", path, dlerror());
        return -1;
    }
    auto get = reinterpret_cast<const NlAot::Module* (*)()>(dlsym(lib, "nl_aot_module"));
    auto get_spans = reinterpret_cast<const NlAot::RegionSpan* (*)(NlAot::u32*)>(dlsym(lib, "nl_aot_region_spans"));
#endif
    if (get_spans) spans = get_spans(&span_count);
    module = get ? get() : nullptr;
    if (!module || module->version != NlAot::kModuleVersion ||
        module->ctx_size != sizeof(NlAot::Ctx) ||
        std::strncmp(module->runtime_sha256, NL_AOT_RUNTIME_SHA256, 64) != 0) {
        std::fprintf(stderr, "native: %s was built for another version of the recompiler\n", path);
        module = nullptr;
        return -1;
    }
    // made from this dump's code: another release's (USA, Europe, Japan) would run its own instructions over this one's
    if (module->code_sha256 && std::memcmp(module->code_sha256, text_sha256, 32) != 0) {
        char made[17], here[17];
        for (int i = 0; i < 8; ++i) {
            std::snprintf(made + 2 * i, 3, "%02x", module->code_sha256[i]);
            std::snprintf(here + 2 * i, 3, "%02x", text_sha256[i]);
        }
        std::fprintf(stderr, "native: %s was built from another game file's code (SHA-256 %s..., this one's %s...): build the "
                     "native code again in the launcher\n", path, made, here);
        module = nullptr;
        return -1;
    }
    arm_handlers.assign(module->text_size / 4 + 1, nullptr);
    size_t entries = 0;
    for (uint32_t s = 0; s < module->shard_count; ++s) {
        const auto& shard = module->shards[s];
        for (uint32_t i = 0; i < *shard.count; ++i) {
            const auto& e = shard.entries[i];
            if (!e.handler || e.pc - module->text_base >= module->text_size) {
                continue;
            }
            if (e.thumb) {
                thumb_handlers.emplace(e.pc, e.handler);
            } else {
                arm_handlers[(e.pc - module->text_base) / 4] = e.handler;
            }
            ++entries;
        }
    }
    // (PWR_FUNC_COUNT counts the functions entered from the loop: all of them there)
    chaining = !std::getenv("PWR_NO_CHAIN") && !std::getenv("PWR_FUNC_COUNT");
    chain.assign(arm_handlers.size(), nullptr);
    ChainUpdate();
    there.assign(1u << 16, 1);
#ifdef __SWITCH__
    for (uint32_t i = 0; i < (1u << 16); ++i) there[i] = nl_nx_guest_present(i << 16) != 0;   // (rt_pages_there, when the game is given it)
#endif
    std::fprintf(stderr, "native: %zu entry points in %u shards from %s%s\n", entries,
                 module->shard_count, path, chaining ? "" : " (each call by the dispatcher)");
    if (const char* list = std::getenv("PWR_CALL_TRACE")) {   // <hex>[,<hex>...]: each call of those ARM functions
        for (const char* p = list; *p;) {
            char* end;
            const unsigned long pc = std::strtoul(p, &end, 16);
            if (end == p) break;
            rt_add_call_hook(static_cast<uint32_t>(pc), [](CPU* c) {
                std::fprintf(stderr, "call %08x r0=%08x r1=%08x r2=%08x r3=%08x lr=%08x\n", c->r[15], c->r[0], c->r[1],
                             c->r[2], c->r[3], c->r[14]);
            });
            p = *end == ',' ? end + 1 : end;
        }
    }
    return 0;
}

// Turns off every recompiled function covering one of `words` (sorted), so the fallback interpreter runs that code as
// memory has it; calls between the functions go through Lookup, so the others stay recompiled. `quiet`: their code is
// not listed as code the module lacks. The functions' number and their entry points'.
static std::pair<size_t, size_t> TurnOff(const std::vector<uint32_t>& words, bool quiet, const char* trace) {
    std::unordered_set<NlAot::Handler> off;
    for (NlAot::u32 i = 0; i < span_count; ++i) {
        const auto& s = spans[i];
        const auto it = std::lower_bound(words.begin(), words.end(), s.lo & ~3u);
        if (it == words.end() || *it >= s.hi) continue;
        if (trace && std::getenv(trace)) {
            std::fprintf(stderr, "native: %08x in function %08x [%08x, %08x) runs on the interpreter\n", *it, s.entry, s.lo,
                         s.hi);
        }
        if (quiet) quiet_spans.emplace_back(s.lo & ~3u, s.hi);
        if (const NlAot::Handler h = Lookup(s.entry, s.thumb)) off.insert(h);
    }
    size_t entries = 0;
    for (auto& h : arm_handlers) {
        if (h && off.count(h)) {
            h = nullptr;
            ++entries;
        }
    }
    for (auto it = thumb_handlers.begin(); it != thumb_handlers.end();) {
        if (off.count(it->second)) {
            it = thumb_handlers.erase(it);
            ++entries;
        } else {
            ++it;
        }
    }
    ChainUpdate();
    return {off.size(), entries};
}

// Instructions the extras rewrite while the game runs that this native code does not check (nl/patches.cpp: added after
// players built theirs): the functions covering them run on the interpreter, which reads them as memory has them.
extern "C" void rt_code_patchable(const uint32_t* words, uint32_t count) {
    if (!module || !count) return;
    if (!spans) {
        std::fprintf(stderr, "native: this native code was built before 2026-11-02: %u of the extras' instructions do not "
                             "change the game until it is rebuilt (launcher, Native code)\n", count);
        return;
    }
    std::vector<uint32_t> sorted(words, words + count);
    std::sort(sorted.begin(), sorted.end());
    const auto [functions, entries] = TurnOff(sorted, true, "PWR_CODE_MOD_TRACE");
    std::fprintf(stderr, "native: %u of the extras' instructions: %zu functions (%zu entry points) run on the interpreter\n",
                 count, functions, entries);
}

// A game mod changed the code (main.c): every recompiled function covering a changed word is turned off, so the
// fallback interpreter runs the code as the mod left it there. Code a mod adds outside them has no recompiled code in
// any case.
extern "C" void rt_code_changed(uint32_t base, const uint8_t* original, uint32_t original_size, const uint8_t* modded,
                                uint32_t modded_size) {
    if (!module) return;
    code_modded = true;
    std::vector<uint32_t> changed;
    for (uint32_t a = module->text_base; a + 4 <= module->text_base + module->text_size; a += 4) {
        const uint32_t at = a - base;
        uint32_t was = 0, now = 0;
        if (at + 4 <= original_size) std::memcpy(&was, original + at, 4);
        if (at + 4 <= modded_size) std::memcpy(&now, modded + at, 4);
        if (was != now) changed.push_back(a);
    }
    if (changed.empty()) {
        std::fprintf(stderr, "native: the game mods add code but change none of the recompiled code\n");
        return;
    }
    if (!spans) {
        std::fprintf(stderr, "native: a game mod changes %zu words of the game's code, but this native code was built "
                             "before game mods could change it: rebuild it in the launcher (Native code). Until then the "
                             "recompiled code runs the game's own code there.\n", changed.size());
        return;
    }
    const auto [functions, entries] = TurnOff(changed, false, "PWR_CODE_MOD_TRACE");
    std::fprintf(stderr, "native: a game mod changes %zu words of the game's code: %zu functions (%zu entry points) run "
                         "on the interpreter\n", changed.size(), functions, entries);
}

// PWR_INTERP_AT=<hex>[,<hex>...] (a test): the recompiled functions covering those words run on the interpreter, as a game
// mod's changed ones do, with the game's own code: whether the interpreter runs them as the recompiled code does (A/B)
extern "C" void rt_interp_test(void) {
    const char* list = std::getenv("PWR_INTERP_AT");
    if (!module || !spans || !list) return;
    std::vector<uint32_t> words;
    for (const char* p = list; *p;) {
        char* end;
        const unsigned long a = std::strtoul(p, &end, 16);
        if (end == p) break;
        words.push_back(static_cast<uint32_t>(a) & ~3u);
        p = *end == ',' ? end + 1 : end;
    }
    std::sort(words.begin(), words.end());
    const auto [functions, entries] = TurnOff(words, false, "PWR_CODE_MOD_TRACE");
    std::fprintf(stderr, "native: PWR_INTERP_AT: %zu functions (%zu entry points) run on the interpreter\n", functions, entries);
}

extern "C" int rt_has_code(uint32_t pc) {
    return module && Lookup(pc & ~1u, pc & 1) != nullptr;
}

extern "C" void rt_cpu_init(CPU* c, uint32_t entry) {
    std::memset(c, 0, sizeof(*c));
    c->cpsr_rest = 0x10;     // user mode
    c->fpscr = 0x03C00000;   // RunFast: default NaN, flush to zero, round to nearest
    c->thumb = entry & 1;
    c->r[15] = entry & ~1u;
    c->there = there.data();
    c->base = g_mem;
    c->chain = chain.data();
    c->mem = {nullptr, Read8, Read16, Read32, Write8, Write16, Write32, WriteExclusive32,
              WriteExclusive64};
}

/// The guest's MXCSR while its code runs; the host's around system calls.
// PWR_FP_TRAP=<from s> (a test, Windows): from that long after the start (or the quick load, PWR_TEST_FROM_LOAD), a float
// operation of the guest's that makes a NaN of numbers (SSE's invalid operation: 0/0, infinity - infinity, the square root
// of a negative) stops with an exception, logged the first 10 times (the host address, the recompiled function it is in);
// the operation then runs on as usual. Where a NaN the game spreads was made (a game mod's camera, #12).
std::atomic<bool> fp_trap{false};

class GuestMxcsr {
public:
    explicit GuestMxcsr(uint32_t fpscr) : host(_mm_getcsr()) {
        Enter(fpscr);
    }
    ~GuestMxcsr() {
        Leave();
    }
    void Enter(uint32_t fpscr) {
        uint32_t m = NlAot::MxcsrFor(fpscr, host);
        if (fp_trap.load(std::memory_order_relaxed)) m &= ~0xBFu;   // (invalid operation unmasked, the flags cleared)
        _mm_setcsr(m);
    }
    void Leave() {
        _mm_setcsr(host);
    }

private:
    uint32_t host;
};

// PWR_FUNC_COUNT=<from s>,<to s> (a test): every function entered through the dispatcher between those run times is
// counted by its address (all threads), and the 200 most entered are logged at the end time: what the game runs in a
// scene, to compare with another.
namespace {
struct FuncCount {
    std::atomic<int> state{-1};   // -1 not read yet, 0 off, 1 waiting, 2 counting, 3 done
    double from = 0, to = 0, t0 = 0;
    std::mutex lock;
    std::unordered_map<uint32_t, uint64_t> counts;
    std::unordered_map<uint32_t, double> first;   // each function's first entry (run time)
};
FuncCount func_count;
double FuncNow() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}
void FuncCountNote(uint32_t pc) {
    int s = func_count.state.load(std::memory_order_relaxed);
    if (s == 0 || s == 3) return;
    if (s < 0) {
        std::lock_guard<std::mutex> g(func_count.lock);
        if (func_count.state.load() < 0) {
            const char* e = std::getenv("PWR_FUNC_COUNT");
            if (e && std::sscanf(e, "%lf,%lf", &func_count.from, &func_count.to) == 2) { func_count.t0 = FuncNow(); func_count.state.store(1);
                std::fprintf(stderr, "funccount: run time 0 (the times in funccount.txt count from this line)\n"); }
            else func_count.state.store(0);
        }
        return;
    }
    const double t = FuncNow() - func_count.t0;
    if (t < func_count.from) return;
    std::lock_guard<std::mutex> g(func_count.lock);
    if (t >= func_count.to) {
        if (func_count.state.exchange(3) != 3) {
            std::vector<std::pair<uint64_t, uint32_t>> v;
            for (auto& [a, n] : func_count.counts) v.push_back({n, a});
            std::sort(v.rbegin(), v.rend());
            std::fprintf(stderr, "funccount: %zu functions entered from %.1f s to %.1f s\n", v.size(), func_count.from, func_count.to);
            for (size_t i = 0; i < v.size() && i < 200; i++) std::fprintf(stderr, "funccount: %08x %llu\n", v[i].second, static_cast<unsigned long long>(v[i].first));
            std::FILE* f = std::fopen("funccount.txt", "w");   // all of them, for comparing two runs
            if (f) { for (auto& [n, a] : v) std::fprintf(f, "%08x %llu %.3f\n", a, static_cast<unsigned long long>(n), func_count.first[a]); std::fclose(f); }
        }
        return;
    }
    func_count.state.store(2, std::memory_order_relaxed);
    if (!func_count.counts[pc]++) func_count.first[pc] = t;
}
}  // namespace

extern "C" void rt_run(CPU* c) {
    auto& ctx = *reinterpret_cast<NlAot::Ctx*>(c);
    GuestMxcsr mxcsr(ctx.fpscr);
    struct Depth {   // save states never stop a thread inside a nested call (kernel.c k_freeze)
        Depth() { k_nest(1); }
        ~Depth() { k_nest(-1); }
    } depth;
    struct Stack {   // how far down the recompiled functions may call one another: 768 KiB from here (the Switch's threads
        NlAot::Ctx& c; const NlAot::u64 before;   // have 4 MiB, and a hook may run the game's code within the game's)
        explicit Stack(NlAot::Ctx& ctx) : c(ctx), before(ctx.stack_limit) { c.stack_limit = reinterpret_cast<uintptr_t>(__builtin_frame_address(0)) - (768u << 10); }
        ~Stack() { c.stack_limit = before; }
    } stack(ctx);
    for (;;) {
        if (ctx.r[15] == EXIT_MAGIC || k_abandoned()) {
            return;
        }
        k_ticks_note(ctx.ticks);
        ctx.ticks = 0;
        ctx.returns = return_bits.load(std::memory_order_relaxed);
        ctx.budget = k_preempt_take() ? 0 : kSlice;
        ctx.exit = NlAot::Exit::Branch;
        NlAot::Handler handler = nullptr;
        // The return addresses the functions called one another from are gone after each system call: each return then
        // comes back to here. A function in the table is one this loop has nothing to do for.
        const auto quick = [&]() -> NlAot::Handler {
            const uint32_t i = (ctx.r[15] - module->text_base) / 4;
            return i < chain.size() && !(ctx.thumb | (ctx.r[15] & 3)) ? __atomic_load_n(&chain[i], __ATOMIC_RELAXED) : nullptr;
        };
        for (;;) {
            if ((handler = quick()) == nullptr) {
                if ((handler = Lookup(ctx.r[15], ctx.thumb)) == nullptr) break;
                if (ctx.r[15] == hook_pc && !ctx.thumb) {
                    hook_fn(c);
                    if (k_abandoned()) {   // the hook waited (gsp.c) while a save state was loaded
                        return;
                    }
                }
                if ((hook_bits >> ((ctx.r[15] >> 2) & 63)) & 1 && !ctx.thumb) {
                    const uint32_t at = ctx.r[15];
                    for (int i = 0; i < hook_count && ctx.r[15] == at; i++) if (hook_pcs[i] == at) hook_fns[i](c);
                    if (k_abandoned()) return;
                    if (ctx.r[15] != at) continue;   // the hook ran the function itself, or answered for it (nl/coop.cpp)
                }
                if (func_count.state.load(std::memory_order_relaxed) != 0) FuncCountNote(ctx.r[15] | ctx.thumb);
            }
            handler(ctx);
            if (ctx.exit != NlAot::Exit::Branch || ctx.ticks >= ctx.budget) {
                break;
            }
        }
        if (!handler) {
            if (ctx.r[15] == EXIT_MAGIC) {
                return;
            }
            // Code the module lacks (reached only through a pointer computed at run time): the emulator-based
            // build runs it on its JIT; here the fallback interpreter runs it until it reaches the module's code.
            NoteMissing(c);
            const int r = InterpretUntilKnown(c, ctx);
            if (r < 0) {
                mxcsr.Leave();
                Missing(c, "no recompiled code, and an instruction the fallback interpreter cannot run");
            }
            if (r == 0) {
                continue;
            }
        }
        switch (ctx.exit) {
        case NlAot::Exit::Branch:
            // The slice ran out: a scheduling point, like a system call.
            mxcsr.Leave();
            k_slice_end();
            mxcsr.Enter(ctx.fpscr);
            break;
        case NlAot::Exit::Svc:
            mxcsr.Leave();
            k_ticks_note(ctx.ticks);   // (counted before the svc: the frame limiter's sleep ends the frame's work)
            ctx.ticks = 0;
            rt_svc(c, ctx.svc, ctx.r[15] - (ctx.thumb ? 2 : 4));
            mxcsr.Enter(ctx.fpscr);
            break;
        case NlAot::Exit::Interpret:
        case NlAot::Exit::Patched:
            // Samus Returns' cheats: the frame limiter's trap (nl/cheats.cpp) runs the setter calls waiting for the
            // game thread; then the limiter's own instruction, put back, runs here.
            if (ctx.exit == NlAot::Exit::Patched && nl_game_hook(c) == 0) {
                if (rt_interpret_step(c) != 0) {
                    mxcsr.Leave();
                    Missing(c, "the frame limiter's first instruction");
                }
                break;
            }
            // One instruction (interp.c); the next one is always a resume point of the module.
            if (rt_interpret_one(c) != 0) {
                mxcsr.Leave();
                Missing(c, ctx.exit == NlAot::Exit::Patched ? "a patched instruction interp.c cannot run"
                                                             : "an instruction interp.c cannot run");
            }
            break;
        }
    }
}

// PWR_NL_WATCH=<hex guest address>@<s>[:rw] (a test, Windows: finding what writes a value, for cheats): from that time on
// the test clock (input.c nl_test_clock), a hardware write watchpoint on the word there, in every thread: each of the
// first 40 writes logs the recompiled function that made it (the handler at or below the writing instruction) and the
// value. With :rw, reads too (the first 400 accesses: what uses a value, a camera's aspect for its culling).
extern "C" double nl_test_clock(double t0);   // (input.c)
#ifdef _WIN32
#include <tlhelp32.h>
namespace {
std::vector<std::pair<uintptr_t, uint32_t>> watch_handlers;   // (host handler address, guest pc), sorted
uint32_t watch_guest;
bool watch_rw, watch_game;
std::atomic<int> watch_told{0};
LONG CALLBACK WatchHandler(EXCEPTION_POINTERS* x) {
    if (x->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP || !(x->ContextRecord->Dr6 & 1)) return EXCEPTION_CONTINUE_SEARCH;
    x->ContextRecord->Dr6 = 0;
    const uintptr_t at0 = reinterpret_cast<uintptr_t>(x->ExceptionRecord->ExceptionAddress);
    if (watch_game) {   // (:game) only the game's own code: the runtime's fills and copies left out
        auto it = std::upper_bound(watch_handlers.begin(), watch_handlers.end(), std::make_pair(at0, 0xffffffffu));
        if (it == watch_handlers.begin() || it == watch_handlers.end()) return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (watch_told.fetch_add(1) < (watch_rw ? 400 : 40)) {
        const uintptr_t at = at0;
        auto it = std::upper_bound(watch_handlers.begin(), watch_handlers.end(), std::make_pair(at, 0xffffffffu));
        const uint32_t fn = it == watch_handlers.begin() ? 0 : std::prev(it)->second;
        const uintptr_t off = it == watch_handlers.begin() ? 0 : at - std::prev(it)->first;
        uint32_t v;
        std::memcpy(&v, g_mem + watch_guest, 4);
        std::fprintf(stderr, "watch: %08x %s (now %08x) in the function at %06x (+0x%zx in its handler)\n", watch_guest, watch_rw ? "accessed" : "written", v, fn,
                     static_cast<size_t>(off));
    }
    return EXCEPTION_CONTINUE_EXECUTION;
}
std::atomic<int> fp_told{0};
LONG CALLBACK FpTrapHandler(EXCEPTION_POINTERS* x) {
    const DWORD code = x->ExceptionRecord->ExceptionCode;
    if (code != STATUS_FLOAT_MULTIPLE_TRAPS && code != EXCEPTION_FLT_INVALID_OPERATION) return EXCEPTION_CONTINUE_SEARCH;
    const uintptr_t at = reinterpret_cast<uintptr_t>(x->ExceptionRecord->ExceptionAddress);
    auto it = std::upper_bound(watch_handlers.begin(), watch_handlers.end(), std::make_pair(at, 0xffffffffu));
    const uint32_t fn = it == watch_handlers.begin() ? 0 : std::prev(it)->second;
    const uintptr_t off = it == watch_handlers.begin() ? 0 : at - std::prev(it)->first;
    if (fp_told.fetch_add(1) < 10)
        std::fprintf(stderr, "fptrap: a NaN made of numbers at host %p, in the function at %06x (+0x%zx in its handler)\n",
                     reinterpret_cast<void*>(at), fn, static_cast<size_t>(off));
    else fp_trap.store(false);
    x->ContextRecord->MxCsr = (x->ContextRecord->MxCsr | 0x80u) & ~0x3Fu;   // masked again: the operation makes its NaN
    x->ContextRecord->FltSave.MxCsr = x->ContextRecord->MxCsr;
    return EXCEPTION_CONTINUE_EXECUTION;
}
void WatchSet(uintptr_t host) {
    const DWORD me = GetCurrentThreadId(), pid = GetCurrentProcessId();
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    THREADENTRY32 te{};
    te.dwSize = sizeof te;
    int n = 0;
    for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
        if (te.th32OwnerProcessID != pid || te.th32ThreadID == me) continue;
        HANDLE t = OpenThread(THREAD_GET_CONTEXT | THREAD_SET_CONTEXT | THREAD_SUSPEND_RESUME, FALSE, te.th32ThreadID);
        if (!t) continue;
        if (SuspendThread(t) != static_cast<DWORD>(-1)) {
            CONTEXT c{};
            c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
            if (GetThreadContext(t, &c)) {
                c.Dr0 = host;
                c.Dr7 = (c.Dr7 & ~0xF0003ull) | 1ull | ((watch_rw ? 3ull : 1ull) << 16) | (3ull << 18);   // L0, write (or read/write), 4 bytes
                if (SetThreadContext(t, &c)) n++;
            }
            ResumeThread(t);
        }
        CloseHandle(t);
    }
    CloseHandle(snap);
    std::fprintf(stderr, "watch: %08x (host %p) watched in %d threads\n", watch_guest, reinterpret_cast<void*>(host), n);
}
}  // namespace
extern "C" void nl_watch_tick(void) {
    {   // PWR_FP_TRAP (above)
        static int fp = -1; static double fp_at;
        if (fp < 0) {
            const char* e = std::getenv("PWR_FP_TRAP");
            fp = e && module ? 1 : 0;
            if (fp) {
                fp_at = std::atof(e);
                if (watch_handlers.empty()) {
                    for (uint32_t i = 0; i < arm_handlers.size(); ++i)
                        if (arm_handlers[i]) watch_handlers.push_back({reinterpret_cast<uintptr_t>(arm_handlers[i]), module->text_base + 4 * i});
                    for (auto& [pc, h] : thumb_handlers) watch_handlers.push_back({reinterpret_cast<uintptr_t>(h), pc});
                    std::sort(watch_handlers.begin(), watch_handlers.end());
                }
                AddVectoredExceptionHandler(1, FpTrapHandler);
            }
        }
        if (fp == 1 && nl_test_clock(0) >= fp_at) { fp = 2; fp_trap.store(true); std::fprintf(stderr, "fptrap: on\n"); }
    }
    static int state = -1;
    static double at;
    if (state < 0) {
        const char* e = std::getenv("PWR_NL_WATCH");
        state = 0;
        if (!e || !module) return;
        char* end;
        watch_guest = static_cast<uint32_t>(std::strtoul(e, &end, 16));
        at = *end == '@' ? std::atof(end + 1) : 0.0;
        watch_rw = std::strstr(e, ":rw") != nullptr; watch_game = std::strstr(e, ":game") != nullptr;
        for (uint32_t i = 0; i < arm_handlers.size(); ++i)
            if (arm_handlers[i]) watch_handlers.push_back({reinterpret_cast<uintptr_t>(arm_handlers[i]), module->text_base + 4 * i});
        for (auto& [pc, h] : thumb_handlers) watch_handlers.push_back({reinterpret_cast<uintptr_t>(h), pc});
        std::sort(watch_handlers.begin(), watch_handlers.end());
        AddVectoredExceptionHandler(1, WatchHandler);
        state = 1;
    }
    if (state != 1) return;
    if (nl_test_clock(0) < at) return;
    state = 2;
    WatchSet(reinterpret_cast<uintptr_t>(g_mem + watch_guest));
}
#else
extern "C" void nl_watch_tick(void) {}
#endif
