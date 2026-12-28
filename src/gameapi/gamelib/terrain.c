// from lb1 gameapi/gamelib/terrain.c

#include "../../nu2api/nu3d/nucamera.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/nuinline_fn_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#undef IS_SNAN

#undef IS_SNAN

void FullDeflect(NUVEC *normal, NUVEC *movement, NUVEC *result) {
    f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) + (-movement->z * normal->z) + 0.0003f;
    result->x = normal->x * deflection + movement->x;
    result->y = normal->y * deflection + movement->y;
    result->z = normal->z * deflection + movement->z;
}

void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result) {
    f32 reflection = (-movement->y * normal->y) + (-movement->x * normal->x) + (-movement->z * normal->z);
    result->x = normal->x * reflection * 2.0f + movement->x;
    result->y = normal->y * reflection * 2.0f + movement->y;
    result->z = normal->z * reflection * 2.0f + movement->z;
}

typedef struct TERRAIN_GROUP {
    NUVEC origin;       // 0x00
    void *data;         // 0x0c
    NUVEC bounds_min;   // 0x10
    NUVEC bounds_max;   // 0x1c
    u32 platform_flags; // 0x28
    i32 chunk_type;     // 0x2c
    i16 scene_index;    // 0x30
    i16 field_0x32;
    f32 radius; // 0x34
} TERRAIN_GROUP;

typedef struct TERRAIN_PLATFORM {
    NUMTX previous_matrix;
    NUMTX *scene_object; // 0x40
    i32 field_0x44;
    i16 terrain_group_index; // 0x48
    i16 scene_object_index;  // 0x4a

    union { // 0x4c
        u32 flags;

        struct {
            u32 rotating : 1;
            u32 hit : 1;
            u32 display_list_backed : 1;
        };
    };

    i16 bounce_frames; // 0x50
    u8 pad_0x52[2];
    f32 bounce_impulse;  // 0x54
    f32 bounce_offset;   // 0x58
    f32 bounce_velocity; // 0x5c
    f32 bounce_spring;   // 0x60
    f32 bounce_damping;  // 0x64
    u32 *instance_flags; // 0x68
} TERRAIN_PLATFORM;

typedef struct TERRAIN_TRACK_SLOT {
    void *id;
    i16 platform_index; // 0x04
    i16 flags;
    i16 platform_contact_state;
    i16 wall_contact_state;
    NUVEC impact_normal; // 0x0c
} TERRAIN_TRACK_SLOT;

typedef struct TERRAIN_CELL {
    i16 first_group;
    i16 group_count;
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
} TERRAIN_CELL;

typedef struct TERRAIN_INDEX_LEVEL {
    i16 entry_count;
    u8 pad_0x002[2];
    f32 center_x;
    f32 center_z;
    u8 scan_list[0x800];
} TERRAIN_INDEX_LEVEL;

typedef struct TERRSET {
    TERRAIN_GROUP *groups; // 0x00
    u32 pad04[(0x64 - 4) / 4];
    void *user_data;                // 0x64
    TERRAIN_PLATFORM *platforms;    // 0x68
    i16 active_platform_groups[96]; // 0x6c
    i32 active_platform_count;      // 0x12c
    f32 platform_query_min_x;       // 0x130
    u32 pad134;
    f32 platform_query_min_z; // 0x138
    f32 platform_query_max_x; // 0x13c
    u32 pad140;
    f32 platform_query_max_z; // 0x144
    void *spatial_nodes;      // 0x148
    i16 group_count;          // 0x14c
    u16 file_version;
    i32 group_index_count;                // 0x150
    i32 removed_platform_count;           // 0x154
    i16 removed_platforms[32];            // 0x158
    TERRAIN_TRACK_SLOT track_slots[64];   // 0x198
    TERRAIN_CELL cells[257];              // 0x798
    i32 minimum_height;                   // 0x1bac
    i32 used_cell_count;                  // 0x1bb0
    i16 *group_indices;                   // 0x1bb4
    TERRAIN_INDEX_LEVEL index_levels[17]; // 0x1bb8
    i32 max_group_indices;                // 0xa484
    i32 max_groups;                       // 0xa488
    i32 max_platforms;                    // 0xa48c
} TERRSET;

extern TERRSET *CurTerr;

i32 FindPlatInst(i32 instance) {
    i32 i;
    i32 found = -1;
    if (instance != -1) {
        for (i = 0; i < CurTerr->max_platforms; i++) {
            TERRAIN_PLATFORM *platform = &CurTerr->platforms[i];
            if (platform->scene_object != NULL && platform->scene_object_index == instance) {
                found = i;
                break;
            }
        }
    }
    return found;
}
