// from lb1 batman/unk_00409200.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

extern i32 lever_gizmotype_id, obstacle_gizmotype_id, spinner_gizmotype_id, force_gizmotype_id, grapple_gizmotype_id, techno_gizmotype_id;

char *FindGameObjectByOwner(i32 a, char *skip, i32 c);
i32 lb1_fn_Unk5a7b30(struct Unk5a7b30Obj *obj);

struct Gizmo004092e0 {
    u8 pad00[0x4];
    void *object; // 0x4
    u8 type_id;   // 0x8
    u8 pad09[0x3];
};

struct LeverFlags004098e0 {
    u8 pad00[0x94];
    u16 flags; // 0x94
};

struct AnimSet004098e0 {
    u8 pad00[0x18];
    i32 state; // 0x18
};

struct ObstacleFlags004098e0 {
    u8 pad00[0xa0];
    AnimSet004098e0 *anim_set; // 0xa0
    u8 pada4[0x90];
    u8 progress_flags; // 0x134
    u8 pad135[0x3];
};

struct SpinnerRoom004098e0 {
    u8 pad00[0x89];
    i8 room_index; // 0x89
};

struct ForceFlags004098e0 {
    u8 pad00[0x4e];
    u8 runtime_flags; // 0x4e
    u8 pad4f[0x55];
    void *using_object; // 0xa4
    i32 reset_word;     // 0xa8
};

i32 FUN_00413f20(Gizmo004092e0 *gizmo) {
    if (gizmo->type_id == lever_gizmotype_id) {
        LeverFlags004098e0 *lever = (LeverFlags004098e0 *)gizmo->object;
        if ((lever->flags & 0x80) && !(lever->flags & 2)) {
            return 1;
        }
    } else if (gizmo->type_id == obstacle_gizmotype_id) {
        ObstacleFlags004098e0 *obstacle = (ObstacleFlags004098e0 *)gizmo->object;
        if ((obstacle->progress_flags & 1) && obstacle->anim_set->state != 2) {
            return 1;
        }
    } else if (gizmo->type_id == spinner_gizmotype_id) {
        if (((SpinnerRoom004098e0 *)gizmo->object)->room_index == -1) {
            return 1;
        }
    } else if (gizmo->type_id == force_gizmotype_id) {
        ForceFlags004098e0 *force = (ForceFlags004098e0 *)gizmo->object;
        if ((force->runtime_flags & 1) && force->using_object == 0 && force->reset_word == 0) {
            return 1;
        }
    } else if (gizmo->type_id == grapple_gizmotype_id) {
        void *grapple = gizmo->object;
        if (FindGameObjectByOwner((i32)((char *)grapple), 0, 0) == 0) {
            return 1;
        }
    } else if (gizmo->type_id == techno_gizmotype_id) {
        if (lb1_fn_Unk5a7b30((struct Unk5a7b30Obj *)gizmo->object)) {
            return 1;
        }
    }
    return 0;
}
