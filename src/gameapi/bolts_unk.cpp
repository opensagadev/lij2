// from lb1 gameapi/bolts_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "sfx_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"

typedef struct nufpar_s NUFPAR;

// The keyword parsers' view of a bolt type (PC layout).
struct BoltTypeKw_s {
    char name[16];                  // 0x00
    f32 speed;                      // 0x10
    f32 duration;                   // 0x14
    f32 gravity;                    // 0x18
    f32 radius;                     // 0x1c
    f32 scale;                      // 0x20
    f32 scaletime;                  // 0x24
    i16 debris_shoot;               // 0x28
    i16 debris_hit[3];              // 0x2a
    i16 debris_moving[2];           // 0x30
    u16 debris_moving_count[2];     // 0x34
    i16 part_hit;                   // 0x38
    u8 damage;                      // 0x3a
    i8 reflect_type;                // 0x3b
    i32 rand_angle;                 // 0x3c
    void (*fn[5])(struct bolt_s *); // 0x40, callbacks (BoltSys_FixUpBoltTypes)
    u8 pad54[0x58 - 0x54];
    u64 flags;            // 0x58
    i16 sfx_shoot;        // 0x60
    i16 sfx_hit;          // 0x62
    f32 target_dist_near; // 0x64, squared
    f32 target_dist_mid;  // 0x68, squared
    u16 target_deg_near;  // 0x6c
    u16 target_deg_mid;   // 0x6e
    u16 target_deg_far;   // 0x70
    u8 pad72[0x74 - 0x72];
    nuhspecial_s obj;          // 0x74
    nuhspecial_s glow_obj;     // 0x80
    nuhspecial_s ref_obj;      // 0x8c
    nuhspecial_s ref_glow_obj; // 0x98
    nuhspecial_s shadow_obj;   // 0xa4
};

struct BoltModel_s {
    u8 pad0[0x14];
    void *points_of_interest[1]; // 0x14
};

struct BoltGameChar_s {
    u8 pad0[0x13c];
    u32 flags_13c; // 0x13c
    u8 pad140[0x148 - 0x140];
    u32 flags_148; // 0x148
    u8 pad14c[0x1aa - 0x14c];
    i16 sfx_shoot; // 0x1aa
    u8 pad1ac[0x1ec - 0x1ac];
    i8 weapon_joints[4];       // 0x1ec
    i8 weapon_shoot_joints[4]; // 0x1f0
};

struct BoltCharData_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    BoltGameChar_s *game_character; // 0x24
};

struct BoltObj_s {
    u8 pad00[0x4c - 0x0];
    u32 flags_1fc;
    // 0x4c
    BoltModel_s *model;
    // 0x50
    BoltCharData_s *char_data;
    u8 pad58[0x6c - 0x58];
    u8 player_index;
    u8 pad6d[0x6e - 0x6d];
    u8 dead;
    u8 pad6f[0x70 - 0x6f];
    NUVEC velocity;
    u8 pad7c[0xac - 0x7c];
    f32 collision_radius;
    u8 padb0[0x178 - 0xb0];
    NUVEC bbox_min;
    // 0x178
    NUVEC bbox_max;
    u8 pad190[0x1f8 - 0x190];
    u32 flags_1f8;
    u8 pad1fc[0x21c - 0x1fc];
    f32 floor_height;
    // 0x21c
    f32 f220;
    u8 pad224[0x246 - 0x224];
    u16 yaw;
    u8 pad248[0x254 - 0x248];
    u8 model_draw_result;
    u8 pad255[0x964 - 0x255];
    f32 f964;
    u8 pad968[0x9d0 - 0x968];
    u16 context_animation;
    u8 pad9d2[0x9db - 0x9d2];
    u8 character_context;
    u8 pad9dc[0xb2c - 0x9dc];
    NUVEC hand_position;
    u8 padb38[0xb98 - 0xb38];
    NUMTX locator_matrices[16];
    u8 padf98[0x1108 - 0xf98];
    NUVEC attack_target_position;
    // 0x1108
    NUVEC attack_target_velocity;
    u8 pad1120[0x1158 - 0x1120];
    struct BoltObj_s *parent;
    u8 pad115c[0x1160 - 0x115c];
    struct BoltObj_s *f1160;
    u8 pad1164[0x11f4 - 0x1164];
    f32 hit_cooldown[5];
    u8 pad1208[0x1310 - 0x1208];
    // 0x130c
    u32 flags_1310;
    u8 pad1314[0x131b - 0x1314];
    u8 shot_flags;
    u8 pad131c[0x1329 - 0x131c];
    i8 item_ix;
    u8 pad132a[0x1364 - 0x132a];
    NUVEC script_target_position;
    // 0x1364
    NUVEC previous_script_target_position;
    u8 pad137c[0x13b8 - 0x137c];
    struct BoltObj_s *aim_target;
    u8 pad13bc[0x140c - 0x13bc];
    u32 portal_flags;
    // 0x140c
    u32 flags_1410;
    u8 pad1414[0x1420 - 0x1414];
    u8 use_action;
    u8 pad1421[0x1464 - 0x1421];
    NUVEC facing_direction;
    u8 pad1470[0x1548 - 0x1470];
    f32 reflection_height;
    u8 pad154c[0x159e - 0x154c];
    u16 shadow_pitch;
    // 0x159e
    u16 shadow_roll;
    u8 pad15a2[0x15bc - 0x15a2];
    i16 level_object_index;
    u8 pad15be[0x15c2 - 0x15be];
    u8 movement_mode;
    // 0x15c2
    u8 reflection_enabled;
    u8 pad15c4[0x1a3c - 0x15c4];
    u32 flags_130c;
    u8 pad1a40[0x1ff0 - 0x1a40];
    NUVEC collision_position;
    u8 pad1ffc[0x212c - 0x1ffc];
    f32 bounds_radius;
    // 0x212c
    f32 bounds_half_height; // 0x2130
};

void BT_damage(NUFPAR *parser);
void BT_nodeflect(NUFPAR *parser);
void BT_converge(NUFPAR *parser);
void BT_canonlyhitplayers(NUFPAR *parser);
void BT_no_terrain(NUFPAR *parser);
void BT_no_collide(NUFPAR *parser);
void BT_trooper_bolt(NUFPAR *parser);
void BT_single_debris(NUFPAR *parser);
void BT_bolt_water(NUFPAR *parser);
void BT_torpedo(NUFPAR *parser);
void BT_typea(NUFPAR *parser);
void BT_typeb(NUFPAR *parser);
void BT_typec(NUFPAR *parser);
void BT_typed(NUFPAR *parser);

struct BoltFlagName_s {
    char *name;
    u32 pad4;
    u64 flag;
};

struct BTWorld_s {
    u8 pad00[0x138 - 0x0];
    i32 i138;
    u8 pad13c[0x184 - 0x13c];
    nugscn_s *current_gscn;
    u8 pad188[0x2b0c - 0x188];
    struct GIZMOSYS_s *gizmo_sys;
    u8 pad2b10[0x4c28 - 0x2b10];
    BoltTypeKw_s bolt_types[8]; // 0x4c28
};

void BT_name(NUFPAR *parser);
void BT_sceneconfig(NUFPAR *parser);
void BT_obj(NUFPAR *parser);
void BT_ref_obj(NUFPAR *parser);
void BT_glow_obj(NUFPAR *parser);
void BT_ref_glow_obj(NUFPAR *parser);
void BT_shadow_obj(NUFPAR *parser);
void BT_debris_shoot(NUFPAR *parser);
void BT_debris_hit(NUFPAR *parser);
void BT_debris_moving(NUFPAR *parser);
void BT_part_hit(NUFPAR *parser);
void BT_sfx_shoot(NUFPAR *parser);
void BT_sfx_hit(NUFPAR *parser);
void BT_TargetDist_Near(NUFPAR *parser);
void BT_TargetDist_Mid(NUFPAR *parser);
void BT_TargetDeg_Near(NUFPAR *parser);
void BT_TargetDeg_Mid(NUFPAR *parser);
void BT_TargetDeg_Far(NUFPAR *parser);
void BT_NoOffscreenCull(NUFPAR *parser);
void BT_flags(NUFPAR *parser);

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
struct GIZMOSYS_s;
void BT_duration(NUFPAR *parser);
void BT_gravity(NUFPAR *parser);
void BT_radius(NUFPAR *parser);
void BT_rand_angle(NUFPAR *parser);
void BT_scale(NUFPAR *parser);
void BT_scaletime(NUFPAR *parser);
void BT_speed(NUFPAR *parser);

i16 g_unk009618dc = -1;
i32 g_unk00961c04 = -1;
i32 g_unk00961c08 = -1;
i32 g_unk00961c0c = -1;
i32 g_unk00961c10 = -1;
i32 g_unk00961c14 = -1;
i32 FireBoltCreatureMinikit = -1;
i32 g_unk00961c1c = -1;
i32 FireBoltCreatureDefault = -1;
i32 FireBoltCreatureLarge = -1;
i32 g_unk00961c28 = -1;
i32 FireBoltCreatureSmall = -1;
i32 g_unk00961c30 = -1;
i32 g_unk00961c34 = -1;
i32 g_unk00961c38 = -1;
i32 g_unk00961c3c = -1;
i32 g_unk00961c40 = -1;
i32 g_unk00961c44 = -1;
i32 g_unk00961c48 = -1;
i32 g_unk00961c4c = -1;
i32 g_unk00961c50 = -1;
i16 g_unk00961c54 = -1;
i16 g_unk00961c58 = -1;
f32 BoltShootParameter = 0.1f;
extern BoltFlagName_s g_unk00ecadf0[32];
NUFPCOMJMP BoltType_ConfigKeywords[] = {
    {"name", BT_name},
    {"speed", BT_speed},
    {"duration", BT_duration},
    {"radius", BT_radius},
    {"scale", BT_scale},
    {"scaletime", BT_scaletime},
    {"gravity", BT_gravity},
    {"rand_angle", BT_rand_angle},
    {"scene", BT_sceneconfig},
    {"obj", BT_obj},
    {"ref_obj", BT_ref_obj},
    {"glow_obj", BT_glow_obj},
    {"ref_glow_obj", BT_ref_glow_obj},
    {"shadow_obj", BT_shadow_obj},
    {"debris_shoot", BT_debris_shoot},
    {"debris", BT_debris_hit},
    {"debris_hit", BT_debris_hit},
    {"debris_moving", BT_debris_moving},
    {"part_hit", BT_part_hit},
    {"sfx", BT_sfx_shoot},
    {"sfx_shoot", BT_sfx_shoot},
    {"sfx_hit", BT_sfx_hit},
    {"TargetDist_Near", BT_TargetDist_Near},
    {"TargetDist_Mid", BT_TargetDist_Mid},
    {"TargetDeg_Near", BT_TargetDeg_Near},
    {"TargetDeg_Mid", BT_TargetDeg_Mid},
    {"TargetDeg_Far", BT_TargetDeg_Far},
    {"damage", BT_damage},
    {"nodeflect", BT_nodeflect},
    {"converge", BT_converge},
    {"canonlyhitplayers", BT_canonlyhitplayers},
    {"no_terrain", BT_no_terrain},
    {"no_collide", BT_no_collide},
    {"trooper_bolt", BT_trooper_bolt},
    {"single_debris", BT_single_debris},
    {"torpedo", BT_torpedo},
    {"TypeA", BT_typea},
    {"TypeB", BT_typeb},
    {"TypeC", BT_typec},
    {"TypeD", BT_typed},
    {"No_offscreen_cull", BT_NoOffscreenCull},
    {"bolt_water", BT_bolt_water},
    {"flags", BT_flags},
    {0, 0},
};
static nugscn_s *BT_scene = 0;
i32 g_unk00ac7594 = 0;
static BoltTypeKw_s *BT_bolttype = 0;
i32 (*Bolt_HitPlatFn)(BOLT *) = 0;
void (*Bolt_HitCustomFn)(BOLT *, NUVEC *) = 0;
static i32 BT_gdeb_moving_count = 0;
static BTWorld_s *BT_worldinfo = 0;
i32 g_unk0105d1a4 = 0;
NUVEC g_unk00ac75b0 = {0};
bolt_s Bolt[32] = {0};
i32 g_unk00ac9cc0 = 0;
i32 g_unk00ac9cc8 = 0;
i32 g_unk00ac9ccc = 0;
i32 BoltNoObjectMomentum = 0;
i32 (*InitBolt_AddMomentumType)(BOLT *, BoltObj_s *, NUVEC *) = 0;
f32 BoltOverridePlayerSpeed = 0.0f;
f32 BoltOverridePlayerDuration = 0.0f;
i32 (*BoltInitSfxFn)(BoltObj_s *) = 0;

void FUN_006238f0(NUMTX *m, i32 *a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);

// Body in nutrig_unk.h: this TU's copy of the static.
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxSetRotationYInline(f32 *m, i32 a);
static void NuMtxRotateXInline(f32 *m, i32 a);
static void NuMtxRotateZInline(f32 *m, i32 a);

f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);

struct BoltTypeKw_s;
struct BoltObj_s;

typedef i32 NUANG;

void FindAnglesXY(NUVEC *, u16 *, u16 *);

extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
extern "C" void PlatOnOff(i32 index, i32 enabled);

static i32 Bolt_RayCastPrivate(BOLT *bolt, NUVEC *start, NUVEC *movement) {
    NUVEC end;
    NuVecAdd(&end, start, movement);
    BoltObj_s *owner = bolt->owner;
    i32 platform = -1;
    if (owner && owner->level_object_index != -1) {
        platform = owner->level_object_index;
        PlatOnOff(platform, 0);
    }
    i32 hit;
    if (NewRayCastScaleYMask(start, movement, 0.0f, 1.0f, 0, 0) != 0) {
        bolt->hit_platform = (i16)TerrainPlatId();
        bolt->impact_surface = (i8)NewRayCastGetImpactTerrainType();
        NuVecAdd(&bolt->dogfight_hit_position, start, movement);
        NewRayCastGetImpactNormal(&bolt->hit_normal);
        hit = 1;
    } else {
        bolt->hit_platform = -1;
        bolt->impact_surface = -1;
        hit = 0;
    }
    if (platform != -1) {
        PlatOnOff(platform, 1);
    }
    bolt->ray_end = end;
    IgnoreWallSplines = 0;
    return hit;
}

static void Bolt_GeneratePointsPrivate(BOLT *bolt, NUVEC *points) {
    points[1] = bolt->position;
    if (!(bolt->flags & 0x200)) {
        NUVEC offset = {0, 0, bolt->collision_radius + bolt->collision_radius};
        NuVecMtxRotate(&offset, &offset, &bolt->orientation);
        NuVecSub(&points[0], &bolt->position, &offset);
        NuVecAdd(&points[2], &bolt->position, &offset);
    }
}

static void Bolt_OrientationPrivate(BOLT *bolt) {
    u16 x;
    u16 y;
    FindAnglesXY(&bolt->direction, &x, &y);
    NuMtxSetRotationX(&bolt->effect_orientation, x + 0x4000);
    NuMtxRotateY(&bolt->effect_orientation, y);
    NuMtxSetRotationX(&bolt->orientation, x);
    NuMtxRotateY(&bolt->orientation, y);
}

// temporary same-TU callers so the statics take their register conventions
static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);
static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed);

void BoltsDummy(BOLT *b, NUVEC *p, NUVEC *q) {
    Bolt_RayCastPrivate(b, p, q);
    Bolt_RayCastPrivate(b, q, p);
    Bolt_GeneratePointsPrivate(b, p);
    Bolt_GeneratePointsPrivate(b, q);
    Bolt_OrientationPrivate(b);
    Bolt_OrientationPrivate(b + 1);
    Bolt_HitBlowupPrivate(b, 0, 0, 0, 0.0f, 0);
    Bolt_HitBlowupPrivate(b, p, q, q, 1.0f, 0);
    Bolt_HitPlatformPrivate(b, 0);
    Bolt_HitPlatformPrivate(b + 1, 0);
}

void Bolt_Reflect(nuvec_s *normal, nuvec_s *dir, nuvec_s *out) {
    f32 d = 2.0f * (normal->x * dir->x + normal->y * dir->y + normal->z * dir->z);
    out->x = dir->x - normal->x * d;
    out->y = dir->y - d * normal->y;
    out->z = dir->z - normal->z * d;
}

void Bolt_PlayHitSfx(BOLT *bolt) {
    i16 sfx = bolt->type->sfx_hit;
    if (sfx == (i16)0xfffe) {
        return;
    }
    if (sfx != (i16)0xffff) {
        GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
        return;
    }
    GameAudio_PlaySfx(0x3d, &bolt->position, 0, 0);
}

struct BoltSlotFind {
    u8 pad00[0x4 - 0x0];
    void *owner;
    u8 pad08[0x88 - 0x8];
    nuvec_s pos;
    u8 pad94[0x14c - 0x94];
    u8 active;
    u8 type;
    u8 pad_150[0x38];
};

extern i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center, f32 radius_squared, f32 *distance_squared);
i32 LineIntersectCircle(nuvec_s *origin, nuvec_s *direction, nuvec_s *center, f32 radius_squared);

BOLT *FindIncomingBolt(BoltObj_s *object, i32 check_owner, i32 mark_hit) {
    f32 radius;
    f32 nearest;
    BOLT *result;
    BOLT *bolt;
    f32 half_speed;
    f32 limit;
    f32 distance;
    i32 index;
    radius = object->bounds_half_height > object->bounds_radius ? object->bounds_half_height : object->bounds_radius;
    result = NULL;
    radius = radius * radius;
    nearest = 100000000.0f;
    bolt = Bolt;
    for (index = 0; index < 32; ++index, ++bolt) {
        if (bolt->active == 0) {
            continue;
        }
        if (check_owner != 0 && bolt->owner != NULL && (bolt->owner->flags_1fc & 1) != 0 && (bolt->owner->flags_1fc & 0x2000) != 0 &&
            bolt->owner->dead == 0 && bolt->owner->player_index != 0xff) {
            continue;
        }
        half_speed = (f32)((f64)bolt->speed * 0.5);
        distance = NuVecDistSqr(&bolt->position, &object->collision_position, NULL);
        limit = half_speed * half_speed;
        if (distance < limit && LineIntersectSphere(&bolt->position, &bolt->direction, &object->collision_position, radius, NULL) &&
            distance < nearest) {
            nearest = distance;
            result = bolt;
        }
    }
    if (result != NULL && mark_hit != 0) {
        radius = (f32)((f64)object->bounds_radius * 0.75);
        radius = radius * radius;
        if (LineIntersectCircle(&result->position, &result->direction, &object->collision_position, radius)) {
            object->flags_130c |= 0x8000;
        }
    }
    return result;
}

void Bolt_End(BOLT *bolt, i32 run_callback);

// Adds a bolt type to the first free world slot (inlined on the Mac); type in
// eax, the world on the stack.
static void Unk00860500(BoltTypeKw_s *type, BTWorld_s *world) {
    if (type == 0) {
        return;
    }
    for (i32 i = 0; i < 8; i++) {
        if (NuStrLen(world->bolt_types[i].name) == 0) {
            world->bolt_types[i] = *type;
            return;
        }
    }
}

i32 NuFParGetWord(NUFPAR *parser);

// from lij1 legoapi/bolts.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
typedef struct nuvec_sLij1 NUVECLij1;
struct bolt_sLij1;
struct gameobject_s;

typedef struct gameobject_s {
    u8 pad00[0x15b0];
} GAMEOBJECT;

struct BOLTSYS_s;
struct WORLDINFO_s;

typedef struct bolt_sLij1 {
    // size 0x140
    struct BOLTTYPE_s *type;
    u8 pad04[0x105];
    u8 index; // 0x109
    u8 pad10a[0x36];
} BOLTLij1;

typedef struct BOLTTYPE_s {
    // size 0xa8
    char name[16];
    u8 pad10[0xb8];
} BOLTTYPE;

typedef struct WORLDINFO_s {
    // size 0x5330
    char name[0x80];
    u8 pad80[0x23f0];
    BOLTTYPE bolt_types[8]; // 0x2470
    u8 pad29b0[0x1f8];
} WORLDINFO;

struct BOLTTYPE_s;

typedef struct BOLTSYS_s {
    // size 0x20
    struct BOLTTYPE_s *types;
    u8 pad04[0x4];
    i32 count; // 0x8
    u8 pad0c[0x18];
} BOLTSYS;

extern struct BoltSysIndy *g_unk00ecb160;
int BoltType_FindIDByName(char *, struct BTWorld_s *);
typedef i32 (*BoltType_FindIDByName_fn)(const char *name, WORLDINFO *world);
typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_sLij1 *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVECLij1 *points, i32 mode, f32 radius,
                                 NUVECLij1 *minimum, NUVECLij1 *maximum, struct bolt_sLij1 *bolt, i32 hit_type, u8 *hit_flags);

i32 NuStrLen(const char *text);
i32 NuStrICmp(const char *a, const char *b);

extern "C" void BoltTypeStoreConfigPrivate(BOLTTYPE *type, WORLDINFO *world) {
    i32 index;
    if (type == NULL) {
        return;
    }
    for (index = 0; index < 32; ++index) {
        if (NuStrLen(world->bolt_types[index].name) == 0) {
            memcpy(&world->bolt_types[index], type, sizeof(*type));
            return;
        }
    }
}

// from lb1 gameapi/bolts_unk.cpp
struct GameObject_s;

struct nuvec_sLb1;
struct numtx_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct bolt_sLb1 {
    u8 pad00[0x4];
    struct GameObject_s *owner; // 0x4
    u8 pad08[0x38];
    // size 0x138
    struct BoltTypeKw_sLb1 *type;
    u8 pad44[0x54];
    NUVECLb1 velocity;  // 0x98
    NUVECLb1 direction; // 0xa4
    u8 padb0[0x18];
    NUVECLb1 position;          // 0xc8
    NUVECLb1 previous_position; // 0xd4
    u8 pade0[0x28];
    f32 time;  // 0x108
    f32 speed; // 0x10c
    u8 pad110[0x4];
    f32 radius;           // 0x114
    f32 collision_radius; // 0x118
    u8 pad11c[0x4];
    f32 ray_radius; // 0x120
    u8 pad124[0x14];
    u64 flags;     // 0x138
    u32 hit_flags; // 0x140
    u8 pad144[0x8];
    u8 active;  // 0x14c
    u8 type_id; // 0x14d
    u8 pad14e[0x2];
    u8 index;          // 0x150
    i8 impact_surface; // 0x151
    u8 pad152[0x2];
} BOLTLb1;

i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *str);
typedef struct nuvec_sLb1 NUVECLb1;

struct BoltTypeKw_sLb1 {
    char name[16]; // 0x0
    f32 speed;     // 0x10
    u8 pad14[0x8];
    f32 radius; // 0x1c
    u8 pad20[0x10];
    i16 debris_moving[2]; // 0x30
    u8 pad34[0x6];
    u8 damage;       // 0x3a
    i8 reflect_type; // 0x3b
    u8 pad3c[0x4];
    void (*fn[5])(struct bolt_sLb1 *); // 0x40
    u8 pad54[0x4];
    u64 flags; // 0x58
    u8 pad60[0x68];
};

struct BTWorld_sLb1 {
    u8 pad00[0x138];
    i32 i138; // 0x138
    u8 pad13c[0x2334];
    BoltTypeKw_sLb1 bolt_types[32]; // 0x2470
};

static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
struct BoltTypeKw_sLb1;

struct GizForceBoltSysLb1 {
    BoltTypeKw_sLb1 *types; // 0x0
    u8 pad04[0x4];
    i32 count;                                                            // 0x8
    void (*stop_targeting)(GameObject_s *, NUVECLb1 *, i32);              // 0xc
    void (*debris)(struct bolt_sLb1 *, NUVECLb1 *, i32, NUVECLb1 *, i32); // 0x10
    u8 pad14[0x8];
    i32 (*hit_part)(struct bolt_sLb1 *, void *); // 0x1c
    u8 pad20[0x4];
};

extern struct BoltSysIndy *g_unk00ecb160;
BoltTypeKw_sLb1 *BoltType_FindByName(char *name, BTWorld_sLb1 *world);

BoltTypeKw_sLb1 *BoltType_FindByName(char *name, BTWorld_sLb1 *world) {
    if (NuStrLen(name) != 0) {
        if (world != 0) {
            for (i32 i = 31; i >= 0; i--) {
                if (NuStrICmp(name, world->bolt_types[i].name) == 0) {
                    return &world->bolt_types[i];
                }
            }
        }
        for (i32 i = (*(GizForceBoltSysLb1 **)&g_unk00ecb160)->count + 31; i >= 0; i--) {
            if ((*(GizForceBoltSysLb1 **)&g_unk00ecb160)->types == 0) {
                return 0;
            }
            if (NuStrICmp(name, (*(GizForceBoltSysLb1 **)&g_unk00ecb160)->types[i].name) == 0) {
                return &(*(GizForceBoltSysLb1 **)&g_unk00ecb160)->types[i];
            }
        }
    }
    return 0;
}

i32 BoltType_FindIDByName(char *name_, struct BTWorld_s *world_) {
    const char *name = (const char *)name_;
    WORLDINFO *world = (WORLDINFO *)world_;
    i32 index;
    if (NuStrLen(name) != 0) {
        if (world != NULL) {
            for (index = 31; index >= 0; --index) {
                if (NuStrICmp(name, world->bolt_types[index].name) == 0) {
                    return (*(BOLTSYS **)&g_unk00ecb160)->count + index;
                }
            }
        }
        for (index = (*(BOLTSYS **)&g_unk00ecb160)->count + 31; index >= 0; --index) {
            if (NuStrICmp(name, (*(BOLTSYS **)&g_unk00ecb160)->types[index].name) == 0) {
                return index;
            }
        }
    }
    return -1;
}

// from lb1 gameapi/bolts_unk.cpp
struct Unk5e9370InnerLb1 {
    u8 pad00[0x6c];
    u8 kind; // 0x6c
    u8 pad6d[0x1e0];
};

struct Unk5e9370ObjLb1 {
    u8 pad00[0x4];
    Unk5e9370InnerLb1 *inner; // 0x4
};

struct numtx_s;

int qrand(void);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct BTVec_sLb1_860720 {
    i32 x, y, z;
};

struct BTObject_sLb1_860720 {
    u8 pad00[0x1ff0];
    BTVec_sLb1_860720 collision_position; // 0x1ff0
    u8 pad1ffc[0x20];
    f32 collision_height; // 0x201c
};

i32 qrand();

f32 FUN_00860720(struct GameObject_s *object_) {
    BTObject_sLb1_860720 *object = (BTObject_sLb1_860720 *)object_;
    f32 height = object->collision_height;
    f64 random = qrand();
    return (f32)(random * ((height * 2.0f) / 65535.0) - height);
}

i32 FUN_00860760(struct Unk5e9370Obj *o_) {
    Unk5e9370ObjLb1 *o = (Unk5e9370ObjLb1 *)o_;
    Unk5e9370InnerLb1 *p = o->inner;
    if (p) {
        u8 k = p->kind;
        if (k == 0) {
            return 4;
        }
        if (k == 1) {
            return 5;
        }
    }
    return 3;
}

void BT_name(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) <= 15) {
        NuStrCpy(BT_bolttype->name, parser->word_buf);
    }
}

struct Unk5e9370Inner {
    char pad0[0x24c];
    u8 kind;
};

struct Unk5e9370Obj {
    u32 f0;
    Unk5e9370Inner *inner;
};

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

struct Unk5e95a0Data {
    u8 pad0[0x2a];
    i16 effects[3];
    u8 pad30[0x38 - 0x30];
    u16 part;
};

struct Unk5e95a0 {
    Unk5e95a0Data *data;
    u8 pad4[0x88 - 4];
    nuvec_s partpos;
    u8 pad94[0xf0 - 0x94];
    u64 flags;
};

void FUN_005e95a0(Unk5e95a0 *obj, nuvec_s *positions, i32 mode);

void BT_speed(NUFPAR *parser) {
    BT_bolttype->speed = NuFParGetFloat(parser);
}

void BT_duration(NUFPAR *parser) {
    BT_bolttype->duration = NuFParGetFloat(parser);
}

void BT_radius(NUFPAR *parser) {
    BT_bolttype->radius = NuFParGetFloat(parser);
}

void BT_scale(NUFPAR *parser) {
    BT_bolttype->scale = NuFParGetFloat(parser);
}

void BT_scaletime(NUFPAR *parser);

void BT_gravity(NUFPAR *parser) {
    BT_bolttype->gravity = NuFParGetFloat(parser);
}

void BT_rand_angle(NUFPAR *parser) {
    BT_bolttype->rand_angle = (i32)(NuFParGetFloat(parser) * 182.04445f);
}

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
i32 PARTLookupType(char *name);
i32 LookupDebrisEffect(char *name);
extern nugscn_s *things_scene;
extern nugscn_s *area_scene;
extern nugscn_s *vehicle_scene;

BoltTypeKw_s GlobalBoltType_Default = {"null", 4.0f, 2.0f, 0.0f, 0.125f, 1.0f, 0.1f, -1,    {-1, -1, -1}, {-1, -1}, {0},  -1,  1,
                                       -1,     0,    {0},  {0},  0LL,    -1,   -1,   6.25f, 100.0f,       10922,    8192, 5461};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
static void Unk00860500(BoltTypeKw_s *type, BTWorld_s *world);

void BT_sceneconfig(NUFPAR *parser);

extern i16 g_unk0105d1a0;

void BT_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        if (BT_scene != 0 && NuSpecialFind(BT_scene, &BT_bolttype->obj, parser->word_buf, 1) != 0) {
            BT_bolttype->ref_obj = BT_bolttype->obj;
        } else {
            g_unk0105d1a0 = 1;
        }
    }
}

void BT_ref_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        if (BT_scene == 0 || NuSpecialFind(BT_scene, &BT_bolttype->ref_obj, parser->word_buf, 1) == 0) {
            g_unk0105d1a0 = 1;
        }
    }
}

void BT_glow_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        if (BT_scene != 0 && NuSpecialFind(BT_scene, &BT_bolttype->glow_obj, parser->word_buf, 1) != 0) {
            BT_bolttype->ref_glow_obj = BT_bolttype->glow_obj;
        } else {
            g_unk0105d1a0 = 1;
        }
    }
}

void BT_ref_glow_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        if (BT_scene == 0 || NuSpecialFind(BT_scene, &BT_bolttype->ref_glow_obj, parser->word_buf, 1) == 0) {
            g_unk0105d1a0 = 1;
        }
    }
}

void BT_shadow_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        if (BT_scene == 0 || NuSpecialFind(BT_scene, &BT_bolttype->shadow_obj, parser->word_buf, 1) == 0) {
            g_unk0105d1a0 = 1;
        }
    }
}

void BT_debris_shoot(NUFPAR *parser) {
    if (g_unk0105d1a4 != 0 && NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        BT_bolttype->debris_shoot = LookupDebrisEffect(parser->word_buf);
    }
}

void BT_debris_hit(NUFPAR *parser) {
    i32 i;
    if (g_unk0105d1a4 != 0 && NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        for (i = 0; i < 3; i++) {
            if (BT_bolttype->debris_hit[i] == -1) {
                break;
            }
        }
        if (i < 3) {
            BT_bolttype->debris_hit[i] = LookupDebrisEffect(parser->word_buf);
        }
    }
}

void BT_debris_moving(NUFPAR *parser) {
    if (g_unk0105d1a4 != 0 && BT_gdeb_moving_count < 2 && NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        BT_bolttype->debris_moving[BT_gdeb_moving_count] = LookupDebrisEffect(parser->word_buf);
        i32 count = (i32)NuFParGetFloat(parser);
        BT_bolttype->debris_moving_count[BT_gdeb_moving_count] = abs(count);
        BT_gdeb_moving_count++;
    }
}

void BT_part_hit(NUFPAR *parser) {
    if (BT_worldinfo != 0 && NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        BT_bolttype->part_hit = PARTLookupType(parser->word_buf);
    }
}

void BT_sfx_shoot(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "none") != 0) {
        BT_bolttype->sfx_shoot = g_unk01096610->GetSfxId(parser->word_buf);
    }
}

void BT_sfx_hit(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "none") != 0) {
            BT_bolttype->sfx_hit = g_unk01096610->GetSfxId(parser->word_buf);
        } else {
            BT_bolttype->sfx_hit = -2;
        }
    }
}

void BT_TargetDist_Near(NUFPAR *parser) {
    f64 d = NuFParGetFloat(parser);
    BT_bolttype->target_dist_near = d * d;
}

void BT_TargetDist_Mid(NUFPAR *parser) {
    f64 d = NuFParGetFloat(parser);
    BT_bolttype->target_dist_mid = d * d;
}

void BT_TargetDeg_Near(NUFPAR *parser) {
    BT_bolttype->target_deg_near = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

void BT_TargetDeg_Mid(NUFPAR *parser) {
    BT_bolttype->target_deg_mid = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

void BT_TargetDeg_Far(NUFPAR *parser) {
    BT_bolttype->target_deg_far = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

// The bolt system's view used by the BoltType lookups.
// One BoltTypeFixUp_* entry: callbacks patched into a named bolt type.
struct BTFixUp_s {
    char *name;                     // 0x00
    i32 *id;                        // 0x04, receives the type id
    void (*fn[5])(struct bolt_s *); // 0x08, copied to the type at 0x40
};

struct GizForceBoltSys {
    BoltTypeKw_s *types;                                         // 0x0
    BTFixUp_s *fixups;                                           // 0x4
    i32 count;                                                   // 0x8
    void (*stop_targeting)(struct BoltObj_s *, NUVEC *, i32);    // 0xc
    void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x10
    void (*shoot_origin)(struct BoltObj_s *, NUVEC *);           // 0x14
    i32 (*shoot_direction)(struct BoltObj_s *, NUVEC *,
                           struct BoltTypeKw_s *);  // 0x18
    i32 (*hit_part)(struct bolt_s *, void *);       // 0x1c
    i32 (*alternate_fire)(struct BoltObj_s *, i32); // 0x20
};

// Raw view of the per-character runtime data (0x240 bytes).
struct BTCharData_s {
    u8 pad000[0x1c4];
    i16 bolt_type;        // 0x1c4, resolved id
    i16 bolt_type_config; // 0x1c6
    u8 pad1c8[0x240 - 0x1c8];
};

extern i32 CHARCOUNT;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;

extern GizForceBoltSys *BoltSys;

struct BTVec_s {
    i32 x, y, z;
};

// Raw view of GameObject_s for the default shoot origin.
struct BTObject_s {
    u8 pad00[0x5a];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    BTVec_s collision_position; // 0x80
    u8 pad8c[0xb0 - 0x8c];
    f32 collision_height; // 0xb0
};

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
BoltTypeKw_s *BoltType_FindByName(char *name, BTWorld_s *world);
i32 BoltType_FindIDByName(char *name, BTWorld_s *world);

struct BOLTTYPE_s;

NUFPAR *NuFParOpen(i32 file_handle);
i32 NuFileOpen(char *path, i32 mode);
void NuFileClose(i32 file);
void NuFParClose(NUFPAR *parser);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
struct APIDEBRISSYS_s;
extern APIDEBRISSYS_s *perm_debrissys;

extern "C" void EdFileSwapEndianess16(void *data);

// NuMemCpy is known not to throw here: the original keeps the write offset in
// registers across the copies.
void NuMemCpy(void *destination, const void *source, u32 count) throw();
extern "C" void EdFileSwapEndianess32(void *data);

struct Unk_005e99d0_s {
    Unk_005e99d0_s *Get();
};

struct Unk_005e9af0_s {
    Unk_005e9af0_s *Get();
};

// One pooled network message buffer; `references` is the use count that
// NETMESSAGE's constructor claims and destructor drops.
struct NETMESSAGE_DATA {
    u8 bytes[0x4b0];
    u32 references; // 0x4b0

    u8 *GetBytes() {
        return bytes;
    }

    NETMESSAGE_DATA *AcquireFirstReference() {
        references = 1;
        return this;
    }

    void DropReference() {
        if (references > 1) {
            references = references - 1;
        } else {
            references = 0;
        }
    }
};

struct NETMESSAGE_POOL {
    NETMESSAGE_DATA items[4];

    NETMESSAGE_DATA *Allocate() {
        for (NETMESSAGE_DATA *p = items; p != items + 4; p++) {
            if (!(p->references > 0u)) {
                return p->AcquireFirstReference();
            }
        }
        return 0;
    }
};
// Defined in batman/unk_004db8b0.cpp.
extern struct MessageDataPool g_unk009cb360;

struct NETMESSAGE {
    NETMESSAGE_DATA *data; // 0x0
    u32 read;              // 0x4
    u32 write;             // 0x8

    NETMESSAGE(u32 offset) {
        data = ((NETMESSAGE_POOL *)&g_unk009cb360)->Allocate();
        read = offset;
        write = offset;
    }

    ~NETMESSAGE() {
        if (data != 0) {
            data->DropReference();
        }
    }

    void Write16(const u16 &value) {
        if (data != 0) {
            NuMemCpy(data->GetBytes() + write, &value, 2);
            EdFileSwapEndianess16(data->GetBytes() + write);
            write += 2;
        }
    }

    void Write32(const i32 &value) {
        if (data != 0) {
            NuMemCpy(data->GetBytes() + write, &value, 4);
            EdFileSwapEndianess32(data->GetBytes() + write);
            write += 4;
        }
    }

    void Read16(u16 &value) {
        if (data != 0) {
            NuMemCpy(&value, data->GetBytes() + read, 2);
            EdFileSwapEndianess16(&value);
            read += 2;
        }
    }

    void Read32(i32 &value) {
        if (data != 0) {
            NuMemCpy(&value, data->GetBytes() + read, 4);
            EdFileSwapEndianess32(&value);
            read += 4;
        }
    }

    void ReadS16(i16 &value) {
        if (data != 0) {
            NuMemCpy(&value, data->GetBytes() + read, 2);
            EdFileSwapEndianess16(&value);
            read += 2;
        }
    }

    void Write(const void *src, i32 size, i32 count) {
        if (data == 0) {
            return;
        }
        i32 total = size * count;
        NuMemCpy(data->GetBytes() + write, src, total);
        if (size > 1) {
            u8 *p = data->GetBytes() + write;
            for (i32 i = 0; i < count; i++) {
                switch (size) {
                    case 2:
                        EdFileSwapEndianess16(p);
                        break;
                    case 4:
                        EdFileSwapEndianess32(p);
                        break;
                }
                p += size;
            }
        }
        write += total;
    }

    void Read(void *dst, i32 size, i32 count) {
        if (data == 0) {
            return;
        }
        i32 total = size * count;
        NuMemCpy(dst, data->GetBytes() + read, total);
        if (size > 1) {
            u8 *p = (u8 *)dst;
            for (i32 i = 0; i < count; i++) {
                switch (size) {
                    case 2:
                        EdFileSwapEndianess16(p);
                        break;
                    case 4:
                        EdFileSwapEndianess32(p);
                        break;
                }
                p += size;
            }
        }
        read += total;
    }
};

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_bolts_unk(f32 *v, f32 a, i32 i) {
    v[3] = NuFdiv(a, v[4]);
    v[1] = NuCosApprox(i);
    NuVec4Copy(v + 4, v);
    NuVec4Set(v, a, a, a, a);
}

struct BoltPart_s {
    u8 pad0[0x30];
    NUVEC position; // 0x30
    u8 pad3c[0x80 - 0x3c];
    NUVEC velocity;      // 0x80
    NUVEC collision_min; // 0x8c
    NUVEC collision_max; // 0x98
    u8 padA4[0xe4 - 0xa4];
    f32 collision_radius; // 0xe4
    u8 pade8[0x10c - 0xe8];
    u32 flags; // 0x10c
    u8 pad110[0x148 - 0x110];
    u8 active; // 0x148
    u8 pad149[0x250 - 0x149];
};

struct PART_s;
extern PART_s *Part;
extern i32 MAXPARTS;

struct nupad_s;

struct BoltPad_s {
    nupad_s *pad; // 0x00
};

struct BoltPlayerRef_s {
    u8 pad0[0x112c];
    BoltPad_s *pad112c; // 0x112c
};
struct PART_s;
void KillPart(PART_s *part, i32 reason);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float scale_a, nuvec_s *position_b, float radius_b, float scale_b);

struct BoltTerSurface_s {
    u32 pad0;
    u32 flags; // 0x4
    u32 pad8[5];
};
struct TERRSURFACE_s;
extern TERRSURFACE_s SurfaceTypes[32];
extern i32 i_temp_xrot;
extern u16 temp_yrot;
i32 qrand();
BOLT *Bolt_Add(BoltObj_s *owner, NUVEC *position, NUMTX *matrix, i32 type_id, u32 hit_flags);

void Bolt_AddDeflectedBolt(BOLT *bolt, NUVEC *incoming, NUVEC *normal, u8 *processed);

void BT_damage(NUFPAR *parser) {
    BT_bolttype->damage = NuFParGetInt(parser);
}

void BT_nodeflect(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x100ULL;
}

void BT_converge(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x400ULL;
}

void BT_canonlyhitplayers(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x80ULL;
}

void BT_no_terrain(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 4ULL;
}

void BT_no_collide(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x10000ULL;
}

void BT_trooper_bolt(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x80000ULL;
}

void BT_single_debris(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x20000000ULL;
}

void BT_bolt_water(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x200000000ULL;
}

void BT_torpedo(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x400000000ULL;
}

void BT_typea(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x4000000000ULL;
}

void BT_typeb(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x8000000000ULL;
}

void BT_typec(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x10000000000ULL;
}

void BT_typed(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x20000000000ULL;
}

void BT_NoOffscreenCull(NUFPAR *parser) {
    BoltTypeKw_s *bolt_type = BT_bolttype;
    bolt_type->flags |= 0x20ULL;
}

void BT_flags(NUFPAR *parser) {
    while (NuFParGetWord(parser) != 0) {
        for (BoltFlagName_s *f = g_unk00ecadf0; f->name != 0; f++) {
            if (NuStrICmp(parser->word_buf, f->name) == 0) {
                BoltTypeKw_s *bolt_type = BT_bolttype;
                bolt_type->flags |= f->flag;
                break;
            }
        }
    }
}

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);

BoltTypeKw_s *BoltType_FindByName(char *name, BTWorld_s *world);

i32 BoltType_FindIDByName(char *name, BTWorld_s *world);

void Bolt_GetShootOrigin_Default(BTObject_s *object, BTVec_s *position);

u16 Bolt_GetShootDirection_Default(BTObject_s *object, nuvec_s *direction, BOLTTYPE_s *type);

void FUN_005e95a0(Unk5e95a0 *obj, nuvec_s *positions, i32 mode);

void BoltSys_FixUpBoltTypes(BTWorld_s *world);

void BoltSys_Init(char *path, GizForceBoltSys *system, void *buf, void *buf_end);

Unk_005e99d0_s *Unk_005e99d0_s::Get() {
    return this;
}

Unk_005e9af0_s *Unk_005e9af0_s::Get() {
    return this;
}

struct BoltBlowup_s {
    u8 pad0[0xa4];
    u32 flags; // 0xa4
    i16 f0a8;  // 0xa8
};

struct BoltOwner_s {
    u8 pad0[0x112c];
    BoltPad_s *pad112c; // 0x112c
    u8 pad1130[0x1158 - 0x1130];
    i32 f1158; // 0x1158
};

extern WORLDINFO_s *WORLD;
extern i32 g_unk00ac7390;
i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, bolt_s *bolt_, unsigned char *hit);
struct GIZMOBLOWUP_s;
GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
struct GIZMOBLOWUP_s;
struct GameObject_s;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *obj, i32 flag);
void GameCam_HitJudder(void);

static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed) {
    BoltBlowup_s *blowup;
    BoltOwner_s *owner;
    i32 found = 0;
    BoltTypeKw_s *type;
    i32 dmg;
    u32 tflags;
    i16 sfx = bolt->type->sfx_hit;

    if (sfx != (i16)0xfffe) {
        if (sfx != (i16)0xffff) {
            GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
        } else {
            GameAudio_PlaySfx(0x3d, &bolt->position, 0, 0);
        }
    }
    if ((bolt->hit_flags & 0x800) != 0 &&
        GizmoSys_BoltHitPlat((GIZMOSYS_s *)(*(void **)((u8 *)WORLD + 0x2b0c)), ((BTWorld_s *)WORLD), (bolt_s *)bolt, processed) != 0) {
        return 1;
    }
    blowup = (BoltBlowup_s *)GizmoBlowUp_FindFromPlatID((WORLDINFO_s *)WORLD, bolt->hit_platform);
    if (blowup != 0) {
        if (g_unk00ac7390 == 0 && blowup->f0a8 != 0) {
            return 0;
        }
        tflags = blowup->flags;
        if ((tflags & 0x8000) != 0 || ((tflags & 2) != 0 && (bolt->type->flags & 0x100000000ULL) != 0)) {
            owner = (BoltOwner_s *)bolt->owner;
            if (owner != 0 && (tflags & 0x80000) != 0 && owner->f1158 == 0) {
                return 0;
            }
            if ((tflags & 2) != 0 && (bolt->type->flags & 0x100000000ULL) == 0) {
                return 0;
            }
            type = bolt->type;
            if ((type->flags & 0x200000000ULL) != 0) {
                dmg = type->damage;
                GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 0xe, dmg, 0, 1);
            } else if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 3, dmg = type->damage, 0, 1) == 0) {
                return 1;
            }
            if (bolt->owner != 0) {
                NewRumble(*(nupad_s **)((BoltOwner_s *)bolt->owner)->pad112c, 0.4f, 0);
            }
            return 1;
        }
        found = 1;
    }
    if (((bolt->impact_surface != -1 && (SurfaceTypes[bolt->impact_surface].flags & 0x1800) != 0 && (bolt->flags & 0x100000100ULL) == 0) ||
         found != 0) &&
        (bolt->flags & 0x100) == 0) {
        GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
        Bolt_AddDeflectedBolt(bolt, &bolt->direction, &bolt->hit_normal, processed);
        owner = (BoltOwner_s *)bolt->owner;
        if (owner != 0 && (((BoltObj_s *)owner)->flags_1fc & 0x80) != 0) {
            NewRumble(*(nupad_s **)owner->pad112c, 0.4f, 0);
            GameCam_HitJudder();
        }
    }
    return 0;
}

i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags) {
    NUVEC *hit_points;
    i32 count;
    if (bolt->flags & 0x200) {
        hit_points = &points[1];
        count = 1;
    } else {
        hit_points = points;
        count = 3;
    }
    if (GizmoBlowUp_Hit((GameObject_s *)bolt->owner, (nuvec_s *)hit_points, count, radius, (nuvec_s *)minimum, (nuvec_s *)maximum,
                        (bolt_s *)bolt, 1, hit_flags)) {
        BoltSys->debris(bolt, points, -1, NULL, 0);
        if (bolt->owner) {
            NewRumble(*(nupad_s **)((BoltPlayerRef_s *)bolt->owner)->pad112c, 0.6f, 0);
        }
        Bolt_End(bolt, 1);
        Bolt_PlayHitSfx(bolt);
        return 1;
    }
    return 0;
}

struct BoltLevel_s {
    u8 pad0[0xd0];
    f32 reflection_y; // 0xd0
};

struct BoltWorld_s {
    u8 pad0[0x12c];
    BoltLevel_s *level; // 0x12c
};

int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);
i32 MatrixReflectionVU0_AXISY(NUMTX *matrix, f32 plane, f32 reflect_y, NUMTX *out);
extern i32 Paused;

struct BoltCInfo_s {
    u8 pad0[8];
    u64 flags; // 0x08
};
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 VehicleArea;
extern i32 BonusArea;
extern i32 g_unk00960564;
extern i32 g_unk00960480;
extern i32 g_unk0096047c;
extern f32 Unk009612e4;
extern u16 temp_xrot;
extern BOLT *g_unk00ac744c;

struct GameObject_s;
struct BOLT_s;
struct nupad_s;

i32 Player_HasDeflectBolts(GameObject_s *object);
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt);
u64 Cheats_CheckFlags(u64 flags);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
void NewBuzz(nupad_s *pad, float duration, i32 unused);
void GameCam_HitJudder(void);
struct FlagView;
u32 ObjBlocking(GameObject_s *object);
struct Obj005dfb50;
i32 CannotKill(Obj005dfb50 *obj);
struct Unk63a200Obj;
i32 NewBlockAction(Unk63a200Obj *obj);
i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *attacker);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage, BOLT_s *bolt);
void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity, f32 speed, NUVEC *out, NUVEC *extra);
i32 qrand();
BOLT *Bolt_Add(BoltObj_s *owner, NUVEC *position, NUMTX *matrix, i32 type_id, u32 hit_flags);

// View of the struck object.
struct BoltHitChar_s {
    u8 pad0[0xac];
    f32 walk_speed; // 0xac
    u8 padb0[0x148 - 0xb0];
    u8 flags_148; // 0x148
};

struct BoltHitData_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    BoltHitChar_s *game_character; // 0x24
};

struct BoltHitModel_s {
    u8 pad0[0xc];
    void **model_data_b; // 0x0c
};

struct BoltHitObj_s {
    u8 pad0[0x50];
    BoltHitModel_s *model;    // 0x50
    BoltHitData_s *char_data; // 0x54
    u8 pad58[0x68 - 0x58];
    NUVEC velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    NUVEC collision_position; // 0x80
    u8 pad8c[0xa4 - 0x8c];
    f32 scaled_radius; // 0xa4
    u8 pada8[0x1f8 - 0xa8];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x257 - 0x200];
    u8 dead; // 0x257
    u8 pad258[0x9db - 0x258];
    i8 character_context; // 0x9db
    u8 pad9dc[0x9e6 - 0x9dc];
    u8 jump_flags; // 0x9e6
    u8 pad9e7[0x112c - 0x9e7];
    nupad_s **pad; // 0x112c
    u8 pad1130[0x1158 - 0x1130];
    void *rider; // 0x1158
    u8 pad115c[0x1160 - 0x115c];
    BoltObj_s *ignored_owner; // 0x1160
    u8 pad1164[0x11cc - 0x1164];
    f32 shield_scale; // 0x11cc
    u8 pad11d0[0x1418 - 0x11d0];
    u32 flags_1418; // 0x1418
    u8 pad141c[0x1580 - 0x141c];
    u8 flags_1580; // 0x1580
    u8 pad1581[0x15c7 - 0x1581];
    u8 current_hp; // 0x15c7
};

extern GameObject_s *Obj;

void Bolt_HitGameObjectRC(NETMESSAGE &message);

extern WORLDINFO_s *WORLD;

struct BoltCtxEntry_s {
    u32 id;
    u32 flags; // 0x4
};
struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
extern u16 temp_xrot;
extern f32 FRAMETIME;

void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity, f32 speed, NUVEC *out, NUVEC *extra);

extern nuvec_s v010;
extern "C" nuvec_s ShadNorm;
extern f32 g_unk009ca98c;
extern i32 g_unk00aca588;
extern i32 HIGHGAMEOBJECT;
struct Unk0048acaBolt;
struct TechnoFlagView;
i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, Unk0048acaBolt *bolt, nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum, f32 radius,
                     u8 *hit_flags);
u32 Techno_GetFlag25(TechnoFlagView *t);
extern "C" f32 NewRayCastGetTOFI(void);
extern "C" void NewTerrHitInfo(u8 *info);
extern "C" i32 ShadowInfo(void);
extern "C" i32 NewShadowOnPlatform(void);
extern void AddVariableShotDebrisEffectTimed5(i32 effect_index, nuvec_s *position, nuvec_s *momentum, nuvec_s *position_delta, i32 count,
                                              f32 duration, numtx_s *emitter_orientation, numtx_s *particle_orientation,
                                              u16 render_priority, i8 timed_flags);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
f32 FindReflectionNoPlatforms(nuvec_s *position);
i32 Bolt_HitGameObject(BOLT *bolt, BoltObj_s *object, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);
i32 FUN_005eb160(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

void Bolt_HitGameObjectRC(NETMESSAGE &message);

i32 Bolt_HitGameObject(BOLT *bolt, BoltObj_s *object, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

extern i32 HIGHGAMEOBJECT;

extern nuvec_s APIObjectZeroMomentumPC;

struct BoltItemType_s {
    u8 pad0[0xea];
    i16 sfx_shoot; // 0xea
};

struct PLAYERITEMTYPE_s;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 ObjHitObj_Flags(GameObject_s *object);
void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position, NUVEC *emitter_momentum, NUVEC *particle_momentum, i32 count);
extern "C" f32 NewRayCastGetTOFI(void);
struct GIZMOSYS_s;
struct Unk0048acaBolt;
i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, Unk0048acaBolt *bolt, nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum, f32 radius,
                     u8 *hit_flags);
i32 FUN_005eb160(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

i32 FUN_005eb160(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

BOLT *Bolt_Add(BoltObj_s *owner, NUVEC *position, NUMTX *matrix, i32 type_id, u32 hit_flags);

GizForceBoltSys BoltSys_Default = {&GlobalBoltType_Default,
                                   0,
                                   1,
                                   0,
                                   (void (*)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32))FUN_005e95a0,
                                   (void (*)(struct BoltObj_s *, NUVEC *))Bolt_GetShootOrigin_Default,
                                   (i32(*)(struct BoltObj_s *, NUVEC *, struct BoltTypeKw_s *))Bolt_GetShootDirection_Default};
GizForceBoltSys *BoltSys = &BoltSys_Default;

BOLT *Bolt_Alloc() {
    BOLT *bolt = NULL;
    i32 attempts = 0;
    while (Bolt[g_unk00ac9cc0].active != 0 && (Bolt[g_unk00ac9cc0].flags & 8) != 0 && attempts < 32) {
        if (++g_unk00ac9cc0 == 32) {
            g_unk00ac9cc0 = 0;
        }
        ++attempts;
    }
    if (attempts <= 32) {
        bolt = &Bolt[g_unk00ac9cc0];
        g_unk00ac9cc0 = (g_unk00ac9cc0 + 1) % 32;
    }
    return bolt;
}

BOLT *Unk_00860080() {
    BOLT *bolt = NULL;
    if (g_unk00ac9cc8 < 32) {
        bolt = &Bolt[g_unk00ac9cc8];
        if (g_unk00ac9cc8 == 31) {
            g_unk00ac9cc8 = 0;
        } else {
            g_unk00ac9cc8 = (g_unk00ac9cc8 + 1) % 32;
        }
    }
    return bolt;
}

BoltSlotFind *Bolt_Find(i32 type, nuvec_s *pos, void *owner) {
    f32 best = 1000000.0f;
    BoltSlotFind *found;
    BoltSlotFind *s;
    i32 i;
    i = 0;
    s = (BoltSlotFind *)Bolt;
    found = 0;
    for (; i < 32; i++, s++) {
        if (s->active != 0 && (type == -1 || s->type == type) && (owner == 0 || s->owner == owner)) {
            if (pos == 0) {
                return s;
            }
            f32 d = NuVecDistSqr(&s->pos, pos, 0);
            if (d < best) {
                best = d;
                found = s;
            }
        }
    }
    return found;
}

struct BoltTypeIndy { // size 0xc8
    u8 pad00[0xc8];
};

struct BoltSysIndy {
    BoltTypeIndy *types; // 0x00
    u8 pad04[4];
    i32 count; // 0x08
};

struct BoltWorldIndy {
    u8 pad0000[0x2470];
    BoltTypeIndy types[0x20]; // 0x2470
};

extern struct BoltSysIndy *g_unk00ecb160;

// A type of bullet: the game's own first, then the level's.
BoltTypeIndy *FUN_00860550(i32 type, WORLDINFO_s *world) {
    BoltSysIndy *sys = g_unk00ecb160;
    if (type >= 0 && type < sys->count) {
        return &sys->types[type];
    }
    if (world != NULL && type >= sys->count && type < sys->count + 0x20) {
        return &((BoltWorldIndy *)world)->types[type - sys->count];
    }
    return NULL;
}

extern i32 g_unk00962144;
i32 FUN_0079a1c0(GameObject_s *object);

// The type of bullet a character shoots: its item's, else its own.
i32 FUN_00860c20(GameObject_s *object) {
    if (object != NULL) {
        if (g_unk00962144 != 0) {
            i32 type = FUN_0079a1c0(object);
            if (type >= 0) {
                return type;
            }
        }
        i16 type = *(i16 *)(*(u8 **)(*(u8 **)((u8 *)object + 0x1fd0) + 0x2c) + 0x2b2);
        if (type != -1) {
            return type;
        }
    }
    return -1;
}

// from saga-pc legoapi/bolts.cpp
#include <new>
struct GAMEPAD;
struct PART;
struct numtx_sTcs;
typedef f32 (*NuVecNorm_fn_862f10)(NUVEC *out, NUVEC *input);
struct gameobject_sTcs;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_sTcs { // size 0x40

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
} NUMTXTcs;

typedef void (*FUN_006238f0_fn_862f10)(struct numtx_s *, int *);
typedef void (*FUN_006238f0_fn)(NUMTXTcs *, struct NUANGVEC *);
struct NUVEC4;
struct bolt_sTcs;
struct BOLTTYPE_sTcs;
#define TERSURFACE_BOLT_MIRROR 0x800

typedef struct terrain_surface_s {
    u8 pad00[0x4];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u32 deadly : 1;     // 0x4:0 TERSURFACE_DEADLY
            u32 reflective : 1; // 0x4:1 TERSURFACE_REFLECTIVE
        };
    }; // 0x4

    u8 pad08[0x4];
} TERRAIN_SURFACE;

typedef struct BOLTSYS_sTcs {
    u8 pad00[0x4];
    i32 count; // 0x4
    u8 pad08[0x4];
    void (*debris)(struct bolt_sTcs *, NUVEC *, i32, NUVEC *, i32); // 0xc
    u8 pad10[0xc];
    i32 (*hit_part)(struct bolt_sTcs *, struct PART *); // 0x1c
    u8 pad20[0x4];
} BOLTSYSTcs;

extern struct BoltSysIndy *g_unk00ecb160;
struct nuvec_s;
struct BOLTSYS_sTcs;
extern i32 g_unk0105d1dc;
#define BOLT_DEFLECTED 0x10000000

typedef struct bolt_sTcs {
    // size 0x138
    struct BOLTTYPE_sTcs *type;
    struct gameobject_sTcs *ownerTcs; // 0x4
    u8 pad08[0x80];
    NUVEC position; // 0x88
    u8 pad94[0xc];
    NUVEC velocity; // 0xa0
    u8 padac[0x28];
    f32 radiusTcs;        // 0xd4
    f32 collision_radius; // 0xd8
    u8 paddc[0x4];
    f32 ray_radius; // 0xe0
    u8 pade4[0xc];

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u32 : 9;                // 0x0f0:0
            u32 single_point : 1;   // 0x0f0:9 the collision points are the position alone, not a line along the bolt
            u32 : 2;                // 0x0f0:10
            u32 faces_velocity : 1; // 0x0f0:12 turned along the velocity whenever it changes
        };
    }; // 0x0f0

    u8 padf4[0x4];
    u16 hit_flags; // 0xf8
    u8 padfa[0x6];
    u8 active;  // 0x100
    u8 type_id; // 0x101
    u8 pad102;
    u8 index;          // 0x103
    i8 impact_surface; // 0x104
    u8 pad105[0x33];
} BOLTTcs;

void FUN_00862f10(struct MagicBoltIndy *, struct nuvec_s *, struct nuvec_s *, unsigned char *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x5e0];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x1a4];
} PLAYERPACKET;

typedef struct gameobject_sTcs {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    NUVEC velocity; // 0x20
    u8 pad2c[0x20];

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad50[0x6e4];
    PLAYERPACKET player; // 0x734
    u8 padebc[0x1160];
    f32 collision_radius; // 0x201c
    u8 pad2020[0xac];
    NUVEC collision_min; // 0x20cc
    NUVEC collision_max; // 0x20d8
} GAMEOBJECTTcs;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct BOLTTYPE_sTcs {
    u8 pad00[0x1c];
    f32 radiusTcs; // 0x1c
    u8 pad20[0x1d];
    i8 reflect_type; // 0x3d
    u8 pad3e[0xa];
    void (*end_callback)(struct bolt_sTcs *boltTcs); // 0x48
    u8 pad4c[0x10];
    u32 flags_60; // 0x5c
    u8 pad60[0x40];
} BOLTTYPETcs;

typedef i32 (*qrand_fn_862f10)(void);

extern struct nuvec_s g_unk010598c0;
void FindAnglesXY(NUVEC *, u16 *, u16 *);
extern struct TERRSURFACE_s TerSurface[];
typedef struct bolt_s *(*Bolt_Add_fn_862f10)(struct BoltObj_s *, struct nuvec_s *, struct numtx_s *, int, unsigned int);
typedef struct bolt_sTcs *(*Bolt_Add_fn)(struct gameobject_sTcs *, NUVEC *, struct numtx_sTcs *, i32, i32);
extern "C" GAMEOBJECTTcs *player;
extern u16 temp_yrot;

static void BoltsMtxSetRotationXY(NUMTXTcs *matrix, NUANG x, NUANG y) {
    NUANGVEC angles;
    angles.x = x;
    angles.y = y;
    ((FUN_006238f0_fn)((FUN_006238f0_fn_862f10)FUN_006238f0))(matrix, &angles);
}

void FUN_00862f10(struct MagicBoltIndy *boltTcs_, struct nuvec_s *incoming_, struct nuvec_s *normal_, u8 *processed) {
    BOLTTcs *boltTcs = (BOLTTcs *)boltTcs_;
    NUVEC *incoming = (NUVEC *)incoming_;
    NUVEC *normal = (NUVEC *)normal_;
    BOLTTYPETcs *type = boltTcs->type;
    NUVEC reflected;
    NUVEC position;
    NUMTXTcs matrix;
    i32 type_id;
    f64 offset;
    if (type->flags_60 & 0x100000) {
        return;
    }
    f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y + normal->z * incoming->z) * 2.0f;
    reflected.x = incoming->x - normal->x * twice_dot;
    reflected.y = incoming->y - normal->y * twice_dot;
    reflected.z = incoming->z - normal->z * twice_dot;
    ((NuVecNorm_fn_862f10)NuVecNorm)(&reflected, &reflected);
    FindAnglesXY(&reflected, NULL, NULL);
    if (boltTcs->impact_surface < 0 || boltTcs->impact_surface >= 32 ||
        !(((TERRAIN_SURFACE *)&TerSurface)[boltTcs->impact_surface].flags & TERSURFACE_BOLT_MIRROR)) {
        (*(i32 *)&g_unk010598c0) += (i32)((f64)((qrand_fn_862f10)qrand)() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0);
        temp_yrot = (u16)(temp_yrot + (i32)((f64)((qrand_fn_862f10)qrand)() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0));
    }
    BoltsMtxSetRotationXY(&matrix, (*(i32 *)&g_unk010598c0), temp_yrot);
    if (type->reflect_type < 0 || type->reflect_type >= (*(BOLTSYSTcs **)&g_unk00ecb160)->count) {
        type_id = boltTcs->type_id;
    } else {
        type_id = type->reflect_type;
    }
    offset = (f64)1.01f * boltTcs->ray_radius;
    position = boltTcs->position;
    position.x = (f32)(position.x + reflected.x * offset);
    position.y = (f32)(position.y + reflected.y * offset);
    position.z = (f32)(position.z + reflected.z * offset);
    g_unk0105d1dc = 1;
    BOLTTcs *created = ((Bolt_Add_fn)((Bolt_Add_fn_862f10)Bolt_Add))(NULL, &position, &matrix, type_id, boltTcs->hit_flags);
    if (created) {
        created->flags |= BOLT_DEFLECTED;
        if (processed) {
            processed[created->index] = 1;
        }
    }
}

void BT_scaletime(NUFPAR *parser) {
    BT_bolttype->scaletime = NuFabs(NuFParGetFloat(parser));
}

void BT_sceneconfig(NUFPAR *parser) {
    nugscn_s *scene;
    BT_scene = things_scene;
    if (NuFParGetWord(parser) == 0) {
        return;
    }
    if (NuStrICmp(parser->word_buf, "level") == 0) {
        if (BT_worldinfo == 0) {
            return;
        }
        scene = BT_worldinfo->current_gscn;
    } else if (NuStrICmp(parser->word_buf, "area") == 0) {
        scene = area_scene;
    } else if (NuStrICmp(parser->word_buf, "vehicle") == 0) {
        scene = vehicle_scene;
    } else {
        return;
    }
    if (scene != 0) {
        BT_scene = scene;
    }
}
