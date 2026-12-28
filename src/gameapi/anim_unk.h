#pragma once
// Character animation state, and the queries defined in apiobject_unk.cpp.
// Files with their own views (MoveAnimPacket, MoveModel, ...) cast to these.

#include "../nu2api/nucore/common.h"

// What a character is playing and blending.
struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    };

    union {
        f32 previous_time;
        f32 field_0x04;
    };

    f32 blend_elapsed;
    // 0x08
    f32 blend_duration;

    // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    };

    u8 pad14[0x15 - 0x14];
    u8 blending;
    u8 pad16[0x18 - 0x16];
    // 0x32
    i16 blend_animation_b;
    // 0x34
    i16 animation_index;

    union {
        f32 blend_target_time;
        f32 time2;
    };

    union {
        f32 field_0x20;
        f32 time_secondary;
    };

    u8 pad24[0x30 - 0x24];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 pad31[0x32 - 0x31];
    // 0x31
    i16 blend_animation_a;
    u8 pad34[0x38 - 0x34];

    // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    };

    union {
        i16 requested_animation;
        i16 field_0x3a;
    };

    u8 blend_source_reversed;
    // 0x3c
    u8 blend_target_reversed;
    // 0x3d
    u8 current_reversed;
    u8 pad3f[0x40 - 0x3f];
    u8 event_mask;
    u8 pad41[0x42 - 0x41];

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    };

    // 0x42

    f32 field_0x44; // 0x44
};

// A loaded character model; APICHARSYS_s::models holds these.
struct CHARACTERMODEL_s {
    i16 model_id; // 0x00
    u8 flags;     // 0x02
    u8 pad03;
    struct NUHGOBJ *hierarchy; // 0x04
    void **model_data_a;       // 0x08
    void **model_data_b;       // 0x0c
    u8 pad10[0x6c - 0x10];
};

// 0x59b3c0
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
// 0x59b570
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
// 0x59b5e0
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames);

struct MINIANIMPACKET_s {
    f32 current_time;           // 0x00
    f32 previous_time;          // 0x04
    f32 blend_elapsed;          // 0x08
    f32 blend_duration;         // 0x0c
    f32 blend_source_time;      // 0x10
    f32 blend_target_time;      // 0x14
    u8 flags;                   // 0x18
    u8 blending;                // 0x19
    i16 blend_animation_a;      // 0x1a
    i16 blend_animation_b;      // 0x1c
    i16 current_animation_id;   // 0x1e
    i16 previous_animation_id;  // 0x20
    i16 requested_animation_id; // 0x22
};
