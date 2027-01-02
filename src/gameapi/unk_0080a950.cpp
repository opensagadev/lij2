// from saga-pc legogame/torpedo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
f32 NuVecMagSqr(NUVEC *vec);
void NuVecMtxRotate(NUVEC *dst, NUVEC *src, struct numtx_s *matrix);
struct gameobject_s;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;
struct GIZMOBLOWUP;
struct bolt_s;
struct gizobstacle_s;
struct GIZTURRET_s;
typedef struct GIZTURRET_s GIZTURRET_s;

struct gameanimobj_s {
    u8 pad00[0x4];
    nuhspecial_s special; // 0x4
    u8 pad10[0x10];

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    u8 pad24[0x4];
};

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0xc];
    NUVEC evaluated_position; // 0x28
    u8 pad34[0x24];
    f32 evaluated_radius; // 0x58
    u8 pad5c[0x44];
} GIZOBSTACLE;

struct GIZTURRET_s {
    u8 pad00[0x1c];
    struct gameanimobj_s *primary_anim_obj; // 0x1c
    u8 pad20[0x4];
    NUVEC position; // 0x24
    u8 pad30[0x10a];

    union { // size 0x2
        u16 flags;

        struct {                            // size 0x2
            u16 : 1;                        // 0x13a:0
            u16 active : 1;                 // 0x13a:1
            u16 visible : 1;                // 0x13a:2
            u16 aim_locked : 1;             // 0x13a:3
            u16 aim_at_fixed_angles : 1;    // 0x13a:4
            u16 update_disabled : 1;        // 0x13a:5
            u16 rapid_fire_pending : 1;     // 0x13a:6
            u16 fired_this_frame : 1;       // 0x13a:7
            u16 blowup_pending : 1;         // 0x13a:8
            u16 has_platform : 1;           // 0x13a:9
            u16 reward_released : 1;        // 0x13a:10
            u16 rotation_sound_playing : 1; // 0x13a:11
            u16 : 4;                        // 0x13a:12
        };
    }; // 0x13a
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct TORPEDOPACKET {
    // size 0x88
    u8 count;
    u8 flags; // 0x1
    u8 pad02;
    u8 pickup_state; // 0x3
    u8 target_type;  // 0x4
    u8 pad05[0x3];
    f32 pickup_timer; // 0x8
    f32 steal_timer;  // 0xc
    u8 pad10[0x4];
    u32 pickup_data[5];        // 0x14
    u32 pickup_flags[5];       // 0x28
    NUVEC pickup_positions[5]; // 0x3c
    u8 pad78[0xc];

    union { // size 0x4 by target_type (TORPEDO_TARGET_*)
        void *target;
        struct GIZMOBLOWUP *target_blowup;
        struct GIZTURRET_s *target_turret;
        struct gizobstacle_s *target_obstacle;
    }; // 0x84
} TORPEDOPACKET;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x600];
    struct TORPEDOPACKET *torpedo; // 0x600
    u8 pad604[0x152];
    i16 secondary_lean_angle; // 0x756
    u8 pad758[0x4];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    u8 pad760[0x28];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x2c];

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x6];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 pad6d;
    u8 dead; // 0x6e
    u8 pad6f[0x10e5];
    PLAYERPACKET player; // 0x1154
    u8 pad18dc[0x1134];
    NUVEC collision_position; // 0x2a10
    u8 pad2a1c[0x20];
    f32 collision_radius; // 0x2a3c
    u8 pad2a40[0x10c];
    f32 bounds_radius; // 0x2b4c
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct GIZMOBLOWUP {
    // size 0x114

    union { // size 0x40
        NUMTX transform;

        struct {                 // size 0x40
            u8 unknown_00[0x30]; // 0x000
            NUVEC position;      // 0x030
            u32 unknown_3c;      // 0x03c
        };
    }; // 0x000

    u8 pad40[0xc];
    NUVEC mid_position; // 0x4c
    NUVEC bounds_min;   // 0x58
    NUVEC bounds_max;   // 0x64
    u8 pad70[0x38];
    f32 target_scale; // 0xa8
    u8 padac[0x68];
} GIZMOBLOWUP;

struct gameanimobj_s;

typedef struct bolt_s {
    u8 pad00[0x4];
    struct gameobject_s *owner; // 0x4
    NUMTX orientation;          // 0x8
    u8 pad48[0x40];
    NUVEC position; // 0x88
    u8 pad94[0x18];
    NUVEC direction; // 0xac
    u8 padb8[0xc];
    f32 scale; // 0xc4
    f32 time;  // 0xc8
    u8 padcc[0x4];
    f32 lifetime;         // 0xd0
    f32 radius;           // 0xd4
    f32 collision_radius; // 0xd8
    u8 paddc[0x14];

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u32 : 9;                // 0x0f0:0
            u32 single_point : 1;   // 0x0f0:9 the collision points are the position alone, not a line along the bolt
            u32 : 2;                // 0x0f0:10
            u32 faces_velocity : 1; // 0x0f0:12 turned along the velocity whenever it changes
        };
    }; // 0x0f0

    u8 padf4[0xf];
    u8 index; // 0x103
    u8 pad104[0x4];
    NUVEC bounds_min; // 0x108
    NUVEC bounds_max; // 0x114
    u8 pad120[0x18];
} BOLT;

extern "C" void Bolt_End(BOLT *, i32);
i32 FUN_00863730(BOLT *, NUVEC *, NUVEC *, NUVEC *, f32, u8 *);
extern "C" void HomeNearestTorpTarget(BOLT *, TORPEDOPACKET *);
extern "C" void Torpedo_Ricochet(BOLT *, TORPEDOPACKET *);
extern "C" void Torpedo_UpdateBolt(BOLT *);
#define TORPEDO_TARGET_BLOWUP 0
#define TORPEDO_TARGET_TURRET 1
#define TORPEDO_TARGET_OBSTACLE 2
extern "C" GAMEOBJECT *player;
NUVEC *NuSpecialGetDrawPos(nuhspecial_s *special);
extern "C" f32 NuSpecialGetOriginRadius(nuhspecial_s *special);

static NUVEC *GetTorpTargetPositionAndRadius(void *target, u8 target_type, f32 *radius) {
    if (target != NULL) {
        switch (target_type) {
            case TORPEDO_TARGET_BLOWUP:
                if (radius != NULL) {
                    *radius = ((GIZMOBLOWUP *)target)->target_scale;
                }
                return &((GIZMOBLOWUP *)target)->mid_position;
            case TORPEDO_TARGET_TURRET:
                if (radius != NULL) {
                    *radius = NuSpecialGetOriginRadius(&((GIZTURRET_s *)target)->primary_anim_obj->special);
                }
                return NuSpecialGetDrawPos(&((GIZTURRET_s *)target)->primary_anim_obj->special);
            case TORPEDO_TARGET_OBSTACLE:
                if (radius != NULL) {
                    *radius = ((GIZOBSTACLE *)target)->evaluated_radius;
                }
                return &((GIZOBSTACLE *)target)->evaluated_position;
        }
    }
    return NULL;
}

void HomeNearestTorpTarget(BOLT *bolt, TORPEDOPACKET *packet);
extern "C" void Torpedo_Ricochet(BOLT *bolt, TORPEDOPACKET *packet);

void Torpedo_UpdateBolt(BOLT *bolt) {
    if (bolt->owner == NULL || bolt->owner->player.torpedo == NULL) {
        return;
    }
    HomeNearestTorpTarget(bolt, bolt->owner->player.torpedo);
    if (bolt->owner->player.torpedo->target != NULL) {
        NUVEC *target_position;
        f32 target_radius;
        target_position =
            GetTorpTargetPositionAndRadius(bolt->owner->player.torpedo->target, bolt->owner->player.torpedo->target_type, &target_radius);
        if (target_position != NULL) {
            NUVEC direction;
            NuVecSub(&direction, target_position, &bolt->position);
            if (NuVecMagSqr(&direction) < target_radius * target_radius) {
                Bolt_End(bolt, 1);
            }
        }
    }
    if (bolt->time >= bolt->lifetime && bolt->owner->player.torpedo != NULL && (bolt->owner->player.torpedo->flags & 8) != 0) {
        NUVEC offset;
        NUVEC points;
        offset.x = offset.y = 0.0f;
        offset.z = 2.0f * bolt->collision_radius;
        NuVecMtxRotate(&offset, &offset, &bolt->orientation);
        NuVecSub(&points, &bolt->position, &offset);
        if (FUN_00863730(bolt, &points, &bolt->bounds_min, &bolt->bounds_max, bolt->collision_radius, NULL) == 0) {
            Torpedo_Ricochet(bolt, bolt->owner->player.torpedo);
        }
    }
}
