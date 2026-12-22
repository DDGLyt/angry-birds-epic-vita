#include "engine.h"
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/clib.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <stdarg.h>
#include <malloc.h>
#include <exception>
extern "C" { int _newlib_heap_size_user = 250 * 1024 * 1024; unsigned int sceUserMainThreadStackSize = 2 * 1024 * 1024; So il2; }
extern "C" void lg_fim(void) __attribute__((noreturn)); static SceUID lf = -1;
static char lb[16384]; static volatile int ln, lk;
static bool cedo = true;
static void lgl() { for (int i = 0; i < 4000 && __sync_lock_test_and_set(&lk, 1); i++) sceKernelDelayThread(50); }
static void lgw() { if (lf >= 0 && ln) sceIoWrite(lf, lb, ln); ln = 0; }
extern "C" void lg_flush() { lgw(); if (lf >= 0) sceIoSyncByFd(lf, 0); }
static SceUID l_sem = -1, l_mtx;
static int l_thr(SceSize, void *) { static char t[16384]; for (;;) { sceKernelWaitSema(l_sem, 1, nullptr); sceKernelLockMutex(l_mtx, 1, nullptr); lgl(); int n = ln; memcpy(t, lb, n); ln = 0; __sync_lock_release(&lk); if (lf >= 0 && n) sceIoWrite(lf, t, n); sceKernelUnlockMutex(l_mtx, 1); } }
static void lg_pede() { if (l_sem < 0) { l_mtx = sceKernelCreateMutex("reg", 0, 0, nullptr); l_sem = sceKernelCreateSema("reg", 0, 0, 1000, nullptr); SceUID h = sceKernelCreateThread("reg", l_thr, 0x10000100 + 20, 0x8000, 0, SCE_KERNEL_CPU_MASK_USER_1, nullptr); sceKernelStartThread(h, 0, nullptr); } sceKernelSignalSema(l_sem, 1); }
void lg(const char *f, ...) {
    char b[2048]; va_list v; va_start(v, f); int n = vsnprintf(b, sizeof b, f, v); va_end(v); if (n > 2047) n = 2047;
#ifdef LIMITE
    sceClibPrintf("%s", b);
#endif
    lgl(); if (ln + n > (int)sizeof lb) lgw(); memcpy(lb + ln, b, n); ln += n;
#ifdef LIMITE
    lgw();
#else
    if (cedo) lgw();
#endif
    __sync_lock_release(&lk);
}
void mem(const char *w) { struct mallinfo i = mallinfo(); SceKernelFreeMemorySizeInfo f; f.size = sizeof f; sceKernelGetFreeMemorySize(&f); lg("[mem] %s: malloc %u KB, gerido %d/%d KB, livre user %u KB cdram %u KB\n", w, (unsigned)(i.uordblks >> 10), i2_gc_get_used_size ? (int)(i2_gc_get_used_size() >> 10) : 0, i2_gc_get_heap_size ? (int)(i2_gc_get_heap_size() >> 10) : 0, (unsigned)(f.size_user >> 10), (unsigned)(f.size_cdram >> 10)); }
static const char *const icn[] = {
#include "icalls.inc"
};
#define NIC (int)(sizeof icn / sizeof *icn)
static u8 seen[NIC];
extern "C" __attribute__((used)) int icall_log(int i, void *lr) { if (!seen[i]) { seen[i] = 1; lg("[icall] %s\n", icn[i]); } return 0; }
static __attribute__((naked)) void icall_tr(void) { __asm__("push {r4, lr}\n mov r0, r12\n bl icall_log\n mov r0, #0\n mov r1, #0\n pop {r4, pc}\n"); }
#ifdef PERFIL
#include "mets.inc"
#define NMT (int)(sizeof mets / sizeof *mets)
#define NPF (NIC + NMT)
static const char *pf_nm(int i) { return i < NIC ? icn[i] : mets[i - NIC].n; }
static u32 pf_t[NPF], pf_n[NPF], pf_tot; static void *pf_f[NPF]; static struct { void *lr; u64 t; int i; } pf_s[400]; static int pf_d; static u32 pf_main;
extern "C" __attribute__((used)) void *pf_ent(int i, void *lr) { if (pf_main != (u32)sceKernelGetThreadId() || pf_d >= 399) return nullptr; pf_s[pf_d++] = {lr, now_us64(), i}; return lr; }
extern "C" __attribute__((used)) void *pf_sai() { auto &s = pf_s[--pf_d]; u32 d = now_us64() - s.t; pf_t[s.i] += d; pf_n[s.i]++; if (!pf_d) pf_tot += d; return s.lr; }
extern "C" __attribute__((used, naked)) void pf_ret(void) { __asm__("push {r0, r1, r2, r3}\n bl pf_sai\n mov lr, r0\n pop {r0, r1, r2, r3}\n bx lr\n"); }
static __attribute__((naked)) void pf_tr(void) { __asm__("push {r0, r1, r2, r3, r12, lr}\n mov r0, r12\n mov r1, lr\n bl pf_ent\n cmp r0, #0\n ldr r0, =pf_ret\n it ne\n strne r0, [sp, #20]\n ldr r0, [sp, #16]\n bl pf_fn\n str r0, [sp, #16]\n pop {r0, r1, r2, r3, r12, lr}\n bx r12\n .ltorg\n"); }
static u32 am[400][14]; static int nam; static u64 amt;
extern "C" void pf_amostra(void *sp) { u64 t = now_us64(); if (t - amt < 1000 || nam >= 400 || pf_main != (u32)sceKernelGetThreadId()) return; u32 *q = am[nam++]; q[0] = (t - amt) > 9999 ? 9999 : t - amt; amt = t; int k = 1; u32 *s = (u32 *)sp; for (int i = 0, z = so_pilha(s, 1200); i < z && k < 14; i++) { u32 v = s[i] - (u32)il2.base; if (v < il2.size && !(v & 3) && v > 0x1000 && (((u32 *)(il2.base + v))[-1] >> 24 & 15) == 11) q[k++] = v; } while (k < 14) q[k++] = 0; }
extern "C" __attribute__((used)) void *pf_fn(int i) { return pf_f[i]; }
static void pf_mostra(u32 t) { pf_main = sceKernelGetThreadId(); if (t > 22000 && tim.frame > 600) { std::vector<std::pair<u32, int>> v; for (int i = 0; i < NPF; i++) if (pf_t[i] > 900) v.push_back({pf_t[i], i}); std::sort(v.rbegin(), v.rend()); lg("[perfil] q%d %u us, nativas %u\n", tim.frame, (unsigned)t, (unsigned)pf_tot); for (size_t i = 0; i < v.size() && i < 45; i++) lg("[perfil]    %u us %ux %s\n", (unsigned)v[i].first, (unsigned)pf_n[v[i].second], pf_nm(v[i].second)); } memset(pf_t, 0, sizeof pf_t); memset(pf_n, 0, sizeof pf_n); pf_tot = 0; pf_d = 0; if (0) for (int i = 0; i < nam; i++) { lg("[am] q%d %u", tim.frame, (unsigned)am[i][0]); for (int k = 1; k < 14 && am[i][k]; k++) lg(" %x", (unsigned)am[i][k]); lg("\n"); } nam = 0; amt = now_us64(); }
#endif
#ifdef PERFIL
static void pf_mets() { u32 *t = (u32 *)so_extra(&il2) + 0x1400; for (int i = 0; i < NMT && i < 4500; i++) { u32 *o = (u32 *)(il2.base + mets[i].a); if (*o >> 24 == 0xea) continue; t[0] = *o; t[1] = 0xea000000 | (((u32)(o + 1) - (u32)(t + 1) - 8) >> 2 & 0xffffff); pf_f[NIC + i] = t; t += 2; t[0] = 0xe59fc000; t[1] = 0xe59ff000; t[2] = NIC + i; t[3] = (u32)pf_tr; *o = 0xea000000 | (((u32)t - (u32)o - 8) >> 2 & 0xffffff); t += 4; } lg("%d metodos medidos\n", NMT); }
#endif
static void icalls_reg() {
    std::unordered_map<std::string, void *> m; for (Reg *r = Reg::head(); r; r = r->next) m[r->n] = r->f;
    u32 *th = (u32 *)so_extra(&il2); int ok = 0; std::unordered_map<std::string, int> us;
    for (int i = 0; i < NIC; i++) {
        std::string n = icn[i]; n = n.substr(0, n.find('(')); auto k = m.find(n); if (k == m.end() && n.size() > 9 && n.compare(n.size() - 9, 9, "_Injected") == 0) { n.resize(n.size() - 9); k = m.find(n); }
        if (k != m.end()) { void *fn = k->second;
#ifdef PERFIL
            pf_f[i] = fn; th[0] = 0xe59fc000; th[1] = 0xe59ff000; th[2] = i; th[3] = (u32)pf_tr; fn = th; th += 4;
#endif
            i2_add_internal_call(icn[i], fn); ok++; us[n]++; } else { th[0] = 0xe59fc000; th[1] = 0xe59ff000; th[2] = i; th[3] = (u32)icall_tr; i2_add_internal_call(icn[i], th); th += 4; }
    }
#ifdef LIMITE
    for (auto &x : m) if (!us.count(x.first)) lg("sem uso: %s\n", x.first.c_str());
#endif
    lg("%d de %d funcoes nativas feitas\n", ok, NIC);
}
struct RI { std::string as, ns, c, m; int t; }; static std::vector<RI> ris;
static std::string jstr(const std::string &s, size_t &p, const char *k) { size_t a = s.find(std::string("\"") + k + "\":", p); if (a == s.npos) { p = a; return ""; } a += strlen(k) + 3; if (s[a] == '"') { size_t b = s.find('"', a + 1); p = b; return s.substr(a + 1, b - a - 1); } size_t b = s.find_first_of(",}", a); p = b; return s.substr(a, b - a); }
static void ri_load() { std::vector<u8> v; if (!apk.load("assets/bin/Data/RuntimeInitializeOnLoads.json", v)) { lg("sem RuntimeInitialize\n"); return; } std::string s(v.begin(), v.end()); size_t p = 0; for (;;) { RI r; r.as = jstr(s, p, "assemblyName"); if (p == s.npos) break; r.ns = jstr(s, p, "nameSpace"); r.c = jstr(s, p, "className"); r.m = jstr(s, p, "methodName"); r.t = atoi(jstr(s, p, "loadTypes").c_str()); ris.push_back(r); } }
static void ri_run(int t) { for (auto &r : ris) if (r.t == t) { std::string c = r.c; void *k = nullptr; size_t a = c.find_first_of("+/"); k = cls_of(r.as.c_str(), r.ns.c_str(), c.substr(0, a).c_str()); if (a != c.npos) k = nullptr; void *m = k ? i2_class_get_method_from_name(k, r.m.c_str(), 0) : nullptr; lg("[init %d] %s.%s::%s%s\n", t, r.ns.c_str(), c.c_str(), r.m.c_str(), m ? "" : " (falta)"); if (m) invoke(m, nullptr); } }
void run_phase(int i); void run_starts(); void input_update(); void validate(Bundle *b); void prefs_save(); void audio_update();
static void *m_sync;
int ncomp(); static u32 ph[8], pq[8], pio[8], tot, npes; static Pico pmau; static int qmau; static u64 pt; static void lap(int i) { u64 n = now_us64(); ph[i] += n - pt; pq[i] = n - pt; pt = n; }
static void picos() {
    pico.gp = gc_par; pico.ga = gc_ack; pico.gn = gc_n; gc_par = gc_ack = gc_n = 0;
    u32 t = 0; for (u32 x : pq) t += x; t -= std::min(t, pico.wt); if (t > 16000) npes++;
#ifdef PERFIL
    pf_mostra(t);
#endif
    if (t > tot) { tot = t; memcpy(pio, pq, sizeof pq); pmau = pico; qmau = tim.frame; } pico = Pico();
    if (tim.frame % 120 == 0) { lg("[pico] q%d %u us (pesados %u): update %u corr %u ops %u anim %u late %u part %u desenho %u (espera %u) fim %u; %u texturas %u us; %u part, %u tri, %u lotes, %.1f camadas; gc %u paragens %u us (resposta %u)\n", qmau, tot, npes, pio[0], pio[1], pio[2], pio[3], pio[4], pio[5], pio[6], pmau.wt, pio[7], pmau.un, pmau.ut, pmau.part, pmau.tri, pmau.lot, pmau.fill, pmau.gn, pmau.gp, pmau.ga); tot = npes = 0; }
}
extern int fx_em;
static void frame() {
    if (fx_em && tim.frame >= fx_em) { fx_em = 0; tex_fx(); }
    static u64 last = now_us64(); u64 n = now_us64(); float d = (n - last) / 1e6f; last = n; if (d > .333f) d = .333f; tim.udt = d; tim.ut += d; tim.dt = d * tim.scale; tim.sdt = tim.sdt * .8f + tim.dt * .2f; tim.frame++;
    pt = now_us64(); input_update();
    while (tim.ft + tim.fdt <= tim.t + tim.dt) { tim.ft += tim.fdt; float o = tim.dt; tim.dt = tim.fdt; run_phase(2); co_run(3); tim.dt = o; }
    tim.t += tim.dt; run_starts(); run_phase(0); lap(0); if (m_sync) invoke(m_sync, nullptr); co_run(0); invoke_run(); lap(1); ops_run(); lap(2);
    anim_update(tim.dt); lap(3); run_starts(); run_phase(1); frame_destroy(); lap(4); part_update(tim.dt); lap(5); audio_update(); render_frame(); lap(6); co_run(2); frame_destroy(); if (limpar_ja) { limpar_ja = false; cemiterio(); } lap(7); picos();
    static u64 t0 = now_us64(); if (tim.frame % 120 == 0) { u64 t = now_us64(); lg("[tempo] %d fps; us: update %u corr %u ops %u anim %u late %u part %u desenho %u fim %u; %d comp\n", (int)(120e6 / (t - t0) + .5), ph[0] / 120, ph[1] / 120, ph[2] / 120, ph[3] / 120, ph[4] / 120, ph[5] / 120, ph[6] / 120, ph[7] / 120, ncomp()); memset(ph, 0, sizeof ph); t0 = t; }
}
static void term() { u32 *s = (u32 *)__builtin_frame_address(0); lg("ABORT terminate, pilha:"); for (int i = 0, n = 0, z = so_pilha(s, 1500); i < z && n < 40; i++) if ((s[i] > 0x81000000 && s[i] < 0x81300000) || (s[i] > (u32)il2.base && s[i] < (u32)il2.base + il2.size)) { lg(" %x", s[i]); n++; } lg("\n"); try { throw; } catch (std::exception &e) { lg("ABORT %s\n", e.what()); } catch (...) {} lg_fim(); }
#ifdef GALERIA
static void galeria() {
    static std::vector<GO *> on; static int pg = GALERIA - 1, un = 1; if (tim.frame < 700 || (tim.frame - 700) % 1200) return; for (auto g : on) destroy(g); on.clear();
    int layer = 0; for (auto c : cams) if (c->go->name != "Camera_Scenery") c->n.m_Enabled = 0; for (auto r : rends) if (r->go->name.find("RedBird(Clone)") == 0) layer = r->go->layer; if (un && !(un = 0)) for (auto r : rends) if (r->cls == 137) r->en = false;
    FILE *f = fopen("ux0:data/epic/galeria.txt", "r"); char a[80], n[80]; int id, k = 0; while (fscanf(f, "%79s %d %79s", a, &id, n) == 3) { int c = k++ - pg * 24; if (c < 0 || c >= 24) continue; SFile *sf = any_file(a); ObjInfo *i = sf ? sf->find(id) : nullptr; if (!i) { lg("[gal] falta %s\n", n); continue; } V3 p{-530.f + c % 6 * 212, 190.f - c / 6 * 180, -400}; Q4 q{0, 0, 0, 1}; GO *g = (GO *)instantiate(obj_of(sf, i), nullptr, false, &p, &q); if (!g) { lg("[gal] nulo %s\n", n); continue; } std::vector<Tr *> st{g->tr}; while (!st.empty()) { Tr *t = st.back(); st.pop_back(); t->go->layer = layer; for (auto x : t->ch) st.push_back(x); } set_active(g, true); on.push_back(g); lg("[gal] pagina %d lugar %d %s\n", pg, c, n); }
    fclose(f); pg++;
}
#endif
void boot(); void etapa(int n, const char *s); void atalhos_por(u32 *t); void atalhos_tipos(void *img);
int main() {
    std::set_terminate(term);
    lf = sceIoOpen("ux0:data/epic/log.txt", (SceMode)(SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC), 0666); sceIoMkdir("ux0:data/epic/save", 0777); sceIoMkdir("ux0:data/epic/cache", 0777);
    lg("versao 4\n"); boot(); etapa(2, "camada"); shim_init(); etapa(3, "codigo"); if (!so_load(&il2, "ux0:data/epic/libil2cpp.so")) { lg("ABORT falta libil2cpp.so\n"); lg_fim(); }
    etapa(4, "selar"); 
    atalhos_por((u32 *)so_extra(&il2) + (0x20000 - 0x100) / 4);
#ifdef PERFIL
    pf_mets();
#endif
    so_seal(&il2, 0); etapa(5, "construtores"); so_init(&il2); etapa(6, "ligar"); il2_link(); icalls_reg(); so_seal(&il2, 1); lg("base %p\n", il2.base); etapa(7, "il2cpp"); i2_set_data_dir("/epic/Data/Managed"); i2_set_config_dir("/epic/Data/Managed/etc"); if (!i2_init("IL2CPP Root Domain")) { lg("ABORT init\n"); lg_fim(); }
    lg("gc incremental %d, fatia %d us\n", i2_gc_is_incremental(), (int)(i2_gc_get_max_time_slice_ns() / 1000)); etapa(8, "scripts"); script_init(); mem("inicio");
#ifdef SOMTESTE
    void som_teste(); som_teste();
#endif
#ifdef VALIDAR
    validate(&game); mem("validado"); i2_gc_collect(2); mem("gc"); lg("FIM\n"); sceKernelExitProcess(0);
#endif
    SFile *g = game.file("globalgamemanagers"); std::vector<u8> b; for (auto &i : g->objs) if (g->types[i.type].cls == 141) { g->read(i, b); Rd r{b.data(), b.data(), b.data() + b.size(), g, false}; N_BuildSettings n; rd(r, n); scene_names = n.scenes; } lg("%d cenas\n", (int)scene_names.size());
    etapa(9, "graficos"); gfx_init(); etapa(10, "gestores"); scenes[0] = {"DontDestroyOnLoad", -1, false, true}; void *sc = cls_of("UnityEngine.CoreModule", "UnityEngine", "UnitySynchronizationContext"); if (sc) { void *mi = i2_class_get_method_from_name(sc, "InitializeSynchronizationContext", 0); if (mi) invoke(mi, nullptr); m_sync = i2_class_get_method_from_name(sc, "ExecuteTasks", 0); }
    ri_load(); ri_run(4); ri_run(2); ri_run(3); ri_run(1); aquecer(); atalhos_tipos(img("Assembly-CSharp.dll")); etapa(11, "cena"); load_level(0, false); ri_run(0); mem("cena 0"); etapa(12, "jogo");
    for (;;) {
        frame(); if (tim.frame == 1 || tim.frame == 30) etapa(12, "quadro"); if (tim.frame == 240) cedo = false; if (tim.frame % 120 == 0) lg_pede();
#ifdef GALERIA
        galeria();
#endif
        if (tim.frame % 300 == 0) { char w[40]; snprintf(w, 40, "quadro %d", tim.frame); mem(w); }
#ifdef CENSO
        { extern void censo(const char *); if (tim.frame % 600 == 0) { char w[40]; snprintf(w, 40, "quadro %d", tim.frame); censo(w); } }
#endif
#ifdef LIMITE
#ifdef LIMITE
        if (tim.frame % 400 == 399) co_dump();
#endif
        if (tim.frame == LIMITE) { lg("FIM\n"); sceKernelExitProcess(0); }
#endif
    }
}
