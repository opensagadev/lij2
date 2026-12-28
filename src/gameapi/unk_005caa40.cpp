// from lb1 gameapi/unk_005caa40.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numath_types.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZBUILDIT_s {
    char name[0x10];
    // 0x00
    void *parts;
    // 0x10
    void *p14;
    // 0x14
    void *p18;
    // 0x18
    nuvec_s v1c;
    // 0x1c
    nuvec_s start_position;
    // 0x28
    nuvec_s position;
    // 0x34
    f32 bounds_radius;
    u8 pad44[0x4c - 0x44];
    // 0x48
    f32 f4c;
    // 0x4c
    f32 f50;
    // 0x50
    f32 f54;
    // 0x54
    i16 s58;
    // 0x58
    u16 completion_score;
    // 0x5a
    i16 s5c;
    // 0x5c
    i16 s5e;
    // 0x5e
    nuvec_s v60;
    // 0x60
    f32 f6c;
    // 0x6c
    u8 anim_object_count;
    // 0x70
    u8 build_state;
    // 0x71, 2 = complete
    u8 b72;
    // 0x72
    u8 built_object_count;
    // 0x73
    u8 b74;
    // 0x74
    u8 b75;

    // 0x75

    union {
        struct {
            u8 b76_0 : 1;
            u8 turn_off_when_complete : 1; // 0x76 bit 1
        };

        u16 flags76; // 0x76
    };

    i16 s78;
    // 0x78
    i16 room_index;
    // 0x7a
    i16 s7c;
    // 0x7c
    u16 active : 1;
    // 0x7e
    u16 visible : 1;
    // 0x7e bit 1
    u16 b2 : 1;
    // 0x7e bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    // 0x7e bit 7, s7c needs resolving in PostLoad
    u16 b8 : 1;
    u16 b9 : 1;
    u8 pad80[0xd0 - 0x80];
    // 0x40
    f32 step_timer;
    // 0x44
    f32 step_duration; // 0x7e bit 9
} GIZBUILDIT;

GIZBUILDIT *FUN_005cae80(WORLDINFO_s *world);

extern WORLDINFO_s *WORLD;
extern "C" {
    void NuRndrStartReflectionRender(i32 value);
    void NuRndrEndReflectionRender(void);
}

f32 GizBuildItMul(GameObject_s *player);

struct nuvec_s;

struct Unk5cc900Obj {
    u8 pad00[0x1e - 0x0];
    u8 b16;
};

i32 FUN_008d2930(Unk5cc900Obj *obj) {
    if (obj->b16 != 0) {
        return 0;
    }
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    return FUN_005cae80(WorldInfo_CurrentlyActive()) != NULL;
}

void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GameObject_s *player) {
    buildit->step_duration = 0.3f;
    if (player != NULL) {
        buildit->step_duration /= GizBuildItMul(player);
    }
    buildit->step_timer = buildit->step_duration;
}
