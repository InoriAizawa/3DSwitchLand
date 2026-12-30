/* tools/vsjit_check.c (tools/vsjit-check.sh): the vertex shader compiler of the Switch build (pica_vsjit.h) against the
 * interpreter it stands for (pica_sw.c vs_run), under qemu-aarch64.
 *   vsjit_check <rounds> <seed> <captured draw>...
 * A captured draw: entry, program and swizzle words, uniforms, registers, and up to 64 vertices (16 attributes each, and a
 * Vtx not used here). Round 0 runs it as it was; the others with other switches, output maps, integers, now and then
 * other uniforms and inputs (zeros too). Each both ways: `exact`, where every bit must be the same, and as the game runs. */
#define _GNU_SOURCE
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <sys/mman.h>
typedef struct { float x, y, z, w; } V4;
typedef struct { V4 pos; V4 col; float uv[3][2]; float tw; V4 quat; float view[3]; } Vtx;
uint32_t pica_regs[0x300], pica_vs_prog[4096 + 128], pica_vs_version; V4 pica_vs_cf[96];
#define R(i) pica_regs[i]
#define prog pica_vs_prog
#define swz (pica_vs_prog + 4096)
#define cf pica_vs_cf
#include "interpreter.h"   /* (taken out of pica_sw.c by the script) */
void pica_shade_wait(void) {}
static uint8_t *code; static size_t code_n;
void *nl_nx_jit_put(const void *c, size_t bytes, int reset) {
    if (!code) code = mmap(NULL, 64 << 20, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (reset) code_n = 0;
    if (!c) return NULL;
    void *at = code + code_n; memcpy(at, c, bytes); code_n += (bytes + 63) & ~(size_t)63;
    __builtin___clear_cache((char *)at, (char *)at + bytes);
    return at;
}
#include "pica_vsjit.h"
static uint64_t rs = 1;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }
static float some(void) { const uint32_t k = rnd() % 16; return k < 3 ? 0.f : k < 5 ? 1.f : k == 5 ? -1.f : ((float)(int32_t)rnd() / 2147483648.f) * (k < 12 ? 2.f : 100.f); }
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec * 1e-6; }
int main(int argc, char **argv) {
    const int rounds = atoi(argv[1]); rs = (uint64_t)atoi(argv[2]) * 0x9E3779B97F4A7C15ull | 1;
    vs_make_tables();
    unsigned long shaky = 0, runs[2] = { 0, 0 }, verts[2] = { 0, 0 }, wrong[2] = { 0, 0 }, left = 0; double worst = 0; int told = 0; double t_jit = 0, t_run = 0; unsigned long timed = 0;
    static V4 at[64][16], in[16][VJ_BATCH] __attribute__((aligned(16))); static float st[VJ_ST_FLOATS] __attribute__((aligned(16)));
    static const V4 ones[4] = { { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, { 1, 1, 1, 1 } };
    for (int f = 3; f < argc; f++) for (int round = 0; round < rounds; round++) {
        FILE *fp = fopen(argv[f], "rb"); uint32_t entry, m; Vtx skip;
        if (!fp || fread(&entry, 4, 1, fp) != 1) return 1;
        size_t ok = fread(pica_vs_prog, 4, 4096 + 128, fp); ok += fread(cf, 16, 96, fp); ok += fread(pica_regs, 4, 0x300, fp); ok += fread(&m, 4, 1, fp);
        for (uint32_t i = 0; i < m; i++) { ok += fread(at[i], sizeof at[i], 1, fp); ok += fread(&skip, sizeof skip, 1, fp); }
        fclose(fp); (void)ok;
        if (round) {
            R(0x2B0) = (R(0x2B0) & ~0xffffu) | (rnd() % 3 ? (R(0x2B0) ^ (1u << (rnd() & 15)) ^ (rnd() & 1 ? 1u << (rnd() & 15) : 0)) & 0xffff : rnd() & 0xffff);
            for (int i = 0; i < 4; i++) if (rnd() & 1) R(0x2B1 + i) = (rnd() & 3) | (rnd() % 20) << 8 | (rnd() % 4) << 16;
            if (!(rnd() & 3)) for (int i = 0; i < 96; i++) if (!(rnd() & 3)) cf[i] = (V4){ some(), some(), some(), some() };
            if (!(rnd() & 7)) for (int k = 0; k < 8; k++) (&cf[rnd() % 96].x)[rnd() & 3] = rnd() & 1 ? INFINITY : rnd() & 1 ? -INFINITY : NAN;
            if (!(rnd() & 1)) for (uint32_t i = 0; i < m; i++) for (int a = 0; a < 16; a++) if (!(rnd() & 3)) at[i][a] = (V4){ some(), some(), some(), some() };
            if (!(rnd() & 3)) for (int o = 0; o < 7; o++) { uint32_t v = 0; for (int c = 0; c < 4; c++) v |= (rnd() % 4 ? rnd() % 24 : 0x1f) << (8 * c); R(0x050 + o) = v; }
        }
        int16_t sem[24]; for (int i = 0; i < 24; i++) sem[i] = -1; sem[3] = sem[11] = -2;
        const int nout = (int)(R(0x04F) & 7);
        for (int i = 0, o = 0; i < 16 && o < nout; i++) { if (!((R(0x2BD) >> i) & 1)) continue;
            const uint32_t v = R(0x050 + o); for (int c = 0; c < 4; c++) { const uint32_t se = (v >> (8 * c)) & 0x1f; if (se < 24) sem[se] = (int16_t)(4 * i + c); } o++; }
        static const uint8_t sem_of[22] = { 0, 1, 2, 3, 8, 9, 10, 11, 12, 13, 14, 15, 22, 23, 16, 4, 5, 6, 7, 18, 19, 20 };
        uint8_t map[22]; for (int k = 0; k < 22; k++) { const int x = sem[sem_of[k]]; map[k] = (uint8_t)(x >= 0 ? x : x == -1 ? VJ_ZERO : VJ_ONE); }
        const uint64_t perm = (uint64_t)R(0x2BB) | (uint64_t)R(0x2BC) << 32; const int nattr = (int)(R(0x202) >> 28) + 1;
        static Vtx want[64], got[64]; static VS s; const double t0 = now();
        for (uint32_t i = 0; i < m; i++) {
            memset(&s, 0, sizeof s); for (int a = 0; a < nattr; a++) s.in[(perm >> (4 * a)) & 15] = at[i][a];
            for (int k = 0; k < 16; k++) in[k][i] = s.in[k];
            vs_run(&s, entry, 4096, 0);
            float *w = (float *)&want[i]; const float *o = (const float *)s.out;
            for (int k = 0; k < 22; k++) w[k] = map[k] == VJ_ZERO ? 0 : map[k] == VJ_ONE ? 1 : o[map[k]];
            for (int k = 4; k < 8; k++) w[k] = fminf(fabsf(w[k]), 1);
        }
        const double t1 = now();
        int odd = 0; for (int k = 0; k < 96; k++) for (int c = 0; c < 4; c++) odd |= !isfinite((&cf[k].x)[c]);
        for (int e = 1; e >= 0; e--) {
            if (vj_exact != e) { vj_exact = e; vj_np = 0; vj_gen++; code_n = 0; }
            const VjProg *p = vj_find(pica_vs_prog, entry, R(0x2B0) & 0xffff, map, odd);
            if (!p || !p->fn) { left++; continue; }
            static V4 around[VJ_CONSTS]; for (int k = 0; k < VJ_CONSTS; k++) around[k] = k < 3 || k >= 99 ? ones[0] : cf[k - 3];
            VjRun run = { &in[0][0], around + 3, pica_regs, vs_swz, (float *)got, m, NULL, st, ones };
            memset(got, 0x55, sizeof got); for (int k = 0; k < VJ_ST_FLOATS; k++) st[k] = NAN;
            p->fn(&run);
            if (!e && !round) { const double t2 = now(); for (int k = 0; k < 50; k++) p->fn(&run); t_jit += (now() - t2) / 50; t_run += t1 - t0; timed += m; }
            runs[e]++; verts[e] += m;
            for (uint32_t i = 0; i < m; i++) {
                const float *a = (const float *)&want[i], *b = (const float *)&got[i]; int bad = -1;
                if (e) { for (int k = 0; k < 22 && bad < 0; k++) if (memcmp(&a[k], &b[k], 4) && !(isnan(a[k]) && isnan(b[k]))) bad = k; }
                else {   /* (within 1/5000 of the largest in the same group) */
                    static const uint8_t grp[8] = { 0, 4, 8, 10, 12, 14, 15, 19 };
                    for (int g = 0; g < 8 && bad < 0; g++) {
                        const int lo = grp[g], hi = g == 7 ? 22 : grp[g + 1]; double big = 1e-3; int odd = 0;
                        for (int k = lo; k < hi; k++) { if (!isfinite(a[k])) odd = 1; else if (fabs(a[k]) > big) big = fabs(a[k]); }
                        for (int k = lo; k < hi && !odd; k++) { const double d = fabs((double)a[k] - b[k]) / big; if (d > worst && d < 2e-4) worst = d; if (!(d < 2e-4)) bad = k; }
                    }
                }
                if (bad >= 0 && !e) {   /* does the interpreter's own result move as far when its inputs move by their last bits? */
                    int moves = 0; V4 keep[96]; memcpy(keep, cf, sizeof keep);
                    for (int t = 0; t < 24 && !moves; t++) {
                        memset(&s, 0, sizeof s);
                        for (int k = 0; k < 16; k++) { s.in[k] = in[k][i]; for (int c = 0; c < 4; c++) (&s.in[k].x)[c] *= 1.f + (float)((int)(rnd() % 9) - 4) * 1.2e-7f; }
                        for (int k = 0; k < 96; k++) for (int c = 0; c < 4; c++) (&cf[k].x)[c] = (&keep[k].x)[c] * (1.f + (float)((int)(rnd() % 9) - 4) * 1.2e-7f);
                        vs_run(&s, entry, 4096, 0);
                        const float v = ((const float *)s.out)[map[bad]], w = bad >= 4 && bad < 8 ? fminf(fabsf(v), 1) : v;
                        moves = !isfinite(w) || fabs(w - a[bad]) > .05 * fabs(b[bad] - a[bad]);
                    }
                    memcpy(cf, keep, sizeof keep);
                    if (moves) { shaky++; continue; }
                }
                if (bad >= 0) { wrong[e]++; if (told++ < 12) printf("%s round %d vertex %u entry %u switches %04x %s: float %d is %.9g, not %.9g (map %02x)\n", argv[f], round, i, entry, R(0x2B0) & 0xffff, e ? "exact" : "fast", bad, b[bad], a[bad], map[bad]); }
            }
        }
    }
    printf("exact: %lu runs, %lu vertices, %lu differ; as the game runs: %lu runs, %lu vertices, %lu differ (the most else: %.2g; %lu more where the interpreter's own result moves as far when its inputs move by their last bits); %lu left to vb_run\n", runs[1], verts[1], wrong[1], runs[0], verts[0], wrong[0], worst, shaky, left);
    printf("(under qemu) a vertex: %.0f ns interpreted, %.0f ns as code\n", t_run * 1e6 / timed, t_jit * 1e6 / timed);
    return wrong[0] || wrong[1];
}
