// from lb1 batman/unk_0067c070.cpp

#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
i32 g_nuWindState0 = 0;

i32 g_nuWindState1 = 0;

i32 g_nuWindState2 = 0;

i32 g_nuWindArg = 0;

i32 g_nuWindCount = 0;

u8 *g_nuWindBuf = 0;

void NuWindInit(void) {
    i32 n = g_nuWindCount;
    i32 i;
    g_nuWindState2 = 0;
    g_nuWindState1 = 0;
    g_nuWindState0 = 0;
    for (i = 0; i < n; i++) {
        *(u16 *)(g_nuWindBuf + i * 0x4c) = 0;
    }
}

struct NUWINDGROUP_s {
    u16 in_use;
    u8 pad2[0x4a];
};

// from saga-pc nu2api/nuwind.c
u8 *NuWindAllocateGrp(void) {
    i32 index;
    for (index = 0; index < g_nuWindCount; ++index) {
        if (((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use == 0) {
            ((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use = 1;
            return (u8 *)&((NUWINDGROUP_s *)g_nuWindBuf)[index];
        }
    }
    return 0;
}

void NuWindSetup(u8 **mem, i32 unused, i32 arg, i32 count) {
    g_nuWindCount = count;
    g_nuWindArg = arg;
    *mem = (u8 *)(((u32)*mem + 0xf) & ~0xf);
    g_nuWindBuf = *mem;
    *mem += count * 0x4c;
}

struct NuWMtx {
    u8 pad0[0x10];
    f32 m10;
    f32 m11;
    f32 m12;
    u8 pad1c[0x10];
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
};

struct NuWGrp {
    u16 in_use;
    u8 pad2[2];
    void *scene;
    void *special;
    NuWMtx *matrices;
    u8 pad10[0xc];
    u8 drawn;
    u8 visible;
    i16 matrix_count;
    u8 pad20[0x10];
    f32 near_distance;
    f32 far_distance;
    u8 pad38[0x14];
};

extern NuWGrp *g_nuWindCur;

// ref/saga-pc nu2api/nu3d/nuhspecial.h: the 12-byte special handle.
struct NuWSpecial {
    void *scene;           // 0x00
    void *special;         // 0x04
    void *display_special; // 0x08
};

typedef struct nuvec_s NUVEC;

struct nuhspecial_s;

struct numtx_s;

extern i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx, i32 unk);

struct NuWSrc {
    void *scene;
    u32 pad4;
    void *display_special;
};

struct NuWNewGrp {
    u16 in_use;
    u16 flags;
    void *scene;
    void *special;
    NuWMtx *matrices;

    struct {
        f32 x, y, z;
    } center;

    u8 drawn;
    u8 visible;
    i16 matrix_count;
    f32 value20;
    f32 value24;
    f32 radius_squared;
    f32 radius;
    f32 near_distance;
    f32 far_distance;
    f32 extended_radius_squared;
    f32 distance_range;
    f32 max_bend;
    f32 max_bend_squared;
    f32 contact_stiffness;
};

NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count, f32 value20, f32 value24, i32 flags, f32 near_distance,
                           f32 far_distance) {
    NuWNewGrp *group = (NuWNewGrp *)NuWindAllocateGrp();
    NuWMtx *matrix = matrices;
    i32 index;
    f32 min_x;
    f32 min_y;
    f32 min_z;
    f32 max_x;
    f32 max_y;
    f32 max_z;
    if (group == 0 || matrix == 0) {
        if (group) {
            group->in_use = 0;
        }
        return 0;
    }
    group->matrices = matrices;
    group->scene = source->scene;
    group->special = source->display_special;
    group->matrix_count = count;
    group->value20 = value20;
    group->value24 = value24;
    group->flags = (u16)flags;
    group->near_distance = near_distance;
    group->far_distance = far_distance;
    group->extended_radius_squared = far_distance * far_distance;
    group->distance_range = group->far_distance - group->near_distance;
    group->contact_stiffness = 0.2f;
    group->max_bend = 0.025f;
    group->max_bend_squared = 0.00062500004f;

    min_x = min_y = min_z = 10000000.0f;
    max_x = max_y = max_z = -10000000.0f;
    for (index = 0; index < count; ++index, ++matrix) {
        if (matrix->m30 < min_x) {
            min_x = matrix->m30;
        }
        if (matrix->m31 < min_y) {
            min_y = matrix->m31;
        }
        if (matrix->m32 < min_z) {
            min_z = matrix->m32;
        }
        if (matrix->m30 > max_x) {
            max_x = matrix->m30;
        }
        if (matrix->m31 > max_y && matrix->m31 < 2000000.0) {
            max_y = matrix->m31;
        }
        if (matrix->m32 > max_z) {
            max_z = matrix->m32;
        }
    }
    group->center.x = 0.5 * (max_x + min_x);
    group->center.y = 0.5 * (max_y + min_y);
    group->center.z = 0.5 * (max_z + min_z);
    group->radius_squared = 1.5 + ((0.5 * (max_x - min_x)) * ((max_x - min_x) * 0.5) + ((max_y - min_y) * 0.5) * (0.5 * (max_y - min_y)) +
                                   ((max_z - min_z) * 0.5) * (0.5 * (max_z - min_z)));
    group->extended_radius_squared += group->radius_squared;
    group->radius = NuFsqrt(group->radius_squared);
    return group;
}

struct NuWVec {
    f32 x, y, z;
};

void NuWindUpdateArray(NuWVec **positions);

struct Unk67d130Args {
    int v[8];
};

void FUN_009a9f70(int a) {
    Unk67d130Args s = {0};
    s.v[0] = a;
    NuWindUpdateArray((NuWVec **)s.v);
}

void NuWindDraw(void) {
    i32 instance;
    i32 index;
    NuWMtx *matrix;
    NuWGrp *group;
    f32 near_squared;
    f32 far_squared;
    f32 saved_m23;
    f32 saved_m33;
    f32 distance_squared;
    NuWSpecial special;
    special.special = 0;
    group = (NuWGrp *)g_nuWindBuf;
    for (index = 0; index < g_nuWindCount; ++index, ++group) {
        if (group->in_use != 0 && group->visible != 0) {
            g_nuWindCur = group;
            group->drawn = 0;
            matrix = group->matrices;
            near_squared = group->near_distance * group->near_distance;
            far_squared = group->far_distance * group->far_distance;
            for (instance = 0; instance < group->matrix_count; ++instance, ++matrix) {
                saved_m23 = matrix->m23;
                saved_m33 = matrix->m33;
                matrix->m33 = 1.0f;
                distance_squared =
                    (matrix->m30 - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) * (matrix->m30 - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) +
                    (matrix->m31 - global_camera.mtx.m31) * (matrix->m31 - global_camera.mtx.m31) +
                    (matrix->m32 - global_camera.mtx.m32) * (matrix->m32 - global_camera.mtx.m32);
                if (distance_squared < far_squared) {
                    if (near_squared > distance_squared) {
                        matrix->m23 = 0.0f;
                    } else {
                        matrix->m23 = 1.0e-11f;
                    }
                    special.scene = group->scene;
                    special.display_special = group->special;
                    if (NuSpecialDrawAt((nuhspecial_s *)&special, (numtx_s *)matrix, 0) != 0) {
                        group->drawn = 1;
                    }
                }
                matrix->m23 = saved_m23;
                matrix->m33 = saved_m33;
            }
        }
    }
}
