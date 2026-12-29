// from lij1 nu2api/nu3d/nutexanm_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct NUANIM_TIME2;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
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

typedef struct NUANIM_LEGACY_CURVE {
    u8 pad00[0xc];
    u32 flags; // 0xc
} NUANIM_LEGACY_CURVE;

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x51];
    u8 flags; // 0x51
    u8 pad52[0xe];
} NUHGOBJ_EVAL_JOINT;

struct numtx_s;
typedef struct numtx_s NUMTX;
extern "C" void __stdcall D3DXMatrixMultiply(numtx_s *result, numtx_s *left, numtx_s *right);

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x16c];
    NUHGOBJ_EVAL_JOINT *joints; // 0x16c
    u8 pad170[0x34];
    struct PC_HG_SHADOW_GROUP *shadow_groups; // 0x1a4
    u8 suppress_shadow_points;                // 0x1a8
    u8 pad1a9[0xb];
    NUVEC bounds_min; // 0x1b4
    NUVEC bounds_max; // 0x1c0
} NUHGOBJ_EVAL;

f32 (*Unk_CurveEvalUser_006eac00(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);
extern "C" int NuWindRand(void);

struct Unk6ebc90Mtx {
    u8 pad00[0x30];
};

void NuRndrCalcRandEllipsePos(f32 *out, void *vu0m, Unk6ebc90Mtx *m);
void NuRndrCalcRandCylinderPos(f32 *out, void *vu0m, Unk6ebc90Mtx *m);

struct PC_HG_SHADOW_ELLIPSE {
    u8 pad00[0x4];
    i32 flags; // 0x4
    u8 pad08[0x28];
};

struct PC_HG_SHADOW_CYLINDER {
    u8 pad00[0x4];
    i32 flags; // 0x4
    u8 pad08[0x38];
};

struct PC_HG_SHADOW_GROUP {
    // size 0x10
    PC_HG_SHADOW_ELLIPSE *ellipses;
    PC_HG_SHADOW_CYLINDER *cylinders; // 0x4
    u8 pad08[0x4];
    u8 ellipse_count;  // 0xc
    u8 cylinder_count; // 0xd
    u8 pad0e;
    u8 joint_index; // 0xf
};

extern i32 g_unk00eb5a2c;
i32 NuCameraClipTestExtents(NUVEC *mins, NUVEC *maxs, NUMTX *mtx, f32 r, i32 z);

i32 FUN_00691a20(NUHGOBJ_EVAL *object, NUMTX *world, NUMTX *joints, i32 count, NUVEC *positions, i32 exclusion_mask) {
    i32 i;
    i32 total;
    PC_HG_SHADOW_GROUP *group;
    i16 counts[256];
    i32 index;
    NUMTX combined;
    f32 point[4];

    if (g_unk00eb5a2c == 0) {
        return 0;
    }
    if (NuCameraClipTestExtents(&object->bounds_min, &object->bounds_max, world, 0.0f, 0) == 0) {
        return 0;
    }
    group = object->shadow_groups;
    if (group != NULL && object->suppress_shadow_points == 0) {
        total = 0;
        for (; group->joint_index != 255; ++group) {
            for (i = 0; i < group->ellipse_count; ++i) {
                if ((group->ellipses[i].flags & 1) == 0) {
                    ++total;
                }
            }
            for (i = 0; i < group->cylinder_count; ++i) {
                if ((group->cylinders[i].flags & 1) == 0) {
                    ++total;
                }
            }
        }
        if (total == 0) {
            return 1;
        }
        for (i = 0; i < total; ++i) {
            counts[i] = 0;
        }
        for (i = 0; i < count; ++i) {
            ++counts[(NuWindRand() >> 8) % total];
        }
        index = 0;
        for (group = object->shadow_groups; group->joint_index != 255; ++group) {
            i32 matrix_ready;

            if (count == 0) {
                continue;
            }
            matrix_ready = 0;
            for (i = 0; i < group->ellipse_count; ++i) {
                i32 j;

                if (exclusion_mask != 0 && (group->ellipses[i].flags & exclusion_mask) != 0) {
                    continue;
                }
                if (counts[index] != 0) {
                    if (matrix_ready == 0) {
                        D3DXMatrixMultiply(&combined, &joints[group->joint_index], world);
                        matrix_ready = 1;
                    }
                    for (j = 0; j < counts[index]; ++j) {
                        NuRndrCalcRandEllipsePos(point, &combined, (Unk6ebc90Mtx *)&group->ellipses[i]);
                        --count;
                        positions[count] = *(NUVEC *)point;
                    }
                }
                ++index;
            }
            for (i = 0; i < group->cylinder_count; ++i) {
                i32 j;

                if (exclusion_mask != 0 && (group->ellipses[i].flags & exclusion_mask) != 0) {
                    continue;
                }
                if (counts[index] != 0) {
                    if (matrix_ready == 0) {
                        D3DXMatrixMultiply(&combined, &joints[group->joint_index], world);
                        matrix_ready = 1;
                    }
                    for (j = 0; j < counts[index]; ++j) {
                        NuRndrCalcRandCylinderPos(point, &combined, (Unk6ebc90Mtx *)&group->cylinders[i]);
                        --count;
                        positions[count] = *(NUVEC *)point;
                    }
                }
                ++index;
            }
        }
    }
    return 1;
}
