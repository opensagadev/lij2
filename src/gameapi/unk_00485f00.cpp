// from lb1 gameapi/playeritems_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
extern f32 g_unk00e00e8c[4][2];
struct WORLDINFO_s;
struct GameObject_s;
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

struct NURAND_s;
extern NURAND_s GAMERAND;
float NuFloatRand(struct NURAND *rand);

f32 SeekLinearF(f32 current, f32 target, f32 step);

void FUN_00485f00(f32 step) {
    for (i32 i = 0; i < 4; i++) {
        if (g_unk00e00e8c[i][0] == g_unk00e00e8c[i][1]) {
            g_unk00e00e8c[i][0] = NuFloatRand((struct NURAND *)(((char *)&GAMERAND)));
        }
        g_unk00e00e8c[i][1] = SeekLinearF(g_unk00e00e8c[i][1], g_unk00e00e8c[i][0], step);
    }
}

struct GameObject_s;
