// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

struct GameObject_s;

struct GameObject_s {
    u8 pad00[0x1fc];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x78c];
    f32 context_timer; // 0x98c
    u8 pad990[0x18];
    GameObject_s *force_target; // 0x9a8
    u8 pad9ac[0x24];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9];
    char character_context; // 0x9db
    u8 pad9dc[0xc6c];
};

struct ANIMPACKET_s {
    u8 pad00[0x42];

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    u8 pad44[0x4];
};

struct CHARACTERMODEL_s {
    u8 pad00[0x6c];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

struct ANIMPACKET_s;
extern i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
struct JModel;
struct JObj;

struct JModel {
    u8 pad00[0x114];
};

struct JObj {
    u8 pad00[0x804];
    f32 context_timer; // 0x804
    u8 pad808[0x18];
    JObj *force_target; // 0x820
    u8 pad824[0x23];
    i16 context_animation; // 0x847
    u8 pad849[0x9];
    u8 character_context; // 0x852
    u8 pad853[0x7];
    u32 context_flags; // 0x85a
    u8 pad85e[0x11e0];
    u32 flags_1310; // 0x1a3e
    u8 pad1a42[0x588];
    JModel *character_model; // 0x1fca
    u8 pad1fce[0x2];
};

extern f32 FRAMETIME;
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

void BeastCrushCode(JObj *object) {
    f32 *frame;
    f32 event;
    if (object->character_context != 0x3f) {
        return;
    }
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
        object->character_context = 0xff;
        if ((object->context_flags & 0x40) != 0) {
            return;
        }
    } else {
        frame = AnimPlaying((ANIMPACKET_s *)((u8 *)object + 0x1fa8), object->context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        event = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->context_animation, 0);
        if (!(event >= 1.0f && *frame >= event)) {
            return;
        }
    }
    if (object->force_target != NULL) {
        KillGameObject((GameObject_s *)object->force_target, 2, 0);
    }
    object->flags_1310 &= ~4;
    object->context_flags |= 0x40;
}

f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

struct CHARACTERMODEL_s;
