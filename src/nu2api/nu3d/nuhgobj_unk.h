// nu2api/nu3d/nuhgobj_unk.h: NUHGOBJ_EVAL and NUHGOBJ_RENDER_PART (the
// hierarchical-geometry object): the one definition. TCS layout, matching
// Batman as far as matched code reaches. Types only.

#pragma once

#include "nu3d_types.h"

struct nuhspecial_s;

typedef struct NUHGOBJ_RENDER_PART { // size 0x14
    const char *name;                // 0x00
    nuhspecial_s **rigid;            // 0x04
    nuhspecial_s *smooth;            // 0x08
    nuhspecial_s **alternate_rigid;  // 0x0c
    nuhspecial_s *alternate_smooth;  // 0x10
} NUHGOBJ_RENDER_PART;

typedef struct NUHGOBJ_EVAL {       // size 0x1cc
    u8 unknown_0[0xc];              // 0x00
    struct numtl_s **materials;     // 0x0c
    i32 material_count;             // 0x10
    u8 unknown_14[0x4c];            // 0x14
    i32 texture_count;              // 0x60
    NUHGOBJ_TEXTURE_ANIM *textures; // 0x64
    u8 unknown_68[0xa8];            // 0x68
    u8 pad110[0x118 - 0x110];
    struct nudisplay_list_s *display_list;    // 0x118
    u8 data_0x114[84];                        // 0x11c
    i32 joint_count;                          // 0x170
    NUHGOBJ_EVAL_JOINT *joints;               // 0x174
    NUMTX *bind_matrices;                     // 0x178
    NUMTX *inverse_bind;                      // 0x17c
    i32 joint_override_map_count;             // 0x180
    u8 *joint_override_map;                   // 0x184
    u8 data_0x180[4];                         // 0x188
    NUHGOBJ_POI *points;                      // 0x18c
    i32 point_index_count;                    // 0x190
    u8 *point_index_map;                      // 0x194
    i32 render_count;                         // 0x198
    NUHGOBJ_RENDER_PART *render_parts;        // 0x19c
    u8 unknown_198[4];                        // 0x1a0
    struct PC_HG_SHADOW_GROUP *shadow_groups; // 0x1a4
    u8 suppress_shadow_points;                // 0x1a8
    u8 unknown_1a1[11];                       // 0x1a9
    NUVEC bounds_min;                         // 0x1b4
    NUVEC bounds_max;                         // 0x1c0
} NUHGOBJ_EVAL;
