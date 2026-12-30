/* pica_vsjit.h (pica_sw.c, on the Switch): the game's vertex shaders as AArch64 code, made at run time.
 *
 * The Switch shades every vertex on its processor (its OpenGL runs no PICA vertex shaders, pica_gl.c): 30,000 a picture in
 * Super Mario 3D Land's course 1-1. Each program becomes a function that shades a run of vertices, from arrays of its
 * inputs (pica_sw.c shade_jit fetches them) straight into the renderer's vertices.
 *
 * The game's programs are one large shader with switches (the bool uniforms, set for each draw): the code is made for the
 * switches as they stand, so what they leave out is not there. The PICA's registers live in the processor's (vj_alloc: the
 * most used, the draw's constants too, the rest in memory); rows of a matrix times the same vector are done together
 * (vj_matrix). A product where one side is 0 is 0 on the PICA whatever the other is: looked at only where the other can be
 * infinite, after a reciprocal (`taint`). (Until 2026-12-29 every register was in memory, every switch looked at for each
 * vertex and every product checked: 2.5 times the time.)
 *
 * Sums are not added up in vs_run's order, and MAD is one operation: the last bits differ from it. With `exact` (the
 * checks: PWR_VS_CHECK=1, tools/vsjit-check.sh) the results are vs_run's to the bit. The same flow as vs_run: CALL, IF,
 * LOOP and BREAK as its nested runs, jumps within one. A program with a jump into another block or loops three deep is
 * left to vb_run. DST, EX2, LG2 and LITP call vs_run's own C.
 *
 * Programs are kept by their entry point, the words they read, the switches they look at and the output map (the game
 * uploads one program over another some 40 times a frame: each upload looks the program up again by a hash of those
 * words). The code goes to libnx's JIT buffer (nx.c: nl_nx_jit_put). PWR_VS_NO_JIT=1: vb_run.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define VJ_BATCH 64   /* vertices a call at most */
typedef struct {      /* (the code knows the places of these) */
    const V4 *in;           /*  0: [16][VJ_BATCH], by input register */
    const V4 *consts;       /*  8: the 96 float uniforms, with three of 1, 1, 1, 1 before and after them (vj_consts) */
    const uint32_t *regs;   /* 16: the PICA registers (the integer uniforms: 0x2B1-0x2B4) */
    const void *patterns;   /* 24: a TBL pattern for each of the 256 swizzles */
    float *out;             /* 32: Vtx */
    uint64_t n;             /* 40 */
    const float *place;     /* 48: { sx, sy, 1, 1 }, { ox, oy, 0, 0 }: the position's scale, and offset times w; or NULL */
    float *st;              /* 56: VJ_ST_FLOATS of room: registers without a place in the processor, and the calls' */
    const V4 *ones;         /* 64: four of 1, 1, 1, 1 */
} VjRun;
#define VJ_ST_FLOATS 400
#define VJ_CONSTS (3 + 96 + 3)
typedef void (*VjFn)(const VjRun *);

/* registers: x0 the room (temporaries at 256, outputs at 512, the calls' from 768, their saved registers from 1024), x1 the
   float uniforms, x2 the PICA registers, x3 the swizzle patterns, x5 the 1.0s, x19 the inputs, x20 the vertices, x21 how
   many, x22 the placing; w12 a0.x, w13 a0.y, w14 aL, w15 cmp.x, w6 cmp.y, w7/w8 and w16/w17 two loops' counts and steps,
   w9-w11 scratch; v0-v7 scratch, v30 the 1.0s, v31 0, v8-v29 the PICA's registers */
enum { VJ_ST = 0, VJ_CF = 1, VJ_RG = 2, VJ_SW = 3, VJ_ON = 5, VJ_IN = 19, VJ_OUT = 20, VJ_N = 21, VJ_PL = 22 };
enum { VJ_A0X = 12, VJ_A0Y = 13, VJ_AL = 14, VJ_CX = 15, VJ_CY = 6 };
enum { VJ_TMP = 16, VJ_O = 32, VJ_C = 48, VJ_REGS = 48 + 96 };   /* uses, home: inputs, temporaries, outputs, uniforms */

#define VJ_MAXLAB 8192
#define VJ_MAXFIX 16384
typedef struct {
    uint32_t *c; uint32_t n, cap; int bad;
    int32_t lab[VJ_MAXLAB]; uint16_t lab_taint[VJ_MAXLAB]; int nlab;
    uint32_t fix_at[VJ_MAXFIX]; int32_t fix_lab[VJ_MAXFIX]; int nfix;
    const uint32_t *pw, *sw;
    uint32_t used[(4096 + 128) / 32];   /* the words it read: program 0-4095, swizzles 4096- */
    uint32_t bools, bools_used;         /* the switches, and those looked at */
    int loops, exitl;
    const char *why;                    /* why it was left to vb_run */
    /* the registers */
    uint32_t uses[VJ_REGS]; uint8_t first[48];   /* first: 1 written whole before anything else, 2 not */
    int8_t home[VJ_REGS];
    int maybe;                          /* what comes may not run (in a condition, or past a jump) */
    int back;                           /* a jump back: what may be infinite is not known */
    int exact, odd;                     /* vs_run's results to the bit; a uniform is infinite or no number */
    int no_matrix, calls, flags, rel;
    uint16_t taint;                     /* temporaries that may be infinite */
} VJ;

static void vj_w(VJ *j, uint32_t w) { if (j->n < j->cap) j->c[j->n++] = w; else { j->bad = 1; j->why = "too long"; } }
static void vj_no(VJ *j, const char *why) { if (!j->bad) j->why = why; j->bad = 1; }
static int vj_label(VJ *j) { if (j->nlab >= VJ_MAXLAB) { vj_no(j, "labels"); return 0; } j->lab[j->nlab] = -1; j->lab_taint[j->nlab] = 0; return j->nlab++; }
static void vj_bind(VJ *j, int l) { j->lab[l] = (int32_t)j->n; j->taint |= j->lab_taint[l]; }
static int vj_label_at(VJ *j, uint32_t at) { const int l = vj_label(j); j->lab[l] = (int32_t)at; return l; }
static void vj_b(VJ *j, int l) {   /* B label */
    if (j->nfix >= VJ_MAXFIX) { vj_no(j, "branches"); return; }
    j->fix_at[j->nfix] = j->n; j->fix_lab[j->nfix++] = l; j->lab_taint[l] |= j->taint;
    vj_w(j, 0x14000000u);
}
static int vj_resolve(VJ *j) {
    for (int i = 0; i < j->nfix; i++) {
        const int32_t t = j->lab[j->fix_lab[i]];
        if (t < 0) return -1;
        j->c[j->fix_at[i]] |= (uint32_t)(t - (int32_t)j->fix_at[i]) & 0x3ffffffu;
    }
    return 0;
}
static void vj_use(VJ *j, uint32_t w) { j->used[w >> 5] |= 1u << (w & 31); }

/* ---- instructions ---- */
static void vj_ldrq(VJ *j, int vt, int xn, uint32_t off) { vj_w(j, 0x3DC00000u | (off / 16) << 10 | (uint32_t)xn << 5 | (uint32_t)vt); }
static void vj_strq(VJ *j, int vt, int xn, uint32_t off) { vj_w(j, 0x3D800000u | (off / 16) << 10 | (uint32_t)xn << 5 | (uint32_t)vt); }
static void vj_3(VJ *j, uint32_t op, int d, int n, int m) { vj_w(j, op | (uint32_t)m << 16 | (uint32_t)n << 5 | (uint32_t)d); }
static void vj_2(VJ *j, uint32_t op, int d, int n) { vj_w(j, op | (uint32_t)n << 5 | (uint32_t)d); }
#define VJ_FADD   0x4E20D400u   /* .4s */
#define VJ_FADDP  0x6E20D400u
#define VJ_FADDPS 0x7E30D800u   /* s <- .2s */
#define VJ_FMUL   0x6E20DC00u
#define VJ_FMULE  0x4F809000u   /* by one of m's four */
#define VJ_FMLA   0x4E20CC00u
#define VJ_FMLAE  0x4F801000u
#define VJ_FCMGE  0x6E20E400u
#define VJ_FCMGT  0x6EA0E400u
#define VJ_FABS   0x4EA0F800u
#define VJ_FMINNM 0x4EA0C400u
#define VJ_AND    0x4E201C00u   /* .16b */
#define VJ_BIC    0x4E601C00u
#define VJ_ORR    0x4EA01C00u
#define VJ_BSL    0x6E601C00u
#define VJ_TBL    0x4E000000u
#define VJ_FNEG   0x6EA0F800u
#define VJ_FRINTM 0x4E219800u
#define VJ_FCMEQZ 0x4EA0D800u
#define VJ_SFADD  0x1E202800u   /* scalar s */
#define VJ_SFDIV  0x1E201800u
#define VJ_SFSQRT 0x1E21C000u
#define VJ_FCMP   0x1E202000u
#define VJ_FCVTZS 0x1E380000u   /* w <- s */
static void vj_e(VJ *j, uint32_t op, int d, int n, int m, int k) { vj_3(j, op | (uint32_t)(k & 1) << 21 | (uint32_t)(k >> 1) << 11, d, n, m); }   /* VJ_FMULE, VJ_FMLAE by vm.s[k] */
static void vj_mov(VJ *j, int d, int n) { if (d != n) vj_3(j, VJ_ORR, d, n, n); }
static void vj_zero(VJ *j, int d) { vj_w(j, 0x6F00E400u | (uint32_t)d); }   /* MOVI vd.2d, #0 */
static void vj_dupv(VJ *j, int d, int n, int k) { vj_w(j, 0x4E000400u | (uint32_t)(k << 3 | 4) << 16 | (uint32_t)n << 5 | (uint32_t)d); }   /* DUP vd.4s, vn.s[k] */
static void vj_dups(VJ *j, int d, int n, int k) { vj_w(j, 0x5E000400u | (uint32_t)(k << 3 | 4) << 16 | (uint32_t)n << 5 | (uint32_t)d); }   /* DUP sd, vn.s[k] */
static void vj_ins(VJ *j, int d, int i, int n, int k) { vj_w(j, 0x6E000400u | (uint32_t)(i << 3 | 4) << 16 | (uint32_t)k << 13 | (uint32_t)n << 5 | (uint32_t)d); }   /* INS vd.s[i], vn.s[k] */
static void vj_insd(VJ *j, int d, int i, int n, int k) { vj_w(j, 0x6E000400u | (uint32_t)(i << 4 | 8) << 16 | (uint32_t)k << 14 | (uint32_t)n << 5 | (uint32_t)d); }  /* INS vd.d[i], vn.d[k] */
static void vj_clear_lane(VJ *j, int d, int i) { vj_w(j, 0x4E001C00u | (uint32_t)(i << 3 | 4) << 16 | 31u << 5 | (uint32_t)d); }   /* INS vd.s[i], wzr */
static void vj_ldrw(VJ *j, int wt, int xn, uint32_t off) { vj_w(j, 0xB9400000u | (off / 4) << 10 | (uint32_t)xn << 5 | (uint32_t)wt); }
static void vj_movw(VJ *j, int d, int m) { vj_w(j, 0x2A0003E0u | (uint32_t)m << 16 | (uint32_t)d); }        /* MOV wd, wm */
static void vj_movz(VJ *j, int d, uint32_t imm) { vj_w(j, 0x52800000u | imm << 5 | (uint32_t)d); }        /* MOV wd, #imm */
static void vj_not1(VJ *j, int d, int n) { vj_w(j, 0x52000000u | (uint32_t)n << 5 | (uint32_t)d); }      /* EOR wd, wn, #1 */
static void vj_cset(VJ *j, int d, int cond) { vj_w(j, 0x1A9F07E0u | (uint32_t)(cond ^ 1) << 12 | (uint32_t)d); }
static void vj_skip_cbz(VJ *j, int nz, int rt) { vj_w(j, (nz ? 0x35000000u : 0x34000000u) | 2u << 5 | (uint32_t)rt); }   /* CB(N)Z wt, past the next */
static void vj_pair(VJ *j, uint32_t base, int t1, int t2, int xn, int off) { vj_w(j, base | ((uint32_t)(off / 8) & 0x7f) << 15 | (uint32_t)t2 << 10 | (uint32_t)xn << 5 | (uint32_t)t1); }
#define VJ_STPX 0xA9000000u
#define VJ_LDPX 0xA9400000u
#define VJ_STPD 0x6D000000u
#define VJ_LDPD 0x6D400000u

/* ---- the PICA's registers ---- */
static void vj_first(VJ *j, uint32_t r, int whole) { if (!j->first[r]) j->first[r] = whole && !j->maybe ? 1 : 2; }
/* where uniforms idx to idx + n - 1 are: an address and an offset (a0.x, a0.y or aL added for relative ones: 1.0s outside
   the 96, also when some of the n are: they lie around the 96) */
static int vj_consts(VJ *j, uint32_t idx, uint32_t rel, uint32_t n, uint32_t *off) {
    if (!rel) { *off = idx * 16; return VJ_CF; }
    j->rel = 1;
    vj_w(j, 0x11000000u | idx << 10 | (uint32_t)(rel == 1 ? VJ_A0X : rel == 2 ? VJ_A0Y : VJ_AL) << 5 | 10u);   /* ADD w10, wr, #idx */
    vj_w(j, 0x8B20D000u | 10u << 16 | (uint32_t)VJ_CF << 5 | 11u);       /* ADD x11, x1, w10, SXTW #4 */
    if (n > 1) vj_w(j, 0x11000000u | (n - 1) << 10 | 10u << 5 | 10u);    /* ADD w10, w10, #n - 1 */
    vj_w(j, 0x7100001Fu | (95u + n) << 10 | 10u << 5);                  /* CMP w10, #95 + n */
    vj_w(j, 0x9A800000u | (uint32_t)VJ_ON << 16 | 3u << 12 | 11u << 5 | 11u);   /* CSEL x11, x11, x5, LO */
    *off = 0; return 11;
}
/* the register as it is: its own place, or vd with it loaded */
static int vj_reg(VJ *j, int vd, uint32_t idx, uint32_t rel) {
    if (idx < 0x20) {
        j->uses[idx]++;
        if (idx >= VJ_TMP) vj_first(j, idx, 0);
        if (j->home[idx] >= 0) return j->home[idx];
        if (idx < VJ_TMP) vj_ldrq(j, vd, VJ_IN, idx * 16 * VJ_BATCH); else vj_ldrq(j, vd, VJ_ST, idx * 16);
        return vd;
    }
    if (!rel) { j->uses[VJ_C + idx - 0x20]++; if (j->home[VJ_C + idx - 0x20] >= 0) return j->home[VJ_C + idx - 0x20]; }
    uint32_t off; const int x = vj_consts(j, idx - 0x20, rel, 1, &off);
    vj_ldrq(j, vd, x, off);
    return vd;
}
static int vj_tainted(const VJ *j, uint32_t idx) { return j->exact || j->back || (idx < 0x20 ? idx >= VJ_TMP && (j->taint >> (idx - VJ_TMP) & 1) : j->odd); }
/* the one component all of `need` (8: x ... 1: w) take from the source; -1: they differ */
static int vj_same(uint32_t sel, uint32_t need) {
    int k = -1;
    for (int c = 0; c < 4; c++) if (need >> (3 - c) & 1) { const int s = (int)(sel >> (6 - 2 * c) & 3); if (k >= 0 && k != s) return -1; k = s; }
    return k;
}
static int vj_plain(uint32_t sel, uint32_t need) {   /* those of `need` are where they belong */
    for (int c = 0; c < 4; c++) if ((need >> (3 - c) & 1) && (int)(sel >> (6 - 2 * c) & 3) != c) return 0;
    return 1;
}
/* a source: swizzled (as far as `need` asks), negated; in vd, or where the register lives */
static int vj_src(VJ *j, int vd, uint32_t idx, uint32_t sel, uint32_t neg, uint32_t rel, uint32_t need) {
    int r = vj_reg(j, vd, idx, rel);
    if (!vj_plain(sel, need)) {
        const int k = vj_same(sel, need);
        if (k >= 0) vj_dupv(j, vd, r, k);
        else { vj_ldrq(j, 7, VJ_SW, sel * 16); vj_3(j, VJ_TBL, vd, r, 7); }
        r = vd;
    }
    if (neg) { vj_2(j, VJ_FNEG, vd, r); r = vd; }
    return r;
}
/* one component (c of the swizzled source) as the first of a register */
static int vj_scalar(VJ *j, int vd, int r, uint32_t sel, int c) { const int k = (int)(sel >> (6 - 2 * c) & 3); if (!k) return r; vj_dups(j, vd, r, k); return vd; }
static void vj_mul0(VJ *j, int d, int a, int b) {   /* vs_mul: 0 where either is 0 (d: neither a nor b) */
    vj_3(j, VJ_FMUL, d, a, b); vj_2(j, VJ_FCMEQZ, 5, a); vj_2(j, VJ_FCMEQZ, 6, b); vj_3(j, VJ_ORR, 5, 5, 6); vj_3(j, VJ_BIC, d, d, 5);
}
static uint32_t vj_slot(uint32_t dest) { return dest < 0x10 ? VJ_O + dest : dest; }
static int vj_to(const VJ *j, uint32_t dest, uint32_t mask, int vd) { const int h = j->home[vj_slot(dest)]; return mask == 0xf && h >= 0 ? h : vd; }   /* a result's place: its register at once, when whole */
static void vj_put(VJ *j, uint32_t dest, uint32_t mask, int v, int taint) {   /* vs_put (v: not v7) */
    if (!mask) return;
    const uint32_t r = vj_slot(dest); int h = j->home[r];
    j->uses[r] += 2; vj_first(j, r, mask == 0xf);
    if (r < VJ_O) { const uint16_t b = (uint16_t)(1u << (r - VJ_TMP)); if (taint) j->taint |= b; else if (mask == 0xf) j->taint &= (uint16_t)~b; }
    const uint32_t off = dest < 0x10 ? 512 + dest * 16 : dest * 16;
    if (mask == 0xf) { if (h >= 0) vj_mov(j, h, v); else vj_strq(j, v, VJ_ST, off); return; }
    const int mem = h < 0;
    if (mem) { h = 7; vj_ldrq(j, 7, VJ_ST, off); }
    uint32_t m = mask;
    if ((m & 0xc) == 0xc) { vj_insd(j, h, 0, v, 0); m &= 3; }
    else if ((m & 3) == 3) { vj_insd(j, h, 1, v, 1); m &= 0xc; }
    for (int c = 0; c < 4; c++) if (m >> (3 - c) & 1) vj_ins(j, h, c, v, c);
    if (mem) vj_strq(j, 7, VJ_ST, off);
}
/* a result that is one number, in v's first */
static void vj_put1(VJ *j, uint32_t dest, uint32_t mask, int v, int taint) {
    const uint32_t r = vj_slot(dest);
    if (mask && !(mask & (mask - 1)) && j->home[r] >= 0) {
        j->uses[r] += 2; vj_first(j, r, 0);
        if (r < VJ_O && taint) j->taint |= (uint16_t)(1u << (r - VJ_TMP));
        vj_ins(j, j->home[r], mask == 8 ? 0 : mask == 4 ? 1 : mask == 2 ? 2 : 3, v, 0);
        return;
    }
    const int t = vj_to(j, dest, mask, 4);
    if (mask != 8) vj_dupv(j, t, v, 0); else if (t != v) vj_mov(j, t, v);
    vj_put(j, dest, mask, t, taint);
}

/* DST, EX2, LG2 and LITP: vs_run's own C (the room from 768: a, b, the result, cmp.x and cmp.y), called with the code's
   registers kept */
static void vj_h_dst(float *st) { st[200] = 1; st[201] = pmul(st[193], st[197]); st[202] = st[194]; st[203] = st[199]; }
static void vj_h_ex2(float *st) { const float t = exp2f(st[192]); st[200] = st[201] = st[202] = st[203] = t; }
static void vj_h_lg2(float *st) { const float t = log2f(st[192]); st[200] = st[201] = st[202] = st[203] = t; }
static void vj_h_litp(float *st) {
    const float ax = st[192], ay = st[193], az = st[194], aw = st[195];
    st[200] = fmaxf(ax, 0); st[201] = fmaxf(ay, 0); st[202] = az; st[203] = fminf(fmaxf(aw, -127.9961f), 127.9961f);
    int c[2] = { ax >= 0, ay >= 0 }; memcpy(st + 204, c, sizeof c);
}
static void vj_call(VJ *j, void (*fn)(float *), int litp, int a, int b) {   /* the result in v4 */
    static const int keep[14] = { 0, 1, 2, 3, 5, 6, 7, 8, 12, 13, 14, 15, 16, 17 };
    j->calls = 1;
    vj_strq(j, a, VJ_ST, 768); vj_strq(j, b, VJ_ST, 784);
    for (int r = 0; r < VJ_REGS; r++) if (j->home[r] >= 0) vj_strq(j, j->home[r], VJ_ST, 1024 + (uint32_t)(j->home[r] - 8) * 16);
    vj_w(j, 0xD101C3FFu);                                                        /* SUB sp, sp, #112 */
    for (int i = 0; i < 14; i += 2) vj_pair(j, VJ_STPX, keep[i], keep[i + 1], 31, i * 8);
    const uint64_t at = (uint64_t)(uintptr_t)fn;
    vj_w(j, 0xD2800000u | (uint32_t)(at & 0xffff) << 5 | 9u);                        /* MOVZ x9 */
    for (uint32_t hw = 1; hw < 4; hw++) vj_w(j, 0xF2800000u | hw << 21 | (uint32_t)(at >> (16 * hw) & 0xffff) << 5 | 9u);   /* MOVK x9 */
    vj_w(j, 0xD63F0120u);                                                        /* BLR x9 (x0: the room) */
    for (int i = 0; i < 14; i += 2) vj_pair(j, VJ_LDPX, keep[i], keep[i + 1], 31, i * 8);
    vj_w(j, 0x9101C3FFu);                                                        /* ADD sp, sp, #112 */
    for (int r = 0; r < VJ_REGS; r++) if (j->home[r] >= 0) vj_ldrq(j, j->home[r], VJ_ST, 1024 + (uint32_t)(j->home[r] - 8) * 16);
    vj_ldrq(j, 30, VJ_ON, 0); vj_zero(j, 31); vj_ldrq(j, 4, VJ_ST, 800);
    if (litp) { vj_ldrw(j, VJ_CX, VJ_ST, 816); vj_ldrw(j, VJ_CY, VJ_ST, 820); j->flags = 1; }
}

/* DP3 or DP4 of consecutive uniforms with the same vector into x, y(, z(, w)) of one register, as the compilers write a
   matrix: the rows' products at once, added up in pairs. How many instructions from pc on it takes (0: none) */
static int vj_matrix(VJ *j, uint32_t pc, uint32_t end) {
    if (j->exact || j->no_matrix) return 0;
    const uint32_t i0 = j->pw[pc], op = i0 >> 26, d0 = j->sw[i0 & 0x7f];
    if (op != 1 && op != 2) return 0;
    const uint32_t need = op == 1 ? 0xe : 0xf, s1 = (i0 >> 12) & 0x7f, rel = (i0 >> 19) & 3, s2 = (i0 >> 7) & 0x1f, dest = (i0 >> 21) & 0x1f;
    if (s1 < 0x20 || (d0 & 0xf) != 8 || dest == s2) return 0;
    if (vj_tainted(j, s2) || j->odd || !vj_plain(d0 >> 14 & 0xff, need) || (d0 >> 13 & 1)) return 0;
    int n = 0;
    for (; n < 4 && pc + (uint32_t)n < end && pc + (uint32_t)n < 4096; n++) {
        const uint32_t ins = j->pw[pc + (uint32_t)n], d = j->sw[ins & 0x7f];
        if (ins >> 26 != op || ((ins >> 12) & 0x7f) != s1 + (uint32_t)n || ((ins >> 19) & 3) != rel || ((ins >> 7) & 0x1f) != s2 || ((ins >> 21) & 0x1f) != dest) break;
        if ((d & 0xf) != 8u >> n || !vj_plain(d >> 5 & 0xff, need) || (d >> 4 & 1) || !vj_plain(d >> 14 & 0xff, need) || (d >> 13 & 1)) break;
    }
    if (n < 2) return 0;
    for (int k = 0; k < n; k++) { vj_use(j, pc + (uint32_t)k); vj_use(j, 4096 + (j->pw[pc + (uint32_t)k] & 0x7f)); }
    int a = vj_reg(j, 0, s2, 0);
    if (op == 1) { vj_mov(j, 0, a); a = 0; vj_clear_lane(j, 0, 3); }   /* (w left out of the sums) */
    uint32_t off; const int x = vj_consts(j, s1 - 0x20, rel, (uint32_t)n, &off);
    for (int k = 0; k < n; k++) {
        const int h = rel ? -1 : j->home[VJ_C + s1 - 0x20 + (uint32_t)k];
        if (!rel) j->uses[VJ_C + s1 - 0x20 + (uint32_t)k]++;
        if (h < 0) vj_ldrq(j, 1 + k, x, off + 16 * (uint32_t)k);
        vj_3(j, VJ_FMUL, 1 + k, h < 0 ? 1 + k : h, a);
    }
    vj_3(j, VJ_FADDP, 1, 1, 2);
    if (n > 2) vj_3(j, VJ_FADDP, 3, 3, n == 4 ? 4 : 3);
    vj_3(j, VJ_FADDP, 1, 1, n > 2 ? 3 : 1);
    vj_put(j, dest, n == 2 ? 0xc : n == 3 ? 0xe : 0xf, 1, 0);
    return n;
}

static void vj_arith(VJ *j, uint32_t pc) {
    const uint32_t ins = j->pw[pc], op = ins >> 26;
    if (op >= 0x30) {   /* MAD, MADI */
        const int madi = op < 0x38; const uint32_t di = ins & 0x1f, d = j->sw[di], rel = (ins >> 22) & 3, mask = d & 0xf, dest = (ins >> 24) & 0x1f;
        vj_use(j, 4096 + di);
        if (!mask) return;
        const uint32_t ia = (ins >> 17) & 0x1f, ib = madi ? (ins >> 12) & 0x1f : (ins >> 10) & 0x7f, ic = madi ? (ins >> 5) & 0x7f : (ins >> 5) & 0x1f;
        const uint32_t sa = (d >> 5) & 0xff, sb = (d >> 14) & 0xff, sc = (d >> 23) & 0xff, na = (d >> 4) & 1, nb = (d >> 13) & 1, nc = (d >> 22) & 1;
        const uint32_t rb = madi ? 0 : rel, rc = madi ? rel : 0;
        const int ta = vj_tainted(j, ia), tb = vj_tainted(j, ib), taint = ta || tb || vj_tainted(j, ic);
        if (j->exact || ta || tb) {
            const int a = vj_src(j, 0, ia, sa, na, 0, mask), b = vj_src(j, 1, ib, sb, nb, rb, mask), c = vj_src(j, 2, ic, sc, nc, rc, mask), t = vj_to(j, dest, mask, 4);
            vj_mul0(j, 4, a, b); vj_3(j, VJ_FADD, t, 4, c);
            vj_put(j, dest, mask, t, taint);
            return;
        }
        /* a * b + c at once, one of a and b by one of its components when the swizzle repeats it */
        const int ka = na ? -1 : vj_same(sa, mask), kb = nb ? -1 : vj_same(sb, mask);
        const int one = kb >= 0 ? 2 : ka >= 0 ? 1 : 0;
        const int a = one == 1 ? vj_reg(j, 0, ia, 0) : vj_src(j, 0, ia, sa, na, 0, mask), b = one == 2 ? vj_reg(j, 1, ib, rb) : vj_src(j, 1, ib, sb, nb, rb, mask);
        const int c = vj_src(j, 2, ic, sc, nc, rc, mask), h = j->home[vj_slot(dest)];
        int t = c == 2 ? 2 : 4;
        if (mask == 0xf && h >= 0 && (h == c || (h != a && h != b))) t = h;
        vj_mov(j, t, c);
        if (one == 2) vj_e(j, VJ_FMLAE, t, a, b, kb); else if (one == 1) vj_e(j, VJ_FMLAE, t, b, a, ka); else vj_3(j, VJ_FMLA, t, a, b);
        vj_put(j, dest, mask, t, taint);
        return;
    }
    if (op < 0x20 && !(0x0f0cffffu >> op & 1)) return;   /* (vs_run does nothing for these) */
    const uint32_t di = ins & 0x7f, d = j->sw[di], rel = (ins >> 19) & 3; const int inv = op >= 0x18 && op <= 0x1b;
    vj_use(j, 4096 + di);
    const uint32_t ia = inv ? (ins >> 14) & 0x1f : (ins >> 12) & 0x7f, ib = inv ? (ins >> 7) & 0x7f : (ins >> 7) & 0x1f, ra = inv ? 0 : rel, rb = inv ? rel : 0;
    const uint32_t sa = (d >> 5) & 0xff, sb = (d >> 14) & 0xff, na = (d >> 4) & 1, nb = (d >> 13) & 1;
    const uint32_t dest = (ins >> 21) & 0x1f, mask = d & 0xf;
    if (!mask && op != 0x07 && op < 0x20) return;
    const int ta = vj_tainted(j, ia), tb = vj_tainted(j, ib);
    #define A(need) vj_src(j, 0, ia, sa, na, ra, need)
    #define B(need) vj_src(j, 1, ib, sb, nb, rb, need)
    switch (op) {
    case 0x00: { const int a = A(mask), b = B(mask), t = vj_to(j, dest, mask, 4); vj_3(j, VJ_FADD, t, a, b); vj_put(j, dest, mask, t, ta || tb); return; }
    case 0x01: case 0x02: case 0x03: case 0x18: {   /* DP3, DP4, DPH, DPHI (DPH: b's w as it is) */
        const int dph = op == 0x03 || op == 0x18, a = A(op == 0x02 ? 0xf : 0xe), b = B(op == 0x01 ? 0xe : 0xf);
        if (ta || tb) vj_mul0(j, 4, a, b); else vj_3(j, VJ_FMUL, 4, a, b);
        if (j->exact) {   /* x + y, + z, + w */
            vj_dups(j, 5, 4, 1); vj_3(j, VJ_SFADD, 6, 4, 5);
            vj_dups(j, 5, 4, 2); vj_3(j, VJ_SFADD, 6, 6, 5);
            if (op != 0x01) { vj_dups(j, 5, dph ? b : 4, 3); vj_3(j, VJ_SFADD, 6, 6, 5); }
            vj_put1(j, dest, mask, 6, 1);
            return;
        }
        if (op == 0x01) vj_clear_lane(j, 4, 3); else if (dph) vj_ins(j, 4, 3, b, 3);
        vj_3(j, VJ_FADDP, 4, 4, 4); vj_2(j, VJ_FADDPS, 4, 4);
        vj_put1(j, dest, mask, 4, ta || tb);
        return; }
    case 0x08: {   /* MUL */
        const int t = vj_to(j, dest, mask, 4);
        if (ta || tb) { const int a = A(mask), b = B(mask); vj_mul0(j, 4, a, b); vj_put(j, dest, mask, 4, 1); return; }
        const int ka = na ? -1 : vj_same(sa, mask), kb = nb ? -1 : vj_same(sb, mask);
        if (kb >= 0) { const int a = A(mask), b = vj_reg(j, 1, ib, rb); vj_e(j, VJ_FMULE, t, a, b, kb); }
        else if (ka >= 0) { const int a = vj_reg(j, 0, ia, ra), b = B(mask); vj_e(j, VJ_FMULE, t, b, a, ka); }
        else { const int a = A(mask), b = B(mask); vj_3(j, VJ_FMUL, t, a, b); }
        vj_put(j, dest, mask, t, 0);
        return; }
    case 0x09: case 0x1a: { const int a = A(mask), b = B(mask); vj_3(j, VJ_FCMGE, 5, a, b); vj_3(j, VJ_AND, 4, 5, 30); vj_put(j, dest, mask, 4, 0); return; }   /* SGE: a >= b */
    case 0x0a: case 0x1b: { const int a = A(mask), b = B(mask); vj_3(j, VJ_FCMGT, 5, b, a); vj_3(j, VJ_AND, 4, 5, 30); vj_put(j, dest, mask, 4, 0); return; }   /* SLT: b > a */
    case 0x0b: { const int a = A(mask), t = vj_to(j, dest, mask, 4); vj_2(j, VJ_FRINTM, t, a); vj_put(j, dest, mask, t, ta); return; }
    case 0x0c: { const int a = A(mask), b = B(mask); vj_3(j, VJ_FCMGT, 5, a, b); vj_3(j, VJ_BSL, 5, a, b); vj_put(j, dest, mask, 5, ta || tb); return; }      /* MAX: a > b ? a : b */
    case 0x0d: { const int a = A(mask), b = B(mask); vj_3(j, VJ_FCMGT, 5, b, a); vj_3(j, VJ_BSL, 5, a, b); vj_put(j, dest, mask, 5, ta || tb); return; }      /* MIN: a < b ? a : b */
    case 0x0e: case 0x0f: {   /* RCP: 1 / a.x; RSQ: 1 / sqrt(a.x) */
        int a = vj_reg(j, 0, ia, ra); if (na) { vj_2(j, VJ_FNEG, 0, a); a = 0; }
        a = vj_scalar(j, 0, a, sa, 0);
        if (op == 0x0f) { vj_2(j, VJ_SFSQRT, 5, a); a = 5; }
        vj_3(j, VJ_SFDIV, 4, 30, a);
        vj_put1(j, dest, mask, 4, 1);
        return; }
    case 0x12: {   /* MOVA: (int) a.x, a.y */
        int a = vj_reg(j, 0, ia, ra); if (na) { vj_2(j, VJ_FNEG, 0, a); a = 0; }
        if (mask & 8) vj_2(j, VJ_FCVTZS, VJ_A0X, vj_scalar(j, 5, a, sa, 0));
        if (mask & 4) vj_2(j, VJ_FCVTZS, VJ_A0Y, vj_scalar(j, 5, a, sa, 1));
        j->flags = 1;
        return; }
    case 0x13: {   /* MOV */
        if (!(mask & (mask - 1)) && !na && j->home[vj_slot(dest)] >= 0) {   /* one component */
            const int a = vj_reg(j, 0, ia, ra), c = mask == 8 ? 0 : mask == 4 ? 1 : mask == 2 ? 2 : 3; const uint32_t r = vj_slot(dest);
            j->uses[r] += 2; vj_first(j, r, 0); if (r < VJ_O && ta) j->taint |= (uint16_t)(1u << (r - VJ_TMP));
            vj_ins(j, j->home[r], c, a, (int)(sa >> (6 - 2 * c) & 3));
            return;
        }
        const int h = vj_to(j, dest, mask, 0); vj_put(j, dest, mask, vj_src(j, h, ia, sa, na, ra, mask), ta); return; }
    case 0x04: case 0x19: { const int a = A(0xf), b = B(0xf); vj_call(j, vj_h_dst, 0, a, b); vj_put(j, dest, mask, 4, 1); return; }
    case 0x05: vj_call(j, vj_h_ex2, 0, A(0xf), 31); vj_put(j, dest, mask, 4, 1); return;
    case 0x06: vj_call(j, vj_h_lg2, 0, A(0xf), 31); vj_put(j, dest, mask, 4, 1); return;
    case 0x07: vj_call(j, vj_h_litp, 1, A(0xf), 31); vj_put(j, dest, mask, 4, 1); return;
    default: {                 /* CMP: x and y as cmp_op */
        static const int cc[6] = { 0 /* EQ */, 1 /* NE */, 4 /* MI */, 9 /* LS */, 12 /* GT */, 10 /* GE */ };
        const uint32_t ox = (ins >> 24) & 7, oy = (ins >> 21) & 7;
        int a = vj_reg(j, 0, ia, ra), b = vj_reg(j, 1, ib, rb);
        if (na) { vj_2(j, VJ_FNEG, 0, a); a = 0; }
        if (nb) { vj_2(j, VJ_FNEG, 1, b); b = 1; }
        if (ox < 6) { const int x = vj_scalar(j, 5, a, sa, 0), y = vj_scalar(j, 6, b, sb, 0); vj_3(j, VJ_FCMP, 0, x, y); vj_cset(j, VJ_CX, cc[ox]); } else vj_movz(j, VJ_CX, 0);
        if (oy < 6) { const int x = vj_scalar(j, 5, a, sa, 1), y = vj_scalar(j, 6, b, sb, 1); vj_3(j, VJ_FCMP, 0, x, y); vj_cset(j, VJ_CY, cc[oy]); } else vj_movz(j, VJ_CY, 0);
        j->flags = 1;
        return; }
    }
    #undef A
    #undef B
}
static void vj_cond(VJ *j, uint32_t ins) {   /* w9 = cond_ok */
    const uint32_t refx = (ins >> 25) & 1, refy = (ins >> 24) & 1, op = (ins >> 22) & 3;
    j->flags = 1;
    if (op != 3) { if (refx) vj_movw(j, 10, VJ_CX); else vj_not1(j, 10, VJ_CX); }
    if (op != 2) { if (refy) vj_movw(j, 11, VJ_CY); else vj_not1(j, 11, VJ_CY); }
    if (op == 0) vj_w(j, 0x2A000000u | 11u << 16 | 10u << 5 | 9u);        /* ORR w9, w10, w11 */
    else if (op == 1) vj_w(j, 0x0A000000u | 11u << 16 | 10u << 5 | 9u);   /* AND w9, w10, w11 */
    else vj_movw(j, 9, op == 2 ? 10 : 11);
}
static int vj_bool(VJ *j, uint32_t ins) { const uint32_t b = (ins >> 22) & 15; j->bools_used |= 1u << b; return (int)(j->bools >> b & 1); }

/* vs_run(pc, end, depth): a return of 0 falls through past the code, 1 (END) goes to exitl, 2 (BREAK) to brk */
static void vj_range(VJ *j, uint32_t pc, uint32_t end, int depth, int brk) {
    if (j->bad) return;
    if (depth > 8) { vj_b(j, j->exitl); return; }
    const int endl = vj_label(j);
    int32_t *pos = (int32_t *)malloc(4096 * sizeof *pos);   /* each instruction's code at this level */
    if (!pos) { vj_no(j, "memory"); return; }
    memset(pos, 0xff, 4096 * sizeof *pos);
    struct { uint32_t t; int lab, done; } fw[64]; int nfw = 0;   /* jumps ahead at this level */
    while (pc < end && pc < 4096 && !j->bad) {
        for (int k = 0; k < nfw; k++) if (!fw[k].done && fw[k].t == pc) { vj_bind(j, fw[k].lab); fw[k].done = 1; }
        pos[pc] = (int32_t)j->n;
        vj_use(j, pc);
        const uint32_t ins = j->pw[pc], op = ins >> 26;
        if (op < 0x20 || op >= 0x2e) {
            uint32_t to = end;   /* (rows of a matrix together only as far as nothing jumps between them) */
            for (int k = 0; k < nfw; k++) if (!fw[k].done && fw[k].t > pc && fw[k].t < to) to = fw[k].t;
            const int m = vj_matrix(j, pc, to);
            if (m) pc += (uint32_t)m; else { vj_arith(j, pc); pc++; }
            continue;
        }
        const uint32_t dst = (ins >> 10) & 0xfff, num = ins & 0xff;
        int ahead = 0; for (int k = 0; k < nfw; k++) if (!fw[k].done) ahead = 1;
        switch (op) {
        case 0x22: case 0x20:   /* END, BREAK: what follows is reached only by a jump */
            vj_b(j, op == 0x22 ? j->exitl : brk);
            j->maybe++;   /* (what comes after a block with one in it may not run) */
            if (!ahead) goto out;
            pc++; break;
        case 0x23: vj_cond(j, ins); vj_skip_cbz(j, 0, 9); vj_b(j, brk); j->maybe++; pc++; break;   /* BREAKC */
        case 0x24: case 0x25: case 0x26: {   /* CALL, CALLC, CALLU: a BREAK in it ends the call */
            if (op == 0x26 && !vj_bool(j, ins)) { pc++; break; }
            const int after = vj_label(j), was = j->maybe;
            if (op == 0x25) { vj_cond(j, ins); vj_skip_cbz(j, 1, 9); vj_b(j, after); j->maybe++; }
            vj_range(j, dst, dst + num, depth + 1, after);
            if (op == 0x25 && j->maybe == was + 1) j->maybe = was;
            vj_bind(j, after); pc++; break;
        }
        case 0x27: case 0x28: {   /* IFU, IFC */
            if (dst <= pc) { vj_no(j, "an IF backwards"); break; }
            if (op == 0x27) {
                if (vj_bool(j, ins)) vj_range(j, pc + 1, dst, depth + 1, brk); else vj_range(j, dst, dst + num, depth + 1, brk);
                pc = dst + num; break;
            }
            const int els = vj_label(j), after = vj_label(j), was = j->maybe;
            vj_cond(j, ins); vj_skip_cbz(j, 1, 9); vj_b(j, els);
            const uint16_t before = j->taint;
            j->maybe++;
            vj_range(j, pc + 1, dst, depth + 1, brk);
            vj_b(j, after);
            j->taint = before;
            vj_bind(j, els);
            vj_range(j, dst, dst + num, depth + 1, brk);
            vj_bind(j, after);
            if (j->maybe == was + 1) j->maybe = was;
            pc = dst + num; break;
        }
        case 0x29: {   /* LOOP: aL = init; count + 1 times [pc + 1, dst], aL += step after each */
            if (dst < pc) { vj_no(j, "a LOOP backwards"); break; }
            if (j->loops >= 2) { vj_no(j, "loops three deep"); break; }
            const uint32_t rc = j->loops ? 16 : 7, rs = j->loops ? 17 : 8; j->loops++;
            const int top = vj_label(j), done = vj_label(j);
            vj_ldrw(j, 9, VJ_RG, (0x2B1 + ((ins >> 22) & 3)) * 4);
            vj_w(j, 0x53000000u | 8u << 16 | 15u << 10 | 9u << 5 | VJ_AL);   /* UBFX w14, w9, #8, #8 */
            vj_w(j, 0x53000000u | 0u << 16 | 7u << 10 | 9u << 5 | rc);       /* UBFX wc, w9, #0, #8 */
            vj_w(j, 0x13000000u | 16u << 16 | 23u << 10 | 9u << 5 | rs);     /* SBFX ws, w9, #16, #8 */
            j->taint = 0xffff; j->flags = 1; j->maybe++;                      /* (whatever an earlier turn left) */
            vj_bind(j, top);
            vj_range(j, pc + 1, dst + 1, depth + 1, done);
            vj_w(j, 0x0B000000u | rs << 16 | (uint32_t)VJ_AL << 5 | VJ_AL);   /* ADD w14, w14, ws */
            vj_skip_cbz(j, 1, (int)rc); vj_b(j, done);                       /* the last: out */
            vj_w(j, 0x51000000u | 1u << 10 | rc << 5 | rc);                  /* SUB wc, wc, #1 */
            vj_b(j, top);
            vj_bind(j, done);
            j->loops--;
            pc = dst + 1; break;
        }
        case 0x2c: case 0x2d: {   /* JMPC, JMPU: within this level */
            if (op == 0x2d && vj_bool(j, ins) == (int)(num & 1)) { pc++; break; }   /* (taken when the bool is not num's bit) */
            if (op == 0x2d && dst > pc && dst < end && !ahead) { pc = dst; break; }
            int l;
            if (dst >= end || dst >= 4096) l = endl;
            else if (dst <= pc) { if (pos[dst] < 0) { vj_no(j, "a jump back into a block"); break; } l = vj_label_at(j, (uint32_t)pos[dst]); j->back = 1; }
            else {
                int k = 0; while (k < nfw && fw[k].t != dst) k++;
                if (k == nfw) { if (nfw == 64) { vj_no(j, "jumps"); break; } fw[k].t = dst; fw[k].lab = vj_label(j); fw[k].done = 0; nfw++; }
                l = fw[k].lab;
            }
            j->maybe++;
            if (op == 0x2c) { vj_cond(j, ins); vj_skip_cbz(j, 0, 9); }
            vj_b(j, l);
            pc++; break;
        }
        default: pc++; break;   /* NOP, EMIT, SETEMIT */
        }
    }
out:
    for (int k = 0; k < nfw; k++) if (!fw[k].done) vj_no(j, "a jump into a block");
    vj_bind(j, endl);
    free(pos);
}

/* ---- the vertex written (Vtx, pica_int.h) ---- */
/* map: where each of a Vtx's 22 floats comes from: output register * 4 + component, VJ_ZERO or VJ_ONE */
enum { VJ_ZERO = 0xfe, VJ_ONE = 0xff };
static int vj_outreg(VJ *j, int vd, uint32_t o) {
    j->uses[VJ_O + o]++;
    if (!j->first[VJ_O + o]) return 31;                    /* (never written) */
    if (j->home[VJ_O + o] >= 0) return j->home[VJ_O + o];
    vj_ldrq(j, vd, VJ_ST, 512 + o * 16); return vd;
}
/* n of the floats together, in the register given back */
static int vj_gather(VJ *j, int vd, const uint8_t *m, int n) {
    int same = 1; for (int k = 1; k < n; k++) same &= m[k] == m[0];
    if (same && m[0] >= VJ_ZERO) return m[0] == VJ_ZERO ? 31 : 30;
    int whole = m[0] < VJ_ZERO && !(m[0] & 3); for (int k = 1; k < n; k++) whole &= m[k] == m[0] + k;
    if (whole) return vj_outreg(j, vd, m[0] >> 2);
    vj_zero(j, vd);
    for (int k = 0; k < n; k++) {
        if (m[k] == VJ_ZERO) continue;
        if (m[k] == VJ_ONE) { vj_ins(j, vd, k, 30, 0); continue; }
        const int r = vj_outreg(j, 7, m[k] >> 2);
        if (!(k & 1) && k + 1 < n && !(m[k] & 1) && m[k + 1] == m[k] + 1) { vj_insd(j, vd, k / 2, r, (m[k] & 3) / 2); k++; }
        else vj_ins(j, vd, k, r, m[k] & 3);
    }
    return vd;
}
static void vj_emit(VJ *j, const uint8_t map[22]) {
    int r = vj_gather(j, 0, map, 4);                       /* pos, placed */
    vj_w(j, 0xB4000000u | 5u << 5 | (uint32_t)VJ_PL);     /* CBZ x22, past the next four */
    vj_w(j, 0xAD400000u | 6u << 10 | (uint32_t)VJ_PL << 5 | 5u);                /* LDP q5, q6, [x22] */
    vj_3(j, VJ_FMUL, 1, r, 5); vj_e(j, VJ_FMLAE, 1, 6, r, 3);
    if (r == 0) vj_mov(j, 0, 1);
    else { vj_w(j, 0x14000002u); vj_mov(j, 1, r); r = 1; }                    /* B past the MOV, where the CBZ comes */
    vj_strq(j, r, VJ_OUT, 0);
    r = vj_gather(j, 0, map + 4, 4);                       /* col: fminf(fabsf(c), 1) */
    vj_2(j, VJ_FABS, 0, r); vj_3(j, VJ_FMINNM, 0, 0, 30); vj_strq(j, 0, VJ_OUT, 16);
    vj_strq(j, vj_gather(j, 0, map + 8, 4), VJ_OUT, 32);   /* uv 0 and 1 */
    vj_w(j, 0xFD000000u | 48u / 8 << 10 | (uint32_t)VJ_OUT << 5 | (uint32_t)vj_gather(j, 0, map + 12, 2));   /* STR d: uv 2 */
    {   /* STR s: tw */
        int t;
        if (map[14] >= VJ_ZERO) t = map[14] == VJ_ZERO ? 31 : 30;
        else { t = vj_outreg(j, 0, map[14] >> 2); if (map[14] & 3) { vj_dups(j, 0, t, map[14] & 3); t = 0; } }
        vj_w(j, 0xBD000000u | 56u / 4 << 10 | (uint32_t)VJ_OUT << 5 | (uint32_t)t);
    }
    vj_w(j, 0x3C800000u | 60u << 12 | (uint32_t)VJ_OUT << 5 | (uint32_t)vj_gather(j, 0, map + 15, 4));   /* STUR q: quat */
    r = vj_gather(j, 0, map + 19, 3);                      /* view */
    vj_w(j, 0xFC000000u | 76u << 12 | (uint32_t)VJ_OUT << 5 | (uint32_t)r);     /* STUR d */
    if (r < 30) { vj_dups(j, 0, r, 2); r = 0; }
    vj_w(j, 0xBD000000u | 84u / 4 << 10 | (uint32_t)VJ_OUT << 5 | (uint32_t)r);
}

/* the 22 registers for the PICA's: by how much each spares (a temporary or an output its loads and stores, a uniform its
   loads, an input all of its loads but one) */
static uint32_t vj_alloc(VJ *j) {
    static const uint8_t pool[22] = { 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t w[VJ_REGS], taken = 0;
    for (int r = 0; r < VJ_REGS; r++) { j->home[r] = -1; w[r] = r < VJ_TMP ? j->uses[r] ? j->uses[r] - 1 : 0 : j->uses[r]; }
    for (int p = 0; p < 22; p++) {
        int b = -1; for (int r = 0; r < VJ_REGS; r++) if (w[r] && (b < 0 || w[r] > w[b])) b = r;
        if (b < 0) break;
        j->home[b] = (int8_t)pool[p]; taken |= 1u << pool[p]; w[b] = 0;
    }
    return taken;
}
static void vj_body(VJ *j, uint32_t entry, const uint8_t map[22]) {
    j->nlab = 0; j->nfix = 0; j->loops = 0; j->taint = 0; j->maybe = 0;
    j->exitl = vj_label(j);
    vj_range(j, entry, 4096, 0, j->exitl);
    vj_bind(j, j->exitl);
    vj_emit(j, map);
}
/* the program at entry: 0, or -1 (j->why) */
static int vj_compile(VJ *j, const uint32_t *prog_words, const uint32_t *swz_words, uint32_t entry, uint32_t bools, const uint8_t map[22], int odd, int exact) {
    j->pw = prog_words; j->sw = swz_words; j->bools = bools; j->bools_used = 0; j->odd = odd; j->exact = exact; j->back = 0; j->no_matrix = 0;
    j->bad = 0; j->why = NULL; memset(j->used, 0, sizeof j->used); memset(j->home, 0xff, sizeof j->home); j->calls = j->flags = j->rel = 0;
    /* once to count what it uses, then for good */
    for (int again = 0; again < 2; again++) {
        j->n = 0; j->bad = 0; memset(j->uses, 0, sizeof j->uses); memset(j->first, 0, sizeof j->first);
        vj_body(j, entry, map);
        if (!j->bad || j->no_matrix) break;
        j->no_matrix = 1;   /* (a jump to the middle of one, perhaps) */
    }
    if (j->bad) return -1;
    uint8_t first[48]; memcpy(first, j->first, sizeof first);
    const uint32_t taken = vj_alloc(j); const int flags = j->flags;
    j->n = 0;
    vj_pair(j, 0xA9800000u, 19, 20, 31, -112); vj_pair(j, VJ_STPX, 21, 22, 31, 16); vj_pair(j, VJ_STPX, 29, 30, 31, 32);   /* STP x19, x20, [sp, #-112]! ... */
    if (taken & 0xff00u) for (int k = 0; k < 4; k++) vj_pair(j, VJ_STPD, 8 + 2 * k, 9 + 2 * k, 31, 48 + 16 * k);
    vj_pair(j, VJ_LDPX, VJ_IN, VJ_CF, 0, 0); vj_pair(j, VJ_LDPX, VJ_RG, VJ_SW, 0, 16); vj_pair(j, VJ_LDPX, VJ_OUT, VJ_N, 0, 32);
    vj_w(j, 0xF9400000u | 64u / 8 << 10 | 0u << 5 | VJ_ON);   /* LDR x5, [x0, #64] */
    vj_pair(j, VJ_LDPX, VJ_PL, VJ_ST, 0, 48);
    vj_ldrq(j, 30, VJ_ON, 0); vj_zero(j, 31);
    for (int r = VJ_C; r < VJ_REGS; r++) if (j->home[r] >= 0) vj_ldrq(j, j->home[r], VJ_CF, (uint32_t)(r - VJ_C) * 16);
    const uint32_t top = j->n;
    for (int r = 0; r < VJ_TMP; r++) if (j->home[r] >= 0) vj_ldrq(j, j->home[r], VJ_IN, (uint32_t)r * 16 * VJ_BATCH);
    for (int r = VJ_TMP; r < VJ_C; r++) if (first[r] == 2) { if (j->home[r] >= 0) vj_zero(j, j->home[r]); else vj_strq(j, 31, VJ_ST, (uint32_t)r * 16); }
    if (flags) { vj_movz(j, VJ_A0X, 0); vj_movz(j, VJ_A0Y, 0); vj_movz(j, VJ_AL, 0); vj_movz(j, VJ_CX, 0); vj_movz(j, VJ_CY, 0); }
    memset(j->uses, 0, sizeof j->uses); memcpy(j->first, first, sizeof first);
    vj_body(j, entry, map);
    vj_w(j, 0x91000000u | 16u << 10 | (uint32_t)VJ_IN << 5 | VJ_IN);      /* ADD x19, x19, #16 */
    vj_w(j, 0x91000000u | 88u << 10 | (uint32_t)VJ_OUT << 5 | VJ_OUT);    /* ADD x20, x20, #88 */
    vj_w(j, 0xF1000000u | 1u << 10 | (uint32_t)VJ_N << 5 | VJ_N);         /* SUBS x21, x21, #1 */
    vj_w(j, 0x54000000u | 2u << 5);                                      /* B.EQ past the next */
    vj_w(j, 0x14000000u | ((top - j->n) & 0x3ffffffu));                  /* B top */
    if (taken & 0xff00u) for (int k = 0; k < 4; k++) vj_pair(j, VJ_LDPD, 8 + 2 * k, 9 + 2 * k, 31, 48 + 16 * k);
    vj_pair(j, VJ_LDPX, 29, 30, 31, 32); vj_pair(j, VJ_LDPX, 21, 22, 31, 16); vj_pair(j, 0xA8C00000u, 19, 20, 31, 112);
    vj_w(j, 0xD65F03C0u);   /* RET */
    if (!j->bad && vj_resolve(j)) vj_no(j, "a label");
    return j->bad ? -1 : 0;
}

/* ---- programs kept ---- */
#define VJ_NR 256
typedef struct { uint32_t entry, nr, bools, bools_used; int odd; uint64_t head, hash; VjFn fn; uint32_t inputs; uint8_t map[22]; uint16_t r[VJ_NR][2]; } VjProg;
static uint64_t vj_mix(uint64_t h, uint32_t w) { h ^= w; h *= 0x9E3779B97F4A7C15ull; return h ^ (h >> 29); }
static uint64_t vj_hash_ranges(const VjProg *p, const uint32_t *words) {
    uint64_t h = 0x243F6A8885A308D3ull;
    for (uint32_t i = 0; i < p->nr; i++) for (uint32_t w = p->r[i][0]; w < p->r[i][1]; w++) h = vj_mix(h, words[w]);
    return h;
}
static uint64_t vj_head(const uint32_t *words, uint32_t entry) { return vj_mix(entry, words[entry & 4095]); }

void *nl_nx_jit_put(const void *code, size_t bytes, int reset);   /* nx.c: the code's executable address, NULL without room */
static VJ vj_asm; static uint32_t vj_buf[65536];
static VjProg vj_progs[512]; static int vj_np, vj_dead, vj_exact;
static unsigned vj_made, vj_left, vj_gen = 1;   /* vj_gen: counts the times all were thrown away */
/* the function for the program at entry (words: pica_vs_prog, its swizzles after it) with those switches and that output
   map; its fn is NULL for vb_run */
static const VjProg *vj_find(const uint32_t *words, uint32_t entry, uint32_t bools, const uint8_t map[22], int odd) {
    if (vj_dead || entry >= 4096) return NULL;
    const uint64_t head = vj_head(words, entry);
    for (int i = vj_np - 1; i >= 0; i--) {
        const VjProg *p = &vj_progs[i];
        if (p->entry == entry && p->head == head && p->odd == odd && !((p->bools ^ bools) & p->bools_used) && !memcmp(p->map, map, 22) && vj_hash_ranges(p, words) == p->hash) return p;
    }
    { extern void pica_shade_wait(void); pica_shade_wait(); }   /* (the code's memory is written to: nobody may run in it) */
    VJ *j = &vj_asm; j->c = vj_buf; j->cap = sizeof vj_buf / sizeof vj_buf[0];
    const int ok = vj_compile(j, words, words + 4096, entry, bools, map, odd, vj_exact) == 0;
    static VjProg np; memset(&np, 0, sizeof np); np.entry = entry; np.head = head; np.bools = bools; np.bools_used = j->bools_used; np.odd = odd; memcpy(np.map, map, 22);
    for (int r = 0; r < 16; r++) np.inputs |= (uint32_t)(j->uses[r] != 0) << r;
    for (uint32_t w = 0; w < 4096 + 128; w++) {   /* the words it read, as ranges */
        if (!(j->used[w >> 5] >> (w & 31) & 1)) continue;
        if (np.nr && np.r[np.nr - 1][1] == w) { np.r[np.nr - 1][1]++; continue; }
        if (np.nr == VJ_NR) return NULL;   /* (not kept: looked at again next time) */
        np.r[np.nr][0] = (uint16_t)w; np.r[np.nr][1] = (uint16_t)(w + 1); np.nr++;
    }
    np.hash = vj_hash_ranges(&np, words);
    if (vj_np == 512) { vj_np = 0; vj_gen++; nl_nx_jit_put(NULL, 0, 1); }   /* (all made again as they come) */
    if (ok) {
        void *at = nl_nx_jit_put(j->c, j->n * 4u, 0);
        if (!at) { vj_np = 0; vj_gen++; at = nl_nx_jit_put(j->c, j->n * 4u, 1); }   /* full: start over */
        if (!at) { vj_dead = 1; fprintf(stderr, "vsjit: no code buffer: the vertex shaders stay with vb_run\n"); return NULL; }
        np.fn = (VjFn)at;
        if (vj_made++ < 4 || !(vj_made & 63)) fprintf(stderr, "vsjit: program %u at %u, switches %04x: %u bytes of code%s\n", vj_made, entry, bools & 0xffff, j->n * 4u, odd ? " (a uniform is infinite or no number)" : "");
    } else if (vj_left++ < 8) fprintf(stderr, "vsjit: the program at %u stays with vb_run: %s\n", entry, j->why ? j->why : "?");
    vj_progs[vj_np] = np;
    return &vj_progs[vj_np++];
}
