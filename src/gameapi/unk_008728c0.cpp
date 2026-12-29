// gameapi/, file unknown: special moves, and the context SpecialMoveTargeting.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct SpecialMoveIndy { // size 0xf8
    u8 pad00[0xb4];
    f32 height; // 0xb4
    u8 padb8[0xf8 - 0xb8];
};

extern SpecialMoveIndy *g_unk0105d2d4;
extern i32 g_unk00ec6ec0;
extern nuvec_s v000;
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void KeepPointOnScreen(nuvec_s *point, nuvec_s *unk);

static __forceinline f32 SpecialMoveHeight(i32 move) {
    return g_unk0105d2d4[move].height;
}

// How far above the other character a special move starts.
void FUN_008728c0(GameObject_s *object_, nuvec_s *out) {
    ItemObjIndy *object = OBJ(object_);
    ItemObjIndy *other = object->move_target;
    if (other != NULL) {
        nuvec_s delta;
        NuVecSub(&delta, &other->head, &object->head);
        i32 move = object->move;
        if (move != -1) {
            if (SpecialMoveHeight(move) != 0.0f) {
                out->y = 0.0f;
                return;
            }
        }
        if ((g_unk00ec6ec0 != -1 && other->context == g_unk00ec6ec0) ||
            (g_unk00ec6ec8 != -1 && other->context == g_unk00ec6ec8 && other->move_target == object)) {
            out->y = delta.y;
        } else {
            out->y = 0.0f;
        }
    }
}

// Starts aiming a special move: the cursor begins on the character.
void FUN_008729b0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    FUN_007afbd0(&object->cursor, g_unk00ec6ec8);
    object->unk080c = 0.0f;
    object->flags860 &= ~1;
    object->cursor.x = object->screen_x;
    object->cursor.y = object->screen_y;
    object->cursor.z = 1.0f;
    object->cursor_velocity = v000;
    KeepPointOnScreen(&object->cursor, (nuvec_s *)(object->unk1750 + 0x150));
}
