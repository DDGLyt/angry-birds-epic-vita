#include "engine.h"
#include <array>
static const i16 md[8][4] = {{2, 8, -2, -8}, {5, 17, -5, -17}, {9, 29, -9, -29}, {13, 42, -13, -42}, {18, 60, -18, -60}, {24, 80, -24, -80}, {33, 106, -33, -106}, {47, 183, -47, -183}};
static const i16 ds[8] = {3, 6, 11, 16, 23, 32, 41, 64};
static const i8 ea[16][8] = {{-3, -6, -9, -15, 2, 5, 8, 14}, {-3, -7, -10, -13, 2, 6, 9, 12}, {-2, -5, -8, -13, 1, 4, 7, 12}, {-2, -4, -6, -13, 1, 3, 5, 12}, {-3, -6, -8, -12, 2, 5, 7, 11}, {-3, -7, -9, -11, 2, 6, 8, 10}, {-4, -7, -8, -11, 3, 6, 7, 10}, {-3, -5, -8, -11, 2, 4, 7, 10}, {-2, -6, -8, -10, 1, 5, 7, 9}, {-2, -5, -8, -10, 1, 4, 7, 9}, {-2, -4, -8, -10, 1, 3, 7, 9}, {-2, -5, -7, -10, 1, 4, 6, 9}, {-3, -4, -7, -10, 2, 3, 6, 9}, {-1, -2, -3, -10, 0, 1, 2, 9}, {-4, -6, -8, -9, 3, 5, 7, 8}, {-3, -5, -7, -9, 2, 4, 6, 8}};
static inline int cl(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }
static void etc(const u8 *s, u8 (*o)[4]) {
    u32 hi = (u32)s[0] << 24 | s[1] << 16 | s[2] << 8 | s[3], lo = (u32)s[4] << 24 | s[5] << 16 | s[6] << 8 | s[7]; int c[2][3];
#define E4(v) ((v) * 17)
#define E5(v) ((v) << 3 | (v) >> 2)
#define IX(x, y) ((lo >> (x * 4 + y + 15) & 2) | (lo >> (x * 4 + y) & 1))
    if (!(hi & 2)) for (int i = 0; i < 3; i++) { c[0][i] = E4((s[i] >> 4)); c[1][i] = E4((s[i] & 15)); }
    else {
        int r = s[0] >> 3, g = s[1] >> 3, b = s[2] >> 3, dr = (s[0] & 7), dg = (s[1] & 7), db = (s[2] & 7); if (dr > 3) dr -= 8; if (dg > 3) dg -= 8; if (db > 3) db -= 8; int r2 = r + dr, g2 = g + dg, b2 = b + db;
        if (r2 < 0 || r2 > 31) {
            int a[3] = {E4(((s[0] >> 1 & 12) | (s[0] & 3))), E4((s[1] >> 4)), E4((s[1] & 15))}, q[3] = {E4((s[2] >> 4)), E4((s[2] & 15)), E4((s[3] >> 4))}, d = ds[(s[3] >> 1 & 6) | (s[3] & 1)]; int p[4][3]; for (int i = 0; i < 3; i++) { p[0][i] = a[i]; p[1][i] = cl(q[i] + d); p[2][i] = q[i]; p[3][i] = cl(q[i] - d); }
            for (int x = 0; x < 4; x++) for (int y = 0; y < 4; y++) { int k = IX(x, y); for (int i = 0; i < 3; i++) o[y * 4 + x][i] = p[k][i]; } return;
        }
        if (g2 < 0 || g2 > 31) {
            int a[3] = {E4((s[0] >> 3 & 15)), E4(((s[0] & 7) << 1 | (s[1] >> 4 & 1))), E4(((s[1] & 8) | (s[1] << 1 & 6) | s[2] >> 7))}, q[3] = {E4((s[2] >> 3 & 15)), E4(((s[2] & 7) << 1 | s[3] >> 7)), E4((s[3] >> 3 & 15))};
            int k0 = a[0] << 16 | a[1] << 8 | a[2], k1 = q[0] << 16 | q[1] << 8 | q[2], d = ds[(s[3] & 4) | (s[3] << 1 & 2) | (k0 >= k1)]; int p[4][3]; for (int i = 0; i < 3; i++) { p[0][i] = cl(a[i] + d); p[1][i] = cl(a[i] - d); p[2][i] = cl(q[i] + d); p[3][i] = cl(q[i] - d); }
            for (int x = 0; x < 4; x++) for (int y = 0; y < 4; y++) { int k = IX(x, y); for (int i = 0; i < 3; i++) o[y * 4 + x][i] = p[k][i]; } return;
        }
        if (b2 < 0 || b2 > 31) {
#define E6(v) ((v) << 2 | (v) >> 4)
#define E7(v) ((v) << 1 | (v) >> 6)
            int O[3] = {E6((s[0] >> 1 & 63)), E7(((s[0] & 1) << 6 | (s[1] >> 1 & 63))), E6(((s[1] & 1) << 5 | (s[2] & 24) | (s[2] << 1 & 6) | s[3] >> 7))};
            int H[3] = {E6(((s[3] >> 1 & 62) | (s[3] & 1))), E7((s[4] >> 1)), E6(((s[4] & 1) << 5 | s[5] >> 3))}, V[3] = {E6(((s[5] & 7) << 3 | s[6] >> 5)), E7(((s[6] & 31) << 2 | s[7] >> 6)), E6((s[7] & 63))};
            for (int y = 0; y < 4; y++) for (int x = 0; x < 4; x++) for (int i = 0; i < 3; i++) o[y * 4 + x][i] = cl((x * (H[i] - O[i]) + y * (V[i] - O[i]) + 4 * O[i] + 2) >> 2); return;
        }
        c[0][0] = E5(r); c[0][1] = E5(g); c[0][2] = E5(b); c[1][0] = E5(r2); c[1][1] = E5(g2); c[1][2] = E5(b2);
    }
    const i16 *t[2] = {md[hi >> 5 & 7], md[hi >> 2 & 7]}; bool fl = hi & 1; u8 pal[2][4][4];
    for (int j = 0; j < 2; j++) for (int k = 0; k < 4; k++) for (int i = 0; i < 3; i++) pal[j][k][i] = cl(c[j][i] + t[j][k]);
    for (int x = 0; x < 4; x++) for (int y = 0; y < 4; y++) memcpy(o[y * 4 + x], pal[fl ? y >> 1 : x >> 1][IX(x, y)], 4);
}
static void bc1(u8 (*p)[4], const u8 *al, u8 *o) {
    int mn[3] = {255, 255, 255}, mx[3] = {0, 0, 0}, av[3] = {0, 0, 0}, n = 0; for (int i = 0; i < 16; i++) { if (al && !al[i]) continue; n++; for (int k = 0; k < 3; k++) { int v = p[i][k]; if (v < mn[k]) mn[k] = v; if (v > mx[k]) mx[k] = v; av[k] += v; } }
    if (!n) { memset(o, 0, 8); return; }
    for (int k = 0; k < 3; k++) av[k] /= n;
    int rg = 0, bg = 0; for (int i = 0; i < 16; i++) { if (al && !al[i]) continue; int g = p[i][1] - av[1]; rg += (p[i][0] - av[0]) * g; bg += (p[i][2] - av[2]) * g; }
    if (rg < 0) std::swap(mn[0], mx[0]);
    if (bg < 0) std::swap(mn[2], mx[2]);
    if (mx[1] - mn[1] < 4) { int rb = 0; for (int i = 0; i < 16; i++) if (!al || al[i]) rb += (p[i][0] - av[0]) * (p[i][2] - av[2]); if ((rb < 0) != ((mx[0] - mn[0] < 0) != (mx[2] - mn[2] < 0))) std::swap(mn[2], mx[2]); }
    for (int k = 0; k < 3; k++) { int d = (mx[k] - mn[k]) / 16; mx[k] -= d; mn[k] += d; }
#define Q565(c) ((c[0] * 31 + 127) / 255 << 11 | (c[1] * 63 + 127) / 255 << 5 | (c[2] * 31 + 127) / 255)
    int a = Q565(mx), b = Q565(mn); if (a < b) { std::swap(a, b); for (int k = 0; k < 3; k++) std::swap(mn[k], mx[k]); }
    u32 ix = 0; if (a != b) { int d[3] = {mx[0] - mn[0], mx[1] - mn[1], mx[2] - mn[2]}, l = d[0] * d[0] + d[1] * d[1] + d[2] * d[2], base = mn[0] * d[0] + mn[1] * d[1] + mn[2] * d[2]; static const u8 mp[4] = {1, 3, 2, 0};
        int s1 = l / 6, s2 = l / 2, s3 = l * 5 / 6; for (int i = 15; i >= 0; i--) { int v = p[i][0] * d[0] + p[i][1] * d[1] + p[i][2] * d[2] - base; ix = ix << 2 | mp[(v > s1) + (v > s2) + (v > s3)]; } }
    o[0] = a; o[1] = a >> 8; o[2] = b; o[3] = b >> 8; memcpy(o + 4, &ix, 4);
}
static void bc4(const u8 *a, u8 *o) {
    int mn = 255, mx = 0; for (int i = 0; i < 16; i++) { if (a[i] < mn) mn = a[i]; if (a[i] > mx) mx = a[i]; }
    o[0] = mx; o[1] = mn; u64 b = 0; if (mx > mn) { int d = mx - mn; static const u8 mp[8] = {1, 7, 6, 5, 4, 3, 2, 0}; for (int i = 15; i >= 0; i--) b = b << 3 | mp[((a[i] - mn) * 7 + d / 2) / d]; }
    for (int i = 0; i < 6; i++) o[2 + i] = b >> (8 * i);
}
void etc2bc(const u8 *s, int w, int h, bool alpha, bool grey, u8 *dst, int y0, int y1) {
    int W = w / 4, H = h / 4, n = W < H ? W : H, bs = alpha ? 16 : 8; u32 mx[512], my[512]; s += y0 * W * bs;
    for (int i = 0; i < W || i < H; i++) { u32 r = 0; int k = i % n; for (int b = 0; 1 << b < n; b++) r |= (k >> b & 1) << (2 * b); my[i] = r + (i / n) * n * n; mx[i] = (r << 1) + (i / n) * n * n; }
    for (int y = y0; y < y1; y++) for (int x = 0; x < W; x++, s += bs) {
        u8 px[16][4], al[16], out[16]; const u8 *c = s; bool z = false;
        if (alpha) {
            c = s + 8; int b = s[0], m = s[1] >> 4; const i8 *t = ea[s[1] & 15]; u64 v = 0; for (int i = 2; i < 8; i++) v = v << 8 | s[i];
            int any = 0; for (int i = 0; i < 16; i++) { int k = v >> (45 - i * 3) & 7, q = cl(b + t[k] * m); al[(i & 3) * 4 + (i >> 2)] = q; any |= q; }
            z = !any; if (z) memset(out, 0, 16); else bc4(al, out);
        }
        if (!z) { etc(c, px); if (grey) for (auto &p : px) p[0] = p[1] = p[2] = (p[0] * 77 + p[1] * 151 + p[2] * 28) >> 8; bc1(px, alpha ? al : nullptr, out + bs - 8); }
        memcpy(dst + (mx[x] + my[y]) * bs, out, bs);
    }
}
#ifdef CENSO
size_t peso(Obj *o) {
    switch (o->cls) { case 28: return ((Tex *)o)->data.capacity(); case 43: { Msh *m = (Msh *)o; return m->v.capacity() * 12 + m->uv.capacity() * 8 + m->uv2.capacity() * 8 + m->col.capacity() * 4 + m->ix.capacity() * 2 + m->bw.capacity() * 32 + m->bind.capacity() * 48 + m->sub.capacity() * sizeof(Msh::Sub); } case 114: return sizeof(Mono) + ((Mono *)o)->raw.capacity(); case 1: return sizeof(GO); case 4: return sizeof(Tr); case 21: return sizeof(Mat) + 200; default: return 64; }
}
void mortos(); void censo(const char *w) { mortos(); std::map<int, std::array<size_t, 4>> t; for (auto &x : byid) { auto &q = t[x.second->cls]; q[0]++; q[1] += peso(x.second); if (x.second->loaded) q[2]++; if (x.second->f) q[3]++; } lg("[censo] %s\n", w); for (auto &x : t) if (x.second[1] > 200000) lg("[censo]   cls %d: %u objetos, %u KB, %u lidos, %u de ficheiro\n", x.first, (unsigned)x.second[0], (unsigned)(x.second[1] >> 10), (unsigned)x.second[2], (unsigned)x.second[3]); }
#endif
