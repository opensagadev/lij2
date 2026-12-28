// from lb1 batman/unk_00418d80.cpp

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stdlib.h>
#include <string.h>
static i32 NuAngSubInline(i32 a, i32 b);

struct GameObject_s;
struct GameObject_s;
i32 RotDiff(u16 current, u16 target);

struct Unk00419f90Obj {
    u8 pad00[0x64 - 0x0];
    u16 f246;
    u8 pad66[0x706 - 0x66];
    u16 f896;
    u8 pad708[0x800 - 0x708];
    f32 f988;
    f32 f98c;
    u8 pad808[0x810 - 0x808];
    f32 f998;
    u8 pad814[0x851 - 0x814];
    u8 f9d9;
    u8 pad852[0x9db - 0x852];
    signed char f9db;
    u8 pad9dc[0x1a59 - 0x9dc];
    u8 f1325;
};

struct GameObject_s;

i32 FUN_0045a160(GameObject_s *o_) {
    Unk00419f90Obj *o = (Unk00419f90Obj *)o_;
    if (o->f1325 != 0) {
        u16 a = o->f896;
        u16 b = o->f246;
        i32 d = RotDiff(a, b);
        signed char t = o->f9db;
        f64 k = (f64)0.8f;
        i32 r = abs(d) < 0x4000;
        if (t == 0x2a && o->f98c < o->f998 * k) {
            r = 1 - r;
        } else if (o->f9db == 0x4b && o->f9d9 == 2 && o->f988 < k) {
            r = 1 - r;
        }
        return r;
    }
    return 0;
}
