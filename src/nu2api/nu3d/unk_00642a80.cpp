// from lij1 nu2api/nu3d/nuanim_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>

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

typedef struct NUANIM_TIME2 {
    // size 0x18
    f32 time;
    u8 pad04[0x8];
    u32 time_mask; // 0xc
    u32 time_byte; // 0x10
    u8 pad14[0x4];
} NUANIM_TIME2;

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x40];
    // size 0x60
    NUMTX bind_matrix;
    NUVEC pivot; // 0x80
    u8 pad8c[0x5];
    u8 flags; // 0x91
    u8 pad92[0xe];
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_JOINT_OVERRIDE {
    // size 0x34
    NUVEC rotation;
    NUVEC translation;   // 0xc
    NUVEC scale;         // 0x18
    i16 rotation_max[3]; // 0x24
    i16 rotation_min[3]; // 0x2a
    u8 pad30;
    u8 flags; // 0x31
    u8 pad32[0x2];
} NUHGOBJ_JOINT_OVERRIDE;

struct numtx_s;
typedef struct numtx_s NUMTX;
typedef void (*Unk00703010JointFn)(NUMTX *matrix, void *data, void *extra);

typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    void *encoded;
} DWA_CURVE_CELL;

void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats, u8 node_flags, NUANIM_TIME2 *time, NUHGOBJ_EVAL_JOINT *joint,
                                NUVEC *scale, NUVEC *parent_scale, NUMTX *matrix, NUHGOBJ_JOINT_OVERRIDE *override, NUVEC *root_translation,
                                NUVEC *locator_translation);

void NuAnimCurve2SetApplyToJoint(DWA_CURVE_CELL *curves, i8 *formats, u8 node_flags, NUANIM_TIME2 *time, NUHGOBJ_EVAL_JOINT *joint,
                                 NUVEC *scale, NUVEC *parent_scale, NUMTX *matrix, NUHGOBJ_JOINT_OVERRIDE *joint_override) {
    PCBuildLegacySkeletalJoint(curves, formats, node_flags, time, joint, scale, parent_scale, matrix, joint_override, NULL, NULL);
}

typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);
#pragma pack(push, 2)
#pragma pack(pop)
