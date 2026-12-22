#include "engine.h"
#include <psp2/touch.h>
#include <psp2/ctrl.h>
struct Fake { int f0, f1; float x, y; }; static std::vector<Fake> fk; static bool fkr;
void input_update() {
    static bool init; if (!init) { init = true; sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT, SCE_TOUCH_SAMPLING_STATE_START); }
#if defined LIMITE || defined TOQUES
    if (!fkr) { fkr = true; FILE *f = fopen("ux0:data/epic/toques.txt", "r"); if (f) { Fake k; while (fscanf(f, "%d %d %f %f", &k.f0, &k.f1, &k.x, &k.y) == 4) fk.push_back(k); fclose(f); } }
#endif
    SceTouchData d{}; sceTouchPeek(SCE_TOUCH_PORT_FRONT, &d, 1); for (size_t i = 0; i < touches.size();) if (touches[i].phase >= 3) touches.erase(touches.begin() + i); else { touches[i].phase |= 16; i++; }
    struct R { int id; float x, y; }; std::vector<R> r; for (u32 i = 0; i < d.reportNum && i < 5; i++) r.push_back({d.report[i].id, d.report[i].x * .5f, 543 - d.report[i].y * .5f}); for (auto &k : fk) if (tim.frame >= k.f0 && tim.frame <= k.f1) r.push_back({200, k.x, 543 - k.y});
    for (auto &q : r) { TouchS *t = nullptr; for (auto &x : touches) if (x.id == q.id) t = &x; if (!t) {
#if defined LIMITE || defined TOQUES
        lg("[toque] %d %.0f %.0f q%d\n", q.id, q.x, q.y, tim.frame);
#endif
        touches.push_back({q.id, q.x, q.y, q.x, q.y, 0}); continue; } t->px = t->x; t->py = t->y; t->x = q.x; t->y = q.y; t->phase = q.x != t->px || q.y != t->py ? 1 : 2; }
    for (auto &t : touches) if (t.phase & 16) { t.phase = 3; t.px = t.x; t.py = t.y; }
    SceCtrlData c{}; sceCtrlPeekBufferPositive(0, &c, 1); bool b = c.buttons & (SCE_CTRL_CIRCLE | SCE_CTRL_START); backdown = b && !backkey; backkey = b;
}
