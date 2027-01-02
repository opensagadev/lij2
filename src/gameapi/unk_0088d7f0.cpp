// from saga-pc legoapi/pushblocks.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
struct WORLDINFO_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct pushblock_s PUSH_BLOCK;
typedef struct pushblock_s pushblock_s;
#define PUSHBLOCK_PUSH_VISIBLE 0x40000
#define PUSHBLOCK_PUSH_ACTIVE 0x1000000

typedef struct PUSH_BOUNDS {
    // size 0x18
    NUVEC min;
    NUVEC max; // 0xc
} PUSH_BOUNDS;

struct pushblock_s {
    u8 pad00[0x58];
    struct nuvec_s *position; // 0x58
    u8 pad5c[0x54];

    union { // size 0x18

        struct {              // size 0x18
            NUVEC bounds_min; // 0xb0
            NUVEC bounds_max; // 0xbc
        };

        PUSH_BOUNDS bounds; /* both corners, copied as one (MoveBlocksOverBlock) */
    }; // 0xb0

    union { // size 0x4
        u32 packed_state_flags;

        struct {               // size 0x4
            u8 state_flags[4]; // 0xc8
        };

        struct {                           // size 0x4
            u32 flag_000 : 1;              // 0xc8:0
            u32 flag_001 : 1;              // 0xc8:1
            u32 flag_002 : 1;              // 0xc8:2
            u32 : 2;                       // 0xc8:3
            u32 flag_005 : 1;              // 0xc8:5
            u32 flag_006 : 1;              // 0xc8:6
            u32 flag_007 : 1;              // 0xc8:7
            u32 snapped : 1;               // 0xc8:8
            u32 snapping : 1;              // 0xc8:9
            u32 blocked : 1;               // 0xc8:10
            u32 landed : 1;                // 0xc8:11
            u32 animation_positions : 3;   // 0xc8:12
            u32 snap_index : 3;            // 0xc8:15
            u32 push_visible : 1;          // 0xc8:18
            u32 unknown_flags_019_023 : 5; // 0xc8:19
            u32 push_active : 1;           // 0xc8:24
            u32 progress_state : 1;        // 0xc8:25
        };
    }; // 0xc8

    u8 padcc[0x8];
};

typedef struct WORLDINFO_s {
    u8 pad00[0x46bc];
    struct pushblock_s *push_blocks; // 0x46bc
    i32 push_block_count;            // 0x46c0
    u8 pad46c4[0xae8];
} WORLDINFO;

extern "C" PUSH_BLOCK *NearestPushBlock(WORLDINFO *, NUVEC *, f32);
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" PUSH_BLOCK *NearestPushBlock(WORLDINFO *opaque_world, NUVEC *position, f32 range) {
    WORLDINFO *world = opaque_world;
    if (world == NULL || position == NULL) {
        return NULL;
    }
    NUVEC minimum = {position->x - range, position->y - range, position->z - range};
    NUVEC maximum = {position->x + range, position->y + range, position->z + range};
    PUSH_BLOCK *nearest = NULL;
    f32 nearest_distance = 1000000000.0f;
    PUSH_BLOCK *block = world->push_blocks;
    for (i32 index = 0; index < world->push_block_count; ++index, ++block) {
        if ((block->packed_state_flags & PUSHBLOCK_PUSH_VISIBLE) == 0 || (block->packed_state_flags & PUSHBLOCK_PUSH_ACTIVE) == 0 ||
            (block->packed_state_flags & 0x100u) != 0) {
            continue;
        }
        NUVEC *candidate = block->position;
        if (candidate->x < minimum.x || candidate->x > maximum.x || candidate->z < minimum.z || candidate->z > maximum.z ||
            candidate->y < minimum.y || candidate->y > maximum.y) {
            continue;
        }
        f32 distance = NuVecDistSqr(position, candidate, NULL);
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest = block;
        }
    }
    return nearest;
}
