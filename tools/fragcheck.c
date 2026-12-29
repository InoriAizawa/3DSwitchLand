/* fragcheck.c: pica_frag_text.h's shaders against shaders/pica.frag, on this PC's OpenGL.
 * For every configuration of the given pwr_gl_programs.bin files, both shaders draw the same random triangles (registers,
 * tables, textures and vertices at random, some of the values a game really uses) to float targets, color and depth;
 * counts the pixels that differ by more than 1/255 (color) or 1e-5 (depth), and the time each takes to compile and link.
 *   fragcheck <pica.frag> <pwr_gl_programs.bin>... [-r <random configurations>] [-p <n>: print configuration n]
 */
#define GL_GLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <GL/glcorearb.h>
#include <math.h>
#include <time.h>
#include "../repo/native/runtime/pica_frag_text.h"
#define NSC 38
#define W 64
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }
static uint64_t seed = 88172645463325252ull;
static uint32_t rnd(void) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return (uint32_t)(seed >> 16); }
static float rf(float a, float b) { return a + (b - a) * (float)(rnd() & 0xffffff) / 16777215.f; }
static GLuint shader(GLenum type, const char *t) {
    GLuint s = glCreateShader(type); glShaderSource(s, 1, &t, NULL); glCompileShader(s);
    GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char l[4096]; glGetShaderInfoLog(s, sizeof l, NULL, l); fprintf(stderr, "%s\n%s\n", l, t); exit(1); }
    return s;
}
static GLuint link2(GLuint v, GLuint f) {
    GLuint p = glCreateProgram(); glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p);
    GLint ok; glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { char l[4096]; glGetProgramInfoLog(p, sizeof l, NULL, l); fprintf(stderr, "link: %s\n", l); exit(1); }
    GLuint b = glGetUniformBlockIndex(p, "Draw"); if (b != GL_INVALID_INDEX) glUniformBlockBinding(p, b, 0);
    glUseProgram(p);
    static const char *const u[4] = { "tex0", "tex1", "tex2", "lut" };
    for (int i = 0; i < 4; i++) { GLint l = glGetUniformLocation(p, u[i]); if (l >= 0) glUniform1i(l, i); }
    return p;
}
static uint32_t sc[8192][NSC]; static int nds[8192]; static int n;
static void add(const uint32_t *s, int nd) { for (int i = 0; i < n; i++) if (nds[i] == nd && !memcmp(sc[i], s, sizeof sc[i])) return; if (n < 8192) { memcpy(sc[n], s, sizeof sc[n]); nds[n++] = nd; } }
static void read_bin(const char *path) {
    FILE *f = fopen(path, "rb"); if (!f) { perror(path); exit(1); }
    uint32_t c, len; uint64_t k;
    fseek(f, 8 + 256, SEEK_SET);
    if (fread(&c, 4, 1, f) != 1) exit(1);
    for (uint32_t i = 0; i < c; i++) { if (fread(&k, 8, 1, f) != 1 || fread(&len, 4, 1, f) != 1) exit(1); fseek(f, len, SEEK_CUR); }
    if (fread(&c, 4, 1, f) != 1) exit(1);
    for (uint32_t i = 0; i < c; i++) {
        uint32_t kind, nd, spec, fmt, s[NSC];
        if (fread(&kind, 4, 1, f) != 1 || fread(&k, 8, 1, f) != 1 || fread(&k, 8, 1, f) != 1 || fread(&nd, 4, 1, f) != 1 || fread(&spec, 4, 1, f) != 1 ||
            fread(s, 4, NSC, f) != NSC || fread(&fmt, 4, 1, f) != 1 || fread(&len, 4, 1, f) != 1) exit(1);
        fseek(f, len, SEEK_CUR); if (spec) add(s, (int)nd);
    }
    fclose(f);
}
static void random_sc(void) {   /* any configuration draw_sc can give */
    static const uint8_t src[9] = { 0, 1, 2, 3, 4, 5, 13, 14, 15 }, opc[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 }, ops[10] = { 0, 1, 2, 3, 4, 5, 8, 9, 12, 13 };
    uint32_t s[NSC] = { 1 };
    for (int i = 0; i < 6; i++) {
        const int pass = i && !(rnd() % 3);
        for (int j = 0; j < 6; j++) s[1 + i] |= (uint32_t)src[rnd() % 9] << (j < 3 ? 4 * j : 16 + 4 * (j - 3));
        for (int j = 0; j < 3; j++) s[7 + i] |= (uint32_t)ops[rnd() % 10] << 4 * j | (rnd() & 7) << (12 + 4 * j);
        s[13 + i] = opc[rnd() % 10] | (uint32_t)opc[rnd() % 10] << 16; s[19 + i] = (rnd() & 3) | (rnd() & 3) << 16;
        if (pass) { s[1 + i] |= 0xF000F; s[7 + i] &= ~0x700Fu; s[13 + i] = 0; s[19 + i] = 0; }
    }
    s[25] = (rnd() & 0x1FF00) | (rnd() & 1 ? 5 : 0); s[26] = rnd() & 0x71; if ((s[26] & 0x71) == 1) s[26] = 0;
    s[27] = rnd() & 0x2007; for (int u = 0; u < 3; u++) if (s[27] >> u & 1) s[27] |= (rnd() & rnd() & 3) << (16 + 2 * u);
    s[28] = rnd() & 1; s[29] = rnd() & 1;
    if (s[28]) {
        s[30] = rnd() & 0x78C000FC & ~0x80u; s[31] = rnd() & rnd() & 0xFF7FFF00; s[32] = rnd() & 7; s[33] = 0x76543210;
        for (int i = 7; i > 0; i--) { int j = (int)(rnd() % (unsigned)(i + 1)); uint32_t a = s[33] >> 4 * i & 7, b = s[33] >> 4 * j & 7; s[33] ^= (a ^ b) << 4 * i; if (i != j) s[33] ^= (a ^ b) << 4 * j; }
        if (s[32] < 7) s[33] &= (1u << 4 * (s[32] + 1)) - 1;
        s[34] = rnd() & 0x2222222; for (int j = 0; j < 7; j++) { s[35] |= rnd() % 6 << 4 * j; s[36] |= (uint32_t[]){ 0, 1, 2, 3, 6, 7 }[rnd() % 6] << 4 * j; } s[37] = rnd();
    }
    add(s, (int)(rnd() & 1));
}
int main(int argc, char **argv) {
    int print = -1, nrand = 0;
    for (int i = 2; i < argc; i++) if (!strcmp(argv[i], "-r")) nrand = atoi(argv[++i]); else if (!strcmp(argv[i], "-p")) print = atoi(argv[++i]); else read_bin(argv[i]);
    const int seen = n; for (int i = 0; i < nrand; i++) random_sc();
    printf("%d configurations seen, %d at random\n", seen, n - seen);
    if (print >= 0) { char *t = pica_frag_text(sc[print], nds[print]); puts(t ? t : "(none)"); return 0; }
    EGLDisplay d = eglGetDisplay(EGL_DEFAULT_DISPLAY); eglInitialize(d, NULL, NULL); eglBindAPI(EGL_OPENGL_API);
    EGLConfig cfg; EGLint nc; eglChooseConfig(d, (EGLint[]){ EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT, EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_NONE }, &cfg, 1, &nc);
    EGLContext cx = eglCreateContext(d, cfg, EGL_NO_CONTEXT, (EGLint[]){ EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 3, EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE });
    EGLSurface sf = eglCreatePbufferSurface(d, cfg, (EGLint[]){ EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE });
    if (!eglMakeCurrent(d, sf, sf, cx)) { fprintf(stderr, "no OpenGL context\n"); return 1; }
    printf("%s\n", (const char *)glGetString(GL_RENDERER));
    FILE *f = fopen(argv[1], "rb"); static char frag[65536]; frag[fread(frag, 1, sizeof frag - 1, f)] = 0; fclose(f);
    const char *body = strchr(frag, '\n') + 1;
    GLuint vs = shader(GL_VERTEX_SHADER, "#version 330 core\nlayout(location=0) in vec4 p; layout(location=1) in vec4 c; layout(location=2) in vec4 a; layout(location=3) in vec3 b; layout(location=4) in vec4 q; layout(location=5) in vec3 w;\n"
        "out vec4 v_col; out vec4 v_uv01; out vec3 v_uv2tw; out vec4 v_quat; out vec3 v_view;\nvoid main() { gl_Position = p; v_col = c; v_uv01 = a; v_uv2tw = b; v_quat = q; v_view = w; }\n");
    GLuint va, vb, ub, lb, lt, tx[3], ct, dt, fb;
    glGenVertexArrays(1, &va); glBindVertexArray(va); glGenBuffers(1, &vb); glBindBuffer(GL_ARRAY_BUFFER, vb);
    static const int sz[6] = { 4, 4, 4, 3, 4, 3 }; int o = 0; for (int i = 0; i < 6; i++) { glEnableVertexAttribArray((GLuint)i); glVertexAttribPointer((GLuint)i, sz[i], GL_FLOAT, 0, 88, (void *)(size_t)(4 * o)); o += sz[i]; }
    glGenBuffers(1, &ub); glGenBuffers(1, &lb); glGenTextures(1, &lt); glGenTextures(3, tx);
    glGenTextures(1, &ct); glBindTexture(GL_TEXTURE_2D, ct); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, W, W, 0, GL_RGBA, GL_FLOAT, NULL);
    glGenTextures(1, &dt); glBindTexture(GL_TEXTURE_2D, dt); glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F, W, W, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glGenFramebuffers(1, &fb); glBindFramebuffer(GL_FRAMEBUFFER, fb); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ct, 0); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, dt, 0);
    glViewport(0, 0, W, W); glEnable(GL_DEPTH_TEST); glDepthFunc(GL_ALWAYS);
    static const char *const names[NSC] = { "SC_ON", "SC_SRC0", "SC_SRC1", "SC_SRC2", "SC_SRC3", "SC_SRC4", "SC_SRC5", "SC_OPS0", "SC_OPS1", "SC_OPS2", "SC_OPS3", "SC_OPS4", "SC_OPS5", "SC_CMB0", "SC_CMB1", "SC_CMB2", "SC_CMB3", "SC_CMB4", "SC_CMB5",
        "SC_SCL0", "SC_SCL1", "SC_SCL2", "SC_SCL3", "SC_SCL4", "SC_SCL5", "SC_BUFCFG", "SC_ALPHA", "SC_TEXEN", "SC_LIGHT", "SC_ZBUF", "SC_LC0", "SC_LC1", "SC_LNUM", "SC_LPERM", "SC_LABS", "SC_LIN", "SC_LSCL", "SC_LCFG" };
    double tc[2] = { 0, 0 }; size_t chars = 0; int left = 0, bad = 0; long px = 0, badpx = 0, inked = 0; float worst = 0, worstd = 0;
    for (int i = 0; i < n; i++) {
        char *mine = pica_frag_text(sc[i], nds[i]); if (!mine) { left++; continue; }
        chars += strlen(mine);
        char *full = malloc(70000); int k = sprintf(full, "#version 330 core\n#define UNROLL\n#define VARYING(n)\n%sconst uint", nds[i] ? "#define NO_FRAG_DEPTH\n" : "");
        for (int j = 0; j < NSC; j++) k += sprintf(full + k, "%s %s = 0x%Xu", j ? "," : "", names[j], sc[i][j]);
        sprintf(full + k, ";\n%s", body);
        GLuint pr[2]; double t0 = now(); GLuint a = shader(GL_FRAGMENT_SHADER, full); pr[0] = link2(vs, a); double t1 = now(); GLuint b = shader(GL_FRAGMENT_SHADER, mine); pr[1] = link2(vs, b); tc[0] += t1 - t0; tc[1] += now() - t1;
        int badhere = 0;
        for (int round = 0; round < 4; round++) {
            struct { uint32_t r[104 * 4]; float lpos[32], lspot[32], latt[32], misc[4]; uint32_t lslot[28]; } u;
            for (int j = 0; j < 416; j++) u.r[j] = rnd();
            for (int j = 0; j < 32; j++) { u.lpos[j] = rf(-2, 2); u.lspot[j] = rf(-1, 1); u.latt[j] = j % 4 == 1 ? rf(0, .3f) : rf(-.2f, .5f); }
            u.misc[0] = rf(-1.2f, 0); u.misc[1] = rf(0, .2f); u.misc[2] = u.misc[3] = 0;
            for (int j = 0; j < 28; j++) u.lslot[j] = (uint32_t)(j % 25) * 256;
            glBindBuffer(GL_UNIFORM_BUFFER, ub); glBufferData(GL_UNIFORM_BUFFER, sizeof u, &u, GL_STREAM_DRAW); glBindBufferBase(GL_UNIFORM_BUFFER, 0, ub);
            static uint32_t lut[25 * 256]; for (int j = 0; j < 25 * 256; j++) lut[j] = j < 6144 ? (rnd() & 0xfff) | (rnd() & 0x7f) << 12 | (rnd() & 1) << 23 : (rnd() & 0x7ff) << 13 | (((rnd() & 0x7f) - 0x40) & 0x1fff);
            glActiveTexture(GL_TEXTURE3); glBindBuffer(GL_TEXTURE_BUFFER, lb); glBufferData(GL_TEXTURE_BUFFER, sizeof lut, lut, GL_STREAM_DRAW); glBindTexture(GL_TEXTURE_BUFFER, lt); glTexBuffer(GL_TEXTURE_BUFFER, GL_R32UI, lb);
            for (int t = 0; t < 3; t++) { uint32_t p[64]; for (int j = 0; j < 64; j++) p[j] = rnd(); glActiveTexture((GLenum)(GL_TEXTURE0 + t)); glBindTexture(GL_TEXTURE_2D, tx[t]); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, p); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); }
            float v[24][22];
            for (int j = 0; j < 24; j++) { float *q = v[j]; const float w = rf(.5f, 3); q[0] = rf(-1.2f, 1.2f) * w; q[1] = rf(-1.2f, 1.2f) * w; q[2] = rf(-1, 1) * w; q[3] = w; for (int c = 4; c < 8; c++) q[c] = rf(0, 1); for (int c = 8; c < 15; c++) q[c] = rf(-.3f, 1.3f); for (int c = 15; c < 19; c++) q[c] = rf(-1, 1); for (int c = 19; c < 22; c++) q[c] = rf(-2, 2); }
            glBufferData(GL_ARRAY_BUFFER, sizeof v, v, GL_STREAM_DRAW);
            static float img[2][W * W][4], dep[2][W * W];
            for (int s = 0; s < 2; s++) { glUseProgram(pr[s]); glClearColor(-1, -1, -1, -1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glDrawArrays(GL_TRIANGLES, 0, 24); glReadPixels(0, 0, W, W, GL_RGBA, GL_FLOAT, img[s]); glReadPixels(0, 0, W, W, GL_DEPTH_COMPONENT, GL_FLOAT, dep[s]); }
            for (int j = 0; j < W * W; j++) {
                float m = 0; for (int c = 0; c < 4; c++) { const float e = fabsf(img[0][j][c] - img[1][j][c]); if (!(e <= m)) m = e; }
                const float e = fabsf(dep[0][j] - dep[1][j]); px++; inked += img[0][j][0] >= 0;
                if (m > worst) worst = m; if (e > worstd) worstd = e;
                if (!(m <= 1.f / 255) || !(e <= 1e-5f)) { badpx++; badhere++; }
            }
        }
        if (badhere) { if (bad++ < 12) printf("configuration %d%s: %d pixels differ\n", i, i < seen ? "" : " (random)", badhere); }
        glDeleteProgram(pr[0]); glDeleteProgram(pr[1]); glDeleteShader(a); glDeleteShader(b); free(mine); free(full);
    }
    const int m = n - left;
    printf("%d compared (%d left to pica.frag): %d differ; %ld of %ld pixels (%ld drawn), worst color %.5f, depth %.7f\n", m, left, bad, badpx, px, inked, worst, worstd);
    if (m) printf("text %zu characters a shader; compiled and linked in %.2f ms (pica.frag %.2f)\n", chars / (size_t)m, tc[1] / m, tc[0] / m);
    return bad != 0;
}
