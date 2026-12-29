// from lij1 nu2api/nu3d/nuanim_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
struct NUANIM_TIME2;
typedef struct numtx_s NUMTX;

typedef struct nuanimbuff_s {
    u8 pad00[0x8];
    void *joints; // 0x8
    u8 pad0c[0x4];
} NUANIMBUFF;

extern struct ANI3_BUFFER *globalbuffer;

typedef struct nuvec4_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} NUVEC4;

typedef struct ANI3_JOINT {
    // size 0x30
    NUVEC4 translation;
    NUVEC4 rotation; // 0x10
    NUVEC4 scale;    // 0x20
} ANI3_JOINT;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct ANI3_JOINT;

typedef struct ANI3_BUFFER {
    u8 pad00[0x8];

    union { // size 0x4
        ANI3_JOINT *joints;
        f32 *animation_values;
    }; // 0x8

    u8 pad0c[0x4];
} ANI3_BUFFER;

typedef struct NUANIM_LEGACY_CURVE {
    u8 pad00[0xc];
    u32 flags; // 0xc
} NUANIM_LEGACY_CURVE;

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x51];
    u8 flags; // 0x51
    u8 pad52[0xe];
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_JOINT_OVERRIDE {
    // size 0x34
    NUVEC rotation;
    NUVEC translation;   // 0xc
    NUVEC scale;         // 0x18
    i16 rotation_max[3]; // 0x24
    i16 rotation_min[3]; // 0x2a
    u8 joint_index;      // 0x30
    u8 flags;            // 0x31
    u8 pad32[0x2];
} NUHGOBJ_JOINT_OVERRIDE;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x16c];
    NUHGOBJ_EVAL_JOINT *joints; // 0x16c
    u8 pad170[0x10];
    i32 joint_override_map_count; // 0x180
    u8 *joint_override_map;       // 0x184
    u8 pad188[0x44];
} NUHGOBJ_EVAL;

struct AnimBuffAngles {
    i32 x; // 0x0
    i32 y; // 0x4
    i32 z; // 0x8
};

#define LIMIT_JOINT_ANGLE(angle, maximum, minimum)                                                                                         \
    do {                                                                                                                                   \
        (angle) = (i32)((u32)(angle) & 0xffff);                                                                                            \
        if ((angle) >= 0x8000)                                                                                                             \
            (angle) -= 0x10000;                                                                                                            \
        if ((angle) > (maximum))                                                                                                           \
            (angle) = (maximum);                                                                                                           \
        else if ((angle) < (minimum))                                                                                                      \
            (angle) = (minimum);                                                                                                           \
    } while (0)

void NuAnimBuffProceduralAnimation(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides) {
    i32 i;
    ANI3_BUFFER *target = buffer != NULL ? buffer : (ANI3_BUFFER *)(*(NUANIMBUFF **)&globalbuffer);
    for (i = 0; i < override_count; ++i) {
        NUHGOBJ_JOINT_OVERRIDE *item = &overrides[i];
        ANI3_JOINT *joint;
        i32 index;
        u8 flags;
        AnimBuffAngles angles;
        if (item->joint_index >= object->joint_override_map_count) {
            continue;
        }
        index = object->joint_override_map[item->joint_index];
        if (index == 0xff) {
            continue;
        }
        joint = &target->joints[index];
        flags = item->flags;
        if ((flags & 1) != 0) {
            joint->rotation.x = item->rotation.x + joint->rotation.x;
            joint->rotation.y = item->rotation.y + joint->rotation.y;
            joint->rotation.z = item->rotation.z + joint->rotation.z;
            angles.x = (i32)(joint->rotation.x * 10430.3779296875);
            angles.y = (i32)(joint->rotation.y * 10430.3779296875);
            angles.z = (i32)(joint->rotation.z * 10430.3779296875);
            if ((flags & 8) != 0) {
                LIMIT_JOINT_ANGLE(angles.x, item->rotation_max[0], item->rotation_min[0]);
            }
            if ((flags & 0x10) != 0) {
                LIMIT_JOINT_ANGLE(angles.y, item->rotation_max[1], item->rotation_min[1]);
            }
            if ((flags & 0x20) != 0) {
                LIMIT_JOINT_ANGLE(angles.z, item->rotation_max[2], item->rotation_min[2]);
            }
            joint->rotation.x = (f32)(angles.x * 9.58738019107841e-05);
            joint->rotation.y = (f32)(angles.y * 9.58738019107841e-05);
            joint->rotation.z = (f32)(angles.z * 9.58738019107841e-05);
        }
        if ((flags & 4) != 0) {
            joint->scale.x = item->scale.x + joint->scale.x;
            joint->scale.y = item->scale.y + joint->scale.y;
            joint->scale.z = item->scale.z + joint->scale.z;
        }
        if ((flags & 2) != 0) {
            joint->translation.x = item->translation.x + joint->translation.x;
            joint->translation.y = item->translation.y + joint->translation.y;
            joint->translation.z = item->translation.z + joint->translation.z;
        }
    }
}

f32 (*Unk_CurveEvalUser_006e5aa0(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);
typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);
#pragma pack(push, 2)
#pragma pack(pop)
