// from lb1 batman/unk_0067b780.cpp

#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

// saga-pc nu2api/nu3d/nuobject.h, size 0x40; only `active` has evidence here.
struct PC_NUFADEGROUP_s {
    i16 active; // 0x00
    u8 pad2[0xc - 2];
    void *terrain; // 0x0c
    u8 pad10[0x18 - 0x10];
    i16 *platforms; // 0x18
    u8 pad1c[0x2a - 0x1c];
    i16 count; // 0x2a
    u8 pad2c[0x40 - 0x2c];
};

i32 NuFadeObjDataIndex = 0;

static i32 NuFadeMaxDataPC = 0;

static i32 NuFadeMaxGroupsPC = 0;

i16 *NuFadeData = 0;

struct PC_NUFADEGROUP_s *NuFadeObjGroup = NULL;

// from saga-pc nu2api/nuobject.c (exact there, same size)
struct PC_NUFADEGROUP_s *NuFadeObjAllocateGrp(void) {
    i32 index;
    for (index = 0; index < NuFadeMaxGroupsPC; ++index) {
        if (!NuFadeObjGroup[index].active) {
            NuFadeObjGroup[index].active = 1;
            return &NuFadeObjGroup[index];
        }
    }
    return NULL;
}

// from saga-pc nu2api/nuobject.c
i16 *NuFadeObjAllocData(i32 count) {
    if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
        NuFadeObjDataIndex += count;
        return &NuFadeData[NuFadeObjDataIndex - count];
    }
    return NULL;
}

// from lb1 batman/unk_0067b780.cpp
#include <xmmintrin.h>

struct numtx_s;

struct PC_NUFADEGROUP_sLb1 {
    i16 active; // 0x0
    u8 pad02[0xa];
    void *terrain; // 0xc
    u8 pad10[0x8];
    i16 *platforms; // 0x18
    u8 pad1c[0xe];
    i16 count; // 0x2a
    u8 pad2c[0x14];
};

struct FadeGrpView {
    i16 active; // 0x0
    u8 pad02[0x2];
    void *scene;   // 0x4
    void *special; // 0x8
    u8 pad0c[0x8];
    numtx_s *matrices; // 0x14
    u8 pad18[0x10];
    u8 drawn;    // 0x28
    u8 in_range; // 0x29
    i16 count;   // 0x2a
    u8 pad2c[0x4];
    f32 near_distance; // 0x30
    f32 far_distance;  // 0x34
    u8 pad38[0x8];
};

extern i32 NuFadeObjEnabled;
extern FadeGrpView *NuFadeObjCurGrp;

struct FadeSpecial {
    void *scene;   // 0x0
    void *b;       // 0x4
    void *special; // 0x8
};

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef int (*NuSpecialDrawAt_fn)(struct nuhspecial_s *sp, numtx_s *mtx);

void NuFadeObjDraw(void) {
    i32 i;
    i32 g;
    numtx_s *matrix;
    FadeGrpView *group;
    f32 near_squared;
    f32 far_squared;
    f32 distance_squared;
    FadeSpecial special;
    special.b = NULL;
    if (NuFadeObjEnabled == 0) {
        return;
    }
    group = (FadeGrpView *)(*(struct PC_NUFADEGROUP_sLb1 **)&NuFadeObjGroup);
    for (g = 0; g < NuFadeMaxGroupsPC; ++g, ++group) {
        if (group->active && group->in_range) {
            NuFadeObjCurGrp = group;
            group->drawn = 0;
            matrix = group->matrices;
            near_squared = group->near_distance * group->near_distance;
            far_squared = group->far_distance * group->far_distance;
            if (matrix == NULL) {
                continue;
            }
            for (i = 0; i < group->count; ++i, ++matrix) {
                distance_squared =
                    (matrix->m30 - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) * (matrix->m30 - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) +
                    (matrix->m31 - global_camera.mtx.m31) * (matrix->m31 - global_camera.mtx.m31) +
                    (matrix->m32 - global_camera.mtx.m32) * (matrix->m32 - global_camera.mtx.m32);
                if (distance_squared < far_squared) {
                    if (distance_squared < near_squared) {
                        matrix->m23 = 0.0f;
                    } else {
                        matrix->m23 = 1.0e-11f;
                    }
                    special.scene = group->scene;
                    special.special = group->special;
                    if (((NuSpecialDrawAt_fn)NuSpecialDrawAt)((struct nuhspecial_s *)&special, matrix)) {
                        group->drawn = 1;
                    }
                }
            }
        }
    }
}

// from saga-pc nu2api/nuobject.c
void NuFadeObjSetup(variptr_u *buffer, variptr_u *buffer_end, i32 max_data, i32 max_groups) {
    NuFadeMaxDataPC = max_data;
    NuFadeMaxGroupsPC = max_groups;
    buffer->addr = (buffer->addr + 15) & ~15;
    NuFadeObjGroup = (struct PC_NUFADEGROUP_s *)buffer->void_ptr;
    buffer->addr += max_groups * sizeof(struct PC_NUFADEGROUP_s);
    buffer->addr = (buffer->addr + 15) & ~15;
    NuFadeData = (i16 *)buffer->void_ptr;
    buffer->addr += max_data * sizeof(i16);
}
