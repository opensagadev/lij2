// from lb1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <float.h>
#include <string.h>
typedef struct cut_load_focus_target_s CUT_LOAD_FOCUS_TARGET;
typedef struct cut_load_sound_state_s CUT_LOAD_SOUND_STATE;
struct NUHGOBJ_JOINT_OVERRIDE;
struct numtl_s;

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

struct numtl_s;

typedef struct NUANIM_TIME2 {
    // size 0x18
    f32 time;
    u8 pad04[0x14];
} NUANIM_TIME2;

struct numtx_s;
typedef struct numtx_s NUMTX;

typedef struct nuvec4_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} NUVEC4;

typedef struct nugscn_s {
    u8 pad00[0x8];
    struct nutexdim_s **textures; // 0x8
    struct numtl_s **materials;   // 0xc
    u8 pad10[0x1fc];
} NUGSCN;

struct nugscn_s;

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

struct nuvec_s;
extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

struct nuvec4_s;

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxPreTranslate(NUMTX *m, NUVEC *t);
void NuMtxTranspose(NUMTX *m, NUMTX *m0);
void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct cut_load_locator_s {
    // size 0x64
    NUMTX matrix;
    NUVEC pivot;                            // 0x40
    f32 scale;                              // 0x4c
    struct NUANIMDATA2_SKELETAL *animation; // 0x50
    u8 pad54[0x4];
    u8 flags;      // 0x58
    u8 type_index; // 0x59
    u8 pad5a[0xa];
} CUT_LOAD_LOCATOR;

typedef union DWA_FRAME_HEADER {
    f32 duration;
    i32 magic;
} DWA_FRAME_HEADER;

typedef struct NUANIMDATA2 {
    // size 0x14
    DWA_FRAME_HEADER header;
    u8 pad04[0x10];
} NUANIMDATA2;

typedef struct NUANIMDATA2_SKELETAL {
    // size 0x18
    NUANIMDATA2 prefix;
    u8 pad14[0x4];
} NUANIMDATA2_SKELETAL;

typedef struct ANI3_HEADER {
    // size 0x3c
    i32 magic;
    u8 pad04[0x6];
    u16 frame_count; // 0xa
    u8 pad0c[0x14];
    f32 scale; // 0x20
    u8 pad24[0x18];
} ANI3_HEADER;

typedef struct nugscn_s NUGSCN;

struct cut_load_character_s {
    // size 0x64
    NUMTX matrix;
    char *name;                             // 0x40
    struct NUANIMDATA2_SKELETAL *animation; // 0x44
    struct ANI3_HEADER *face_animation;     // 0x48
    u8 pad4c[0x8];

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    f32 animation_rate; // 0x58
    u8 flags;           // 0x5c
    u8 animation_index; // 0x5d
    u8 pad5e[0x6];
};

typedef struct cut_load_character_s CUT_LOAD_CHARACTER;

struct cut_load_character_instance_s {
    u8 pad00[0xc];
    f32 frame_a; // 0xc
    u8 pad10[0x4];
    u8 flags; // 0x14
    u8 pad15[0x3];
};

typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;

typedef struct cut_load_locator_type_s {
    // size 0xc
    char *name;
    u8 flags; // 0x4
    u8 pad05;
    u16 function_index; // 0x6
    u8 pad08[0x4];
} CUT_LOAD_LOCATOR_TYPE;

typedef struct cut_load_locator_system_s {
    u8 pad00[0x4];
    CUT_LOAD_LOCATOR_TYPE *types; // 0x4
    u8 pad08[0x4];
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_load_locator_instance_s {
    // size 0x8
    f32 frame;

    union { // size 0x4
        i32 index;
        CUT_LOAD_FOCUS_TARGET *focus;
        CUT_LOAD_SOUND_STATE *sound;
    } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;

typedef struct cut_scene_load_s CUT_SCENE_LOAD;

typedef struct cut_load_character_instance_system_s {
    CUT_LOAD_CHARACTER_INSTANCE *characters;
} CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;

typedef struct instnugcutscene_s {
    u8 pad00[0x4];
    char name[16];         // 0x4
    NUMTX matrix;          // 0x14
    CUT_SCENE_LOAD *scene; // 0x54
    u8 pad58[0x2c];

    union { // size 0x4
        u32 flags_88;

        struct {                          // size 0x4
            u32 flags_88_bits_0_1 : 2;    // 0x88:0
            u32 paused : 1;               // 0x88:2
            u32 flags_88_bits_3_12 : 10;  // 0x88:3
            i32 repeat_count : 5;         // 0x88:13
            u32 flags_88_bit_18 : 1;      // 0x88:18
            u32 synchro : 8;              // 0x88:19
            u32 flags_88_bit_27 : 1;      // 0x88:27
            i32 active_stream_buffer : 1; // 0x88:28
            u32 flags_88_bit_29 : 1;      // 0x88:29
        };
    }; // 0x88

    u8 pad88[0x14];
    f32 rate; // 0x9c
    u8 pada0[0x10];
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance; // 0xb0
    u8 padb4[0x24];
    f32 elapsed; // 0xd8
    u8 paddc[0x1c];
} INSTNUGCUTSCENE;

struct cut_locator_function_entry_s {
    // size 0x14
    char *name;
    u8 pad04[0xc];
    void (*update)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *, CUT_LOAD_LOCATOR *, f32, NUMTX *,
                   i32);
};

typedef struct cut_locator_function_entry_s CUT_LOCATOR_FUNCTION_ENTRY;

typedef struct cut_load_character_system_s {
    CUT_LOAD_CHARACTER *characters; // 0x0
    u8 pad04[0x4];
} CUT_LOAD_CHARACTER_SYSTEM;

struct cut_scene_load_s {
    u8 pad00[0x18];
    CUT_LOAD_CHARACTER_SYSTEM *character_system; // 0x18
    u8 pad1c[0x1c];
    u32 flags; // 0x38
    u8 pad3c[0x8];
    struct nugscn_s *scene; // 0x44
    u8 pad48[0x14];
};

struct LkCharSys {
    u8 pad00[0x6];
};

struct LkScene {
    u8 pad00[0x18];
    LkCharSys *character_system; // 0x18
    u8 pad1c[0x38];
};

struct LkInstance {
    u8 pad00[0x58];
    LkScene *scene; // 0x58
};

extern i32 UpdateLocatorVfxFn;
extern i32 (*TriggerLocatorVfxFn)(i32, NUMTX *);
extern i32 ReleaseLocatorVfxFn;

extern void (*NuCutSceneSFXUpdate)(CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR_INSTANCE *instance, CUT_LOAD_LOCATOR *locator,
                                   f32 frame, NUMTX *parent, i32 paused);

extern CUT_LOCATOR_FUNCTION_ENTRY *CutSceneLocatorFunctions;
extern f32 CutSceneDebrisAxisSize;
extern i32 CutSceneDebrisProcessMode;

static void Unk_006c8d20(...) {
}

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
struct cut_locator_function_entry_s;
extern cut_locator_function_entry_s *CutSceneLocatorFunctions;
struct instnugcutscene_s;

static void MtxCopy_006c8f30(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

void NuAnimData2CalcTime(NUANIMDATA2 *, f32, NUANIM_TIME2 *);
struct NUHGOBJ_EVAL;
typedef struct NUHGOBJ_EVAL NUHGOBJ_EVAL;
struct ANI3_HEADER;
struct CUT_LOOKAT_STATE;
struct cut_load_locator_instance_s;
#define CUTLOC_PIVOT 0x4 /* the matrix is moved by the locator's pivot */

#define CUTLOC_FINITE_SHOT 0x10 /* its debris effect fires once (AddScaledFiniteShotDebrisEffect) */

#define CUTLOC_PERSISTENT                                                                                                                  \
    0x20 /* its debris effect is one instance that follows the locator                                                                     \
            (AddDebrisEffect) */

#define CUTLOCATOR_DEBRIS 0x1 /* a debris effect by name (LookupDebrisEffectPage) */

#define CUTLOCATOR_FUNCTION 0x2 /* a locator function by name (CutFindLocatorFunction) */

#define CUTLOCATOR_SFX 0x4 /* a sound (NuCutSceneRequestSFX, NuCutSceneSFXUpdate) */

#define CUTLOCATOR_LOOK_AT 0x8 /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10    /* a visual effect (LookupLocatorVfxFn) */

typedef struct CUT_LOOKAT_LOCATOR_INFO {
    u8 pad00[0x5c];
    u8 joint;              // 0x5c
    u8 material;           // 0x5d
    u8 secondary_material; // 0x5e
    u8 pad5f;
} CUT_LOOKAT_LOCATOR_INFO;

typedef struct CUT_LOOKAT_STATE {
    // size 0x18
    NUHGOBJ_EVAL *hierarchy;
    f32 blend;              // 0x4
    u16 character;          // 0x8
    u16 material;           // 0xa
    u16 texture;            // 0xc
    u16 secondary_material; // 0xe
    u8 pad10[0x2];
    u16 joint;                        // 0x12
    CUT_LOOKAT_LOCATOR_INFO *locator; // 0x14
} CUT_LOOKAT_STATE;

struct LkState {
    void *hierarchy; // 0x0
    u8 pad04[0x4];
    u16 character;          // 0x8
    u16 material;           // 0xa
    u16 texture;            // 0xc
    u16 secondary_material; // 0xe
    u8 pad10[0x2];
    u16 joint; // 0x12
    u8 pad14[0x4];
};

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time);

i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame, NUANIM_TIME2 *time, f32 *scale, f32 *rate);

void instGetLookAtLocatorInfo(LkInstance *instance, LkState *state);
void DebFreeInstantly(i32 *p);

struct HgObjView {
    u8 pad00[0x170];
};

void CutGetJointOverrideMatrix(HgObjView *hierarchy, i32 index, NUMTX *matrix);

typedef struct CutDebrisType {
    u8 pad00[0x16];
    i16 frequency; // 0x16
} CutDebrisType;

typedef struct debris_info_s DEBRIS_INFO;
extern debris_info_s **debtab;
extern f32 g_debrisSetterF32;

void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position, NUVEC *orientation, NUVEC *momentum, i32 count, f32 scale);

void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void AddDebrisEffect(i32 *key, i32 effect, f32 x, f32 y, f32 z);
void lb1_fn_0057dd70(i32 handle, f32 value);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisOrientationMtx(i32 handle, NUMTX *source);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material);
void DebFreeInstantly(i32 *handle);

i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count, f32 time, NUMTX *emitter, NUMTX *particle, f32 scale);

static void CutSceneLocatorDebrisUpdate(CUT_LOAD_LOCATOR *locator, CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR_INSTANCE *instance,
                                        f32 frame, NUMTX *parent) {
    CUT_LOAD_LOCATOR_TYPE *types = system->types;
    u16 effect = types[locator->type_index].function_index;
    NUANIM_TIME2 time;
    f32 scale;
    f32 rate;
    NUMTX matrix;
    NUVEC *position;
    if (effect == 0xffff) {
        return;
    }
    if (((CutDebrisType **)debtab)[effect] == NULL) {
        Unk_006c8d20(types[locator->type_index].name);
    }
    if (locator->animation != NULL) {
        NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
    }
    if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, &rate) != 0) {
        if (scale < 0.0f && (locator->flags & CUTLOC_FINITE_SHOT) == 0) {
            scale = (f32)((CutDebrisType **)debtab)[effect]->frequency * (0.0f - scale);
        }
        if ((f64)scale > 0.10000000149011612) {
            if ((locator->flags & CUTLOC_FINITE_SHOT) != 0 && instance->effect.index != 0) {
                return;
            }
            NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
            if ((locator->flags & CUTLOC_PIVOT) != 0) {
                NuMtxPreTranslate(&matrix, &locator->pivot);
            }
            if (parent != NULL) {
                NuMtxMul(&matrix, &matrix, parent);
            }
            position = (NUVEC *)&matrix.m30;
            if ((locator->flags & CUTLOC_FINITE_SHOT) != 0) {
                i32 finite = -1;
                AddScaledFiniteShotDebrisEffect(&finite, effect, position, 0, 0, 1, rate);
                DebrisEmitterOrientationMtx(finite, &matrix);
                instance->effect.index = 1;
            } else if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
                if (instance->effect.index == -1) {
                    AddDebrisEffect(&instance->effect.index, effect, position->x, position->y, position->z);
                    lb1_fn_0057dd70(instance->effect.index, 0.0f);
                }
                if (instance->effect.index > -1) {
                    if (CutSceneDebrisProcessMode == 1) {
                        DebrisEmitterPos(instance->effect.index, position->x, position->y, position->z);
                    } else if (CutSceneDebrisProcessMode == 2) {
                        DebrisOrientationMtx(instance->effect.index, &matrix);
                    } else {
                        DebrisPosOrientationMtx(instance->effect.index, &matrix);
                    }
                }
                if (CutSceneDebrisAxisSize > 0.0f) {
                    NuRndrAxisArrowsMtx(&matrix, CutSceneDebrisAxisSize, 0);
                }
            } else {
                AddScaledVariableShotDebrisEffect2(effect, position, (i32)scale, g_debrisSetterF32, &matrix, 0, rate);
            }
            return;
        }
    }
    if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
        if (instance->effect.index > -1) {
            DebFreeInstantly(&instance->effect.index);
        }
    } else {
        instance->effect.index = 0;
    }
    instance->frame = 0.0f;
}

static void CutSceneLocatorVfxUpdate(CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR *locator, CUT_LOAD_LOCATOR_INSTANCE *instance,
                                     f32 frame, NUMTX *parent) {
    i32 effect = system->types[locator->type_index].function_index;
    NUANIM_TIME2 time;
    f32 scale = 0.0f;
    NUMTX matrix;
    __declspec(align(16)) NUMTX aligned_matrix;
    if (effect < 0 || TriggerLocatorVfxFn == NULL || (*(void (*(*))(i32)) & ReleaseLocatorVfxFn) == NULL) {
        return;
    }
    if (locator->animation != NULL) {
        NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
    }
    if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, NULL) != 0 && (f64)scale > 0.10000000149011612) {
        NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
        if ((locator->flags & CUTLOC_PIVOT) != 0) {
            NuMtxPreTranslate(&matrix, &locator->pivot);
        }
        if (parent != NULL) {
            NuMtxMul(&matrix, &matrix, parent);
        }
        MtxCopy_006c8f30((f32 *)&aligned_matrix, (f32 *)&matrix);
        if (instance->effect.index >= 0 && (*(void (*(*))(i32, NUMTX *)) & UpdateLocatorVfxFn) != NULL) {
            (*(void (*(*))(i32, NUMTX *)) & UpdateLocatorVfxFn)(instance->effect.index, &aligned_matrix);
        } else {
            instance->effect.index = TriggerLocatorVfxFn(effect, &aligned_matrix);
        }
    } else {
        if (instance->effect.index >= 0) {
            (*(void (*(*))(i32)) & ReleaseLocatorVfxFn)(instance->effect.index);
        }
        instance->effect.index = -1;
    }
}

void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index, f32 *animation_rate,
                           f32 *blend_time, f32 *start_frame, i32 *layer_mask);

struct CutNUMTL {
    u8 pad00[0x74];
    i16 texture_id; // 0x74
    u8 pad76[0xa];
    f32 delta_u; // 0x80
    f32 delta_v; // 0x84
};

typedef struct CutNUMTL NUMTL;

typedef struct nuhgobj_texture_anim_s {
    // size 0x20
    char *name;
    u8 pad04[0x4];
    i16 *frames;     // 0x8
    i16 frame_count; // 0xc
    u8 pad0e[0x2];
    NUMTL *material; // 0x10
    u8 pad14[0xc];
} CUT_HGOBJ_TEXTURE_ANIM;

struct NUHGOBJ_EVAL {
    u8 pad00[0xc];
    NUMTL **materials; // 0xc
    u8 pad10[0x54];
    CUT_HGOBJ_TEXTURE_ANIM *textures; // 0x64
};

void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices);

void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);
void NuMtlUpdate(numtl_s *mtl);

static void CutSceneLocatorLookAtUpdate(CUT_LOAD_LOCATOR_INSTANCE *instance, CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent,
                                        INSTNUGCUTSCENE *owner) {
    CUT_LOOKAT_STATE *state;
    NUHGOBJ_EVAL *hierarchy;
    NUMTL *eye_material;
    CUT_LOAD_CHARACTER *character;
    CUT_LOAD_CHARACTER_INSTANCE *character_instance;
    NUMTL *material;
    NUMTX character_matrix;
    NUMTX joint_offset;
    NUMTX joint_world;
    NUMTX inverse;
    NUMTX matrices[256];
    NUVEC4 direction;
    NUVEC4 local_direction;
    f32 *values;
    NUVEC4 position;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 amount;
    f32 limit;
    f32 dx;
    f32 dy;
    i32 visible;
    i32 first;
    i32 second;
    i32 minimum_frame = 0;
    i32 selected_frame;
    u32 animation_index;
    f32 animation_rate;
    f32 blend;
    f32 start;
    i32 layers;
    if ((locator->animation->prefix.header.magic & 0xffffff00) != 0x414e4900) {
        return;
    }
    state = (CUT_LOOKAT_STATE *)instance->effect.index;
    instGetLookAtLocatorInfo((LkInstance *)owner, (LkState *)state);
    if (state->character == 0 || state->hierarchy == NULL) {
        return;
    }
    hierarchy = state->hierarchy;
    values = NuGCutLocatorCalcMtx(locator, frame, matrices, NULL);
    if ((locator->flags & CUTLOC_PIVOT) != 0) {
        NuMtxPreTranslate(matrices, &locator->pivot);
    }
    if (parent != NULL) {
        NuMtxMul(matrices, matrices, parent);
    }
    position.x = matrices[0].m30;
    position.y = matrices[0].m31;
    position.z = matrices[0].m32;
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
    first = values[3] < 0.0f ? (i32)((f64)values[3] - 0.5) : (i32)((f64)values[3] + 0.5);
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
    second = values[4] < 0.0f ? (i32)((f64)values[4] - 0.5) : (i32)((f64)values[4] + 0.5);
    if (state->secondary_material != 0) {
        if (first != 0) {
            character = &owner->scene->character_system->characters[state->character - 1];
            character_instance = &owner->character_instance->characters[state->character - 1];
            NuGCutCharAnimProcess(character, character_instance->frame_a, &character_matrix, &visible, &animation_index, &animation_rate,
                                  &blend, &start, &layers);
            if (visible == 0) {
                return;
            }
            NuHGobjEvalAnim2(hierarchy, character->face_animation, character_instance->frame_a, 0, NULL, matrices);
            CutGetJointOverrideMatrix((HgObjView *)hierarchy, state->joint - 1, &joint_offset);
            NuMtxMulVU0(&joint_world, &joint_offset, &matrices[state->joint - 1]);
            NuMtxMulVU0(&joint_world, &joint_world, &character_matrix);
            direction.x = joint_world.m30 - position.x;
            direction.y = joint_world.m31 - position.y;
            direction.z = joint_world.m32 - position.z;
            direction.w = 0.0f;
            NuMtxTranspose(&inverse, &joint_world);
            NuVec4MtxRotateVU0(&local_direction, &direction, &inverse);
            NuVecNorm((NUVEC *)&local_direction, (NUVEC *)&local_direction);
            if ((f64)local_direction.z > 0.10000000149011612) {
                x = local_direction.x * 0.5;
                y = local_direction.y * 0.5;
            } else {
                y = 0.0f;
                x = 0.0f;
            }
        }
        eye_material = hierarchy->materials[state->secondary_material - 1];
        if ((f64)x > 0.23999999463558197) {
            x = 0.24f;
        }
        if ((f64)x < -0.23999999463558197) {
            x = -0.24f;
        }
        {
            union {
                f32 value;
                u32 bits;
            } storage;

            u32 bits;
            storage.value = x;
            bits = storage.bits;
            bits &= 0x7fffffff;
            storage.bits = bits;
            amount = storage.value;
        }
        selected_frame = (i32)(((f64)amount / -0.23999999463558197) * 8192.0);
        limit = (f32)(((f64)NuCosApprox(-selected_frame) - 0.699999988079071) * 0.18000000715255737 / 0.30000001192092896);
        if (y > limit) {
            y = limit;
        }
        if (y < -limit) {
            y = -limit;
        }
        dx = (f32)(((f64)x - eye_material->delta_u) * 0.125);
        eye_material->delta_u += dx;
        dy = (f32)((-(f64)y - eye_material->delta_v) * 0.125);
        eye_material->delta_v += dy;
        if (eye_material->delta_v < -0.15f) {
            minimum_frame = 1;
        }
    }
    if (state->texture == 0) {
        return;
    }
    if (second != 0) {
        state->blend = owner->elapsed * 30.0 + state->blend;
        if (state->blend > 3.0f) {
            state->blend = 3.0f;
        }
    } else {
        state->blend = state->blend - owner->elapsed * 10.0;
        if (state->blend < 0.0f) {
            state->blend = 0.0f;
        }
    }
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds the blend to the
    // nearest frame.
    selected_frame = (i32)((f64)state->blend + 0.5);
    if (selected_frame < minimum_frame) {
        selected_frame = minimum_frame;
    }
    material = hierarchy->materials[state->material - 1];
    if (selected_frame < hierarchy->textures[state->texture - 1].frame_count) {
        material->texture_id = hierarchy->textures[state->texture - 1].frames[selected_frame];
        NuMtlUpdate((numtl_s *)material);
    }
}

void FUN_00a8bde0(void *owner_, void *sys_, void *state_, void *loc_, f32 frame, void *parent_, i32 paused) {
    INSTNUGCUTSCENE *owner = (INSTNUGCUTSCENE *)owner_;
    struct CutDrawLocatorSys *sys = (struct CutDrawLocatorSys *)sys_;
    struct CutDrawLocatorInst *state = (struct CutDrawLocatorInst *)state_;
    struct CutDrawLocator *loc = (struct CutDrawLocator *)loc_;
    NUMTX *parent = (NUMTX *)parent_;
    CUT_LOAD_LOCATOR_SYSTEM *system = (CUT_LOAD_LOCATOR_SYSTEM *)sys;
    CUT_LOAD_LOCATOR_INSTANCE *instance = (CUT_LOAD_LOCATOR_INSTANCE *)state;
    CUT_LOAD_LOCATOR *locator = (CUT_LOAD_LOCATOR *)loc;
    CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
    if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
        if (paused == 0) {
            CutSceneLocatorDebrisUpdate(locator, system, instance, frame, parent);
        }
    } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
        if (type->function_index != 0xffff) {
            if (CutSceneLocatorFunctions[type->function_index].update != NULL) {
                CutSceneLocatorFunctions[type->function_index].update(owner, system, instance, locator, frame, parent, paused);
            }
        }
    } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
        if (paused == 0) {
            CutSceneLocatorVfxUpdate(system, locator, instance, frame, parent);
        }
    } else if ((type->flags & CUTLOCATOR_SFX) != 0) {
        if (NuCutSceneSFXUpdate != NULL && owner->rate != 0.0f) {
            NuCutSceneSFXUpdate(system, instance, locator, frame, parent, paused);
        }
    } else if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
        if (paused == 0) {
            CutSceneLocatorLookAtUpdate(instance, locator, frame, parent, owner);
        }
    }
}

void FUN_00a8bde0(void *, void *, void *, void *, float, void *, int);
