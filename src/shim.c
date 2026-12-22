#include "so.h"
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/rng.h>
#define _GNU_SOURCE
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/io/dirent.h>
#include <psp2/rtc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdarg.h>
#include <math.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <malloc.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <setjmp.h>
#include <ctype.h>

void lg_fim(void) __attribute__((noreturn));
#define NK 256
typedef struct Th { SceUID id, fs; void *(*fn)(void *); void *arg, *ret, *tls[NK], *stk; int stksz, detached, done; volatile uint32_t pend; char name[32]; } Th;
static Th *ths[64], mainth; static SceUID gl;
static void (*sigh[65])(int, void *, void *);
static void G(void) { sceKernelLockMutex(gl, 1, NULL); }
static void E_(void) { sceKernelUnlockMutex(gl, 1); }
static struct { volatile uint32_t k; Th *h; } tt[256];
#define TK ((uint32_t)sceKernelGetTLSAddr(0))
#define TI(k) (((k) >> 8 ^ (k) >> 16) & 255)
static void tpoe(uint32_t k, Th *h) { G(); unsigned i = TI(k), l = 256, n = 0; for (; n < 256 && tt[i].k; n++, i = (i + 1) & 255) { if (tt[i].k == k) break; if (tt[i].k == 1 && l == 256) l = i; } if (tt[i].k != k && l < 256) i = l; tt[i].h = h; __sync_synchronize(); tt[i].k = k; E_(); }
static void ttira(uint32_t k) { G(); unsigned i = TI(k); for (int n = 0; n < 256 && tt[i].k; n++, i = (i + 1) & 255) if (tt[i].k == k) { tt[i].k = 1; break; } E_(); }
static Th *self(void) {
    uint32_t c = TK; unsigned i = TI(c); for (int n = 0; n < 256 && tt[i].k; n++, i = (i + 1) & 255) if (tt[i].k == c) return tt[i].h;
    Th *h = calloc(1, sizeof *h); h->id = sceKernelGetThreadId();
    SceKernelThreadInfo f = {.size = sizeof f}; int r = sceKernelGetThreadInfo(h->id, &f); h->stk = f.stack; h->stksz = f.stackSize;
    lg("[thread] %08x tls %08x pilha %p %x (%08x)\n", h->id, (unsigned)c, h->stk, h->stksz, r);
    G(); for (int k = 0; k < 64; k++) if (!ths[k]) { ths[k] = h; break; } E_();
    tpoe(c, h); return h;
}
static void sigs(void) {
    Th *h = self();
    while (h->pend) { int s = __builtin_ctz(h->pend); __sync_fetch_and_and(&h->pend, ~(1u << s)); if (sigh[s]) sigh[s](s, 0, 0); }
}
#define SLICE 4000
static int waitsem(SceUID s, int64_t us) {
    for (;;) {
        sigs();
        SceUInt t = us >= 0 && us < SLICE ? (SceUInt)us : SLICE;
        int r = sceKernelWaitSema(s, 1, &t);
        if (r >= 0) { sigs(); return 0; }
        if (us >= 0 && (us -= SLICE) <= 0) return ETIMEDOUT;
    }
}
typedef struct { int32_t s, ns; } Ts;
static int64_t now_us(int clk) {
    if (clk) return sceKernelGetProcessTimeWide() + 100000000;
    SceRtcTick t; sceRtcGetCurrentTick(&t); return (int64_t)t.tick - 62135596800000000LL;
}
static int64_t left(const Ts *t, int clk) { int64_t d = (int64_t)t->s * 1000000 + t->ns / 1000 - now_us(clk); return d < 0 ? 0 : d; }

typedef struct { volatile uint32_t own; int n; volatile int w; SceUID s; } Mx; typedef struct { SceUID s; volatile int w; int clk; } Cn;
static int mx_init(Mx **p, const void *a) { (void)a; Mx *m = calloc(1, sizeof *m); m->s = -1; __sync_synchronize(); *p = m; return 0; }
static Mx *mx(Mx **p) { if ((uintptr_t)*p < 0x10000) { G(); if ((uintptr_t)*p < 0x10000) mx_init(p, 0); E_(); } return *p; }
static SceUID mx_sema(Mx *m) { if (m->s < 0) { G(); if (m->s < 0) { SceUID s = sceKernelCreateSema("m", 0, 0, 1, NULL); if (s < 0) lg("mutex %08x\n", s); m->s = s; } E_(); } return m->s; }
static int mx_lock(Mx **p) {
    Mx *m = mx(p); uint32_t me = TK; if (m->own == me) { m->n++; return 0; }
    if (__sync_bool_compare_and_swap(&m->own, 0, me)) { m->n = 1; return 0; }
    SceUID s = mx_sema(m); __sync_fetch_and_add(&m->w, 1);
    while (!__sync_bool_compare_and_swap(&m->own, 0, me)) { SceUInt t = SLICE; if (s < 0) sceKernelDelayThread(100); else sceKernelWaitSema(s, 1, &t); sigs(); }
    __sync_fetch_and_sub(&m->w, 1); m->n = 1; return 0;
}
static int mx_try(Mx **p) { Mx *m = mx(p); uint32_t me = TK; if (m->own == me) { m->n++; return 0; } if (!__sync_bool_compare_and_swap(&m->own, 0, me)) return 16; m->n = 1; return 0; }
static int mx_unlock(Mx **p) { Mx *m = mx(p); if (m->own != TK) return 1; if (--m->n) return 0; __sync_synchronize(); m->own = 0; __sync_synchronize(); if (m->w > 0 && m->s >= 0) sceKernelSignalSema(m->s, 1); return 0; }
static int mx_destroy(Mx **p) { if ((uintptr_t)*p >= 0x10000) { if ((*p)->s >= 0) sceKernelDeleteSema((*p)->s); free(*p); } *p = 0; return 0; }
static int cn_init(Cn **p, const int *a) { Cn *c = calloc(1, sizeof *c); c->s = sceKernelCreateSema("c", 0, 0, 0x7fff, NULL); c->clk = a ? *a & 1 : 0; if (c->s < 0) lg("cond %08x\n", c->s); *p = c; return 0; }
static Cn *cn(Cn **p) { if ((uintptr_t)*p < 0x10000) { int k = (uintptr_t)*p & 2 ? 1 : 0; G(); if ((uintptr_t)*p < 0x10000) cn_init(p, &k); E_(); } return *p; }
static int cn_w(Cn **p, Mx **m, int64_t us) {
    Cn *c = cn(p); __sync_fetch_and_add(&c->w, 1); mx_unlock(m);
    int r = waitsem(c->s, us);
    if (r) { int o; do { o = c->w; if (o <= 0) { r = sceKernelPollSema(c->s, 1) >= 0 ? 0 : r; break; } } while (!__sync_bool_compare_and_swap(&c->w, o, o - 1)); }
    mx_lock(m); return r;
}
static int cn_wait(Cn **p, Mx **m) { return cn_w(p, m, -1); }
static int cn_twait(Cn **p, Mx **m, const Ts *t) { return cn_w(p, m, left(t, cn(p)->clk)); }
static int cn_signal(Cn **p) { Cn *c = cn(p); int o; do { o = c->w; if (o <= 0) return 0; } while (!__sync_bool_compare_and_swap(&c->w, o, o - 1)); sceKernelSignalSema(c->s, 1); return 0; }
static int cn_bcast(Cn **p) { Cn *c = cn(p); int o = __sync_lock_test_and_set(&c->w, 0); if (o > 0) sceKernelSignalSema(c->s, o); return 0; }
static int cn_destroy(Cn **p) { if ((uintptr_t)*p >= 0x10000) { sceKernelDeleteSema((*p)->s); free(*p); } *p = 0; return 0; }
static int sm_init(SceUID *p, int sh, unsigned v) { (void)sh; *p = sceKernelCreateSema("s", 0, v, 0x7fff, NULL); return 0; }
static int sm_post(SceUID *p) { return sceKernelSignalSema(*p, 1) < 0 ? -1 : 0; }
uint32_t gc_par, gc_ack, gc_n; static uint64_t par0; static int par_s;
static int sm_wait(SceUID *p) { uint64_t a = par0 ? sceKernelGetProcessTimeWide() : 0; int r = waitsem(*p, -1); if (a) gc_ack += sceKernelGetProcessTimeWide() - a; return r; }
static int sm_twait(SceUID *p, const Ts *t) { int r = waitsem(*p, left(t, 0)); if (r) { errno = r; return -1; } return 0; }
static int sm_get(SceUID *p, int *v) { SceKernelSemaInfo i = {.size = sizeof i}; sceKernelGetSemaInfo(*p, &i); *v = i.currentCount; return 0; }
static int once(volatile int *o, void (*f)(void)) { G(); int r = !*o; if (r) *o = 1; E_(); if (r) { f(); __sync_synchronize(); *o = 2; } else while (*o != 2) sceKernelDelayThread(100); return 0; }
static volatile int nkey; static void (*kd[NK])(void *);
static int key_create(int *k, void (*d)(void *)) { int n = __sync_fetch_and_add(&nkey, 1); if (n >= NK) { lg("chaves tls esgotadas\n"); return 11; } kd[n] = d; *k = n; return 0; }
static int key_delete(int k) { kd[k] = 0; return 0; }
static void *getspec(int k) { return self()->tls[k]; }
static int setspec(int k, void *v) { self()->tls[k] = v; return 0; }
static int entry(SceSize n, void *a) {
    (void)n; Th *h = *(Th **)a; tpoe(TK, h); h->id = sceKernelGetThreadId();
    SceKernelThreadInfo i = {.size = sizeof i}; sceKernelGetThreadInfo(h->id, &i); h->stk = i.stack; h->stksz = i.stackSize;
    h->ret = h->fn(h->arg);
    for (int r = 0; r < 4; r++) for (int k = 0; k < nkey && k < NK; k++) if (h->tls[k] && kd[k]) { void *v = h->tls[k]; h->tls[k] = 0; kd[k](v); }
    ttira(TK); h->done = 1;
    if (h->detached) { G(); for (int k = 0; k < 64; k++) if (ths[k] == h) ths[k] = 0; E_(); return sceKernelExitDeleteThread(0); }
    return 0;
}
static int th_create(Th **t, const int *at, void *(*fn)(void *), void *arg) {
    Th *h = calloc(1, sizeof *h); h->fn = fn; h->arg = arg; h->detached = at && at[0] == 1;
    int sz = at && at[2] > 0x10000 ? at[2] : 0x40000; if (sz > 0x100000) sz = 0x100000;
    h->id = sceKernelCreateThread("il2cpp", entry, 0x10000100, sz, 0, 0, NULL);
    lg("[thread] nova %08x pilha %d\n", h->id, sz);
    if (h->id < 0) { free(h); return 11; }
    G(); for (int k = 0; k < 64; k++) if (!ths[k]) { ths[k] = h; break; } E_();
    *t = h; sceKernelStartThread(h->id, sizeof h, &h); return 0;
}
static int th_join(Th *h, void **r) { while (!h->done) { sigs(); sceKernelDelayThread(1000); } if (r) *r = h->ret; return 0; }
static int th_detach(Th *h) { h->detached = 1; return 0; }
static int th_kill(Th *h, int s) { if (!s) return h->done ? 3 : 0; if (h == self()) { if (sigh[s]) sigh[s](s, 0, 0); return 0; } if (!par_s) par_s = s; if (s == par_s) { if (!par0) { par0 = sceKernelGetProcessTimeWide(); gc_n++; } } else if (par0) { gc_par += sceKernelGetProcessTimeWide() - par0; par0 = 0; } __sync_fetch_and_or(&h->pend, 1u << s); return 0; }
static int th_name(Th *h, const char *n) { strncpy(h->name, n, 31); lg("[thread] %08x = %s\n", h->id, n); return 0; }
static int at_init(int *a) { memset(a, 0, 24); return 0; }
static int at_getnp(Th *h, int *a) { memset(a, 0, 24); a[1] = (int)h->stk; a[2] = h->stksz; return 0; }
static int at_getstack(const int *a, void **b, size_t *n) { *b = (void *)a[1]; *n = a[2]; return 0; }
static int pgsz(void) { return 4096; }
static int zero(void) { return 0; }
static int neg1(void) { lg("por fazer, de %x\n", (unsigned)((uint8_t *)__builtin_return_address(0) - il2.base)); errno = 38; return -1; }
static int f_fcntl(int fd, int c, int a) { lg("fcntl %d %d %x\n", fd, c, a); return 0; }
static int mxa_type(int *a, int t) { *a = t; return 0; }
static int s_action(int s, void *const *n, void **o) { if (o) { memset(o, 0, 16); o[0] = sigh[s]; } if (n) sigh[s] = (void *)n[0]; return 0; }
static void *s_signal(int s, void *h) { void *o = sigh[s]; sigh[s] = (uintptr_t)h > 1 ? h : 0; return o; }
static int s_suspend(void *m) { (void)m; Th *h = self(); while (!h->pend) sceKernelDelayThread(200); sigs(); errno = 4; return -1; }

static const char *fix(const char *p, char *b) { if (!strncmp(p, "epic/", 5)) { snprintf(b, 256, "ux0:data/%s", p); return b; }
    if (p[0] != '/') { if (strchr(p, ':')) return p; snprintf(b, 512, "ux0:data/epic/%s", p); return b; }
    snprintf(b, 512, "ux0:data%s", p); return b;
}
static int f_open(const char *p, int fl, int md) {
    char b[512]; int f = fl & 3;
    if (!strncmp(p, "/proc", 5) || !strncmp(p, "/dev", 4) || !strncmp(p, "/sys", 4)) { lg("open %s negado\n", p); errno = 2; return -1; }
    if (fl & 0100) f |= O_CREAT;
    if (fl & 0200) f |= O_EXCL;
    if (fl & 01000) f |= O_TRUNC;
    if (fl & 02000) f |= O_APPEND;
    const char *q = fix(p, b); int r = open(q, f, md ? md : 0666); lg("open %s = %d\n", q, r); return r;
}
static uint8_t fdr[256];
static int f_dup(int f) { if (f < 0 || f > 255) return -1; fdr[f]++; return f; }
static int f_close(int f) { if (f >= 0 && f < 256 && fdr[f]) { fdr[f]--; return 0; } return close(f); }
static FILE sf_[4]; static char sF[3 * 128]; static void *serr = sF + 168;
static int isstd(const void *f) { return (char *)f >= sF && (char *)f < sF + sizeof sF; }
static FILE *f_fopen(const char *p, const char *m) { char b[512]; if (!strncmp(p, "/proc", 5) || !strncmp(p, "/sys", 4)) { lg("fopen %s negado\n", p); return 0; } const char *q = fix(p, b); FILE *f = fopen(q, m); lg("fopen %s = %p\n", q, (void *)f); return f; }
static int f_vfprintf(FILE *f, const char *m, va_list v) { if (!isstd(f)) return vfprintf(f, m, v); char b[1024]; int n = vsnprintf(b, sizeof b, m, v); lg("%s", b); return n; }
static int f_fprintf(FILE *f, const char *m, ...) { va_list v; va_start(v, m); int r = f_vfprintf(f, m, v); va_end(v); return r; }
static int f_fputc(int c, FILE *f) { if (isstd(f)) { lg("%c", c); return c; } return fputc(c, f); }
static size_t f_fwrite(const void *p, size_t s, size_t n, FILE *f) { if (isstd(f)) { lg("%.*s", (int)(s * n), (const char *)p); return n; } return fwrite(p, s, n, f); }
static int f_fflush(FILE *f) { return isstd(f) ? 0 : fflush(f); }
static int f_fseeko(FILE *f, long o, int w) { return fseek(f, o, w); }
static long f_ftello(FILE *f) { return ftell(f); }
static long f_lseek(int f, long o, int w) { return (long)lseek(f, o, w); }
static void st_out(uint8_t *o, uint32_t mode, uint64_t size, uint32_t mt) { memset(o, 0, 104); *(uint32_t *)(o + 12) = 1; *(uint32_t *)(o + 16) = mode; *(uint32_t *)(o + 20) = 1; *(uint64_t *)(o + 48) = size; *(uint32_t *)(o + 56) = 4096; *(uint64_t *)(o + 64) = (size + 511) / 512; *(uint32_t *)(o + 72) = *(uint32_t *)(o + 80) = *(uint32_t *)(o + 88) = mt; *(uint64_t *)(o + 96) = 1; }
static int f_fstat(int fd, uint8_t *o) { long c = (long)lseek(fd, 0, SEEK_CUR), n = (long)lseek(fd, 0, SEEK_END); lg("fstat %d = %ld\n", fd, n); if (n < 0) return -1; lseek(fd, c, SEEK_SET); st_out(o, 0100666, n, 1700000000); return 0; }
static int f_stat(const char *p, uint8_t *o) {
    char b[512]; SceIoStat s; if (sceIoGetstat(fix(p, b), &s) < 0) { errno = 2; return -1; }
    time_t t = 0; sceRtcGetTime_t(&s.st_mtime, &t); st_out(o, SCE_S_ISDIR(s.st_mode) ? 040777 : 0100666, s.st_size, (uint32_t)t); return 0;
}
static int f_access(const char *p, int m) { (void)m; uint8_t o[104]; return f_stat(p, o); }
static int f_mkdir(const char *p, int m) { (void)m; char b[512]; int r = sceIoMkdir(fix(p, b), 0777); if (r < 0) { errno = r == (int)0x80010011 ? 17 : 2; return -1; } return 0; }
static int f_unlink(const char *p) { char b[512]; if (sceIoRemove(fix(p, b)) < 0) { errno = 2; return -1; } return 0; }
static int f_rmdir(const char *p) { char b[512]; if (sceIoRmdir(fix(p, b)) < 0) { errno = 2; return -1; } return 0; }
static int f_rename(const char *p, const char *q) { char b[512], c[512]; const char *d = fix(q, c); sceIoRemove(d); if (sceIoRename(fix(p, b), d) < 0) { errno = 2; return -1; } return 0; }
typedef struct { SceUID d; struct { uint64_t ino, off; uint16_t len; uint8_t type; char name[256]; } e; } Dr;
static Dr *d_open(const char *p) { char b[512]; SceUID d = sceIoDopen(fix(p, b)); if (d < 0) { errno = 2; return 0; } Dr *r = calloc(1, sizeof *r); r->d = d; return r; }
static void *d_read(Dr *d) { SceIoDirent e; memset(&e, 0, sizeof e); if (sceIoDread(d->d, &e) <= 0) return 0; d->e.ino = 1; d->e.len = sizeof d->e; d->e.type = SCE_S_ISDIR(e.d_stat.st_mode) ? 4 : 8; strncpy(d->e.name, e.d_name, 255); return &d->e; }
static int d_close(Dr *d) { sceIoDclose(d->d); free(d); return 0; }
static char *f_getcwd(char *b, size_t n) { if (!b) b = malloc(n = 64); strncpy(b, "/", n); return b; }

static struct { char *raw; uintptr_t p; size_t n; } maps[512];
static size_t mapped;
static void *m_mmap(void *a, size_t n, int pr, int fl, int fd, long off) {
    (void)pr; if (fd >= 0) lg("mmap fd %d n %u fl %x off %ld\n", fd, (unsigned)n, fl, off); size_t z = (n + 0xffff) & ~0xffffu;
    if (fl & 0x10) { memset(a, 0, n); return a; }
    char *r = memalign(0x10000, z);
    if (!r) { lg("mmap %u falhou (total %u KB)\n", (unsigned)n, (unsigned)(mapped >> 10)); errno = 12; return (void *)-1; }
    memset(r, 0, z);
    if (fd >= 0 && !(fl & 0x20)) { long c = (long)lseek(fd, 0, SEEK_CUR); lseek(fd, off, SEEK_SET); size_t g = 0; while (g < n) { int k = read(fd, r + g, n - g > 1 << 20 ? 1 << 20 : n - g); if (k <= 0) break; g += k; } lseek(fd, c, SEEK_SET); }
    G(); for (int i = 0; i < 512; i++) if (!maps[i].raw) { maps[i].raw = r; maps[i].p = (uintptr_t)r; maps[i].n = z; break; } mapped += z; E_();
    if (n > 1 << 20) lg("mmap %u KB (total %u KB)\n", (unsigned)(n >> 10), (unsigned)(mapped >> 10));
    return r;
}
static int m_munmap(void *a, size_t n) {
    G(); for (int i = 0; i < 512; i++) if (maps[i].raw && maps[i].p == (uintptr_t)a && ((n + 0xffff) & ~0xffffu) == maps[i].n) { free(maps[i].raw); maps[i].raw = 0; mapped -= maps[i].n; E_(); return 0; } E_();
    return 0;
}
static int pmemalign(void **p, size_t al, size_t n) { *p = memalign(al, n); return *p ? 0 : 12; }
static int c_gettime(int c, Ts *t) { int64_t u = now_us(c); t->s = u / 1000000; t->ns = u % 1000000 * 1000; return 0; }
static int c_getres(int c, Ts *t) { (void)c; if (t) { t->s = 0; t->ns = 1000; } return 0; }
static int c_tod(Ts *t, void *z) { (void)z; int64_t u = now_us(0); t->s = u / 1000000; t->ns = u % 1000000; return 0; }
static int32_t c_time(int32_t *t) { int32_t v = now_us(0) / 1000000; if (t) *t = v; return v; }
static struct { struct tm t; long gmt; const char *zone; char pad[32]; } tmb;
static void *c_gm(const int32_t *t) { time_t v = *t; memset(&tmb, 0, sizeof tmb); gmtime_r(&v, &tmb.t); tmb.zone = "UTC"; return &tmb; }
static int32_t c_mk(struct tm *t) { return (int32_t)mktime(t); }
static SFP double c_diff(int32_t a, int32_t b) { return (double)a - b; }
static int c_nsleep(const Ts *t, Ts *r) { int64_t u = (int64_t)t->s * 1000000 + t->ns / 1000; if (r) r->s = r->ns = 0; do { sigs(); sceKernelDelayThread(u > SLICE ? SLICE : (SceUInt)(u > 0 ? u : 1)); u -= SLICE; } while (u > 0); return 0; }
static int c_usleep(unsigned u) { Ts t = {u / 1000000, u % 1000000 * 1000}; return c_nsleep(&t, 0); }
static int c_yield(void) { sigs(); sceKernelDelayThread(1); return 0; }
static long c_sysconf(int n) { if (n == 39 || n == 40) return 4096; if (n == 96 || n == 97) return 3; if (n == 98) return 65536; lg("sysconf %d\n", n); return -1; }
typedef struct Fw { volatile int *a; SceUID s; struct Fw *n; } Fw;
static Fw *fwq;
static long futex(volatile int *a, int op, int val, const Ts *ts) {
    int o = op & 127;
    if (o == 0 || o == 9) {
        Th *h = self(); if (!h->fs) h->fs = sceKernelCreateSema("f", 0, 0, 1, NULL);
        Fw w = {a, h->fs, 0};
        G(); if (*a != val) { E_(); errno = 11; return -1; } w.n = fwq; fwq = &w; E_();
        int r = waitsem(h->fs, ts ? o ? left(ts, op & 256 ? 0 : 1) : (int64_t)ts->s * 1000000 + ts->ns / 1000 : -1);
        if (r) {
            int f = 0;
            G(); for (Fw **p = &fwq; *p; p = &(*p)->n) if (*p == &w) { *p = w.n; f = 1; break; } E_();
            if (!f) { sceKernelWaitSema(h->fs, 1, NULL); return 0; }
            errno = 110; return -1;
        }
        return 0;
    }
    if (o == 1 || o == 10) {
        int n = 0;
        G(); for (Fw **p = &fwq; *p && n < val;) if ((*p)->a == a) { SceUID q = (*p)->s; *p = (*p)->n; sceKernelSignalSema(q, 1); n++; } else p = &(*p)->n; E_();
        return n;
    }
    lg("futex op %d\n", op); errno = 38; return -1;
}
static long c_syscall(long n, void *a, long b, long c, void *d) {
    if (n == 240) return futex(a, b, c, d);
    if (n == 224) return self()->id & 0x7fffffff;
    if (n == 384) { for (long i = 0; i < b; i += 64) sceKernelGetRandomNumber((char *)a + i, b - i > 64 ? 64 : b - i); return b; }
    lg("syscall %ld %p %ld %ld\n", n, a, b, c); errno = 38; return -1;
}
static int c_uname(char *u) { memset(u, 0, 65 * 6); strcpy(u, "Linux"); strcpy(u + 65, "vita"); strcpy(u + 130, "4.4"); strcpy(u + 195, "1"); strcpy(u + 260, "armv7l"); return 0; }
static char *c_getenv(const char *n) { lg("getenv %s\n", n); return 0; }
static void c_abort(void) { lg("ABORT de %p (rel %x)\n", __builtin_return_address(0), (unsigned)((uint8_t *)__builtin_return_address(0) - il2.base)); uint32_t *s = __builtin_frame_address(0); lg("[pilha]"); for (int i = 0, k = 0, z = so_pilha(s, 1500); i < z && k < 40; i++) if (s[i] - (uint32_t)il2.base < il2.size) { lg(" %x", (unsigned)(s[i] - (uint32_t)il2.base)); k++; } lg("\n"); lg_fim(); }
static void c_assert(const char *f, int l, const char *fn, const char *e) { lg("ASSERT %s:%d %s %s\n", f, l, fn, e); c_abort(); }
static void c_abmsg(const char *m) { lg("abort: %s\n", m); }
static void c_exit(int c) { lg("exit %d\n", c); lg_fim(); }
static int a_log(int p, const char *t, const char *f, ...) { (void)p; char b[1024]; va_list v; va_start(v, f); vsnprintf(b, sizeof b, f, v); va_end(v); lg("[%s] %s\n", t, b); return 1; }
static void *l_open(const char *n, int f) { (void)f; lg("dlopen %s\n", n ? n : "(eu)"); return n && !strstr(n, "libc.") && !strstr(n, "il2cpp") ? 0 : (void *)1; }
static void *l_sym(void *h, const char *n) { (void)h; void *p = so_sym(&il2, n); if (!p) p = shim_find(n); if (!p) lg("dlsym %s falhou\n", n); return p; }
static const char *l_err(void) { return "nao existe"; }
static int l_addr(const void *a, const void **i) { if ((uint8_t *)a < il2.base || (uint8_t *)a >= il2.base + il2.size) return 0; i[0] = "/epic/libil2cpp.so"; i[1] = il2.base; i[2] = 0; i[3] = 0; return 1; }
static int l_iter(int (*cb)(void *, size_t, void *), void *d) { struct { void *addr; const char *name; void *ph; uint16_t n; uint64_t a, s; size_t m; void *t; } i = {il2.base, "/epic/libil2cpp.so", il2.base + il2.phdr, il2.phnum, 1, 0, 0, 0}; return cb(&i, sizeof i, d); }
static void *l_exidx(uintptr_t pc, int *n) { if (pc < (uintptr_t)il2.base || pc >= (uintptr_t)il2.base + il2.size) { *n = 0; return 0; } *n = il2.nex; return il2.exidx; }
static int c_atexit(void) { return 0; }
static int c_strerr(int e, char *b, size_t n) { snprintf(b, n, "erro %d", e); return 0; }
static size_t c_strlcpy(char *d, const char *s, size_t n) { size_t l = strlen(s); if (n) { size_t k = l < n - 1 ? l : n - 1; memcpy(d, s, k); d[k] = 0; } return l; }
static int c_vasp(char **o, const char *f, va_list v) { va_list w; va_copy(w, v); int n = vsnprintf(0, 0, f, w); va_end(w); *o = malloc(n + 1); return vsnprintf(*o, n + 1, f, v); }
static size_t c_mbmax(void) { return 4; }
static uint32_t guard = 0x5aa5c33c;
static char *c_setloc(int a, const char *l) { (void)a; (void)l; return "C"; }
static int c_isw(wint_t c) { return iswalpha(c); }
#define W1(n) static int w_##n(wint_t c, void *l) { (void)l; return isw##n(c); }
W1(blank) W1(cntrl) W1(digit) W1(lower) W1(print) W1(punct) W1(space) W1(upper) W1(xdigit)
static int w_alpha(wint_t c, void *l) { (void)l; return c_isw(c); }
static wint_t w_tolower(wint_t c, void *l) { (void)l; return towlower(c); }
static wint_t w_toupper(wint_t c, void *l) { (void)l; return towupper(c); }
static int c_scoll(const char *a, const char *b, void *l) { (void)l; return strcmp(a, b); }
static size_t c_sxfrm(char *d, const char *s, size_t n, void *l) { (void)l; return strxfrm(d, s, n); }
static int c_wcoll(const wchar_t *a, const wchar_t *b, void *l) { (void)l; return wcscmp(a, b); }
static size_t c_wxfrm(wchar_t *d, const wchar_t *s, size_t n, void *l) { (void)l; return wcsxfrm(d, s, n); }
static size_t c_sftime(char *d, size_t n, const char *f, const struct tm *t, void *l) { (void)l; return strftime(d, n, f, t); }
static long long c_stoll(const char *s, char **e, int b, void *l) { (void)l; return strtoll(s, e, b); }
static unsigned long long c_stoull(const char *s, char **e, int b, void *l) { (void)l; return strtoull(s, e, b); }
#define D1(n) static SFP double d_##n(double x) { return n(x); }
#define D2(n) static SFP double d_##n(double x, double y) { return n(x, y); }
#define F1(n) static SFP float d_##n(float x) { return n(x); }
#define F2(n) static SFP float d_##n(float x, float y) { return n(x, y); }
D1(acos) D1(atan) D1(ceil) D1(cos) D1(floor) D1(log) D1(log10) D1(logb) D1(sin) D1(tan) D2(atan2) D2(fmax) D2(fmod) D2(hypot) D2(pow)
F1(acosf) F1(atanf) F1(ceilf) F1(cosf) F1(exp2f) F1(floorf) F1(logf) F1(sinf) F1(tanf) F2(atan2f) F2(fmodf) F2(powf)
static SFP double d_modf(double x, double *p) { return modf(x, p); }
static SFP double d_scalbn(double x, int n) { return scalbn(x, n); }
static SFP void d_sincosf(float x, float *s, float *c) { *s = sinf(x); *c = cosf(x); }
static SFP double d_strtod(const char *s, char **e) { return strtod(s, e); }
static SFP double d_strtold_l(const char *s, char **e, void *l) { (void)l; return strtod(s, e); }
static SFP float d_strtof(const char *s, char **e) { return strtof(s, e); }
static SFP double d_wcstod(const wchar_t *s, wchar_t **e) { return wcstod(s, e); }
static SFP float d_wcstof(const wchar_t *s, wchar_t **e) { return wcstof(s, e); }

void shim_init(void) { gl = sceKernelCreateMutex("g", 2, 0, NULL); (void)sf_; mainth = *self(); }
#define S(n) {#n, (void *)n}
#define A(n, f) {#n, (void *)f}
const Sym shim_syms[] = {
#include "syms.inc"
    {0, 0}};
void *shim_find(const char *n) { for (const Sym *s = shim_syms; s->name; s++) if (!strcmp(s->name, n)) return s->fn; return 0; }
