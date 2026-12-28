// from lb1 nu2api/nu3d/nucamera_gen.cpp

#include "../nu2api_types.h"
#include "../numath/nufloat.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/nuvec.h"
#include "nu3d_types.h"
#include "../numath/nuinline_fn_unk.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "nucamera.h"
#include "nugscn_unk.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
i32 g_unk00fd65c8 = 0;

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtreenode_s { // size 0x20
    NUVEC minimum;                   // 0x00
    NUVEC maximum;                   // 0x0c
    u16 children[2];                 // 0x18
    u16 instance_count;              // 0x1c
    u16 first_instance;              // 0x1e
} NUVISIBOXTREENODE;

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtree_s { // size 0x1c
    u32 unknown_00;              // 0x00
    u32 root_count;              // 0x04
    u32 *roots;                  // 0x08
    f32 *far_clip;               // 0x0c
    u16 *instances;              // 0x10
    u32 unknown_14;              // 0x14
    NUVISIBOXTREENODE *nodes;    // 0x18
} NUVISIBOXTREE;

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);

// from saga-pc nu2api/nu3d_includes.cpp
void BoxTreeRndrRec(NUVISIBOXTREE *tree, u8 *results, NUVISIBOXTREENODE *node, i32 instance_count, f32 far_clip, NUGSCN *scene) {
    if (node->children[0] == 0xffff) {
        i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum, &numtx_identity, far_clip, 0);
        u32 instance = tree->instances[node->first_instance];
        results[instance >> 2] |= clip << ((instance & 3) * 2);
    } else {
        i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum, &numtx_identity, far_clip, 1);
        if (clip == 0) {
            return;
        }
        if (clip == 1) {
            for (i32 i = 0; i < node->instance_count; ++i) {
                u32 instance = tree->instances[node->first_instance + i];
                results[instance >> 2] |= 1 << ((instance & 3) * 2);
            }
        } else {
            BoxTreeRndrRec(tree, results, &tree->nodes[node->children[0]], instance_count, far_clip, scene);
            BoxTreeRndrRec(tree, results, &tree->nodes[node->children[1]], instance_count, far_clip, scene);
        }
    }
}

struct NuBoxTreeVisibility {
    i32 instance_count;  // 0x00
    u32 unknown_04;      // 0x04
    NUVISIBOXTREE *tree; // 0x08
    u32 unknown_0c[5];   // 0x0c
    u8 *clip_results;    // 0x20
    u32 unknown_24;      // 0x24
    u32 state;           // 0x28
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuVisiBoxTree(NuBoxTreeVisibility *visibility, NUGSCN *scene) {
    if (visibility->tree != NULL && g_unk00fd65c8 != 0) {
        for (u32 i = 0; i < visibility->tree->root_count; ++i) {
            NUVISIBOXTREE *tree = visibility->tree;
            BoxTreeRndrRec(tree, visibility->clip_results, &tree->nodes[tree->roots[i]], visibility->instance_count, tree->far_clip[i],
                           scene);
        }
        visibility->state |= 8;
    } else {
        visibility->state &= ~8;
    }
}
