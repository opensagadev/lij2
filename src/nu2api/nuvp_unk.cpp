// from lb1 nu2api/nuvp_unk.cpp

#include "nu2api_types.h"
#include "nu3d/nurndr_dbg.h"
#include "nucore/common.h"
#include "nucore/nuapi_unk.h"
#include "numath/numtx.h"
#include "numath/numtx_api.h"
#include "numath/nutrig_unk.h"
#include "numath/nuvec.h"
#include <stddef.h>
struct RndrStripVtx_s;
i32 FUN_0071d6a0(RndrStripVtx_s *, void *, void *, i32);

struct RndrVtx3d_s {
    f32 x, y, z;
    char pad0[0xc];
    u32 colour;
    f32 u, v;
};

i32 NuRndrLine3d(RndrVtx3d_s *vertices, void *material, void *matrix);

struct RndrStripVtx_s {
    NUVEC position;
    NUVEC normal;
    u32 colour;
    f32 u, v;
};

i32 FUN_0071d6a0(RndrStripVtx_s *vertices, void *material, void *matrix, i32 count);

i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix, void *material) {
    return FUN_0071d6a0((RndrStripVtx_s *)vertices, material, matrix, count);
}

// Same layout as RndrVtx3d_s, without its char array (which would add a
// security cookie).
struct Unk71dce0Vtx {
    f32 x, y, z;
    u32 pad0[3];
    u32 colour;
    f32 u, v;
};

void FUN_006def00(f32 x, f32 y, f32 z, f32 size) {
    Unk71dce0Vtx line[2];
    line[0].colour = 0xffffffff;
    line[1].colour = 0xffffffff;
    line[0].x = x - size;
    line[0].y = y;
    line[0].z = z;
    line[1].x = x + size;
    line[1].y = y;
    line[1].z = z;
    NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
    line[0].x = x;
    line[0].y = y - size;
    line[0].z = z;
    line[1].x = x;
    line[1].y = y + size;
    line[1].z = z;
    NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
    line[0].x = x;
    line[0].y = y;
    line[0].z = z - size;
    line[1].x = x;
    line[1].y = y;
    line[1].z = z + size;
    NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
}
