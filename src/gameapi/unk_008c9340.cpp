// gameapi/, file unknown: taking the gun out and putting it away.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

extern i32 g_unk00962144;
extern i32 g_unk00ec6e70;
extern i32 g_unk00ec6e74;

void SetWeaponOut(GameObject_s *object_) {
    if (g_unk00962144 == 0) {
        ItemObjIndy *object = OBJ(object_);
        if (object->context != -1 && (object->context == g_unk00ec6e70 || object->context == g_unk00ec6e74)) {
            FUN_007afbd0(&object->cursor, -1);
        }
        object->flags1a3c |= 0x200000;
        object->weapon_out = 1.0f;
        object->weapon_phase = 0;
    }
}
