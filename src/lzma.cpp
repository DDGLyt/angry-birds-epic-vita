#include "base.h"
struct Rc { const u8 *p, *e; u32 range, code; inline void norm() { if (range < (1u << 24)) { range <<= 8; code = code << 8 | (p < e ? *p++ : 0); } } };
static inline u32 bit(Rc &r, u16 &pr) { u32 b = (r.range >> 11) * pr, v; if (r.code < b) { pr += (2048 - pr) >> 5; r.range = b; v = 0; } else { pr -= pr >> 5; r.code -= b; r.range -= b; v = 1; } r.norm(); return v; }
static inline u32 tree(Rc &r, u16 *p, int n) { u32 m = 1; for (int i = 0; i < n; i++) m = m << 1 | bit(r, p[m]); return m - (1u << n); }
static inline u32 rtree(Rc &r, u16 *p, int n) { u32 m = 1, s = 0; for (int i = 0; i < n; i++) { u32 b = bit(r, p[m]); m = m << 1 | b; s |= b << i; } return s; }
struct Len { u16 c, c2, lo[16][8], mid[16][8], hi[256]; u32 dec(Rc &r, u32 ps) { if (!bit(r, c)) return tree(r, lo[ps], 3); if (!bit(r, c2)) return 8 + tree(r, mid[ps], 3); return 16 + tree(r, hi, 8); } };
struct LzSt { u16 lit[0x300 << 4], ma[12][16], rep[12], g0[12], g1[12], g2[12], l0[12][16], slot[4][64], sp[128], al[16]; Len ln, rl; };
int lzmadec(const u8 *in, u32 n, u8 *out, u32 cap) {
    if (n < 10) return -1;
    u32 d = in[0]; if (d >= 225) return -1; u32 lc = d % 9, lp = d / 9 % 5, pb = d / 45; if (lc + lp > 4) return -1;
    LzSt *s = new LzSt; for (u16 *q = (u16 *)s; q < (u16 *)(s + 1); q++) *q = 1024;
    Rc r{in + 10, in + n, 0xffffffff, (u32)in[6] << 24 | in[7] << 16 | in[8] << 8 | in[9]}; u32 st = 0, r0 = 0, r1 = 0, r2 = 0, r3 = 0, o = 0; int res = -1;
    for (;;) {
        if (o >= cap) { res = o; break; }
        u32 ps = o & ((1 << pb) - 1);
        if (!bit(r, s->ma[st][ps])) {
            u32 pv = o ? out[o - 1] : 0, m = 1; u16 *p = s->lit + 0x300 * (((o & ((1 << lp) - 1)) << lc) + (pv >> (8 - lc)));
            if (st >= 7) { u32 mb = out[o - r0 - 1]; do { u32 b = mb >> 7 & 1; mb <<= 1; u32 v = bit(r, p[((1 + b) << 8) + m]); m = m << 1 | v; if (b != v) break; } while (m < 0x100); }
            while (m < 0x100) m = m << 1 | bit(r, p[m]);
            out[o++] = m; st = st < 4 ? 0 : st < 10 ? st - 3 : st - 6; continue;
        }
        u32 len;
        if (bit(r, s->rep[st])) {
            if (!o) break;
            if (!bit(r, s->g0[st])) { if (!bit(r, s->l0[st][ps])) { st = st < 7 ? 9 : 11; out[o] = out[o - r0 - 1]; o++; continue; } }
            else { u32 t; if (!bit(r, s->g1[st])) t = r1; else { if (!bit(r, s->g2[st])) t = r2; else { t = r3; r3 = r2; } r2 = r1; } r1 = r0; r0 = t; }
            len = s->rl.dec(r, ps); st = st < 7 ? 8 : 11;
        } else {
            r3 = r2; r2 = r1; r1 = r0; len = s->ln.dec(r, ps); st = st < 7 ? 7 : 10; u32 ls = len > 3 ? 3 : len, sl = tree(r, s->slot[ls], 6);
            if (sl < 4) r0 = sl; else {
                int nb = (sl >> 1) - 1; r0 = (2 | (sl & 1)) << nb;
                if (sl < 14) r0 += rtree(r, s->sp + r0 - sl, nb);
                else { u32 v = 0; for (int i = 0; i < nb - 4; i++) { r.range >>= 1; u32 t; r.code -= r.range; t = 0 - (r.code >> 31); r.code += r.range & t; v = (v << 1) + t + 1; r.norm(); } r0 += v << 4; r0 += rtree(r, s->al, 4); }
            }
            if (r0 == 0xffffffff) { res = o; break; }
        }
        len += 2; if (r0 >= o || o + len > cap) { if (r0 >= o) break; len = cap - o; }
        for (const u8 *m = out + o - r0 - 1; len--; o++) out[o] = *m++;
    }
    delete s; return res;
}
