#include "engine.h"
std::unordered_map<i32, Obj *> byid; std::vector<GO *> roots[256]; SceneI scenes[256]; int nscenes = 0, cur_scene = 0; std::vector<std::string> scene_names;
std::vector<Rend *> rends; std::vector<Cam *> cams; std::vector<Anim *> anims; std::vector<Animator_ *> animators; std::vector<PSys *> psys; std::vector<Coll *> colls;
M34 mul(const M34 &a, const M34 &b) { M34 r; const float *x = a.m, *y = b.m; for (int i = 0; i < 3; i++, x += 4) for (int j = 0; j < 4; j++) r.m[i * 4 + j] = x[0] * y[j] + x[1] * y[4 + j] + x[2] * y[8 + j] + (j == 3 ? x[3] : 0); return r; }
V3 xf(const M34 &a, V3 v) { const float *m = a.m; return {m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3], m[4] * v.x + m[5] * v.y + m[6] * v.z + m[7], m[8] * v.x + m[9] * v.y + m[10] * v.z + m[11]}; }
V3 xfd(const M34 &a, V3 v) { const float *m = a.m; return {m[0] * v.x + m[1] * v.y + m[2] * v.z, m[4] * v.x + m[5] * v.y + m[6] * v.z, m[8] * v.x + m[9] * v.y + m[10] * v.z}; }
M34 inv(const M34 &a) {
    const float *m = a.m; float c0 = m[5] * m[10] - m[6] * m[9], c1 = m[6] * m[8] - m[4] * m[10], c2 = m[4] * m[9] - m[5] * m[8], d = m[0] * c0 + m[1] * c1 + m[2] * c2; M34 r; d = d ? 1 / d : 0; float *o = r.m;
    o[0] = c0 * d; o[1] = (m[2] * m[9] - m[1] * m[10]) * d; o[2] = (m[1] * m[6] - m[2] * m[5]) * d; o[4] = c1 * d; o[5] = (m[0] * m[10] - m[2] * m[8]) * d; o[6] = (m[2] * m[4] - m[0] * m[6]) * d;
    o[8] = c2 * d; o[9] = (m[1] * m[8] - m[0] * m[9]) * d; o[10] = (m[0] * m[5] - m[1] * m[4]) * d; for (int i = 0; i < 3; i++) o[i * 4 + 3] = -(o[i * 4] * m[3] + o[i * 4 + 1] * m[7] + o[i * 4 + 2] * m[11]); return r;
}
M34 trs(V3 p, Q4 q, V3 s) {
    float x = q.x, y = q.y, z = q.z, w = q.w; return {{(1 - 2 * (y * y + z * z)) * s.x, 2 * (x * y - z * w) * s.y, 2 * (x * z + y * w) * s.z, p.x, 2 * (x * y + z * w) * s.x, (1 - 2 * (x * x + z * z)) * s.y, 2 * (y * z - x * w) * s.z, p.y, 2 * (x * z - y * w) * s.x, 2 * (y * z + x * w) * s.y, (1 - 2 * (x * x + y * y)) * s.z, p.z}};
}
Q4 qmul(Q4 a, Q4 b) { return {a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z, a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z}; }
V3 qrot(Q4 q, V3 v) { V3 u{q.x, q.y, q.z}, t = cross(u, v) * 2; return v + t * q.w + cross(u, t); }
Q4 qnorm(Q4 q) { float l = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w); if (l < 1e-12f) return {0, 0, 0, 1}; l = 1 / l; return {q.x * l, q.y * l, q.z * l, q.w * l}; }
Q4 qinv(Q4 q) { return {-q.x, -q.y, -q.z, q.w}; }
Q4 qslerp(Q4 a, Q4 b, float t) { float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; if (d < 0) { b = {-b.x, -b.y, -b.z, -b.w}; d = -d; } float u = 1 - t, v = t; if (d < .9995f) { float o = acosf(d), s = sinf(o); u = sinf(u * o) / s; v = sinf(t * o) / s; } return qnorm({a.x * u + b.x * v, a.y * u + b.y * v, a.z * u + b.z * v, a.w * u + b.w * v}); }
Q4 qeuler(V3 r) { float a = sinf(r.x / 2), A = cosf(r.x / 2), b = sinf(r.y / 2), B = cosf(r.y / 2), c = sinf(r.z / 2), C = cosf(r.z / 2); return qmul(qmul({0, b, 0, B}, {a, 0, 0, A}), {0, 0, c, C}); }
V3 euler(Q4 q) {
    M34 m = trs({0, 0, 0}, q, {1, 1, 1}); float s = -m.m[6];
    if (s > .99999f) return {(float)M_PI / 2, atan2f(m.m[1], m.m[0]), 0};
    if (s < -.99999f) return {-(float)M_PI / 2, atan2f(-m.m[1], m.m[0]), 0};
    return {asinf(s), atan2f(m.m[2], m.m[10]), atan2f(m.m[4], m.m[5])};
}
Q4 qmat(const M34 &a) {
    float c[9]; for (int j = 0; j < 3; j++) { float l = sqrtf(a.m[j] * a.m[j] + a.m[4 + j] * a.m[4 + j] + a.m[8 + j] * a.m[8 + j]); l = l > 0 ? 1 / l : 0; for (int i = 0; i < 3; i++) c[i * 3 + j] = a.m[i * 4 + j] * l; }
    float t = c[0] + c[4] + c[8]; Q4 q;
    if (t > 0) { float s = sqrtf(t + 1) * 2; q = {(c[7] - c[5]) / s, (c[2] - c[6]) / s, (c[3] - c[1]) / s, s / 4}; }
    else if (c[0] > c[4] && c[0] > c[8]) { float s = sqrtf(1 + c[0] - c[4] - c[8]) * 2; q = {s / 4, (c[1] + c[3]) / s, (c[2] + c[6]) / s, (c[7] - c[5]) / s}; }
    else if (c[4] > c[8]) { float s = sqrtf(1 + c[4] - c[0] - c[8]) * 2; q = {(c[1] + c[3]) / s, s / 4, (c[5] + c[7]) / s, (c[2] - c[6]) / s}; }
    else { float s = sqrtf(1 + c[8] - c[0] - c[4]) * 2; q = {(c[2] + c[6]) / s, (c[5] + c[7]) / s, s / 4, (c[3] - c[1]) / s}; }
    return qnorm(q);
}
const M34 &wm(Tr *t) { if (t->dirty) { M34 l = trs(t->p, t->q, t->s); t->w = t->par ? mul(wm(t->par), l) : l; t->dirty = false; } return t->w; }
void dirty(Tr *t) { t->changed = true; if (t->dirty) return; t->dirty = true; for (auto c : t->ch) dirty(c); }
Q4 wq(Tr *t) { Q4 q = t->q; for (t = t->par; t; t = t->par) q = qmul(t->q, q); return q; }

Obj *mkcls(int cls) {
    Obj *o;
    switch (cls) {
        case 1: o = new GO; break; case 4: case 224: o = new Tr; break; case 20: o = new Cam; break; case 21: o = new Mat; break; case 23: o = new MeshRend; break; case 28: case 84: o = new Tex; break; case 33: o = new MFilter; break; case 43: o = new Msh; break;
        case 48: o = new Shd; break; case 49: o = new TxtA; break; case 54: o = new RBody; break; case 64: case 65: case 135: o = new Coll; break; case 74: o = new Clip; break; case 81: o = new Listener; break; case 82: o = new ASrc; break; case 83: o = new AClip; break;
        case 91: case 221: o = new ACtl; break; case 95: o = new Animator_; break; case 96: o = new TrailRend; break; case 108: o = new LightC; break; case 111: o = new Anim; break; case 114: o = new Mono; break; case 115: o = new MScript; break; case 120: o = new LineRend; break;
        case 128: o = new Fnt; break; case 137: o = new SkinRend; break; case 142: o = new ABun; break; case 198: o = new PSys; break; case 199: o = new PRend; break; default: o = new Gen;
    }
    o->cls = cls; byid[o->id] = o; return o;
}
static SCls *sc_of(SFile *f, ObjInfo *i) { int s = f->types[i->type].script; if (s < 0 || s >= (int)f->scripts.size()) return nullptr; auto &r = f->scripts[s]; MScript *m = (MScript *)resolve(f, r.first, r.second); if (!m) return nullptr; load(m); return m->sc; }
Obj *obj_of(SFile *f, ObjInfo *i) {
    if (i->o) return i->o;
    Obj *o = mkcls(f->types[i->type].cls); o->f = f; o->pid = i->pid; i->o = o; if (o->cls == 114) { ((Mono *)o)->sc = sc_of(f, i); }
    return o;
}
Obj *resolve(SFile *f, int fid, i64 pid) {
    if (fid) { SFile *&x = f->extf[fid - 1]; if (!x) x = any_file(f->ext[fid - 1]); if (!x) { lg("externo em falta: %s\n", f->ext[fid - 1].c_str()); return nullptr; } f = x; }
    ObjInfo *i = f->find(pid); return i ? obj_of(f, i) : nullptr;
}
void load(Obj *o) {
    if (o->loaded) return; o->loaded = 1; if (!o->f) return;
    ObjInfo *i = o->f->find(o->pid); std::vector<u8> b; if (!i || !o->f->read(*i, b)) { lg("falhou ler %d de %s\n", (int)o->pid, o->f->name.c_str()); return; }
    Rd r{b.data(), b.data(), b.data() + b.size(), o->f, false}; o->read(r); if (r.bad) lg("mau objeto %d cls %d\n", (int)o->pid, o->cls);
    o->post();
}
void GO::read(Rd &r) { rd(r, n); name = n.m_Name; layer = n.m_Layer; tag = n.m_Tag; on = n.m_IsActive; for (auto &x : n.m_Component) if (x.component) { Comp *k = (Comp *)x.component; k->go = this; c.push_back(k); if (k->cls == 4 || k->cls == 224) tr = (Tr *)k; } n.m_Component.clear(); }
void GO::each(RefFn &f) { for (auto &x : c) { Obj *o = x; f(o); x = (Comp *)o; } Obj *t = tr; f(t); tr = (Tr *)t; }
void Tr::read(Rd &r) { N_Transform n; rd(r, n); go = (GO *)n.m_GameObject; p = n.m_LocalPosition; q = n.m_LocalRotation; s = n.m_LocalScale; par = (Tr *)n.m_Father; for (auto c : n.m_Children) if (c) ch.push_back((Tr *)c); if (asset) { for (auto c : ch) load(c); if (par) load(par); } }
void Tr::each(RefFn &f) { Comp::each(f); Obj *o = par; f(o); par = (Tr *)o; for (auto &c : ch) { o = c; f(o); c = (Tr *)o; } }
void Coll::read(Rd &r) {
    if (cls == 65) { N_BoxCollider n; rd(r, n); go = (GO *)n.m_GameObject; en = n.m_Enabled; trig = n.m_IsTrigger; sz = n.m_Size; c = n.m_Center; }
    else if (cls == 135) { N_SphereCollider n; rd(r, n); go = (GO *)n.m_GameObject; en = n.m_Enabled; trig = n.m_IsTrigger; rad = n.m_Radius; c = n.m_Center; }
    else { N_MeshCollider n; rd(r, n); go = (GO *)n.m_GameObject; en = n.m_Enabled; mesh = n.m_Mesh; }
}
void Mono::read(Rd &r) { go = nullptr; Obj *g, *s; rd(r, g); go = (GO *)g; u8 e; rd(r, e); r.al(); en = e; rd(r, s); rd(r, name); isSO = !go; if (!sc && s) { load(s); sc = ((MScript *)s)->sc; } raw.assign(r.b, r.e); rawo = r.p - r.b; }

template<class T> static void ladd(std::vector<T *> &v, Comp *c) { if (c->li < 0) { c->li = v.size(); v.push_back((T *)c); } }
template<class T> static void ldel(std::vector<T *> &v, Comp *c) { if (c->li >= 0) { v[c->li] = v.back(); v[c->li]->li = c->li; v.pop_back(); c->li = -1; } }
void anim_enable(Anim *a), anim_disable(Anim *a), psys_enable(PSys *p), psys_disable(PSys *p), asrc_enable(ASrc *a), asrc_disable(ASrc *a), animator_enable(Animator_ *a), animator_disable(Animator_ *a);
static void ncomp(Comp *c, bool on) {
    if (!c->loaded) load(c);
    switch (c->cls) {
        case 23: case 137: case 199: case 96: case 120: on ? ladd(rends, c) : ldel(rends, c); break;
        case 20: on ? ladd(cams, c) : ldel(cams, c); break;
        case 64: case 65: case 135: on ? ladd(colls, c) : ldel(colls, c); break;
        case 111: if (on) { ladd(anims, c); anim_enable((Anim *)c); } else { ldel(anims, c); anim_disable((Anim *)c); } break;
        case 95: if (on) { ladd(animators, c); animator_enable((Animator_ *)c); } else { ldel(animators, c); animator_disable((Animator_ *)c); } break;
        case 198: if (on) { ladd(psys, c); psys_enable((PSys *)c); } else { ldel(psys, c); psys_disable((PSys *)c); } break;
        case 82: on ? asrc_enable((ASrc *)c) : asrc_disable((ASrc *)c); break;
    }
}
struct Phase { std::vector<Mono *> v, add; bool dirt = false; };
static Phase ph[3]; static std::vector<Mono *> starts;
static void reg(Mono *m, bool on) { static const int w[3] = {M_Update, M_LateUpdate, M_FixedUpdate}; for (int i = 0; i < 3; i++) if (m->sc->m[w[i]]) { if (on) ph[i].add.push_back(m); else { for (auto &x : ph[i].v) if (x == m) x = nullptr; for (auto &x : ph[i].add) if (x == m) x = nullptr; ph[i].dirt = true; } } }
static void m_enable(Mono *m) { if (m->ena || m->dead || !m->sc) return; m->ena = true; reg(m, true); if (!m->started) starts.push_back(m); call(m, M_OnEnable); }
static void m_disable(Mono *m) { if (!m->ena) return; m->ena = false; reg(m, false); call(m, M_OnDisable); }
static void m_awake(Mono *m) { if (m->awk || m->dead || !m->sc) return; m->awk = true; mobj(m); drain(); call(m, M_Awake); }
void run_phase(int i) {
    static const int w[3] = {M_Update, M_LateUpdate, M_FixedUpdate}; Phase &p = ph[i];
    if (p.add.size()) { p.v.insert(p.v.end(), p.add.begin(), p.add.end()); p.add.clear(); p.dirt = true; std::stable_sort(p.v.begin(), p.v.end(), [](Mono *a, Mono *b) { return (a ? a->sc->order : 0) < (b ? b->sc->order : 0); }); }
    if (p.dirt) { p.v.erase(std::remove(p.v.begin(), p.v.end(), nullptr), p.v.end()); p.dirt = false; }
    for (size_t k = 0; k < p.v.size(); k++) { Mono *m = p.v[k]; if (m && m->ena && (i == 2 || m->started || !m->sc->m[M_Start])) call(m, w[i]); }
}
void co_start_enum(Mono *m, void *en);
void run_starts() {
    for (int g = 0; g < 8 && starts.size(); g++) { std::vector<Mono *> s; s.swap(starts); std::stable_sort(s.begin(), s.end(), [](Mono *a, Mono *b) { return a->sc->order < b->sc->order; }); for (auto m : s) if (!m->dead && !m->started) { if (!m->ena) continue; m->started = true; if (m->sc->m[M_Start]) { void *r = invoke(m->sc->m[M_Start], m->obj()); if (r && !m->dead) co_start_enum(m, r); } } }
}
void activate(std::vector<GO *> &g, bool byorder) {
    std::vector<Mono *> ms; for (auto o : g) for (size_t i = 0; i < o->c.size(); i++) { Comp *c = o->c[i]; if (c->cls != 114) ncomp(c, true); else { load(c); ms.push_back((Mono *)c); } }
    if (byorder) std::stable_sort(ms.begin(), ms.end(), [](Mono *a, Mono *b) { int x = a->sc ? a->sc->order : 0, y = b->sc ? b->sc->order : 0; return x != y ? x < y : a->pid < b->pid; });
    for (auto m : ms) { if (m->dead || !m->go->act) continue; m_awake(m); if (m->en && !m->dead && m->go->act) m_enable(m); }
}
static void upd(GO *g, bool pa, std::vector<GO *> &ch) { bool a = pa && g->on; if (a == g->act) return; g->act = a; ch.push_back(g); for (auto c : g->tr->ch) upd(c->go, a, ch); }
static void refresh(GO *g) {
    std::vector<GO *> ch; bool was = g->act; upd(g, g->tr->par ? g->tr->par->go->act : true, ch); if (ch.empty()) return;
    if (!was) activate(ch, false);
    else { for (auto o : ch) for (size_t i = 0; i < o->c.size(); i++) if (o->c[i]->cls == 114) m_disable((Mono *)o->c[i]); for (auto o : ch) { if (o->act) continue; for (auto c : o->c) if (c->cls != 114) ncomp(c, false); co_stop_go(o); } }
}
void set_active(GO *g, bool a) { load(g); if (g->on == a) return; g->on = a; if (!g->asset) refresh(g); }
void set_enabled(Mono *m, bool e) { if (m->en == e) return; m->en = e; if (m->go && m->go->act && m->awk) e ? m_enable(m) : m_disable(m); }
static void unroot(GO *g) { auto &v = roots[g->scene]; v.erase(std::remove(v.begin(), v.end(), g), v.end()); }
static void sscene(Tr *t, int s) { t->go->scene = s; for (auto c : t->ch) sscene(c, s); }
void set_parent(Tr *t, Tr *p, bool world) {
    if (t->par == p) return; for (Tr *x = p; x; x = x->par) if (x == t) return;
    M34 w; Q4 q; if (world) { w = wm(t); q = wq(t); }
    if (t->par) { auto &v = t->par->ch; v.erase(std::remove(v.begin(), v.end(), t), v.end()); } else unroot(t->go);
    t->par = p; if (p) { p->ch.push_back(t); if (p->go->scene != t->go->scene) sscene(t, p->go->scene); } else roots[t->go->scene].push_back(t->go);
    if (world) {
        if (p) { M34 l = mul(inv(wm(p)), w); t->p = {l.m[3], l.m[7], l.m[11]}; t->q = qnorm(qmul(qinv(wq(p)), q)); M34 r = mul(trs({0, 0, 0}, qinv(t->q), {1, 1, 1}), l); t->s = {r.m[0], r.m[5], r.m[10]}; }
        else { t->p = {w.m[3], w.m[7], w.m[11]}; t->q = q; M34 r = mul(trs({0, 0, 0}, qinv(q), {1, 1, 1}), w); t->s = {r.m[0], r.m[5], r.m[10]}; }
    }
    t->dirty = false; dirty(t); if (!t->go->asset) refresh(t->go);
}
GO *go_new(const std::string &name) { GO *g = mknew<GO>(1); g->name = name; g->scene = cur_scene; g->act = true; Tr *t = mknew<Tr>(4); t->go = g; g->tr = t; g->c.push_back(t); roots[g->scene].push_back(g); return g; }
Comp *add_comp(GO *g, int cls) { Comp *c = (Comp *)mkcls(cls); c->loaded = 1; c->asset = 0; c->go = g; g->c.push_back(c); if (g->act) ncomp(c, true); return c; }
Mono *add_script(GO *g, void *k) { Mono *m = mknew<Mono>(114); m->sc = scls(k); m->go = g; m->desr = true; g->c.push_back(m); mobj(m); if (g->act) { m_awake(m); if (!m->dead && m->en) m_enable(m); } return m; }
bool limpar_ja; struct Dl { Obj *o; double t; }; static std::vector<Dl> dls; static std::vector<std::pair<Obj *, int>> cem; static std::unordered_map<size_t, std::vector<void *>> livres;
#ifdef CENSO
#include <malloc.h>
#include <array>
extern size_t peso(Obj *); static std::map<int, std::array<u32, 3>> mrt;
void mortos() { for (auto &x : mrt) if (x.second[1] + x.second[2] > 60000) lg("[mortos] cls %d: %u, corpo %u KB, conteudo %u KB\n", x.first, x.second[0], x.second[1] >> 10, x.second[2] >> 10); mrt.clear(); }
#endif
static void kill(Obj *o) { if (o->dead) return; o->dead = 1;
#ifdef CENSO
    { auto &q = mrt[o->cls]; u32 c = malloc_usable_size(dynamic_cast<void *>(o)); q[0]++; q[1] += c; size_t p = peso(o); q[2] += p > c ? p - c : 0; }
#endif
    if (o->h) { void *m = i2_gchandle_get_target(o->h); if (m) *(void **)((u8 *)m + 8) = nullptr; i2_gchandle_free(o->h); o->h = nullptr; } o->onfree(); byid.erase(o->id); if (o->cls == 1 || dynamic_cast<Comp *>(o)) cem.push_back({o, tim.frame}); }
void *Obj::operator new(size_t n) { auto &v = livres[n]; if (v.empty()) return ::operator new(n); void *p = v.back(); v.pop_back(); return p; }
void Obj::operator delete(void *p, size_t n) { livres[n].push_back(p); }
template<class T> static void tira(std::vector<T *> &v) { v.erase(std::remove_if(v.begin(), v.end(), [](T *o) { return !o || o->fim; }), v.end()); }
void anim_limpa(); void anim_fim(Obj *o); void script_limpa(); void part_fim(PSys *s); void audio_update();
void cemiterio() {
    u64 t0 = now_us64(); size_t n = 0; while (n < cem.size() && cem[n].second + 120 < tim.frame) cem[n++].first->fim = 1; if (n < 1500) { for (size_t i = 0; i < n; i++) cem[i].first->fim = 0; return; }
    RefFn rm = [](Obj *&x) { if (foi(x)) x = nullptr; };
    for (auto &kv : byid) { Obj *o = kv.second; if (!o->loaded) continue; if (o->cls == 21) { Mat *m = (Mat *)o; if (foi(m->own)) m->own = nullptr; } else if (o->cls == 43) { Msh *m = (Msh *)o; if (foi(m->own)) m->own = nullptr; } else if (!o->asset) o->each(rm); }
    for (auto &r : roots) tira(r); tira(starts); for (auto &p : ph) { tira(p.v); tira(p.add); }
    dls.erase(std::remove_if(dls.begin(), dls.end(), [](Dl &d) { return d.o->fim; }), dls.end()); anim_limpa(); script_limpa(); audio_update();
    for (size_t i = 0; i < n; i++) { Obj *o = cem[i].first; if (o->cls != 1 && ((Comp *)o)->li >= 0) { lg("[limpeza] cls %d ainda na lista\n", o->cls); continue; } if (o->cls == 95 || o->cls == 111) anim_fim(o); else if (o->cls == 198) part_fim((PSys *)o); delete o; }
    cem.erase(cem.begin(), cem.begin() + n); lg("[limpeza] %d objetos em %d ms\n", (int)n, (int)((now_us64() - t0) / 1000));
}
static void collect(GO *g, std::vector<GO *> &v) { load(g); v.push_back(g); load(g->tr); for (auto c : g->tr->ch) { load(c); collect(c->go, v); } }
void destroy(Obj *o) {
    if (!alive(o)) return;
    if (o->cls == 1) {
        GO *g = (GO *)o; if (!g->loaded || g->asset) return; g->on = false; refresh(g); std::vector<GO *> v; collect(g, v);
        for (auto x : v) for (size_t i = 0; i < x->c.size(); i++) if (x->c[i]->cls == 114) { Mono *m = (Mono *)x->c[i]; co_stop(m); if (m->awk && !m->dead) call(m, M_OnDestroy); }
        if (g->tr->par) { auto &q = g->tr->par->ch; q.erase(std::remove(q.begin(), q.end(), g->tr), q.end()); } else unroot(g);
        for (auto x : v) { for (auto c : x->c) kill(c); kill(x); x->c.clear(); x->c.push_back(x->tr); }
    } else if (dynamic_cast<Comp *>(o) && ((Comp *)o)->go) {
        Comp *c = (Comp *)o; if (c->cls == 114) { Mono *m = (Mono *)c; m_disable(m); co_stop(m); if (m->awk) call(m, M_OnDestroy); } else if (c->go->act) ncomp(c, false);
        auto &q = c->go->c; q.erase(std::remove(q.begin(), q.end(), c), q.end()); kill(c);
    } else if (!o->asset) kill(o);
}
void destroy_later(Obj *o, float t) { if (alive(o)) dls.push_back({o, tim.t + t}); }
void frame_destroy() { for (size_t i = 0; i < dls.size(); i++) if (dls[i].t <= tim.t) { Obj *o = dls[i].o; dls[i].o = nullptr; destroy(o); } dls.erase(std::remove_if(dls.begin(), dls.end(), [](const Dl &d) { return !d.o; }), dls.end()); }
Obj *instantiate(Obj *o, Tr *parent, bool stay, const V3 *p, const Q4 *q) {
    load(o); MED("instanciar", o->name)
    load(o); Comp *cp = o->cls == 1 ? nullptr : dynamic_cast<Comp *>(o); if (o->cls == 114 && !cp->go) cp = nullptr;
    if (o->cls != 1 && !cp) {
        Obj *n = o->dup(); byid[n->id] = n; n->loaded = 1; if (o->cls == 114) { Mono *m = (Mono *)n; m->made = false; m->desr = true; mobj(o); drain(); mobj(m); clone_fields((Mono *)o, m, {}); m->awk = false; m_awake(m); if (!m->dead) call(m, M_OnEnable); } n->name += "(Clone)"; return n;
    }
    GO *src = cp ? cp->go : (GO *)o; std::vector<GO *> v; collect(src, v); std::unordered_map<Obj *, Obj *> mp; std::vector<Obj *> nw;
    for (auto g : v) { for (auto c : g->c) { load(c); if (c->cls == 114) mobj(c); } } drain();
    for (auto g : v) { mp[g] = g->dup(); nw.push_back(mp[g]); for (auto c : g->c) { mp[c] = c->dup(); nw.push_back(mp[c]); } }
    RefFn rm = [&](Obj *&x) { if (!x) return; auto i = mp.find(x); if (i != mp.end()) x = i->second; };
    for (auto n : nw) { byid[n->id] = n; n->each(rm); if (n->cls == 1) ((GO *)n)->act = false; else { Comp *c = (Comp *)n; c->li = -1; if (c->cls == 4) ((Tr *)c)->dirty = true; if (c->cls == 114) { Mono *m = (Mono *)c; m->made = m->awk = m->started = m->ena = false; m->desr = true; m->nco = 0; m->raw.clear(); } } }
#ifdef LIMITE
    u64 t1 = now_us64(); Med *m1 = new Med("  copiar", std::to_string(nw.size()));
#endif
    for (auto n : nw) if (n->cls == 114) mobj(n);
    for (auto &kv : mp) if (kv.first->cls == 114 && ((Mono *)kv.first)->sc) clone_fields((Mono *)kv.first, (Mono *)kv.second, mp);
#ifdef LIMITE
    delete m1; (void)t1;
#endif
    GO *r = (GO *)mp[src]; r->name += "(Clone)"; Tr *t = r->tr; t->par = nullptr; int sc = parent ? parent->go->scene : cur_scene; sscene(t, sc);
    if (p) { t->p = *p; if (q) t->q = *q; }
    if (parent) { if (p) { M34 iw = inv(wm(parent)); t->p = xf(iw, *p); if (q) t->q = qnorm(qmul(qinv(wq(parent)), *q)); } else if (stay) { M34 l = mul(inv(wm(parent)), trs(t->p, t->q, t->s)); t->p = {l.m[3], l.m[7], l.m[11]}; Q4 nq = qnorm(qmul(qinv(wq(parent)), t->q)); M34 rr = mul(trs({0, 0, 0}, qinv(nq), {1, 1, 1}), l); t->q = nq; t->s = {rr.m[0], rr.m[5], rr.m[10]}; } t->par = parent; parent->ch.push_back(t); }
    else roots[sc].push_back(r);
    refresh(r); return cp ? mp[cp] : (Obj *)r;
}
void scene_cb(int h, bool loaded, bool additive);
void unload_scene(int s) { auto v = roots[s]; for (auto g : v) destroy(g); roots[s].clear(); if (s) { scenes[s].used = false; scenes[s].loaded = false; nscenes--; } }
int fx_em;
int load_level(int idx, bool additive) {
    if (tim.frame > 60) fx_em = tim.frame + 60;
    SFile *f = game.file("level" + std::to_string(idx)); if (!f) { lg("nivel %d nao existe\n", idx); return -1; }
    u64 t0 = now_us64();
    if (!additive) for (int s = 1; s < 256; s++) if (scenes[s].used) unload_scene(s);
    int s = 1; while (scenes[s].used) s++;
    const std::string &p = scene_names[idx]; size_t a = p.rfind('/') + 1; scenes[s] = {p.substr(a, p.size() - a - 6), idx, true, false}; nscenes++; if (!additive || cur_scene == 0) cur_scene = s;
    std::vector<Obj *> all; std::vector<u8> b;
    for (auto &i : f->objs) { int c = f->types[i.type].cls; if (c == 104 || c == 157 || c == 196 || c == 150) continue; Obj *o = obj_of(f, &i); o->asset = 0; all.push_back(o); }
    for (auto &i : f->objs) if (i.o && !i.o->loaded) { Obj *o = i.o; o->loaded = 1; if (!f->read(i, b)) continue; Rd r{b.data(), b.data(), b.data() + b.size(), f, false}; o->read(r); o->post(); }
    std::vector<GO *> on; for (auto o : all) if (o->cls == 4) { Tr *t = (Tr *)o; t->go->scene = s; if (!t->par) roots[s].push_back(t->go); }
    for (auto o : all) if (o->cls == 114) mobj(o);
    drain(); for (auto &i : f->objs) i.o = nullptr;
    u64 t1 = now_us64();
    for (auto g : roots[s]) upd(g, true, on);
    scenes[s].loaded = true; activate(on, true); scene_cb(s, true, additive);
    lg("[cena] %s: %d objetos, leitura %d ms, arranque %d ms\n", scenes[s].name.c_str(), (int)all.size(), (int)((t1 - t0) / 1000), (int)((now_us64() - t1) / 1000)); return s;
}
int ncomp() { return byid.size(); }
