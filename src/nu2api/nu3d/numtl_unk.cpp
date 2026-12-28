// from lb1 nu2api/nu3d/numtl_unk.cpp

#include "nutex.h"

typedef struct nugscn_s NUGSCN;

// from saga nu2api/nu3d/nu3d_includes.cpp
typedef struct nugscn_s NUGSCN;

static NUNATIVETEX **g_unk00f829ac = 0;

NUNATIVETEX *NuTextureGetDimensions(i32 tex_id) {
    if (tex_id <= 0) {
        return 0;
    }
    return g_unk00f829ac[tex_id - 1];
}

void NuTexAddReference(i32 tex_id, NUGSCN *scene) {
    if (tex_id <= 0) {
        return;
    }
    NUNATIVETEX *tex = g_unk00f829ac[tex_id - 1];
    if (tex != 0) {
        tex->ref_count++;
    }
}

void NuTexRemoveReference(i32 tex_id) {
    NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
    if (tex != 0) {
        --tex->ref_count;
    }
}

i32 NuTexGetRefCount(i32 tex_id) {
    NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
    if (tex != 0) {
        return tex->ref_count;
    }
    return 0;
}
