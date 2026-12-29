// from lb1 gameapi/apiobject_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "ai/aisys_alloc.h"
#include "ai/aisys_unk.h"
#include "anim_unk.h"
#include "apiobject_load.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include <stddef.h>
#include <string.h>

struct CHARACTERANIM_s {
    char *name;       // 0x00
    u32 flags;        // 0x04
    i16 animation_id; // 0x08
    u8 pad0a;
    u8 stop_frame; // 0x0b
    u32 pad0c[(0x1c - 0x0c) / 4];
    f32 speed_x;        // 0x1c
    f32 action_speed;   // 0x20
    u8 event_frames[4]; // 0x24
};

struct APICHARACTERMODEL {
    u16 model_id; // 0x00

    union {
        u8 flags;
        u8 area : 1;
    }; // 0x02

    u8 field_0x3;                // 0x03
    void *hierarchy;             // 0x04
    void **model_data_a;         // 0x08
    void **model_data_b;         // 0x0c
    void **model_data_c;         // 0x10
    u8 points_of_interest[0x50]; // 0x14
    i32 geometry_size;           // 0x64
    i32 animation_size;          // 0x68
};

struct APICHARDATA {
    u32 pad00;
    u32 model_flags; // 0x04
    u8 pad08[0x48 - 0x08];
};

struct APICHARSYS_s {
    i32 character_count;       // 0x00
    i32 model_capacity;        // 0x04
    i32 model_id_capacity;     // 0x08
    i32 permanent_model_count; // 0x0c
    i32 loaded_model_count;    // 0x10
    i32 animation_capacity;    // 0x14
    APICHARACTERMODEL *models; // 0x18
    i16 *playermodelids;       // 0x1c
    APICHARDATA *char_data;    // 0x20
    void *animations;          // 0x24
    u32 pad28[(0x34 - 0x28) / 4];
    void *set_creature_lights; // 0x34
};

struct ACTIONINFO_s {
    char *name; // 0x00
    u32 flags;  // 0x04
};

struct EXTRAACTIONDATA_s {
    char *name; // 0x00
    i32 action; // 0x04
};

i32 MakeLayerList_Index(CHARACTERMODEL_s *model, i16 *layers, u32 mask);

f32 MINFORCEAPART = 0.333f;
f32 MAXFORCEAPART = 0.666f;
f32 g_unk0095ea48 = 0.2f;
f32 g_unk0095ea4c = 2.0f;
f32 g_unk0095ea50 = 0.3f;
f32 g_unk0095ea54 = 0.75f;
f32 g_unk0095ea58 = 3.0f;
static i32 AnimBlendMode = 1;
i32 g_unk0095ea60 = 1;
i32 MakeLayerList = (i32)MakeLayerList_Index;
char RedirectAnimDir[19] = "chars\\commonanims\\";
f32 g_unk00a94738 = 0.0f;
f32 (*g_unk00a9473c)(f32, f32, f32) = 0;
APICHARSYS_s *apicharsys = 0;
i32 g_unk00a94744 = 0;
i32 g_unk00a94748 = 0;
i32 g_unk00a9474c = 0;
i32 g_unk00a94750 = 0;
i32 (*RedirectAnimFn)(char *dir, void *list, CHARACTERANIM_s *animation, char *path) = 0;
void *RedirectAnimList = 0;
i32 g_unk00a9475c = 0;
i32 drawcharactermodel_nobsa = 0;
i32 drawcharactermodel_noani = 0;
i32 drawcharactermodel_restpose = 0;
i32 drawcharactermodel_keepmergeaction = 0;
i32 drawcharactermodel_locatorsupdated = 0;
int g_unk00a94774 = 0;
void (*APIObjResetShadowMapRenderingFn)(void) = 0;
void (*APIObjEnableShadowMapRenderingFn)(void) = 0;
ACTIONINFO_s *APIActionInfo = 0;
static EXTRAACTIONDATA_s *APIExtraActionData = 0;

struct CHARACTERDATA {
    i32 name_id;                 // 0x00
    u32 model_flags;             // 0x04
    char *dir;                   // 0x08
    char *name;                  // 0x0c
    CHARACTERANIM_s *animations; // 0x10
    i16 animation_count;         // 0x14
    i16 icon_model;              // 0x16
    void *move_fn;               // 0x18
    void *animate_fn;            // 0x1c
    void *post_animate_fn;       // 0x20
    void *game_character;        // 0x24
    void *effects;               // 0x28
    f32 scaled_radius;           // 0x2c
    f32 collision_radius;        // 0x30
    f32 bottom;                  // 0x34
    f32 top;                     // 0x38
    f32 model_scale;             // 0x3c
    u32 ai_path_capabilities;    // 0x40
    u32 extra_flags;             // 0x44
};

extern "C" f32 NuAnimEndFrame(void *animation_data);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

struct APIOBJECTSYS_s {
    u32 object_size;                    // 0x00
    APIOBJECT_s *objects;               // 0x04
    unsigned __int64 line_of_sight[64]; // 0x08
    i32 los_cursor_source;              // 0x208
    i32 los_cursor_target;              // 0x20c
    u32 los_flags;                      // 0x210
    u32 pad214;
};

u32 NuRandInt(void);
static f32 NuFdiv(f32 a, f32 b);

extern "C" i32 NewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags);

static f32 NuSinApprox(i32 angle);

struct Unk596f10Obj {
    char pad0[0x68];
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x1fc - 0x74];
    u32 bit0 : 1;
    u32 bit1 : 1;
    f32 f200;
    char pad204[4];
    f32 f208;
};

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;

i32 ParticlesPerFrame(f32 particles_per_frame, f32 frame_time) {
    i32 scaled_count = (i32)(frame_time * 60.0f * (particles_per_frame * 65536.0f));
    i32 count = 0;
    while (scaled_count >= 0x10000) {
        scaled_count -= 0x10000;
        ++count;
    }
    if ((i32)(NuRandInt() >> 16) < scaled_count) {
        ++count;
    }
    return count;
}

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time) {
    return ParticlesPerFrame(particles_per_second / 60.0f, frame_time);
}

i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name) {
    for (i32 index = debris_sys->named_count; index < debris_sys->capacity; ++index) {
        if (NuStrICmp(name, debris_sys->entries[index].name) == 0) {
            return index;
        }
    }
    return -1;
}

struct DEBRISTYPE_s {
    char name[16]; // 0x00
};

extern i32 debinf_count;

typedef struct debris_info_s DEBRIS_INFO;
extern debris_info_s **debtab;

i32 LookupDebrisEffectPage(char *name, i32 page);
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);

APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count, i32 flags, char **names, i32 page) {
    APIDEBRISSYS_s *sys = (APIDEBRISSYS_s *)((cursor->addr + 0xf) & ~0xf);
    cursor->addr = (cursor->addr + 0xf) & ~0xf;
    cursor->addr += sizeof(*sys);
    if (sys != 0) {
        memset(sys, 0, sizeof(*sys));
        sys->capacity = count;
        sys->named_count = flags;
        sys->entries = (APIDEBRISENTRY_s *)((cursor->addr + 0xf) & ~0xf);
        cursor->addr = (cursor->addr + 0xf) & ~0xf;
        cursor->addr += count * sizeof(*sys->entries);
        if (sys->entries != 0) {
            memset(sys->entries, -1, count * sizeof(*sys->entries));

            i32 i;
            for (i = 0; i < sys->named_count; i++) {
                NuStrCpy(sys->entries[i].name, names[i]);
                sys->entries[i].effect = -1;
                sys->entries[i].effect = LookupDebrisEffectPage(sys->entries[i].name, page);
            }
            for (i32 j = 1; i < sys->capacity && j < debinf_count; j++) {
                sys->entries[i].effect = -1;
                if (((DEBRISTYPE_s **)debtab)[j] != 0) {
                    NuStrCpy(sys->entries[i].name, ((DEBRISTYPE_s **)debtab)[j]->name);
                    sys->entries[i].effect = LookupDebrisEffectPageOnly(sys->entries[i].name, page);
                    i++;
                }
            }
            for (; i < sys->capacity; i++) {
                sys->entries[i].effect = -1;
            }
            return sys;
        }
    }
    return 0;
}

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1) {
        i32 handle = -1;
        AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, position, 1);
        return 1;
    }
    return 0;
}

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, nuvec_s *position, nuvec_s *emitter_momentum, nuvec_s *particle_momentum,
                                i32 count);

i32 AddGameDebrisMomentum(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, nuvec_s *emitter_momentum, nuvec_s *particle_momentum) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1) {
        i32 handle = -1;
        AddFiniteShotDebrisEffect2(&handle, system->entries[type].effect, position, emitter_momentum, particle_momentum, 1);
        return 1;
    }
    return 0;
}

i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1) {
        i32 handle = -1;
        nuvec_s position = {x, y, z};
        AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, &position, 1);
        return 1;
    }
    return 0;
}

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, u16 z_rotation, u16 y_rotation) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1 && count > 0) {
        AddVariableShotDebrisEffect(system->entries[type].effect, position, count, z_rotation, y_rotation);
        return 1;
    }
    return 0;
}

void AddVariableShotDebrisEffectMtx3(i32 effect, nuvec_s *position, nuvec_s *momentum, i32 count, numtx_s *orientation, numtx_s *matrix);

extern nuvec_s APIObjectZeroMomentumPC;

i32 AddGameDebrisMtx(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, numtx_s *matrix) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1 && count > 0) {
        numtx_s orientation;
        NuMtxSetRotationX(&orientation, 0x4000);
        NuMtxMulR(&orientation, &orientation, matrix);
        AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position, &APIObjectZeroMomentumPC, count, &orientation,
                                        &numtx_identity);
        return 1;
    }
    return 0;
}

i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, nuvec_s *momentum) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1 && count > 0) {
        nuvec_s zero = {0.0f, 0.0f, 0.0f};
        if (momentum == 0) {
            momentum = &zero;
        }
        AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position, momentum, count, 0, 0);
        return 1;
    }
    return 0;
}

extern void (*APIObjPlaySfxByIdFn)(i32, nuvec_s *);

void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, nuvec_s *)) {
    APIObjPlaySfxByIdFn = play_sfx;
}

struct Unk598240Effect {
    i16 character_id;      // 0x00
    i16 debris_id;         // 0x02
    i16 action_id;         // 0x04
    u8 bits_on;            // 0x06
    u8 bits_off;           // 0x07
    f32 frame[2];          // 0x08
    u8 particle_rate;      // 0x10
    u8 flags_0x11;         // 0x11
    u8 pad12[2];           // 0x12
    u32 flags;             // 0x14
    u32 locators;          // 0x18
    u8 pad1c[0x20 - 0x1c]; // 0x1c
    u8 random;             // 0x20
    u8 particle_count;     // 0x21
    i16 sound_id;          // 0x22
    f32 minimum;           // 0x24
    f32 maximum;           // 0x28
};

struct Unk598240Object {
    u8 pad000[0x50];
    APICHARACTERMODEL *character_model; // 0x50
    u8 pad054[0x5c - 0x54];
    NUVEC position; // 0x5c
    NUVEC velocity; // 0x68
    u8 pad074[0x80 - 0x74];
    NUVEC collision_position; // 0x80
    NUVEC start_position;     // 0x8c
    u8 pad098[0x17c - 0x98];
    f32 bottom; // 0x17c
    u8 pad180[0x21c - 0x180];
    f32 floor_height; // 0x21c
    f32 water_height; // 0x220
    u8 pad224[0x228 - 0x224];
    f32 velocity_magnitude;            // 0x228
    f32 horizontal_velocity_magnitude; // 0x22c
    u8 pad230[0x246 - 0x230];
    u16 y_rotation; // 0x246
    u8 pad248[0x24c - 0x248];
    u8 player_slot;       // 0x24c
    u8 ground_flags;      // 0x24d
    u8 pad24e[4];         // 0x24e
    u8 is_underwater;     // 0x252
    u8 water_intersects;  // 0x253
    u8 model_draw_result; // 0x254
    u8 effect_flags;      // 0x255
};

void Unk_00631e20(void);

struct Unk598e00Entry {
    char pad0[0x30];
    i32 value;
};

struct Unk598e00Sys {
    char pad0[0x24];
    char *names;
    char pad1[4];
    i32 count;
};

static inline i32 CopyLen598e00(char *dst, const char *src) {
    i32 n = 0;
    while (src[n] != 0) {
        dst[n] = src[n];
        n++;
    }
    dst[n] = 0;
    return n;
}

struct Unk598eb0Sys {
    char pad0[0x14];
    i32 capacity;
    char pad18[0x24 - 0x18];
    char *entries;
    i32 f28;
    i32 f2c;
    i32 f30;
};

void *FUN_007398c0(struct Hdr00737650 *block, int tag);

void FUN_00737880(i32 a, i32 b, i32 c);
i32 NuFileExists(char *name);

struct Unk599260Idx {
    char pad0[8];
    i16 index;
};

void *FUN_00737650(u16 tag, struct Hdr00737650 **pp);

struct Unk5990d0Entry {
    char *name;
    u32 flags;
    i16 idx;
};

struct Unk5990d0Tab {
    char pad0[8];
    void **a;
    void **b;
    void **c;
};

extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr, i32 *size);
i32 NuFilePakSetItemRequired(void *hdr_ptr, i32 item_handle, i32 required);
i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf);
i32 NuFilePakCondense(void *hdr_ptr);
struct NUHGOBJ_EVAL *NuGHGRead(char *path, variptr_u *buf_, variptr_u end);
struct NUHGOBJ_POI;
struct NUHGOBJ_EVAL;
NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index);
void Unk_00595e80(void);
void Unk_00595e90(void);

void NuHGobjDestroy(void *hierarchy);

struct ANIMLOCATOR_s {
    u32 pad00[3];
    u16 pad0c;
    i8 playback_rate; // 0x0e
    u8 pad0f;
    u32 pad10;
    f32 blend_out_time; // 0x14
};

extern f32 animduration_blendouttime;

struct NUHGOBJ {
    u8 pad000[0x190];
    i32 render_count; // 0x190
};

i32 MakeLayerList_Index(CHARACTERMODEL_s *model, i16 *layers, u32 mask);

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct CHARACTERANIM_CONFIG {
    char *name;             // 0x00
    u32 flags;              // 0x04
    i16 action_id;          // 0x08
    u8 load_group;          // 0x0a
    u8 priority;            // 0x0b
    u8 minimum_repetitions; // 0x0c
    u8 maximum_repetitions; // 0x0d
    i8 playback_rate;       // 0x0e
    i8 movement_rate_cap;   // 0x0f
    f32 blend_in_time;      // 0x10
    f32 blend_out_time;     // 0x14
    f32 movement_speed;     // 0x18
    u32 pad1c[2];           // 0x1c
    u8 event_frames[4];     // 0x24
} CHARACTERANIM_CONFIG;

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct CHARACTER_MODEL_LAYERS { // size 0x54
    i16 model_id;                       // 0x00
    u8 area : 1;                        // 0x02:0
    u8 state;                           // 0x03
    struct NUHGOBJ_EVAL *hierarchy;     // 0x04

    union { // size 0x4
        struct CHARACTER_ANIMATION_LOCATOR **animations;
        CHARACTERANIM_CONFIG **animation_configs;
    }; // 0x08

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c
    struct NUANIMDATA2 **model_data_c; // 0x10
    void *points_of_interest[16];      // 0x14
} CHARACTER_MODEL_LAYERS;

struct NUHGOBJ_EVAL;
void NuHGobjPOIMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix, NUMTX *joint_matrices, NUMTX *result);

struct PoiLayersAt59a2c0 {
    char pad0[4];
    NUHGOBJ_EVAL *eval;
    char pad8[0x14 - 8];
    void *poi[20];
};

struct DwaAnim;
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, DwaAnim *animation_a, f32 frame_a, DwaAnim *animation_b, f32 frame_b, f32 blend);
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, DwaAnim *animation, f32 frame);
void NuHGobjEval(NUHGOBJ_EVAL *, i32, void *, NUMTX *);
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h, i32 i);
struct ANI3_HEADER;
struct NUHGOBJ_JOINT_OVERRIDE;
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices);

struct Unk59b640Info {
    u8 pad0[0x31];
    u8 f31;
    u16 f32;
    u16 f34;
    u16 f36;
};

struct TransMtlView {
    char pad0[0x40];
    u32 f0 : 4;
    u32 f4 : 4;
    u32 u_addr : 2;
    u32 v_addr : 2;
    u32 f12 : 2;
    u32 z_mode : 2;
    u32 f16 : 7;
    u32 alpha_ref : 8;
    u32 f31 : 1;
    char pad44[0x54 - 0x44];
    f32 r, g, b;
    char pad60[0x70 - 0x60];
    f32 opacity;
    char pad74[2];
    u16 sort_priority;
};

TransMtlView *g_unk02a14dc0;
TransMtlView *g_unk02a14dc4;
numtl_s *NuMtlCreate3D(i32 count);
void NuMtlUpdate(numtl_s *mtl);

extern void *nurndr_forced_mtl;
void NuSpecialMtlMap(int count, void **materials);
void NuSpecialConstAlpha(int enabled, float alpha);
i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *model, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags, i32 unk, i32 unk2);

void FUN_007aa0d0(struct CutDrawHier *hierarchy_, int world, int render_count, short *indices, int joints, int weights, int render_flags) {
    char *hierarchy = (char *)hierarchy_;
    i32 i;
    i32 six;
    i32 zero;
    char *object;
    i32 old;

    six = 0;
    zero = 0;
    if (g_unk00a94774 == 1 || g_unk02a14dc0 == NULL) {
        return;
    }
    if (render_count > 1) {
        for (i = 0; i < render_count; ++i) {
            if (indices[i] == 6) {
                indices[i] = indices[render_count - 1];
                six = render_count - 1;
                --render_count;
            }
            if (indices[i] == 0) {
                indices[i] = indices[render_count - 1];
                zero = render_count - 1;
                --render_count;
            }
        }
    }
    nurndr_forced_mtl = g_unk02a14dc0;
    NuSpecialMtlMap(2, (void **)&g_unk02a14dc0);
    object = hierarchy;
    old = (u8)object[0x1a8];
    object[0x1a8] = 1;
    NuSpecialConstAlpha(1, 0.0f);
    NuHGobjRndrMtxDwa((NUHGOBJ_EVAL *)hierarchy, (numtx_s *)world, render_count, (i16 *)indices, (numtx_s *)joints,
                      (struct DWA_WEIGHT_BLOCK **)weights, render_flags, 0, 0);
    NuSpecialConstAlpha(0, 0.0f);
    NuSpecialMtlMap(0, NULL);
    nurndr_forced_mtl = NULL;
    object[0x1a8] = old;
    if (six != 0) {
        indices[six] = 6;
    }
    if (zero != 0) {
        indices[zero] = 0;
    }
}

extern i32 g_unk029f3f60;

i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip, i32 clip_screen);
i32 FUN_007143f0(NUHGOBJ_EVAL *object, NUMTX *world, NUMTX *joints, i32 count, NUVEC *positions, i32 exclusion_mask);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

struct Unk59b990Hier {
    u8 pad000[0x1a0];
    u8 suppress_shadow_points; // 0x1a0
    u8 pad1a1[0x1ac - 0x1a1];
    NUVEC bounds_min; // 0x1ac
    NUVEC bounds_max; // 0x1b8
};

struct Unk59b990Obj {
    u8 pad000[0x1f8];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x25a - 0x200];
    u16 surface_effect_count; // 0x25a
    u16 surface_effect_id;    // 0x25c
};

#define DWA(i) ((DwaAnim *)model->model_data_c[i])
#define ANI(i) ((ANI3_HEADER *)model->model_data_b[i])
#define CFGF(i) (model->animation_configs[i]->flags & 0x220)
#define SIZEMAX(a, b) ((a) > (b) ? (a) : (b))

#undef DWA
#undef ANI
#undef CFGF
#undef SIZEMAX

i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index) {
    if (list != 0) {
        i32 i = 0;
        for (; list->model_id != -1; list++, i++) {
            if (list->model_id == id) {
                if (out_index != 0) {
                    *out_index = i;
                }
                return 1;
            }
        }
    }
    if (out_index != 0) {
        *out_index = -1;
    }
    return 0;
}

struct NUFPAR {
    char pad0[0x910];
    char *word_buffer_ptr;
};
struct nufpar_s;
nufpar_s *NuFParCreate(char *filename);
struct nufpar_s;
i32 NuFParGetLine(nufpar_s *parser);
i32 NuFParGetWord(nufpar_s *parser);
void NuFParDestroy(nufpar_s *parser);

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source) {
    if (animation == -1) {
        return 0;
    }
    if (packet->blending != 0) {
        if (target != 0 && packet->blend_animation_b == animation) {
            return &packet->blend_target_time;
        }
        if (source != 0 && packet->blend_animation_a == animation) {
            return &packet->blend_source_time;
        }
    } else {
        if (packet->animation_index == animation) {
            return &packet->current_time;
        }
    }
    return 0;
}

// from saga legoapi/items/base/apiobject.cpp
i32 CurrentAnim(ANIMPACKET_s *packet) {
    if (packet->blending != 0) {
        return packet->blend_animation_b;
    }
    return packet->animation_index;
}

u32 ActionInfoFlags(i32 action) {
    if (APIActionInfo != 0 && action >= 0 && action < apicharsys->model_id_capacity) {
        return APIActionInfo[action].flags;
    }
    return 0;
}

const char *ActionInfoName(i32 action) {
    if (APIActionInfo != 0 && action >= 0 && action < apicharsys->model_id_capacity) {
        return APIActionInfo[action].name;
    }
    return "?";
}
