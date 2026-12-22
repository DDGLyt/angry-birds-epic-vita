#pragma once
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include <functional>
#include <algorithm>
typedef uint8_t u8; typedef int8_t i8; typedef uint16_t u16; typedef int16_t i16; typedef uint32_t u32; typedef int32_t i32; typedef uint64_t u64; typedef int64_t i64;
extern "C" void lg(const char *f, ...);
struct V2 { float x, y; };
struct V3 { float x, y, z; };
struct V4 { float x, y, z, w; };
struct Q4 { float x, y, z, w; };
struct Col { float r, g, b, a; };
struct M4 { float m[16]; };
struct Rect { float x, y, w, h; };
struct Obj; struct SFile;
Obj *resolve(SFile *f, int fid, i64 pid);
struct Rd {
    const u8 *b, *p, *e; SFile *f; bool bad;
    void al() { p = b + ((p - b + 3) & ~3); }
    bool ok(size_t n) { if ((size_t)(e - p) < n || p > e) { bad = true; p = e; return false; } return true; }
};
template<class T> inline void rdp(Rd &r, T &v) { if (r.ok(sizeof(T))) { memcpy(&v, r.p, sizeof(T)); r.p += sizeof(T); } }
#define RP(T) inline void rd(Rd &r, T &v) { rdp(r, v); }
RP(u8) RP(i8) RP(u16) RP(i16) RP(u32) RP(i32) RP(u64) RP(i64) RP(float) RP(double) RP(V2) RP(V3) RP(V4) RP(Q4) RP(Col) RP(M4)
inline void rd(Rd &r, Obj *&v) { i32 f = 0; i64 p = 0; rdp(r, f); rdp(r, p); v = p ? resolve(r.f, f, p) : nullptr; }
inline void rd(Rd &r, std::string &s) { u32 n = 0; rdp(r, n); if (r.ok(n)) { s.assign((const char *)r.p, n); r.p += n; } r.al(); }
template<class T> struct isp { static const bool v = false; };
#define IP(T) template<> struct isp<T> { static const bool v = true; };
IP(u8) IP(i8) IP(u16) IP(i16) IP(u32) IP(i32) IP(u64) IP(i64) IP(float) IP(double) IP(V2) IP(V3) IP(V4) IP(Q4) IP(Col) IP(M4)
template<class T> void rd(Rd &r, std::vector<T> &v) {
    u32 n = 0; rdp(r, n); if (n > (size_t)(r.e - r.p)) { r.bad = true; r.p = r.e; return; }
    v.clear();
    if constexpr (isp<T>::v) { if (r.ok(n * sizeof(T))) { v.resize(n); if (n) memcpy((void *)v.data(), r.p, n * sizeof(T)); r.p += n * sizeof(T); } }
    else { v.resize(n); for (u32 i = 0; i < n && !r.bad; i++) { rd(r, v[i]); if constexpr (std::is_same<T, std::string>::value) r.al(); } }
}
template<class F> void refs(Obj *&o, F &f) { f(o); }
template<class T, class F> void refs(std::vector<T> &v, F &f) { for (auto &x : v) refs(x, f); }
