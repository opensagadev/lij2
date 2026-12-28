// from lb1 batman/powerup_unk.cpp

#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <string.h>
extern f32 g_unk0093e5b4;
extern f32 g_unk0093e5bc;
extern struct nuvec_s g_unk00f08050;

struct Unk0048d210Obj {
    char pad0[0x100];
    f32 f100;
    char pad104[0x148 - 0x104];
    u32 flags148;
    char pad14c[4];
    char special150[4];
};

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

static i32 FUN_008bb1b0(Unk0048d210Obj *o) {
    nuvec_s v;
    v.x = (1.0f - o->f100 / g_unk0093e5b4) * g_unk0093e5bc;
    if (v.x > 0.0f) {
        numtx_s m = *(numtx_s *)o;
        v.z = v.x;
        v.y = v.x;
        NuMtxPreScale(&m, &v);
        if (NuSpecialDrawAt((nuhspecial_s *)o->special150, &m)) {
            o->flags148 |= 0x600;
        }
    }
    return 0;
}

void AddOffsetToVec80(char *obj) {
    struct nuvec_s *v = (struct nuvec_s *)(obj + 0x80);
    NuVecAdd(v, &g_unk00f08050, v);
}

struct numtx_s;
void AddOffsetToVec80(char *obj);
