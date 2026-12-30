// from lb1 gameapi/techno_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct CHARACTERMODEL_s;

struct GameObject_s {
    u8 pad00[0x4c];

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

    u8 pad50[0x7c0];
    f32 context_duration; // 0x810
    u8 pad814[0x3d];
    u8 context_phase;       // 0x851
    char character_context; // 0x852
    u8 pad853[0xdf5];
};

struct GameObject_s;
struct CHARACTERMODEL_s;
extern i32 g_unk00ec6e80;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;

struct Unk5abdf0Obj {
    u8 pad00[0x848];
    u16 anim; // 0x848
    u8 pad84a[0x1782];
    void *model; // 0x1fcc
    u8 pad1fd0[0x1a8];
    u32 flags; // 0x2178
};

extern i16 g_unk00ec7bc4, g_unk00ec7bc8;
extern f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern u64 Cheats_CheckFlags(u64 flags);

void FUN_007baec0(Unk5abdf0Obj *o, f32 *out1, f32 *out2) {
    f32 s;
    if (out1 != 0) {
        if (g_unk00ec7bc4 != -1 && o->anim == (u16)g_unk00ec7bc4) {
            s = AnimSpeedZ((CHARACTERMODEL_s *)o->model, (i16)o->anim);
            if (s <= 0.0f) {
                s = 1.0f;
            } else if (s < 0.5f) {
                s = 0.5f;
            }
        } else {
            s = 1.0f;
        }
        if ((o->flags & 0x80) && Cheats_CheckFlags((u64)4 << 32) != 0) {
            s = s + s;
        }
        *out1 = s;
    }
    if (out2 != 0) {
        if (g_unk00ec7bc8 != -1 && o->anim == (u16)g_unk00ec7bc8) {
            s = AnimSpeedZ((CHARACTERMODEL_s *)o->model, (i16)o->anim);
            if (s <= 0.0f) {
                s = 0.75f;
            } else if (s < 0.5f) {
                s = 0.5f;
            }
        } else {
            s = 0.75f;
        }
        if ((o->flags & 0x80) && Cheats_CheckFlags((u64)4 << 32) != 0) {
            s = s + s;
        }
        *out2 = s;
    }
}

i32 FUN_007bb000(GameObject_s *t) {
    signed char id = t->character_context;
    if (id != -1 && (id == g_unk00ec6e80 || id == g_unk00ec6e84 || id == g_unk00ec6e88)) {
        u8 a = t->context_phase;
        if (a == 1 || (a == 0 && t->context_duration >= 0.5f)) {
            return 1;
        }
    }
    return 0;
}
