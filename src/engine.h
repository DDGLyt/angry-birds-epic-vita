#pragma once
#include "classes.h"
#include "pak.h"
#include "il2.h"
struct M34 { float m[12]; };
struct GO; struct Tr; struct Mono; struct SCls;
typedef std::function<void(Obj *&)> RefFn;
struct Obj {
    i32 id; u16 cls; u8 loaded = 0, dead = 0, asset = 1, fim = 0; void *h = nullptr; SFile *f = nullptr; i64 pid = 0; std::string name;
    Obj() { static i32 c = -10; id = c -= 2; loaded = 0; }
    Obj(const Obj &o) : Obj() { cls = o.cls; loaded = o.loaded; name = o.name; asset = 0; }
    virtual ~Obj() {} static void *operator new(size_t n); static void operator delete(void *p, size_t n);
    virtual void read(Rd &r) = 0; virtual Obj *dup() = 0; virtual void each(RefFn &) {} virtual void post() {} virtual void onfree() {}
};
template<class N, class B = Obj> struct W : B { N n; void read(Rd &r) override { rd(r, n); } void each(RefFn &f) override { B::each(f); refs(n, f); } };
#define DUP(T) Obj *dup() override { return new T(*this); }
struct Comp : Obj { GO *go = nullptr; int li = -1; void each(RefFn &f) override { Obj *g = (Obj *)go; f(g); go = (GO *)g; } virtual void enable(bool) {} };
struct GO : W<N_GameObject> { std::vector<Comp *> c; Tr *tr = nullptr; int layer = 0, scene = 0; u16 tag = 0; bool on = true, act = false; DUP(GO) void read(Rd &r) override; void each(RefFn &f) override; };
struct Tr : Comp { V3 p{0, 0, 0}, s{1, 1, 1}; Q4 q{0, 0, 0, 1}; Tr *par = nullptr; std::vector<Tr *> ch; M34 w; bool dirty = true, changed = true; DUP(Tr) void read(Rd &r) override; void each(RefFn &f) override; };
template<class N> struct CW : W<N, Comp> { void read(Rd &r) override { rd(r, this->n); this->go = (GO *)this->n.m_GameObject; } };
struct Rend : Comp { bool en = true; std::vector<Obj *> mats; int order = 0, fsm = 0, nsm = 0; Obj *sbr = nullptr; u8 inst = 0; void each(RefFn &f) override { Comp::each(f); for (auto &m : mats) f(m); f(sbr); }
    template<class N> void base(N &n) { go = (GO *)n.m_GameObject; en = n.m_Enabled; mats = n.m_Materials; order = n.m_SortingOrder; fsm = n.m_StaticBatchInfo.firstSubMesh; nsm = n.m_StaticBatchInfo.subMeshCount; sbr = n.m_StaticBatchRoot; } };
struct MeshRend : Rend { DUP(MeshRend) void read(Rd &r) override { N_MeshRenderer n; rd(r, n); base(n); } };
struct SkinRend : Rend { S_AABB box; Obj *mesh = nullptr, *root = nullptr; std::vector<Obj *> bones; std::vector<float> bw; DUP(SkinRend) void read(Rd &r) override { N_SkinnedMeshRenderer n; rd(r, n); base(n); mesh = n.m_Mesh; root = n.m_RootBone; bones = n.m_Bones; bw = n.m_BlendShapeWeights; box = n.m_AABB; }
    void each(RefFn &f) override { Rend::each(f); f(mesh); f(root); for (auto &b : bones) f(b); } };
struct PRend : Rend { N_ParticleSystemRenderer n; DUP(PRend) void read(Rd &r) override { rd(r, n); base(n); } void each(RefFn &f) override { Rend::each(f); refs(n, f); } };
struct LineRend : Rend { N_LineRenderer n; DUP(LineRend) void read(Rd &r) override { rd(r, n); base(n); } };
struct TrailRend : Rend { N_TrailRenderer n; struct Pt { V3 p; float t; }; std::vector<Pt> pt; DUP(TrailRend) void read(Rd &r) override { rd(r, n); base(n); } };
struct MFilter : Comp { Obj *mesh = nullptr; bool inst = false; DUP(MFilter) void read(Rd &r) override { N_MeshFilter n; rd(r, n); go = (GO *)n.m_GameObject; mesh = n.m_Mesh; } void each(RefFn &f) override { Comp::each(f); f(mesh); } };
struct Cam : CW<N_Camera> { DUP(Cam) Cam() { n.m_Enabled = 1; n.near_clip_plane = .3f; n.far_clip_plane = 1000; n.field_of_view = 60; n.orthographic_size = 5; n.m_ClearFlags = 1; n.m_CullingMask.m_Bits = ~0u; n.m_NormalizedViewPortRect.width = n.m_NormalizedViewPortRect.height = 1; } };
struct Coll : Comp { bool en = true, trig = false; V3 c{0, 0, 0}, sz{1, 1, 1}; float rad = .5f; Obj *mesh = nullptr; DUP(Coll) void read(Rd &r) override; };
struct RBody : CW<N_Rigidbody> { DUP(RBody) };
struct ASrc : CW<N_AudioSource> { int voice = -1; DUP(ASrc) ASrc() { n.m_Enabled = 1; n.m_Volume = n.m_Pitch = 1; } ASrc(const ASrc &o) : CW(o), voice(-1) {} };
struct Listener : CW<N_AudioListener> { DUP(Listener) };
struct LightC : CW<N_Light> { DUP(LightC) };
struct AState;
struct Anim : CW<N_Animation> { std::vector<AState *> st; bool inited = false; DUP(Anim) Anim() { n.m_Enabled = 1; n.m_PlayAutomatically = 1; } Anim(const Anim &o) : CW(o) {} };
struct AnimRt;
struct Animator_ : CW<N_Animator> { AnimRt *rt = nullptr; DUP(Animator_) Animator_() { n.m_Enabled = 1; } Animator_(const Animator_ &o) : CW(o) {} };
struct PRt;
struct PSys : CW<N_ParticleSystem> { PRt *rt = nullptr; DUP(PSys) PSys() {} PSys(const PSys &o) : CW(o) {} };
template<class N> struct As : W<N> { void read(Rd &r) override { rd(r, this->n); this->name = this->n.m_Name; } };
struct Mat : As<N_Material> { Rend *own = nullptr; std::map<int, float> fl; std::map<int, Col> co; struct TE { Obj *t; V2 s, o; }; std::map<int, TE> tx; Obj *sh = nullptr; int queue = -1; void *drv = nullptr; std::string kw; DUP(Mat) void read(Rd &r) override; void each(RefFn &f) override { f(sh); for (auto &t : tx) f(t.second.t); } };
struct GTex;
struct Tex : Obj { int w = 0, h = 0, fmt = 0, filt = 1, wu = 0, wv = 0; bool rt = false; u64 off = 0; u32 size = 0; std::string path; std::vector<u8> data; GTex *g = nullptr; int used = 0; DUP(Tex) Tex() {} Tex(const Tex &o) : Obj(o), w(o.w), h(o.h), fmt(o.fmt), filt(o.filt), wu(o.wu), wv(o.wv), rt(o.rt), off(o.off), size(o.size), path(o.path), data(o.data) {} void read(Rd &r) override; void onfree() override; };
struct Msh : Obj { MFilter *own = nullptr; struct Sub { u32 first, n, base, topo; V3 c{0, 0, 0}, e{0, 0, 0}; }; std::vector<V3> v; std::vector<V2> uv, uv2; std::vector<u32> col; std::vector<u16> ix; std::vector<Sub> sub; struct BW { float w[4]; int b[4]; }; std::vector<BW> bw; std::vector<M34> bind; struct BS { std::vector<u32> i; std::vector<V3> d; }; std::vector<BS> bs; V3 bc{0, 0, 0}, be{0, 0, 0}; int ver = 0; DUP(Msh) void read(Rd &r) override; void bounds(); void onfree() override; };
struct Clip : As<N_AnimationClip> { DUP(Clip) float len = 0; bool prep = false; void *fast = nullptr; };
struct AClip : As<N_AudioClip> { DUP(AClip) void *dec = nullptr; };
struct TxtA : As<N_TextAsset> { DUP(TxtA) };
struct Shd : As<N_Shader> { int kind = -1; int queue = 3000; u8 zw = 0, zt = 0, cull = 0; int src = 5, dst = 10; DUP(Shd) void read(Rd &r) override; };
struct Fnt : As<N_Font> { void *rt = nullptr; DUP(Fnt) };
struct ACtl : As<N_AnimatorController> { Obj *over = nullptr; std::vector<std::pair<Obj *, Obj *>> ov; DUP(ACtl) };
struct MScript : As<N_MonoScript> { SCls *sc = nullptr; DUP(MScript) void post() override; };
struct ABun : As<N_AssetBundle> { Bundle *b = nullptr; DUP(ABun) };
struct Gen : Obj { DUP(Gen) void read(Rd &) override {} };
struct Mono : Comp { SCls *sc = nullptr; bool en = true, made = false, desr = false, awk = false, started = false, ena = false, isSO = false; void *obj() const; DUP(Mono) void read(Rd &r) override; std::vector<u8> raw; u32 rawo = 0; int nco = 0; };

enum { M_Awake, M_OnEnable, M_Start, M_Update, M_LateUpdate, M_FixedUpdate, M_OnDisable, M_OnDestroy, M_OnApplicationPause, M_OnApplicationFocus, M_OnApplicationQuit, M_OnBecameVisible, M_OnBecameInvisible, M_OnTriggerEnter, M_OnTriggerExit, M_COUNT };
struct FP { u8 kind, size; bool vt; u16 off, item, cnt; void *k; SCls *sub; FP *el; std::string nm; };
struct SCls { void *k; std::string name; int order = 0; void *m[M_COUNT]; bool planned = false; std::vector<FP> fp; bool so = false; };

template<class T> inline T *as(Obj *o) { return (T *)o; }
void load(Obj *o); void cemiterio(); extern bool limpar_ja; inline bool foi(Obj *o) { return o && o->fim; }
inline bool alive(Obj *o) { return o && !o->dead; }
template<class T> inline T *in(void *p) { Obj *o = (Obj *)p; if (o && !o->loaded) load(o); return (T *)o; }
Obj *obj_of(SFile *f, ObjInfo *i);
Obj *mkcls(int cls);
void *mobj(Obj *o); void *mh(Obj *o); Obj *nat(void *managed); void drain();
template<class T> T *mknew(int cls) { T *o = (T *)mkcls(cls); o->loaded = 1; o->asset = 0; return o; }

void *mgd_class(int cls); void *kl(Obj *o); bool isa(Obj *o, void *k); void *img(const char *n); void *cls_of(const char *im, const char *ns, const char *n);
SCls *scls(void *k); void plan(SCls *s); void clone_fields(Mono *from, Mono *to, const std::unordered_map<Obj *, Obj *> &map);
void *invoke(void *method, void *self, void **args = nullptr, bool *threw = nullptr); void log_exc(void *e, const char *w);
void call(Mono *m, int which); std::string s8(void *mstr); void *mstr(const std::string &s); std::string u16to8(const u16 *p, int n);
void script_init(); void aquecer();

GO *go_new(const std::string &name); Comp *add_comp(GO *g, int cls); Mono *add_script(GO *g, void *klass); Obj *instantiate(Obj *o, Tr *parent, bool worldstay, const V3 *p, const Q4 *q);
void set_active(GO *g, bool a); void destroy(Obj *o); void destroy_later(Obj *o, float t); void set_enabled(Mono *m, bool e); void frame_destroy(); void set_parent(Tr *t, Tr *p, bool world);
void comps_changed(GO *g, bool on);
extern std::vector<GO *> roots[256]; extern int nscenes; struct SceneI { std::string name; int idx; bool used, loaded; }; extern SceneI scenes[256]; extern int cur_scene;
int load_level(int idx, bool additive); void unload_scene(int h); extern std::vector<std::string> scene_names;
extern std::unordered_map<i32, Obj *> byid; void activate(std::vector<GO *> &g, bool byorder);
extern std::vector<Rend *> rends; extern std::vector<Cam *> cams; extern std::vector<Anim *> anims; extern std::vector<Animator_ *> animators; extern std::vector<PSys *> psys; extern std::vector<Coll *> colls;

const M34 &wm(Tr *t); void dirty(Tr *t); V3 xf(const M34 &m, V3 v); V3 xfd(const M34 &m, V3 v); M34 inv(const M34 &m); M34 mul(const M34 &a, const M34 &b); M34 trs(V3 p, Q4 q, V3 s); Q4 qmul(Q4 a, Q4 b); V3 qrot(Q4 q, V3 v); Q4 qinv(Q4 q); Q4 wq(Tr *t); Q4 qnorm(Q4 q); Q4 qslerp(Q4 a, Q4 b, float t); Q4 qeuler(V3 r); V3 euler(Q4 q); Q4 qmat(const M34 &m);
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; } inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; } inline V3 operator*(V3 a, float f) { return {a.x * f, a.y * f, a.z * f}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; } inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

struct TimeS { double t = 0, ut = 0, ft = 0; float dt = 0, udt = 0, fdt = .02f, scale = 1, sdt = .016f; int frame = 0; }; extern TimeS tim;
struct AsyncOp { bool done = false, fired = false; float prog = 0; void *h = nullptr; int level = -1; bool additive = true; Obj *asset = nullptr; std::vector<Obj *> all; int kind = 0; bool freed = false; int hold = 0; std::function<void()> fn; }; extern std::vector<AsyncOp *> ops; void ops_run();
void co_run(int phase); void invoke_run(); void co_stop(Mono *m); void co_stop_go(GO *g); void loop_update();
Obj *res_load(const std::string &path, void *klass);
int prop_id(const std::string &s); const std::string &prop_name(int id);
struct TouchS { int id; float x, y, px, py; int phase; }; extern std::vector<TouchS> touches; extern bool backkey, backdown;
void render_frame(); void gfx_init(); void anim_update(float dt); void part_update(float dt); void phys_dummy();
struct Reg { const char *n; void *f; Reg *next; static Reg *&head() { static Reg *h; return h; } Reg(const char *nn, void *ff) : n(nn), f(ff), next(head()) { head() = this; } };
#define ICN(R, ID, NAME, ...) static SFP R ID(__VA_ARGS__); static Reg r_##ID(NAME, (void *)ID); static SFP R ID(__VA_ARGS__)
#define IC(R, C, M, ...) ICN(R, C##_##M, "UnityEngine." #C "::" #M, ##__VA_ARGS__)
#define CONST0(C, M, V) IC(int, C, M) { return V; }
typedef void *P; struct Span { void *p; i32 n; }; struct BArr { void *p; i32 n; i32 fl; };
void co_dump(); void set_wpos(Tr *t, V3 p); int send_msg(GO *g, const std::string &n, P arg); void tex_drop(Tex *t); void tex_pre(Tex *t); void tex_fx(); float frnd();
struct CamS { M34 v; float sx, sy, ox, oy; bool ortho; float near, far; Rect rc; }; void cam_setup(Cam *c, CamS &s);
void co_dump();
void rets(Span *o, const std::string &s); inline std::string sp(const Span *s) { return s->n > 0 ? u16to8((u16 *)s->p, s->n) : std::string(); }
void *marr(void *klass, const std::vector<Obj *> &v); template<class T> inline T *adata(void *a) { return (T *)((u8 *)a + 16); } inline int alen(void *a) { return *(int *)((u8 *)a + 12); }
u64 now_us64();

struct Pico { u32 ut, un, wt, tri, lot, part; float fill; u32 gp, ga, gn; }; extern Pico pico;

#ifdef LIMITE
struct Med { const char *w; std::string n; u64 t; Med(const char *a, const std::string &b) : w(a), n(b), t(now_us64()) {} ~Med() { u64 d = now_us64() - t; if (d > 3000) lg("[med] q%d %s %s %u us\n", tim.frame, w, n.c_str(), (unsigned)d); } };
#define MED(a, b) Med med_(a, b);
#else
#define MED(a, b)
#endif
