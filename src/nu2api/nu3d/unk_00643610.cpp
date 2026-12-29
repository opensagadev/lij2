// from lij1 nu2api/nu3d/nutexanm_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct NURAND;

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

struct numtl_s;
typedef i32 NUANG;

typedef struct NUANGVEC {
    // size 0xc
    NUANG x;
    NUANG y; // 0x4
    NUANG z; // 0x8
} NUANGVEC;

typedef struct NUANIM_LEGACY_CURVE {
    u8 pad00[0x10];
} NUANIM_LEGACY_CURVE;

typedef struct NUANIM_LEGACY_SET {
    u8 pad00[0x10];
} NUANIM_LEGACY_SET;

typedef struct NUANIM_TIME2 {
    // size 0x18
    f32 time;
    f32 time_offset; // 0x4
    i32 chunk;       // 0x8
    u32 time_mask;   // 0xc
    u32 time_byte;   // 0x10
    i32 chunk_frame; // 0x14
} NUANIM_TIME2;

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x50];
    u8 parent_index; // 0x50
    u8 pad51[0xf];
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_JOINT_OVERRIDE {
    // size 0x34
    NUVEC rotation;
    NUVEC translation; // 0xc
    u8 pad18[0x18];
    u8 joint_index; // 0x30
    u8 pad31[0x3];
} NUHGOBJ_JOINT_OVERRIDE;

typedef struct PC_TEXTURE_ANIM_LIST {
    // size 0xc
    void *first;
    u8 pad04[0x8];
    struct PC_TEXTURE_ANIM_LIST *next; // 0xc
    u8 pad10[0x4];
} PC_TEXTURE_ANIM_LIST;

struct numtx_s;
typedef struct numtx_s NUMTX;
extern PC_TEXTURE_ANIM_LIST *g_unk00fd656c;

static void AnimationDiagnosticNoOp(...) {
}

struct NuTexAnmProg {
    u8 pad00[0x28];
    int onSignal[0x20];   // 0x28
    int offSignal[0x20];  // 0xa8
    unsigned int onMask;  // 0x128
    unsigned int offMask; // 0x12c
    u8 pad130[0x88];
    unsigned short mask; // 0x1b8
    short ops[1];        // 0x1ba
};

static i32 EvalVars(i32 condition, i32 texture, i32 value) {
    switch (condition) {
        case 0:
            if (texture == value) {
                return 1;
            }
            break;
        case 1:
            if (texture < value) {
                return 1;
            }
            break;
        case 2:
            if (texture > value) {
                return 1;
            }
            break;
        case 3:
            if (texture <= value) {
                return 1;
            }
            break;
        case 4:
            if (texture >= value) {
                return 1;
            }
            break;
        case 5:
            if (texture != value) {
                return 1;
            }
            break;
    }
    return 0;
}

typedef struct PC_TEXTURE_ANIM_ENV {
    // size 0xec
    void *program;
    i32 instruction_index;    // 0x4
    i32 loop_counts[16];      // 0x8
    i32 loop_starts[16];      // 0x48
    i32 loop_depth;           // 0x88
    i32 return_stack[16];     // 0x8c
    i32 call_depth;           // 0xcc
    i32 wait_base;            // 0xd0
    i32 wait_random;          // 0xd4
    i32 wait_remaining;       // 0xd8
    struct numtl_s *material; // 0xdc
    u16 *texture_ids;         // 0xe0
    i32 texture_index;        // 0xe4
    u8 pade8[0x4];
} PC_TEXTURE_ANIM_ENV;

struct TEXTURE_ANIMATION {
    // size 0x20
    TEXTURE_ANIMATION *next;
    u8 pad04[0x4];
    u16 *texture_ids; // 0x8
    u8 pad0c[0x4];
    struct numtl_s *material; // 0x10
    u8 pad14[0xc];
};

extern "C" u32 nta_sig_off;
extern "C" u32 nta_sig_on;
extern u16 nta_script_mask;
extern i32 nta_iframetime;

struct TexAnmObj6e9fd0 {
    u8 pad00[0xdc];
};

void TexAnmResetByID_712620(int, struct TexAnmObj712620 *);
typedef void (*TexAnmResetByID_712620_fn)(i32 id, TexAnmObj6e9fd0 *skip);

struct NURAND;
i32 NuRand(NURAND *rand);
extern NURAND texanim_rand;

struct Unk006ea070Material {
    u8 pad00[0x74];
    u16 tex_id; // 0x74
    u8 pad76[0x20e];
    i32 diffuse_map_tex_id; // 0x284
};

#define UNK_006ea070_MAX(a, b) ((a) > (b) ? (a) : (b))
#define UNK_006ea070_MIN(a, b) ((a) < (b) ? (a) : (b))

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *env) {
    NuTexAnmProg *program = (NuTexAnmProg *)env->program;
    if (program == NULL || (program->mask & nta_script_mask) == 0) {
        return;
    }
    Unk006ea070Material *material = (Unk006ea070Material *)env->material;
    if ((nta_sig_off & program->offMask) != 0) {
        for (i32 i = 0; i < 32; ++i) {
            if ((nta_sig_off & program->offMask & (1 << i)) != 0) {
                env->instruction_index = program->offSignal[i];
                env->wait_remaining = 0;
                env->call_depth = 0;
                env->loop_depth = 0;
                break;
            }
        }
    }
    if ((nta_sig_on & program->onMask) != 0) {
        for (i32 i = 0; i < 32; ++i) {
            if ((nta_sig_on & program->onMask & (1 << i)) != 0) {
                env->instruction_index = program->onSignal[i];
                env->wait_remaining = 0;
                env->call_depth = 0;
                env->loop_depth = 0;
                break;
            }
        }
    }
    if (env->wait_remaining != 0) {
        env->wait_remaining -= nta_iframetime;
    }
    if (env->wait_remaining <= 0) {
        i32 done = 0;
        do {
            switch (program->ops[env->instruction_index]) {
                case 7:
                    env->wait_base = program->ops[env->instruction_index + 1];
                    env->wait_random = program->ops[env->instruction_index + 2];
                    env->instruction_index += 3;
                    break;
                case 9:
                    env->instruction_index = program->ops[env->instruction_index + 1];
                    break;
                case 11:
                    if (EvalVars(program->ops[env->instruction_index + 1], env->texture_index, program->ops[env->instruction_index + 2])) {
                        env->instruction_index = program->ops[env->instruction_index + 3];
                    } else {
                        env->instruction_index += 4;
                    }
                    break;
                case 10:
                    if (env->call_depth >= 16) {
                        AnimationDiagnosticNoOp(env->instruction_index);
                    }
                    env->return_stack[env->call_depth] = env->instruction_index + 2;
                    ++env->call_depth;
                    env->instruction_index = program->ops[env->instruction_index + 1];
                    break;
                case 12:
                    if (env->call_depth == 0) {
                        AnimationDiagnosticNoOp(env->instruction_index);
                    }
                    --env->call_depth;
                    env->instruction_index = env->return_stack[env->call_depth];
                    break;
                case 13:
                    if (env->loop_depth >= 16) {
                        AnimationDiagnosticNoOp(env->instruction_index);
                    }
                    env->loop_counts[env->loop_depth] = program->ops[env->instruction_index + 1];
                    if (program->ops[env->instruction_index + 2] != 0) {
                        env->loop_counts[env->loop_depth] += NuRand(&texanim_rand) % program->ops[env->instruction_index + 2];
                    }
                    env->instruction_index += 3;
                    env->loop_starts[env->loop_depth] = env->instruction_index;
                    ++env->loop_depth;
                    break;
                case 14:
                    if (env->loop_depth == 0) {
                        AnimationDiagnosticNoOp(env->instruction_index);
                    }
                    if (env->loop_counts[env->loop_depth - 1] == 0) {
                        --env->loop_depth;
                        ++env->instruction_index;
                    } else {
                        env->instruction_index = env->loop_starts[env->loop_depth - 1];
                        --env->loop_counts[env->loop_depth - 1];
                    }
                    break;
                case 15:
                    if (env->loop_depth == 0) {
                        AnimationDiagnosticNoOp(env->instruction_index);
                    }
                    if (!EvalVars(program->ops[env->instruction_index + 1], env->texture_index, program->ops[env->instruction_index + 2]) &&
                        env->loop_counts[env->loop_depth - 1] != 0) {
                        env->instruction_index = env->loop_starts[env->loop_depth - 1];
                        --env->loop_counts[env->loop_depth - 1];
                    } else {
                        env->instruction_index += 3;
                        --env->loop_depth;
                    }
                    break;
                case 17:
                    ((TexAnmResetByID_712620_fn)TexAnmResetByID_712620)(program->ops[env->instruction_index + 1], (TexAnmObj6e9fd0 *)env);
                    env->instruction_index += 2;
                    break;
                case 0:
                    env->texture_index = program->ops[env->instruction_index + 1];
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 2;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                case 1:
                    env->texture_index = NuRand(&texanim_rand) % program->ops[env->instruction_index + 1];
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 2;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                case 2:
                    env->texture_index = UNK_006ea070_MIN(program->ops[env->instruction_index + 3],
                                                          UNK_006ea070_MAX(program->ops[env->instruction_index + 2],
                                                                           env->texture_index + program->ops[env->instruction_index + 1]));
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 4;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                case 3: {
                    i32 range = program->ops[env->instruction_index + 2] - program->ops[env->instruction_index + 1] + 1;
                    i32 texture = program->ops[env->instruction_index + 1] + NuRand(&texanim_rand) % range;
                    env->texture_index =
                        UNK_006ea070_MIN(program->ops[env->instruction_index + 4],
                                         UNK_006ea070_MAX(program->ops[env->instruction_index + 3], env->texture_index + texture));
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 5;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                }
                case 4:
                    env->wait_remaining += program->ops[env->instruction_index + 1];
                    if (program->ops[env->instruction_index + 2] != 0) {
                        env->wait_remaining += NuRand(&texanim_rand) % program->ops[env->instruction_index + 2];
                    }
                    env->instruction_index += 3;
                    done = 1;
                    break;
                case 16:
                    done = 1;
                    break;
                default:
                    break;
            }
        } while (!done);
    }
    if (env->wait_remaining < 0) {
        env->wait_remaining = 0;
    }
}

void FUN_006442f0(TEXTURE_ANIMATION *animation);
extern "C" void __stdcall D3DXMatrixMultiply(numtx_s *result, numtx_s *left, numtx_s *right);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);

typedef struct NUANIM_LEGACY_CHUNK {
    u8 pad00[0x8];
    NUANIM_LEGACY_SET **curve_sets; // 0x8
} NUANIM_LEGACY_CHUNK;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x170];
    i32 joint_count;            // 0x170
    NUHGOBJ_EVAL_JOINT *joints; // 0x174
    NUMTX *bind_matrices;       // 0x178
    u8 pad17c[0x4];
    i32 joint_override_map_count; // 0x180
    u8 *joint_override_map;       // 0x184
    u8 pad188[0x44];
} NUHGOBJ_EVAL;

typedef struct NUANIM_LEGACY_HEADER {
    // size 0x10
    f32 duration;
    u8 pad04[0x4];
    i32 chunk_count;                     // 0x8
    struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *, NUANIM_TIME2 *, NUANIM_LEGACY_SET *, NUANIM_TIME2 *, f32, NUHGOBJ_EVAL_JOINT *,
                                      NUVEC *, NUVEC *, NUMTX *, NUHGOBJ_JOINT_OVERRIDE *);

static void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame, NUANIM_TIME2 *time);
extern i32 ddmaxjoints;

void FUN_00644540(void) {
    PC_TEXTURE_ANIM_LIST *list;
    for (list = g_unk00fd656c; list != NULL; list = list->next) {
        FUN_006442f0((TEXTURE_ANIMATION *)list->first);
    }
}

void NuMtxSetRotateXYZUnk(struct numtx_s *, struct CutAngVec3 *);
typedef void (*NuMtxSetRotateXYZUnk_fn)(NUMTX *m, NUANGVEC *angles);

extern struct Unk029f3eecHook g_unk029f3eec;

void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count, void *override_data, NUMTX *matrices) {
    NUHGOBJ_JOINT_OVERRIDE *overrides = (NUHGOBJ_JOINT_OVERRIDE *)override_data;
    NUHGOBJ_JOINT_OVERRIDE *override_by_joint[256];
    u8 i;
    if (override_count != 0) {
        memset(override_by_joint, 0, object->joint_count * sizeof(override_by_joint[0]));
        for (i = 0; i < override_count; ++i) {
            if (overrides[i].joint_index < object->joint_override_map_count) {
                u8 joint = object->joint_override_map[overrides[i].joint_index];
                if (joint != 0xff) {
                    override_by_joint[joint] = &overrides[i];
                }
            }
        }
    }
    for (i = 0; i < object->joint_count; ++i) {
        NUMTX *output = &matrices[i];
        NUMTX *local;
        NUMTX transformed;
        NUMTX rotation;
        NUHGOBJ_JOINT_OVERRIDE *item = override_count != 0 ? override_by_joint[i] : NULL;
        if (item != NULL) {
            NUANGVEC angles;
            f64 angle = item->rotation.x * 10430.3779296875;
            transformed = object->bind_matrices[i];
            local = &transformed;
            angles.x = (i32)angle;
            angle = item->rotation.y * 10430.3779296875;
            angles.y = (i32)angle;
            angle = item->rotation.z * 10430.3779296875;
            angles.z = (i32)angle;
            ((NuMtxSetRotateXYZUnk_fn)NuMtxSetRotateXYZUnk)(&rotation, &angles);
            NuMtxTranslate(&rotation, &item->translation);
            D3DXMatrixMultiply(local, &rotation, local);
        } else {
            local = &object->bind_matrices[i];
        }
        if (object->joints[i].parent_index == 0xff) {
            *output = *local;
        } else {
            D3DXMatrixMultiply(output, local, &matrices[object->joints[i].parent_index]);
        }
    }
    (*(NUANGVEC *)&g_unk029f3eec).x = 0;
    (*(NUANGVEC *)&g_unk029f3eec).y = 0;
    (*(NUANGVEC *)&g_unk029f3eec).z = 0;
}

extern "C" f32 NuFloor(f32 value);

static void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame, NUANIM_TIME2 *time) {
    i32 chunk_frame;
    u32 shift;
    if (frame >= animation->duration) {
        if (animation->duration == 1.0f) {
            time->time = 1.0f;
            time->chunk = 0;
            time->time_byte = 0;
            time->time_mask = 1;
            return;
        }
        time->time = animation->duration - (f64)0.01f;
    } else if (frame < 1.0f) {
        time->time = 1.0f;
    } else {
        time->time = frame;
    }
    time->chunk = ((i32)time->time - 1) >> 5;
    if (time->chunk >= animation->chunk_count) {
        time->chunk = animation->chunk_count - 1;
    }
    time->time_offset = time->time - (i32)((u32)time->chunk << 5);
    chunk_frame = (i32)NuFloor(time->time_offset) - 1;
    time->chunk_frame = chunk_frame;
    time->time_byte = (u8)(chunk_frame / 8);
    shift = (u32)(chunk_frame % 8 + 1);
    time->time_mask = (u8)((1 << shift) - 1);
}

void (*Unk_CalcTimeUser_006eac00(void))(NUANIM_LEGACY_HEADER *, f32, NUANIM_TIME2 *);
void AnimationDiagnosticNoOp(...);
f32 (*Unk_CurveEvalUser_006eac00(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);

void NuHGobjEvalAnimBlend(NUHGOBJ_EVAL *object, NUANIM_LEGACY_HEADER *animation_a, f32 frame_a, NUANIM_LEGACY_HEADER *animation_b,
                          f32 frame_b, f32 blend, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices) {
    NUVEC scales[256];
    NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
    NUMTX local_matrix;
    NUANIM_TIME2 time_a;
    NUANIM_TIME2 time_b;
    NUANIM_LEGACY_CHUNK *chunk_a;
    NUANIM_LEGACY_CHUNK *chunk_b;
    u8 index;
    if (object->joint_count > ddmaxjoints) {
        ddmaxjoints = object->joint_count;
    }
    scales[255].x = 1.0f;
    scales[255].y = 1.0f;
    scales[255].z = 1.0f;
    NuAnimDataCalcTime(animation_a, frame_a, &time_a);
    chunk_a = animation_a->chunks[time_a.chunk];
    NuAnimDataCalcTime(animation_b, frame_b, &time_b);
    chunk_b = animation_b->chunks[time_b.chunk];
    if (override_count != 0) {
        memset(joint_overrides, 0, object->joint_count * sizeof(joint_overrides[0]));
        for (index = 0; index < override_count; ++index) {
            u8 override_index = overrides[index].joint_index;
            if (override_index < object->joint_override_map_count) {
                u8 joint_index = object->joint_override_map[override_index];
                if (joint_index != 0xff) {
                    joint_overrides[joint_index] = &overrides[index];
                }
            }
        }
    }
    for (index = 0; index < object->joint_count; ++index) {
        NUMTX *output = &matrices[index];
        NUHGOBJ_JOINT_OVERRIDE *joint_override = override_count != 0 ? joint_overrides[index] : NULL;
        NUMTX *local;
        if (chunk_a->curve_sets[index] != NULL && chunk_b->curve_sets[index] != NULL) {
            NuAnimCurveSetApplyBlendToJoint2(chunk_a->curve_sets[index], &time_a, chunk_b->curve_sets[index], &time_b, blend,
                                             &object->joints[index], &scales[index], &scales[object->joints[index].parent_index],
                                             &local_matrix, joint_override);
            local = &local_matrix;
        } else {
            local = &object->bind_matrices[index];
        }
        if (object->joints[index].parent_index == 0xff) {
            *output = *local;
        } else {
            D3DXMatrixMultiply(output, local, &matrices[object->joints[index].parent_index]);
        }
    }
}
