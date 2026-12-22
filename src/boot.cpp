#include "engine.h"
#include "pak.h"
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/power.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <png.h>
#define DIR "ux0:data/epic/"
extern "C" { void lg_flush(); void lg_fim(void) __attribute__((noreturn)); }
static u32 *fb; static SceUID fbm = -1;
static void tela(const char *p) {
    if (!fb) { fbm = sceKernelAllocMemBlock("ecra", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, 0x200000, nullptr); if (fbm < 0 || sceKernelGetMemBlockBase(fbm, (void **)&fb) < 0) { fb = nullptr; return; } }
    memset(fb, 0, 0x200000); png_image im; memset(&im, 0, sizeof im); im.version = PNG_IMAGE_VERSION;
    if (png_image_begin_read_from_file(&im, p) && im.width == 960 && im.height == 544) { im.format = PNG_FORMAT_RGBA; png_image_finish_read(&im, nullptr, fb, 960 * 4, nullptr); }
    SceDisplayFrameBuf d = {sizeof d, fb, 960, 0, 960, 544}; sceDisplaySetFrameBuf(&d, SCE_DISPLAY_SETBUF_NEXTFRAME); sceDisplayWaitVblankStart();
}
static void barra(float k) { if (!fb) return; for (int y = 440; y < 464; y++) for (int x = 180; x < 780; x++) { bool b = y < 443 || y > 460 || x < 183 || x > 776; fb[y * 960 + x] = b ? 0xffffffff : x < 183 + 594 * k ? 0xff3cc8ff : 0xff402010; } }
void etapa(int n, const char *s) { lg("[etapa %d] %s, %u ms\n", n, s, (unsigned)(now_us64() / 1000)); lg_flush(); if (n < 10) barra(n / 12.f); }
extern "C" void lg_fim(void) {
    lg_flush(); if (fb) { for (int y = 440; y < 464; y++) for (int x = 180; x < 780; x++) fb[y * 960 + x] = 0xff2020e0; SceDisplayFrameBuf d = {sizeof d, fb, 960, 0, 960, 544}; sceDisplaySetFrameBuf(&d, SCE_DISPLAY_SETBUF_NEXTFRAME); sceKernelDelayThread(6000000); }
    sceKernelExitProcess(1); for (;;) ;
}
static void sair(const char *p) {
    lg("sair %s\n", p); lg_flush(); tela(p); SceCtrlData c; do { sceCtrlPeekBufferPositive(0, &c, 1); sceDisplayWaitVblankStart(); } while (c.buttons & SCE_CTRL_CROSS); do { sceCtrlPeekBufferPositive(0, &c, 1); sceDisplayWaitVblankStart(); } while (!(c.buttons & SCE_CTRL_CROSS)); sceKernelExitProcess(0);
}
static bool igual(const char *p, u32 n) { SceIoStat s; return sceIoGetstat(p, &s) >= 0 && s.st_size == n; }
void boot() {
    scePowerSetArmClockFrequency(444); scePowerSetBusClockFrequency(222); scePowerSetGpuClockFrequency(222); scePowerSetGpuXbarClockFrequency(166);
    SceIoStat st; if (sceIoGetstat(DIR "base.apk", &st) < 0) sair("app0:falta.png");
    u64 t = now_us64(); const ZEnt *z; if (!pak_open(DIR "base.apk") || !(z = apk.find("lib/armeabi-v7a/libil2cpp.so")) || z->usz != 37673632) sair("app0:invalido.png"); lg("apk aberto em %d ms\n", (int)((now_us64() - t) / 1000));
    if (!so_can()) sair("app0:plugin.png"); so_falhas();
    std::vector<std::pair<std::string, std::string>> fs; u64 tot = 0, fez = 0; static const std::string pre = "assets/bin/Data/Managed/";
    auto quer = [&](const std::string &n, const std::string &d) { const ZEnt *e = apk.find(n); if (!igual(d.c_str(), e->usz)) { fs.push_back({n, d}); tot += e->usz; } };
    quer("lib/armeabi-v7a/libil2cpp.so", DIR "libil2cpp.so"); std::vector<std::string> ns; for (auto &k : apk.e) if (!k.first.compare(0, pre.size(), pre)) ns.push_back(k.first); for (auto &n : ns) quer(n, DIR "Data/Managed/" + n.substr(pre.size()));
    if (!fs.empty()) {
        tela("app0:preparar.png"); barra(0);
        for (auto &f : fs) {
            for (size_t i = sizeof DIR - 1; (i = f.second.find('/', i)) != std::string::npos; i++) sceIoMkdir(f.second.substr(0, i).c_str(), 0777);
            std::string tmp = f.second + ".tmp"; if (!apk.extract(f.first, tmp.c_str(), [&](u32 k) { fez += k; barra((float)fez / tot); }) || !igual(tmp.c_str(), apk.find(f.first)->usz)) { sceIoRemove(tmp.c_str()); sair("app0:espaco.png"); }
            sceIoRemove(f.second.c_str()); sceIoRename(tmp.c_str(), f.second.c_str()); lg("preparado %s\n", f.second.c_str());
        }
    }
    tela("app0:carregar.png"); barra(0); etapa(1, "ficheiros prontos");
}
