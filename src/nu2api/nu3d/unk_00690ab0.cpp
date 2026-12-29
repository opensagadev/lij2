// from lij1 nu2api/nu3d/unk_00702760.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct nuanimbuff_s {
    int joint_count; // 0x0
    u8 pad04[0x4];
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

struct ANI3_JOINT;

typedef struct ANI3_BUFFER {
    // size 0x10
    i32 joint_count;
    u8 pad04[0x4];

    union { // size 0x4
        ANI3_JOINT *joints;
        f32 *animation_values;
    }; // 0x8

    u8 pad0c[0x4];
} ANI3_BUFFER;

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x60];
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x168];
    i32 joint_count;            // 0x168
    NUHGOBJ_EVAL_JOINT *joints; // 0x16c
    u8 pad170[0x54];
} NUHGOBJ_EVAL;

i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint);

typedef struct ani3_playheader_s {
    u8 pad00[0x4];
    u16 node_count; // 0x4
    u8 pad06[0x1a];
    f32 scale; // 0x20
    u8 pad24[0x18];
} ANI3_PLAYHEADER;

i32 FUN_0066dfc0(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer, i32 joint_count, i32 first_joint, void *object);

i32 FUN_0066efa0(ANI3_PLAYHEADER *anim, f32 frame, ANI3_BUFFER *buffer, f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object);

typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);

void FUN_00690ab0(ANI3_BUFFER *buffer, ANI3_PLAYHEADER *anim, f32 frame, i32 blend_anim, f32 blend, i32 first_joint, void *object,
                  ANI3_JOINT *out) {
    i32 count;
    NUHGOBJ_EVAL *eval = (NUHGOBJ_EVAL *)object;
    if (buffer == NULL) {
        buffer = (ANI3_BUFFER *)(*(NUANIMBUFF **)&globalbuffer);
    }
    buffer->joint_count = anim->node_count;
    if (first_joint != 0) {
        count = findrange(eval, first_joint) + 1;
    } else {
        count = eval->joint_count;
    }
    count -= first_joint;
    if (blend_anim != 0) {
        FUN_0066dfc0(anim, frame - 1.0f, buffer, count, first_joint, eval);
        if (out != NULL) {
            out->translation.x = buffer->joints->translation.x;
            out->translation.y = buffer->joints->translation.y;
            out->translation.z = -buffer->joints->translation.z;
            out->rotation.x = buffer->joints->rotation.x;
            out->rotation.y = buffer->joints->rotation.y;
            out->rotation.z = buffer->joints->rotation.z;
            out->scale.x = buffer->joints->scale.x;
            out->scale.y = buffer->joints->scale.y;
            out->scale.z = buffer->joints->scale.z;
        }
    } else {
        FUN_0066efa0(anim, frame - 1.0f, buffer, blend, count, first_joint, (f32 *)out, eval);
    }
}

#pragma pack(push, 2)
#pragma pack(pop)
