// from lb1 batman/game_deb_unk.cpp

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_types.h"
#include <stddef.h>
#include <string.h>

#include "../nu2api/numusic/debris_types.h"
typedef struct debris_info_s debinftype;

i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore);

extern i32 debinf_count;
extern debinftype **debtab;
extern "C" i32 edpp_page_used[8];

#include "../nu2api/numath/nuvec4.h"

#include "../gameapi/gameobject_unk.h"

#include "../nu2api/nu3d/nuspecial.h"

#include "../nu2api/nu3d/nugscn_unk.h"

// TCS layout, from saga-pc gameapi/edtools/edanim_internal.h

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);

extern NUGSCN_s *edanim_page_scene[8];

i32 edmainQueryLocVec(void);

extern struct debris_key_s *debkeydata;

extern nuvec_s *g_cameraEmitterPos;

i32 DebrisTorusCollisionCheckScaleYFlag(NUVEC *, f32, f32, u8);

i32 DebrisCollisionCheckScaleYFlag(NUVEC *, f32, f32, u8);

extern NUVEC debris_collide_pt;

i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, NUVEC *position, f32 radius, f32 y_scale, u8 flags);

struct TorusCollData {
    i32 key_index;
    u32 flags;
};
struct DebCollEntry;
extern DebCollEntry *toruscolldata;
extern i32 numtoruscolldata;

// from saga-pc gameapi/gameliball.cpp
i32 DebrisTorusCollisionCheckScaleYFlag(NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    i32 i;
    for (i = 0; i < numtoruscolldata; ++i) {
        if ((((TorusCollData *)toruscolldata)[i].flags & flags) != 0 &&
            DebrisSingleTorusCollisionCheckScaleYFlag(((TorusCollData *)toruscolldata)[i].key_index, position, radius, y_scale, flags) !=
                0) {
            return ((TorusCollData *)toruscolldata)[i].key_index;
        }
    }
    return -1;
}

i32 DebrisTorusCollisionCheck3(NUVEC *position, f32 radius, f32 y_scale) {
    return DebrisTorusCollisionCheckScaleYFlag(position, radius, y_scale, 3);
}

i32 FUN_009a1c50(NUVEC *position, f32 radius, u8 flags) {
    return DebrisTorusCollisionCheckScaleYFlag(position, radius, 1.0f, flags);
}

i32 FUN_009a1c80(NUVEC *position, f32 radius) {
    return DebrisTorusCollisionCheckScaleYFlag(position, radius, 1.0f, 3);
}

// from saga-pc gameapi/gameliball.cpp
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index, NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    debinftype *effect;
    debinftype *collision;
    i32 i;
    if (debkeydata[key_index].effect_index != 0 && debkeydata[key_index].effect_index != -1) {
        effect = debtab[debkeydata[key_index].effect_index];
        if (effect != NULL && (effect->collision_flags & flags) != 0 && effect->process_spheres != 0) {
            collision = effect;
            for (i = 0; i < effect->process_spheres; ++i) {
                DEBRIS_PROCESS_SPHERE *sphere = &debkeydata[key_index].process_spheres[i];
                f32 age = globaltime - sphere->time;
                f32 time;
                f32 effect_radius;
                f32 dx;
                f32 dy;
                f32 dz;
                if (!(age >= 0.0f && age <= effect->particle_lifetime)) {
                    continue;
                }
                debris_collide_pt.x = sphere->momentum.x * age;
                debris_collide_pt.y = sphere->momentum.y * age;
                debris_collide_pt.z = sphere->momentum.z * age;
                debris_collide_pt.y = age * age * effect->gravity + debris_collide_pt.y;
                debris_collide_pt.x += sphere->position.x;
                debris_collide_pt.y += sphere->position.y;
                debris_collide_pt.z += sphere->position.z;
                time = age / effect->particle_lifetime;
                {
                    i32 segment;
                    f32 numerator;
                    f32 denominator;
                    effect_radius = 0.0f;
                    for (segment = 0; segment < 7; ++segment) {
                        if (time >= collision->collision_keys[segment].time && time <= collision->collision_keys[segment + 1].time) {
                            numerator = time - collision->collision_keys[segment].time;
                            denominator = collision->collision_keys[segment + 1].time - collision->collision_keys[segment].time;
                            effect_radius = collision->collision_keys[segment].value +
                                            (numerator / denominator) *
                                                (collision->collision_keys[segment + 1].value - collision->collision_keys[segment].value);
                            break;
                        }
                    }
                }
                if (effect_radius <= 0.0f) {
                    continue;
                }
                dx = position->x - debris_collide_pt.x;
                dy = position->y - debris_collide_pt.y;
                dz = position->z - debris_collide_pt.z;
                if (y_scale != 1.0f) {
                    dy *= (radius + effect_radius) / (radius * y_scale + effect_radius);
                }
                if (dx * dx + dy * dy + dz * dz < (radius + effect_radius) * (radius + effect_radius)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct SphereCollEntry {
    i32 key_index;
    u32 flags;
};
struct DebCollEntry;
extern DebCollEntry *spherecolldata;

extern i32 numspherecolldata;

i32 DebrisCollisionCheckScaleYFlag(NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    i32 i;
    for (i = 0; i < numspherecolldata; ++i) {
        if ((((SphereCollEntry *)spherecolldata)[i].flags & flags) != 0 &&
            DebrisSingleCollisionCheckScaleYFlag(((SphereCollEntry *)spherecolldata)[i].key_index, position, radius, y_scale, flags) != 0) {
            return ((SphereCollEntry *)spherecolldata)[i].key_index;
        }
    }
    return -1;
}

i32 DebrisCollisionCheck3(NUVEC *position, f32 radius, f32 y_scale) {
    return DebrisCollisionCheckScaleYFlag(position, radius, y_scale, 3);
}

i32 FUN_009a1f90(NUVEC *position, f32 radius, u8 flags) {
    return DebrisCollisionCheckScaleYFlag(position, radius, 1.0f, flags);
}

i32 FUN_009a1fc0(NUVEC *position, f32 radius) {
    return DebrisCollisionCheckScaleYFlag(position, radius, 1.0f, 3);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 DebrisAllCollisionCheckScaleYFlag(NUVEC *p, f32 r, f32 y, u8 f) {
    i32 result = DebrisCollisionCheckScaleYFlag(p, r, y, f);
    if (result == -1) {
        DebrisTorusCollisionCheckScaleYFlag(p, r, y, f);
        return -1;
    }
    return result;
}

extern i32 freedebchkptrg;

struct DebrisGlassMtl;
static DebrisGlassMtl *DebrisGlassCopyMaterial = 0;
extern i32 DebrisGlassInitialized;
struct MtlFlags;
void NuMtlDestroy(MtlFlags *material);
void NuTexDestroy(i32 tex_id);
extern i32 debris_rt;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisGlassClose(void) {
    if (DebrisGlassInitialized != 0) {
        if (DebrisGlassCopyMaterial != NULL) {
            NuMtlDestroy((MtlFlags *)DebrisGlassCopyMaterial);
            DebrisGlassCopyMaterial = NULL;
        }
        if (debris_rt != 0) {
            NuTexDestroy(debris_rt);
            debris_rt = 0;
        }
        DebrisGlassInitialized = 0;
    }
}

void Unk_009a2080(void) {
}

void Unk_009a2090(void) {
}

extern i32 debrisseed;

struct DebrisGlassAttribs {
    u32 alpha_mode : 4;    // 0x000:0
    u32 filter_mode : 2;   // 0x000:4
    u32 mip_mode : 2;      // 0x000:6
    u32 u_address : 2;     // 0x000:8
    u32 v_address : 2;     // 0x000:10
    u32 cull_mode : 2;     // 0x000:12
    u32 z_mode : 2;        // 0x000:14
    u32 lighting : 2;      // 0x000:16
    u32 vertex_colour : 1; // 0x000:18
    u32 alpha_write : 1;   // 0x000:19
    u32 alpha_test : 3;    // 0x000:20
    u32 alpha_ref : 8;     // 0x000:23
};

struct DebrisGlassMtl {
    char pad0[0x40];
    DebrisGlassAttribs attribs;
    char pad44[0x10];
    f32 r, g, b;
    char pad60[0x10];
    f32 opacity;
    u16 texture_id;
};

extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern f32 DebrisGlassU1;
extern f32 DebrisGlassV1;
i32 NuPower2(i32 value);
numtl_s *NuMtlCreateEx(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);

void DebrisSetSeed(i32 v) {
    debrisseed = v;
}

i32 Unk_009a2190(void) {
    return debrisseed;
}

extern f32 debris_thinning_level;

extern i32 DebrisCutSceneMode;

void Unk_SetGlobal_009a21d0(i32 v) {
    DebrisCutSceneMode = v;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetThinningLevel(f32 level) {
    debris_thinning_level = level > 1.0f ? level : 1.0f;
}

extern i32 forced_debris_thinning;

extern i32 debris_detail_level;

void Unk_009a2210(i32 value) {
    debris_detail_level = value;
}

void Unk_SetGlobal_009a2220(i32 v) {
    forced_debris_thinning = v;
}

void Unk_009a2230(void) {
}

char *NuSpecialGetName(nuhspecial_s *sp);
int NuStrNICmp(const char *a, const char *b, int n);
i32 NuGScnNumSpecials(NUGSCN *);

i32 NuGScnFindSpecialByName(char *name, NUGSCN *scene, nuhspecial_s *out) {
    if (scene != NULL) {
        for (i32 i = 0; i < NuGScnNumSpecials(scene); i++) {
            nuhspecial_s special;
            NuGScnGetSpecial(&special, scene, i);
            if (NuStrNICmp(NuSpecialGetName(&special), name, 0x13) == 0) {
                if (out != NULL) {
                    *out = special;
                }
                return i;
            }
        }
    }
    return -1;
}

extern i32 edanim_page_on[8];

extern i32 edanim_nearest;

extern void *unk_0109a944;

i32 NuGScnNumSpecials(NUGSCN *);

extern NUVEC edanim_cam_pos;

extern i32 edanim_nearest_param_id;

// from saga-pc gameapi/gameliball.cpp
void edanimDetermineNearestAnim(f32 distance) {
    nuhspecial_s special;
    NUVEC delta;
    f32 candidate;
    i32 i;
    if (((NUGSCN *)unk_0109a944) == NULL) {
        return;
    }
    if (edanim_nearest != -1) {
        NuGScnGetSpecial(&special, ((NUGSCN *)unk_0109a944), edanim_nearest);
        NuVecSub(&delta, &edanim_cam_pos, NuSpecialGetPos(&special));
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (candidate == 0.0f) {
            return;
        }
    }
    edanim_nearest = -1;
    edanim_nearest_param_id = -1;
    for (i = 0; i < NuGScnNumSpecials(((NUGSCN *)unk_0109a944)); ++i) {
        NuGScnGetSpecial(&special, ((NUGSCN *)unk_0109a944), i);
        NuVecSub(&delta, &edanim_cam_pos, NuSpecialGetPos(&special));
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 0.0f || candidate < distance) {
            distance = candidate;
            edanim_nearest = i;
        }
    }
    if (edanim_nearest != -1) {
        for (i = 0; i < 64; ++i) {
            if (AnimParams[i].instance_id == edanim_nearest) {
                edanim_nearest_param_id = i;
                return;
            }
        }
    }
}

extern i32 edanim_nearest_particle;

// from saga-pc gameapi/gameliball.cpp (edanimDetermineNearestParticle)
void edanimDetermineNearestParticle(f32 distance) {
    nuhspecial_s special;
    nuvec_s *base_position;
    NUVEC delta;
    NUVEC world_position;
    f32 length;
    i32 particle;
    if (edanim_nearest == -1 || edanim_nearest_param_id == -1) {
        edanim_nearest_particle = -1;
        return;
    }

    NuGScnGetSpecial(&special, ((NUGSCN *)unk_0109a944), edanim_nearest);
    base_position = NuSpecialGetPos(&special);

    if (edanim_nearest_particle != -1) {
        NuVecAdd(&world_position, base_position, (NUVEC *)AnimParams[edanim_nearest_param_id].effect_positions[edanim_nearest_particle]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        length = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (length == 0.0f) {
            return;
        }
    }
    edanim_nearest_particle = -1;
    for (particle = 0; particle < AnimParams[edanim_nearest_param_id].effect_count; ++particle) {
        f32 candidate;
        NuVecAdd(&world_position, base_position, (NUVEC *)AnimParams[edanim_nearest_param_id].effect_positions[particle]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 0.0f || candidate < distance) {
            distance = candidate;
            edanim_nearest_particle = particle;
        }
    }
}

extern i32 edanim_nearest_sound;

// from saga-pc gameapi/gameliball.cpp (edanimDetermineNearestSound)
void edanimDetermineNearestSound(f32 distance) {
    nuhspecial_s special;
    nuvec_s *base_position;
    NUVEC delta;
    NUVEC world_position;
    f32 length;
    i32 sound;
    if (edanim_nearest == -1 || edanim_nearest_param_id == -1) {
        edanim_nearest_sound = -1;
        return;
    }

    NuGScnGetSpecial(&special, ((NUGSCN *)unk_0109a944), edanim_nearest);
    base_position = NuSpecialGetPos(&special);

    if (edanim_nearest_sound != -1) {
        NuVecAdd(&world_position, base_position, &AnimParams[edanim_nearest_param_id].sound_positions[edanim_nearest_sound]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        length = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (length == 0.0f) {
            return;
        }
    }
    edanim_nearest_sound = -1;
    for (sound = 0; sound < AnimParams[edanim_nearest_param_id].sound_count; ++sound) {
        f32 candidate;
        NuVecAdd(&world_position, base_position, &AnimParams[edanim_nearest_param_id].sound_positions[sound]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 0.0f || candidate < distance) {
            distance = candidate;
            edanim_nearest_sound = sound;
        }
    }
}

extern i32 edanim_params_used;

// from saga-pc gameapi/gameliball.cpp
void edanimSoundPlace(i32 sound_index, NUVEC *position) {
    nuhspecial_s special;
    NuGScnGetSpecial(&special, ((NUGSCN *)unk_0109a944), edanim_nearest);
    NuVecSub(&AnimParams[edanim_nearest_param_id].sound_positions[sound_index], position, NuSpecialGetPos(&special));
}

extern i32 edanim_emitroty;

extern i32 edanim_emitrotz;

// from saga-pc gameapi/gameliball.cpp
void edanimSoundDestroy(i32 parameter_index, i32 sound_index) {
    i32 i;
    for (i = sound_index; i < AnimParams[parameter_index].sound_count - 1; ++i) {
        AnimParams[parameter_index].sound_ids[i] = AnimParams[parameter_index].sound_ids[i + 1];
        AnimParams[parameter_index].sound_values[i] = AnimParams[parameter_index].sound_values[i + 1];
        memcpy(&AnimParams[parameter_index].sound_positions[i], &AnimParams[parameter_index].sound_positions[i + 1], sizeof(NUVEC));
        strcpy(AnimParams[parameter_index].sound_names[i], AnimParams[parameter_index].sound_names[i + 1]);
    }
    --AnimParams[parameter_index].sound_count;
}

#include <string.h>

extern i32 edanim_particle_type;

extern i32 edanim_page_used[8];
struct NUGSCN_s;

// from lij1 legogame/game_deb_unk.cpp
#include <xmmintrin.h>
struct nuvec_s;

typedef struct edanim_param_sLij1 {
    u8 pad00[0x4];
    i32 effect_count; // 0x4
    u8 pad08[0x14];
    char effect_names[8][16]; // 0x1c
    i32 effect_ids[8];        // 0x9c
    i32 effect_intervals[8];  // 0xbc
    i32 effect_flags[8];      // 0xdc
    u8 padfc[0x1fc];
} EDANIM_PARAMLij1;

extern struct edanim_param_s g_unk010841b4[64];

typedef struct debris_info_sLij1 {
    // size 0x428
    u8 pad_name[0x3c];
    char name[16];
    u8 pad10[0x2ae];
    u8 collision_flags; // 0x2fa
    u8 pad2fb[0x11];
    f32 torus_radius1;               // 0x30c
    f32 torus_radius2;               // 0x310
    f32 torus_lifetime;              // 0x314
    DEBRIS_FLOAT_KEY torus_keys1[8]; // 0x318
    DEBRIS_FLOAT_KEY torus_keys2[8]; // 0x358
    DEBRIS_FLOAT_KEY torus_keys3[8]; // 0x398
    u8 pad3d8[0x58];
} DEBRIS_INFOLij1;

typedef struct debris_info_sLij1 debinftypeLij1;
void edanimParticlePlace(i32 particle_index, NUVEC *position);

void edanimParticleCreate(NUVEC *position) {
    i32 index = ((EDANIM_PARAMLij1 *)g_unk010841b4)[edanim_nearest_param_id].effect_count;
    if (index != 8 && edanim_particle_type != -1) {
        edanimParticlePlace(index, position);
        ((EDANIM_PARAMLij1 *)g_unk010841b4)[edanim_nearest_param_id].effect_ids[index] = edanim_particle_type;
        strcpy(((EDANIM_PARAMLij1 *)g_unk010841b4)[edanim_nearest_param_id].effect_names[index],
               (*(debinftypeLij1 ***)&debtab)[edanim_particle_type]->name);
        ((EDANIM_PARAMLij1 *)g_unk010841b4)[edanim_nearest_param_id].effect_intervals[index] = 60;
        ((EDANIM_PARAMLij1 *)g_unk010841b4)[edanim_nearest_param_id].effect_flags[index] = 0;
        ++((EDANIM_PARAMLij1 *)g_unk010841b4)[edanim_nearest_param_id].effect_count;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga legoapi/render/core/gameliball.cpp
void edanimParticleDestroy(i32 parameter_index, i32 particle_index) {
    for (i32 index = particle_index; index < AnimParams[parameter_index].effect_count - 1; ++index) {
        AnimParams[parameter_index].effect_ids[index] = AnimParams[parameter_index].effect_ids[index + 1];
        AnimParams[parameter_index].effect_intervals[index] = AnimParams[parameter_index].effect_intervals[index + 1];
        AnimParams[parameter_index].effect_flags[index] = AnimParams[parameter_index].effect_flags[index + 1];
        AnimParams[parameter_index].effect_unk100[index] = AnimParams[parameter_index].effect_unk100[index + 1];
        memcpy(AnimParams[parameter_index].effect_positions[index], AnimParams[parameter_index].effect_positions[index + 1], sizeof(NUVEC));
        strcpy(AnimParams[parameter_index].effect_names[index], AnimParams[parameter_index].effect_names[index + 1]);
    }
    --AnimParams[parameter_index].effect_count;
    AnimParams[parameter_index].effect_unk100[AnimParams[parameter_index].effect_count] = -1;
}

struct EdSlotAt561450 {
    i32 id;
    char pad4[0x2d4 - 4];
};

extern EDANIM_PARAM AnimParams[64];
extern i32 edanim_next_param;

// from saga-pc gameapi/gameliball.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <stdio.h>
#include <float.h>
struct NUGSCN_sTcs;
extern "C" i32 edbri_page_on[8];
extern "C" void edbriBridgesReset(void);
extern "C" struct NUGSCN_sTcs *edbri_page_scene[8];

typedef struct NUGSCN_sTcs {
    u8 pad00[0x1d4];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCNTcs;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PC_EDBRIDGE {
    // size 0x44
    i32 instance_id;
    u8 pad04[0x18];
    i8 connection_index; // 0x1c
    u8 pad1d[0x2db];
} PC_EDBRIDGE;

extern "C" i32 edbri_bridges_used;
extern "C" PC_EDBRIDGE edBridges[64];
extern "C" i32 edbri_page_used[8];
extern "C" void NuBridgeInit(void);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" NUGSCNTcs *edbri_page_scene[8];

extern "C" void edbriBridgesReset(void) {
    i32 i;
    NuBridgeInit();
    for (i = 0; i < 64; ++i) {
        edBridges[i].instance_id = -1;
        edBridges[i].connection_index = -1;
    }
    for (i = 0; i < 8; ++i) {
        edbri_page_used[i] = 0;
        edbri_page_scene[i] = NULL;
        edbri_page_on[i] = 0;
    }
    edbri_bridges_used = 0;
}

extern "C" void edanimStartPage(i32 page) {
    if (edanim_page_used[page] != 0 && ((i32 *)edanim_page_scene)[page] != 0 && edanim_page_on[page] == 0) {
        edanim_page_on[page] = 1;
    }
}

// from saga-pc gameapi/gameliball.cpp
extern "C" void edanimStartAllPages(void) {
    i32 page;
    for (page = 0; page < 8; ++page) {
        edanimStartPage(page);
    }
}

extern i32 edanim_nearest_sound;
extern i32 numtoruscolldata;
extern f32 DebrisGlassV1;
extern i32 edanim_particle_type;
extern i32 edanim_nearest_particle;
extern i32 numspherecolldata;
extern i32 edanim_page_on[8];
extern NUVEC edanim_cam_pos;
extern DebCollEntry *spherecolldata;
extern NUVEC debris_collide_pt;
extern f32 DebrisGlassU1;
extern DebCollEntry *toruscolldata;
extern i32 edanim_nearest_param_id;

i32 edanim_nearest_sound = 0;
i32 numtoruscolldata = 0;
f32 DebrisGlassV1 = 0.0f;
i32 edanim_particle_type = 0;
i32 edanim_nearest_particle = 0;
i32 numspherecolldata = 0;
i32 edanim_page_on[8] = {0};
NUVEC edanim_cam_pos = {0};
DebCollEntry *spherecolldata = 0;
NUVEC debris_collide_pt = {0};
f32 DebrisGlassU1 = 0.0f;
DebCollEntry *toruscolldata = 0;
i32 edanim_nearest_param_id = 0;

i32 LookupDebrisEffectPage(char *name, i32 page);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 LookupDebrisEffect(char *name) {
    return LookupDebrisEffectPage(name, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 DebrisFindAllOfType(i32 effect_index, NUVEC *positions, i32 *handles, i32 capacity, i32 skip, i32 active_only) {
    i32 count = 0;
    i32 i;
    for (i = 0; i < maxdebkeys; ++i) {
        if (debkeydata[i].effect_index == effect_index && (active_only == 0 || debkeydata[i].allocated_chunk_count != 0)) {
            if (count - skip >= 0 && count - skip < capacity) {
                if (positions != NULL) {
                    positions[count - skip].x = debkeydata[i].position.x;
                    positions[count - skip].y = debkeydata[i].position.y;
                    positions[count - skip].z = debkeydata[i].position.z;
                }
                if (handles != NULL) {
                    handles[count - skip] = i;
                }
            }
            ++count;
        }
    }
    return count - skip;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 DebrisGetRingProperties(i32 handle, NUVEC *origin, NUVEC *direction, f32 *radius) {
    debinftype *effect = debtab[debkeydata[handle].effect_index];
    struct debris_key_s *key = &debkeydata[handle];
    NUVEC axis;
    if (effect == NULL) {
        return 0;
    }
    origin->x = key->position.x;
    origin->y = key->position.y;
    origin->z = key->position.z;
    if (effect->generator_type == 11) {
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
    } else {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
    }
    NuVecMtxTransform(&axis, &axis, &key->emitter_orientation);
    direction->x = axis.x;
    direction->y = axis.y;
    direction->z = axis.z;
    if (effect->generator_type != 6 && effect->generator_type != 7 && effect->generator_type != 11) {
        *radius = 0.0f;
        return 0;
    }
    *radius = effect->emitter_random_extent.x;
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 DebrisGetConeProperties(i32 handle, NUVEC *origin, NUVEC *end, f32 *start_radius, f32 *end_radius, NUVEC *direction, f32 *length,
                            f32 *speed) {
    debinftype *effect = debtab[debkeydata[handle].effect_index];
    struct debris_key_s *key = &debkeydata[handle];
    NUVEC axis;
    f32 cone_length;
    if (effect == NULL) {
        return 0;
    }
    origin->x = key->position.x;
    origin->y = key->position.y;
    origin->z = key->position.z;
    if (effect->generator_type != 8) {
        end->x = end->y = end->z = 0.0f;
        *direction = *end;
        *start_radius = *end_radius = *length = *speed = 0.0f;
        return 0;
    }
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    NuVecMtxTransform(&axis, &axis, &key->emitter_orientation);
    direction->x = axis.x;
    direction->y = axis.y;
    direction->z = axis.z;
    *speed = effect->momentum_base;
    cone_length = effect->momentum_base * effect->particle_lifetime;
    *length = cone_length;
    end->x = cone_length * direction->x + origin->x;
    end->y = direction->y * *length + origin->y;
    end->z = *length * direction->z + origin->z;
    *start_radius = (effect->emitter_random_extent.z + effect->emitter_random_extent.x) * 0.5;
    *end_radius = (effect->rotor_speed_y + effect->momentum_random_x) / (f64)2.8f * effect->particle_lifetime + *start_radius;
    return 1;
}

// from saga-pc gameapi/gameliball.cpp
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    debinftype *effect;
    debinftype *collision;
    f32 age;
    f32 time;
    f32 ring_radius;
    f32 horizontal_radius;
    f32 vertical_radius;
    f32 dx;
    f32 dy;
    f32 dz;
    if (debkeydata[key_index].effect_index == 0 || debkeydata[key_index].effect_index == -1) {
        return 0;
    }
    effect = debtab[debkeydata[key_index].effect_index];
    if (effect == NULL || (effect->collision_flags & flags) == 0) {
        return 0;
    }
    collision = effect;
    if (collision->torus_lifetime == 0.0f) {
        return 0;
    }
    ring_radius = 0.0f;
    horizontal_radius = 0.0f;
    vertical_radius = 0.0f;
    age = globaltime > debkeydata[key_index].emission_time ? globaltime - debkeydata[key_index].emission_time
                                                           : globaltime - debkeydata[key_index].previous_emission_time;
    if (!(age > 0.0f && age < collision->torus_lifetime)) {
        return 0;
    }
    time = age / collision->torus_lifetime;
    {
        i32 segment;
        f32 numerator;
        f32 denominator;
        for (segment = 0; segment < 7; ++segment) {
            if (time >= collision->torus_keys1[segment].time && time <= collision->torus_keys1[segment + 1].time) {
                numerator = time - collision->torus_keys1[segment].time;
                denominator = collision->torus_keys1[segment + 1].time - collision->torus_keys1[segment].time;
                ring_radius =
                    collision->torus_keys1[segment].value +
                    (numerator / denominator) * (collision->torus_keys1[segment + 1].value - collision->torus_keys1[segment].value);
                break;
            }
        }
    }
    {
        i32 segment;
        f32 numerator;
        f32 denominator;
        for (segment = 0; segment < 7; ++segment) {
            if (time >= collision->torus_keys2[segment].time && time <= collision->torus_keys2[segment + 1].time) {
                numerator = time - collision->torus_keys2[segment].time;
                denominator = collision->torus_keys2[segment + 1].time - collision->torus_keys2[segment].time;
                horizontal_radius =
                    collision->torus_keys2[segment].value +
                    (numerator / denominator) * (collision->torus_keys2[segment + 1].value - collision->torus_keys2[segment].value);
                break;
            }
        }
    }
    {
        i32 segment;
        f32 numerator;
        f32 denominator;
        for (segment = 0; segment < 7; ++segment) {
            if (time >= collision->torus_keys3[segment].time && time <= collision->torus_keys3[segment + 1].time) {
                numerator = time - collision->torus_keys3[segment].time;
                denominator = collision->torus_keys3[segment + 1].time - collision->torus_keys3[segment].time;
                vertical_radius =
                    collision->torus_keys3[segment].value +
                    (numerator / denominator) * (collision->torus_keys3[segment + 1].value - collision->torus_keys3[segment].value);
                break;
            }
        }
    }
    ring_radius *= collision->torus_radius1;
    horizontal_radius *= collision->torus_radius2;
    vertical_radius *= collision->torus_radius2;
    debris_collide_pt.x = position->x - debkeydata[key_index].position.x;
    debris_collide_pt.y = 0.0f;
    debris_collide_pt.z = position->z - debkeydata[key_index].position.z;
    NuVecNorm(&debris_collide_pt, &debris_collide_pt);
    NuVecScale(&debris_collide_pt, &debris_collide_pt, ring_radius);
    debris_collide_pt.x += debkeydata[key_index].position.x;
    debris_collide_pt.y += debkeydata[key_index].position.y;
    debris_collide_pt.z += debkeydata[key_index].position.z;
    dx = position->x - debris_collide_pt.x;
    dy = position->y - debris_collide_pt.y;
    dz = position->z - debris_collide_pt.z;
    if (y_scale != 1.0f || horizontal_radius != vertical_radius) {
        dy *= (radius + horizontal_radius) / (radius * y_scale + vertical_radius);
    }
    return (dy * dy) + (dx * dx) + dz * dz < (radius + horizontal_radius) * (radius + horizontal_radius);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetUserData(i32 handle, void *user_data) {
    if (handle != -1) {
        debkeydata[handle].user_data = user_data;
    }
}

// from saga-pc gameapi/gameliball.cpp
extern NUVEC *g_unk0109a7b0;

float edanimPlayerAnimDistance(i32 parameter_index) {
    if (g_unk0109a7b0 != NULL) {
        nuhspecial_s special;
        NuGScnGetSpecial(&special, edanim_page_scene[AnimParams[parameter_index].page], AnimParams[parameter_index].instance_id);
        return NuVecDist(NuSpecialGetPos(&special), g_unk0109a7b0, NULL);
    }
    return 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edanimFreeParam(i32 index) {
    if (AnimParams[index].instance_id != -1) {
        AnimParams[index].instance_id = -1;
    }
    --edanim_params_used;
}

// from saga-pc gameapi/gameliball.cpp
void edanimParticlePlace(i32 particle_index, NUVEC *position) {
    nuhspecial_s special;
    NuGScnGetSpecial(&special, ((NUGSCN *)unk_0109a944), edanim_nearest);
    NuVecSub((NUVEC *)AnimParams[edanim_nearest_param_id].effect_positions[particle_index], position, NuSpecialGetPos(&special));
    AnimParams[edanim_nearest_param_id].effect_angles[particle_index] = edanim_emitrotz;
    AnimParams[edanim_nearest_param_id].effect_angle_ranges[particle_index] = edanim_emitroty;
}
