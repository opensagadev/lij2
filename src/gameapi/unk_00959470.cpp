// gameapi/, file unknown: the invisibility cloak (the context Cloaking), left
// over from Harry Potter.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

extern i32 g_unk00ec7010; // the context Cloaking
extern i16 g_unk00ec7f30; // the animation Cloak_On
extern i16 g_unk00ec7f34; // the animation Cloak_Off
extern i16 g_unk00ec7d10;
extern f32 g_unk00ed2134;
extern f32 FRAMETIME;
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 unk, i32 unk2);

#define CLOAK_BUSY 0x400
#define CLOAK_ON 0x800

struct CloakIndy {
    u8 pad0000[0xa0];
    i16 animation; // 0x00a0
    u8 pad00a2[0x1d04 - 0xa2];
    u32 flags; // 0x1d04
    u8 pad1d08[0x1e84 - 0x1d08];
    f32 fade; // 0x1e84
    u8 pad1e88[0x1ec8 - 0x1e88];
    i16 character; // 0x1ec8
};

#define CLOAK(o) ((CloakIndy *)(o))

void FUN_00959470(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (object->context != g_unk00ec7010) {
        FUN_007afbd0(&object->cursor, g_unk00ec7010);
        object->animation = g_unk00ec7f34;
        f32 time = FUN_007aef20(CLOAK(object)->character, object->animation, 0.0f, 0.0f, 1);
        CLOAK(object)->flags &= ~CLOAK_BUSY;
        object->timer = time;
        object->lock_timer = time;
    }
}

void FUN_009594f0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (object->context != g_unk00ec7010) {
        FUN_007afbd0(&object->cursor, g_unk00ec7010);
        object->animation = g_unk00ec7f30;
        f32 time = FUN_007aef20(CLOAK(object)->character, object->animation, 0.0f, 0.0f, 1);
        object->timer = time;
        object->lock_timer = time;
    }
}

i32 FUN_00959560(GameObject_s *object) {
    if (FUN_007ad700(OBJ(object)->model, g_unk00ec7f30) && (CLOAK(object)->flags & CLOAK_ON) == 0 &&
        OBJ(object)->context != g_unk00ec7010 && (CLOAK(object)->flags & CLOAK_BUSY) == 0) {
        return 1;
    }
    return 0;
}

static __declspec(noinline) f32 FUN_009595b0(f32 a, f32 b) {
    const f32 zero = 0.0f;
    f32 product = a * b;
    return (f32)(product == zero ? zero : a / b);
}

// Fades the character while the cloak goes on or comes off.
void FUN_009595f0(i32 unk, GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (g_unk00ec7010 == -1) {
        return;
    }
    if (!FUN_007ad700(object->model, g_unk00ec7f30)) {
        return;
    }
    if (((CLOAK(object)->flags & CLOAK_ON) != 0 || AnimPlaying((ANIMPACKET_s *)object->anim_packet, g_unk00ec7f30, 0, 0) != NULL) &&
        AnimPlaying((ANIMPACKET_s *)object->anim_packet, g_unk00ec7f34, 0, 0) == NULL) {
        if (CLOAK(object)->fade < 1.0f) {
            CLOAK(object)->fade += FUN_009595b0(FRAMETIME, g_unk00ed2134);
        }
        if (CLOAK(object)->fade >= 1.0f) {
            CLOAK(object)->fade = 1.0f;
        }
    } else {
        if (CLOAK(object)->fade > 0.0f) {
            CLOAK(object)->fade -= FUN_009595b0(FRAMETIME, g_unk00ed2134);
        }
        if (CLOAK(object)->fade <= 0.0f) {
            CLOAK(object)->fade = 0.0f;
        }
    }
    if (object->context == g_unk00ec7010) {
        if ((CLOAK(object)->flags & CLOAK_ON) == 0 && AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) != NULL) {
            f32 time = object->timer - FRAMETIME;
            object->timer = time;
            if (time <= 0.0f) {
                FUN_007afbd0(&object->cursor, -1);
                CLOAK(object)->flags |= CLOAK_ON | CLOAK_BUSY;
            }
        } else if ((CLOAK(object)->flags & CLOAK_ON) != 0 &&
                   AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) != NULL) {
            f32 time = object->timer - FRAMETIME;
            object->timer = time;
            if (time <= 0.0f) {
                CLOAK(object)->animation = g_unk00ec7d10;
                FUN_007afbd0(&object->cursor, -1);
                CLOAK(object)->flags &= ~CLOAK_ON;
            }
        }
    }
}
