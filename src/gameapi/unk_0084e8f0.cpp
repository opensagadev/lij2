// from lb1 gameapi/unk_005dfa40.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct GAMEPAD_s;

struct GameObject_s {
    u8 pad00[0x48];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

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

    u8 pad50[0x1be4];
    f32 f135c; // 0x1c34
};

struct GameObject_s;

i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_, GameObject_s **operator_object);

i32 ObjHitObj_Flags(GameObject_s *object) {
    i32 flags = 0;
    if (object != 0) {
        Techno_FindOperator(object, 0, &object);
        if (object != 0) {
            if ((object->flags1fc & 0x100) || object->f135c > 0.0f) {
                flags |= 0x804;
            } else {
                flags |= 2;
            }
            if (object->flags1f8 & 0x10001) {
                flags |= 0x10;
            } else if (object->flags1f8 & 4) {
                flags |= 0x20;
            } else {
                flags |= 8;
            }
        }
    }
    return flags;
}
