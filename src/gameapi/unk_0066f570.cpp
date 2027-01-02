// from lb1 gameapi/unk_0066f570.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct EDGIZSHADOW_s {
    nuvec_s direction; // 0x00
    f32 f0c;           // 0x0c
    f32 f10;           // 0x10
    f32 f14;           // 0x14
    f32 f18;           // 0x18
    f32 f1c;           // 0x1c
    f32 f20;           // 0x20
    f32 f24;           // 0x24
    f32 f28;           // 0x28
    f32 f2c;           // 0x2c
    f32 f30;           // 0x30
    f32 f34;           // 0x34
    i32 preset;        // 0x38
} EDGIZSHADOW;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" char EdFileReadChar(void);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);

void edGizShadow_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    AddGizmo(gizmo_sys, type_id, NULL, &world->shadow_editor);
}

// The body of edGizShadow_SetPreset: ReserveBufferSpace inlines it, Load calls
// the out-of-line function.
static __forceinline void SetPresetInl(EDGIZSHADOW *shadow, i32 preset) {
    switch (preset) {
        case 0:
            shadow->preset = 0;
            break;
        case 1:
            shadow->f10 = 2.0f;
            shadow->f14 = 0.5f;
            shadow->f18 = 0.0001f;
            shadow->f1c = 0.0005f;
            shadow->f20 = 20.0f;
            shadow->f24 = 15.0f;
            shadow->f28 = 1.2f;
            shadow->f2c = 0.48f;
            shadow->f30 = 0.0f;
            shadow->f34 = -0.5f;
            shadow->f0c = 0.4f;
            shadow->preset = 1;
            break;
        case 2:
            shadow->f10 = 2.0f;
            shadow->f14 = 0.1f;
            shadow->f18 = 0.0005f;
            shadow->f1c = 0.01f;
            shadow->f20 = 25.0f;
            shadow->f24 = 15.0f;
            shadow->f28 = 0.5f;
            shadow->f2c = 0.0f;
            shadow->f30 = 0.5f;
            shadow->f34 = -15.0f;
            shadow->f0c = 0.4f;
            shadow->preset = 2;
            break;
    }
}

// from saga-pc legoapi/edgizshadow.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileReadNuVec(NUVEC *out);
extern "C" char EdFileReadChar(void);
struct WORLDINFO_sTcs;

typedef struct edgizshadow_s {
    // size 0x38
    NUVEC direction;
    f32 secondary_strength; // 0xc
    f32 secondary_spread;   // 0x10
    f32 secondary_falloff;  // 0x14
    f32 shadow_bias;        // 0x18
    f32 shadow_softness;    // 0x1c
    f32 shadow_distance;    // 0x20
    u8 pad24[0x4];
    f32 coefficient_0; // 0x28
    f32 coefficient_1; // 0x2c
    f32 coefficient_2; // 0x30
    f32 height_offset; // 0x34
    u8 pad38[0x4];
    i32 preset; // 0x3c
} EDGIZSHADOWTcs;

struct area_data_s;
#pragma pack(push, 1)
#pragma pack(pop)

enum AREA_FLAGS {
    AREAFLAG_VEHICLE_AREA = 0x1,                                            /* vehicle_area */
    AREAFLAG_ENDING_AREA = 0x2,                                             /* ending_area */
    AREAFLAG_BONUS_AREA = 0x4,                                              /* bonus_area */
    AREAFLAG_SINGLE_BUFFER = 0x8,                                           /* single_buffer */
    AREAFLAG_MINIKIT = 0x10,                                                /* minikit */
    AREAFLAG_TEST_AREA = 0x20,                                              /* test_area */
    AREAFLAG_HUB_AREA = 0x40,                                               /* hub_area */
    AREAFLAG_NO_CHARACTER_COLLISION = 0x80,                                 /* nocharactercollision(s), no_character_collision(s) */
    AREAFLAG_SUPER_BONUS = 0x100,                                           /* the bit super_bonus_area adds to AREAFLAG_BONUS_AREA */
    AREAFLAG_SUPER_BONUS_AREA = AREAFLAG_SUPER_BONUS | AREAFLAG_BONUS_AREA, /* super_bonus_area */
    AREAFLAG_NOPICKUPGRAVITY = 0x200,                                       /* nopickupgravity */
    AREAFLAG_OVERRIDE_THINGS_SCENE = 0x400,                                 /* override_things_scene */
    AREAFLAG_NO_GOLD_BRICK = 0x800,                                         /* no_gold_brick */
    AREAFLAG_NO_FREEPLAY = 0x1000,                                          /* no_freeplay */
    AREAFLAG_NO_COMPLETION_POINTS = 0x2000                                  /* no_completion_points */
};

typedef struct area_data_s {
    u8 pad00[0xc0];
    u16 flags; // 0xc0
    u8 padc2[0x22];
} AREA_DATA;

struct edgizshadow_s;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x134];
    struct area_data_s *area; // 0x134
    u8 pad138[0x3ca4];
    struct edgizshadow_s *shadow_editor; // 0x3ddc
    u8 pad3de0[0x135c];
} WORLDINFO;

static void saga_fn_Shadow_ApplyPreset(EDGIZSHADOWTcs *shadow, i32 preset) {
    switch (preset) {
        case 0:
            shadow->preset = 0;
            break;
        case 1:
            shadow->preset = 1;
            shadow->secondary_spread = 2.0f;
            shadow->secondary_falloff = 0.1f;
            shadow->shadow_bias = 0.0005f;
            shadow->shadow_softness = 0.01f;
            shadow->shadow_distance = 6.0f;
            shadow->coefficient_0 = 1.3f;
            shadow->coefficient_1 = 0.0f;
            shadow->coefficient_2 = 0.75f;
            shadow->height_offset = -2.0f;
            break;
        case 2:
            shadow->preset = 2;
            shadow->secondary_spread = 2.0f;
            shadow->secondary_falloff = 0.1f;
            shadow->shadow_bias = 0.0005f;
            shadow->shadow_softness = 0.01f;
            shadow->shadow_distance = 25.0f;
            shadow->coefficient_0 = 0.5f;
            shadow->coefficient_1 = 0.0f;
            shadow->coefficient_2 = 0.5f;
            shadow->height_offset = -15.0f;
            break;
    }
}

i32 Shadow_Load(void *world_ptr, void *dataTcs) {
    WORLDINFO *worldTcs = (WORLDINFO *)world_ptr;
    EDGIZSHADOWTcs *shadow;
    i32 version;
    i32 count;
    i32 record;
    if (worldTcs == NULL || worldTcs->shadow_editor == NULL) {
        return 0;
    }
    shadow = worldTcs->shadow_editor;
    version = EdFileReadChar();
    count = EdFileReadChar();
    for (record = 0; record < count; ++record) {
        EdFileReadNuVec(&shadow->direction);
        shadow->secondary_strength = EdFileReadFloat();
        if (version >= 2) {
            shadow->secondary_spread = EdFileReadFloat();
            shadow->secondary_falloff = EdFileReadFloat();
        } else {
            shadow->secondary_spread = 2.0f;
            shadow->secondary_falloff = 0.5f;
        }
        if (version >= 3) {
            shadow->shadow_bias = EdFileReadFloat();
            shadow->shadow_softness = EdFileReadFloat();
        } else {
            shadow->shadow_bias = 0.0005f;
            shadow->shadow_softness = 0.01f;
        }
        if (version >= 4) {
            shadow->shadow_distance = EdFileReadFloat();
        } else {
            shadow->shadow_distance = 22.0f;
        }
        if (version >= 5) {
            (void)EdFileReadFloat();
            (void)EdFileReadFloat();
        }
        if (version >= 6) {
            shadow->coefficient_0 = EdFileReadFloat();
            shadow->coefficient_1 = EdFileReadFloat();
            shadow->coefficient_2 = EdFileReadFloat();
        }
        if (version >= 7) {
            shadow->height_offset = EdFileReadFloat();
        }
        if (version >= 8) {
            shadow->preset = EdFileReadInt();
        } else if (worldTcs->area != NULL) {
            shadow->preset = (worldTcs->area->flags & AREAFLAG_VEHICLE_AREA) ? 2 : 1;
        }
        saga_fn_Shadow_ApplyPreset(shadow, shadow->preset);
    }
    return 1;
}

void *edGizShadow_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->shadow_editor = (EDGIZSHADOW *)world->buf104.void_ptr;
    world->buf104.addr += sizeof(EDGIZSHADOW);
    memset(world->shadow_editor, 0, sizeof(EDGIZSHADOW));
    world->shadow_editor->direction.x = -2.0f;
    world->shadow_editor->direction.y = -10.0f;
    world->shadow_editor->direction.z = -2.0f;
    SetPresetInl(world->shadow_editor, 1);
    world->shadow_editor->preset = 0;
    return world->shadow_editor;
}
