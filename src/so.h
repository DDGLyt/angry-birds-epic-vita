#pragma once
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
#define SFP __attribute__((pcs("aapcs")))
typedef struct { const char *name; void *fn; } Sym;
typedef struct { uint8_t *base; uint32_t size, nsym; const uint8_t *symtab; const char *strtab; void *exidx; int nex; uint32_t phdr, phnum; } So;
extern So il2; extern uint32_t gc_par, gc_ack, gc_n;
extern const Sym shim_syms[];
int so_load(So *s, const char *path);
int so_can(void); void so_falhas(void); int so_pilha(const void *p, int max);
void *so_extra(So *s);
void so_seal(So *s, int k);
void so_init(So *s);
void *so_sym(So *s, const char *name);
void *shim_find(const char *name);
void shim_init(void);
void lg(const char *f, ...) __attribute__((format(printf, 1, 2)));
#ifdef __cplusplus
}
#endif
