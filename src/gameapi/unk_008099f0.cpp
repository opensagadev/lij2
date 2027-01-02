// from saga-pc legogame/torpedo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct GIZMOBLOWUP;
struct GIZTURRET_s;
typedef struct numtx_s NUMTX;
typedef i32 NUANG;
NUANG NuAngAdd(NUANG a, NUANG b);

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecXZDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
struct WORLDINFO_s;
struct gameobject_s;
struct gizobstacle_s;
struct APIDEBRISSYS;

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0xc];
    NUVEC evaluated_position; // 0x28
    u8 pad34[0x24];
    f32 evaluated_radius; // 0x58
    u8 pad5c[0x44];
} GIZOBSTACLE;

typedef struct GAMEDEBRISENTRY {
    // size 0x14
    i32 effect;
    u8 pad04[0x10];
} GAMEDEBRISENTRY;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEDEBRISENTRY;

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

#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#define APIOBJECT_FLAG_CHARACTER 0x1000

typedef struct APIDEBRISSYS {
    u8 pad00[0x8];
    struct GAMEDEBRISENTRY *entries; // 0x8
} APIDEBRISSYS;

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

extern struct GameObject_s *Player[];
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
u16 SeekRot(u16, u16, f32);

typedef struct WORLDINFO_s {
    u8 pad00[0x134];
    struct APIDEBRISSYS *game_debris_sys; // 0x134
    u8 pad138[0x5074];
} WORLDINFO;

extern "C" WORLDINFO *g_unk01060514;
extern "C" void Torpedo_UpdateJobbies(GAMEOBJECT *);
extern "C" f32 TorpedoStealTimer;
extern "C" f32 TorpedoStealRange;
extern f32 FRAMETIME;
extern "C" void GetRotationAngles(NUVEC *, u16 *, u16 *);
void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16, NUMTX *);
extern "C" GAMEOBJECT *player;
extern "C" f32 NuTrigTable[32768];
extern f32 TorpedoStealTimer;
extern f32 TorpedoStealRange;

void Torpedo_UpdateJobbies(GAMEOBJECT *object) {
    GAMEOBJECT *player;
    NUVEC position;
    NUVEC direction;
    f32 distance;
    f32 distance_squared;
    f32 scale;
    f32 cos_y;
    u16 target_z;
    u16 target_y;
    i32 index;
    i32 phase;
    if (object->player.torpedo->steal_timer > 0.0f) {
        object->player.torpedo->steal_timer -= FRAMETIME;
        if (object->player.torpedo->steal_timer < 0.0f) {
            object->player.torpedo->steal_timer = 0.0f;
        }
    }
    for (index = 0; index < object->player.torpedo->count; ++index) {
        cos_y = NuTrigTable[(((i32)object->player.torpedo->pickup_flags[index] + 0x4000) >> 1) & 0x7fff];
        distance = (f32)(index * object->bounds_radius * 1.25 + object->bounds_radius * 1.5);
        position.x =
            NuTrigTable[((i32)object->player.torpedo->pickup_data[index] >> 1) & 0x7fff] * cos_y * distance + object->collision_position.x;
        position.y =
            NuTrigTable[((i32)object->player.torpedo->pickup_flags[index] >> 1) & 0x7fff] * distance + object->collision_position.y;
        position.z = (f32)(NuTrigTable[(((i32)object->player.torpedo->pickup_data[index] + 0x4000) >> 1) & 0x7fff] * (f64)cos_y * distance +
                           (f64)object->collision_position.z);
        if (object->player.torpedo->pickup_timer < 0.8f && index + 1 == object->player.torpedo->count) {
            NuVecSub(&direction, &position, &object->player.torpedo->pickup_positions[index]);
            phase = (i32)((f64)object->player.torpedo->pickup_timer / (f64)0.8f * 32768.0 + 16384.0);
            scale = (f32)(1.0 - ((f64)NuTrigTable[(phase >> 1) & 0x7fff] + 1.0) * 0.5);
            NuVecScale(&direction, &direction, scale);
            ((NuVecAdd_fn)NuVecAdd)(&object->player.torpedo->pickup_positions[index], &object->player.torpedo->pickup_positions[index],
                                    &direction);
        } else {
            object->player.torpedo->pickup_positions[index] = position;
        }
        if (index != 0) {
            target_z = (u16)object->player.torpedo->pickup_data[index - 1];
            target_y = (u16)object->player.torpedo->pickup_flags[index - 1];
        } else {
            target_z = NuAngAdd(object->movement_angle, 0x8000);
            target_y = (u16)-object->player.secondary_lean_angle;
        }
        object->player.torpedo->pickup_data[index] = SeekRot((u16)object->player.torpedo->pickup_data[index], target_z, 5.0f);
        object->player.torpedo->pickup_flags[index] = SeekRot((u16)object->player.torpedo->pickup_flags[index], target_y, 5.0f);
        if (index != 0) {
            NuVecSub(&direction, &object->player.torpedo->pickup_positions[index], &object->player.torpedo->pickup_positions[index - 1]);
            GetRotationAngles(&direction, &target_y, &target_z);
            AddVariableShotDebrisEffectTimed1(g_unk01060514->game_debris_sys->entries[129].effect,
                                              &object->player.torpedo->pickup_positions[index - 1], 90, FRAMETIME, (i16)target_y,
                                              (i16)target_z, NULL);
        } else {
            AddVariableShotDebrisEffectTimed1(g_unk01060514->game_debris_sys->entries[129].effect, &object->position, 90, FRAMETIME,
                                              (i16)(object->player.torpedo->pickup_flags[0] - 0x4000),
                                              (i16)(object->player.torpedo->pickup_data[0] - 0x4000), NULL);
        }
    }
    if ((object->player.torpedo->flags & 0x20) == 0 || object->player.torpedo->count == 0 || object->player_index != -1) {
        return;
    }
    for (index = 0; index < 2; ++index) {
        player = ((struct gameobject_s **)&Player)[index];
        if (player == NULL || (player->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 || player->dead != 0 ||
            (player->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 || (player->player.flags_e20 & 0x20) != 0) {
            continue;
        }
        if (player->player.torpedo->count >= 5 || player->player.torpedo->steal_timer != 0.0f) {
            continue;
        }
        distance_squared = NuVecXZDistSqr(&object->player.torpedo->pickup_positions[object->player.torpedo->count - 1],
                                          &player->collision_position, &direction);
        if (distance_squared < TorpedoStealRange * TorpedoStealRange) {
            ((struct gameobject_s **)&Player)[index]
                ->player.torpedo->pickup_positions[((struct gameobject_s **)&Player)[index]->player.torpedo->count] =
                object->player.torpedo->pickup_positions[object->player.torpedo->count - 1];
            ((struct gameobject_s **)&Player)[index]
                ->player.torpedo->pickup_data[((struct gameobject_s **)&Player)[index]->player.torpedo->count] =
                object->player.torpedo->pickup_data[object->player.torpedo->count - 1];
            ((struct gameobject_s **)&Player)[index]
                ->player.torpedo->pickup_flags[((struct gameobject_s **)&Player)[index]->player.torpedo->count] =
                object->player.torpedo->pickup_flags[object->player.torpedo->count - 1];
            ++((struct gameobject_s **)&Player)[index]->player.torpedo->count;
            ((struct gameobject_s **)&Player)[index]->player.torpedo->pickup_timer = 0.0f;
            ((struct gameobject_s **)&Player)[index]->player.torpedo->pickup_state = 1;
            --object->player.torpedo->count;
            ((struct gameobject_s **)&Player)[index]->player.torpedo->steal_timer = TorpedoStealTimer;
            return;
        }
    }
}
