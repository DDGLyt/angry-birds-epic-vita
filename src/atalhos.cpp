#include "engine.h"
#include <strings.h>
#include <unordered_map>

struct Lst { void *k, *m; struct { void *k, *m, *b; u32 max; void *d[1]; } *a; int n, v; };
struct Str { void *k, *m; int n; u16 c[1]; };
typedef void *(*Fbal)(void **, Str *, int, void *);
typedef void *(*Ftyp)(Str *, int, int, void *);
static Fbal o_bal; static Ftyp o_typ;
static std::unordered_map<std::string, void *> m_bal, m_typ; static Lst *b_l; static void *b_a; static int b_n, b_v;

static bool chave(Str *s, std::string &k) {
    if (!s || s->n > 200) return false;
    k.resize(s->n);
    for (int i = 0; i < s->n; i++) { u32 c = s->c[i]; if (c < 33 || c > 126) return false; k[i] = c >= 'A' && c <= 'Z' ? c + 32 : c; }
    return true;
}
static void indice(Lst *l) {
    m_bal.clear(); b_l = l; b_a = l->a; b_n = l->n; b_v = l->v; m_bal.reserve(l->n * 2);
    std::unordered_map<void *, void *> gs; std::string k;
    for (int i = 0; i < l->n; i++) {
        void *o = l->a->d[i]; if (!o) continue;
        void *&g = gs[*(void **)o]; if (!g) g = i2_class_get_method_from_name(*(void **)o, "get_NameId", 0);
        if (!g) { m_bal.clear(); return; }
        if (chave((*(Str *(**)(void *, void *))g)(o, g), k)) m_bal.emplace(k, o);
    }
}
static void *h_bal(void **t, Str *s, int ic, void *mi) {
    static std::string k; Lst *l = t ? (Lst *)t[2] : nullptr;
    if (!ic || !l || !l->a || !chave(s, k)) return o_bal(t, s, ic, mi);
    if (l != b_l || l->a != b_a || l->n != b_n || l->v != b_v) indice(l);
    auto i = m_bal.find(k); if (i != m_bal.end()) return i->second;
    std::string c = k; void *r = o_bal(t, s, ic, mi); m_bal[c] = r; return r;
}
static void *h_typ(Str *s, int th, int ic, void *mi) {
    static std::string k;
    if (ic && !m_typ.empty() && chave(s, k)) { auto i = m_typ.find(k); if (i != m_typ.end() && i->second) return i->second; }
    return o_typ(s, th, ic, mi);
}
static void *desvia(u32 a, u32 w, void *h, u32 *t) {
    u32 *o = (u32 *)(il2.base + a); if (a + 4 > il2.size || *o != w) { lg("sem atalho %x\n", (unsigned)a); return nullptr; }
    auto b = [](u32 *d, u32 *p) { return 0xea000000 | (((u32)d - (u32)p - 8) >> 2 & 0xffffff); };
    t[0] = w; t[1] = b(o + 1, t + 1); t[2] = 0xe51ff004; t[3] = (u32)h; *o = b(t + 2, o); return t;
}
void atalhos_por(u32 *t) {
    o_bal = (Fbal)desvia(0xe82f10, 0xe92d4ff0, (void *)h_bal, t); o_typ = (Ftyp)desvia(0x1a78974, 0xe92d48f0, (void *)h_typ, t + 4);
}
void atalhos_tipos(void *img) {
    std::unordered_map<std::string, int> v; u32 n = i2_image_get_class_count(img);
    for (u32 i = 0; i < n; i++) {
        void *k = (void *)i2_image_get_class(img, i); const char *ns = i2_class_get_namespace(k); if (strncmp(ns, "ABH.", 4) || i2_class_is_generic(k)) continue;
        std::string s = std::string(ns) + "." + i2_class_get_name(k); for (auto &c : s) c = tolower(c);
        if (v[s]++) { m_typ[s] = nullptr; continue; }
        if (strncmp(ns, "ABH.GameDatas.Battle.Skills", 27) && strncmp(ns, "ABH.Tutorial", 12)) continue;
        m_typ[s] = i2_type_get_object(i2_class_get_type(k));
    }
    lg("atalhos: %d tipos\n", (int)m_typ.size());
}
