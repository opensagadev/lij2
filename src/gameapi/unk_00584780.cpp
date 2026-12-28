// from lb1 gameapi/unk_00584780.cpp

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "addpart_unk.h"
#include "gameobject_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "../nu2api/nu3d/nulightstate_unk.h"
u32 partseed = 0x5c0999;

char PartNullInstanceName[14] = "NULL instance";

void NuPartSetSeed(u32 seed) {
    partseed = seed;
}

i32 NuStrNCmp(const char *a, const char *b, i32 n);

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nuvisibilityresult_s {                   // size 0x2c
    i32 instance_count;                                 // 0x00
    struct nuvisioctree_s *octree;                      // 0x04
    struct NUGSCN_s *source_scene;                      // 0x08
    struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
    u8 unknown_10[4];                                   // 0x10
    struct visibility_instance_tree_s *instance_tree;   // 0x14
    void *portal_marker;                                // 0x18
    u8 *portal_bits;                                    // 0x1c
    u8 *clip_results;                                   // 0x20
    u8 *instance_tree_bits;                             // 0x24
    u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nugscn_instance_bounds_s { // size 0x20
    NUVEC4 center;                        // 0x00
    NUVEC4 extent;                        // 0x10
} NUGSCN_INSTANCE_BOUNDS;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct NUGSCN_s {                                      // size 0x20c
    i32 *texture_ids;                                          // 0x000
    i32 texture_count;                                         // 0x004
    struct nutexdim_s **textures;                              // 0x008
    struct numtl_s **materials;                                // 0x00c
    i32 material_count;                                        // 0x010
    i32 num_objects;                                           // 0x014
    struct nugobj_s **objects;                                 // 0x018
    i32 num_instances;                                         // 0x01c
    struct nuinstance_s *instances;                            // 0x020
    i32 special_count;                                         // 0x024
    struct nuspecial_legacy_s *specials;                       // 0x028
    u32 unknown_002c;                                          // 0x02c
    i32 spline_count;                                          // 0x030
    struct nugspline_s *splines;                               // 0x034
    u32 unknown_0038[2];                                       // 0x038
    struct NUGSCN_s **additional_scenes;                       // 0x040
    i32 frame_reset_marker;                                    // 0x044
    i16 num_instance_animations;                               // 0x048
    i16 num_instance_animation_data;                           // 0x04a
    struct nuinstanim_s *instance_animations;                  // 0x04c
    struct numtx_s *instance_animation_matrices;               // 0x050
    void **instance_animation_data;                            // 0x054
    i32 num_instance_ids;                                      // 0x058
    void *instance_ids;                                        // 0x05c
    i32 num_texture_anims;                                     // 0x060
    struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
    u16 *texture_anim_ids;                                     // 0x068
    i32 max_portals;                                           // 0x06c
    struct NUPORTAL *portals;                                  // 0x070
    i32 num_rooms;                                             // 0x074
    struct NUGSCNROOM_s *rooms;                                // 0x078
    u32 unknown_007c[8];                                       // 0x07c
    struct NUPORTAL_FRUSTUM *portal_frusta[16];                // 0x09c
    i32 num_portal_frusta;                                     // 0x0dc
    i32 camera_room;                                           // 0x0e0
    i32 portal_depth;                                          // 0x0e4
    u32 unknown_e8[2];                                         // 0x0e8
    i32 sphere_count;                                          // 0x0f0
    i32 portal_instance_count;                                 // 0x0f4
    struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
    NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
    u32 unknown_100[4];                                        // 0x100
    struct nudisplay_list_s *display_list;                     // 0x110
    u32 unknown_0114[3];                                       // 0x114
    NUVISIBILITYRESULT visibility;                             // 0x120
    u32 unknown_014c[3];                                       // 0x14c
    i32 shader_texture_animation_enabled;                      // 0x158
    u32 unknown_015c[3];                                       // 0x15c
    i32 character_version_selector;                            // 0x168
    u32 unknown_016c[0x19];                                    // 0x16c
    struct SCENE_FIXUP_NATIVE *native_scene;                   // 0x1d0

    struct {                                       // size 0xc
        u8 *data;                                  // 0x1d4
        u32 size;                                  // 0x1d8
        u32 unknown_08;                            // 0x1dc
    } ingest;                                      // 0x1d4
    struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
    u32 unknown_01e4[4];                           // 0x1e4
    u32 legacy_format;                             // 0x1f4
    u32 unknown_01f8[5];                           // 0x1f8
} NUGSCN;

char *NuSpecialGetName(nuhspecial_s *sp);

int NuSpecialExistsFn(nuhspecial_s *sp);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);

i32 NuGScnNumSpecials(NUGSCN *);

// from saga-pc gameapi/objectsall.cpp
i32 edpartLookupObjectInScene(char *name, NUGSCN *scene) {
    nuhspecial_s special;
    i32 count;
    i32 i;
    char *special_name;
    if (name[0] == 0) {
        return -1;
    }
    if (NuStrNCmp(name, PartNullInstanceName, 16) == 0) {
        return 9999;
    }
    if (scene == NULL) {
        return -1;
    }
    count = NuGScnNumSpecials(scene);
    for (i = 0; i < count; ++i) {
        NuGScnGetSpecial(&special, scene, i);
        if (NuSpecialExistsFn(&special)) {
            special_name = NuSpecialGetName(&special);
            if (NuStrNCmp(name, special_name, 16) == 0) {
                return i;
            }
        }
    }
    return -1;
}

extern void *unk_0109a944;

// from saga-pc gameapi/objectsall.cpp
i32 edpartLookupObject(char *name) {
    if (((NUGSCN *)unk_0109a944) == NULL) {
        return -1;
    }
    return edpartLookupObjectInScene(name, ((NUGSCN *)unk_0109a944));
}
