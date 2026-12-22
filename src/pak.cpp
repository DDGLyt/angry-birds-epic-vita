#include "engine.h"
#include <zlib.h>
#include <stdio.h>
#ifdef __vita__
#include <psp2/io/fcntl.h>
#include <psp2/kernel/threadmgr.h>
static SceUID zf = -1, zl = -1;
static bool zopen(const char *p) { zf = sceIoOpen(p, SCE_O_RDONLY, 0); return zf >= 0; }
static u64 zsize() { return sceIoLseek(zf, 0, SCE_SEEK_END); }
static bool zread(u64 o, void *d, u32 n) { u32 g = 0; while (g < n) { int r = sceIoPread(zf, (u8 *)d + g, n - g > 0x80000 ? 0x80000 : n - g, o + g); if (r <= 0) return false; g += r; } return true; }
struct Lk { Lk() { if (zl < 0) zl = sceKernelCreateMutex("pak", 2, 0, 0); sceKernelLockMutex(zl, 1, 0); } ~Lk() { sceKernelUnlockMutex(zl, 1); } };
#else
static FILE *zf;
static bool zopen(const char *p) { zf = fopen(p, "rb"); return zf; }
static u64 zsize() { _fseeki64(zf, 0, SEEK_END); return _ftelli64(zf); }
static bool zread(u64 o, void *d, u32 n) { _fseeki64(zf, o, SEEK_SET); return fread(d, 1, n, zf) == n; }
struct Lk { Lk() {} ~Lk() {} };
#endif
Zip apk; Bundle game; std::vector<Bundle *> bundles;
static u16 g2(const u8 *p) { return p[0] | p[1] << 8; } static u32 g4(const u8 *p) { return g2(p) | (u32)g2(p + 2) << 16; }
static u32 b4(const u8 *p) { return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; } static u64 b8(const u8 *p) { return (u64)b4(p) << 32 | b4(p + 4); }
bool Zip::read(u64 o, void *d, u32 n) { return zread(o, d, n); }
bool Zip::open(const char *path) {
    if (!zopen(path)) return false;
    u64 sz = zsize(); u32 n = sz < 66000 ? sz : 66000; std::vector<u8> t(n); if (!zread(sz - n, t.data(), n)) return false;
    int i = n - 22; while (i >= 0 && g4(&t[i]) != 0x06054b50) i--;
    if (i < 0) return false;
    u32 cn = g2(&t[i + 10]), cs = g4(&t[i + 12]), co = g4(&t[i + 16]); std::vector<u8> c(cs); if (!zread(co, c.data(), cs)) return false;
    const u8 *p = c.data();
    for (u32 k = 0; k < cn; k++) { u32 nl = g2(p + 28), x = g2(p + 30), cm = g2(p + 32); e[std::string((char *)p + 46, nl)] = {g2(p + 10), g4(p + 20), g4(p + 24), g4(p + 42)}; p += 46 + nl + x + cm; }
    for (auto &kv : e) kv.second.off |= 1ull << 63;
    return true;
}
const ZEnt *Zip::find(const std::string &n) {
    auto i = e.find(n); if (i == e.end()) return nullptr;
    if (i->second.off >> 63) { u64 o = i->second.off & ~(1ull << 63); u8 h[30]; Lk l; if (!zread(o, h, 30)) return nullptr; i->second.off = o + 30 + g2(h + 26) + g2(h + 28); }
    return &i->second;
}
template<class W> static bool inflate_to(const ZEnt *z, W w) {
    z_stream s{}; if (inflateInit2(&s, -15) != Z_OK) return false;
    std::vector<u8> in(65536), out(131072); u32 got = 0; int r = Z_OK;
    while (r == Z_OK) {
        if (!s.avail_in && got < z->csz) { u32 k = std::min<u32>(65536, z->csz - got); { Lk l; if (!zread(z->off + got, in.data(), k)) break; } got += k; s.next_in = in.data(); s.avail_in = k; }
        s.next_out = out.data(); s.avail_out = 131072; r = inflate(&s, Z_NO_FLUSH); w(out.data(), 131072 - s.avail_out);
    }
    inflateEnd(&s); return r == Z_STREAM_END;
}
bool Zip::load(const std::string &n, std::vector<u8> &out) {
    const ZEnt *z = find(n); if (!z) return false;
    if (z->meth == 0) { out.resize(z->usz); Lk l; return zread(z->off, out.data(), z->usz); }
    out.clear(); out.reserve(z->usz); return inflate_to(z, [&](u8 *p, u32 k) { out.insert(out.end(), p, p + k); });
}
bool Zip::extract(const std::string &n, const char *dst, const std::function<void(u32)> &pr) {
    const ZEnt *z = find(n); if (!z) return false; FILE *f = fopen(dst, "wb"); if (!f) return false; bool ok = true;
    if (z->meth) ok = inflate_to(z, [&](u8 *p, u32 k) { if (fwrite(p, 1, k, f) != k) ok = false; if (pr) pr(k); }) && ok;
    else { std::vector<u8> b(1 << 18); for (u32 g = 0; g < z->usz && ok;) { u32 k = std::min<u32>(b.size(), z->usz - g); ok = zread(z->off + g, b.data(), k) && fwrite(b.data(), 1, k, f) == k; g += k; } }
    fclose(f); return ok;
}
int lz4dec(const u8 *s, int n, u8 *d, int cap) {
    const u8 *e = s + n; u8 *o = d, *oe = d + cap;
    while (s < e) {
        u32 t = *s++, l = t >> 4; if (l == 15) { u32 c; do { c = *s++; l += c; } while (c == 255); }
        if (o + l > oe || s + l > e) return -1;
        if (l <= 16 && o + 16 <= oe && s + 16 <= e) memcpy(o, s, 16); else memcpy(o, s, l);
        o += l; s += l; if (s >= e) break;
        u32 of = s[0] | s[1] << 8; s += 2; l = (t & 15) + 4; if (l == 19) { u32 c; do { c = *s++; l += c; } while (c == 255); }
        const u8 *m = o - of; if (m < d || !of || o + l > oe) return -1;
        if (of >= 16) { u8 *q = o + l; if (q + 16 <= oe) { do { memcpy(o, m, 16); o += 16; m += 16; } while (o < q); o = q; } else { while (l--) *o++ = *m++; } }
        else while (l--) *o++ = *m++;
    }
    return o - d;
}
struct ZipSrc : Src { bool read(u64 o, void *d, u32 n) override { Lk l; return zread(o, d, n); } };
static ZipSrc zs;
bool Bundle::open(Src *src, u64 bs) {
    s = src; base = bs; u8 h[128]; if (!s->read(base, h, 128)) return false;
    if (memcmp(h, "UnityFS", 8)) return false;
    const u8 *p = h + 12; p += strlen((char *)p) + 1; p += strlen((char *)p) + 1;
    u32 c = b4(p + 8), u = b4(p + 12), fl = b4(p + 16); u64 o = (p + 20 - h + 15) & ~15ull, total = b8(p);
    u64 io = fl & 0x80 ? total - c : o; std::vector<u8> cb(c), ub(u); if (!s->read(base + io, cb.data(), c)) return false;
    if (fl & 63) { if (((fl & 63) == 1 ? lzmadec(cb.data(), c, ub.data(), u) : lz4dec(cb.data(), c, ub.data(), u)) != (int)u) { lg("indice do bundle: compressao %u\n", fl & 63); return false; } } else ub = cb;
    if (!(fl & 0x80)) o += c;
    if (fl & 0x200) o = (o + 15) & ~15ull;
    p = ub.data() + 16; u32 n = b4(p); p += 4; u64 co = o, uo = 0; bl.resize(n);
    for (u32 i = 0; i < n; i++, p += 10) { bl[i] = {co, uo, b4(p + 4), b4(p), (u16)(p[8] << 8 | p[9])}; co += bl[i].c; uo += bl[i].u; }
    n = b4(p); p += 4; nodes.resize(n);
    for (u32 i = 0; i < n; i++) { nodes[i] = {std::string((char *)p + 20), b8(p), b8(p + 8), b4(p + 16)}; p += 20 + nodes[i].name.size() + 1; }
    static int ids; id = ids++; bundles.push_back(this); return true;
}
struct CB { Bundle *b = nullptr; u32 i = 0, use = 0; std::vector<u8> v; }; static CB cb[24]; static u32 tick;
bool Bundle::read(u64 off, void *d, u32 n) {
    static std::vector<u8> tmp;
    int lo = 0, hi = bl.size() - 1; while (lo < hi) { int m = (lo + hi + 1) / 2; if (bl[m].uo <= off) lo = m; else hi = m - 1; }
    while (n) {
        if (lo >= (int)bl.size()) return false;
        Blk &k = bl[lo]; u32 in = off - k.uo, t = std::min(n, k.u - in); if ((k.fl & 63) == 0) { if (!s->read(base + k.co + in, d, t)) return false; }
        else if ((k.fl & 63) == 1) {
            Lk l; if (big.empty()) big.resize(bl.size()); auto &g = big[lo];
            if (g.empty()) { std::vector<u8> t2(k.c); g.resize(k.u); if (!s->read(base + k.co, t2.data(), k.c) || lzmadec(t2.data(), k.c, g.data(), k.u) != (int)k.u) { lg("lzma estragado\n"); g.clear(); return false; } }
            memcpy(d, g.data() + in, t);
        } else {
            Lk l; CB *c = nullptr, *old = cb; for (auto &x : cb) { if (x.b == this && x.i == (u32)lo) { c = &x; break; } if (x.use < old->use) old = &x; }
            if (!c) { c = old; c->b = nullptr; tmp.resize(k.c); c->v.resize(k.u); if (!s->read(base + k.co, tmp.data(), k.c) || lz4dec(tmp.data(), k.c, c->v.data(), k.u) != (int)k.u) { lg("bloco %d estragado (%x)\n", lo, k.fl); return false; } c->b = this; c->i = lo; }
            c->use = ++tick; memcpy(d, c->v.data() + in, t);
        }
        d = (u8 *)d + t; off += t; n -= t; lo++;
    }
    return true;
}
Node *Bundle::node(const std::string &n) { for (auto &x : nodes) if (x.name == n) return &x; return nullptr; }
static SFile *parse(SFile *f, const std::vector<u8> &m, u64 dataoff) {
    f->data = dataoff; const u8 *b = m.data(), *p = b; p += strlen((char *)p) + 1; p += 4; bool tt = *p++; u32 n = g4(p); p += 4;
    f->types.resize(n);
    for (u32 i = 0; i < n; i++) {
        f->types[i] = {(i32)g4(p), (i16)g2(p + 5)}; p += 7; if (f->types[i].cls == 114) p += 16;
        p += 16;
        if (tt) { u32 nn = g4(p), sl = g4(p + 4); p += 8 + nn * 32 + sl; u32 dn = g4(p); p += 4 + dn * 4; }
    }
    n = g4(p); p += 4; f->objs.resize(n);
#define AL p = b + (((p - b) + 3 + 48 - 48) & ~3)
    for (u32 i = 0; i < n; i++) { AL; f->objs[i] = {(i64)(g4(p) | (u64)g4(p + 4) << 32), g4(p + 8) | (u64)g4(p + 12) << 32, g4(p + 16), (u16)g4(p + 20), nullptr}; p += 24; }
    n = g4(p); p += 4; f->scripts.resize(n); for (u32 i = 0; i < n; i++) { i32 a = g4(p); p += 4; AL; f->scripts[i] = {a, (i64)(g4(p) | (u64)g4(p + 4) << 32)}; p += 8; }
    n = g4(p); p += 4; f->ext.resize(n);
    for (u32 i = 0; i < n; i++) { p += strlen((char *)p) + 1 + 20; std::string s((char *)p); p += s.size() + 1; f->ext[i] = s; }
    f->extf.assign(n, nullptr); std::sort(f->objs.begin(), f->objs.end(), [](const ObjInfo &a, const ObjInfo &c) { return a.pid < c.pid; });
    return f;
}
SFile *Bundle::file(const std::string &n) {
    auto i = files.find(n); if (i != files.end()) return i->second;
    Node *k = node(n); if (!k) return nullptr;
    u8 h[48]; if (!read(k->off, h, 48)) return nullptr;
    u32 ms = b4(h + 20); u64 dof = b8(h + 32); std::vector<u8> m(ms + 16); if (!read(k->off + 48, m.data(), ms)) return nullptr;
    SFile *f = new SFile; f->name = n; f->b = this; f->base = k->off; parse(f, m, dof); return files[n] = f;
}
static MemSrc *defsrc; static SFile *deff;
SFile *any_file(const std::string &nm) {
    std::string n = nm; if (n.rfind("archive:/", 0) == 0) n = n.substr(n.rfind('/') + 1);
    std::string low = n; for (auto &c : low) c = tolower(c);
    if (low == "library/unity default resources") {
        if (!deff) {
            defsrc = new MemSrc; if (!apk.load("assets/bin/Data/Resources/unity default resources", defsrc->v)) return nullptr;
            defsrc->p = defsrc->v.data(); defsrc->n = defsrc->v.size(); const u8 *h = defsrc->p; std::vector<u8> m(h + 48, h + 48 + b4(h + 20)); m.resize(m.size() + 16);
            deff = new SFile; deff->name = n; deff->b = nullptr; deff->base = 0; parse(deff, m, b8(h + 32));
        }
        return deff;
    }
    if (low == "library/unity_builtin_extra" || low == "resources/unity_builtin_extra") n = "Resources/unity_builtin_extra";
    for (int i = bundles.size() - 1; i >= 0; i--) if (SFile *f = bundles[i]->file(n)) return f;
    return nullptr;
}
ObjInfo *SFile::find(i64 pid) { auto i = std::lower_bound(objs.begin(), objs.end(), pid, [](const ObjInfo &a, i64 v) { return a.pid < v; }); return i != objs.end() && i->pid == pid ? &*i : nullptr; }
bool SFile::read(const ObjInfo &o, std::vector<u8> &buf) { MED("objeto", name + " " + std::to_string(o.pid) + " " + std::to_string(o.size)) buf.resize(o.size); return b ? b->read(base + data + o.off, buf.data(), o.size) : defsrc->read(data + o.off, buf.data(), o.size); }
bool stream_read(SFile *from, const std::string &path, u64 off, void *d, u32 n) {
    MED("leitura", path + " " + std::to_string(n))
    std::string p = path; size_t k = p.rfind('/'); if (p.rfind("archive:/", 0) == 0) p = p.substr(k + 1);
    if (from && from->b) if (Node *x = from->b->node(p)) return from->b->read(x->off + off, d, n);
    for (auto b : bundles) if (Node *x = b->node(p)) return b->read(x->off + off, d, n);
    const ZEnt *z = apk.find("assets/bin/Data/" + p); if (z && z->meth == 0 && off + n <= z->usz) { Lk l; return zread(z->off + off, d, n); }
    lg("stream %s em falta\n", path.c_str()); return false;
}
bool pak_open(const char *path) {
    if (!apk.open(path)) { lg("APK em falta: %s\n", path); return false; }
    const ZEnt *z = apk.find("assets/bin/Data/data.unity3d"); return z && z->meth == 0 && game.open(&zs, z->off);
}
bool apk_bundle(Bundle *b, const std::string &n) { const ZEnt *z = apk.find(n); return z && z->meth == 0 && b->open(&zs, z->off); }
bool apk_slice(const std::string &n, u32 off, u32 len, std::vector<u8> &out) {
    const ZEnt *z = apk.find(n); if (!z || off + len > z->usz) return false; out.resize(len); if (!z->meth) { Lk l; return zread(z->off + off, out.data(), len); }
    z_stream s{}; if (inflateInit2(&s, -15) != Z_OK) return false; std::vector<u8> in(65536), tmp(65536); u32 ip = 0; u64 op = 0; int r = Z_OK;
    while (r == Z_OK && op < off + len) {
        if (!s.avail_in) { u32 k = std::min<u32>(65536, z->csz - ip); if (!k) break; { Lk l; if (!zread(z->off + ip, in.data(), k)) break; } ip += k; s.next_in = in.data(); s.avail_in = k; }
        s.next_out = tmp.data(); s.avail_out = 65536; r = inflate(&s, Z_NO_FLUSH); u32 g = 65536 - s.avail_out; u64 a = std::max<u64>(op, off), b = std::min<u64>(op + g, off + len); if (a < b) memcpy(out.data() + (a - off), tmp.data() + (a - op), b - a); op += g;
    }
    inflateEnd(&s); return op >= off + len;
}
