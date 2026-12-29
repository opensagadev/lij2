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

struct PupPickupView {
    u8 pad00[0x3c];
    char position[14];
    u8 pad16[0x40];
    unsigned char model_variant;
};

void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object, int flags);

u8 CoinTab[4] = {0, 1, 2, 3};

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position, i32 type_index, i32 model_variant, GameObject_s *object, i32 ignored);

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *pos, i32 type, i32 variant, GameObject_s *object, i32 flags);

void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object, int flags) {
    GizmoPickup_CollectCoin((WORLDINFO_s *)world, (nuvec_s *)&pickup->position, type, pickup->model_variant, (GameObject_s *)object, flags);
}

void MakePartVector(nuvec_s *out, nuvec_s *a, f32 f);

void FUN_0048e780(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime, f32 scale, i32 unused);

void FUN_0048e780(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime, f32 scale, i32 unused);

void FUN_008c0ba0(unsigned char *counts, int a2, int a3, float f4, float f5, float f6) {
    for (int i = 0; i < 4; i++) {
        int idx = ((u8 **)GizmoPickupSys)[1][i];
        for (int j = 0; j < counts[idx]; j++) {
            nuvec_s v;
            MakePartVector(&v, (nuvec_s *)a2, f4);
            ((void (*)(int, int, nuvec_s *, float, float, int))FUN_0048e780)(idx, a3, &v, f5, f6, 1);
        }
    }
}
