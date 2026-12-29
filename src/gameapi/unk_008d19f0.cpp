// from lij1 gameapi/unk_0060ec30.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

struct GameObject_s {
    u8 pad00[0x1fc];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad200[0x630];
    struct TECHNO_s *techno; // 0x830
    u8 pad834[0x1e];
    u8 b9da; // 0x852
    u8 pad853[0xc6d];
};

typedef struct GIZBUILDIT_s {
    u8 pad00[0x70];
    u8 anim_object_count; // 0x70
    u8 pad71[0x91];
    u8 built_object_count; // 0x102
    u8 pad103[0xd];
} GIZBUILDIT;

i32 Player_HasFastBuild(GameObject_s *player);

f32 GizBuildItMul(GameObject_s *player) {
    if ((player->b1fc & 0x80) && Player_HasFastBuild(player)) {
        return 3.0f;
    }
    GIZBUILDIT *buildit;
    i32 amount;
    i32 completed;
    i32 total;
    amount = player->b9da;
    buildit = (GIZBUILDIT *)player->techno;
    completed = buildit->built_object_count - amount;
    total = buildit->anim_object_count;
    if (completed + amount >= (total + completed) / 2) {
        amount = total - completed - amount;
    }
    if (amount > 10) {
        amount = 10;
    } else if (amount < 0) {
        amount = 0;
    }
    return (f64)amount / 10.0 + 1.0;
}
