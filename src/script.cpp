#include "engine.h"
#include <malloc.h>
#define X(r, n, ...) extern "C" { r (*i2_##n)(__VA_ARGS__); }
IL2API(X)
#undef X
void il2_link() {
#define X(r, n, ...) if (!(i2_##n = (r (*)(__VA_ARGS__))so_sym(&il2, "il2cpp_" #n))) lg("falta il2cpp_" #n "\n");
    IL2API(X)
#undef X
}
std::string u16to8(const u16 *p, int n) { std::string s; s.reserve(n); for (int i = 0; i < n; i++) { u32 c = p[i]; if (c >= 0xd800 && c < 0xdc00 && i + 1 < n) c = 0x10000 + ((c - 0xd800) << 10) + (p[++i] - 0xdc00); if (c < 0x80) s += c; else if (c < 0x800) { s += 0xc0 | c >> 6; s += 0x80 | (c & 63); } else if (c < 0x10000) { s += 0xe0 | c >> 12; s += 0x80 | (c >> 6 & 63); s += 0x80 | (c & 63); } else { s += 0xf0 | c >> 18; s += 0x80 | (c >> 12 & 63); s += 0x80 | (c >> 6 & 63); s += 0x80 | (c & 63); } } return s; }
static int u8to16(const std::string &s, u16 *o) { int n = 0; const u8 *p = (const u8 *)s.data(), *e = p + s.size(); while (p < e) { u32 c = *p++; int k = c < 0x80 ? 0 : c < 0xe0 ? 1 : c < 0xf0 ? 2 : 3; if (k) c &= 0x3f >> k; while (k-- && p < e) c = c << 6 | (*p++ & 63); if (c < 0x10000) o[n++] = c; else { c -= 0x10000; o[n++] = 0xd800 + (c >> 10); o[n++] = 0xdc00 + (c & 1023); } } return n; }
void rets(Span *o, const std::string &s) { if (s.empty()) { o->p = (void *)1; o->n = 0; return; } u16 *b = (u16 *)malloc(s.size() * 2 + 2); o->n = u8to16(s, b); o->p = b; }
std::string s8(void *m) { return m ? u16to8(i2_string_chars(m), i2_string_length(m)) : std::string(); }
void *mstr(const std::string &s) { std::vector<u16> b(s.size() + 1); int n = u8to16(s, b.data()); return i2_string_new_utf16(b.data(), n); }
void log_exc(void *e, const char *w) { static int n; if (n++ > 400) return; char b[1500]; b[0] = 0; i2_format_exception(e, b, sizeof b); lg("EXCECAO em %s: %s\n", w, b); u32 *ad = nullptr; int na = 0; char *u1 = nullptr, *u2 = nullptr; i2_native_stack_trace(e, &ad, &na, &u1, &u2); if (na > 0) { std::string t; for (int i = 0; i < na && i < 24; i++) { snprintf(b, 16, " %x", (unsigned)ad[i]); t += b; } lg("[pilha]%s\n", t.c_str()); } }
#ifdef LIMITE
static void *rinv(void *m, void *self, void **a, void **e) { static int prof; static int nl; u64 t = now_us64(); prof++; void *r = i2_runtime_invoke(m, self, a, e); prof--; t = now_us64() - t; if (t > 6000 && nl < 900) { nl++; lg("[lento] %*s%s::%s %u ms q%d\n", prof, "", self ? i2_class_get_name(i2_object_get_class(self)) : "-", i2_method_get_name(m), (u32)(t / 1000), tim.frame); } return r; }
#else
#define rinv i2_runtime_invoke
#endif
void *invoke(void *m, void *self, void **a, bool *thr) { void *e = nullptr, *r = rinv(m, self, a, &e); if (thr) *thr = e; if (e) { std::string s = i2_class_get_name(i2_object_get_class(e)); log_exc(e, i2_method_get_name(m)); return nullptr; } return r; }

static std::unordered_map<std::string, void *> images;
void *img(const char *n) { if (images.empty()) { size_t c; void **a = i2_domain_get_assemblies(i2_domain_get(), &c); for (size_t i = 0; i < c; i++) { void *m = i2_assembly_get_image(a[i]); images[i2_image_get_name(m)] = m; } } std::string s = n; if (s.size() < 4 || s.compare(s.size() - 4, 4, ".dll")) s += ".dll"; auto i = images.find(s); return i == images.end() ? nullptr : i->second; }
void *cls_of(const char *im, const char *ns, const char *n) { void *m = img(im); return m ? i2_class_from_name(m, ns, n) : nullptr; }
void *mgd_class(int c) {
    static std::unordered_map<int, void *> m; auto i = m.find(c); if (i != m.end()) return i->second;
    static const struct { int c; const char *im, *n; } t[] = {{1, "UnityEngine.CoreModule", "GameObject"}, {4, "UnityEngine.CoreModule", "Transform"}, {20, "UnityEngine.CoreModule", "Camera"}, {21, "UnityEngine.CoreModule", "Material"}, {23, "UnityEngine.CoreModule", "MeshRenderer"}, {28, "UnityEngine.CoreModule", "Texture2D"}, {33, "UnityEngine.CoreModule", "MeshFilter"}, {43, "UnityEngine.CoreModule", "Mesh"}, {48, "UnityEngine.CoreModule", "Shader"}, {49, "UnityEngine.CoreModule", "TextAsset"}, {54, "UnityEngine.PhysicsModule", "Rigidbody"}, {64, "UnityEngine.PhysicsModule", "MeshCollider"}, {65, "UnityEngine.PhysicsModule", "BoxCollider"}, {135, "UnityEngine.PhysicsModule", "SphereCollider"}, {74, "UnityEngine.AnimationModule", "AnimationClip"}, {81, "UnityEngine.AudioModule", "AudioListener"}, {82, "UnityEngine.AudioModule", "AudioSource"}, {83, "UnityEngine.AudioModule", "AudioClip"}, {84, "UnityEngine.CoreModule", "RenderTexture"}, {91, "UnityEngine.AnimationModule", "RuntimeAnimatorController"}, {221, "UnityEngine.AnimationModule", "AnimatorOverrideController"}, {95, "UnityEngine.AnimationModule", "Animator"}, {96, "UnityEngine.CoreModule", "TrailRenderer"}, {108, "UnityEngine.CoreModule", "Light"}, {111, "UnityEngine.AnimationModule", "Animation"}, {120, "UnityEngine.CoreModule", "LineRenderer"}, {128, "UnityEngine.TextRenderingModule", "Font"}, {137, "UnityEngine.CoreModule", "SkinnedMeshRenderer"}, {142, "UnityEngine.AssetBundleModule", "AssetBundle"}, {198, "UnityEngine.ParticleSystemModule", "ParticleSystem"}, {199, "UnityEngine.ParticleSystemModule", "ParticleSystemRenderer"}, {115, "UnityEngine.CoreModule", "TextAsset"}, {90, "UnityEngine.AnimationModule", "Avatar"}, {212, "UnityEngine.CoreModule", "SpriteRenderer"}, {213, "UnityEngine.CoreModule", "Sprite"}, {134, "UnityEngine.PhysicsModule", "PhysicsMaterial"}};
    void *k = nullptr; for (auto &x : t) if (x.c == c) k = cls_of(x.im, "UnityEngine", x.n);
    if (!k) k = cls_of("UnityEngine.CoreModule", "UnityEngine", c == 1 ? "GameObject" : "Object"); return m[c] = k;
}
void *kl(Obj *o) { if (o->cls == 114) { Mono *m = (Mono *)o; return m->sc ? m->sc->k : nullptr; } return mgd_class(o->cls); }
static std::unordered_map<void *, std::vector<Mono *>> bycls;
static void limpa(std::vector<Mono *> &v) { v.erase(std::remove_if(v.begin(), v.end(), [](Mono *m) { return m->dead; }), v.end()); }
static void reg_mono(Mono *m) { auto &v = bycls[m->sc->k]; if (v.size() == v.capacity()) limpa(v); v.push_back(m); }
static bool deriva(void *c, void *k) { if (c == k) return true; static std::unordered_map<u64, bool> m; u64 key = (u64)(u32)c << 32 | (u32)k; auto i = m.find(key); if (i != m.end()) return i->second; return m[key] = i2_class_is_assignable_from(k, c); }
bool find_monos(void *k, std::vector<Obj *> &v) { static void *mb = cls_of("UnityEngine.CoreModule", "UnityEngine", "MonoBehaviour"); if (k == mb || !deriva(k, mb)) return false; for (auto &c : bycls) if (deriva(c.first, k)) { limpa(c.second); for (auto m : c.second) v.push_back(m); } return true; }
bool isa(Obj *o, void *k) { void *c = kl(o); if (!c) return false; if (c == k) return true; static std::unordered_map<u64, bool> m; u64 key = (u64)(u32)c << 32 | (u32)k; auto i = m.find(key); if (i != m.end()) return i->second; return m[key] = i2_class_is_assignable_from(k, c); }

static std::vector<Mono *> pend; static bool valid;
SCls *scls(void *k) {
    static std::unordered_map<void *, SCls *> m; auto &s = m[k]; if (s) return s;
    static const char *nm[M_COUNT] = {"Awake", "OnEnable", "Start", "Update", "LateUpdate", "FixedUpdate", "OnDisable", "OnDestroy", "OnApplicationPause", "OnApplicationFocus", "OnApplicationQuit", "OnBecameVisible", "OnBecameInvisible", "OnTriggerEnter", "OnTriggerExit"};
    SCls *c = s = new SCls(); c->k = k; const char *ns = i2_class_get_namespace(k); c->name = std::string(ns ? ns : "") + (ns && *ns ? "." : "") + i2_class_get_name(k);
    static void *so = cls_of("UnityEngine.CoreModule", "UnityEngine", "ScriptableObject"); c->so = i2_class_is_subclass_of(k, so, false);
    for (int i = 0; i < M_COUNT; i++) c->m[i] = i2_class_get_method_from_name(k, nm[i], i == M_OnApplicationPause || i == M_OnApplicationFocus || i == M_OnTriggerEnter || i == M_OnTriggerExit);
    return c;
}
void MScript::post() { MScript *m = this; std::string a = m->n.m_AssemblyName; void *im = img(a.c_str()); void *k = im ? i2_class_from_name(im, m->n.m_Namespace.c_str(), m->n.m_ClassName.c_str()) : nullptr; if (!k) { static std::map<std::string, int> once; if (!once[m->n.m_ClassName]++) lg("script em falta: %s.%s (%s)\n", m->n.m_Namespace.c_str(), m->n.m_ClassName.c_str(), a.c_str()); return; } m->sc = scls(k); m->sc->order = m->n.m_ExecutionOrder; }

enum { K_POD, K_STR, K_REF, K_VT, K_CLS, K_CURVE, K_GRAD, K_STYLE, K_RECTOFF, K_ARR, K_LIST, K_BOUNDS };
struct Il2T { void *d; u32 bits; };
static void *a_ser, *a_serref, *k_uobj;
static bool mkfp(FP &f, void *t, int depth);
void plan(SCls *s) {
    if (s->planned) return; s->planned = true;
    static void *kmb = cls_of("UnityEngine.CoreModule", "UnityEngine", "MonoBehaviour"), *kso = cls_of("UnityEngine.CoreModule", "UnityEngine", "ScriptableObject");
    std::vector<void *> ch; for (void *k = s->k; k && k != kmb && k != kso && k != k_uobj; k = i2_class_get_parent(k)) { const char *n = i2_class_get_name(k); if (!strcmp(n, "Object") || !strcmp(n, "ValueType")) break; ch.push_back(k); }
    bool vt = i2_class_is_valuetype(s->k);
    for (int i = ch.size() - 1; i >= 0; i--) { void *it = nullptr, *x; while ((x = i2_class_get_fields(ch[i], &it))) {
        int fl = i2_field_get_flags(x); if (fl & (0x10 | 0x40 | 0x20 | 0x80)) continue;
        if ((fl & 7) != 6 && !i2_field_has_attribute(x, a_ser)) continue;
        if (i2_field_has_attribute(x, a_serref)) { lg("SerializeReference em %s\n", s->name.c_str()); continue; }
        FP f{}; if (!mkfp(f, i2_field_get_type(x), 0)) continue; f.off = i2_field_get_offset(x) - (vt ? 8 : 0); f.nm = i2_field_get_name(x); s->fp.push_back(f);
    } }
}
static bool mkfp(FP &f, void *t, int depth) {
    int e = i2_type_get_type(t); void *k = i2_class_from_type(t); f.k = k; f.vt = false;
    static const u8 sz[] = {0, 0, 1, 2, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8};
    if (e >= 2 && e <= 13) { f.kind = K_POD; f.size = sz[e]; f.vt = true; return true; }
    if (e == 14) { f.kind = K_STR; return true; }
    if (e == 0x1d) { void *el = i2_class_get_element_class(k); f.el = new FP(); if (!mkfp(*f.el, i2_class_get_type(el), depth + 1) || f.el->kind == K_ARR || f.el->kind == K_LIST) return false; f.kind = K_ARR; f.item = i2_class_array_element_size(el); return true; }
    if (e != 0x11 && e != 0x12 && e != 0x15) return false;
    if (e == 0x11 && i2_class_is_enum(k)) { u32 al; f.kind = K_POD; f.size = i2_class_value_size(k, &al); f.vt = true; return true; }
    std::string n = i2_class_get_name(k), ns = i2_class_get_namespace(k) ?: ""; const char *im = i2_image_get_name(i2_class_get_image(k));
    if (e == 0x15 && n == "List`1" && ns == "System.Collections.Generic") {
        void *it = i2_class_get_field_from_name(k, "_items"); if (!it) return false; void *ak = i2_class_from_type(i2_field_get_type(it)), *el = i2_class_get_element_class(ak); f.el = new FP(); if (!mkfp(*f.el, i2_class_get_type(el), depth + 1) || f.el->kind == K_ARR || f.el->kind == K_LIST) return false;
        f.kind = K_LIST; f.item = i2_class_array_element_size(el); f.sub = (SCls *)ak; f.cnt = i2_field_get_offset(it); return true;
    }
    if (e != 0x11 && (k == k_uobj || i2_class_is_subclass_of(k, k_uobj, false))) { f.kind = K_REF; return true; }
    if (ns == "UnityEngine") {
        static const std::map<std::string, int> pod = {{"Vector2", 8}, {"Vector3", 12}, {"Vector4", 16}, {"Quaternion", 16}, {"Color", 16}, {"Color32", 4}, {"Rect", 16}, {"Vector2Int", 8}, {"Vector3Int", 12}, {"RectInt", 16}, {"LayerMask", 4}, {"Matrix4x4", 64}, {"Bounds", 24}, {"BoundsInt", 24}, {"Hash128", 16}};
        auto i = pod.find(n); if (i != pod.end()) { f.kind = K_POD; f.size = i->second; f.vt = true; return true; }
        if (n == "AnimationCurve") { f.kind = K_CURVE; return true; } if (n == "Gradient") { f.kind = K_GRAD; return true; } if (n == "GUIStyle") { f.kind = K_STYLE; return true; } if (n == "RectOffset") { f.kind = K_RECTOFF; return true; }
    }
    if (!(i2_class_get_flags(k) & 0x2000) || i2_class_is_abstract(k) || i2_class_is_interface(k)) return false;
    if (!strcmp(im, "mscorlib.dll") || !strncmp(im, "System", 6)) return false;
    f.kind = e == 0x11 || (e == 0x15 && i2_class_is_valuetype(k)) ? K_VT : K_CLS; f.vt = f.kind == K_VT; f.sub = scls(k); return true;
}
struct Curve { std::vector<S_Keyframe3> k; int pre = 2, post = 2; }; struct Grad { u8 raw[256]; };
#define CURVE_DEF
static void setref(void *o, void *at, void *v) { i2_gc_wbarrier_set_field(o, (void **)at, v); }
static void rdfields(Rd &r, SCls *s, void *own, u8 *base, int depth);
static void *mkrect(Rd &r) { static void *k = cls_of("UnityEngine.CoreModule", "UnityEngine", "RectOffset"); void *o = i2_object_new(k); i2_runtime_object_init(o); int *p = *(int **)((u8 *)o + 8); int v[4]; for (auto &x : v) rd(r, x); if (p) memcpy(p, v, 16); return o; }
static void rdval(Rd &r, FP &f, void *own, u8 *at, int depth) {
    switch (f.kind) {
        case K_POD: if (r.ok(f.size)) { memcpy(at, r.p, f.size); r.p += f.size; } break;
        case K_STR: { std::string s; rd(r, s); setref(own, at, mstr(s)); break; }
        case K_REF: { Obj *o; rd(r, o); void *m = nullptr; if (valid) break; if (o && isa(o, f.k)) m = mobj(o); else if (o && o->cls != 114) { static int n; if (n++ < 30) lg("tipo diferente em %s: cls %d\n", f.nm.c_str(), o->cls); } setref(own, at, m); break; }
        case K_VT: rdfields(r, f.sub, own, at, depth + 1); break;
        case K_CLS: { void *o = i2_object_new(f.k); setref(own, at, o); i2_runtime_object_init(o); rdfields(r, f.sub, o, (u8 *)o, depth + 1); break; }
        case K_CURVE: { S_AnimationCurve3 c; rd(r, c); r.al(); static void *k = cls_of("UnityEngine.CoreModule", "UnityEngine", "AnimationCurve"); void *o = i2_object_new(k); *(Curve **)((u8 *)o + 8) = new Curve{c.m_Curve, c.m_PreInfinity, c.m_PostInfinity}; *((u8 *)o + 12) = 1; setref(own, at, o); break; }
        case K_GRAD: { static int n; if (!n++) lg("gradiente serializado\n"); r.ok(0); r.p += 8 * 16 + 16 * 2 + 4; r.al(); break; }
        case K_RECTOFF: setref(own, at, mkrect(r)); break;
        case K_STYLE: { std::string s; rd(r, s); for (int i = 0; i < 8; i++) { Obj *t; Col c; rd(r, t); rd(r, c); } r.p += 16 * 4; Obj *t; rd(r, t); r.p += 4 * 4 + 1; r.al(); r.p += 4 + 4 + 8 + 4 + 4 + 1 + 1; r.al(); break; }
        case K_ARR: case K_LIST: {
            u32 n = 0; rd(r, n); if (n > (u32)(r.e - r.p) + 1) { r.bad = true; return; }
            void *ak = f.kind == K_ARR ? f.k : (void *)f.sub, *a = i2_array_new(i2_class_get_element_class(ak), n), *hold = a;
            if (f.kind == K_LIST) { void *l = i2_object_new(f.k); setref(l, (u8 *)l + f.cnt, a); *(int *)((u8 *)l + f.cnt + 4) = n; setref(own, at, l); hold = l; } else setref(own, at, a);
            (void)hold; u8 *d = (u8 *)a + 16; if (f.el->kind == K_POD) { u32 b = n * f.el->size; if (r.ok(b)) { memcpy(d, r.p, b); r.p += b; } } else for (u32 i = 0; i < n && !r.bad; i++) rdval(r, *f.el, a, d + i * f.item, depth);
            r.al(); break;
        }
    }
}
static void rdfields(Rd &r, SCls *s, void *own, u8 *base, int depth) { plan(s); if (depth > 10) return; for (auto &f : s->fp) { if (depth >= 10 && (f.kind == K_CLS || f.kind == K_ARR || f.kind == K_LIST || f.kind == K_VT)) continue; rdval(r, f, own, base + f.off, depth); if (f.kind == K_POD) r.al(); if (r.bad) return; } }
static int badm;
static void deser(Mono *m) {
    Rd r{m->raw.data(), m->raw.data() + m->rawo, m->raw.data() + m->raw.size(), m->f, false}; void *o = m->obj(); rdfields(r, m->sc, o, (u8 *)o, 0); r.al();
    if (r.bad || r.p != r.e) { static std::map<std::string, int> once; badm++; if (!once[m->sc->name]++) lg("SCRIPT %s: lido %d de %d%s\n", m->sc->name.c_str(), (int)(r.p - r.b), (int)m->raw.size(), r.bad ? " MAU" : ""); }
    std::vector<u8>().swap(m->raw); static std::unordered_map<SCls *, void *> cb; auto i = cb.find(m->sc); if (i == cb.end()) i = cb.emplace(m->sc, i2_class_get_method_from_name(m->sc->k, "OnAfterDeserialize", 0)).first; if (i->second) invoke(i->second, o);
}
void validate(Bundle *b) {
    valid = true; int n = 0, bad0 = badm; u64 t = now_us64(); std::vector<u8> u;
    for (auto &nd : b->nodes) { if (!(nd.flags & 4)) continue; SFile *f = b->file(nd.name); if (!f) continue; for (auto &i : f->objs) { if (f->types[i.type].cls != 114) continue; Mono *m = (Mono *)obj_of(f, &i); if (!m->sc) continue; load(m); void *o = i2_object_new(m->sc->k); m->h = i2_gchandle_new(o, 0); i2_runtime_object_init(o); deser(m); *(void **)((u8 *)o + 8) = nullptr; i2_gchandle_free(m->h); m->h = nullptr; m->loaded = 0; n++; } }
    valid = false; lg("campos: %d scripts, %d maus, %d ms\n", n, badm - bad0, (int)((now_us64() - t) / 1000));
}
void drain() { static bool busy; if (busy) return; busy = true; for (size_t i = 0; i < pend.size(); i++) { Mono *m = pend[i]; load(m); if (!m->desr && !m->dead) { m->desr = true; if (m->sc) deser(m); } } pend.clear(); busy = false; }
void *Mono::obj() const { return h ? i2_gchandle_get_target(h) : nullptr; }
void *mobj(Obj *o) {
    if (!alive(o)) return nullptr;
    if (o->h) return i2_gchandle_get_target(o->h);
    void *k = kl(o); if (!k) return nullptr; void *m = i2_object_new(k); *(void **)((u8 *)m + 8) = o; o->h = i2_gchandle_new(m, 0);
    if (o->cls == 114) { Mono *b = (Mono *)o; b->made = true; reg_mono(b); i2_runtime_object_init(m); if (!b->desr) pend.push_back(b); }
    return m;
}
void *mh(Obj *o) { if (!alive(o)) return nullptr; mobj(o); drain(); return o->h; }
Obj *nat(void *m) { return m ? *(Obj **)((u8 *)m + 8) : nullptr; }
void *marr(void *k, const std::vector<Obj *> &v) { std::vector<void *> t; for (auto o : v) t.push_back(mobj(o)); drain(); void *a = i2_array_new(k, v.size()); for (size_t i = 0; i < v.size(); i++) i2_gc_wbarrier_set_field(a, adata<void *>(a) + i, mobj(v[i])); return a; }

typedef std::unordered_map<Obj *, Obj *> OMap;
static void cpfields(SCls *s, u8 *a, void *own, u8 *b, const OMap &m, int d);
static void cpval(FP &f, u8 *a, void *own, u8 *b, const OMap &m, int d) {
    void *s = f.vt ? nullptr : *(void **)a;
    switch (f.kind) {
        case K_POD: memcpy(b, a, f.size); break;
        case K_VT: cpfields(f.sub, a, own, b, m, d + 1); break;
        case K_REF: { Obj *o = nat(s); if (o) { auto i = m.find(o); if (i != m.end()) { mobj(i->second); s = mobj(i->second); } } setref(own, b, s); break; }
        case K_CLS: { if (!s || d > 10) break; void *o = i2_object_new(f.k); setref(own, b, o); i2_runtime_object_init(o); cpfields(f.sub, (u8 *)s, o, (u8 *)o, m, d + 1); break; }
        case K_CURVE: { if (!s) break; void *o = i2_object_new(f.k); Curve *c = *(Curve **)((u8 *)s + 8); *(Curve **)((u8 *)o + 8) = c ? new Curve(*c) : new Curve; *((u8 *)o + 12) = 1; setref(own, b, o); break; }
        case K_ARR: case K_LIST: {
            if (!s) break; void *sa = s; int n; if (f.kind == K_LIST) { sa = *(void **)((u8 *)s + f.cnt); n = *(int *)((u8 *)s + f.cnt + 4); } else n = alen(s);
            void *ak = f.kind == K_ARR ? f.k : (void *)f.sub, *arr = i2_array_new(i2_class_get_element_class(ak), n);
            if (f.kind == K_LIST) { void *l = i2_object_new(f.k); setref(l, (u8 *)l + f.cnt, arr); *(int *)((u8 *)l + f.cnt + 4) = n; setref(own, b, l); } else setref(own, b, arr);
            if (!sa) break; u8 *x = (u8 *)sa + 16, *y = (u8 *)arr + 16; if (f.el->kind == K_POD) memcpy(y, x, n * f.item); else for (int i = 0; i < n; i++) cpval(*f.el, x + i * f.item, arr, y + i * f.item, m, d); break;
        }
        default: setref(own, b, s);
    }
}
static void cpfields(SCls *s, u8 *a, void *own, u8 *b, const OMap &m, int d) { plan(s); if (d > 10) return; for (auto &f : s->fp) cpval(f, a + f.off, own, b + f.off, m, d); }
void clone_fields(Mono *a, Mono *b, const OMap &m) { void *x = a->obj(), *y = b->obj(); if (!x || !y) return; cpfields(a->sc, (u8 *)x, y, (u8 *)y, m, 0); void *cb = i2_class_get_method_from_name(a->sc->k, "OnAfterDeserialize", 0); if (cb) invoke(cb, y); }
void call(Mono *m, int w) { void *f = m->sc ? m->sc->m[w] : nullptr; if (!f) return; void *o = m->obj(); if (o) invoke(f, o); }

struct Co { Mono *own; void *en, *mg = nullptr; int wait = 0; double until = 0; Co *on = nullptr; AsyncOp *op = nullptr; bool done = false, stop = false; Co *parent = nullptr; std::string nm; int fr = 0; }; static std::vector<Co *> cov;
static void *m_move, *m_cur, *k_ien, *k_wfs, *k_co, *k_aop, *k_eof, *k_fix;
static void co_end(Co *c) { if (c->done) return; c->done = true; if (c->en) { i2_gchandle_free(c->en); c->en = nullptr; } }
static Co *co_new(Mono *m, void *en); static void co_step(Co *c);
static void co_step(Co *c) {
    MED("corrotina", c->nm)
    void *en = i2_gchandle_get_target(c->en); u8 more = 0; u8 *pm = &more; void *a[2] = {en, &pm}; void *e = nullptr; c->wait = 0; c->fr = tim.frame; i2_runtime_invoke(m_move, nullptr, a, &e);
    if (e) { log_exc(e, i2_class_get_name(i2_object_get_class(en))); co_end(c); return; }
    if (c->stop || c->done) { co_end(c); return; }
    if (!more) { co_end(c); return; }
    void *vm = i2_object_get_virtual_method(en, m_cur), *cu = i2_runtime_invoke(vm, en, nullptr, &e); if (e) { log_exc(e, "Current"); co_end(c); return; }
    if (!cu) return;
    void *k = i2_object_get_class(cu);
    if (k == k_wfs) { c->wait = 1; c->until = tim.t + *(float *)((u8 *)cu + 8); }
    else if (k == k_eof) c->wait = 2; else if (k == k_fix) c->wait = 3;
    else if (k == k_co) { Co *o = *(Co **)((u8 *)cu + 8); if (o && !o->done) { c->wait = 4; c->on = o; } }
    else if (i2_class_is_subclass_of(k, k_aop, false)) { AsyncOp *o = *(AsyncOp **)((u8 *)cu + 8); if (o && !o->done) { c->wait = 5; c->op = o; o->hold++; } }
    else if (i2_class_is_assignable_from(k_ien, k)) { Co *o = co_new(c->own, cu); co_step(o); if (!o->done) { c->wait = 4; c->on = o; } else if (!c->stop) co_step(c); }
}
static Co *co_new(Mono *m, void *en) { Co *c = new Co; c->own = m; c->en = i2_gchandle_new(en, 0); c->nm = i2_class_get_name(i2_object_get_class(en)); cov.push_back(c); if (m) m->nco++; return c; }
static void *co_start(Mono *m, void *en) { if (!m->go || !m->go->act) { lg("corrotina em objeto inativo: %s\n", m->go ? m->go->name.c_str() : "?"); return nullptr; } Co *c = co_new(m, en); void *o = i2_object_new(k_co); *(Co **)((u8 *)o + 8) = c; c->mg = i2_gchandle_new(o, 0); co_step(c); return o; }
void co_start_enum(Mono *m, void *en) { if (i2_class_is_assignable_from(k_ien, i2_object_get_class(en))) co_start(m, en); }
void co_run(int phase) {
    size_t n = cov.size();
    for (size_t i = 0; i < n; i++) {
        Co *c = cov[i]; if (c->done) continue; if (c->stop) { co_end(c); continue; } bool go = false;
        if (phase == 0) { if (c->wait == 0) go = c->fr != tim.frame; else if (c->wait == 1) go = tim.t >= c->until && c->fr != tim.frame; else if (c->wait == 4) go = c->on->done; else if (c->wait == 5) go = c->op->done; } else if (phase == 2) go = c->wait == 2; else if (phase == 3) go = c->wait == 3;
        if (go) { if (c->wait == 5) { c->op->hold--; c->op = nullptr; } c->on = nullptr; co_step(c); }
    }
    if (phase == 2) { for (auto c : cov) if (c->done && c->mg) { i2_gchandle_free(c->mg); c->mg = nullptr; } }
}
void co_stop(Mono *m) { for (auto c : cov) if (c->own == m && !c->done) { c->stop = true; co_end(c); } }
void co_stop_go(GO *g) { for (auto c : cov) if (!c->done && c->own && c->own->go == g) { c->stop = true; co_end(c); } }
struct Inv { Mono *m; std::string n; double t; float rep; bool dead; }; static std::vector<Inv> invs;
void invoke_run() { size_t n = invs.size(); for (size_t i = 0; i < n; i++) { if (invs[i].dead || invs[i].t > tim.t) continue; Mono *m = invs[i].m; if (m->dead) { invs[i].dead = true; continue; } if (invs[i].rep > 0) invs[i].t += invs[i].rep; else invs[i].dead = true; void *f = i2_class_get_method_from_name(m->sc->k, invs[i].n.c_str(), 0); if (f) { void *r = invoke(f, m->obj()); if (r && !m->dead) co_start_enum(m, r); } else lg("Invoke sem metodo %s\n", invs[i].n.c_str()); } invs.erase(std::remove_if(invs.begin(), invs.end(), [](const Inv &v) { return v.dead || v.m->dead; }), invs.end()); }

IC(P, MonoBehaviour, StartCoroutineManaged2, Mono *m, P en) { return co_start(m, en); }
IC(P, MonoBehaviour, StartCoroutineManaged, Mono *m, Span *s, P arg) { std::string n = sp(s); void *f = i2_class_get_method_from_name(m->sc->k, n.c_str(), arg ? 1 : 0); if (!f) f = i2_class_get_method_from_name(m->sc->k, n.c_str(), arg ? 0 : 1); if (!f) { lg("corrotina %s nao existe\n", n.c_str()); return nullptr; } void *a[1] = {arg}; if (arg && i2_method_get_param_count(f) && i2_class_is_valuetype(i2_object_get_class(arg))) a[0] = i2_object_unbox(arg); void *r = invoke(f, m->obj(), a); if (!r) return nullptr; void *o = co_start(m, r); if (o) (*(Co **)((u8 *)o + 8))->nm = "<" + n + ">"; return o; }
IC(void, MonoBehaviour, StopAllCoroutines, Mono *m) { co_stop(m); }
static void st(Co *c) { c->stop = true; if (c->on) st(c->on); co_end(c); }
IC(void, MonoBehaviour, StopCoroutine, Mono *m, Span *s) { std::string n = "<" + sp(s) + ">"; for (auto c : cov) if (c->own == m && !c->done && c->nm.compare(0, n.size(), n) == 0) st(c); }
IC(void, MonoBehaviour, StopCoroutineManaged, Mono *, Co *c) { if (c && !c->done) st(c); }
IC(void, MonoBehaviour, StopCoroutineFromEnumeratorManaged, Mono *m, P en) { for (auto c : cov) if (c->own == m && !c->done && i2_gchandle_get_target(c->en) == en) st(c); }
IC(void, Coroutine, ReleaseCoroutine, P) {}
IC(void, MonoBehaviour, InvokeDelayed, Mono *m, Span *s, float t, float r) { invs.push_back({m, sp(s), tim.t + t, r, false}); }
IC(void, MonoBehaviour, CancelInvoke, Mono *m, Span *s) { std::string n = sp(s); for (auto &i : invs) if (i.m == m && i.n == n) i.dead = true; }
IC(void, MonoBehaviour, Internal_CancelInvokeAll, Mono *m) { for (auto &i : invs) if (i.m == m) i.dead = true; }
IC(int, MonoBehaviour, IsInvoking, Mono *m, Span *s) { std::string n = sp(s); for (auto &i : invs) if (!i.dead && i.m == m && i.n == n) return 1; return 0; }
IC(int, MonoBehaviour, Internal_IsInvokingAll, Mono *m) { for (auto &i : invs) if (!i.dead && i.m == m) return 1; return 0; }
IC(int, MonoBehaviour, IsObjectMonoBehaviour, Obj *o) { return o && o->cls == 114; }
IC(void, MonoBehaviour, GetScriptClassName, Mono *m, Span *o) { rets(o, m->sc->name); }
CONST0(MonoBehaviour, get_useGUILayout, 1) CONST0(MonoBehaviour, set_useGUILayout, 0) CONST0(MonoBehaviour, OnCancellationTokenCreated, 0)
IC(int, MonoBehaviour, get_didAwake, Mono *m) { return m->awk; } IC(int, MonoBehaviour, get_didStart, Mono *m) { return m->started; }

static float ceval(Curve *c, float t) {
    auto &k = c->k; int n = k.size(); if (!n) return 0; if (n == 1) return k[0].value;
    float a = k[0].time, b = k[n - 1].time, L = b - a; if (L > 0 && (t < a || t > b)) { int w = t < a ? c->pre : c->post; if (w == 2 || w == 8) t = t < a ? a : b; else if (w == 0 || w == 4) { float u = fmodf(t - a, w == 0 ? 2 * L : L); if (u < 0) u += w == 0 ? 2 * L : L; if (w == 0 && u > L) u = 2 * L - u; t = a + u; } else t = t < a ? a : b; }
    int i = 0; while (i < n - 2 && t >= k[i + 1].time) i++; auto &p = k[i], &q = k[i + 1]; float d = q.time - p.time; if (d <= 0) return q.value; if (!std::isfinite(p.outSlope) || !std::isfinite(q.inSlope)) return t >= q.time ? q.value : p.value;
    float s = (t - p.time) / d, s2 = s * s, s3 = s2 * s; return (2 * s3 - 3 * s2 + 1) * p.value + (s3 - 2 * s2 + s) * d * p.outSlope + (3 * s2 - 2 * s3) * q.value + (s3 - s2) * d * q.inSlope;
}
struct MKey { float t, v, in, out; int wm; float iw, ow; };
IC(P, AnimationCurve, Internal_Create, Span *s) { Curve *c = new Curve; MKey *k = (MKey *)s->p; for (int i = 0; i < s->n; i++) { S_Keyframe3 x{}; x.time = k[i].t; x.value = k[i].v; x.inSlope = k[i].in; x.outSlope = k[i].out; c->k.push_back(x); } return c; }
IC(void, AnimationCurve, Internal_Destroy, Curve *c) { delete c; }
IC(float, AnimationCurve, Evaluate, Curve *c, float t) { return c ? ceval(c, t) : 0; }
IC(int, AnimationCurve, AddKey_Internal, Curve *c, MKey *k) { size_t i = 0; while (i < c->k.size() && c->k[i].time < k->t) i++; if (i < c->k.size() && c->k[i].time == k->t) return -1; S_Keyframe3 x{}; x.time = k->t; x.value = k->v; x.inSlope = k->in; x.outSlope = k->out; c->k.insert(c->k.begin() + i, x); return i; }
IC(int, AnimationCurve, Internal_Equals, Curve *a, Curve *b) { return a == b; } IC(int, AnimationCurve, GetHashCode, Curve *a) { return (int)a; }
IC(void, AnimationCurve, get_keys, Curve *c, BArr *o) { MKey *k = (MKey *)malloc(c->k.size() * sizeof(MKey) + 4); for (size_t i = 0; i < c->k.size(); i++) k[i] = {c->k[i].time, c->k[i].value, c->k[i].inSlope, c->k[i].outSlope, 0, 0, 0}; void **w = (void **)malloc(4); *w = k; o->p = w; o->n = c->k.size(); o->fl = o->n ? 3 : 4; }
ICN(void, BA_Free, "UnityEngine.Bindings.BindingsAllocator::Free", void *p) { if ((uintptr_t)p > 1) free(p); }
ICN(void, BA_FreeN, "UnityEngine.Bindings.BindingsAllocator::FreeNativeOwnedMemory", void **p) { if (p) { free(*p); free(p); } }
CONST0(Gradient, Init, (int)calloc(1, 256)) IC(void, Gradient, Cleanup, P p) { free(p); }

void scene_cb(int h, bool loaded, bool additive) { static void *k = cls_of("UnityEngine.CoreModule", "UnityEngine.SceneManagement", "SceneManager"), *m = i2_class_get_method_from_name(k, "Internal_SceneLoaded", 2); int md = additive ? 1 : 0; void *a[2] = {&h, &md}; if (m) invoke(m, nullptr, a); }
void script_init() {
    a_ser = cls_of("UnityEngine.CoreModule", "UnityEngine", "SerializeField"); a_serref = cls_of("UnityEngine.CoreModule", "UnityEngine", "SerializeReference"); k_uobj = cls_of("UnityEngine.CoreModule", "UnityEngine", "Object");
    k_ien = cls_of("mscorlib", "System.Collections", "IEnumerator"); m_cur = i2_class_get_method_from_name(k_ien, "get_Current", 0); m_move = i2_class_get_method_from_name(cls_of("UnityEngine.CoreModule", "UnityEngine", "SetupCoroutine"), "InvokeMoveNext", 2);
    k_wfs = cls_of("UnityEngine.CoreModule", "UnityEngine", "WaitForSeconds"); k_co = cls_of("UnityEngine.CoreModule", "UnityEngine", "Coroutine"); k_aop = cls_of("UnityEngine.CoreModule", "UnityEngine", "AsyncOperation"); k_eof = cls_of("UnityEngine.CoreModule", "UnityEngine", "WaitForEndOfFrame"); k_fix = cls_of("UnityEngine.CoreModule", "UnityEngine", "WaitForFixedUpdate");
    lg("serie %p %p mov %p cur %p\n", a_ser, a_serref, m_move, m_cur);
}
void co_dump() { for (auto c : cov) if (!c->done) { P e = i2_gchandle_get_target(c->en); P cu = ((P *)e)[3]; lg("[cor] %s de %s estado %d espera %d ate %.1f actual %s filho %s\n", c->nm.c_str(), c->own ? c->own->go->name.c_str() : "-", ((int *)e)[2], c->wait, c->until, cu && (u32)cu > 0x10000 ? i2_class_get_name(i2_object_get_class(cu)) : "-", c->on ? c->on->nm.c_str() : "-"); } for (auto &x : byid) if (x.second->cls == 114 && !x.second->dead) { Mono *m = (Mono *)x.second; if (m->sc && !strcmp(i2_class_get_name(m->sc->k), "CoreStateMgr")) { u8 *l = *(u8 **)((u8 *)m->obj() + 0x100); int n = *(int *)(l + 12); P *it = (P *)(*(u8 **)(l + 8) + 16); lg("lista %d\n", n); for (int i = 0; i < n; i++) { Mono *q = it[i] ? *(Mono **)((u8 *)it[i] + 8) : nullptr; lg("  %p id %d go %s f %s pid %d\n", q, q ? q->id : 0, q && q->go ? q->go->name.c_str() : "?", q && q->f ? q->f->name.c_str() : "?", q ? (int)q->pid : 0); } } if (m->sc && !strcmp(i2_class_get_name(m->sc->k), "GenericAssetProvider")) { u8 *o = (u8 *)m->obj(); lg("[prov] %s act %d en %d init %d initing %d n %d self %d\n", m->go ? m->go->name.c_str() : "?", m->go ? m->go->act : -1, m->en, o ? o[0x4c] : -1, o ? o[0x55] : -1, o && *(P *)(o + 0x3c) ? *(int *)((u8 *)*(P *)(o + 0x3c) + 12) : -1, o ? o[0x20] : -1); } } }
void script_limpa() { invs.erase(std::remove_if(invs.begin(), invs.end(), [](Inv &i) { return i.m->fim; }), invs.end()); pend.erase(std::remove_if(pend.begin(), pend.end(), [](Mono *m) { return m->fim; }), pend.end()); for (auto &c : bycls) limpa(c.second); for (auto c : cov) if (foi(c->own)) c->own = nullptr; }

#include "metas.inc"
static void aquece_tipo(void *k) {
    static void *ob = cls_of("mscorlib", "System", "Object"), *st = cls_of("mscorlib", "System", "String"); if (!k || k == st || i2_class_get_rank(k) || i2_class_is_interface(k) || i2_class_is_abstract(k) || i2_class_is_generic(k) || i2_class_is_valuetype(k)) return;
    void *f = i2_class_get_method_from_name(k, "Finalize", 0); if (!f || i2_method_get_declaring_type(f) == ob) i2_object_new(k);
}
void aquecer() {
    if (md_fn + 16 > il2.size || memcmp(il2.base + md_fn, md_pal, 4) || memcmp(il2.base + md_fn + 8, md_pal + 2, 8)) { lg("sem aquecimento\n"); return; }
    u64 t0 = now_us64(), t1; int n = 0, tp = 0; void (*fn)(void *) = (void (*)(void *))(il2.base + md_fn); u32 p = md_ini; std::vector<void **> ks;
    for (size_t i = 0;; i++) { u32 *v = *(u32 **)(il2.base + p); if ((u8 *)v > il2.base && (u8 *)v < il2.base + il2.size && (*v & 1)) { int k = *v >> 29; fn(v); n++; if (k == 1) ks.push_back((void **)v); } if (i == sizeof md_d / sizeof *md_d) break; p += md_d[i] * 4; }
    t1 = now_us64(); for (auto v : ks) { aquece_tipo(*v); tp++; } lg("aquecidas %d referencias em %d ms, %d tipos em %d ms\n", n, (int)((t1 - t0) / 1000), tp, (int)((now_us64() - t1) / 1000));
}
