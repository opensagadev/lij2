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
extern f32 FRAMETIME;
f32 FUN_004dbdd0(i32 index);

// from saga-pc legogame/gizmopickup.cpp (PowerUp_UpdateMsg)
static void FUN_00871240(void *message) {
    *(u16 *)((char *)message + 0xe2) = (u16)(i32)(*(u16 *)((char *)message + 0xe2) + 16384.0 * FRAMETIME);
    if (*(i8 *)((char *)message + 0x101) == 0 || *(i8 *)((char *)message + 0x101) == 1) {
        *(f32 *)((char *)message + 0x8c) = FUN_004dbdd0(*(i8 *)((char *)message + 0x101)) + STATSPOSY;
    }
}
