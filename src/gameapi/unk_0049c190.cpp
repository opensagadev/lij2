// from saga-pc legogame/gameai.cpp

#include "../nu2api/nucore/common.h"
#include <new>
typedef i32 NUANG;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);
extern "C" void saga_fn_NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
extern "C" void NuVecRotateY(NUVEC *dst, const NUVEC *a, const NUVEC *b);
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
f32 NuVecMag(NUVEC *vec);

typedef struct AIPATHINFO {
    // size 0x18
    struct AIPATH *path;
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0x7];
    f32 distance; // 0x10
    u8 pad14[0x4];
} AIPATHINFO;

struct AIPATH;
struct AIPACKET;
struct gameobject_s;
typedef struct AIPATHNODE AIPATHNODE;

typedef struct AIPATHCNX {
    u8 pad00[0x10];
    u8 node_indices[2]; // 0x10
    u8 pad12[0x6];
    f32 distance; // 0x18
    u8 pad1c[0x8];
} AIPATHCNX;

extern f32 ai_moveradius;

struct AIPATHNODE {
    u8 pad00[0x4];
    NUVEC position; // 0x4
    u8 pad10[0x4c];
};

typedef struct AIPATH {
    u8 pad00[0x7c];
    AIPATHNODE *nodes; // 0x7c
    u8 pad80[0x28];
} AIPATH;

typedef union PC_SURFACE_MASK { // size 0x4
    u8 low;
    u32 word;
} PC_SURFACE_MASK;

extern unsigned int g_unk00ecb728;
extern unsigned int g_unk0105d350;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct AIPATHCNX;
struct AIPATHNODE;
typedef struct AIPACKET AIPACKET;
#define CHARACTER_CONTEXT_WALL_SHUFFLE 69

struct AIPACKET {
    u8 pad00[0x114];
    NUVEC movement_position; // 0x114
    u8 pad120[0x38];
    AIPATHINFO path_info; // 0x158
    u8 pad170[0x9c];
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xe2];
    u16 takeover_start_angle; // 0xe2
    u8 pade4[0xd];
    i8 character_context; // 0xf1
    u8 padf2[0x696];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x90];

    union { // size 0x20c
        AIPACKET ai_packet;

        struct {                     // size 0x158
            u8 unknown_02c8[0x14c];  // 0x02c8
            NUVEC ai_terrain_origin; // 0x0414
        };
    }; // 0x02c8

    u8 pad2bc[0x4a4];
    PLAYERPACKET player; // 0x760
    u8 padee8[0xe40];

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
extern "C" i32 NewRayCastScaleYMask(NUVEC *, NUVEC *, f32, f32, i32, u32);
extern "C" GAMEOBJECT *player;
extern "C" NUANG FUN_0049bd20(f32 dx, f32 dy);

i32 GameAIWallShuffle(GAMEOBJECT *object) {
    AIPATHNODE *node;
    AIPATHNODE *other_node;
    u16 angle;
    NUVEC wall_direction;
    NUVEC lateral;
    NUVEC ray;
    NUVEC opposite;
    NUVEC movement;
    f32 first_distance;
    f32 second_distance;
    f32 distance;
    f32 scale;

    object->ignore_wall_impacts = 1;
    other_node = &object->ai_packet.path_info.path
                      ->nodes[object->ai_packet.path_info.connection->node_indices[object->ai_packet.path_info.direction == 0]];
    node = &object->ai_packet.path_info.path
                ->nodes[object->ai_packet.path_info.connection->node_indices[object->ai_packet.path_info.direction]];
    if (object->player.character_context == CHARACTER_CONTEXT_WALL_SHUFFLE) {
        angle = object->player.takeover_start_angle;
        wall_direction.x = 0.0f;
        wall_direction.y = 0.0f;
        wall_direction.z = 1.0f;
        saga_fn_NuVecRotateY(&wall_direction, &wall_direction, angle);
    } else {
        NuVecSub(&lateral, &other_node->position, &node->position);
        lateral.y = 0.0f;
        NuVecNorm(&lateral, &lateral);
        saga_fn_NuVecRotateY(&lateral, &lateral, 0x4000);
        opposite.x = -lateral.x;
        opposite.y = 0.0f;
        opposite.z = -lateral.z;
        ray = lateral;
        if (NewRayCastScaleYMask(&node->position, &ray, 0.0f, 1.0f, 0,
                                 (*(PC_SURFACE_MASK *)&g_unk00ecb728).word | (*(PC_SURFACE_MASK *)&g_unk0105d350).word | 0x5f) != 0) {
            first_distance = NuVecMag(&ray);
        } else {
            first_distance = 1.0e9f;
        }
        ray = opposite;
        if (NewRayCastScaleYMask(&node->position, &ray, 0.0f, 1.0f, 0,
                                 (*(PC_SURFACE_MASK *)&g_unk00ecb728).word | (*(PC_SURFACE_MASK *)&g_unk0105d350).word | 0x5f) != 0) {
            second_distance = NuVecMag(&ray);
        } else {
            second_distance = 1.0e9f;
        }
        if (first_distance < 1.0e9 || second_distance < 1.0e9) {
            if (second_distance > first_distance) {
                wall_direction = lateral;
            } else {
                wall_direction = opposite;
            }
        }
        angle = FUN_0049bd20(wall_direction.x, wall_direction.z);
    }
    movement.x = object->ai_packet.movement_position.x - object->position.x;
    movement.y = 0.0f;
    movement.z = object->ai_packet.movement_position.z - object->position.z;
    distance = NuVecMag(&movement);
    if (distance > ai_moveradius) {
        scale = ai_moveradius / distance;
        scale = scale * 2.0;
        NuVecScale(&movement, &movement, scale);
    }
    saga_fn_NuVecRotateY(&movement, &movement, -angle);
    movement.z = 0.0f;
    saga_fn_NuVecRotateY(&movement, &movement, angle);
    NuVecScale(&wall_direction, &wall_direction, ai_moveradius);
    NuVecRotateY(&movement, &movement, &wall_direction);
    object->ai_packet.movement_position.x = object->position.x + movement.x;
    object->ai_packet.movement_position.y = object->position.y;
    object->ai_packet.movement_position.z = object->position.z + movement.z;
    return 1;
}
