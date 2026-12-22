#include "../src/pak.h"
#include "../src/classes.h"
#include <stdarg.h>
#include <stdio.h>
#include <time.h>
extern "C" void lg(const char *f, ...) { va_list v; va_start(v, f); vprintf(f, v); va_end(v); }
Obj *resolve(SFile *, int, i64) { return nullptr; }
bool apk_bundle(Bundle *b, const std::string &n);
int main(int c, char **a) {
    setvbuf(stdout, 0, _IONBF, 0); clock_t t0 = clock(); if (!pak_open(a[1])) return 1;
    std::map<int, std::array<int, 3>> st; std::vector<SFile *> fs; std::vector<u8> buf;
    std::vector<Bundle *> all{&game};
    for (auto &z : apk.e) if (z.first.find(".assetbundle") != std::string::npos) { auto *b = new Bundle; if (apk_bundle(b, z.first)) all.push_back(b); else printf("mau %s\n", z.first.c_str()); }
    for (auto *b : all) for (auto &n : b->nodes) if (n.flags & 4) { auto *f = b->file(n.name); if (f) fs.push_back(f); else printf("sem %s\n", n.name.c_str()); }
    if (auto *d = any_file("Library/unity default resources")) fs.push_back(d);
    for (auto *f : fs) for (auto &o : f->objs) {
        int k = f->types[o.type].cls; if (!f->read(o, buf)) { printf("le %s\n", f->name.c_str()); return 2; }
        Rd r{buf.data(), buf.data(), buf.data() + buf.size(), f, false}; bool kn = true;
        switch (k) {
#define X(id, n) case id: { static N_##n v; v = N_##n(); rd(r, v); break; }
            NATIVE_CLASSES(X)
#undef X
            default: kn = false;
        }
        auto &s = st[k]; if (!kn) s[2]++; else if (r.bad || r.e - r.p >= 4 || r.p > r.e) { if (s[1]++ < 2) printf("cls %d pid %lld %s: lido %d de %d%s\n", k, (long long)o.pid, f->name.c_str(), (int)(r.p - r.b), (int)buf.size(), r.bad ? " MAU" : ""); } else s[0]++;
    }
    for (auto &s : st) printf("%d: ok %d mau %d ign %d\n", s.first, s.second[0], s.second[1], s.second[2]);
    printf("%d ficheiros, %d bundles, %ld ms\n", (int)fs.size(), (int)all.size(), (clock() - t0) * 1000 / CLOCKS_PER_SEC);
}
