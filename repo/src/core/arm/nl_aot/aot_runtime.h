// Copyright 2026 Samus Returns port
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// Runtime for the ahead-of-time recompiled Samus Returns code (tools/nl/recomp/generate.py).
//
// Each generated function holds the code reachable from one guest entry point, with calls,
// returns, indirect branches and system calls leaving it: the guest call stack stays in guest
// memory. A function starts at the PC in r[15]: its entry, a return site after a call, or a
// loop head (where it yields when the time slice ends).
//
// A guest call is a host call too (by the dispatcher's table, Ctx::chain), and a guest return a
// host return: the processor predicts both. That is a shortcut only: a caller goes on in place
// when the called function came back to the address after the call, and else returns to its own
// caller, up to the dispatcher (native/runtime/dispatch.cpp rt_run), which goes on at r[15]
// wherever that is. So a system call, the end of the time slice or an instruction for the
// interpreter still leaves everything, with the guest's state all in Ctx.
//
// Guest memory is one block of host memory (Ctx::base); a table says which 64 KiB pieces of it
// are there, and the others go to the callbacks. The stack and a function's constants are not looked up. Floating point uses the host's SSE with MXCSR set from the
// guest FPSCR (flush-to-zero as denormals-are-zero plus flush-to-zero, and the rounding mode);
// default-NaN mode is applied after each operation.

#pragma once

#include <cstdint>
#include <cstring>
#include <emmintrin.h>
#include <xmmintrin.h>

// The generated code is compiled at -O1 to keep its build time down; the small helpers it calls
// on every instruction must still inline.
#define NL_AOT_INLINE inline __attribute__((always_inline))

namespace NlAot {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s8 = std::int8_t;
using s16 = std::int16_t;
using s32 = std::int32_t;
using s64 = std::int64_t;

enum class Exit : u32 {
    Branch,    ///< Continue at r[15] (and Thumb state `thumb`)
    Svc,       ///< System call `svc`; r[15] is the next instruction
    Interpret, ///< r[15] is an instruction the generator left to the interpreter
    Patched,   ///< r[15] was rewritten in memory (patchable.txt): the interpreter runs it
};

/// Slow paths: the memory system for places with nothing behind them.
struct MemoryCallbacks {
    void* user = nullptr;
    u8 (*read8)(void*, u32) = nullptr;
    u16 (*read16)(void*, u32) = nullptr;
    u32 (*read32)(void*, u32) = nullptr;
    void (*write8)(void*, u32, u8) = nullptr;
    void (*write16)(void*, u32, u16) = nullptr;
    void (*write32)(void*, u32, u32) = nullptr;
    bool (*write_exclusive32)(void*, u32, u32 value, u32 expected) = nullptr;
    bool (*write_exclusive64)(void*, u32, u64 value, u64 expected) = nullptr;
};

struct Ctx;
using Handler = void (*)(Ctx&);

struct Ctx {
    u32 r[16]{};
    u32 n = 0, z = 0, c = 0, v = 0; ///< Condition flags, 0 or 1
    u32 q = 0;                      ///< Sticky saturation flag
    u32 ge = 0;                     ///< GE[3:0]
    u32 cpsr_rest = 0x10;           ///< CPSR bits other than NZCVQ, GE and T (mode, masks)
    u32 thumb = 0;
    u32 s[32]{}; ///< VFP S0-S31; D0-D15 alias consecutive pairs
    u32 fpscr = 0;
    u32 tls_ro = 0, tls_rw = 0; ///< CP15 c13 thread registers
    u64 ticks = 0;              ///< Instructions executed in this run
    u64 budget = 0;             ///< Yield at loop heads once ticks reach this
    Exit exit = Exit::Branch;
    u32 svc = 0;
    u32 excl_valid = 0, excl_addr = 0;
    u64 excl_value = 0;
    const u8* there = nullptr;  ///< by 64 KiB piece of guest memory: 1 when it is there, at base + address
    u8* base = nullptr;
    const Handler* chain = nullptr; ///< by (address - text base) / 4: the ARM function to call there, or null: by the dispatcher
    u64 stack_limit = 0;        ///< no host calls below this host stack address: back to the dispatcher, which starts afresh
    u64 returns = 0;            ///< bit (address >> 2) & 63 of each return address with a hook: those `chain` decides
    MemoryCallbacks mem;
};

struct Entry {
    u32 pc;
    u32 thumb;
    Handler handler;
};

/// Whether a call that came back to `at` goes on in the function that made it. Not where the program has a hook on the
/// return address: back to the dispatcher, which runs it.
NL_AOT_INLINE bool Goes(const Ctx& c, u32 at, u32 index) {
    return !(c.returns >> ((at >> 2) & 63) & 1) || c.chain[index];
}

// -- memory ---------------------------------------------------------------------------------

// The slow paths are kept out of the functions' way: called once in a blue moon, yet each function would have to keep its
// registers safe from them (preserve_most: they keep the registers themselves).
#if defined(__has_attribute)
#if __has_attribute(preserve_most)
#define NL_AOT_SLOW static __attribute__((noinline, cold, preserve_most))
#endif
#endif
#ifndef NL_AOT_SLOW
#define NL_AOT_SLOW static __attribute__((noinline, cold))
#endif
NL_AOT_SLOW u32 SlowR8(Ctx& c, u32 a) { return c.mem.read8(c.mem.user, a); }
NL_AOT_SLOW u32 SlowR16(Ctx& c, u32 a) { return c.mem.read16(c.mem.user, a); }
NL_AOT_SLOW u32 SlowR32(Ctx& c, u32 a) { return c.mem.read32(c.mem.user, a); }
NL_AOT_SLOW void SlowW8(Ctx& c, u32 a, u32 v) { c.mem.write8(c.mem.user, a, static_cast<u8>(v)); }
NL_AOT_SLOW void SlowW16(Ctx& c, u32 a, u32 v) { c.mem.write16(c.mem.user, a, static_cast<u16>(v)); }
NL_AOT_SLOW void SlowW32(Ctx& c, u32 a, u32 v) { c.mem.write32(c.mem.user, a, v); }

// S: at a place that is there for certain (the stack, a function's constants).
NL_AOT_INLINE u8 R8S(u8* m, u32 a) { return m[a]; }
NL_AOT_INLINE u16 R16S(u8* m, u32 a) { u16 v; std::memcpy(&v, m + a, 2); return v; }
NL_AOT_INLINE u32 R32S(u8* m, u32 a) { u32 v; std::memcpy(&v, m + a, 4); return v; }
NL_AOT_INLINE void W8S(u8* m, u32 a, u32 v) { m[a] = static_cast<u8>(v); }
NL_AOT_INLINE void W16S(u8* m, u32 a, u32 v) { const u16 h = static_cast<u16>(v); std::memcpy(m + a, &h, 2); }
NL_AOT_INLINE void W32S(u8* m, u32 a, u32 v) { std::memcpy(m + a, &v, 4); }

// B: `ok` was looked up for all of a transfer of several registers (There).
NL_AOT_INLINE bool There(const u8* t, u32 a, u32 size) { return __builtin_expect(t[a >> 16] & t[(a + size - 1) >> 16], 1); }
NL_AOT_INLINE u32 R32B(Ctx& c, bool ok, u8* m, u32 a) { return __builtin_expect(ok, 1) ? R32S(m, a) : SlowR32(c, a); }
NL_AOT_INLINE void W32B(Ctx& c, bool ok, u8* m, u32 a, u32 v) { if (__builtin_expect(ok, 1)) W32S(m, a, v); else SlowW32(c, a, v); }

// L: with the table and the memory's address in the generated function's locals.
NL_AOT_INLINE u8 R8L(Ctx& c, const u8* t, u8* m, u32 a) { return __builtin_expect(t[a >> 16], 1) ? R8S(m, a) : static_cast<u8>(SlowR8(c, a)); }
NL_AOT_INLINE u16 R16L(Ctx& c, const u8* t, u8* m, u32 a) { return __builtin_expect(t[a >> 16], 1) ? R16S(m, a) : static_cast<u16>(SlowR16(c, a)); }
NL_AOT_INLINE u32 R32L(Ctx& c, const u8* t, u8* m, u32 a) { return __builtin_expect(t[a >> 16], 1) ? R32S(m, a) : SlowR32(c, a); }
NL_AOT_INLINE void W8L(Ctx& c, const u8* t, u8* m, u32 a, u32 v) { if (__builtin_expect(t[a >> 16], 1)) W8S(m, a, v); else SlowW8(c, a, v); }
NL_AOT_INLINE void W16L(Ctx& c, const u8* t, u8* m, u32 a, u32 v) { if (__builtin_expect(t[a >> 16], 1)) W16S(m, a, v); else SlowW16(c, a, v); }
NL_AOT_INLINE void W32L(Ctx& c, const u8* t, u8* m, u32 a, u32 v) { if (__builtin_expect(t[a >> 16], 1)) W32S(m, a, v); else SlowW32(c, a, v); }

NL_AOT_INLINE u8 R8(Ctx& c, u32 a) { return R8L(c, c.there, c.base, a); }
NL_AOT_INLINE u16 R16(Ctx& c, u32 a) { return R16L(c, c.there, c.base, a); }
NL_AOT_INLINE void W8(Ctx& c, u32 a, u32 v) { W8L(c, c.there, c.base, a, v); }
NL_AOT_INLINE void W16(Ctx& c, u32 a, u32 v) { W16L(c, c.there, c.base, a, v); }

// Exclusive access: one guest core runs the application, so a value check suffices.
inline u32 LoadExclusive(Ctx& c, u32 a, u32 value) {
    c.excl_valid = 1;
    c.excl_addr = a;
    c.excl_value = value;
    return value;
}
template <int Size>
inline u32 StoreExclusive(Ctx& c, u32 a, u32 value) {
    if (!c.excl_valid || c.excl_addr != a) {
        c.excl_valid = 0;
        return 1;
    }
    c.excl_valid = 0;
    if constexpr (Size == 4) {
        return c.mem.write_exclusive32(c.mem.user, a, value, static_cast<u32>(c.excl_value)) ? 0 : 1;
    } else {
        // Byte and halfword: compare and write through the plain path.
        const u32 current = Size == 1 ? R8(c, a) : R16(c, a);
        const u32 mask = Size == 1 ? 0xFFu : 0xFFFFu;
        if (current != (c.excl_value & mask)) return 1;
        if (Size == 1) W8(c, a, value); else W16(c, a, value);
        return 0;
    }
}

inline void LoadExclusive64(Ctx& c, u32 a, u32 lo, u32 hi) {
    c.excl_valid = 1;
    c.excl_addr = a;
    c.excl_value = (static_cast<u64>(hi) << 32) | lo;
}
inline u32 StoreExclusive64(Ctx& c, u32 a, u32 lo, u32 hi) {
    if (!c.excl_valid || c.excl_addr != a) {
        c.excl_valid = 0;
        return 1;
    }
    c.excl_valid = 0;
    return c.mem.write_exclusive64(c.mem.user, a, (static_cast<u64>(hi) << 32) | lo, c.excl_value) ? 0 : 1;
}

// -- integer helpers ------------------------------------------------------------------------

NL_AOT_INLINE u32 Ror(u32 v, u32 n) {
    n &= 31;
    return n ? (v >> n) | (v << (32 - n)) : v;
}

/// Shift by a register (ARM): value and carry out. Type 0 LSL, 1 LSR, 2 ASR, 3 ROR.
NL_AOT_INLINE u32 ShiftReg(u32 type, u32 v, u32 amount, u32 carry_in, u32* carry) {
    amount &= 0xFF;
    if (amount == 0) { *carry = carry_in; return v; }
    switch (type) {
    case 0:
        if (amount < 32) { *carry = (v >> (32 - amount)) & 1; return v << amount; }
        *carry = amount == 32 ? (v & 1) : 0;
        return 0;
    case 1:
        if (amount < 32) { *carry = (v >> (amount - 1)) & 1; return v >> amount; }
        *carry = amount == 32 ? (v >> 31) : 0;
        return 0;
    case 2:
        if (amount < 32) { *carry = (v >> (amount - 1)) & 1; return static_cast<u32>(static_cast<s32>(v) >> amount); }
        *carry = v >> 31;
        return (v >> 31) ? 0xFFFFFFFFu : 0u;
    default:
        if ((amount & 31) == 0) { *carry = v >> 31; return v; }
        *carry = (v >> ((amount & 31) - 1)) & 1;
        return Ror(v, amount);
    }
}

NL_AOT_INLINE u32 AddFlags(Ctx& c, u32 a, u32 b, u32 carry) {
    const u64 wide = static_cast<u64>(a) + b + carry;
    const u32 x = static_cast<u32>(wide);
    c.n = x >> 31;
    c.z = x == 0;
    c.c = static_cast<u32>(wide >> 32);
    c.v = ((a ^ x) & (b ^ x)) >> 31;
    return x;
}
NL_AOT_INLINE u32 Logical(Ctx& c, u32 x, u32 carry) {
    c.n = x >> 31;
    c.z = x == 0;
    c.c = carry;
    return x;
}
NL_AOT_INLINE u32 NZ(Ctx& c, u32 x) {
    c.n = x >> 31;
    c.z = x == 0;
    return x;
}

// The same on flags held in the generated function's locals.
NL_AOT_INLINE u32 AddFlagsL(u32& n, u32& z, u32& c, u32& v, u32 a, u32 b, u32 carry) {
    const u64 wide = static_cast<u64>(a) + b + carry;
    const u32 x = static_cast<u32>(wide);
    n = x >> 31;
    z = x == 0;
    c = static_cast<u32>(wide >> 32);
    v = ((a ^ x) & (b ^ x)) >> 31;
    return x;
}
NL_AOT_INLINE u32 LogicalL(u32& n, u32& z, u32& c, u32 x, u32 carry) {
    n = x >> 31;
    z = x == 0;
    c = carry;
    return x;
}
NL_AOT_INLINE u32 NZL(u32& n, u32& z, u32 x) {
    n = x >> 31;
    z = x == 0;
    return x;
}

inline u32 SignedSat(Ctx& c, s64 value, u32 bits) {
    const s64 max = (s64{1} << (bits - 1)) - 1, min = -(s64{1} << (bits - 1));
    if (value > max) { c.q = 1; return static_cast<u32>(max); }
    if (value < min) { c.q = 1; return static_cast<u32>(min); }
    return static_cast<u32>(value);
}
inline u32 UnsignedSat(Ctx& c, s64 value, u32 bits) {
    const s64 max = (s64{1} << bits) - 1;
    if (value > max) { c.q = 1; return static_cast<u32>(max); }
    if (value < 0) { c.q = 1; return 0; }
    return static_cast<u32>(value);
}
/// Signed add that sets Q on 32-bit overflow but keeps the wrapped result (SMLAxy, SMLAD...).
inline u32 AddQ(Ctx& c, s64 a, s64 b) {
    const s64 x = a + b;
    if (x != static_cast<s32>(x)) c.q = 1;
    return static_cast<u32>(x);
}
inline u32 Clz(u32 v) {
    return v ? static_cast<u32>(__builtin_clz(v)) : 32u;
}

/// Parallel add/subtract (ARMv6 media). Kind: 0 signed, 1 saturating, 2 halving (signed);
/// 4 unsigned, 5 unsigned saturating, 6 unsigned halving. Op: 0 ADD16, 1 ASX, 2 SAX, 3 SUB16,
/// 4 ADD8, 7 SUB8.
inline u32 Parallel(Ctx& c, u32 kind, u32 op, u32 a, u32 b) {
    const bool is_unsigned = kind >= 4;
    const u32 mode = kind & 3; // 0 plain (sets GE), 1 saturating, 2 halving
    const bool bytes = op >= 4;
    const u32 lanes = bytes ? 4 : 2, width = bytes ? 8 : 16, mask = bytes ? 0xFFu : 0xFFFFu;
    u32 result = 0, ge = 0;
    for (u32 i = 0; i < lanes; ++i) {
        auto lane = [&](u32 x, u32 index) -> s64 {
            const u32 raw = (x >> (index * width)) & mask;
            if (is_unsigned) return raw;
            return bytes ? static_cast<s8>(raw) : static_cast<s16>(raw);
        };
        s64 left = lane(a, i), right;
        bool subtract;
        if (op == 1) { right = lane(b, 1 - i); subtract = i == 0; }      // ASX
        else if (op == 2) { right = lane(b, 1 - i); subtract = i == 1; } // SAX
        else { right = lane(b, i); subtract = op == 3 || op == 7; }
        s64 x = subtract ? left - right : left + right;
        if (mode == 0) {
            const bool ok = is_unsigned ? (subtract ? x >= 0 : x >= static_cast<s64>(mask) + 1) : x >= 0;
            if (ok) ge |= (bytes ? 1u : 3u) << (i * (bytes ? 1 : 2));
        } else if (mode == 1) {
            const s64 hi = is_unsigned ? static_cast<s64>(mask) : static_cast<s64>(mask >> 1);
            const s64 lo = is_unsigned ? 0 : -static_cast<s64>(mask >> 1) - 1;
            x = x > hi ? hi : (x < lo ? lo : x);
        } else {
            x >>= 1;
        }
        result |= (static_cast<u32>(x) & mask) << (i * width);
    }
    if (mode == 0) c.ge = ge;
    return result;
}

inline u32 Cpsr(const Ctx& c) {
    return (c.n << 31) | (c.z << 30) | (c.c << 29) | (c.v << 28) | (c.q << 27) | (c.ge << 16) |
           (c.thumb << 5) | c.cpsr_rest;
}
inline void SetCpsrFlags(Ctx& c, u32 value, bool control) {
    c.n = value >> 31;
    c.z = (value >> 30) & 1;
    c.c = (value >> 29) & 1;
    c.v = (value >> 28) & 1;
    c.q = (value >> 27) & 1;
    c.ge = (value >> 16) & 0xF;
    if (control) c.cpsr_rest = (c.cpsr_rest & 0xFFFFFF00u) | (value & 0xDFu);
}

// -- branches -------------------------------------------------------------------------------

/// Whether a function may call the next one itself: time left in the slice, and host stack.
NL_AOT_INLINE bool MayCall(const Ctx& c, u64 ticks) {
    return __builtin_expect(ticks < c.budget, 1) && __builtin_expect(reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0)) > c.stack_limit, 1);
}

/// BX-style branch: bit 0 selects Thumb.
NL_AOT_INLINE void BranchX(Ctx& c, u32 target) {
    c.thumb = target & 1;
    c.r[15] = target & (c.thumb ? ~1u : ~3u);
}

// -- floating point -------------------------------------------------------------------------

constexpr u32 FpscrDn = 1u << 25;
constexpr u32 FpscrFz = 1u << 24;

/// MXCSR for a guest FPSCR: flush-to-zero (inputs and outputs) and the rounding mode.
inline u32 MxcsrFor(u32 fpscr, u32 host) {
    static constexpr u32 rounding[4] = {0x0000, 0x4000, 0x2000, 0x6000}; // RN, RP, RM, RZ
    u32 m = host & ~(0x6000u | 0x8040u);
    m |= rounding[(fpscr >> 22) & 3];
    if (fpscr & FpscrFz) m |= 0x8040u; // FTZ | DAZ
#ifdef NL_A64_DEFAULT_NAN
    m &= ~NL_A64_DEFAULT_NAN;
    if (fpscr & FpscrDn) m |= NL_A64_DEFAULT_NAN;
#endif
    return m | 0x1F80u;                // all exceptions masked
}

inline void SetFpscr(Ctx& c, u32 value) {
    c.fpscr = value;
    _mm_setcsr(MxcsrFor(value, _mm_getcsr()));
}

NL_AOT_INLINE float F(const Ctx& c, u32 i) {
    float f;
    std::memcpy(&f, &c.s[i], 4);
    return f;
}
NL_AOT_INLINE void SetF(Ctx& c, u32 i, float f) {
    std::memcpy(&c.s[i], &f, 4);
}
NL_AOT_INLINE double D(const Ctx& c, u32 i) {
    double d;
    std::memcpy(&d, &c.s[i * 2], 8);
    return d;
}
NL_AOT_INLINE void SetD(Ctx& c, u32 i, double d) {
    std::memcpy(&c.s[i * 2], &d, 8);
}
// Default-NaN mode. AArch64's processor has it (MxcsrFor).
NL_AOT_INLINE float NanF(const Ctx& c, float x) {
#ifdef NL_A64_DEFAULT_NAN
    return x;
#endif
    if (x != x && (c.fpscr & FpscrDn)) {
        const u32 bits = 0x7FC00000u;
        std::memcpy(&x, &bits, 4);
    }
    return x;
}
NL_AOT_INLINE double NanD(const Ctx& c, double x) {
#ifdef NL_A64_DEFAULT_NAN
    return x;
#endif
    if (x != x && (c.fpscr & FpscrDn)) {
        const u64 bits = 0x7FF8000000000000ull;
        std::memcpy(&x, &bits, 8);
    }
    return x;
}
NL_AOT_INLINE float SqrtF(float x) {
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}
NL_AOT_INLINE double SqrtD(double x) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_set_sd(0.0), _mm_set_sd(x)));
}
NL_AOT_INLINE u32 AbsBits(u32 v) {
    return v & 0x7FFFFFFFu;
}
NL_AOT_INLINE u32 NegBits(u32 v) {
    return v ^ 0x80000000u;
}
/// FCMP: NZCV in FPSCR. Equal 0110, less 1000, greater 0010, unordered 0011.
template <typename T>
NL_AOT_INLINE void Compare(Ctx& c, T a, T b) {
    u32 f;
    if (a != a || b != b) f = 0x3;
    else if (a == b) f = 0x6;
    else if (a < b) f = 0x8;
    else f = 0x2;
    c.fpscr = (c.fpscr & 0x0FFFFFFFu) | (f << 28);
}
/// The same with FMSTAT right after it: straight into the CPU's flags, FPSCR's left as they were.
template <typename T>
NL_AOT_INLINE void CompareFlagsL(u32& n, u32& z, u32& c, u32& v, T a, T b) {
    const bool less = a < b;
    n = less;
    z = a == b;
    c = !less;
    v = __builtin_isunordered(a, b);
}
/// A single-precision register held in a local of the generated function, and as bits.
NL_AOT_INLINE float AsF(u32 v) { float f; std::memcpy(&f, &v, 4); return f; }
NL_AOT_INLINE u32 AsU(float f) { u32 v; std::memcpy(&v, &f, 4); return v; }
NL_AOT_INLINE float LoadF(u8* m, u32 a) { float f; std::memcpy(&f, m + a, 4); return f; }
NL_AOT_INLINE float R32LF(Ctx& c, const u8* t, u8* m, u32 a) { return __builtin_expect(t[a >> 16], 1) ? LoadF(m, a) : AsF(SlowR32(c, a)); }
NL_AOT_INLINE float R32BF(Ctx& c, bool ok, u8* m, u32 a) { return __builtin_expect(ok, 1) ? LoadF(m, a) : AsF(SlowR32(c, a)); }
NL_AOT_INLINE float R32SF(u8* m, u32 a) { return LoadF(m, a); }
/// Float to integer, saturating; NaN gives 0. Rounds toward zero or with the current mode.
inline u32 ToS32(double x, bool toward_zero) {
#ifdef __aarch64__   // (its conversion is the guest's: saturating, 0 for a NaN)
    u32 r;
    if (!toward_zero) __asm__("frinti %d0, %d1" : "=w"(x) : "w"(x));
    __asm__("fcvtzs %w0, %d1" : "=r"(r) : "w"(x));
    return r;
#endif
    if (x != x) return 0;
    if (x >= 2147483648.0) {
        const s64 i = toward_zero ? _mm_cvttsd_si64(_mm_set_sd(x)) : _mm_cvtsd_si64(_mm_set_sd(x));
        if (x >= 4.0e18 || i > 0x7FFFFFFF) return 0x7FFFFFFFu;
    }
    if (x <= -2147483649.0) return 0x80000000u;
    const s64 i = toward_zero ? _mm_cvttsd_si64(_mm_set_sd(x)) : _mm_cvtsd_si64(_mm_set_sd(x));
    if (i > 0x7FFFFFFF) return 0x7FFFFFFFu;
    if (i < -0x80000000LL) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(i));
}
inline u32 ToU32(double x, bool toward_zero) {
#ifdef __aarch64__
    u32 r;
    if (!toward_zero) __asm__("frinti %d0, %d1" : "=w"(x) : "w"(x));
    __asm__("fcvtzu %w0, %d1" : "=r"(r) : "w"(x));
    return r;
#endif
    if (x != x) return 0;
    if (x >= 4294967296.0) return 0xFFFFFFFFu;
    if (x <= -1.0) {
        const s64 i = toward_zero ? _mm_cvttsd_si64(_mm_set_sd(x)) : _mm_cvtsd_si64(_mm_set_sd(x));
        if (i < 0) return 0;
    }
    const s64 i = toward_zero ? _mm_cvttsd_si64(_mm_set_sd(x)) : _mm_cvtsd_si64(_mm_set_sd(x));
    if (i < 0) return 0;
    if (i > 0xFFFFFFFFLL) return 0xFFFFFFFFu;
    return static_cast<u32>(i);
}

} // namespace NlAot
