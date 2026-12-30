// tools/chaincheck.cpp   checks the calls between recompiled functions: does the game's code end in the same state when its
// functions call one another (Ctx::chain, as the game runs) as when each returns to the dispatcher first?
//   g++ -std=c++20 -O1 -w -I repo/src/core/arm/nl_aot tools/chaincheck.cpp -o chaincheck -ldl
//   ./chaincheck <libnl_aot.so> <code.bin> <starts> [seed]
// Each start: a random function (or a place it resumes at), registers and memory full of pointers, small integers and
// floats. Both ways run until a system call, an instruction for the interpreter, an address without code, or the time
// limit. A function that leaves the memory of the test ends the run too: both must do so at the same address. The time
// slice ends the two ways at different places (it is looked at when a function is called), so runs that reach it only
// count as such. tools/nl/recomp/verify.py checks what each function by itself does.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <random>
#include <sys/mman.h>
#include <unordered_map>
#include <vector>
#include "aot_generated.h"
using namespace NlAot;

static constexpr u32 kRam = 0x08000000, kRamSize = 0x100000, kStack = kRam + kRamSize - 0x4000, kEnd = 0x0FFF0000;
static u8* mem;
static u32 code_base, code_size;
static bool faulted;
static u32 fault_at;
static Ctx* now;

static bool Inside(u32 a, u32 n) { return (a >= kRam && a - kRam <= kRamSize - n) || (a >= code_base && a - code_base <= code_size - n); }
static void Fault(u32 a) { if (!faulted) { faulted = true; fault_at = a; } now->budget = 0; }
template <typename T> static T Read(void*, u32 a) { T v = 0; if (Inside(a, sizeof v)) std::memcpy(&v, mem + a, sizeof v); else Fault(a); return v; }
template <typename T> static void Write(void*, u32 a, T v) { if (Inside(a, sizeof v)) std::memcpy(mem + a, &v, sizeof v); else Fault(a); }
template <typename T> static bool Exclusive(void*, u32 a, T v, T expected) { if (Read<T>(nullptr, a) != expected) return false; Write<T>(nullptr, a, v); return true; }

int main(int argc, char** argv) {
    if (argc < 4) return 2;
    void* lib = dlopen(argv[1], RTLD_NOW);
    if (!lib) { std::puts(dlerror()); return 2; }
    const Module* module = reinterpret_cast<const Module* (*)()>(dlsym(lib, "nl_aot_module"))();
    if (module->ctx_size != sizeof(Ctx)) { std::puts("built against another aot_runtime.h"); return 2; }
    mem = static_cast<u8*>(mmap(nullptr, size_t(1) << 32, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0));
    std::vector<u8> code;
    {
        std::FILE* f = std::fopen(argv[2], "rb"); if (!f) return 2;
        u8 b[65536]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0) code.insert(code.end(), b, b + n);
        std::fclose(f);
    }
    code.resize((code.size() + 0xFFFF) & ~size_t(0xFFFF));
    code_base = module->text_base; code_size = static_cast<u32>(code.size());
    std::vector<u8> there(1u << 16);
    for (u32 a = code_base; a < code_base + code_size; a += 0x10000) there[a >> 16] = 1;
    for (u32 a = kRam; a < kRam + kRamSize; a += 0x10000) there[a >> 16] = 1;

    std::vector<Handler> all(module->text_size / 4 + 1), none(all.size());
    std::vector<u32> starts;
    for (u32 s = 0; s < module->shard_count; ++s)
        for (u32 i = 0; i < *module->shards[s].count; ++i) {
            const Entry& e = module->shards[s].entries[i];
            if (e.handler && !e.thumb && !(e.pc & 3)) { all[(e.pc - module->text_base) / 4] = e.handler; starts.push_back(e.pc); }
        }
    std::sort(starts.begin(), starts.end());

    std::mt19937_64 rng(argc > 4 ? std::strtoull(argv[4], nullptr, 0) : 1);
    std::vector<u8> ram(kRamSize), ram_after(kRamSize), code_after(code_size);
    const long count = std::atol(argv[3]);
    long same = 0, different = 0, slices = 0, calls = 0, deep = 0, faults = 0, shown = 0;
    for (long k = 0; k < count; ++k) {
        for (u32 i = 0; i < kRamSize; i += 4) {
            const u64 z = rng(); const u32 kind = z & 7; u32 w;
            if (kind < 5) w = kRam + static_cast<u32>((z >> 8) % (kRamSize / 4 - 0x2000)) * 4;
            else if (kind == 5) w = (z >> 8) & 0xFF;
            else if (kind == 6) w = starts[(z >> 8) % starts.size()];   // (a function, for calls through pointers)
            else w = 0x3F800000u + static_cast<u32>((z >> 8) & 0x7FFFFF);
            std::memcpy(&ram[i], &w, 4);
        }
        Ctx first{};
        for (int i = 0; i < 13; ++i) { const u64 z = rng(); first.r[i] = (z & 3) ? kRam + static_cast<u32>((z >> 8) % (kRamSize / 4 - 0x2000)) * 4 : static_cast<u32>((z >> 8) & 63); }
        first.r[13] = kStack; first.r[14] = kEnd; first.r[15] = starts[rng() % starts.size()];
        for (u32& s : first.s) { const float f = static_cast<float>(static_cast<double>(rng() % 200000) / 1000.0 - 100.0); std::memcpy(&s, &f, 4); }
        const u64 limit = 200000;
        Ctx end[2]; bool fault[2]; u32 fault_address[2]; long rounds[2] = {0, 0};
        for (int way = 0; way < 2; ++way) {
            std::memcpy(mem + kRam, ram.data(), kRamSize);
            std::memcpy(mem + code_base, code.data(), code_size);
            Ctx c = first;
            c.there = there.data(); c.base = mem; c.chain = way ? all.data() : none.data();
            c.stack_limit = reinterpret_cast<u64>(__builtin_frame_address(0)) - (768u << 10);
            c.mem = {nullptr, Read<u8>, Read<u16>, Read<u32>, Write<u8>, Write<u16>, Write<u32>, Exclusive<u32>, Exclusive<u64>};
            SetFpscr(c, 0x03C00000u);
            c.budget = limit; faulted = false; now = &c;
            while (c.exit == Exit::Branch && c.ticks < c.budget && !c.thumb) {
                const u32 at = c.r[15] - module->text_base;
                if (at >= module->text_size || (at & 3) || !all[at / 4]) break;
                all[at / 4](c); ++rounds[way];
            }
            end[way] = c; fault[way] = faulted; fault_address[way] = fault_at;
            if (!way) { std::memcpy(ram_after.data(), mem + kRam, kRamSize); std::memcpy(code_after.data(), mem + code_base, code_size); }
        }
        calls += rounds[0] - rounds[1]; deep += rounds[0] > 20;
        // (a fault is an accident of the test's memory: what follows it depends on where the slice's end is looked at)
        if (fault[0] || fault[1]) {
            if (fault[0] && fault[1] && fault_address[0] == fault_address[1]) { ++faults; continue; }
            if (end[0].ticks >= limit || end[1].ticks >= limit) { ++slices; continue; }
        } else if (end[0].ticks >= limit || end[1].ticks >= limit) { ++slices; continue; }
        const char* what = nullptr;
        Ctx &a = end[0], &b = end[1];
        if (fault[0] != fault[1] || (fault[0] && fault_address[0] != fault_address[1])) what = "fault";
        else if (std::memcmp(a.r, b.r, sizeof a.r)) what = "registers";
        else if (Cpsr(a) != Cpsr(b)) what = "flags";
        else if (std::memcmp(a.s, b.s, sizeof a.s)) what = "float registers";
        else if (a.ticks != b.ticks) what = "ticks";
        else if (a.exit != b.exit || a.svc != b.svc || a.thumb != b.thumb) what = "exit";
        else if (std::memcmp(ram_after.data(), mem + kRam, kRamSize)) what = "memory";
        else if (std::memcmp(code_after.data(), mem + code_base, code_size)) what = "code";
        if (!what) { ++same; continue; }
        ++different;
        if (shown++ < 12) std::printf("start %08x: %s differ: pc %08x / %08x, ticks %llu / %llu, rounds %ld / %ld\n", first.r[15], what, a.r[15], b.r[15],
                                      (unsigned long long)a.ticks, (unsigned long long)b.ticks, rounds[0], rounds[1]);
    }
    std::printf("%ld starts: %ld end the same, %ld at the same missing memory, %ld at the time limit, %ld DIFFERENT; %ld calls and returns went straight, %ld starts with more than 20\n",
                count, same, faults, slices, different, calls, deep);
    return different != 0;
}
