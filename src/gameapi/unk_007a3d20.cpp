// gameapi/, file unknown: aiming a throw (the context Throw_Targeting).

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

extern i32 g_unk010585e8; // items: using_targeting
extern i32 Paused;
extern u32 g_unk00ec63c4;
extern f32 FRAMETIME;
extern f32 g_unk00ec7044;
extern i16 g_unk00ec7cd4;
extern nuvec_s v000;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 unk, i32 unk2);
i32 FUN_007a0020(i32 unk, GameObject_s *object, i32 flags);
void FUN_008b1680(char *object, i32 group, i32 kind);
bool FUN_008b11c0(GameObject_s *object, i32 unk, i32 unk2, nuvec_s *out);
void KeepPointOnScreen(nuvec_s *point, nuvec_s *velocity);
extern const f32 g_unk00d06610; // 0.25f

// Throw_Targeting: starts once the button was held for a quarter of a second,
// moves the cursor with the stick and keeps it on what it found.
void FUN_007a3d20(i32 unk, GameObject_s *object_) {
    nuvec_s *locked = NULL;
    if (g_unk010585e8 == 0) {
        return;
    }
    i32 targeting = g_unk00ec7020;
    if (targeting == -1 || g_unk00ec7004 == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
    if ((object->character_data->config->flags214 & 0x80000000) != 0) {
        return;
    }
    if ((FUN_0079a270(object_) & ITEM_WHIP) != 0) {
        return;
    }
    if (object->context == targeting) {
        if ((object->flags4c & 0x100) == 0) {
            FUN_007afbd0(&object->cursor, -1);
            return;
        }
        if (Paused) {
            return;
        }
        if ((object->pad->held & g_unk00ec63c4) == 0 && !(object->timer < 1.0f)) {
            FUN_007b02c0(object_);
            return;
        }
        nuvec_s point;
        i32 type = 0;
        if (!FUN_007ad700(object->model, object->animation) ||
            AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) != NULL) {
            object->timer += FRAMETIME;
            FUN_007afc00(object_, &object->cursor, &object->cursor_velocity);
            if (FUN_007a0020(unk, object_, ITEM_THROW)) {
                if (object->target == object->old_target && object->target_kind == object->old_target_kind) {
                    object->lock_type = object->near_type & 3;
                    object->lock_group = object->near_group;
                    object->lock_timer = g_unk00ec7044;
                    if (object->near_group != 0) {
                        if (object->near_kind == 1) {
                            object->lock_kind = 9;
                        } else if (object->near_kind == 2) {
                            object->lock_kind = 10;
                        } else if (object->near_kind == 3) {
                            object->lock_kind = 11;
                        }
                    }
                }
            } else if (object->lock_group != 0 && object->lock_kind != -1 && object->lock_timer > 0.0f) {
                object->lock_timer -= FRAMETIME;
                if (object->lock_timer <= 0.0f) {
                    object->lock_group = 0;
                    object->lock_kind = 12;
                    FUN_007b02c0(object_);
                } else if (((i32(*)(char *, i32, i32))FUN_008b1680)((char *)object, object->lock_group, object->lock_kind)) {
                    object->target_type = object->lock_type;
                }
            }
            if (object->target == object->old_target && object->target_kind == object->old_target_kind) {
                type = object->lock_type;
                if (FUN_008b11c0(object_, 0, 0, &point)) {
                    locked = &point;
                }
            }
        }
        KeepPointOnScreen(&object->cursor, &object->cursor_velocity);
        FUN_007b02b0(object_, locked, type);
        return;
    }
    if ((object->flags4c & 0x100) != 0 && object->on_ground != 0 && FUN_00852af0(object_) &&
        (PlayerItems_GetAllCarriedItemFlags(object_) & ITEM_THROW) != 0 && object->button_time >= 0.25f &&
        object->button_time - FRAMETIME < 0.25f) {
        if ((FUN_0079a270(object_) & ITEM_THROW) == 0) {
            if (FUN_0079a2e0(object_) || FUN_007a3500(object_, ITEM_THROW, 0, 0, 1) == NULL) {
                return;
            }
        }
        FUN_007afbd0(&object->cursor, g_unk00ec7020);
        if (object->current != NULL && object->current->item->type->throw_animation != 0xffff) {
            object->animation = object->current->item->type->throw_animation;
        } else {
            object->animation = g_unk00ec7cd4;
        }
        object->cursor.x = object->screen_x;
        object->cursor.y = object->screen_y;
        object->cursor.z = 1.0f;
        object->cursor_velocity = v000;
        KeepPointOnScreen(&object->cursor, (nuvec_s *)(object->unk1750 + 0x150));
        object->flags860 |= 1;
    }
}
