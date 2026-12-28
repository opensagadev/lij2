// from lb1 batman/unk_0048eee0.cpp

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../gameapi/area_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// TCS layout, from saga-pc legoapi/gizmos/object/hatmachine.h
struct HATMACHINE {
    u8 pad00[0x3c - 0x0];
    // 0x40
    NUVEC position;
    u8 pad48[0x4a - 0x48];
    // 0x50
    u16 yaw;
    // 0x00
    char name[16];
    u8 pad5c[0x5e - 0x5c];
    // 0x5c
    u8 configured_hat;
    // 0x5e
    u8 displayed_hat;
    // 0x5f
    i8 animation_state;
    // 0x60
    u8 model_letter;
    // 0x61
    i8 model_special_index;

    // 0x62

    union { // size 0x1
        u8 flags;

        struct {                        // size 0x1
            u8 state_bit0 : 1;          // 0x63:0
            u8 state_bit1 : 1;          // 0x63:1
            u8 visible : 1;             // 0x63:2
            u8 enabled : 1;             // 0x63:3
            u8 reserved_state_bits : 4; // 0x63:4
        };
    };

    // 0x63

    NUVEC player_position;
    u8 pad70[0x7c - 0x70];
    // 0x70
    u16 terrain_pitch;
    // 0x7c
    u16 terrain_roll;
    // 0x7e
    i16 platform_id;
    // 0x80
    u16 reserved_82;
    // 0x82
    f32 hat_delay;
    // 0x84
    f32 state_duration;
    // 0x88
    f32 state_elapsed;
    // 0x8c
    f32 scale;
    // 0x90
    f32 animation_time;
    // 0x94
    f32 idle_bounce_timer;
    // 0x98
    u8 reserved_9c[4];
    u8 pada0[0xdc - 0xa0];
    // 0x64
    NUVEC target_offset;
    // size 0xa0
    NUMTX matrix; // 0x9c
};

// from saga-pc legogame/hatmachine.cpp
extern "C" void Hat_GetAbsTargetPos(HATMACHINE *machine, NUVEC *position) {
    if (machine != NULL && position != NULL) {
        NUVEC offset = machine->target_offset;
        NuVecRotateY(&offset, &offset, machine->yaw);
        offset.x += machine->position.x;
        offset.z += machine->position.z;
        *position = offset;
    }
}
