// from saga-pc legoapi/pushblocks.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct WORLDINFO_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct pushblock_s PUSH_BLOCK;
typedef struct pushblock_s pushblock_s;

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

extern "C" i32 TerrainBlockOnBlock(WORLDINFO *, PUSH_BLOCK *, NUVEC *, f32 *);
#pragma pack(push, 1)
#pragma pack(pop)

static __inline f32 PushblocksFabs(f32 value) {
    f32 result;
    *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
    return result;
}

extern "C" i32 TerrainBlockOnBlock(WORLDINFO *opaque_world, PUSH_BLOCK *block, NUVEC *points, f32 *heights) {
    i32 i;
    i32 j;
    if (points == NULL || heights == NULL) {
        return 0;
    }
    WORLDINFO *world = opaque_world;
    heights[0] = -10000.0f;
    heights[1] = -10000.0f;
    heights[2] = -10000.0f;
    heights[3] = -10000.0f;
    for (i = 0; i < world->push_block_count; ++i) {
        PUSH_BLOCK *other = &world->push_blocks[i];
        NUVEC min;
        NUVEC max;
        if (other == block) {
            continue;
        }
        max = min = *other->position;
        min.x -= PushblocksFabs(other->bounds_min.x);
        min.z -= PushblocksFabs(other->bounds_min.z);
        max.x += PushblocksFabs(other->bounds_max.x);
        max.y += PushblocksFabs(other->bounds_max.y);
        max.z += PushblocksFabs(other->bounds_max.z);
        for (j = 0; j < 4; ++j) {
            if (points[j].x > min.x && points[j].x < max.x && points[j].z > min.z && points[j].z < max.z) {
                heights[j] = max.y;
            }
        }
    }
    return 1;
}
