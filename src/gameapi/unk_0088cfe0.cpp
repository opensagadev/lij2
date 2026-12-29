// from lij1 legoapi/pushblocks.cpp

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
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct bolt_s;
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x1548];
} GAMEOBJECT;

struct WORLDINFO_s;
typedef struct pushblock_s PUSH_BLOCK;
typedef struct pushblock_s pushblock_s;
#define PUSHBLOCK_PROGRESS_STATE 0x2000000

typedef struct PUSH_BOUNDS {
    // size 0x18
    NUVEC min;
    NUVEC max; // 0xc
} PUSH_BOUNDS;

struct pushblock_s {
    u8 pad00[0x1c];

    union { // size 0x4
        struct pushblock_s *supporting_block;
        struct pushblock_s *block_below;
    }; // 0x1c

    u8 pad20[0x4];
    nuhspecial_s special; // 0x24
    u8 pad30[0x114];
    struct nuvec_s *position; // 0x144
    u8 pad148[0x60];

    union { // size 0x18

        struct {              // size 0x18
            NUVEC bounds_min; // 0xc8
            NUVEC bounds_max; // 0xd4
        };

        PUSH_BOUNDS bounds; /* both corners, copied as one (MoveBlocksOverBlock) */
    }; // 0xc8

    u8 pad1c0[0x4];

    union { // size 0x4
        u32 packed_state_flags;

        struct {               // size 0x4
            u8 state_flags[4]; // 0xe4
        };

        struct {                           // size 0x4
            u32 flag_000 : 1;              // 0xe4:0
            u32 flag_001 : 1;              // 0xe4:1
            u32 flag_002 : 1;              // 0xe4:2
            u32 : 2;                       // 0xe4:3
            u32 flag_005 : 1;              // 0xe4:5
            u32 flag_006 : 1;              // 0xe4:6
            u32 flag_007 : 1;              // 0xe4:7
            u32 snapped : 1;               // 0xe4:8
            u32 snapping : 1;              // 0xe4:9
            u32 blocked : 1;               // 0xe4:10
            u32 landed : 1;                // 0xe4:11
            u32 animation_positions : 3;   // 0xe4:12
            u32 snap_index : 3;            // 0xe4:15
            u32 push_visible : 1;          // 0xe4:18
            u32 unknown_flags_019_023 : 5; // 0xe4:19
            u32 push_active : 1;           // 0xe4:24
            u32 progress_state : 1;        // 0xe4:25
        };
    }; // 0xe4

    u8 pad1c8[0x8];
};

typedef struct WORLDINFO_s {
    u8 pad00[0x479c];
    struct pushblock_s *push_blocks; // 0x479c
    i32 push_block_count;            // 0x47a0
    u8 pad47a4[0xb8c];
} WORLDINFO;

extern "C" PUSH_BLOCK *BlockInBlock(WORLDINFO *, PUSH_BLOCK *, i32, PUSH_BLOCK **);
typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

typedef struct bolt_s {
    u8 pad00[0x88];
    NUVEC position; // 0x88
    u8 pad94[0x75];
    u8 index; // 0x109
    u8 pad10a[0x2];
    NUVEC bounds_min; // 0x10c
    NUVEC bounds_max; // 0x118
    u8 pad124[0x1c];
} BOLT;

extern "C" i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
extern f32 PushBlockGapEpsilon;
extern "C" f32 PushBlockOverlapShrink;

extern "C" PUSH_BLOCK *BlockInBlock(WORLDINFO *opaque_world, PUSH_BLOCK *opaque_block, i32 excluded, PUSH_BLOCK **support) {
    WORLDINFO *world = opaque_world;
    PUSH_BLOCK *block = opaque_block;
    NUVEC *position = block->position;
    i32 i;
    if (support != NULL) {
        *support = NULL;
    }
    for (i = 0; i < world->push_block_count; ++i) {
        PUSH_BLOCK *other;
        NUVEC *other_position;
        NUVEC offset;
        NUVEC minimum;
        NUVEC maximum;
        i32 overlap_x;
        i32 overlap_y;
        i32 overlap_z;
        f32 shrink;
        f32 epsilon;
        if (i == excluded) {
            continue;
        }
        other = &world->push_blocks[i];
        if ((other->packed_state_flags & PUSHBLOCK_PROGRESS_STATE) != 0) {
            continue;
        }
        if (NuSpecialGetVisibilityFn(&other->special) == 0) {
            continue;
        }
        other_position = other->position;
        offset = *position;
        offset.x -= other_position->x;
        offset.y -= other_position->y;
        offset.z -= other_position->z;
        minimum = other->bounds_min;
        maximum = other->bounds_max;
        minimum.x -= block->bounds_max.x;
        minimum.y -= block->bounds_max.y;
        minimum.z -= block->bounds_max.z;
        maximum.x -= block->bounds_min.x;
        maximum.y -= block->bounds_min.y;
        maximum.z -= block->bounds_min.z;
        shrink = PushBlockOverlapShrink;
        if (shrink > 0.0f) {
            minimum.x += shrink;
            minimum.y += shrink;
            minimum.z += shrink;
            maximum.x -= shrink;
            maximum.y -= shrink;
            maximum.z -= shrink;
        }
        epsilon = PushBlockGapEpsilon;
        overlap_x = offset.x > minimum.x + epsilon && offset.x < maximum.x - epsilon;
        overlap_y = offset.y > minimum.y && offset.y < maximum.y;
        overlap_z = offset.z > minimum.z + epsilon && offset.z < maximum.z - epsilon;
        if (support != NULL && overlap_x && overlap_z) {
            f32 gap = offset.y - maximum.y;
            if (gap > 0.0f) {
                if (*support != NULL) {
                    PUSH_BLOCK *previous = *support;
                    f32 previous_gap;
                    offset = *position;
                    offset.y -= previous->position->y;
                    maximum = previous->bounds_max;
                    maximum.y -= block->bounds_min.y;
                    if (shrink > 0.0f) {
                        maximum.y -= shrink;
                    }
                    previous_gap = offset.y - maximum.y;
                    if (previous_gap > gap) {
                        other->supporting_block = previous;
                        *support = other;
                    }
                } else {
                    *support = other;
                }
            }
        }
        if (overlap_x && overlap_y && overlap_z) {
            return other;
        }
    }
    return NULL;
}
