/* pica_frag_text.h (pica_gl.c): the fragment shader of one configuration as short GLSL text.
 *
 * pica.frag with its SC_ constants set is a right shader for every configuration, but the driver has to read all of it and
 * fold it down for each: on the Switch (Mesa's GLSL compiler on the console's processor, no program binaries) that took
 * 300 ms a program in an emulator on a PC, 225 of them in the link, which holds the OpenGL lock: the game's draws waited.
 * This writes what is left of pica.frag for the configuration: its stages' own sources and operations, its lights one after
 * another with their own tables, and only the values the color and the depth need. The arithmetic is pica.frag's (the
 * comments there explain it); tools/fragcheck.c draws both for the configurations of a pwr_gl_programs.bin and compares.
 * pica.frag stays the generic program (draws until theirs is made) and Vulkan's. PWR_GL_FRAG_TEXT=0: not used.
 */
#ifndef PICA_FRAG_TEXT_H
#define PICA_FRAG_TEXT_H
#define PICA_FRAG_TEXT_VERSION "t1"   /* (in the program cache's stamp: changed with the text) */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The values, in the order they are worked out: a name (each ends in '_') and its text */
typedef struct { char name[8]; int at, len, used; } FtDef;
typedef struct { FtDef d[320]; int nd; char t[40000]; int nt; int bad; } FragText;
static void ft_def(FragText *f, const char *name, const char *fmt, ...) {
    if (f->nd >= (int)(sizeof f->d / sizeof *f->d)) { f->bad = 1; return; }
    FtDef *d = &f->d[f->nd];
    snprintf(d->name, sizeof d->name, "%s", name); d->at = f->nt; d->used = 0;
    va_list ap; va_start(ap, fmt); const int n = vsnprintf(f->t + f->nt, sizeof f->t - (size_t)f->nt, fmt, ap); va_end(ap);
    if (n < 0 || (size_t)n >= sizeof f->t - (size_t)f->nt) { f->bad = 1; return; }
    d->len = n; f->nt += n + 1; f->nd++;
}
static int ft_has(const FragText *f, const char *name) { for (int i = 0; i < f->nd; i++) if (!strcmp(f->d[i].name, name)) return 1; return 0; }
static int ft_reads(const char *text, const char *name) {   /* (as a word of its own) */
    for (const char *p = text; (p = strstr(p, name)); p++) if (p == text || !((p[-1] >= 'a' && p[-1] <= 'z') || (p[-1] >= '0' && p[-1] <= '9') || p[-1] == '_')) return 1;
    return 0;
}
/* the values text reads, and those they read */
static void ft_use(FragText *f, const char *text) {
    for (int i = f->nd - 1; i >= 0; i--) if (ft_reads(text, f->d[i].name)) f->d[i].used = 1;
    for (int i = f->nd - 1; i >= 0; i--) if (f->d[i].used) for (int j = 0; j < i; j++) if (!f->d[j].used && ft_reads(f->t + f->d[i].at, f->d[j].name)) f->d[j].used = 1;
}

/* a register's word in the uniform block */
static const char *ft_reg(char b[32], unsigned r) { r -= 0x40; snprintf(b, 32, "u.r[%u].%c", r >> 2, "xyzw"[r & 3]); return b; }

/* one of lut_value's: the table `lut` at the input of nibble nib for light id (its values: lv, h of light li) */
static void ft_lut(FragText *f, const uint32_t *sc, char out[64], unsigned nib, unsigned lut, unsigned li, unsigned id, int two_sided) {
    static const char *const scale[8] = { "", " * 2.0", " * 4.0", " * 8.0", " * 0.0", " * 0.0", " * 0.25", " * 0.5" };
    const unsigned sel = sc[35] >> 4 * nib & 7, abs = !(sc[34] >> (1 + 4 * nib) & 1);
    char r[8], x[8], at[320];
    snprintf(r, sizeof r, "r%u%u_", li, sel); snprintf(x, sizeof x, "%c%u%u_", abs ? 'i' : 'j', li, sel);
    if (!ft_has(f, r)) switch (sel) {
    case 0: ft_def(f, r, "float %s = dot(n_, hn%u_);\n", r, li); break;
    case 1: ft_def(f, r, "float %s = dot(nv_, hn%u_);\n", r, li); break;
    case 2: ft_def(f, r, "float %s = dot(n_, nv_);\n", r); break;
    case 3: ft_def(f, r, "float %s = dot(lv%u_, n_);\n", r, li); break;
    case 4: ft_def(f, r, "float %s = dot(lv%u_, u.lspot[%u].xyz);\n", r, li, id); break;
    case 5: ft_def(f, r, "float %s = dot(normalize(hv%u_ - n_ * dot(n_, hv%u_)), tg_);\n", r, li, li); break;
    default: ft_def(f, r, "float %s = 0.0;\n", r); break;
    }
    /* where in the table, and how far to the next entry (the same for all of a light's tables with this input) */
    if (!ft_has(f, x)) {
        if (abs) { snprintf(at, sizeof at, two_sided ? "abs(%s)" : "max(%s, 0.0)", r); ft_def(f, x, "vec2 %s = P(%s);\n", x, at); }
        else ft_def(f, x, "vec2 %s = S(%s);\n", x, r);
    }
    snprintf(out, 64, "L(u.lslot[%u].%c, %s)%s", lut >> 2, "xyzw"[lut & 3], x, scale[sc[36] >> 4 * nib & 7]);
}

/* fragment_light: gives lp_ and ls_ (primary and secondary color) */
static void ft_light(FragText *f, const uint32_t *sc) {
    static const uint8_t ok[9] = { 0x41, 0x48, 0x43, 0x0b, 0x73, 0x79, 0x4b, 0x4b, 0x7b }, dis_bit[7] = { 16, 17, 18, 19, 22, 21, 20 };
    const uint32_t c0 = sc[30], c1 = sc[31], cfg = c0 >> 4 & 15, bump = c0 >> 28 & 3, bsel = c0 >> 22 & 3, nl = (sc[32] & 7) + 1;
    char b0[32], b1[32];
    ft_def(f, "q_", "vec4 q_ = v_quat; { float l = length(q_); q_ = l > 0.0 ? q_ / l : vec4(0, 0, 0, 1); }\n");
    int bn = 0, bt = 0;
    if (bump && bsel < 3) {
        ft_def(f, "bm_", "vec3 bm_ = t%u_.rgb * 2.0 - 1.0;\n", bsel);
        if (bump == 1) { bn = 1; if (!(c0 >> 30 & 1)) ft_def(f, "bn_", "vec3 bn_ = vec3(bm_.xy, sqrt(max(1.0 - bm_.x * bm_.x - bm_.y * bm_.y, 0.0)));\n"); else ft_def(f, "bn_", "vec3 bn_ = bm_;\n"); }
        else bt = 1;
    }
    /* qrot of (0, 0, 1) and of (1, 0, 0), multiplied out */
    if (bn) ft_def(f, "n_", "vec3 n_ = Q(q_, bn_);\n");
    else ft_def(f, "n_", "vec3 n_ = vec3(2.0 * (q_.x * q_.z + q_.y * q_.w), 2.0 * (q_.y * q_.z - q_.x * q_.w), 1.0 - 2.0 * (q_.x * q_.x + q_.y * q_.y));\n");
    if (bt) ft_def(f, "tg_", "vec3 tg_ = Q(q_, bm_);\n");
    else ft_def(f, "tg_", "vec3 tg_ = vec3(1.0 - 2.0 * (q_.y * q_.y + q_.z * q_.z), 2.0 * (q_.x * q_.y + q_.z * q_.w), 2.0 * (q_.x * q_.z - q_.y * q_.w));\n");
    ft_def(f, "nv_", "vec3 nv_ = normalize(v_view);\n");
    unsigned have = 0;
    for (unsigned s = 0; s < 7; s++) if (s != 2 && cfg < 9 && ok[cfg] >> s & 1 && !(c1 >> dis_bit[s] & 1)) have |= 1u << s;
    char dsum[400], ssum[400], dalpha[64] = "1.0", salpha[64] = "1.0", e[1024], v[64];
    int nds = snprintf(dsum, sizeof dsum, "K(%s)", ft_reg(b0, 0x1C0)), nss = snprintf(ssum, sizeof ssum, "vec3(0)");
    for (unsigned li = 0; li < nl; li++) {
        const unsigned id = sc[33] >> 4 * li & 7, b = 0x140 + 0x10 * id, lcfg = sc[37] >> 4 * id & 15; const int two = lcfg >> 1 & 1;
        char nm[8];
        #define NM(p) (snprintf(nm, sizeof nm, p "%u_", li), nm)
        ft_def(f, NM("lv"), "vec3 lv%u_ = normalize(u.lpos[%u].xyz%s);\n", li, id, lcfg & 1 ? "" : " + v_view");
        ft_def(f, NM("hv"), "vec3 hv%u_ = nv_ + lv%u_;\n", li, li);
        ft_def(f, NM("hn"), "vec3 hn%u_ = normalize(hv%u_);\n", li, li);
        ft_def(f, NM("nl"), two ? "float nl%u_ = abs(dot(lv%u_, n_));\n" : "float nl%u_ = max(dot(lv%u_, n_), 0.0);\n", li, li);
        char att[160] = ""; int na = 0;
        if (!(c1 >> (24 + id) & 1)) {
            ft_def(f, NM("da"), "float da%u_ = L(u.lslot[%u].%c, D(clamp(u.latt[%u].y * length(v_view + u.lpos[%u].xyz) + u.latt[%u].x, 0.0, 1.0)));\n", li, (16 + id) >> 2, "xyzw"[id & 3], id, id, id);
            na += snprintf(att + na, sizeof att - (size_t)na, " * da%u_", li);
        }
        if (!(c1 >> (8 + id) & 1)) {
            ft_lut(f, sc, v, 2, 8 + id, li, id, two); ft_def(f, NM("sa"), "float sa%u_ = %s;\n", li, v);
            na += snprintf(att + na, sizeof att - (size_t)na, " * sa%u_", li);
        }
        if (lcfg >> 2 & 3) ft_def(f, NM("gf"), "float gf%u_ = dot(hv%u_, hv%u_); gf%u_ = gf%u_ == 0.0 ? 0.0 : min(nl%u_ / gf%u_, 1.0);\n", li, li, li, li, li, li, li);
        /* the diffuse and the specular light */
        ft_def(f, NM("dl"), "vec3 dl%u_ = (K(%s) * nl%u_ + K(%s))%s;\n", li, ft_reg(b0, b + 2), li, ft_reg(b1, b + 3), att);
        int k = snprintf(e, sizeof e, "vec3 sl%u_ = (K(%s)", li, ft_reg(b0, b));
        if (have & 1) { ft_lut(f, sc, v, 0, 0, li, id, two); k += snprintf(e + k, sizeof e - (size_t)k, " * (%s)", v); }
        if (lcfg & 4) k += snprintf(e + k, sizeof e - (size_t)k, " * gf%u_", li);
        k += snprintf(e + k, sizeof e - (size_t)k, " + K(%s)", ft_reg(b0, b + 1));
        if (have & 0x70) {   /* the reflection: red, and green and blue where they have their own tables */
            char c[3][64];
            if (have & 0x40) ft_lut(f, sc, c[0], 6, 6, li, id, two); else snprintf(c[0], sizeof c[0], "1.0");
            ft_def(f, NM("rr"), "float rr%u_ = %s;\n", li, c[0]);
            for (int g = 1; g < 3; g++) if (have & (g == 1 ? 0x20 : 0x10)) ft_lut(f, sc, c[g], g == 1 ? 5 : 4, g == 1 ? 5 : 4, li, id, two); else snprintf(c[g], sizeof c[g], "rr%u_", li);
            k += snprintf(e + k, sizeof e - (size_t)k, " * vec3(rr%u_, %s, %s)", li, c[1], c[2]);
        }
        if (have & 2) { ft_lut(f, sc, v, 1, 1, li, id, two); k += snprintf(e + k, sizeof e - (size_t)k, " * (%s)", v); }
        if (lcfg & 8) k += snprintf(e + k, sizeof e - (size_t)k, " * gf%u_", li);
        k += snprintf(e + k, sizeof e - (size_t)k, ")%s", att);
        if (c0 >> 27 & 1) k += snprintf(e + k, sizeof e - (size_t)k, " * (nl%u_ == 0.0 ? 0.0 : 1.0)", li);
        ft_def(f, NM("sl"), "%s;\n", e);
        if (have & 8) {   /* Fresnel: the last light's */
            ft_lut(f, sc, v, 3, 3, li, id, two); ft_def(f, NM("fr"), "float fr%u_ = %s;\n", li, v);
            if (c0 & 4) snprintf(dalpha, sizeof dalpha, "fr%u_", li);
            if (c0 & 8) snprintf(salpha, sizeof salpha, "fr%u_", li);
        }
        #undef NM
        nds += snprintf(dsum + nds, sizeof dsum - (size_t)nds, " + dl%u_", li); nss += snprintf(ssum + nss, sizeof ssum - (size_t)nss, " + sl%u_", li);
    }
    ft_def(f, "pc_", "vec3 pc_ = clamp(%s, 0.0, 1.0);\n", dsum); ft_def(f, "pa_", "float pa_ = clamp(%s, 0.0, 1.0);\n", dalpha);
    ft_def(f, "sc_", "vec3 sc_ = clamp(%s, 0.0, 1.0);\n", ssum); ft_def(f, "sa_", "float sa_ = clamp(%s, 0.0, 1.0);\n", salpha);
}

/* a color with its two halves' names; and what a combiner's operand takes of it */
typedef struct { char rgb[24], a[24]; } FtCol;
static void ft_operand(char out[64], const FtCol *c, unsigned op, int alpha) {
    static const uint8_t rgb_of[16] = { 0, 0, 1, 1, 2, 2, 0, 0, 3, 3, 0, 0, 4, 4, 0, 0 }, a_of[8] = { 1, 1, 2, 2, 3, 3, 4, 4 };
    const unsigned what = alpha ? a_of[op & 7] : rgb_of[op & 15];   /* 0 rgb, 1 a, 2 r, 3 g, 4 b */
    const int inv = alpha ? op & 1 : what || op == 1 ? op & 1 : 0;
    char s[48];
    if (what == 0) snprintf(s, sizeof s, "%s", c->rgb); else if (what == 1) snprintf(s, sizeof s, "%s", c->a); else snprintf(s, sizeof s, "%s.%c", c->rgb, "rgb"[what - 2]);
    if (alpha || what == 0) snprintf(out, 64, inv ? "(1.0 - %s)" : "%s", s); else snprintf(out, 64, inv ? "vec3(1.0 - %s)" : "vec3(%s)", s);
}
static void ft_combine(char *out, size_t n, unsigned op, char in[3][64]) {
    const char *a = in[0], *b = in[1], *c = in[2];
    switch (op) {
    case 1: snprintf(out, n, "%s * %s", a, b); break;
    case 2: snprintf(out, n, "%s + %s", a, b); break;
    case 3: snprintf(out, n, "%s + %s - 0.5", a, b); break;
    case 4: snprintf(out, n, "%s * %s + %s * (1.0 - %s)", a, c, b, c); break;
    case 5: snprintf(out, n, "%s - %s", a, b); break;
    case 8: snprintf(out, n, "%s * %s + %s", a, b, c); break;
    case 9: snprintf(out, n, "(%s + %s) * %s", a, b, c); break;
    default: snprintf(out, n, "%s", a); break;
    }
}

/* The shader's text (malloc'd; NULL: this configuration is left to pica.frag). sc: pica_gl.c draw_sc's words */
static char *pica_frag_text(const uint32_t sc[38], int nd) {
    if (!sc[0] || (sc[28] && sc[32] >= 0x80000000u)) return NULL;
    FragText *f = calloc(1, sizeof *f); if (!f) return NULL;
    char b0[32], nm[8];
    const uint32_t en = sc[27];
    static const uint16_t border[3] = { 0x081, 0x091, 0x099 };
    for (unsigned t = 0; t < 3; t++) {
        const char *uv = t == 0 ? "v_uv01.xy" : t == 1 || en >> 13 & 1 ? "v_uv01.zw" : "v_uv2tw.xy";
        const unsigned bd = en >> (16 + 2 * t) & 3;
        snprintf(nm, sizeof nm, "t%u_", t);
        if (!(en >> t & 1)) { ft_def(f, nm, "const vec4 t%u_ = vec4(0, 0, 0, 1);\n", t); continue; }
        char edge[160] = "";
        if (bd) {
            char s[24], v[24]; const char *dot = strchr(uv, '.');
            snprintf(s, sizeof s, "%.*s.%c", (int)(dot - uv), uv, dot[1]); snprintf(v, sizeof v, "%.*s.%c", (int)(dot - uv), uv, dot[2]);
            int k = snprintf(edge, sizeof edge, " if (");
            if (bd & 1) k += snprintf(edge + k, sizeof edge - (size_t)k, "%s < 0.0 || %s > 1.0", s, s);
            if (bd & 2) k += snprintf(edge + k, sizeof edge - (size_t)k, "%s%s < 0.0 || %s > 1.0", bd & 1 ? " || " : "", v, v);
            snprintf(edge + k, sizeof edge - (size_t)k, ") t%u_ = C(%s);", t, ft_reg(b0, border[t]));
        }
        ft_def(f, nm, "vec4 t%u_ = texture(tex%u, %s);%s\n", t, t, uv, edge);
    }
    if (sc[28]) ft_light(f, sc);

    /* the combiners: each half of a stage on its own; one that passes the last stage's through is that one */
    static const uint16_t tb[6] = { 0x0C0, 0x0C8, 0x0D0, 0x0D8, 0x0F0, 0x0F8 };
    static const FtCol zero = { "vec3(0)", "0.0" };
    FtCol prev = zero, buf = zero, next = { "bb_.rgb", "bb_.a" };
    ft_def(f, "bb_", "vec4 bb_ = C(%s);\n", ft_reg(b0, 0x0FD));
    for (unsigned i = 0; i < 6; i++) {
        const uint32_t srcs = sc[1 + i], ops = sc[7 + i], cmb = sc[13 + i], scl = sc[19 + i];
        FtCol k; snprintf(k.rgb, sizeof k.rgb, "k%u_.rgb", i); snprintf(k.a, sizeof k.a, "k%u_.a", i);
        snprintf(nm, sizeof nm, "k%u_", i); ft_def(f, nm, "vec4 k%u_ = C(%s);\n", i, ft_reg(b0, tb[i] + 3u));
        char in[2][3][64], e[400]; unsigned src[2][3];
        for (unsigned h = 0; h < 2; h++) for (unsigned j = 0; j < 3; j++) {
            unsigned s = srcs >> (16 * h + 4 * j) & 15;
            if (i == 0 && s == 15) s = srcs >> (16 * h + 8) & 15;
            src[h][j] = s;
            FtCol c = zero;
            if (s == 0) c = (FtCol){ "v_col.rgb", "v_col.a" };
            else if (s == 1 && sc[28]) c = (FtCol){ "pc_", "pa_" };
            else if (s == 2 && sc[28]) c = (FtCol){ "sc_", "sa_" };
            else if (s >= 3 && s <= 5) { snprintf(c.rgb, sizeof c.rgb, "t%u_.rgb", s - 3); snprintf(c.a, sizeof c.a, "t%u_.a", s - 3); }
            else if (s == 13) c = buf; else if (s == 14) c = k; else if (s == 15) c = prev;
            ft_operand(in[h][j], &c, h ? ops >> (12 + 4 * j) & 7 : ops >> (4 * j) & 15, (int)h);
        }
        const unsigned crgb = cmb & 15, ca = cmb >> 16 & 15, srgb = scl & 3, sa = scl >> 16 & 3;
        FtCol o;
        const int dot3 = crgb == 6 || crgb == 7;
        if (dot3) { snprintf(nm, sizeof nm, "d%u_", i); ft_def(f, nm, "float d%u_ = 4.0 * dot(%s - 0.5, %s - 0.5);\n", i, in[0][0], in[0][1]); }
        const int copy_rgb = !dot3 && (crgb == 0 || crgb > 9), copy_a = crgb != 7 && (ca == 0 || ca == 6 || ca == 7 || ca > 9);
        if (i && copy_rgb && src[0][0] == 15 && !(ops & 15) && !srgb) memcpy(o.rgb, prev.rgb, sizeof o.rgb);
        else {
            snprintf(o.rgb, sizeof o.rgb, "c%u_", i);
            if (dot3) snprintf(e, sizeof e, "vec3(d%u_)", i); else ft_combine(e, sizeof e, crgb, in[0]);
            if (srgb) ft_def(f, o.rgb, "vec3 c%u_ = clamp((%s) * %u.0, 0.0, 1.0);\n", i, e, 1u << srgb); else ft_def(f, o.rgb, "vec3 c%u_ = clamp(%s, 0.0, 1.0);\n", i, e);
        }
        if (i && copy_a && src[1][0] == 15 && !(ops >> 12 & 7) && !sa) memcpy(o.a, prev.a, sizeof o.a);
        else {
            snprintf(o.a, sizeof o.a, "a%u_", i);
            if (crgb == 7) snprintf(e, sizeof e, "d%u_", i); else ft_combine(e, sizeof e, ca, in[1]);
            if (sa) ft_def(f, o.a, "float a%u_ = clamp((%s) * %u.0, 0.0, 1.0);\n", i, e, 1u << sa); else ft_def(f, o.a, "float a%u_ = clamp(%s, 0.0, 1.0);\n", i, e);
        }
        buf = next;
        if (i < 4) {
            if (sc[25] >> (8 + i) & 1) memcpy(next.rgb, o.rgb, sizeof o.rgb);
            if (sc[25] >> (12 + i) & 1) memcpy(next.a, o.a, sizeof o.a);
        }
        prev = o;
    }

    /* the end: alpha test, depth, fog */
    static const char *const cmp[8] = { NULL, NULL, "!=", "==", ">=", ">", "<=", "<" };   /* (what discards) */
    char end[2048]; int k = 0;
    #define END(...) k += snprintf(end + k, sizeof end - (size_t)k, __VA_ARGS__)
    const unsigned af = sc[26] >> 4 & 7;
    if ((sc[26] & 1) && af == 0) END("discard;\n");
    else if ((sc[26] & 1) && af > 1) END("if (floor(%s * 255.0 + 0.5) %s float((%s >> 8) & 255u)) discard;\n", prev.a, cmp[af], ft_reg(b0, 0x104));
    const int fog = (sc[25] & 7) == 5;
    if (fog || !nd) END("float fd = clamp(%s(u.misc.y - gl_FragCoord.z * u.misc.x), 0.0, 1.0);\n", sc[29] ? "" : "(1.0 / gl_FragCoord.w) * ");
    if (fog) END("float fi = %s * 128.0, i = clamp(floor(fi), 0.0, 127.0);\nuint e = texelFetch(lut, int(u.lslot[6].x + uint(i))).r;\nint df = int(e & 0x1fffu); if (df >= 0x1000) df -= 0x2000;\n"
                 "float f = clamp(float((e >> 13) & 0x7ffu) / 2047.0 + float(df) / 2047.0 * (fi - i), 0.0, 1.0);\no_col = vec4(f * %s + (1.0 - f) * C(%s).rgb, %s);\n",
                 sc[25] >> 16 & 1 ? "(1.0 - fd)" : "fd", prev.rgb, ft_reg(b0, 0x0E1), prev.a);
    else END("o_col = vec4(%s, %s);\n", prev.rgb, prev.a);
    if (!nd) END("gl_FragDepth = fd;\n");
    #undef END
    ft_use(f, end);

    /* put together: the values used, and the functions they call */
    static const char head[] = "#version 330 core\n"
        "layout(std140) uniform Draw { uvec4 r[104]; vec4 lpos[8]; vec4 lspot[8]; vec4 latt[8]; vec4 misc; uvec4 lslot[7]; } u;\n"
        "layout(location = 0) out vec4 o_col;\n";
    static const struct { const char *call, *text; } fn[] = {   /* pica.frag's rgba8, light_color, lut_lookup, qrot and lut_value's places in a table */
        { "C(", "vec4 C(uint v) { return vec4(float(v & 255u), float((v >> 8) & 255u), float((v >> 16) & 255u), float(v >> 24)) / 255.0; }\n" },
        { "K(", "vec3 K(uint v) { return vec3(float((v >> 20) & 255u), float((v >> 10) & 255u), float(v & 255u)) / 255.0; }\n" },
        { "L(", "float L(uint t, vec2 i) { uint e = texelFetch(lut, int(t + uint(i.x))).r; float d = float((e >> 12) & 0x7ffu); if ((e & 0x800000u) != 0u) d = -d;\n"
                "return float(e & 0xfffu) / 4095.0 + d / 2047.0 * i.y; }\n" },
        { "P(", "vec2 P(float r) { float f = clamp(floor(r * 256.0), 0.0, 255.0); return vec2(f, r * 256.0 - f); }\n" },
        { "S(", "vec2 S(float r) { float f = clamp(floor(r * 128.0), -128.0, 127.0); return vec2(f < 0.0 ? f + 256.0 : f, r * 128.0 - f); }\n" },
        { "D(", "vec2 D(float r) { float f = min(floor(r * 256.0), 255.0); return vec2(f, r * 256.0 - f); }\n" },
        { "Q(", "vec3 Q(vec4 q, vec3 v) { return v + 2.0 * cross(q.xyz, cross(q.xyz, v) + v * q.w); }\n" },
    };
    static const char *const vary[5][2] = { { "v_col", "in vec4 v_col;\n" }, { "v_uv01", "in vec4 v_uv01;\n" }, { "v_uv2tw", "in vec3 v_uv2tw;\n" }, { "v_quat", "in vec4 v_quat;\n" }, { "v_view", "in vec3 v_view;\n" } };
    const size_t cap = sizeof head + 4096 + (size_t)f->nt + sizeof end;
    char *body = malloc(cap), *out = malloc(cap);
    if (f->bad || (size_t)k >= sizeof end || !body || !out) { free(f); free(body); free(out); return NULL; }
    size_t n = 0;
    for (int i = 0; i < f->nd; i++) if (f->d[i].used) { memcpy(body + n, f->t + f->d[i].at, (size_t)f->d[i].len); n += (size_t)f->d[i].len; }
    memcpy(body + n, end, (size_t)k + 1);
    n = (size_t)snprintf(out, cap, "%s", head);
    #define ADD(s) n += (size_t)snprintf(out + n, cap - n, "%s", s)
    for (int i = 0; i < 5; i++) if (strstr(body, vary[i][0])) ADD(vary[i][1]);
    for (unsigned t = 0; t < 3; t++) { char s[16]; snprintf(s, sizeof s, "tex%u", t); if (strstr(body, s)) { ADD("uniform sampler2D "); ADD(s); ADD(";\n"); } }
    if (strstr(body, "lslot")) ADD("uniform usamplerBuffer lut;\n");
    for (size_t i = 0; i < sizeof fn / sizeof *fn; i++) if (strstr(body, fn[i].call)) ADD(fn[i].text);
    ADD("void main() {\n"); ADD(body); ADD("}\n");
    #undef ADD
    free(f); free(body);
    return out;
}
#endif
