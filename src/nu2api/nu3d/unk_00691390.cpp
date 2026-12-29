// from lij1 nu2api/nu3d/unk_00704900.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
struct AnimHdrView;
union DWA_CURVE_CELL;
struct nuanimbuff_s;

typedef struct nuvec_s {
    f32 x; // 0x0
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

extern numtx_s numtx_identity;

typedef struct NUANIM_TIME2 {
    // size 0x18
    f32 time;
    u8 pad04[0x14];
} NUANIM_TIME2;

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x50];
    u8 parent_index; // 0x50
    u8 flags;        // 0x51
    u8 pad52[0xe];
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_JOINT_OVERRIDE {
    u8 pad00[0xc];
    NUVEC translation; // 0xc
    u8 pad18[0x18];
    u8 joint_index; // 0x30
    u8 flags;       // 0x31
    u8 pad32[0x2];
} NUHGOBJ_JOINT_OVERRIDE;

struct numtx_s;
typedef struct numtx_s NUMTX;
extern void lij1_fn_006d46c0(void);

struct Unk0072e970Buf {
    i32 joint_count; // 0x0
    u8 pad04[0x4];
    void *joints; // 0x8
    u8 pad0c[0x4];
};

struct Unk0072e970Anim {
    u8 pad00[0x4];
    u16 count; // 0x4
};

struct Unk00704980Obj {
    u8 pad00[0x170];
    i32 f168; // 0x170
};

int FUN_0066dfc0(struct ani3_playheader_s *, float, struct ANI3_BUFFER *, int, int, void *);
typedef void (*FUN_0066dfc0_fn)(Unk0072e970Anim *anim, f32 t, Unk0072e970Buf *buf, i32 a, i32 b, Unk00704980Obj *obj);

void FUN_00640cc0(Unk0072e970Buf *buf, Unk00704980Obj *obj, void *a, void *b, f32 *v, void *c);
struct NUHGOBJ_EVAL;
i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint);

static __forceinline i32 JointRangeCount(Unk00704980Obj *obj, i32 first_joint) {
    i32 count;
    if (first_joint != 0) {
        count = findrange((NUHGOBJ_EVAL *)obj, first_joint) + 1;
    } else {
        count = obj->f168;
    }
    count -= first_joint;
    return count;
}

void FUN_00691280(Unk00704980Obj *obj, Unk0072e970Anim *anim, f32 time, void *a4, void *a5, void *a6, void *a7, void *a8);
struct nuanimbuff_s;
void NuAnimBuffCreateScratch(nuanimbuff_s *buffer);
void NuAnimBuffDestroyScratch(nuanimbuff_s *buffer);
void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count, void *override_data, numtx_s *matrices);

i32 FUN_00691390(Unk00704980Obj *obj, Unk0072e970Anim *anim, f32 time, void *matrices, i32 count) {
    i32 joint_count = obj->f168;
    if (joint_count < count) {
        return 0;
    }
    if (anim == NULL) {
        obj->f168 = count;
        NuHGobjEval((NUHGOBJ_EVAL *)obj, 0, anim, (numtx_s *)matrices);
        obj->f168 = joint_count;
        return 1;
    }
    if (anim->count != joint_count) {
        return 0;
    }
    if (anim->count < count) {
        return 0;
    }
    Unk0072e970Buf buffer;
    NUVEC root_translation;
    anim->count = count;
    obj->f168 = count;
    NuAnimBuffCreateScratch((nuanimbuff_s *)&buffer);
    buffer.joint_count = anim->count;
    f32 adjusted_time = time - 1.0;
    i32 first_joint = 0;
    i32 joints = JointRangeCount(obj, first_joint);
    ((FUN_0066dfc0_fn)FUN_0066dfc0)(anim, adjusted_time, &buffer, joints, first_joint, obj);
    FUN_00640cc0(&buffer, obj, matrices, NULL, &root_translation.x, NULL);
    NuAnimBuffDestroyScratch((nuanimbuff_s *)&buffer);
    anim->count = joint_count;
    obj->f168 = joint_count;
    return 1;
}

union DWA_CURVE_CELL;
struct AnimHdrView;

void NuAnimData2CalcTime(struct NUANIMDATA2 *, float, struct NUANIM_TIME2 *);
typedef void (*NuAnimData2CalcTime_fn)(AnimHdrView *animation, f32 frame, NUANIM_TIME2 *time);

void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats, u8 node_flags, NUANIM_TIME2 *time, NUHGOBJ_EVAL_JOINT *joint,
                                NUVEC *scale, NUVEC *parent_scale, NUMTX *matrix, NUHGOBJ_JOINT_OVERRIDE *override, NUVEC *root_translation,
                                NUVEC *locator_translation);

extern "C" void __stdcall D3DXMatrixMultiply(NUMTX *result, NUMTX *left, NUMTX *right);
extern i32 ddmaxjoints;

struct Unk00704b60Obj {
    u8 pad00[0x170];
    i32 joint_count;            // 0x170
    NUHGOBJ_EVAL_JOINT *joints; // 0x174
    u8 pad178[0x8];
    i32 override_map_count; // 0x180
    u8 *override_map;       // 0x184
};

struct Unk0072eb50Anim {
    u32 magic;       // 0x0
    i16 node_count;  // 0x4
    i16 curve_count; // 0x6
    u8 pad08[0x4];
    DWA_CURVE_CELL *curves; // 0xc
    i8 *curve_types;        // 0x10
    i8 *node_flags;         // 0x14
};

typedef void (*Unk00704b60RootFn)(NUMTX *, void *, NUVEC *, void *, NUVEC *, f32);

void NuHGobjEvalAnim2Root(Unk00704b60Obj *object, Unk0072eb50Anim *animation, f32 time, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices, Unk00704b60RootFn root_fn, void *root_data) {
    NUVEC scales[256];
    NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
    NUANIM_TIME2 anim_time;
    NUMTX local_matrix;
    NUVEC translation;
    NUVEC locator_translation;
    u8 i;
    if ((animation->magic & 0xffffff00) == 0x414e4900) {
        FUN_00691280((Unk00704980Obj *)object, (Unk0072e970Anim *)animation, time, (void *)override_count, overrides, matrices,
                     (void *)root_fn, root_data);
        return;
    }
    if (object->joint_count > ddmaxjoints) {
        ddmaxjoints = object->joint_count;
    }
    scales[255].x = 1.0f;
    scales[255].y = 1.0f;
    scales[255].z = 1.0f;
    ((NuAnimData2CalcTime_fn)NuAnimData2CalcTime)((AnimHdrView *)animation, time, &anim_time);
    if (override_count != 0) {
        memset(joint_overrides, 0, object->joint_count * 4);
        for (i = 0; i < override_count; ++i) {
            if (overrides[i].joint_index < object->override_map_count) {
                u8 index = object->override_map[overrides[i].joint_index];
                if (index != 255) {
                    joint_overrides[index] = &overrides[i];
                }
            }
        }
    }
    for (i = 0; i < object->joint_count; ++i) {
        NUMTX *output = &matrices[i];
        NUHGOBJ_JOINT_OVERRIDE *override_anim;
        DWA_CURVE_CELL *curves;
        i8 *types;
        i32 flags;
        if (i >= animation->node_count) {
            *output = numtx_identity;
            continue;
        }
        override_anim = override_count != 0 ? joint_overrides[i] : NULL;
        curves = (DWA_CURVE_CELL *)((u32)animation->curves + i * animation->curve_count * 4);
        types = &animation->curve_types[i * animation->curve_count];
        flags = animation->node_flags[i];
        if (i == 0) {
            PCBuildLegacySkeletalJoint(curves, types, flags, &anim_time, &object->joints[i], &scales[i],
                                       &scales[object->joints[i].parent_index], &local_matrix, override_anim, &translation,
                                       &locator_translation);
        } else {
            PCBuildLegacySkeletalJoint(curves, types, flags, &anim_time, &object->joints[i], &scales[i],
                                       &scales[object->joints[i].parent_index], &local_matrix, override_anim, NULL, NULL);
        }
        if (i == 0 && root_fn != NULL) {
            root_fn(&local_matrix, root_data, &translation, NULL, &locator_translation, 0.0f);
        }
        u8 parent = object->joints[i].parent_index;
        if (parent == 255) {
            if (flags & 0x40) {
                scales[i].x = 1.0f;
                scales[i].y = 1.0f;
                scales[i].z = 1.0f;
            }
            *output = local_matrix;
        } else {
            D3DXMatrixMultiply(output, &local_matrix, &matrices[parent]);
        }
    }
}

struct Unk0072ee60Anim {
    u8 pad00[0x4];
    u16 count; // 0x4
    u8 pad06[0xe];
};

void FUN_006917d0(Unk00704980Obj *obj, Unk0072ee60Anim *a1, f32 t1, Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5, void *a6,
                  void *a7, void *a8);

void FUN_00691940(Unk00704980Obj *obj, Unk0072ee60Anim *a1, f32 t1, Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5, void *a6,
                  void *a7, void *a8) {
    if ((*(u32 *)a1 & 0xffffff00) == 0x414e4900) {
        FUN_006917d0(obj, a1, t1, a2, t2, w, a4, a5, a6, a7, a8);
        return;
    }
    lij1_fn_006d46c0();
}

struct nuvec_s;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x168];
    i32 joint_count;            // 0x168
    NUHGOBJ_EVAL_JOINT *joints; // 0x16c
    u8 pad170[0x54];
} NUHGOBJ_EVAL;
