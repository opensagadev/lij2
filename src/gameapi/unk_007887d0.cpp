// from lij1 legoapi/gameobjects.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct gameobject_s;
extern "C" const f32 LevelConfigFarDistance;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern "C" const f64 NuTimeBarSlotWidth;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x110];
    NUVEC collision_min; // 0x178
    u8 pad184[0x78];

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

    u8 pad200[0x1c2c];
    f32 floor_height; // 0x1e2c
    u8 pad1e30[0x32c];
    f32 collision_radius; // 0x215c
    u8 pad2160[0xf64];
    f32 ai_update_distance; // 0x30c4
    u8 pad30c8[0xf8];
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 GameObjectNearFloor(GAMEOBJECT *, f32, f32 *);
extern "C" const f64 GameObjectNearFloorNoFloorHeight;

i32 GameObjectNearFloor(GAMEOBJECT *object, f32 height, f32 *distance) {
    f32 tolerance;
    f32 floor_distance;

    if (!(height > 0.0f)) {
        height = 0.0f;
    }
    tolerance = height * NuTimeBarSlotWidth;
    if ((f64)object->floor_height != GameObjectNearFloorNoFloorHeight) {
        height = (f32)(((f64)object->collision_radius / 0.22499999403953552) * tolerance);
        if (height < tolerance) {
            height = tolerance;
        }
        floor_distance = object->collision_min.y - object->floor_height;
        if (distance != NULL) {
            *distance = floor_distance;
        }
        return height > floor_distance;
    }
    if (distance != NULL) {
        *distance = LevelConfigFarDistance;
    }
    return 0;
}
