#include "engine.h"
#include <vita2d.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/display.h>
#include "sdl_gxm_shaders.h"
#include <psp2/kernel/threadmgr.h>
void etc2bc(const u8 *s, int w, int h, bool alpha, bool grey, u8 *dst, int y0, int y1);
struct GTex { SceGxmTexture t; u32 off, size; int last; };
struct Vx { float x, y, u, v; u32 c; };
static u8 *vram; static u32 vsize; static std::map<u32, u32> vfree; static std::vector<std::pair<Tex *, bool>> resident; static u32 vused;
static SceGxmContext *cx; static SceGxmShaderPatcher *pt; static SceGxmVertexProgram *vp; static SceGxmShaderPatcherId vid, fid, cfid; static const SceGxmProgramParameter *wvp;
static Vx *vb[3]; static u16 *ib[3]; static int cur, nv, ni; static const int MV = 150000, MI = 300000;
static Tex *white; static int nbatch, ntri, nload; Pico pico;
struct Cron { u32 &v; u64 t; Cron(u32 &x) : v(x), t(now_us64()) {} ~Cron() { v += now_us64() - t; } };
static u32 valloc(u32 n) { n = (n + 255) & ~255; for (auto i = vfree.begin(); i != vfree.end(); ++i) if (i->second >= n) { u32 o = i->first, s = i->second; vfree.erase(i); if (s > n) vfree[o + n] = s - n; vused += n; return o; } return ~0u; }
static void vrel(u32 o, u32 n) { n = (n + 255) & ~255; vused -= n; auto i = vfree.emplace(o, n).first; auto k = std::next(i); if (k != vfree.end() && o + n == k->first) { i->second += k->second; vfree.erase(k); } if (i != vfree.begin()) { auto p = std::prev(i); if (p->first + p->second == i->first) { p->second += i->second; vfree.erase(i); } } }
static std::unordered_map<Tex *, GTex *> greys;
static bool evict() { int b = -1, bl = tim.frame - 3; for (size_t i = 0; i < resident.size(); i++) { Tex *t = resident[i].first; GTex *g = resident[i].second ? greys[t] : t->g; if (g->last < bl) { bl = g->last; b = i; } } if (b < 0) return false; Tex *t = resident[b].first; GTex *&g = resident[b].second ? greys[t] : t->g; vrel(g->off, g->size); delete g; g = nullptr; resident.erase(resident.begin() + b); return true; }
static SceGxmTextureAddrMode am(int w) { return w == 1 ? SCE_GXM_TEXTURE_ADDR_CLAMP : w == 2 ? SCE_GXM_TEXTURE_ADDR_MIRROR : SCE_GXM_TEXTURE_ADDR_REPEAT; }
struct Conv { const u8 *s; int w, h; bool al, gr; u8 *d; volatile int y; int H; };
struct Pre { Tex *t; volatile int st = 0; N_Texture2D n; std::vector<u8> d; };
static SceUID t_sem = -1, t_mtx; static Conv *t_conv; static volatile int t_us; static std::vector<Pre *> t_fila; static std::unordered_map<Tex *, Pre *> pres; static volatile u32 t_ram;
struct TLk { TLk() { sceKernelLockMutex(t_mtx, 1, nullptr); } ~TLk() { sceKernelUnlockMutex(t_mtx, 1); } };
static void conv_faz(Conv *c) { for (;;) { int y = __sync_fetch_and_add(&c->y, 8); if (y >= c->H) return; etc2bc(c->s, c->w, c->h, c->al, c->gr, c->d, y, std::min(y + 8, c->H)); } }
static void pre_faz(Pre *p) {
    Tex *t = p->t; ObjInfo *i = t->f->find(t->pid); std::vector<u8> b, r; const u8 *s = nullptr; auto &n = p->n;
    if (i && t->f->read(*i, b)) {
        Rd q{b.data(), b.data(), b.data() + b.size(), t->f, false}; rd(q, n); u32 px = n.m_Width * n.m_Height, in = n.m_TextureFormat == 34 ? px / 2 : px; std::vector<u8>().swap(b);
        if (!q.bad && px && (n.m_TextureFormat == 47 || n.m_TextureFormat == 34)) { if (n.m_StreamData.size) { r.resize(in); if (stream_read(t->f, n.m_StreamData.path, n.m_StreamData.offset, r.data(), in)) s = r.data(); } else if (n.image_data.size() >= in) s = n.image_data.data(); }
        if (s) { p->d.resize(in); etc2bc(s, n.m_Width, n.m_Height, n.m_TextureFormat == 47, false, p->d.data(), 0, n.m_Height / 4); __sync_fetch_and_add(&t_ram, in); } std::vector<u8>().swap(n.image_data);
    }
    __sync_synchronize(); p->st = s ? 2 : 3;
}
static int t_thr(SceSize, void *) {
    for (;;) {
        SceUInt us = 200000; sceKernelWaitSema(t_sem, 1, &us);
        for (;;) { Conv *c; Pre *p = nullptr; { TLk l; if ((c = t_conv)) t_us = t_us + 1; else if (t_fila.size() && t_ram < 4 << 20) { p = t_fila.front(); t_fila.erase(t_fila.begin()); p->st = 1; } }
            if (c) { conv_faz(c); TLk l; t_us = t_us - 1; if (t_conv == c) t_conv = nullptr; } else if (p) pre_faz(p); else break; }
    }
}
static void t_ini() { if (t_sem >= 0) return; t_mtx = sceKernelCreateMutex("tex", 0, 0, nullptr); t_sem = sceKernelCreateSema("tex", 0, 0, 1000, nullptr); for (int i = 1; i < 3; i++) { SceUID h = sceKernelCreateThread("tex", t_thr, 0x10000100 + 16, 0x10000, 0, i == 1 ? SCE_KERNEL_CPU_MASK_USER_1 : SCE_KERNEL_CPU_MASK_USER_2, nullptr); if (h >= 0) sceKernelStartThread(h, 0, nullptr); } }
static void converte(const u8 *s, int w, int h, bool al, bool gr, u8 *d) {
    if (w * h < 128 * 128) { etc2bc(s, w, h, al, gr, d, 0, h / 4); return; } t_ini(); Conv c{s, w, h, al, gr, d, 0, h / 4}; { TLk l; t_conv = &c; } sceKernelSignalSema(t_sem, 2); conv_faz(&c); { TLk l; t_conv = nullptr; }
    for (;;) { { TLk l; if (!t_us) return; } sceKernelDelayThread(30); }
}
void tex_pre(Tex *t) { if (!t || t->cls != 28 || t->dead || !t->f || !t->f->b || t->g || t->rt || t->used == -1 || pres.count(t)) return; t_ini(); Pre *p = new Pre; p->t = t; pres[t] = p; { TLk l; t_fila.push_back(p); } sceKernelSignalSema(t_sem, 1); }
static void acaba(GTex *g, Tex *t, bool grey, int r) {
    if (r < 0) lg("gxm textura %08x %dx%d\n", r, t->w, t->h);
    SceGxmTextureFilter fl = t->filt ? SCE_GXM_TEXTURE_FILTER_LINEAR : SCE_GXM_TEXTURE_FILTER_POINT; sceGxmTextureSetMinFilter(&g->t, fl); sceGxmTextureSetMagFilter(&g->t, fl); sceGxmTextureSetUAddrMode(&g->t, am(t->wu)); sceGxmTextureSetVAddrMode(&g->t, am(t->wv));
    if (t->f && !t->size) std::vector<u8>().swap(t->data);
    resident.push_back({t, grey}); nload++;
}
static int etc_ini(GTex *g, Tex *t, u8 *d) { return sceGxmTextureInitSwizzled(&g->t, d, t->fmt == 47 ? SCE_GXM_TEXTURE_FORMAT_UBC3_ABGR : SCE_GXM_TEXTURE_FORMAT_UBC1_ABGR, t->w, t->h, 0); }
static void pre_tira(std::unordered_map<Tex *, Pre *>::iterator i) { Pre *p = i->second; { TLk l; if (!p->st) t_fila.erase(std::find(t_fila.begin(), t_fila.end(), p)); } while (p->st == 1) sceKernelDelayThread(200); if (p->st == 2) __sync_fetch_and_sub(&t_ram, p->d.size()); pres.erase(i); delete p; sceKernelSignalSema(t_sem, 1); }
static GTex *pre_usa(Tex *t, bool folga) {
    auto i = pres.find(t); if (i == pres.end()) return nullptr; Pre *p = i->second; bool ja; { TLk l; ja = p->st; } if (ja) while (p->st == 1) sceKernelDelayThread(200);
    GTex *g = nullptr; if (p->st == 2) {
        Cron cr(pico.ut); auto &n = p->n; u32 sz = p->d.size(), o = folga && vused + sz + (8 << 20) > vsize ? ~0u : valloc(sz); if (o == ~0u && !folga) while ((o = valloc(sz)) == ~0u) if (!evict()) break;
        if (o != ~0u) {
            if (!t->loaded) { t->loaded = 1; t->name = n.m_Name; t->w = n.m_Width; t->h = n.m_Height; t->fmt = n.m_TextureFormat; t->filt = n.m_TextureSettings.m_FilterMode; t->wu = n.m_TextureSettings.m_WrapU; t->wv = n.m_TextureSettings.m_WrapV; t->off = n.m_StreamData.offset; t->size = n.m_StreamData.size; t->path = n.m_StreamData.path; }
            g = new GTex{}; g->off = o; g->size = sz; g->last = tim.frame; memcpy(vram + o, p->d.data(), sz); acaba(g, t, false, etc_ini(g, t, vram + o)); t->g = g;
        }
    }
    pre_tira(i); return g;
}
static void pre_bomba() { for (auto &x : pres) if (x.second->st >= 2) { pre_usa(x.first, true); return; } }
static const u16 fxp[] = {871, 984, 1000, 953, 750, 644, 978, 880, 838, 964, 927, 837, 797, 766, 1016, 726, 694, 962, 908, 872, 653, 954, 741, 878, 586, 764, 668, 907, 812, 863, 919, 763, 1011, 792, 1022, 924, 632, 868, 678, 807, 620, 934, 946, 856, 697, 618, 968, 857, 658, 1010, 850, 674, 948, 604, 585, 981, 756, 847, 825, 830, 1030, 705, 912, 651, 635, 937, 956, 893, 786, 661, 906, 867, 860, 915, 627, 987, 1038, 789, 728, 834, 885, 823, 610, 1019, 980, 829, 916, 921, 702, 848, 745, 917, 751, 641, 611, 704, 785, 719, 752, 791, 897, 617, 605, 846, 734, 737, 989, 904, 652, 794, 827, 930, 1039, 994, 895, 1036, 788, 993, 982, 633, 634, 744, 1008, 723, 918, 718, 824, 999, 832, 933, 615, 673, 909, 649, 714, 920, 746, 773, 601, 699, 995, 703, 889, 967, 616, 818, 710, 639, 671, 1031, 628, 1028, 819, 935, 866, 858, 1024, 974, 969, 902, 845, 864, 749, 648, 888, 688, 698, 970, 793, 884, 887, 690, 826, 701, 901, 657, 820, 1017, 659, 1020, 931, 706, 685, 646, 817, 769, 692, 958, 1040, 590, 828, 883, 645, 721, 622, 660, 780, 609, 905, 757, 736, 725};
void tex_fx() { SFile *f = any_file("resources.assets"); if (f) for (u16 p : fxp) if (ObjInfo *i = f->find(p)) if (f->types[i->type].cls == 28) tex_pre((Tex *)obj_of(f, i)); }
static GTex *upload(Tex *t, bool grey) {
    if (t->w <= 0 || t->h <= 0 || t->rt) return nullptr;
    Cron cr(pico.ut); pico.un++;
#ifdef LIMITE
    struct Tx { Tex *t; u64 a; ~Tx() { u64 d = now_us64() - a; if (d > 2000) lg("[tex] q%d %s %dx%d f%d %u us\n", tim.frame, t->name.c_str(), t->w, t->h, t->fmt, (unsigned)d); } } txm{t, now_us64()};
#endif
    u32 px = t->w * t->h, sz, in; bool etc = t->fmt == 47 || t->fmt == 34; int stride = (t->w + 7) & ~7;
    if (t->fmt == 47) sz = in = px; else if (t->fmt == 34) sz = in = px / 2; else if (t->fmt == 1) { sz = stride * t->h; in = px; } else { sz = stride * t->h * 4; in = px * (t->fmt == 3 ? 3 : 4); }
    if (!etc && t->fmt != 4 && t->fmt != 5 && t->fmt != 3 && t->fmt != 1) { static int n; if (n++ < 20) lg("formato de textura %d em %s\n", t->fmt, t->name.c_str()); return nullptr; }
    std::vector<u8> tmp; const u8 *s; if (t->data.size() >= in) s = t->data.data(); else if (!t->size) { if (!t->f || !t->data.empty()) return nullptr; int a = t->filt, b = t->wu, c = t->wv; std::string nm = t->name; t->loaded = 0; load(t); t->filt = a; t->wu = b; t->wv = c; t->name = nm; if (t->data.size() < in) return nullptr; s = t->data.data(); } else { tmp.resize(in); if (!stream_read(t->f, t->path, t->off, tmp.data(), in)) { lg("textura %s ilegivel\n", t->name.c_str()); return nullptr; } s = tmp.data(); }
    u32 o; while ((o = valloc(sz)) == ~0u) if (!evict()) { static int n; if (n++ < 10) lg("sem memoria de video para %s\n", t->name.c_str()); return nullptr; }
    GTex *g = new GTex{}; g->off = o; g->size = sz; u8 *d = vram + o; int r;
    if (etc) { converte(s, t->w, t->h, t->fmt == 47, grey, d); r = etc_ini(g, t, d); }
    else if (t->fmt == 1) { for (int y = 0; y < t->h; y++) memcpy(d + y * stride, s + y * t->w, t->w); r = sceGxmTextureInitLinear(&g->t, d, SCE_GXM_TEXTURE_FORMAT_U8_R111, t->w, t->h, 0); }
    else { for (int y = 0; y < t->h; y++) { u32 *q = (u32 *)(d + y * stride * 4); const u8 *p = s + y * t->w * (t->fmt == 3 ? 3 : 4); if (t->fmt == 4) memcpy(q, p, t->w * 4); else for (int x = 0; x < t->w; x++) { if (t->fmt == 3) { q[x] = p[0] | p[1] << 8 | p[2] << 16 | 0xff000000; p += 3; } else { q[x] = p[1] | p[2] << 8 | p[3] << 16 | (u32)p[0] << 24; p += 4; } } } r = sceGxmTextureInitLinear(&g->t, d, SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, t->w, t->h, 0); }
    acaba(g, t, grey, r); return g;
}
GTex *tex_get(Tex *t, bool grey) { if (!grey && !t->g && pres.size()) pre_usa(t, false); if (!t->loaded) load(t); GTex *&g = grey ? greys[t] : t->g; if (!g) { if (t->used == -1) return nullptr; g = upload(t, grey); if (!g) { t->used = -1; return nullptr; } } g->last = tim.frame; return g; }
void tex_drop(Tex *t) { if (pres.size()) { auto i = pres.find(t); if (i != pres.end()) pre_tira(i); } for (size_t i = 0; i < resident.size();) if (resident[i].first == t) { GTex *&g = resident[i].second ? greys[t] : t->g; vrel(g->off, g->size); delete g; g = nullptr; resident.erase(resident.begin() + i); } else i++; t->used = 0; }
void Tex::onfree() { tex_drop(this); std::vector<u8>().swap(data); }
void Msh::onfree() { std::vector<V3>().swap(v); std::vector<V2>().swap(uv); std::vector<V2>().swap(uv2); std::vector<u32>().swap(col); std::vector<u16>().swap(ix); std::vector<Sub>().swap(sub); std::vector<BW>().swap(bw); std::vector<M34>().swap(bind); std::vector<BS>().swap(bs); }
void Tex::read(Rd &r) {
    if (cls == 84) { N_RenderTexture n; rd(r, n); name = n.m_Name; w = n.m_Width; h = n.m_Height; rt = true; return; }
    N_Texture2D n; rd(r, n); name = n.m_Name; w = n.m_Width; h = n.m_Height; fmt = n.m_TextureFormat; filt = n.m_TextureSettings.m_FilterMode; wu = n.m_TextureSettings.m_WrapU; wv = n.m_TextureSettings.m_WrapV; off = n.m_StreamData.offset; size = n.m_StreamData.size; path = n.m_StreamData.path; if (!size) data.swap(n.image_data);
}
static float half(u16 h) { u32 s = (h & 0x8000) << 16, e = h >> 10 & 31, m = h & 1023; if (!e) return (s ? -1 : 1) * m * 5.9604645e-8f; u32 v = s | (e + 112) << 23 | m << 13; float f; memcpy(&f, &v, 4); return f; }
static float cv(const u8 *p, int f, int i) { switch (f) { case 0: { float v; memcpy(&v, p + i * 4, 4); return v; } case 1: { u16 v; memcpy(&v, p + i * 2, 2); return half(v); } case 2: return p[i] / 255.f; case 3: return std::max(-1.f, (i8)p[i] / 127.f); case 4: { u16 v; memcpy(&v, p + i * 2, 2); return v / 65535.f; } case 5: { i16 v; memcpy(&v, p + i * 2, 2); return std::max(-1.f, v / 32767.f); } case 6: return p[i]; case 7: return (i8)p[i]; case 8: { u16 v; memcpy(&v, p + i * 2, 2); return v; } case 9: { i16 v; memcpy(&v, p + i * 2, 2); return v; } default: { i32 v; memcpy(&v, p + i * 4, 4); return v; } } }
void Msh::read(Rd &r) {
    N_Mesh n; rd(r, n); name = n.m_Name; u32 c = n.m_VertexData.m_VertexCount; std::vector<u8> ext; const u8 *d = n.m_VertexData.m_DataSize.data(); u32 dn = n.m_VertexData.m_DataSize.size();
    if (n.m_StreamData.size) { ext.resize(n.m_StreamData.size); if (!stream_read(f, n.m_StreamData.path, n.m_StreamData.offset, ext.data(), ext.size())) lg("malha %s ilegivel\n", name.c_str()); d = ext.data(); dn = ext.size(); }
    static const u8 fs[12] = {4, 2, 1, 1, 2, 2, 1, 1, 2, 2, 4, 4}; u32 st[4] = {0}, so[4]; auto &ch = n.m_VertexData.m_Channels; for (auto &x : ch) if (x.dimension & 15) st[x.stream & 3] = std::max(st[x.stream & 3], (u32)x.offset + fs[x.format] * (x.dimension & 15)); u32 o = 0; for (int i = 0; i < 4; i++) { st[i] = (st[i] + 3) & ~3; so[i] = o; o = (o + st[i] * c + 15) & ~15; }
    if (n.m_CompressedMesh.m_Vertices.m_NumItems) lg("malha comprimida %s\n", name.c_str());
    auto at = [&](u32 k, u32 i) -> const u8 * { auto &x = ch[k]; u32 q = so[x.stream] + st[x.stream] * i + x.offset; return q + 16 <= dn + 16 ? d + q : d; };
    if (ch.size() > 0 && ch[0].dimension && dn) { v.resize(c); for (u32 i = 0; i < c; i++) { const u8 *p = at(0, i); if (ch[0].format == 0) memcpy(&v[i], p, 12); else v[i] = {cv(p, ch[0].format, 0), cv(p, ch[0].format, 1), cv(p, ch[0].format, 2)}; } }
    if (ch.size() > 3 && (ch[3].dimension & 15)) { col.resize(c); for (u32 i = 0; i < c; i++) { const u8 *p = at(3, i); if (ch[3].format == 2) memcpy(&col[i], p, 4); else { u32 q = 0; for (int k = 0; k < 4; k++) { float g = cv(p, ch[3].format, k); q |= (u32)(std::min(1.f, std::max(0.f, g)) * 255 + .5f) << (8 * k); } col[i] = q; } } }
    for (int t = 0; t < 2; t++) if (ch.size() > 4u + t && (ch[4 + t].dimension & 15)) { auto &z = t ? uv2 : uv; z.resize(c); for (u32 i = 0; i < c; i++) { const u8 *p = at(4 + t, i); z[i] = {cv(p, ch[4 + t].format, 0), cv(p, ch[4 + t].format, 1)}; } }
    if (ch.size() > 13 && (ch[13].dimension & 15)) { bw.resize(c); int nw = ch[12].dimension & 15, nb = ch[13].dimension & 15; for (u32 i = 0; i < c; i++) { BW b{}; const u8 *p = at(12, i), *q = at(13, i); for (int k = 0; k < 4; k++) { b.w[k] = k < nw ? cv(p, ch[12].format, k) : !nw && !k ? 1 : 0; b.b[k] = k < nb ? (int)cv(q, ch[13].format, k) : 0; } bw[i] = b; } }
    if (n.m_IndexFormat == 0) { ix.resize(n.m_IndexBuffer.size() / 2); memcpy(ix.data(), n.m_IndexBuffer.data(), ix.size() * 2); } else { ix.resize(n.m_IndexBuffer.size() / 4); u32 *q = (u32 *)n.m_IndexBuffer.data(); for (size_t i = 0; i < ix.size(); i++) ix[i] = q[i]; if (c > 65535) lg("malha grande %s\n", name.c_str()); }
    for (auto &s : n.m_SubMeshes) sub.push_back({s.firstByte / (n.m_IndexFormat ? 4 : 2), s.indexCount, s.baseVertex, (u32)s.topology, s.localAABB.m_Center, s.localAABB.m_Extent});
    for (auto &m : n.m_BindPose) { M34 q; memcpy(q.m, m.m, 48); bind.push_back(q); }
    auto &sh = n.m_Shapes; for (auto &c2 : sh.channels) { BS b; if (c2.frameCount > 0) { auto &s = sh.shapes[c2.frameIndex + c2.frameCount - 1]; for (u32 i = 0; i < s.vertexCount; i++) { b.i.push_back(sh.vertices[s.firstVertex + i].index); b.d.push_back(sh.vertices[s.firstVertex + i].vertex); } } bs.push_back(b); }
    bc = n.m_LocalAABB.m_Center; be = n.m_LocalAABB.m_Extent;
}
void Msh::bounds() { V3 a{0, 0, 0}, b{0, 0, 0}; if (v.size()) a = b = v[0]; for (auto &p : v) { a = {std::min(a.x, p.x), std::min(a.y, p.y), std::min(a.z, p.z)}; b = {std::max(b.x, p.x), std::max(b.y, p.y), std::max(b.z, p.z)}; } bc = (a + b) * .5f; be = (b - a) * .5f; }
enum { S_TEX, S_VC, S_MC, S_VCMC, S_TINT2, S_HUE, S_SAT, S_COLOR, S_SCROLL, S_CLIP, S_TEXT, S_OFF };
static int fv(S_SerializedShaderFloatValue &v) { return (int)v.val; }
void Shd::read(Rd &r) {
    rd(r, n); name = n.m_ParsedForm.m_Name; static const struct { const char *n; int k; } t[] = {{"Unlit/Transparent Colored", S_VC}, {"Unlit/Transparent Colored Shiny", S_VC}, {"Unlit/Transparent Color VertexColor", S_VCMC}, {"Unlit/Transparent Color", S_MC}, {"Unlit/Texture Colored", S_MC}, {"Custom/Unlit_Saturate_Transparent_Colored", S_SAT}, {"Unlit/Transparent Colorized", S_HUE}, {"Custom/Color", S_COLOR}, {"Legacy Shaders/Particles/Additive", S_TINT2}, {"Legacy Shaders/Particles/Alpha Blended", S_TINT2}, {"Chimera/Unlit_Texture_Transparent_Scroll", S_SCROLL}, {"Sprites/Default", S_VCMC}, {"Unlit/Transparent", S_TEX}, {"Unlit/Texture", S_TEX}, {"Unlit/Transparent Cutout", S_TEX}, {"Unlit/Transparent Color SM2", S_OFF}, {"Legacy Shaders/Transparent/Diffuse", S_MC}, {"Legacy Shaders/Diffuse", S_MC}, {"Standard", S_MC}, {"Mobile/Unlit (Supports Lightmap)", S_TEX}, {"GUI/Text Shader", S_VCMC}};
    kind = S_VC; for (auto &x : t) if (name == x.n) kind = x.k;
    if (name.find("SoftClip") != name.npos || name.find("AlphaClip") != name.npos || name.find("HardClip") != name.npos) kind = S_CLIP;
    auto &pf = n.m_ParsedForm; queue = 2000; if (pf.m_SubShaders.size()) { auto &s = pf.m_SubShaders[0]; if (s.m_Passes.size()) { auto &st = s.m_Passes[0].m_State; src = fv(st.rtBlend0.srcBlend); dst = fv(st.rtBlend0.destBlend); zw = fv(st.zWrite); zt = fv(st.zTest); cull = fv(st.culling); }
        for (auto &g : s.m_Tags.tags) if (g.first == "QUEUE") { std::string q = g.second; int a = 0; size_t p = q.find_first_of("+-"); if (p != q.npos) a = atoi(q.c_str() + p); q = q.substr(0, p); queue = (q == "Transparent" ? 3000 : q == "Background" ? 1000 : q == "AlphaTest" ? 2450 : q == "Overlay" ? 4000 : 2000) + a; } }
    if (name == "Unlit/Transparent Cutout") { src = 5; dst = 10; } if (name == "Standard") { src = 1; dst = 0; } n = N_Shader(); n.m_Name = name;
}
void Mat::read(Rd &r) {
    rd(r, n); name = n.m_Name; sh = n.m_Shader; queue = n.m_CustomRenderQueue; for (auto &x : n.m_ValidKeywords) kw += x + " ";
    for (auto &x : n.m_SavedProperties.m_Floats) fl[prop_id(x.first)] = x.second; for (auto &x : n.m_SavedProperties.m_Ints) fl[prop_id(x.first)] = x.second; for (auto &x : n.m_SavedProperties.m_Colors) co[prop_id(x.first)] = x.second; for (auto &x : n.m_SavedProperties.m_TexEnvs) tx[prop_id(x.first)] = {x.second.m_Texture, x.second.m_Scale, x.second.m_Offset}; n = N_Material();
}
static void *pal(void *, u32 n) { return malloc(n); } static void pfr(void *, void *p) { free(p); }
static std::map<int, SceGxmFragmentProgram *> fps;
static SceGxmFragmentProgram *fprog(int src, int dst) {
    int k = src << 8 | dst; auto i = fps.find(k); if (i != fps.end()) return i->second;
    static const u8 mp[11] = {SCE_GXM_BLEND_FACTOR_ZERO, SCE_GXM_BLEND_FACTOR_ONE, SCE_GXM_BLEND_FACTOR_DST_COLOR, SCE_GXM_BLEND_FACTOR_SRC_COLOR, SCE_GXM_BLEND_FACTOR_ONE_MINUS_DST_COLOR, SCE_GXM_BLEND_FACTOR_SRC_ALPHA, SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_COLOR, SCE_GXM_BLEND_FACTOR_DST_ALPHA, SCE_GXM_BLEND_FACTOR_ONE_MINUS_DST_ALPHA, SCE_GXM_BLEND_FACTOR_SRC_ALPHA_SATURATE, SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA};
    SceGxmBlendInfo b{}; b.colorMask = SCE_GXM_COLOR_MASK_ALL; b.colorFunc = b.alphaFunc = SCE_GXM_BLEND_FUNC_ADD; b.colorSrc = b.alphaSrc = mp[src > 10 ? 1 : src]; b.colorDst = b.alphaDst = mp[dst > 10 ? 0 : dst]; SceGxmFragmentProgram *f = nullptr;
    int r = sceGxmShaderPatcherCreateFragmentProgram(pt, fid, SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4, SCE_GXM_MULTISAMPLE_NONE, src == 1 && dst == 0 ? nullptr : &b, textureVertexProgramGxp, &f); if (r < 0) lg("programa %d %d: %08x\n", src, dst, r); return fps[k] = f;
}
static void *gmap(u32 n, int cd) { n = (n + 0x3ffff) & ~0x3ffff; SceUID u = sceKernelAllocMemBlock("epicg", cd ? SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW : SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, n, nullptr); void *p = nullptr; if (u < 0 || sceKernelGetMemBlockBase(u, &p) < 0) return nullptr; sceGxmMapMemory(p, n, SCE_GXM_MEMORY_ATTRIB_READ); return p; }
void gfx_init() {
    vita2d_init_advanced(1024 * 1024); vita2d_set_vblank_wait(1); cx = vita2d_get_context(); pt = vita2d_get_shader_patcher();
    SceKernelFreeMemorySizeInfo f; f.size = sizeof f; sceKernelGetFreeMemorySize(&f); vsize = (f.size_cdram - 0x80000) & ~0x3ffff; while (!(vram = (u8 *)gmap(vsize, 1)) && vsize > 0x1000000) vsize -= 0x400000; vfree[0] = vsize;
    for (int i = 0; i < 3; i++) { vb[i] = (Vx *)gmap(MV * sizeof(Vx), 0); ib[i] = (u16 *)gmap(MI * 2, 0); }
    int a = sceGxmShaderPatcherRegisterProgram(pt, textureVertexProgramGxp, &vid), b = sceGxmShaderPatcherRegisterProgram(pt, textureFragmentProgramGxp, &fid); wvp = sceGxmProgramFindParameterByName(textureVertexProgramGxp, "wvp");
    SceGxmVertexAttribute at[3]; static const char *const an[3] = {"aPosition", "aTexcoord", "aColor"}; for (int i = 0; i < 3; i++) at[i] = {0, (u16)(i * 8), (u8)(i == 2 ? SCE_GXM_ATTRIBUTE_FORMAT_U8N : SCE_GXM_ATTRIBUTE_FORMAT_F32), (u8)(i == 2 ? 4 : 2), (u16)sceGxmProgramParameterGetResourceIndex(sceGxmProgramFindParameterByName(textureVertexProgramGxp, an[i]))};
    SceGxmVertexStream s = {sizeof(Vx), SCE_GXM_INDEX_SOURCE_INDEX_16BIT}; int c = sceGxmShaderPatcherCreateVertexProgram(pt, vid, at, 3, &s, 1, &vp);
    white = mknew<Tex>(28); white->w = white->h = 8; white->fmt = 4; white->data.assign(256, 255); white->name = "branco"; lg("gxm %08x %08x %08x, %u MB para texturas, buffers %p %p\n", a, b, c, (unsigned)(vsize >> 20), vb[2], ib[2]);
}
static GTex *btex; static int bsrc, bdst, bcull, bfirst, bv0;
static void desenha(GTex *t, int s, int d, int c, const float *m, const Vx *v, const u16 *ix, int n) {
    sceGxmSetVertexProgram(cx, vp); sceGxmSetFragmentProgram(cx, fprog(s, d)); void *u; sceGxmReserveVertexDefaultUniformBuffer(cx, &u); sceGxmSetUniformDataF(u, wvp, 0, 16, m);
    sceGxmSetCullMode(cx, c == 0 ? SCE_GXM_CULL_NONE : c == 2 ? SCE_GXM_CULL_CCW : SCE_GXM_CULL_CW); sceGxmSetFragmentTexture(cx, 0, &t->t); sceGxmSetVertexStream(cx, 0, v); sceGxmDraw(cx, SCE_GXM_PRIMITIVE_TRIANGLES, SCE_GXM_INDEX_FORMAT_U16, ix, n); nbatch++; ntri += n / 3;
}
static void flush() {
    if (ni == bfirst || !btex) { bfirst = ni; return; }
    static const float id[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}; desenha(btex, bsrc, bdst, bcull, id, vb[cur] + bv0, ib[cur] + bfirst, ni - bfirst); bfirst = ni;
}
static bool state(GTex *g, int s, int d, int c, int n, int i) { if (nv + n > MV || ni + i > MI) return false; if (g != btex || s != bsrc || d != bdst || c != bcull || nv + n - bv0 > 65000) { flush(); btex = g; bsrc = s; bdst = d; bcull = c; bv0 = nv; } return true; }
static u32 pk(const Col &c) { auto f = [](float x) { return (u32)(x <= 0 ? 0 : x >= 1 ? 255 : x * 255 + .5f); }; return f(c.r) | f(c.g) << 8 | f(c.b) << 16 | f(c.a) << 24; }
static inline u32 mulc(u32 a, u32 b) { if (a == ~0u) return b; if (b == ~0u) return a; u32 r = 0; for (int i = 0; i < 32; i += 8) { u32 x = (a >> i & 255) * (b >> i & 255) + 127; r |= (x / 255) << i; } return r; }
Tr *trof(GO *g) { return g->tr; }
void cam_setup(Cam *c, CamS &s) {
    auto &n = c->n; Tr *t = c->go->tr; const M34 &w = wm(t); M34 r = trs({w.m[3], w.m[7], w.m[11]}, wq(t), {1, 1, 1}); s.v = inv(r); s.rc = {n.m_NormalizedViewPortRect.x, n.m_NormalizedViewPortRect.y, n.m_NormalizedViewPortRect.width, n.m_NormalizedViewPortRect.height};
    float asp = 960 * s.rc.w / (544 * s.rc.h); s.ortho = n.orthographic; float h = s.ortho ? n.orthographic_size : tanf(n.field_of_view * (float)M_PI / 360); s.sy = 1 / h; s.sx = 1 / (h * asp); s.near = n.near_clip_plane; s.far = n.far_clip_plane; s.ox = s.rc.x * 2 + s.rc.w - 1; s.oy = s.rc.y * 2 + s.rc.h - 1; s.sx *= s.rc.w; s.sy *= s.rc.h; if (s.ortho) s.ox += .1f / 480;
}
struct It { u64 k; float d; Rend *r; int sub; Mat *m; Shd *s; u32 f; };
static int p_col, p_tint, p_main, p_sat, p_scr, p_offx, p_offy; static std::vector<It> items; static std::vector<V3> sk;
static bool bnd(Rend *r, V3 &c, V3 &e) {
    Msh *m = nullptr; const M34 *w = &wm(r->go->tr); static const M34 id = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0}};
    if (r->cls == 23) { MFilter *f = nullptr; for (auto x : r->go->c) if (x->cls == 33) f = (MFilter *)x; if (!f || !f->mesh || f->mesh->dead) return false; m = in<Msh>(f->mesh); if (r->nsm) w = r->sbr ? &wm((Tr *)r->sbr) : &id; }
    else if (r->cls == 137) { SkinRend *s = (SkinRend *)r; if (!s->mesh) return false; m = in<Msh>(s->mesh); { Tr *t = s->root && !s->root->dead ? (Tr *)s->root : r->go->tr; c = xf(wm(t), s->box.m_Center); e = {1e6f, 1e6f, 1e6f}; return !m->v.empty(); } }
    if (!m || m->v.empty()) return false;
    V3 bc = m->bc, be = m->be; if (r->nsm) { V3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f}; for (int k = r->fsm; k < r->fsm + r->nsm && k < (int)m->sub.size(); k++) { auto &u = m->sub[k]; if (!u.n) continue; lo = {std::min(lo.x, u.c.x - u.e.x), std::min(lo.y, u.c.y - u.e.y), std::min(lo.z, u.c.z - u.e.z)}; hi = {std::max(hi.x, u.c.x + u.e.x), std::max(hi.y, u.c.y + u.e.y), std::max(hi.z, u.c.z + u.e.z)}; } if (lo.x > hi.x) return false; bc = {(lo.x + hi.x) / 2, (lo.y + hi.y) / 2, (lo.z + hi.z) / 2}; be = {hi.x - bc.x, hi.y - bc.y, hi.z - bc.z}; }
    c = xf(*w, bc); const float *q = w->m; e = {fabsf(q[0]) * be.x + fabsf(q[1]) * be.y + fabsf(q[2]) * be.z, fabsf(q[4]) * be.x + fabsf(q[5]) * be.y + fabsf(q[6]) * be.z, fabsf(q[8]) * be.x + fabsf(q[9]) * be.y + fabsf(q[10]) * be.z}; return true;
}
extern float cam_vh; bool part_bounds(Rend *r, V3 &c, V3 &e); void part_draw(Rend *r, const M34 &view, std::vector<V3> &v, std::vector<V2> &uv, std::vector<u32> &col, std::vector<u16> &ix);
static u32 hue(const Col &c) { float mx = std::max(c.r, std::max(c.g, c.b)); if (mx <= 0) return ~0u; return pk({c.r / mx, c.g / mx, c.b / mx, 1}); }
struct Fixa { int id = 0, ver, sub, last = -9; V2 sc, of; u32 mc; bool uvc; float z; Vx *v = nullptr; u16 *i; int n; }; static Fixa fixas[3]; static Msh *em_m; static int em_s;
static Fixa *fixa(const V3 *v, const V2 *uv, const u32 *col, int n, const u16 *ix, int ni_, u32 base, V2 sc, V2 of, u32 mc) {
    static int lid, lver; Fixa *l = nullptr; for (auto &f : fixas) { if (f.id == em_m->id && f.ver == em_m->ver && f.sub == em_s && f.mc == mc && f.uvc == !!col && !memcmp(&f.sc, &sc, 8) && !memcmp(&f.of, &of, 8)) { f.last = tim.frame; return &f; } if (f.last < tim.frame - 3) l = &f; }
    if (lid != em_m->id || lver != em_m->ver) { lid = em_m->id; lver = em_m->ver; return nullptr; } if (!l || n > 65000 || ni_ > 120000) return nullptr; for (int i = 1; i < n; i++) if (fabsf(v[i].z - v[0].z) > 1e-4f) return nullptr;
    if (!l->v) { u8 *p = (u8 *)gmap(65000 * sizeof(Vx) + 240000, 0); if (!p) return nullptr; l->v = (Vx *)p; l->i = (u16 *)(p + 65000 * sizeof(Vx)); }
    for (int i = 0; i < n; i++) l->v[i] = {v[i].x, v[i].y, uv ? uv[i].x * sc.x + of.x : 0, uv ? uv[i].y * sc.y + of.y : 0, col ? mulc(col[i], mc) : mc}; for (int i = 0; i < ni_; i++) l->i[i] = ix[i] - base;
    l->id = em_m->id; l->ver = em_m->ver; l->sub = em_s; l->sc = sc; l->of = of; l->mc = mc; l->uvc = !!col; l->z = v[0].z; l->n = ni_; l->last = tim.frame; return l;
}
struct Clipr { bool on; float x0, y0, x1, y1; };
static void emit(const CamS &cs, const M34 &mv, const V3 *v, const V2 *uv, const u32 *col, int n, const u16 *ix, int ni_, u32 base, Mat *m, Shd *s, bool neg) {
    int k = s ? s->kind : S_VC; Tex *t = nullptr; V2 sc{1, 1}, of{0, 0}; if (m) { auto i = m->tx.find(p_main); if (i != m->tx.end()) { t = (Tex *)i->second.t; sc = i->second.s; of = i->second.o; } } if (t && t->dead) t = nullptr;
    auto gc = [&](int p, Col d) { if (m) { auto i = m->co.find(p); if (i != m->co.end()) return i->second; } return d; }; u32 mc = ~0u; bool grey = false, uvc = col && (k == S_VC || k == S_VCMC || k == S_TINT2 || k == S_SCROLL || k == S_CLIP || k == S_TEXT); if (k == S_COLOR) t = white; if (!t) { if (k == S_TEX) return; t = white; }
    switch (k) { case S_MC: case S_VCMC: case S_COLOR: case S_SCROLL: mc = pk(gc(p_col, {1, 1, 1, 1})); break; case S_TINT2: { Col c = gc(p_tint, {.5f, .5f, .5f, .5f}); mc = pk({c.r * 2, c.g * 2, c.b * 2, c.a * 2}); break; } case S_HUE: mc = hue(gc(p_col, {1, 1, 1, 1})); grey = true; break; case S_SAT: { mc = pk(gc(p_col, {1, 1, 1, 1})) | 0xff000000; auto i = m->fl.find(p_sat); if (i != m->fl.end() && i->second < .5f) grey = true; break; } }
    int src = s ? s->src : 5, dst = s ? s->dst : 10; if (src == 1 && dst == 10 && !uvc) {} if ((mc >> 24) == 0 && (src == 5)) return;
    Clipr cl{false, 0, 0, 0, 0}; if (k == S_CLIP) { if (sc.x && sc.y) { cl = {true, (-1 - of.x) / sc.x, (-1 - of.y) / sc.y, (1 - of.x) / sc.x, (1 - of.y) / sc.y}; } sc = {1, 1}; of = {0, 0}; }
    if (k == S_OFF) { auto i = m->fl.find(p_offx), j = m->fl.find(p_offy); if (i != m->fl.end()) of.x += i->second * sc.x; if (j != m->fl.end()) of.y += j->second * sc.y; }
    if (k == S_SCROLL) { auto i = m->co.find(p_scr); if (i != m->co.end()) { of.x += fmodf(tim.t * i->second.r, 1); of.y += fmodf(tim.t * i->second.g, 1); } }
    GTex *g = tex_get(t, grey); if (!g) return; const float *q = mv.m;  int cu = s ? s->cull : 0; if (cu && neg) cu = 3 - cu;
    if (em_m && cs.ortho && !cl.on && ni_ > 3000) if (Fixa *f = fixa(v, uv, uvc ? col : nullptr, n, ix, ni_, base, sc, of, mc)) { flush(); btex = nullptr; const float mt[16] = {q[0] * cs.sx, q[4] * cs.sy, 0, 0, q[1] * cs.sx, q[5] * cs.sy, 0, 0, 0, 0, 0, 0, (q[2] * f->z + q[3]) * cs.sx + cs.ox, (q[6] * f->z + q[7]) * cs.sy + cs.oy, 0, 1}; desenha(g, src, dst, cu, mt, f->v, f->i, f->n); return; }
    if (!state(g, src, dst, cu, n + (cl.on ? ni_ * 2 : 0), ni_ * (cl.on ? 5 : 1))) return;
    int b0 = nv - bv0; Vx *o = vb[cur] + nv; float a00 = q[0] * cs.sx, a01 = q[1] * cs.sx, a02 = q[2] * cs.sx, a03 = q[3] * cs.sx + cs.ox, a10 = q[4] * cs.sy, a11 = q[5] * cs.sy, a12 = q[6] * cs.sy, a13 = q[7] * cs.sy + cs.oy;
    if (cs.ortho) for (int i = 0; i < n; i++) { V3 p = v[i]; Vx z; z.x = a00 * p.x + a01 * p.y + a02 * p.z + a03; z.y = a10 * p.x + a11 * p.y + a12 * p.z + a13; z.u = uv ? uv[i].x * sc.x + of.x : 0; z.v = uv ? uv[i].y * sc.y + of.y : 0; z.c = uvc ? mulc(col[i], mc) : mc; o[i] = z; }
    else for (int i = 0; i < n; i++) { V3 p = xf(mv, v[i]); float w = p.z < cs.near ? 1 / cs.near : 1 / p.z; o[i] = {p.x * cs.sx * w + cs.ox, p.y * cs.sy * w + cs.oy, uv ? uv[i].x * sc.x + of.x : 0, uv ? uv[i].y * sc.y + of.y : 0, uvc ? mulc(col[i], mc) : mc}; }
    nv += n; u16 *d = ib[cur] + ni;
#ifdef LIMITE
    if (!cl.on) for (int i = 0; i + 2 < ni_; i += 3) { Vx &A = o[ix[i] - base], &B = o[ix[i + 1] - base], &C = o[ix[i + 2] - base]; auto k = [](float x) { return x < -1 ? -1.f : x > 1 ? 1.f : x; }; float ax = k(A.x), ay = k(A.y), bx = k(B.x), by = k(B.y), cx_ = k(C.x), cy = k(C.y); pico.fill += fabsf((bx - ax) * (cy - ay) - (cx_ - ax) * (by - ay)) / 8; }
#endif
    if (!cl.on) { for (int i = 0; i < ni_; i++) d[i] = ix[i] - base + b0; ni += ni_; return; }
    for (int i = 0; i + 2 < ni_; i += 3) {
        int t3[3] = {ix[i] - (int)base, ix[i + 1] - (int)base, ix[i + 2] - (int)base}; int oc[3]; for (int j = 0; j < 3; j++) { V3 p = v[t3[j]]; oc[j] = (p.x < cl.x0) | (p.x > cl.x1) << 1 | (p.y < cl.y0) << 2 | (p.y > cl.y1) << 3; }
        if (oc[0] & oc[1] & oc[2]) continue; if (!(oc[0] | oc[1] | oc[2])) { for (int j = 0; j < 3; j++) ib[cur][ni++] = t3[j] + b0; continue; }
        struct PV { float x, y; float w[3]; } a[10], b[10]; int na = 3; for (int j = 0; j < 3; j++) { a[j] = {v[t3[j]].x, v[t3[j]].y, {0, 0, 0}}; a[j].w[j] = 1; }
        for (int e = 0; e < 4 && na; e++) { int nb = 0; auto ds = [&](PV &p) { return e == 0 ? p.x - cl.x0 : e == 1 ? cl.x1 - p.x : e == 2 ? p.y - cl.y0 : cl.y1 - p.y; }; for (int j = 0; j < na; j++) { PV &p = a[j], &r = a[(j + 1) % na]; float dp = ds(p), dr = ds(r); if (dp >= 0) b[nb++] = p; if ((dp >= 0) != (dr >= 0)) { float f = dp / (dp - dr); PV z; z.x = p.x + (r.x - p.x) * f; z.y = p.y + (r.y - p.y) * f; for (int c = 0; c < 3; c++) z.w[c] = p.w[c] + (r.w[c] - p.w[c]) * f; b[nb++] = z; } } na = nb; memcpy(a, b, sizeof(PV) * nb); }
        if (na < 3 || nv + na > MV) continue; int f0 = nv - bv0;
        for (int j = 0; j < na; j++) { Vx z{}; V3 p{0, 0, 0}; V2 u{0, 0}; for (int c = 0; c < 3; c++) { p = p + v[t3[c]] * a[j].w[c]; if (uv) { u.x += uv[t3[c]].x * a[j].w[c]; u.y += uv[t3[c]].y * a[j].w[c]; } } z.x = a00 * p.x + a01 * p.y + a02 * p.z + a03; z.y = a10 * p.x + a11 * p.y + a12 * p.z + a13; z.u = u.x; z.v = u.y; z.c = uvc ? mulc(col[t3[0]], mc) : mc; vb[cur][nv++] = z; }
        for (int j = 2; j < na; j++) { ib[cur][ni++] = f0; ib[cur][ni++] = f0 + j - 1; ib[cur][ni++] = f0 + j; }
    }
}
static void quad(const CamS &cs, u32 c, float x0, float y0, float x1, float y1) { GTex *g = tex_get(white, false); if (!g || !state(g, (c >> 24) == 255 ? 1 : 5, (c >> 24) == 255 ? 0 : 10, 0, 4, 6)) return; int b = nv - bv0; vb[cur][nv++] = {x0, y0, .5f, .5f, c}; vb[cur][nv++] = {x1, y0, .5f, .5f, c}; vb[cur][nv++] = {x1, y1, .5f, .5f, c}; vb[cur][nv++] = {x0, y1, .5f, .5f, c}; static const u8 q[6] = {0, 1, 2, 0, 2, 3}; for (int i = 0; i < 6; i++) ib[cur][ni++] = b + q[i]; }
static float det3(const M34 &w) { const float *q = w.m; return q[0] * (q[5] * q[10] - q[6] * q[9]) - q[1] * (q[4] * q[10] - q[6] * q[8]) + q[2] * (q[4] * q[9] - q[5] * q[8]); }
static void draw(const CamS &cs, It &i) {
    Rend *r = i.r; static const M34 id = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0}};
    if (r->cls == 199 || r->cls == 96 || r->cls == 120) { static std::vector<V3> v; static std::vector<V2> uv; static std::vector<u32> c; static std::vector<u16> ix; v.clear(); uv.clear(); c.clear(); ix.clear(); cam_vh = cs.ortho ? 2 / fabsf(cs.sy) : 0; part_draw(r, cs.v, v, uv, c, ix); if (ix.size()) emit(cs, id, v.data(), uv.data(), c.data(), v.size(), ix.data(), ix.size(), 0, i.m, i.s, false); return; }
    Msh *m; M34 mv; const V3 *v;
    if (r->cls == 23) { MFilter *f = nullptr; for (auto x : r->go->c) if (x->cls == 33) f = (MFilter *)x; m = in<Msh>(f->mesh); mv = mul(cs.v, r->nsm ? (r->sbr ? wm((Tr *)r->sbr) : id) : wm(r->go->tr)); v = m->v.data(); }
    else {
        SkinRend *s = (SkinRend *)r; m = in<Msh>(s->mesh); mv = id; sk.resize(m->v.size()); const V3 *src = m->v.data(); static std::vector<V3> bl; bool anyb = false; for (size_t k = 0; k < m->bs.size() && k < s->bw.size(); k++) if (s->bw[k] != 0) { if (!anyb) { bl = m->v; anyb = true; } for (size_t q = 0; q < m->bs[k].i.size(); q++) { V3 &z = bl[m->bs[k].i[q]]; z = z + m->bs[k].d[q] * (s->bw[k] / 100); } } if (anyb) src = bl.data();
        if (m->bw.empty() || s->bones.empty()) { M34 w = mul(cs.v, wm(r->go->tr)); for (size_t k = 0; k < sk.size(); k++) sk[k] = xf(w, src[k]); }
        else { static std::vector<M34> bm; bm.resize(s->bones.size()); for (size_t k = 0; k < bm.size(); k++) bm[k] = s->bones[k] && !s->bones[k]->dead ? mul(mul(cs.v, wm((Tr *)s->bones[k])), k < m->bind.size() ? m->bind[k] : id) : cs.v; int nb = bm.size(); for (size_t k = 0; k < sk.size(); k++) { auto &b = m->bw[k]; V3 o{0, 0, 0}; for (int j = 0; j < 4; j++) if (b.w[j] > 0 && b.b[j] < nb) o = o + xf(bm[b.b[j]], src[k]) * b.w[j]; sk[k] = o; } }
        v = sk.data();
    }
    if (i.sub >= (int)m->sub.size()) return; auto &s = m->sub[i.sub]; if (s.topo != 0 || !s.n || s.first + s.n > m->ix.size()) return; const u16 *ix = &m->ix[s.first]; u32 lo = 65535, hi = 0; static int ci, cver, cs_; static u32 clo, chi; if (s.n > 3000 && ci == m->id && cver == m->ver && cs_ == i.sub) { lo = clo; hi = chi; } else { for (u32 k = 0; k < s.n; k++) { if (ix[k] < lo) lo = ix[k]; if (ix[k] > hi) hi = ix[k]; } if (s.n > 3000) { ci = m->id; cver = m->ver; cs_ = i.sub; clo = lo; chi = hi; } } if (hi + s.base >= m->v.size()) return; u32 b = lo + s.base;
#ifdef LIMITE
    if (s.n > 2400) { static std::map<int, int> vis; if (!vis[m->id]++) { std::string n; for (Tr *t = r->go->tr; t && n.size() < 90; t = t->par) n = t->go->name + "/" + n; lg("[malha] q%d %s cls %d: %u tri, %u vert, %s, %s, %s dyn %d ossos %d\n", tim.frame, n.c_str(), r->cls, s.n / 3, hi - lo + 1, m->name.c_str(), i.m->name.c_str(), i.s ? i.s->name.c_str() : "-", !m->f, (int)m->bw.size()); } }
#endif
    em_m = r->cls == 23 ? m : nullptr; em_s = i.sub; emit(cs, mv, v + b, m->uv.size() ? &m->uv[b] : nullptr, m->col.size() ? &m->col[b] : nullptr, hi - lo + 1, ix, s.n, lo, i.m, i.s, det3(r->cls == 137 ? wm(r->go->tr) : mv) < 0); em_m = nullptr;
}
void render_frame() {
    static u64 acc; u64 t0 = now_us64(); if (!p_col) { p_col = prop_id("_Color"); p_tint = prop_id("_TintColor"); p_main = prop_id("_MainTex"); p_sat = prop_id("_Saturation"); p_scr = prop_id("_ScrollSpeed"); p_offx = prop_id("_OffsetX"); p_offy = prop_id("_OffsetY"); }
    cur = (cur + 1) % 3; nv = ni = bfirst = bv0 = 0; btex = nullptr; nbatch = ntri = nload = 0; { Cron c(pico.wt); vita2d_start_drawing(); } vita2d_set_clear_color(0xff000000); vita2d_clear_screen();
    sceGxmSetFrontDepthFunc(cx, SCE_GXM_DEPTH_FUNC_ALWAYS); sceGxmSetFrontDepthWriteEnable(cx, SCE_GXM_DEPTH_WRITE_DISABLED); sceGxmSetFrontStencilFunc(cx, SCE_GXM_STENCIL_FUNC_ALWAYS, SCE_GXM_STENCIL_OP_KEEP, SCE_GXM_STENCIL_OP_KEEP, SCE_GXM_STENCIL_OP_KEEP, 0, 0);
    static std::vector<Cam *> cs; cs.clear(); for (auto c : cams) if (c->n.m_Enabled && c->go->act && !c->n.m_TargetTexture) cs.push_back(c); std::stable_sort(cs.begin(), cs.end(), [](Cam *a, Cam *b) { return a->n.m_Depth < b->n.m_Depth; });
    for (auto c : cs) {
        CamS s; cam_setup(c, s); if (c->n.m_ClearFlags <= 2) { Col b = c->n.m_BackGroundColor; b.a = 1; quad(s, pk(b), s.ox - s.rc.w, s.oy - s.rc.h, s.ox + s.rc.w, s.oy + s.rc.h); } u32 mask = c->n.m_CullingMask.m_Bits; if (!mask) continue; items.clear();
        for (auto r : rends) {
            if (!r->en || !(mask >> r->go->layer & 1) || r->mats.empty()) continue; V3 p, e; if (r->cls == 199 || r->cls == 96 || r->cls == 120 ? !part_bounds(r, p, e) : !bnd(r, p, e)) continue; V3 v = xf(s.v, p); float ex, ey, ez; { const float *q = s.v.m; ex = fabsf(q[0]) * e.x + fabsf(q[1]) * e.y + fabsf(q[2]) * e.z; ey = fabsf(q[4]) * e.x + fabsf(q[5]) * e.y + fabsf(q[6]) * e.z; ez = fabsf(q[8]) * e.x + fabsf(q[9]) * e.y + fabsf(q[10]) * e.z; }
            if (v.z + ez < s.near || v.z - ez > s.far) continue; if (s.ortho) { float w = s.rc.w / s.sx, h = s.rc.h / s.sy; if (fabsf(v.x) - ex > w || fabsf(v.y) - ey > h) continue; }
            int ns = r->nsm ? r->nsm : 1 << 20, fs = r->nsm ? r->fsm : 0; for (int k = 0; k < (int)r->mats.size() && k < ns; k++) { Mat *m = in<Mat>(r->mats[k]); if (!m || m->dead || (!m->sh && r->cls == 199)) continue; Shd *sh = m->sh ? in<Shd>(m->sh) : nullptr; int q = m->queue >= 0 ? m->queue : sh ? sh->queue : 3000; items.push_back({(u64)(q > 2500) << 40 | (u64)(u32)(r->order + 32768) << 16 | (u32)q, v.z, r, fs + k, m, sh, r->mats[0] ? (u32)r->mats[0]->id : 0}); }
        }
        std::stable_sort(items.begin(), items.end(), [](const It &a, const It &b) { return a.k != b.k ? a.k < b.k : a.d != b.d ? a.d > b.d : a.r == b.r ? a.sub < b.sub : a.f != b.f ? a.f > b.f : a.r->id > b.r->id; }); 
#ifdef ORDEM
        if (tim.frame == ORDEM || tim.frame == ORDEM + 30 || tim.frame == ORDEM + 60) for (auto &i : items) { V3 p, e; bool b = i.r->cls == 199 || i.r->cls == 96 || i.r->cls == 120 ? part_bounds(i.r, p, e) : bnd(i.r, p, e); V3 q = wm(i.r->go->tr).m ? xf(wm(i.r->go->tr), {0, 0, 0}) : V3{0, 0, 0}; std::string n; for (Tr *t = i.r->go->tr; t && n.size() < 70; t = t->par) n = t->go->name + "/" + n; lg("[ord] cam %s cls %d q %d ord %d d %.3f c(%.2f %.2f %.2f) p(%.2f %.2f %.2f) %s | %s | %s | e(%.2f %.2f)\n", c->go->name.c_str(), i.r->cls, (int)(i.k & 0xffff), i.r->order, i.d, p.x, p.y, p.z, q.x, q.y, q.z, n.c_str(), i.m->name.c_str(), i.s ? i.s->name.c_str() : "-", e.x, e.y); (void)b; }
#endif
        for (auto &i : items) draw(s, i);
    }
    flush(); vita2d_end_drawing(); if (pres.size()) pre_bomba(); acc += now_us64() - t0; { Cron c(pico.wt); vita2d_swap_buffers(); } pico.tri = ntri; pico.lot = nbatch; if (tim.frame % 120 == 0) { lg("[gfx] %d lotes, %d tri, %d desenhos, %d camaras, %d KB texturas, cpu %d us\n", nbatch, ntri, (int)items.size(), (int)cs.size(), (int)(vused >> 10), (int)(acc / 120)); acc = 0; }
}
