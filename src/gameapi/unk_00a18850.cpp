// from saga-pc gameapi/gameliball.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

void NuMtxMul(struct numtx_s *, struct numtx_s *, struct numtx_s *);
typedef void (*NuMtxMul_fn)(NUVEC *dst, const NUVEC *src, const struct numtx_s *matrix);

typedef struct NUVEC4 {
    u8 pad00[0x10];
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

struct numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *);
typedef void (*NuSpecialGetDrawMtx_fn)(NUMTX *matrix, NUMTX *left, NUMTX *right);

extern "C" void NuMtxInvRSS(NUMTX *inverse, NUMTX *matrix);
void NuMtxRotateZ(NUMTX *matrix, NUANG angle);
struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x1f80];
    NUMTX *special; // 0x1f80
};

struct NUGSCN_s;
struct debris_info_s;
void AddVariableShotDebrisEffectTimed3(i32, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *);
f32 edanimPlayerAnimDistance(i32 parameter_index);
extern "C" struct debris_info_s **debtab;
struct NUVEC4;

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCN;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#define NUINSTANIM_FLAG_PLAYING 0x1
#define NUINSTANIM_FLAG_REPEATING 0x8

typedef struct nuinstanim_s {
    // size 0x60
    NUMTX matrix;
    u8 pad40[0xc];
    f32 ltime; // 0x4c

    union { // size 0x4
        u32 flags;

        struct {               // size 0x4
            u32 playing : 1;   // 0x50:0
            u32 backwards : 1; // 0x50:1
            u32 waiting : 1;   // 0x50:2
            u32 repeating : 1; // 0x50:3
            u32 oscillate : 1; // 0x50:4
            u32 unused : 27;   // 0x50:5
        };
    }; // 0x50

    u8 pad54[0xc];
} NUINSTANIM;

extern "C" void edanimUpdateObjects(f32 elapsed);
extern "C" u8 debris_object_switches[];
#define EDANIM_CONTROL_SWITCH 1
#define EDANIM_CONTROL_SWITCH_ONE_CYCLE 2
#define EDANIM_CONTROL_SWITCH_CONTINUOUS 3
#define EDANIM_CONTROL_PROXIMITY 4
#define EDANIM_CONTROL_PROXIMITY_ONE_CYCLE 5
#define EDANIM_CONTROL_PROXIMITY_CONTINUOUS 6
#define EDANIM_CONTROL_OVERRIDE_NO_ANIM 10
#define EDANIM_CONTROL_OVERRIDE_PLAY 11
#define EDANIM_CONTROL_OVERRIDE_PLAY_CONTINUOUS 12

typedef struct edanim_param_s {
    // size 0x2d4
    i32 instance_id;
    i32 effect_count;     // 0x4
    i32 sound_count;      // 0x8
    i32 control_mode;     // 0xc
    i32 control_switch;   // 0x10
    f32 control_distance; // 0x14
    u8 pad18[0x4];
    char effect_names[8][16];   // 0x1c
    i32 effect_ids[8];          // 0x9c
    i32 effect_intervals[8];    // 0xbc
    i32 effect_flags[8];        // 0xdc
    f32 effect_positions[8][3]; // 0xfc
    i16 effect_angles[8];       // 0x15c
    i16 effect_angle_ranges[8]; // 0x16c
    f32 previous_time;          // 0x17c
    char sound_names[8][16];    // 0x180
    i32 sound_ids[8];           // 0x200
    i32 sound_flags[8];         // 0x220
    f32 sound_values[8];        // 0x240
    NUVEC sound_positions[8];   // 0x260
    u8 pad2c0[0x10];
    i8 page; // 0x2d0
    u8 pad2d1[0x3];
} EDANIM_PARAM;

extern "C" EDANIM_PARAM AnimParams[64];
extern "C" i32 edanim_page_on[8];
extern NUGSCN *edanim_page_scene[8];
extern "C" i32 edanim_particle_mode;
extern "C" i32 edanim_nearest_param_id;
extern "C" i32 edanim_sound_mode;
void edanimSoundDestroy(i32 parameter_index, i32 sound_index);
void edanimParticleDestroy(i32 parameter_index, i32 particle_index);
struct nuvec_s;

typedef struct debris_info_s {
    u8 pad00[0x11];
    i8 page; // 0x11
    u8 pad12[0x416];
} DEBRIS_INFO;

int LookupDebrisEffect(char *);
typedef i32 (*LookupDebrisEffect_fn)(char *, i8, i32);

NUMTX *NuSpecialGetMtx(nuhspecial_s *special);

struct nuinstanim_s *NuSpecialGetInstAnim(struct nuhspecial_s *);
typedef void *(*NuSpecialGetInstAnim_fn)(nuhspecial_s *special);

i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
i32 NuSpecialGetInstanceix(nuhspecial_s *);
void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);
extern NUVEC APIObjectZeroMomentumPC;
extern "C" i32 NuVideoGetMode(void);
extern NUMTX numtx_identity;
#pragma pack(push, 1)
#pragma pack(pop)

static f32 DebrisFabs(f32 f) {
    f32 rv;
    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" u8 debris_object_switches[128];
extern "C" DEBRIS_INFO **debtab;
extern "C" i32 EdAnimLocalFrameCount;

void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation);

float edanimPlayerAnimDistance(i32 parameter_index);

extern "C" void edanimUpdateObjects(f32 elapsed) {
    NUMTX matrix;
    NUVEC position;
    NUINSTANIM *animation;
    nuhspecial_s special;
    f32 seconds;
    i32 index;
    i32 particle_index;
    i32 sound_index;
    i32 play;
    if (NuVideoGetMode() == 3) {
        seconds = elapsed / 50.0f;
    } else {
        seconds = elapsed / 60.0f;
    }
    for (index = 0; index < 64; ++index) {
        if (AnimParams[index].instance_id == -1 || edanim_page_on[AnimParams[index].page] == 0) {
            continue;
        }
        animation = NULL;
        if (edanim_page_scene[AnimParams[index].page] != NULL) {
            NuGScnGetSpecial(&special, edanim_page_scene[AnimParams[index].page], AnimParams[index].instance_id);
            animation = (NUINSTANIM *)((NuSpecialGetInstAnim_fn)NuSpecialGetInstAnim)(&special);
            NuSpecialGetInstanceix(&special);
        }
        if (animation != NULL) {
            switch (AnimParams[index].control_mode) {
                case EDANIM_CONTROL_SWITCH:
                    animation->flags &= ~NUINSTANIM_FLAG_PLAYING;
                    if (AnimParams[index].control_switch != -1 && debris_object_switches[AnimParams[index].control_switch] != 0) {
                        animation->flags |= NUINSTANIM_FLAG_PLAYING;
                    }
                    break;
                case EDANIM_CONTROL_SWITCH_ONE_CYCLE:
                    animation->flags &= ~NUINSTANIM_FLAG_REPEATING;
                    if (AnimParams[index].control_switch != -1 && debris_object_switches[AnimParams[index].control_switch] != 0 &&
                        (animation->flags & NUINSTANIM_FLAG_PLAYING) == 0) {
                        animation->ltime = 1.0f;
                        animation->flags = (animation->flags & ~6U) | NUINSTANIM_FLAG_PLAYING;
                    }
                    break;
                case EDANIM_CONTROL_SWITCH_CONTINUOUS:
                    animation->flags |= NUINSTANIM_FLAG_REPEATING;
                    if (AnimParams[index].control_switch != -1 && debris_object_switches[AnimParams[index].control_switch] != 0) {
                        animation->flags |= NUINSTANIM_FLAG_PLAYING;
                    }
                    break;
                case EDANIM_CONTROL_PROXIMITY:
                    if (edanimPlayerAnimDistance(index) < AnimParams[index].control_distance) {
                        animation->flags |= NUINSTANIM_FLAG_PLAYING;
                    } else {
                        animation->flags &= ~NUINSTANIM_FLAG_PLAYING;
                    }
                    break;
                case EDANIM_CONTROL_PROXIMITY_ONE_CYCLE:
                    animation->flags &= ~NUINSTANIM_FLAG_REPEATING;
                    if (edanimPlayerAnimDistance(index) < AnimParams[index].control_distance &&
                        (animation->flags & NUINSTANIM_FLAG_PLAYING) == 0) {
                        animation->ltime = 1.0f;
                        animation->flags = (animation->flags & ~6U) | NUINSTANIM_FLAG_PLAYING;
                    }
                    break;
                case EDANIM_CONTROL_PROXIMITY_CONTINUOUS:
                    animation->flags |= NUINSTANIM_FLAG_REPEATING;
                    if (edanimPlayerAnimDistance(index) < AnimParams[index].control_distance) {
                        animation->flags |= NUINSTANIM_FLAG_PLAYING;
                    }
                    break;
                case EDANIM_CONTROL_OVERRIDE_NO_ANIM:
                    animation->ltime = 1.0f;
                    animation->flags &= ~NUINSTANIM_FLAG_PLAYING;
                    break;
                case EDANIM_CONTROL_OVERRIDE_PLAY:
                    animation->flags |= NUINSTANIM_FLAG_PLAYING;
                    break;
                case EDANIM_CONTROL_OVERRIDE_PLAY_CONTINUOUS:
                    animation->flags |= NUINSTANIM_FLAG_PLAYING | NUINSTANIM_FLAG_REPEATING;
                    break;
            }
            if (index == edanim_nearest_param_id && (edanim_particle_mode != 0 || edanim_sound_mode != 0)) {
                animation->ltime = 1.0f;
            }
        }
        if (NuSpecialGetVisibilityFn(&special) != 0) {
            for (particle_index = 0; particle_index < AnimParams[index].effect_count; ++particle_index) {
                if (AnimParams[index].effect_ids[particle_index] != -1 && debtab[AnimParams[index].effect_ids[particle_index]] != NULL) {
                    if (AnimParams[index].effect_flags[particle_index] == 0 ||
                        (animation != NULL && (animation->flags & NUINSTANIM_FLAG_PLAYING) != 0)) {
                        NUMTX orientation;
                        NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
                        ((NuSpecialGetDrawMtx_fn)NuSpecialGetDrawMtx)(&matrix, &matrix, NuSpecialGetMtx(&special));
                        position = *(NUVEC *)AnimParams[index].effect_positions[particle_index];
                        ((NuMtxMul_fn)NuMtxMul)(&position, &position, &matrix);
                        orientation = numtx_identity;
                        NuMtxRotateZ(&orientation, AnimParams[index].effect_angles[particle_index]);
                        NuMtxRotateZ(&orientation, AnimParams[index].effect_angle_ranges[particle_index]);
                        ((NuSpecialGetDrawMtx_fn)NuSpecialGetDrawMtx)(&matrix, &orientation, &matrix);
                        AddVariableShotDebrisEffectTimed3(AnimParams[index].effect_ids[particle_index], &position, &APIObjectZeroMomentumPC,
                                                          AnimParams[index].effect_intervals[particle_index], seconds, &matrix,
                                                          &numtx_identity);
                    }
                } else if (AnimParams[index].effect_names[particle_index][0] != 0) {
                    AnimParams[index].effect_ids[particle_index] =
                        ((LookupDebrisEffect_fn)LookupDebrisEffect)(AnimParams[index].effect_names[particle_index], 0, 0);
                    if (AnimParams[index].effect_ids[particle_index] == -1) {
                        edanimParticleDestroy(index, particle_index);
                        --particle_index;
                    }
                }
            }
            for (sound_index = 0; sound_index < AnimParams[index].sound_count; ++sound_index) {
                if (AnimParams[index].sound_ids[sound_index] != -1) {
                    play = -1;
                    if (AnimParams[index].sound_flags[sound_index] == 1) {
                        if ((i32)((f64)EdAnimLocalFrameCount + (f64)elapsed) / (i32)AnimParams[index].sound_values[sound_index] >
                            EdAnimLocalFrameCount / (i32)AnimParams[index].sound_values[sound_index]) {
                            play = AnimParams[index].sound_ids[sound_index];
                        }
                    } else if (animation != NULL) {
                        if (animation->ltime >= AnimParams[index].sound_values[sound_index] &&
                            AnimParams[index].sound_values[sound_index] > AnimParams[index].previous_time) {
                            play = AnimParams[index].sound_ids[sound_index];
                        }
                        if ((animation->flags & 0x10) != 0 && animation->ltime <= AnimParams[index].sound_values[sound_index] &&
                            AnimParams[index].sound_values[sound_index] < DebrisFabs(AnimParams[index].previous_time)) {
                            play = AnimParams[index].sound_ids[sound_index];
                        }
                    }
                    if (play != -1) {
                        NUMTX sound_matrix;
                        NUVEC sound_position;
                        NuMtxInvRSS(&sound_matrix, NuSpecialGetMtx(&special));
                        ((NuSpecialGetDrawMtx_fn)NuSpecialGetDrawMtx)(&sound_matrix, &sound_matrix, NuSpecialGetMtx(&special));
                        /* Uses the completed particle-loop index here. */
                        sound_position = AnimParams[index].sound_positions[particle_index];
                        ((NuMtxMul_fn)NuMtxMul)(&sound_position, &sound_position, &sound_matrix);
                    }
                } else if (AnimParams[index].sound_names[sound_index][0] != 0) {
                    AnimParams[index].sound_ids[sound_index] = -1;
                    edanimSoundDestroy(index, sound_index);
                    --sound_index;
                }
            }
        }
        if (animation != NULL) {
            if ((animation->flags & 0x10) != 0) {
                AnimParams[index].previous_time = -animation->ltime;
            } else {
                AnimParams[index].previous_time = animation->ltime;
            }
        }
    }
    EdAnimLocalFrameCount += (i32)elapsed;
}
