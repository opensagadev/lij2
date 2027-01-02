// from saga-pc legoapi/pushblocks.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct WORLDINFO_s;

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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern "C" void FUN_0048b1a0(nuhspecial_s *special);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct pushblock_s PUSH_BLOCK;
typedef struct pushblock_s pushblock_s;
#define PUSHBLOCK_PUSH_VISIBLE 0x40000

typedef struct PUSH_BOUNDS {
    u8 pad00[0x18];
} PUSH_BOUNDS;

struct pushblock_s {
    u8 pad00[0xbd];

    // size 0xd4

    union { // size 0x4
        f32 ground_offset;
        f32 vertical_penetration;
    }; // 0x00

    u8 padc1[0x18];

    union { // size 0x4
        struct pushblock_s *supporting_block;
        struct pushblock_s *block_below;
    }; // 0x1c

    u8 paddd[0x4];
    nuhspecial_s special; // 0xe1
    u8 paded[0x54];
    struct nuvec_s *position; // 0x141
    u8 pad145[0x1c];
    NUVEC snap_origin; // 0x161

    union { // size 0x18

        struct {              // size 0x18
            NUVEC bounds_min; // 0xb0
            NUVEC bounds_max; // 0xbc
        };

        PUSH_BOUNDS bounds; /* both corners, copied as one (MoveBlocksOverBlock) */
    }; // 0xb0

    u8 pad185[0x3c];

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

    u8 pad1c5[0x3];
};

typedef struct WORLDINFO_s {
    u8 pad00[0x46bc];
    struct pushblock_s *push_blocks; // 0x46bc
    i32 push_block_count;            // 0x46c0
    u8 pad46c4[0xae8];
} WORLDINFO;

extern "C" PUSH_BLOCK *BlockInBlock(WORLDINFO *, PUSH_BLOCK *, i32, PUSH_BLOCK **);
extern "C" void MoveBlocksOverBlock(WORLDINFO *, PUSH_BLOCK *, i32, NUVEC *);
#pragma pack(push, 1)
#pragma pack(pop)

extern f32 PushBlockGapEpsilon;
extern "C" PUSH_BLOCK *BlockInBlock(WORLDINFO *opaque_world, PUSH_BLOCK *opaque_block, i32 excluded, PUSH_BLOCK **support);

extern "C" void MoveBlocksOverBlock(WORLDINFO *opaque_world, PUSH_BLOCK *opaque_block, i32 excluded, NUVEC *delta) {
    WORLDINFO *world = opaque_world;
    PUSH_BLOCK *block = opaque_block;
    NUVEC *position;
    NUVEC box_min;
    NUVEC box_max;
    i32 index;
    if ((block->packed_state_flags & 0x400u) != 0) {
        return;
    }
    position = block->position;
    box_min = block->bounds_min;
    box_max = block->bounds_max;
    box_min.x = position->x + box_min.x;
    box_min.y += position->y;
    box_min.z = position->z + box_min.z;
    box_max.x = position->x + box_max.x;
    box_max.y += position->y;
    box_max.z = position->z + box_max.z;
    for (index = 0; index < world->push_block_count; ++index) {
        PUSH_BLOCK *other;
        NUVEC *other_position;
        NUVEC other_min;
        NUVEC other_max;
        NUVEC test_min;
        NUVEC test_max;
        if (index == excluded) {
            continue;
        }
        other = &world->push_blocks[index];
        if ((other->packed_state_flags & 0x04000000u) != 0 || (other->packed_state_flags & PUSHBLOCK_PUSH_VISIBLE) == 0) {
            continue;
        }
        other_position = other->position;
        if (other_position->y <= position->y) {
            continue;
        }
        other_min = other->bounds_min;
        other_max = other->bounds_max;
        test_min = box_min;
        test_max = box_max;
        test_min.x -= other_max.x;
        test_min.z -= other_max.z;
        test_max.x -= other_min.x;
        test_max.z -= other_min.z;
        if (PushBlockGapEpsilon > 0.0f) {
            test_min.x = PushBlockGapEpsilon + test_min.x;
            test_min.z += PushBlockGapEpsilon;
            test_max.x = test_max.x - PushBlockGapEpsilon;
            test_max.z = test_max.z - PushBlockGapEpsilon;
        }
        if (!(other_position->x >= test_min.x) || !(other_position->x <= test_max.x) || !(other_position->z >= test_min.z) ||
            !(other_position->z <= test_max.z)) {
            continue;
        }
        other->snap_origin = *other_position;
        other_position->x += delta->x;
        other_position->y -= delta->y;
        other->ground_offset -= delta->y;
        other_position->z = delta->z + other_position->z;
        other->packed_state_flags |= 4u;
        if (BlockInBlock(opaque_world, other, index, &other->supporting_block) != NULL) {
            other->packed_state_flags |= 0x400u;
        }
        FUN_0048b1a0(&other->special);
    }
}
