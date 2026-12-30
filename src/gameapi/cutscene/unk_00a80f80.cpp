// from lb1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <float.h>
#include <string.h>
typedef struct cut_load_focus_target_s CUT_LOAD_FOCUS_TARGET;
typedef struct cut_load_sound_state_s CUT_LOAD_SOUND_STATE;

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

typedef struct NUANIM_TIME2 {
    u8 pad00[0x1f84];
    // size 0x18
    f32 time;
} NUANIM_TIME2;

struct numtx_s;
typedef struct numtx_s NUMTX;

struct nuvec_s;

void NuMtxPreTranslate(NUMTX *m, NUVEC *t);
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

typedef struct NUANIMDATA2 {
    u8 pad00[0x14];
} NUANIMDATA2;

typedef struct NUANIMDATA2_SKELETAL {
    // size 0x18
    NUANIMDATA2 prefix;
    u8 pad14[0x4];
} NUANIMDATA2_SKELETAL;

typedef struct cut_load_locator_type_s {
    u8 pad00[0x1f84];
    // size 0xc
    char *name;
    u8 flags; // 0x1f88
    u8 pad1f89;
    u16 function_index; // 0x1f8a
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

extern f32 CutSceneDebrisAxisSize;
extern i32 CutSceneDebrisProcessMode;

static void Unk_006c8d20(...) {
}

void NuAnimData2CalcTime(NUANIMDATA2 *, f32, NUANIM_TIME2 *);
struct cut_load_locator_instance_s;
#define CUTLOC_PIVOT 0x4 /* the matrix is moved by the locator's pivot */

#define CUTLOC_FINITE_SHOT 0x10 /* its debris effect fires once (AddScaledFiniteShotDebrisEffect) */

#define CUTLOC_PERSISTENT                                                                                                                  \
    0x20 /* its debris effect is one instance that follows the locator                                                                     \
            (AddDebrisEffect) */

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time);

i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame, NUANIM_TIME2 *time, f32 *scale, f32 *rate);

void DebFreeInstantly(i32 *p);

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
void FUN_00a16ed0(i32 handle, f32 value);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisOrientationMtx(i32 handle, NUMTX *source);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material);
void DebFreeInstantly(i32 *handle);

i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count, f32 time, NUMTX *emitter, NUMTX *particle, f32 scale);

void CutSceneLocatorDebrisUpdate(CUT_LOAD_LOCATOR *locator, CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR_INSTANCE *instance, f32 frame,
                                 NUMTX *parent) {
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
                    FUN_00a16ed0(instance->effect.index, 0.0f);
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
