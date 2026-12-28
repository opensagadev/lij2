// from lb1 batman/unk_004fbc90.cpp

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct TORPEDOPACKET {
    // size 0x88
    u8 count;
    // 0x00
    u8 flags;
    // 0x01
    u8 ricochet_count;
    // 0x02
    u8 pickup_state;
    // 0x03
    u8 target_type;
    // 0x04
    u8 unknown_05[3];
    // 0x08
    f32 ricochet_time;
    // 0x05
    f32 pickup_timer;
    // 0x0c
    f32 steal_timer;
    // 0x10
    u32 pickup_data[5];
    // 0x14
    u32 pickup_flags[5];
    u8 pad3c[0x74 - 0x3c];
    // 0x3c
    NUVEC ricochet_position;

    // 0x78

    union { // size 0x4 by target_type (TORPEDO_TARGET_*)
        void *target;
        struct GIZMOBLOWUP *target_blowup;
        struct GIZTURRET_s *target_turret;
        struct gizobstacle_s *target_obstacle;
    };

    // 0x28
    NUVEC pickup_positions[5]; // 0x84
} TORPEDOPACKET;

void *GetTurretTorpedoPacket();

#undef object

struct TorpBoltOwner {
    u8 pad00[0x80 - 0x0];
    NUVEC position;
    u8 pad8c[0x24c - 0x8c];
    i8 player_index;
    u8 pad24d[0x964 - 0x24d];
    f32 f964;
    u8 pad968[0x1754 - 0x968];
    TORPEDOPACKET *packet;
    u8 pad1758[0x212c - 0x1758];
    f32 bounds_radius; // 0x114c
};

struct TorpBolt {
    char pad0[4];
    TorpBoltOwner *owner; // 0x04
    f32 orientation[16];  // 0x08
    char pad48[0x88 - 0x48];
    NUVEC position; // 0x88
    char pad94[0xa0 - 0x94];
    NUVEC velocity;  // 0xa0
    NUVEC direction; // 0xac
    char padb8[0xc8 - 0xb8];
    f32 time;     // 0xc8
    f32 speed;    // 0xcc
    f32 lifetime; // 0xd0
    char padd4[4];
    f32 collision_radius; // 0xd8
    char paddc[0xf0 - 0xdc];
    i32 target_arg;  // 0xf0
    u32 target_mask; // 0xf4
    char padf8[0x108 - 0xf8];
    NUVEC bounds_min; // 0x108
    NUVEC bounds_max; // 0x114
};

void *GetTurretTorpedoPacket();

void Torpedo_InitRicochet(TorpBolt *bolt, NUVEC *position) {
    TORPEDOPACKET *packet;
    if (bolt != NULL &&
        ((bolt->owner != NULL && (packet = bolt->owner->packet) != NULL) || (packet = (TORPEDOPACKET *)GetTurretTorpedoPacket()) != NULL) &&
        packet->target == NULL) {
        if (packet->ricochet_count > 0) {
            packet->flags |= 0x10;
        } else {
            packet->flags |= 8;
            packet->ricochet_position = *position;
            packet->ricochet_time = 0.0f;
            packet->ricochet_count++;
        }
    }
}

f32 Torpedo_Scale(TorpBolt *bolt) {
    if (bolt != NULL && bolt->owner != NULL) {
        f32 scale = bolt->owner->bounds_radius * 8.0;
        return scale;
    }
    return 3.0f;
}

#undef UNK_PLAYER
