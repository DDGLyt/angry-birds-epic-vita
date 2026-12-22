#include "engine.h"
#include <psp2/audioout.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <vorbis/codec.h>
static SceUID mtx; struct Lock { Lock() { sceKernelLockMutex(mtx, 1, nullptr); } ~Lock() { sceKernelUnlockMutex(mtx, 1); } };
struct Snd { SFile *f; std::string path; u64 off; u32 size = 0, ns = 0, crc = 0; int hz, ch; std::vector<u8> mem; bool ok = false; u32 last = 0; };
struct VI { vorbis_info i; vorbis_comment c; };
static u32 crc32(const u8 *p, int n) { u32 c = ~0u; while (n--) { c ^= *p++; for (int i = 0; i < 8; i++) c = c >> 1 ^ (c & 1 ? 0xedb88320 : 0); } return ~c; }
bool apk_slice(const std::string &n, u32 off, u32 len, std::vector<u8> &out);
static bool setup(u32 crc, std::vector<u8> &out, int bs[2]) {
    static const struct { u32 crc, p, n, base, a, l; } T[] = {{2216268436u, 0x316fd0, 3006, 0x304d64, 2934, 29}, {2433584805u, 0x31747f, 3006, 0x304d64, 2934, 29}, {1832501054u, 0x316051, 3908}, {542711418u, 0x3123f5, 4225}, {3605052372u, 0x307f5e, 3771}};
    static const u32 A = 0x304000, L = 0x14000; static const char *cf = "ux0:data/epic/cache/som.bin"; static std::vector<u8> b;
    for (auto &t : T) if (t.crc == crc) for (int k = 0; k < 2; k++) {
        if (b.empty() && !k) { b.resize(L); FILE *f = fopen(cf, "rb"); if (!f || fread(b.data(), 1, L, f) != L) b.clear(); if (f) fclose(f); }
        if (k) { if (!apk_slice("lib/armeabi-v7a/libunity.so", A, L, b)) { b.clear(); break; } FILE *f = fopen(cf, "wb"); if (f) { fwrite(b.data(), 1, L, f); fclose(f); } }
        if (b.empty()) continue; const u8 *q = b.data() - A; out.assign(q + (t.base ? t.base : t.p), q + (t.base ? t.base : t.p) + t.n); if (t.base) memcpy(&out[t.a], q + t.p, t.l);
        if (crc32(out.data(), out.size()) == crc) { bs[0] = 256; bs[1] = 2048; return true; }
    }
    out.clear(); lg("[som] cabecalho %u em falta\n", crc); return false;
}
static VI *vinfo(u32 crc, int ch, int hz) {
    static std::map<u64, VI *> m; u64 k = (u64)crc << 32 | hz << 2 | ch; auto it = m.find(k); if (it != m.end()) return it->second; VI *&r = m[k]; r = nullptr; static std::map<u32, std::pair<std::vector<u8>, std::array<int, 2>>> sm; auto &s = sm[crc]; if (s.first.empty()) { int b[2]; if (!setup(crc, s.first, b)) return nullptr; s.second = {b[0], b[1]}; }
    VI *v = new VI; vorbis_info_init(&v->i); vorbis_comment_init(&v->c); u8 id[30] = {1, 'v', 'o', 'r', 'b', 'i', 's'}; id[11] = ch; memcpy(id + 12, &hz, 4); int l0 = 31 - __builtin_clz(s.second[0]), l1 = 31 - __builtin_clz(s.second[1]); id[28] = l0 | l1 << 4; id[29] = 1; static u8 cm[] = {3, 'v', 'o', 'r', 'b', 'i', 's', 1, 0, 0, 0, 'x', 0, 0, 0, 0, 1};
    ogg_packet p{}; p.packet = id; p.bytes = 30; p.b_o_s = 1; int e = vorbis_synthesis_headerin(&v->i, &v->c, &p); p = {}; p.packet = cm; p.bytes = sizeof cm; p.packetno = 1; e |= vorbis_synthesis_headerin(&v->i, &v->c, &p); p = {}; p.packet = s.first.data(); p.bytes = s.first.size(); p.packetno = 2; e |= vorbis_synthesis_headerin(&v->i, &v->c, &p); if (e) { lg("[som] cabecalho invalido %d\n", e); return nullptr; } return r = v;
}
struct Voice { ASrc *src; Snd *s; bool one, loop = false, paused = false, done = false, init = false; float gain = 1, vs = 1, pitch = 1; vorbis_dsp_state d; vorbis_block b; u32 pos = 0; std::vector<u8> buf; u32 bo = 0, bn = 0; std::vector<float> q[2]; double fp = 0; u32 out = 0; int ch; u32 seq = 0; int skip = 0; };
static std::vector<Voice *> vs; static u32 memtot; static std::vector<Snd *> cached;
static bool get(Voice *v, u32 o, void *d, u32 n) { Snd *s = v->s; if (o + n > s->size) return false; if (s->mem.size()) { memcpy(d, s->mem.data() + o, n); return true; } if (o < v->bo || o + n > v->bo + v->bn) { v->bo = o; v->bn = std::min<u32>(s->size - o, std::max<u32>(32768, n)); v->buf.resize(v->bn); if (!stream_read(s->f, s->path, s->off + o, v->buf.data(), v->bn)) { v->bn = 0; return false; } } memcpy(d, v->buf.data() + o - v->bo, n); return true; }
static inline float herm(const float *p, float t) { float c = (p[2] - p[0]) * .5f, a = 1.5f * (p[1] - p[2]) + .5f * (p[3] - p[0]), b = p[0] - 2.5f * p[1] + 2 * p[2] - .5f * p[3]; return ((a * t + b) * t + c) * t + p[1]; }
static void rewind(Voice *v) { v->pos = 0; v->out = 0; vorbis_synthesis_restart(&v->d); }
static bool more(Voice *v) {
    static u8 pk[65536]; for (int g = 0; g < 8; g++) { u16 n; if (!get(v, v->pos, &n, 2) || n == 0 || n == 0xffff || v->out >= v->s->ns || !get(v, v->pos + 2, pk, n)) { if (!v->loop || !v->pos) return false; rewind(v); continue; }
        v->pos += 2 + n; ogg_packet p{}; p.packet = pk; p.bytes = n; p.granulepos = -1; p.packetno = v->seq++; if (vorbis_synthesis(&v->b, &p) == 0) vorbis_synthesis_blockin(&v->d, &v->b); float **pc; int k; bool any = false; while ((k = vorbis_synthesis_pcmout(&v->d, &pc)) > 0) { int m = std::min<u32>(k, v->s->ns - v->out), a = 0; if (v->skip) { a = std::min(v->skip, m); v->skip -= a; } for (int c = 0; c < v->ch; c++) v->q[c].insert(v->q[c].end(), pc[c] + a, pc[c] + m); v->out += m; vorbis_synthesis_read(&v->d, k); if (m > a) any = true; if (m < k) break; } if (any) return true; if (v->skip) g = 0; }
    return true;
}
static int thr(SceSize, void *) {
    int port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN, 1024, 48000, SCE_AUDIO_OUT_MODE_STEREO); static i16 o[2][2048]; static float mx[2048]; int k = 0; if (port < 0) { lg("[som] porta %x\n", port); return 0; }
    for (;;) {
        memset(mx, 0, sizeof mx); static std::vector<Voice *> cp; { Lock l; cp = vs; } for (auto v : cp) { Lock l; if (std::find(vs.begin(), vs.end(), v) == vs.end()) continue; { if (v->done || v->paused) continue; double st = v->s->hz * (double)v->pitch / 48000; if (st <= 0) continue; bool end = false; u32 need = (u32)(v->fp + st * 1024) + 4; while (v->q[0].size() < need) if (!more(v)) { end = true; break; }
                float *a = v->q[0].data(), *b = v->ch > 1 ? v->q[1].data() : a; u32 n = v->q[0].size(); double f = v->fp; float g = v->gain; for (int i = 0; i < 1024; i++) { u32 j = (u32)f; if (j + 3 >= n) break; float t = f - j; mx[i * 2] += herm(a + j, t) * g; mx[i * 2 + 1] += herm(b + j, t) * g; f += st; }
                u32 j = std::min<u32>((u32)f, n); for (int c = 0; c < v->ch; c++) v->q[c].erase(v->q[c].begin(), v->q[c].begin() + j); v->fp = f - (u32)f; if (end && v->q[0].size() < 4) v->done = true; } }
        for (int i = 0; i < 2048; i++) { float x = mx[i] * 32767; o[k][i] = x > 32767 ? 32767 : x < -32768 ? -32768 : (i16)x; } 
#ifdef SOMTESTE
        extern std::vector<i16> grav; extern std::vector<u32> gt; if (grav.capacity() && grav.size() + 2048 <= grav.capacity()) { grav.insert(grav.end(), o[k], o[k] + 2048); gt.push_back((u32)now_us64()); }
#endif
        sceAudioOutOutput(port, o[k]); k ^= 1;
    }
}
static Snd *snd(AClip *c) {
    if (c->dec) return (Snd *)c->dec; if (!c->loaded) load(c); Snd *s = new Snd; c->dec = s; auto &r = c->n.m_Resource; s->f = c->f; s->path = r.m_Source; s->hz = c->n.m_Frequency; s->ch = c->n.m_Channels; u8 h[60]; if (r.m_Size < 68 || !stream_read(s->f, s->path, r.m_Offset, h, 60) || memcmp(h, "FSB5", 4)) { lg("[som] %s ilegivel (%s)\n", c->name.c_str(), r.m_Source.c_str()); return s; }
    u32 *w = (u32 *)h; u32 sh = w[3], nm = w[4]; if (w[6] != 15) { lg("[som] %s codec %u\n", c->name.c_str(), w[6]); return s; } std::vector<u8> b(sh); stream_read(s->f, s->path, r.m_Offset + 60, b.data(), sh); u64 q; memcpy(&q, b.data(), 8); s->ns = q >> 34; u32 p = 8; if (q & 1) while (p + 4 <= sh) { u32 x; memcpy(&x, &b[p], 4); if (x >> 25 == 11) memcpy(&s->crc, &b[p + 4], 4); p += 4 + ((x >> 1) & 0xffffff); if (!(x & 1)) break; }
    s->off = r.m_Offset + 60 + sh + nm; s->size = r.m_Size - 60 - sh - nm; s->ok = s->crc && s->ns; return s;
}
static void vfree(Voice *v) { if (v->init) { vorbis_block_clear(&v->b); vorbis_dsp_clear(&v->d); } delete v; }
static Voice *start(ASrc *a, AClip *c, bool one, float vol) {
    MED("som", c->name)
    if (!mtx) { mtx = sceKernelCreateMutex("som", 0, 0, nullptr); SceUID t = sceKernelCreateThread("som", thr, 0x50, 0x20000, 0, SCE_KERNEL_CPU_MASK_USER_1, nullptr); sceKernelStartThread(t, 0, nullptr); }
    Snd *s = snd(c); if (!s->ok) return nullptr; VI *vi = vinfo(s->crc, s->ch, s->hz); if (!vi) return nullptr; s->last = tim.frame;
    if (s->mem.empty() && s->size <= 200 * 1024) { while (memtot > 5 << 20) { Snd *w = nullptr; Lock l; for (auto x : cached) { bool u = false; for (auto v : vs) if (v->s == x) u = true; if (!u && x != s && (!w || x->last < w->last)) w = x; } if (!w) break; memtot -= w->mem.size(); std::vector<u8>().swap(w->mem); cached.erase(std::find(cached.begin(), cached.end(), w)); } std::vector<u8> m(s->size); if (stream_read(s->f, s->path, s->off, m.data(), m.size())) { Lock l; s->mem.swap(m); memtot += s->size; cached.push_back(s); } }
    Voice *v = new Voice; v->src = a; v->s = s; v->one = one; v->vs = vol; v->ch = std::min(s->ch, 2); v->loop = !one && a->n.Loop; v->gain = a->n.Mute ? 0 : a->n.m_Volume * vol; v->pitch = a->n.m_Pitch; if (vorbis_synthesis_init(&v->d, &vi->i)) { delete v; return nullptr; } vorbis_block_init(&v->d, &v->b); v->init = true;
    Voice *kill = nullptr; { Lock l; int n = 0; for (auto x : vs) if (!x->done) n++; if (n >= 20) { for (size_t i = 0; i < vs.size(); i++) if (vs[i]->one || !vs[i]->loop) { kill = vs[i]; vs.erase(vs.begin() + i); break; } } vs.push_back(v); } if (kill) vfree(kill); return v;
}
static void stop(ASrc *a, bool ones) { if (!mtx) return; std::vector<Voice *> k; { Lock l; for (size_t i = 0; i < vs.size();) if (vs[i]->src == a && (ones || !vs[i]->one)) { k.push_back(vs[i]); vs.erase(vs.begin() + i); } else i++; } for (auto v : k) vfree(v); }
static AClip *clip(ASrc *a) { Obj *o = a->n.m_Resource ? a->n.m_Resource : a->n.m_audioClip; if (!o || o->cls != 83) return nullptr; if (!o->loaded) load(o); return (AClip *)o; }
static Voice *mainv(ASrc *a) { for (auto v : vs) if (v->src == a && !v->one && !v->done) return v; return nullptr; }
static void play(ASrc *a) { AClip *c = clip(a); if (!c || !a->go->act || !a->n.m_Enabled) return; Voice *m; if (mtx) { Lock l; m = mainv(a); if (m && m->paused) { m->paused = false; return; } } stop(a, false); start(a, c, false, 1); }
void asrc_enable(ASrc *a) { if (a->n.m_PlayOnAwake) play(a); } void asrc_disable(ASrc *a) { stop(a, true); }
void audio_update() { if (!mtx) return; std::vector<Voice *> k; { Lock l; for (size_t i = 0; i < vs.size();) { Voice *v = vs[i]; if (v->done || v->src->dead) { k.push_back(v); vs.erase(vs.begin() + i); continue; } auto &n = v->src->n; v->gain = n.Mute ? 0 : n.m_Volume * v->vs; v->pitch = n.m_Pitch; if (!v->one) v->loop = n.Loop; i++; } } for (auto v : k) vfree(v); }
IC(float, AudioClip, get_length, AClip *c) { if (!c->loaded) load(c); return c->n.m_Length; } CONST0(AudioSettings, StartAudioOutput, 1) CONST0(AudioSettings, StopAudioOutput, 1)
IC(void, AudioSource, PlayHelper, ASrc *a, u64) { play(a); } IC(void, AudioSource, PlayOneShotHelper, ASrc *a, AClip *c, float v) { if (!c->loaded) load(c); start(a, c, true, v); } IC(void, AudioSource, Stop, ASrc *a, int o) { stop(a, o); } IC(void, AudioSource, Pause, ASrc *a) { if (!mtx) return; Lock l; if (Voice *v = mainv(a)) v->paused = true; }
IC(int, AudioSource, get_isPlaying, ASrc *a) { if (!mtx) return 0; Lock l; for (auto v : vs) if (v->src == a && !v->done && !v->paused) return 1; return 0; } IC(P, AudioSource, get_generatorObject, ASrc *a) { return mh(a->n.m_Resource ? a->n.m_Resource : a->n.m_audioClip); } IC(void, AudioSource, set_generatorObject, ASrc *a, Obj *c) { if (c != clip(a)) stop(a, false); a->n.m_Resource = a->n.m_audioClip = c; }
IC(void, AudioSource, SetPitch, ASrc *a, float v) { a->n.m_Pitch = v; } IC(void, AudioSource, set_volume, ASrc *a, float v) { a->n.m_Volume = v < 0 ? 0 : v > 1 ? 1 : v; } IC(float, AudioSource, get_volume, ASrc *a) { return a->n.m_Volume; } IC(void, AudioSource, set_mute, ASrc *a, int v) { a->n.Mute = v; } IC(int, AudioSource, get_mute, ASrc *a) { return a->n.Mute; } IC(void, AudioSource, set_loop, ASrc *a, int v) { a->n.Loop = v; } IC(void, AudioSource, set_priority, ASrc *a, int v) { a->n.Priority = v; } IC(void, AudioSource, set_spatialBlend, ASrc *, float) {}
IC(void, AudioSource, set_time, ASrc *a, float t) { if (!mtx) return; Lock l; if (Voice *v = mainv(a)) { rewind(v); v->q[0].clear(); v->q[1].clear(); v->fp = 0; v->skip = (int)(t * v->s->hz); } }

#ifdef SOMTESTE
std::vector<i16> grav; std::vector<u32> gt;
void som_teste() {
    SFile *f = any_file("resources.assets"); static const struct { int pid; const char *n; } T[] = {{3353, "character_blues_support_02"}, {3373, "SonicDash_Bossbattle_Zazz"}, {3377, "character_dreggman_support_01"}, {3486, "TitleTheme"}, {3524, "WorldMap"}, {3525, "MountPork"}, {3616, "Battle_05"}};
    ASrc *a = mknew<ASrc>(82); for (auto &t : T) { AClip *c = (AClip *)obj_of(f, f->find(t.pid)); load(c); Snd *s = snd(c); lg("[teste] %s crc %u hz %d ch %d amostras %u\n", t.n, s->crc, s->hz, s->ch, s->ns); VI *vi = s->ok ? vinfo(s->crc, s->ch, s->hz) : nullptr; if (!vi) continue; Voice v; v.src = a; v.s = s; v.one = true; v.ch = s->ch; vorbis_synthesis_init(&v.d, &vi->i); vorbis_block_init(&v.d, &v.b); u64 t0 = now_us64(); u32 lim = s->hz * 8; while (v.out < lim && more(&v)); u64 t1 = now_us64(); std::vector<i16> o; for (size_t i = 0; i < v.q[0].size(); i++) for (int k = 0; k < v.ch; k++) { float x = v.q[k][i] * 32767; o.push_back(x > 32767 ? 32767 : x < -32768 ? -32768 : (i16)x); } FILE *w = fopen((std::string("ux0:data/epic/som_") + t.n + ".raw").c_str(), "wb"); fwrite(o.data(), 2, o.size(), w); fclose(w); lg("[teste] %d amostras em %d ms\n", (int)v.q[0].size(), (int)((t1 - t0) / 1000)); }
    grav.reserve(48000 * 2 * 8); gt.reserve(1000); a->n.m_Volume = 1; a->n.m_Pitch = 1; AClip *c = (AClip *)obj_of(f, f->find(3486)); start(a, c, false, 1); sceKernelDelayThread(9000000); FILE *w = fopen("ux0:data/epic/som_mistura.raw", "wb"); fwrite(grav.data(), 2, grav.size(), w); fclose(w); u32 mx = 0, at = 0; for (size_t i = 1; i < gt.size(); i++) { u32 d = gt[i] - gt[i - 1]; if (d > mx) mx = d; if (d > 30000) at++; } lg("[teste] mistura %d blocos, maior intervalo %u us, atrasos %u\nFIM\n", (int)gt.size(), mx, at); sceKernelExitProcess(0);
}
#endif
