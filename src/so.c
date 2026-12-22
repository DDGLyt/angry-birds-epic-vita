#include "so.h"
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/processmgr.h>
#include <stdlib.h>
#include <string.h>
#include <elf.h>

typedef struct { uint32_t r[13], sp, lr, pc; uint64_t v[32]; uint32_t spsr, fpscr, fpexc, fsr, far, type; } KuCtx;
SceUID kuKernelMemReserve(void **a, SceSize n, SceKernelMemBlockType t); int kuKernelMemCommit(void *a, SceSize n, SceUInt32 p, void *o); int kuKernelMemProtect(void *a, SceSize n, SceUInt32 p); void kuKernelFlushCaches(const void *p, SceSize n); int kuKernelRegisterExceptionHandler(SceUInt32 t, void (*h)(KuCtx *), void *old, void *opt);
#define EXTRA 0x20000
#define KR 0x40
#define KW 0x20
#define KX 0x10
static uint32_t text_end;
void lg_fim(void) __attribute__((noreturn)); void lg_flush(void);
int so_can(void) { void *a = 0; SceUID m = kuKernelMemReserve(&a, 0x1000, SCE_KERNEL_MEMBLOCK_TYPE_USER_RW); if (m < 0 || !a) return 0; int r = kuKernelMemCommit(a, 0x1000, KR | KW, 0); sceKernelFreeMemBlock(m); return r >= 0; }
int so_pilha(const void *p, int max) { SceKernelThreadInfo f = {.size = sizeof f}; if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &f) < 0) return 0; uint32_t a = (uint32_t)p, b = (uint32_t)f.stack, e = b + f.stackSize; if (a < b || a >= e) return 0; int n = (e - a) / 4; return n < max ? n : max; }
static void falha(KuCtx *c) {
    static int uma; if (uma++) { lg("\nABORT segunda falha pc %08x far %08x\n", (unsigned)c->pc, (unsigned)c->far); lg_flush(); sceKernelExitProcess(1); }
    uint32_t b = (uint32_t)il2.base; lg("\nFALHA tipo %u pc %08x lr %08x sp %08x far %08x fsr %08x base %08x\n", (unsigned)c->type, (unsigned)c->pc, (unsigned)c->lr, (unsigned)c->sp, (unsigned)c->far, (unsigned)c->fsr, (unsigned)b);
    for (int i = 0; i < 13; i++) lg("r%d %08x ", i, (unsigned)c->r[i]);
    lg("\nmain %08x\n[pilha] %x %x", (unsigned)(uint32_t)falha, (unsigned)(c->pc - b), (unsigned)(c->lr - b));
    uint32_t *s = (uint32_t *)(c->sp & ~3u), eu = (uint32_t)falha; lg(" (m%+d m%+d)", (int)(c->pc - eu), (int)(c->lr - eu)); for (int i = 0, k = 0, z = so_pilha(s, 1500); i < z && k < 40; i++) { uint32_t x = s[i]; if (b && x - b < text_end) { lg(" %x", (unsigned)(x - b)); k++; } else if (x - eu + 0x180000 < 0x300000) { lg(" m%+d", (int)(x - eu)); k++; } }
    lg("\nABORT falha\n"); lg_fim();
}
void abort(void) { uint32_t *s = __builtin_frame_address(0), eu = (uint32_t)falha; lg("ABORT abort de m%+d\n[pilha]", (int)((uint32_t)__builtin_return_address(0) - eu)); for (int i = 0, k = 0, z = so_pilha(s, 1500); i < z && k < 40; i++) if (s[i] - eu + 0x180000 < 0x300000) { lg(" m%+d", (int)(s[i] - eu)); k++; } lg("\n"); lg_fim(); }
void so_falhas(void) { int h = 0; for (int t = 0; t < 3; t++) h |= kuKernelRegisterExceptionHandler(t, falha, 0, 0); lg("falhas %08x\n", h); }
static void *undef[64]; static const char *undefn[64]; static int nundef;
static int missing(void) { lg("simbolo por ligar chamado\n"); return 0; }
int so_load(So *s, const char *path) {
    SceUID f = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (f < 0) return 0;
    Elf32_Ehdr eh; Elf32_Phdr ph[16];
    sceIoRead(f, &eh, sizeof eh);
    sceIoPread(f, ph, eh.e_phnum * sizeof *ph, eh.e_phoff);
    uint32_t top = 0;
    for (int i = 0; i < eh.e_phnum; i++) if (ph[i].p_type == PT_LOAD && ph[i].p_vaddr + ph[i].p_memsz > top) top = ph[i].p_vaddr + ph[i].p_memsz;
    top = (top + 0xfffff) & ~0xfffffu;
    void *bs = 0; SceUID m = kuKernelMemReserve(&bs, top + EXTRA, SCE_KERNEL_MEMBLOCK_TYPE_USER_RW);
    if (m < 0) { lg("sem memoria para o codigo: %08x (%u)\n", m, (unsigned)top); return 0; }
    int cr = kuKernelMemCommit(bs, top + EXTRA, KR | KW, 0); if (cr < 0) { lg("commit %08x\n", cr); return 0; }
    memset(bs, 0, top + EXTRA);
    s->base = bs; for (int i = 0; i < eh.e_phnum; i++) if (ph[i].p_type == PT_LOAD && (ph[i].p_flags & PF_X)) text_end = (ph[i].p_vaddr + ph[i].p_memsz + 0xfff) & ~0xfffu;
    s->size = top; s->phdr = eh.e_phoff; s->phnum = eh.e_phnum;
    const Elf32_Dyn *dy = 0;
    for (int i = 0; i < eh.e_phnum; i++) {
        if (ph[i].p_type == PT_LOAD) {
            uint32_t got = 0;
            while (got < ph[i].p_filesz) {
                uint32_t n = ph[i].p_filesz - got; if (n > 1 << 20) n = 1 << 20;
                int r = sceIoPread(f, s->base + ph[i].p_vaddr + got, n, ph[i].p_offset + got);
                if (r <= 0) return 0;
                got += r;
            }
        } else if (ph[i].p_type == PT_DYNAMIC) dy = (void *)(s->base + ph[i].p_vaddr);
        else if (ph[i].p_type == 0x70000001) { s->exidx = s->base + ph[i].p_vaddr; s->nex = ph[i].p_memsz / 8; }
    }
    sceIoClose(f);
    uint32_t rel[2] = {0, 0}, rsz[2] = {0, 0}, *gh = 0;
    for (const Elf32_Dyn *d = dy; d->d_tag; d++) switch (d->d_tag) {
        case DT_SYMTAB: s->symtab = s->base + d->d_un.d_ptr; break;
        case DT_STRTAB: s->strtab = (char *)s->base + d->d_un.d_ptr; break;
        case DT_REL: rel[0] = d->d_un.d_ptr; break;
        case DT_RELSZ: rsz[0] = d->d_un.d_val; break;
        case DT_JMPREL: rel[1] = d->d_un.d_ptr; break;
        case DT_PLTRELSZ: rsz[1] = d->d_un.d_val; break;
        case 0x6ffffef5: gh = (uint32_t *)(s->base + d->d_un.d_ptr); break;
    }
    if (gh) {
        uint32_t nb = gh[0], so = gh[1], *bk = gh + 4 + gh[2], *ch = bk + nb, mx = 0;
        for (uint32_t i = 0; i < nb; i++) if (bk[i] > mx) mx = bk[i];
        if (mx >= so) { while (!(ch[mx - so] & 1)) mx++; mx++; }
        s->nsym = mx;
    }
    const Elf32_Sym *st = (void *)s->symtab;
    for (int t = 0; t < 2; t++) {
        const Elf32_Rel *r = (void *)(s->base + rel[t]);
        for (uint32_t i = 0; i < rsz[t] / 8; i++) {
            uint32_t *p = (uint32_t *)(s->base + r[i].r_offset), ty = r[i].r_info & 255, k = r[i].r_info >> 8, v = 0;
            if (ty == 23) { *p += (uint32_t)s->base; continue; }
            if (k) {
                const char *n = s->strtab + st[k].st_name;
                if (st[k].st_shndx) v = (uint32_t)s->base + st[k].st_value;
                else if (!(v = (uint32_t)shim_find(n)) && st[k].st_info >> 4 != STB_WEAK) {
                    v = (uint32_t)missing;
                    int j = 0; while (j < nundef && strcmp(undefn[j], n)) j++;
                    if (j == nundef && j < 64) { undefn[nundef++] = n; lg("por ligar: %s\n", n); }
                }
            }
            if (ty == 2) *p += v; else if (ty == 21 || ty == 22) *p = v; else lg("relocacao %u\n", (unsigned)ty);
        }
    }
    (void)undef;
    return 1;
}
void *so_extra(So *s) { return s->base + s->size; }
void so_seal(So *s, int k) {
    void *a = k ? s->base + s->size : s->base; uint32_t n = k ? EXTRA : text_end; kuKernelFlushCaches(a, n); int r = kuKernelMemProtect(a, n, KR | KX); kuKernelFlushCaches(a, n);
    lg("codigo %p %x selado %08x\n", a, (unsigned)n, r);
}
void so_init(So *s) {
    Elf32_Phdr *ph = (void *)(s->base + s->phdr);
    for (uint32_t i = 0; i < s->phnum; i++) if (ph[i].p_type == PT_DYNAMIC) {
        uint32_t a = 0, n = 0;
        for (Elf32_Dyn *d = (void *)(s->base + ph[i].p_vaddr); d->d_tag; d++) { if (d->d_tag == DT_INIT_ARRAY) a = d->d_un.d_ptr; if (d->d_tag == DT_INIT_ARRAYSZ) n = d->d_un.d_val / 4; }
        void (**f)(void) = (void *)(s->base + a);
        for (uint32_t k = 0; k < n; k++) if (f[k] && (int)f[k] != -1) f[k]();
    }
}
void *so_sym(So *s, const char *name) {
    const Elf32_Sym *st = (void *)s->symtab;
    for (uint32_t i = 1; i < s->nsym; i++) if (st[i].st_shndx && !strcmp(s->strtab + st[i].st_name, name)) return s->base + st[i].st_value;
    return 0;
}
