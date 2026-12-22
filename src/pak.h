#pragma once
#include "base.h"
struct Src { virtual ~Src() {} virtual bool read(u64 off, void *d, u32 n) = 0; };
struct MemSrc : Src { std::vector<u8> v; const u8 *p; u32 n; bool read(u64 o, void *d, u32 k) override { if (o + k > n) return false; memcpy(d, p + o, k); return true; } };
struct ZEnt { u32 meth, csz, usz; u64 off; };
#include <functional>
struct Zip { std::unordered_map<std::string, ZEnt> e; bool open(const char *path); bool load(const std::string &n, std::vector<u8> &out); bool extract(const std::string &n, const char *dst, const std::function<void(u32)> &pr = nullptr); const ZEnt *find(const std::string &n); bool read(u64 o, void *d, u32 n); };
extern Zip apk;
struct ObjInfo { i64 pid; u64 off; u32 size; u16 type; Obj *o; };
struct TypeInfo { i32 cls; i16 script; };
struct Bundle;
struct SFile {
    std::string name; Bundle *b; u64 base; u64 data; std::vector<TypeInfo> types; std::vector<ObjInfo> objs; std::vector<std::pair<i32, i64>> scripts; std::vector<std::string> ext; std::vector<SFile *> extf; int scene = -1;
    ObjInfo *find(i64 pid);
    bool read(const ObjInfo &o, std::vector<u8> &buf);
};
struct Node { std::string name; u64 off, size; u32 flags; };
struct Bundle {
    Src *s; u64 base; struct Blk { u64 co, uo; u32 c, u; u16 fl; }; std::vector<Blk> bl; std::vector<Node> nodes; std::unordered_map<std::string, SFile *> files; int id; std::vector<std::vector<u8>> big;
    bool open(Src *s, u64 base); bool read(u64 off, void *d, u32 n); SFile *file(const std::string &n); Node *node(const std::string &n);
};
extern Bundle game; extern std::vector<Bundle *> bundles;
bool stream_read(SFile *from, const std::string &path, u64 off, void *d, u32 n);
SFile *any_file(const std::string &name);
bool pak_open(const char *apkpath);
int lzmadec(const u8 *in, u32 n, u8 *out, u32 cap);
int lz4dec(const u8 *s, int n, u8 *d, int cap);
bool apk_bundle(Bundle *b, const std::string &n);
