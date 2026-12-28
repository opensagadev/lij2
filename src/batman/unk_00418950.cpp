// from lb1 batman/hub_unk.cpp

#include "../gameapi/addpart_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/menu_unk.h"
#include "../gameapi/rtlhelper_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nucore/nupad.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numath.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/vuvec_unk.h"
#include "adaptivedifficulty_unk.h"
#include "leveldata_unk.h"
#include "pcsettings_unk.h"
#include "worldinfo_unk.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct __declspec(align(16)) NUVEC4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    void NormaliseXYZ();
};

struct Vec4FromVec3 {
    f32 x, y, z, w;
    Vec4FromVec3 *Set(f32 *v);
};

Vec4FromVec3 *Vec4FromVec3::Set(f32 *v) {
    f32 b = v[1];
    f32 c = v[2];
    x = v[0];
    y = b;
    z = c;
    w = 1.0f;
    return this;
}

struct Vec4Rot_492b00 {
    f32 x, y, z, w;
    Vec4Rot_492b00 *Rot(const Vec4Rot_492b00 *o);
};

inline Vec4Rot_492b00 *Vec4Rot_492b00::Rot(const Vec4Rot_492b00 *o) {
    f32 a = o->y;
    f32 b = o->z;
    f32 c = o->w;
    x = o->x;
    y = a;
    z = b;
    w = c;
    return this;
}

inline void NUVEC4::NormaliseXYZ() {
    NuVec4NormInline(&x, &x);
}
