// from lb1 batman/unk_00608b00.cpp

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdlib.h>
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec_api.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct PUSHBOUNDS {
    nuvec_s min;
    nuvec_s max;
};

typedef struct PUSHBLOCK_s {
    f32 ground_offset;
    // 0x00
    f32 ground_height;
    // 0x04
    f32 snap_timer;
    // 0x08
    f32 settled_height;
    // 0x0c
    i8 terrain_info[4];

    // 0x10

    union {
        i8 bytes[4];
        u32 word;
    } extra_terrain_info;

    // 0x14

    u32 previous_extra_terrain_info;
    // 0x18
    struct PUSHBLOCK_s *supporting_block;
    // 0x1c
    struct PUSHBLOCK_s *previous_supporting_block;
    // 0x20
    nuhspecial_s special;
    // 0x24
    void *pushing_object;
    // 0x30
    i32 platform_id;
    u8 pad38[0x40 - 0x38];
    f32 f40;
    // 0x40
    char name[0x10];
    // 0x44
    nuvec_s *snap_positions;
    // 0x54
    nuvec_s *position;
    // 0x58
    nuhspecial_s parts[1];
    u8 pad68[0x74 - 0x68];
    nuvec_s origins[2];
    // 0x74
    nuvec_s snap_origins[2];
    // 0x8c, where the parts were when a snap began
    nuvec_s velocity;
    // 0xa4
    nuvec_s target_velocity;
    // 0xb0
    nuvec_s snap_origin;
    // 0xbc
    PUSHBOUNDS bounds;
    // 0xc8
    f32 fe0;

    // 0xe0

    union {
        u32 flags; // 0xe4

        struct {
            u32 b0 : 1; // 0xe4 bit 0, pushed this frame
            u32 b1 : 1; // pushed last frame
            u32 b2 : 1;
            u32 b3 : 1; // falling
            u32 b4 : 1;
            u32 b5 : 1;
            u32 b6 : 1;
            u32 b7 : 1;
            u32 b8 : 1;
            u32 b9 : 1;         // snapping
            u32 b10 : 1;        // back to snap_origin
            u32 b11 : 1;        // landed
            u32 anim_count : 3; // 0xe4 bits 12-14
            u32 snap_index : 3; // 0xe4 bits 15-17
            u32 visible : 1;    // 0xe4 bit 18
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 b22 : 1;
            u32 b23 : 1;
            u32 active : 1; // 0xe4 bit 24
            u32 b25 : 1;
            u32 b26 : 1;
            u32 b27 : 1;
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        };
    };

    u32 c0 : 1;
    // 0xe8
    u32 c1 : 1;
    u32 c2 : 1;
    u32 c3 : 1;
    u8 padec[0xed - 0xec];
    // 0xec, bit n = target n reached
    u8 num_parts;
    // 0xed
    u8 num_outputs;
    u8 padef[0x1d1 - 0xef];
    u8 complete;
} PUSHBLOCK;

extern "C" {
    void PlatOnOff(i32 index, i32 enabled);
    i32 ShadowInfo(void);
    i32 EShadowInfo(void);
    void NewTerrPlatformsOff(void);
}

i32 PushBlock_IsCompleteUnk0088ba20(PUSHBLOCK *block, i32 target) {
    if (block != NULL) {
        if (target == 0) {
            if (block->complete != 0) {
                return 1;
            }
            return 0;
        }
        if (block->complete & (1 << target)) {
            return 1;
        }
        return 0;
    }
    return -1;
}

i32 PushBlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    PUSHBLOCK *block = (PUSHBLOCK *)gizmo->object;
    if (block != NULL) {
        if (PushBlock_IsCompleteUnk0088ba20(block, output) > 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

extern "C" void PlatOnOff(i32 id, i32 on);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
extern "C" void NewTerrPlatformsOff(void);
