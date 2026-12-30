// from lb1 batman/players_unk.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "framecounters_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
// KillParts view of the object tree (offsets from the disassembly).
#include "../gameapi/fadesys_unk.h"

#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/numath/numtx.h"
#include <stdlib.h>
extern i32 g_unk0093ae68;
extern f32 g_unk0093af4c;
extern f32 g_unk0093af50[3];
extern f32 FRAMETIME;
struct GameObject_s;

// from saga-pc legogame/game_obj.cpp
void SetKillPartMom(NUVEC *momentum) {
    momentum->x = 0.0f;
    momentum->y = 1.0f;
    momentum->z = 0.0f;
    NuVecRotateZ(momentum, momentum, qrand());
    NuVecRotateX(momentum, momentum, qrand());
}

struct APIDEBRISSYS_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

static void FUN_0043d8c0(void *part) {
    nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x78, position);
}

static void FUN_0043d8f0(void *part) {
    nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x78, position);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x79, position);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x7a, position);
}

// from saga-pc legogame/game_obj.cpp (TiePart_KillExplode)
static void FUN_0043d950(void *part) {
    nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x71, position);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x72, position);
}

static void FUN_0043d9a0(void *part) {
    nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x78, position);
}

void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);

struct Unk43eab0Obj {
    u8 pad00[0x17bc - 0x0];
    void *f1160;
};

struct Unk43d9d0Fx {
    char pad0[0x960];
    i32 f960;
};

struct Unk43d9d0P8 {
    char pad0[8];
    Unk43d9d0Fx *p8;
};

struct Unk43d9d0World {
    char pad0[0x138];
    Unk43d9d0P8 *p138;
};

struct Unk43d9d0Obj {
    f32 mtx[12];
    f32 px, py, pz;
    u8 pad3c[0x80 - 0x3c];
    f32 dx, dy, dz;
    u8 pad8c[0x154 - 0x8c];
    u16 f140;
};

extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

extern i32 g_unk01060534;

static void FUN_0048df30(Unk43d9d0Obj *o, f32 f) {
    f32 t[3];
    t[0] = o->dx * f + o->px;
    t[1] = o->dy * f + o->py;
    t[2] = o->dz * f + o->pz;
    NuMtxRotateZ((numtx_s *)o, o->f140);
    o->px = t[0];
    o->py = t[1];
    o->pz = t[2];
    AddVariableShotDebrisEffectTimed1(g_unk01060534, (nuvec_s *)t, 10, FRAMETIME, 0, 0, 0);
}

void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation);

static void FUN_0048dfe0(Unk43d9d0Obj *o, f32 f) {
    f32 v[3];
    *(i32 *)((char *)o + 0x148) = g_unk0093ae68;
    o->f140 = (u16)((f32)g_unk0093ae68 * FRAMETIME);
    NuMtxPreTranslate((numtx_s *)o, (nuvec_s *)g_unk0093af50);
    FUN_0048df30(o, f);
    v[0] = o->dx * g_unk0093af4c;
    v[1] = o->dy * g_unk0093af4c;
    v[2] = o->dz * g_unk0093af4c;
    AddVariableShotDebrisEffectTimed3(g_unk01060534, (nuvec_s *)&o->px, (nuvec_s *)v, 10, FRAMETIME, 0, 0);
}

// from saga-pc legogame/game_obj.cpp (TiePart_Move)
static void FUN_0048e0d0(Unk43d9d0Obj *o, f32 f) {
    *(i32 *)((char *)o + 0x148) = -32768;
    o->f140 = (u16)(i32)(-32768.0 * FRAMETIME);
    FUN_0048df30(o, f);
}

struct KnPartParams {
    numtx_s *matrix;
    u8 pad04[0x8 - 0x4];
    // 0x04
    nuvec_s *velocity;
    u8 pad0c[0x14 - 0xc];
    // 0x0c
    f32 f14;
    // 0x14
    f32 f18;
    // 0x18
    f32 gravity;
    // 0x1c
    f32 bounce;
    // 0x20
    void *special;
    u8 pad28[0x2c - 0x28];
    // 0x28
    u32 flags;
    u8 pad30[0x34 - 0x30];
    // 0x30
    void *move;
    u8 pad38[0x40 - 0x38];
    // 0x38
    void (*impact)(void *);
    u8 pad44[0x48 - 0x44];
    // 0x40
    void (*kill)(void *);
    u8 pad4c[0x54 - 0x4c];
    // 0x48
    void (*stop)(void *);
    u8 pad58[0x5c - 0x58];
    // 0x54
    void (*draw)(void *);
    u8 pad60[0x9c - 0x60];
    f32 time_step;
    u8 pada0[0xa4 - 0xa0];
    // 0xa0
    void *lighting;
    u8 pada8[0xc0 - 0xa8];
    f32 fade_time;
    u8 padc4[0xd4 - 0xc4];
    u8 bd4;
    u8 padd5[0xd8 - 0xd5];
};

struct KnGameChar {
    void *make_layer_list;
    u8 pad04[0x14 - 0x4];
    u32 special14[3];
    u8 pad20[0xbc - 0x20];
    f32 fbc;
    u8 padc0[0x13c - 0xc0];
    u32 flags13c;
    u8 pad140[0x144 - 0x140];
    u32 flags144;
    u8 pad148[0x164 - 0x148];
    i32 layer_mask_dead;
    u8 pad168[0x16c - 0x168];
    f32 run_speed;
    u8 pad170[0x229 - 0x170];
    i8 b229;
    u8 pad22a[0x22b - 0x22a];
    u8 b22b; // 0x22b
};

struct KnCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad08[(0x24 - 8) / 4];
    u8 pad_gc[0x8];
    KnGameChar *gc; // 0x24
};

struct KnRenderPart {
    u32 pad0;
    void **specials; // 0x04
    u32 pad8[3];
};

struct KnHierarchy {
    u32 pad0[0x168 / 4];
    i32 joint_count; // 0x168
    u32 pad16c[(0x194 - 0x16c) / 4];
    KnRenderPart *render_parts; // 0x194
};

struct KnModel {
    u32 pad0;
    KnHierarchy *hier; // 0x04
};

struct KnObj {
    u8 pad00[0x8 - 0x0];
    u32 packet[(0x50 - 8) / 4];
    f32 speed;
    // 0x08
    KnModel *model;
    u8 pad58[0xb8 - 0x58];
    numtx_s world;
    u8 padf8[0x530 - 0xf8];
    u32 light_data[1];
    u8 pad534[0x9db - 0x534];
    i8 b9db;
    u8 pad9dc[0x128c - 0x9dc];
    f32 rvx, rvy, rvz;
    u8 pad1298[0x140c - 0x1298];
    u32 f140c;
    u8 pad1410[0x1418 - 0x1410];
    u32 f1418;
    u8 pad141c[0x1574 - 0x141c];
    u32 f1574;
    u8 pad1578[0x1584 - 0x1578];
    u32 layers1584;
    u8 pad1588[0x1590 - 0x1588];
    u8 b1590;
    u8 pad1591[0x15b0 - 0x1591];
    i16 s15b0;
    u8 pad15b4[0x1fd0 - 0x15b4];
    // 0x50
    KnCharData *cd;
    u8 pad1fd4[0x1fd8 - 0x1fd4];
    f32 vx, vy, vz;
    u8 pad1fe4[0x1ff0 - 0x1fe4];
    nuvec_s pos80; // 0x15b0
};

struct AddPartParams;
extern i32 VehicleArea;
struct AddPartParams;
struct PART_s;
PART_s *AddPart(AddPartParams *params);

void PartStop_Flickerer(PART_s *part);

void PartImpact_Brick(PART_s *part);

i32 PartDraw_Flickerer(PART_s *part);

void KillParts_VEHICLE(KnPartParams *params, i32 part, i32 mode, KnObj *obj, i32 variant, u16 xrot, u16 yrot, nuvec_s *velocity);

extern nuvec_s v010;
extern nuvec_s v000;
void PlaySfx(char *name, nuvec_s *position);

// from saga-pc legogame/game_obj.cpp (KillParts_TIEFIGHTER)
void KillParts_VEHICLE(KnPartParams *params, i32 part, i32 mode, KnObj *obj, i32 variant, u16 xrot, u16 yrot, nuvec_s *velocity) {
    if (mode != 0) {
        params->flags = 0x10;
    } else {
        params->flags = 0x400;
    }
    if ((f64)obj->speed / obj->cd->gc->run_speed <= 0.25 && VehicleArea == 0) {
        params->flags = 0x90;
        params->stop = ((void (*)(void *))PartStop_Flickerer);
        params->draw = ((void (*)(void *))PartDraw_Flickerer);
        params->impact = ((void (*)(void *))PartImpact_Brick);
        params->gravity = -8.0f;
        params->velocity = velocity;
        AddPart((AddPartParams *)params);
        return;
    }
    switch (variant) {
        default:
            params->bounce = 0.5f;
            params->flags = 0x191;
            params->kill = FUN_0043d8c0;
            params->draw = ((void (*)(void *))PartDraw_Flickerer);
            params->impact = FUN_0043d9a0;
            params->velocity = velocity;
            break;
        case 0: {
            nuvec_s spin;
            params->flags = 0x111;
            spin.x = obj->vx * 0.75;
            spin.y = obj->vx * 0.75;
            spin.z = obj->vz * 0.75;
            if (part == 5) {
                NuVecRotateX(&spin, &spin, -yrot);
                NuVecRotateY(&spin, &spin, -xrot);
                params->move = (void *)FUN_0048e0d0;
            } else {
                NuVecRotateX(&spin, &spin, yrot);
                NuVecRotateY(&spin, &spin, xrot);
                params->move = (void *)FUN_0048dfe0;
            }
            params->fade_time = 2.0f;
            params->kill = FUN_0043d8c0;
            params->impact = FUN_0043d9a0;
            params->velocity = &spin;
            PlaySfx("Tie_Spins", &obj->pos80);
            break;
        }
        case 2:
            params->flags = 0x11;
            params->kill = FUN_0043d8f0;
            params->fade_time = FRAMETIME;
            params->velocity = &v000;
            break;
        case 3:
            params->flags = 0x11;
            params->kill = FUN_0043d950;
            params->fade_time = FRAMETIME;
            params->velocity = &v010;
            break;
    }
    AddPart((AddPartParams *)params);
}

void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);

// from lb1 batman/players_unk.cpp
#include <xmmintrin.h>
struct AIGROUP_s;
struct AILOCATOR_s;
struct AIPATHCNX_s;
struct AIPATH_s;
struct BOLT_s;
struct BlowupTarget_s;
struct CABLE_s;
struct GAMEPAD_s;
struct MGO_Group_s;
struct PART_s;
struct TECHNO_s;
struct TORPEDOPACKET_s;
struct Unk_GameObject50;
struct Unk_GameObject54;
struct nugspline_s;
struct nupad_s;
struct BOLT_s;
typedef struct nulistlnk_sLb1 NULISTLNKLb1;
struct nupad_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct nulisthdr_sLb1 {
    NULISTLNKLb1 *head;
    NULISTLNKLb1 *tail;
} NULISTHDRLb1;

typedef struct SOCKPOSITION_sLb1 { // size 0x38
    u8 unknown_00;                 // 0x00
    i8 sock_index;                 // 0x01
    i16 segment;                   // 0x02
    f32 ratio;                     // 0x04
    NUVECLb1 midpoint;             // 0x08
    NUVECLb1 camera_position;      // 0x14
    SOCKROT camera_rotation;       // 0x20
    SOCKROT midpoint_rotation;     // 0x24
    i16 next_segment;              // 0x28
    i8 candidate_count;            // 0x2a
    u8 flags;                      // 0x2b
    f32 distance;                  // 0x2c
    f32 normalized_distance;       // 0x30
    u32 candidate_mask;            // 0x34
} SOCKPOSITIONLb1;

typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
    NUVECLb1 position;                       // 0x00
    u16 x_rotation;                          // 0x0c
    u16 z_rotation;                          // 0x0e
    f32 opacity;                             // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

struct SPLINEPOS_s {            // size 0x20
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_sLb1 position;        // 0x10
    f32 along;                  // 0x1c
};

struct PLAYERSUSPENSION {
    f32 height;   // 0x0
    f32 velocity; // 0x4
};

struct GameObject_sLb1 {
    GameObject_sLb1 *objptr;    // 0x00, AddGameObject: itself
    struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    };

    i16 blend_target_animation; // 0x3c
    i16 animation_index;        // 0x3e
    i16 previous_animation;     // 0x40
    i16 requested_anim;         // 0x42, anim packet: animation to play
    u8 blend_source_reversed;   // 0x44
    u8 blend_target_reversed;   // 0x45
    u8 current_reversed;        // 0x46
    u8 pad47[0x48 - 0x47];
    u8 b48; // 0x48
    u8 pad49[0x4a - 0x49];
    i16 overlay_animation;         // 0x4a, -1 = none
    f32 f4c;                       // 0x4c
    Unk_GameObject50 *p50;         // 0x50
    Unk_GameObject54 *p54;         // 0x54
    u16 facing_angle;              // 0x58, Action_SetCurrentSpeed rotates velocity by it
    u16 movement_facing_angle;     // 0x5a
    nuvec_sLb1 position;           // 0x5c
    nuvec_sLb1 velocity;           // 0x68
    nuvec_sLb1 previous_velocity;  // 0x74, GameObjectOrigin: times FRAMETIME
    nuvec_sLb1 collision_position; // 0x80
    nuvec_sLb1 start_position;     // 0x8c, SnapToOrigin: copy of collision_position
    nuvec_sLb1 v98;                // 0x98, SnapToOrigin: copy of position
    f32 scaled_radius;             // 0xa4, ScaleGameObject
    f32 scale;                     // 0xa8
    f32 collision_radius;          // 0xac, ScaleGameObject
    f32 collision_height;          // 0xb0, ScaleGameObject
    f32 scaled_height;             // 0xb4, ScaleGameObject
    u8 pad2[0x178 - 0xb8];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_sLb1 collision_min;      // 0x178
    nuvec_sLb1 collision_max;      // 0x184
    nuvec_sLb1 upper_position;     // 0x190
    nuvec_sLb1 lower_position;     // 0x19c
    nuvec_sLb1 collision_origin;   // 0x1a8
    nuvec_sLb1 last_safe_position; // 0x1b4, SetToLastSafePos
    nuvec_sLb1 v1c0;               // 0x1c0, UpdateLastSafePosition: copy of position
    nuvec_sLb1 respawn_position;   // 0x1cc, SnapCreaturePos (saga respawn_position)
    f32 respawn_timer;             // 0x1d8
    f32 radius;                    // 0x1dc, PartyMemberInWay: sphere radius - 0.125
    f32 height;                    // 0x1e0, GameObjectDimensions
    u8 pad1e4[0x1e8 - 0x1e4];
    unsigned __int64 collide_mask; // 0x1e8, CollidingWithObject: what I am
    unsigned __int64 collide_with; // 0x1f0, CollidingWithObject: what I touch

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    nuvec_sLb1 v200; // 0x200, Doors_Check: movement
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height;         // 0x218
    f32 f21c;                          // 0x21c, AddGameObject: 2000000
    f32 water_height;                  // 0x220, AddGameObject: 2000000
    f32 f224;                          // 0x224, AddGameObject: 2000000
    f32 velocity_magnitude;            // 0x228, APIObjectVelocities
    f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
    f32 view_distance;                 // 0x230
    f32 hear_distance;                 // 0x234
    f32 max_view_height;               // 0x238
    f32 min_view_height;               // 0x23c
    f32 ai_visibility_extension;       // 0x240
    u16 pitch_angle;                   // 0x244
    u16 movement_angle;                // 0x246, MovingBackwards: facing compared with pad input
    u16 roll_angle;                    // 0x248
    i16 supporting_platform_id;        // 0x24a, UpdateLastSafePosition (saga name)
    char b24c;                         // 0x24c
    i8 ground_flags;                   // 0x24d, AISysGetCharacterPathPos last argument
    u8 previous_ground_flags;          // 0x24e
    i8 ground_layer;                   // 0x24f, 9 = in swamp (Condition_InSwamp)
    i8 b250;                           // 0x250, AddGameObject: -1
    i8 surface;                        // 0x251, SurfaceTypes index (Hub_CanStartMenu)
    u8 is_underwater;                  // 0x252
    u8 intersects_water;               // 0x253
    u8 b254;                           // 0x254, Action_FollowDirection: drawn (fire only if set)
    u8 effect_flags;                   // 0x255
    u8 pad256[0x257 - 0x256];
    char b257; // 0x257
    u8 b258;   // 0x258, GameObjectDimensions
    u8 b259;   // 0x259, object index (bit in collide_mask)
    u8 pad25a[0x25e - 0x25a];
    i16 collision_priority;          // 0x25e
    i16 resolved_collision_priority; // 0x260
    u8 pad262[0x268 - 0x262];
    unsigned __int64 collision_exclusion_bits; // 0x268

    union {
        unsigned __int64 mask270; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness;      // 0x270
            i32 seen_opponents; // 0x274
        };
    };

    unsigned __int64 area_mask; // 0x278, bit per AI trigger area
    u8 pad280[0x290 - 0x280];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u32 u290;          // 0x290
            u8 *script294;     // 0x294
            void *ai_state;    // 0x298
            void *action_node; // 0x29c
            void *next_state;  // 0x2a0
            f32 f2a4;          // 0x2a4
            u8 pad2a8[0x2b4 - 0x2a8];
            f32 script_timer; // 0x2b4
            u8 pad2b8[0x2e4 - 0x2b8];
            u32 active_refs[4];                      // 0x2e4
            u32 u2f4;                                // 0x2f4
            u8 action_data_1;                        // 0x2f8
            u8 action_data_2;                        // 0x2f9
            u16 action_data_6;                       // 0x2fa
            void *action_data_3;                     // 0x2fc
            f32 action_data_4;                       // 0x300
            f32 action_data_5;                       // 0x304
            nuvec_sLb1 script_action_position;       // 0x308
            AIPATHINFO script_destination_path_info; // 0x314
            f32 action_timer;                        // 0x330
            i32 ai_area;                             // 0x334
            void *ai_locator;                        // 0x338
            void *locator_set;                       // 0x33c
            u8 pad340[0x344 - 0x340];
            u8 creature_set; // 0x344
            u8 pad345[0x358 - 0x345];
            void *takeover_script_link;            // 0x358
            void *alternate_processor;             // 0x35c
            GameObject_sLb1 *ai_owner;             // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;                // 0x364
            f32 nearest_opponent_metric;           // 0x368
            void *pending_nearest_opponent;        // 0x36c
            f32 pending_nearest_metric;            // 0x370
            void *ai_opponent;                     // 0x374
            f32 ai_opponent_metric;                // 0x378
            void *pending_opponent;                // 0x37c
            f32 pending_opponent_metric;           // 0x380
            GameObject_sLb1 *dont_avoid_character; // 0x384
            nuvec_sLb1 creature_origin;            // 0x388
            nuvec_sLb1 movement_destination;       // 0x394
            f32 movement_stopping_distance;        // 0x3a0
            nuvec_sLb1 movement_position;          // 0x3a4
            f32 mover_height;                      // 0x3b0
            i16 s3b4;                              // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                              // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                              // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            unsigned __int64 route_mask; // 0x3c0
        };
    };

    u8 b3c8; // 0x3c8
    u8 pad6[0x3cc - 0x3c9];
    u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
    u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
    u8 b3ce;               // 0x3ce
    u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
    u8 control_rotational; // 0x3d0, Action_SetControlSystem
    u8 pad3d1[0x3d4 - 0x3d1];
    struct AIGROUP_s *group; // 0x3d4
    u8 group_member_index;   // 0x3d8
    u8 group_column;         // 0x3d9
    u8 group_row;            // 0x3da
    u8 pad3db[0x3dc - 0x3db];
    nuvec_sLb1 v3dc; // 0x3dc

    union {
        struct {
            struct AIPATH_s *path;               // 0x3e8
            struct AIPATHCNX_s *path_connection; // 0x3ec
            u8 path_direction;                   // 0x3f0
            u8 pad3f1[0x3f6 - 0x3f1];
            u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        };

        AIPATHINFO path_info; // 0x3e8
    };

    nuvec_sLb1 last_path_position;      // 0x404
    void *current_path_node;            // 0x410
    f32 movement_instruction_parameter; // 0x414
    u32 path_target;                    // 0x418, ResetPlayerAI: 0
    void *movement_target;              // 0x41c
    f32 antinode_timer;                 // 0x420
    void *p424;                         // 0x424, ResetPlayerAI: NULL
    void *p428;                         // 0x428, ResetPlayerAI: NULL
    nuvec_sLb1 right_diversion;         // 0x42c
    nuvec_sLb1 left_diversion;          // 0x438
    void *respawn_locator;              // 0x444
    nuvec_sLb1 fallback_destination;    // 0x448
    f32 fallback_stopping_distance;     // 0x454
    f32 movement_parameter;             // 0x458
    u8 pad45c[0x460 - 0x45c];
    AIPATHINFO fallback_path_info; // 0x460
    nuvec_sLb1 *look_target;       // 0x47c, AI look target (process290 + 0x1ec)

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad7a[0x488 - 0x484];
    f32 move_range;    // 0x488
    u32 capabilities;  // 0x48c, Action_SetCapability
    u32 u490;          // 0x490, ResetPlayerAI: 0
    i32 respawn_count; // 0x494
    f32 spawn_delay;   // 0x498
    u8 pad49c[0x4a0 - 0x49c];
    f32 time_off_path; // 0x4a0
    f32 turn_x;        // 0x4a4
    f32 turn_z;        // 0x4a8
    i32 route_count;   // 0x4ac
    u8 pad4b0[0x530 - 0x4b0];
    u8 lighting_packet; // 0x530
    u8 pad531[0x5e0 - 0x531];
    nuvec_sLb1 light_intensity[3]; // 0x5e0
    nuvec_sLb1 light_direction[3]; // 0x604
    nuvec_sLb1 light_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_sLb1 old_light_ambient;      // 0x81c
    nuvec_sLb1 old_light_intensity[3]; // 0x828
    nuvec_sLb1 old_light_direction[3]; // 0x84c
    SOCKPOSITION_sLb1 sock_position;   // 0x870, ComplexSockPosition out
    nuvec_sLb1 contact_position;       // 0x8a8
    nuvec_sLb1 contact_normal;         // 0x8b4
    i8 contact_material[4];            // 0x8c0
    i32 contact_platform;              // 0x8c4, TerrainPlatId
    CHARACTER_SHADOW_PACKET shadows;   // 0x8c8
    PLAYERSUSPENSION suspension[4];    // 0x92c

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1 launch_origin;
            nuvec_sLb1 v964; // 0x964
        };

        nuvec_sLb1 carry_basis[3]; // 0x94c, the held character's axes
    };

    union {
        nuvec_sLb1 attach_offset; // 0x970, on a ledge or a zip line

        struct {
            u8 pad970[8];
            f32 jump_press_timer; // 0x978
        };
    };

    u8 pad97c[0x988 - 0x97c];
    f32 f988;             // 0x988
    f32 context_timer;    // 0x98c
    f32 f990;             // 0x990
    f32 f994;             // 0x994
    f32 context_duration; // 0x998
    u8 pad99c[0x9a0 - 0x99c];
    f32 airborne_action_timer;     // 0x9a0
    f32 jump_start_height;         // 0x9a4
    GameObject_sLb1 *force_target; // 0x9a8
    BlowupTarget_s *blowup_target; // 0x9ac
    void *p9b0;                    // 0x9b0, Action_ThrowDetonator clears
    void *p9b4;                    // 0x9b4
    void *p9b8;                    // 0x9b8

    union {
        void *context_object;             // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;      // 0x9bc
        struct GIZPANEL_s *gizpanel;      // 0x9bc
        struct GRAPPLE_s *grapple;        // 0x9bc
        struct LEDGE_s *ledge;            // 0x9bc
        struct LEVER_s *lever;            // 0x9bc
        struct SIGNAL_s *signal;          // 0x9bc
        struct TECHNO_s *techno;          // 0x9bc
        struct TIGHTROPE_s *tightrope;    // 0x9bc
        struct TUBE_s *tube;              // 0x9bc
        struct ZIPUP_s *zipup;            // 0x9bc
        nuvec_sLb1 *big_jump_destination; // 0x9bc, StartBigJump
    };

    i32 i9c0;        // 0x9c0
    void *p9c4;      // 0x9c4
    u16 saved_pitch; // 0x9c8
    u16 start_angle; // 0x9ca
    u16 saved_roll;  // 0x9cc
    u8 pad9ce[0x9d0 - 0x9ce];
    i16 context_animation; // 0x9d0
    i16 s9d2;              // 0x9d2
    u8 b9d4;               // 0x9d4
    u8 turn_direction;     // 0x9d5
    u8 pad9d6[0x9d7 - 0x9d6];
    u8 landing_followup;      // 0x9d7
    u8 b9d8;                  // 0x9d8
    u8 context_phase;         // 0x9d9
    u8 big_jump_animation;    // 0x9da
    char character_context;   // 0x9db
    u8 b9dc;                  // 0x9dc
    u8 b9dd;                  // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use
                              // launch_origin
    char special_move;        // 0x9de, -1 = none
    u8 action_movement_state; // 0x9df
    u8 jump_sequence;         // 0x9e0
    u8 b9e1;                  // 0x9e1
    u8 hit_variant;           // 0x9e2
    u8 b9e3;                  // 0x9e3

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    f32 f9e8;  // 0x9e8
    char b9ec; // 0x9ec

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    };

    u8 pad9ee[0x9ef - 0x9ee];
    u8 b9ef;                              // 0x9ef
    GameObject_sLb1 *pending_tag_target;  // 0x9f0
    SOCKROT_s sock_angles;                // 0x9f4, ComplexSockAngles out
    char mini_anim_packet[0xb18 - 0x9f8]; // 0x9f8
    nulisthdr_sLb1 items;                 // 0xb18
    void *current_item;                   // 0xb20
    void *item_aim_target;                // 0xb24
    u8 item_aim_type;                     // 0xb28
    u8 padb29[0xb2c - 0xb29];
    nuvec_sLb1 hand_position;            // 0xb2c
    unsigned __int64 carried_item_flags; // 0xb38, PlayerItems_GetAllCarriedItemFlags
    u8 pad12b[0xb48 - 0xb40];

    union {
        unsigned __int64 ub48; // 0xb48, Condition_GotGun

        struct {
            u32 ub48_lo; // 0xb48
            u32 ub48_hi; // 0xb4c
        };
    };

    u8 padb50[0xb54 - 0xb50];
    i16 sb54;          // 0xb54
    u8 bb56;           // 0xb56
    u8 bb57;           // 0xb57
    nuvec_sLb1 vb58;   // 0xb58
    void *queued_glow; // 0xb64
    i32 ib68;          // 0xb68
    f32 target_timer;  // 0xb6c
    u8 padb70[0xb78 - 0xb70];
    f32 fb78; // 0xb78
    u8 padb7c[0xb82 - 0xb7c];
    u8 queued_type;                      // 0xb82
    u8 glow_pending_kind;                // 0xb83
    f32 fb84;                            // 0xb84
    struct COINPACKET_sLb1 *coin_packet; // 0xb88
    void *los_info;                      // 0xb8c
    u8 padb90[0xb94 - 0xb90];
    void *pb94;                   // 0xb94
    numtx_s locator_matrices[20]; // 0xb98
    numtx_s vehicle_orientation;  // 0x1098
    f32 f10d8;                    // 0x10d8
    f32 f10dc;                    // 0x10dc
    f32 f10e0;                    // 0x10e0
    u8 pad10e4[0x10f0 - 0x10e4];
    nuvec_sLb1 camera_screen_position;    // 0x10f0
    nuvec_sLb1 last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
    nuvec_sLb1 attack_target_position;    // 0x1108
    nuvec_sLb1 attack_target_velocity;    // 0x1114
    nuvec_sLb1 suspension_normal;         // 0x1120
    GAMEPAD_s *p112c;                     // 0x112c
    void *p1130;                          // 0x1130
    u8 pad1134[0x1138 - 0x1134];
    void *incoming_part;              // 0x1138
    void *blocked_part;               // 0x113c
    struct PART_s *force_throw_part;  // 0x1140
    struct Unk_GameObject1144 *p1144; // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
    void *p1148;                      // 0x1148
    struct TORPEDOPACKET_s *torpedo;  // 0x114c
    GameObject_sLb1 *target1150;      // 0x1150, TargetGameObject: kept only as fallback
    u8 pad1154[0x1158 - 0x1154];
    GameObject_sLb1 *p1158;           // 0x1158
    GameObject_sLb1 *last_takeover;   // 0x115c, Action_TakeOver "last"
    GameObject_sLb1 *coupled_trailer; // 0x1160, Action_UncoupleVehicles
    i32 i1164;                        // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
    u8 pad1168[0x117c - 0x1168];
    void *streaks[4][2];                 // 0x117c, a sabre's start and end
    GameObject_sLb1 *block_attacker;     // 0x119c
    GameObject_sLb1 *incoming_melee;     // 0x11a0
    GameObject_sLb1 *incoming_special;   // 0x11a4
    void *incoming_bolt;                 // 0x11a8
    void *blocked_bolt;                  // 0x11ac
    i32 i11b0;                           // 0x11b0
    GameObject_sLb1 *force_throw_target; // 0x11b4
    void *airborne_collision_target;     // 0x11b8
    i32 i11bc;                           // 0x11bc
    f32 ground_contact_grace_timer;      // 0x11c0
    f32 jump_reentry_timer;              // 0x11c4
    f32 airborne_input_timer;            // 0x11c8
    f32 f11cc;                           // 0x11cc
    f32 f11d0;                           // 0x11d0
    f32 communicate_blend;               // 0x11d4
    f32 weapon_scale;                    // 0x11d8
    f32 weapon_scale_rate;               // 0x11dc
    f32 sabre_collision_radius;          // 0x11e0
    f32 delayed_turn_timer;              // 0x11e4
    f32 combo_input_timer;               // 0x11e8
    u8 pad11ec[0x11f0 - 0x11ec];
    f32 f11f0; // 0x11f0

    union {
        f32 hit_cooldown[5]; // 0x11f4

        struct {
            f32 f11f4;             // 0x11f4
            f32 f11f8;             // 0x11f8
            f32 f11fc;             // 0x11fc
            f32 f1200;             // 0x1200
            f32 quick_shoot_timer; // 0x1204
        };
    };

    f32 f1208;              // 0x1208
    f32 f120c;              // 0x120c, PauseGame clears
    f32 jump_variant_timer; // 0x1210
    f32 jump_chain_timer;   // 0x1214
    u8 pad1218[0x1220 - 0x1218];
    f32 directional_seek_multiplier; // 0x1220
    f32 terrain_origin_floor_offset; // 0x1224, GameObjectOrigin (saga name)
    f32 f1228;                       // 0x1228
    f32 fall_recovery_timer;         // 0x122c, UpdateLastSafePosition (saga name)
    f32 nearby_floor_distance;       // 0x1230
    f32 f1234;                       // 0x1234, PauseGame sets the toggle hold time
    f32 f1238;                       // 0x1238, UpdateLastSafePosition: camera copy needs <= 0
    f32 fall_animation_timer;        // 0x123c
    f32 panel_delay;                 // 0x1240
    f32 fall_hover_height;           // 0x1244, UpdateLastSafePosition (saga name)
    u8 pad1248[0x1250 - 0x1248];
    f32 f1250;                     // 0x1250
    f32 f1254;                     // 0x1254, Action_SetCurrentSpeed sets 1 for RUN
    f32 thrust_effect_scale;       // 0x1258
    f32 takeover_timer;            // 0x125c
    f32 f1260;                     // 0x1260
    f32 f1264;                     // 0x1264
    f32 boundary_turn_timer;       // 0x1268
    f32 f126c;                     // 0x126c
    f32 f1270;                     // 0x1270
    f32 f1274;                     // 0x1274
    f32 powerup_time;              // 0x1278, > 0 grants every Player_Has* power
    f32 f127c;                     // 0x127c
    f32 f1280;                     // 0x1280
    f32 f1284;                     // 0x1284
    f32 f1288;                     // 0x1288
    nuvec_sLb1 reset_velocity;     // 0x128c, SnapCreaturePos: v000, then velocity
    i32 dynamic_light_id;          // 0x1298
    GameObjectLight_s lights[2];   // 0x129c
    u16 delayed_turn_target_angle; // 0x12f4
    u16 force_heading;             // 0x12f6
    u16 current_input_angle;       // 0x12f8
    u16 previous_boundary_angle;   // 0x12fa
    i16 s12fc;                     // 0x12fc
    i16 alternate_animation;       // 0x12fe
    i16 s1300;                     // 0x1300
    i16 s1302;                     // 0x1302
    u16 movement_lean_angle;       // 0x1304
    u16 secondary_lean_angle;      // 0x1306
    u16 tertiary_lean_angle;       // 0x1308
    u16 looping_sfx;               // 0x130a

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1314[0x1318 - 0x1314];
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 shot_flags;           // 0x131b
    u8 jump_variant_state;   // 0x131c
    u8 weapon_scale_state;   // 0x131d
    u8 sabre_flags;          // 0x131e
    u8 sabre_damage;         // 0x131f
    u8 pad1320[0x1321 - 0x1320];
    u8 shield_hitpoints; // 0x1321
    u8 shield_state;     // 0x1322, ResetAIOverrideCharacter: 4
    u8 pad1323;
    u8 action_suppressed; // 0x1324
    u8 in_narrow_socket;  // 0x1325
    u8 pad1326[0x1327 - 0x1326];
    u8 attack_locator; // 0x1327
    u8 b1328;          // 0x1328
    u8 b1329;          // 0x1329
    u8 slam_effect;    // 0x132a
    u8 b132b;          // 0x132b
    u8 pad132c[0x132e - 0x132c];
    u16 lean_angle_132e; // 0x132e
    u8 pad1330[0x1334 - 0x1330];
    i8 blade; // 0x1334
    u8 pad1335[0x133c - 0x1335];
    f32 seek_scale133c; // 0x133c
    f32 turn_seek;      // 0x1340
    u8 pad1344[0x134c - 0x1344];
    char *p134c; // 0x134c
    void *p1350; // 0x1350
    u8 pad1354[0x135c - 0x1354];
    f32 f135c; // 0x135c
    u8 pad1360[0x1364 - 0x1360];
    nuvec_sLb1 aim_target;                      // 0x1364, EngageBlowup
    nuvec_sLb1 previous_script_target_position; // 0x1370

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    };

    nuvec_sLb1 movement_spline_offset; // 0x139c
    f32 movement_spline_lateral_speed; // 0x13a8
    u8 pad13ac[0x13b8 - 0x13ac];
    GameObject_sLb1 *fire_target13b8;    // 0x13b8, Action_FollowDirection
    GameObject_sLb1 *takeover_target;    // 0x13bc
    void *tag_callback;                  // 0x13c0
    nuvec_sLb1 *context_target_position; // 0x13c4

    union {
        unsigned __int64 mask13c8; // 0x13c8, bit per object (RemoveGameObject)

        struct {
            u32 mask13c8_lo; // 0x13c8
            u32 mask13c8_hi; // 0x13cc
        };
    };

    union {
        unsigned __int64 mask13d0; // 0x13d0, bit per object (RemoveGameObject)

        struct {
            u32 mask13d0_lo; // 0x13d0
            u32 mask13d0_hi; // 0x13d4
        };
    };

    GameObject_sLb1 *alert_target; // 0x13d8, Action_SetSide clears
    f32 alert_target_timer;        // 0x13dc
    f32 current_speed_mul;         // 0x13e0
    f32 f13e4;                     // 0x13e4
    u8 pad13e8[0x13ec - 0x13e8];
    f32 run_speed_override;  // 0x13ec, Action_SetRunSpeed (1e9 = none)
    f32 walk_speed_override; // 0x13f0
    u8 pad13f4[0x13fc - 0x13f4];
    f32 f13fc;               // 0x13fc
    f32 f1400;               // 0x1400, PauseGame clears
    f32 max_y_rot_seek;      // 0x1404
    u32 ignore_trigger_sets; // 0x1408, bit per trigger set 1..31

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    };

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    union {
        u32 u1424;                // 0x1424, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
    };

    u32 u1428;                                 // 0x1428
    u32 invulnerable_except;                   // 0x142c, Action_SetInvulnerable hit-type mask
    u32 flags1430;                             // 0x1430
    f32 big_jump_height;                       // 0x1434
    f32 offscreen_time;                        // 0x1438
    struct AILOCATOR_s *doomed_escape_locator; // 0x143c
    nuvec_sLb1 target_velocity;                // 0x1440
    nuvec_sLb1 surface_normal;                 // 0x144c
    u8 pad1458[0x1464 - 0x1458];
    nuvec_sLb1 facing_direction; // 0x1464
    u8 pad1470[0x150c - 0x1470];
    nuvec_sLb1 *p150c;         // 0x150c
    nuvec_sLb1 v1510;          // 0x1510
    f32 f151c;                 // 0x151c
    f32 f1520;                 // 0x1520
    f32 bottom1524;            // 0x1524, GetTopBot
    f32 top1528;               // 0x1528, GetTopBot
    f32 f152c;                 // 0x152c, AddGameObject: 1
    f32 f1530;                 // 0x1530
    f32 f1534;                 // 0x1534
    f32 collision_y_scale;     // 0x1538, GetTopBot
    f32 f153c;                 // 0x153c, ResetAIOverrideCharacter: 0
    f32 death_delay;           // 0x1540
    f32 f1544;                 // 0x1544, ResetAIOverrideCharacter: 0
    f32 f1548;                 // 0x1548, AddGameObject: 2000000
    f32 flicker_time;          // 0x154c
    f32 camera_distance;       // 0x1550, GameObjectToCameraDistances
    f32 shadow_opacity;        // 0x1554
    f32 shadow_radius;         // 0x1558
    f32 hover_height_override; // 0x155c
    f32 scale_override;        // 0x1560
    f32 terrain_impact_speed;  // 0x1564
    f32 anim_speed_mul;        // 0x1568
    u8 pad156c[0x1570 - 0x156c];
    f32 fall_acceleration_timer; // 0x1570
    void *hat;                   // 0x1574, LoseHat clears it
    void *p1578;                 // 0x1578
    CABLE_s *cable157c;          // 0x157c

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    };

    u32 u1584; // 0x1584, AddGameObject: 1
    u8 pad1588[0x1590 - 0x1588];
    u8 b1590;              // 0x1590
    u8 b1591;              // 0x1591
    u8 route_start_index;  // 0x1592
    u8 b1593;              // 0x1593, counts up to g_unk0093ae6c
    i32 shadow_joint_mask; // 0x1594
    u8 pad1598[0x159c - 0x1598];

    union {
        i16 terrain_contact_mask; // 0x159c
        u8 terrain_contact[2];    // 0x159c, NewTerrainScaleYMask's hit flags
    };

    u16 shadow_pitch;            // 0x159e
    u16 shadow_roll;             // 0x15a0
    u16 surface_pitch;           // 0x15a2
    u16 surface_roll;            // 0x15a4
    u16 tilt_target_pitch;       // 0x15a6
    u16 tilt_target_roll;        // 0x15a8
    u16 previous_movement_angle; // 0x15aa
    i16 s15ac;                   // 0x15ac
    u8 b15ae;                    // 0x15ae
    u8 b15af;                    // 0x15af
    i16 character_id;            // 0x15b0
    i16 route_character_id;      // 0x15b2
    i16 route_item_index;        // 0x15b4
    i16 room;                    // 0x15b6, PortalGameObject
    i16 s15b8;                   // 0x15b8, platform id compared with LevSafePlatID
    i16 excluded_platform_id;    // 0x15ba
    i16 platform_id;             // 0x15bc, -1 = none (PlatOnOff index)

    union {
        u8 ai_frame_event; // 0x15be

        struct {
            u8 b15be_0 : 1; // 0x15be bit 0
            u8 b15be_1 : 1; // 0x15be bit 1
        };
    };

    u8 dont_draw_frames;   // 0x15bf
    u8 contact_count;      // 0x15c0
    u8 b15c1;              // 0x15c1, GameObjectDimensions
    u8 b15c2;              // 0x15c2, AddGameObject: 2
    u8 reflection_enabled; // 0x15c3
    u8 reflection_active;  // 0x15c4
    u8 b15c5;              // 0x15c5
    u8 hitpoints;          // 0x15c6, max
    i8 current_hp;         // 0x15c7
    u8 b15c8;              // 0x15c8
    u8 attack_override;    // 0x15c9, Action_AttackOpponent
    u8 b15ca;              // 0x15ca, ResetPlayerAI: 0
    u8 b15cb;              // 0x15cb
    u8 b15cc;              // 0x15cc
    u8 route_search_index; // 0x15cd
    i16 safe_platform_id;  // 0x15ce, SetToLastSafePos: -1 = none
    u32 u15d0;             // 0x15d0
    f32 f15d4;             // 0x15d4
    u8 pad15d8[0x15e8 - 0x15d8];
    GameObject_sLb1 *opponent;      // 0x15e8, Action_SetOpponent
    GameObject_sLb1 *last_attacker; // 0x15ec, Condition_BeenHitBy
    u8 pad15f0[0x15f4 - 0x15f0];
    void *p15f4; // 0x15f4
    u8 pad15f8[0x15fc - 0x15f8];
    void *p15fc;   // 0x15fc
    i16 bolt_type; // 0x1600
    u8 pad1602[0x1604 - 0x1602];
    f32 ai_elapsed_time;                // 0x1604
    nuvec_sLb1 saved_position;          // 0x1608
    f32 f1614;                          // 0x1614
    struct GIZFORCE_s *gizforce_target; // 0x1618
    struct GIZDIG_s *dig;               // 0x161c
    u8 pad1620[0x1624 - 0x1620];
    void *gizforce_target_object;              // 0x1624
    struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
    i16 s162c;                                 // 0x162c
    u8 pad162e[0x1634 - 0x162e];
    i16 weapon_anim; // 0x1634
    u8 pad1636[0x1638 - 0x1636];
    i16 shoot_anim; // 0x1638
    u8 pad163a[0x1640 - 0x163a];
    i16 jump_animation; // 0x1640
    i16 land_animation; // 0x1642
    u8 pad1644[0x1648 - 0x1644];
};

struct numtx_s;
struct nuvec_sLb1;

typedef struct COINPACKET_sLb1 {
    u32 coins;              // 0x00
    f32 scale;              // 0x04
    u16 lastcoin;           // 0x08
    u8 active;              // 0x0a
    u8 field_0xb;           // 0x0b
    f32 double_score_timer; // 0x0c
} COINPACKETLb1;

typedef struct nuvec_sLb1 NUVECLb1;

struct GameObject_sLb1;
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);
void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(i32 sfx, nuvec_sLb1 *position, i32 flags, i32 volume);
void PlaySfx(char *, struct nuvec_s *);
typedef void (*PlaySfx_fn)(char *name, nuvec_sLb1 *position);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
i32 GameAudio_GetPlrSfxBits(void *object);
void AlertSurroundingCreatures(struct GameObject_s *, struct nuvec_s *, int);
typedef void (*AlertSurroundingCreatures_fn)(GameObject_sLb1 *object, nuvec_sLb1 *position, i32 a);
void TakeHitRumble(GameObject_sLb1 *object);
extern "C" i32 Player_HasInvincibility(GameObject_sLb1 *object);
extern i32 MiniCutCam;
extern f32 g_unk00e08f14;

void ObjHitShield(struct GameObject_s *attacker_, struct GameObject_s *target_, i32 damage, BOLT_s *bolt) {
    GameObject_sLb1 *attacker = (GameObject_sLb1 *)attacker_;
    GameObject_sLb1 *target = (GameObject_sLb1 *)target_;
    i32 health;
    f32 first_rumble;
    f32 second_rumble;
    char *a = (char *)attacker;
    char *t = (char *)target;
    if (a != 0 && !(a[0x4c] & 1)) {
        a = 0;
    }
    if (*(f32 *)(t + 0x17f0) == 1.0f && *(f32 *)(t + 0x17f4) > 0.0f) {
        if (a != 0 && !(a[0x1fc] & 0x80) && *(i16 *)(a + 0x854) != 0x39) {
            damage = 0;
        }
    }
    if (a != 0 && (a[0x1fc] & 0x80)) {
        ((AlertSurroundingCreatures_fn)AlertSurroundingCreatures)((GameObject_sLb1 *)a, (nuvec_sLb1 *)(a + 0x1ff0), 1);
    }
    ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)(0x59, (nuvec_sLb1 *)(t + 0x80), GameAudio_GetPlrSfxBits(a), 0);
    if (t[0x1fc] & 0x80) {
        TakeHitRumble((GameObject_sLb1 *)t);
    }
    if (MiniCutCam != 0 && (t[0x1fc] & 0x80)) {
        damage = 0;
    }
    if (*(u8 *)(t + 0x1a55) > 0 && damage > 0) {
        if ((t[0x1fc] & 0x80) && Player_HasInvincibility((GameObject_sLb1 *)t)) {
            damage = 0;
        }
        health = *(u8 *)(t + 0x1a55) - damage;
        if (health <= 0) {
            ((PlaySfx_fn)PlaySfx)("DDekaFlicker", (nuvec_sLb1 *)(t + 0x80));
            *(f32 *)(t + 0x17f4) = 0.5f;
            *(u8 *)(t + 0x1a55) = 0;
            *(f32 *)(t + 0x17f0) = 0.0f;
            first_rumble = 0.8f;
            second_rumble = 0.3f;
        } else {
            ((PlaySfx_fn)PlaySfx)("DDekaHit", (nuvec_sLb1 *)(t + 0x80));
            first_rumble = 0.5f;
            *(u8 *)(t + 0x1a55) = (u8)health;
            second_rumble = 0.0f;
            *(f32 *)(t + 0x17f4) = g_unk00e08f14;
        }
        if (a != 0) {
            if (first_rumble > 0.0f) {
                NewRumble(**(nupad_s ***)(a + 0x1730), first_rumble, 0);
            }
            if (second_rumble > 0.0f) {
                NewRumble(**(nupad_s ***)(a + 0x1730), second_rumble, 0);
            }
        }
        return;
    }
    if (a != 0) {
        NewBuzz(**(nupad_s ***)(a + 0x1730), 0.1f, 0);
    }
}

struct SOCKPOSITION_sLb1;
struct SOCKROT_s;
struct MGO_Obj_s;

struct MGO_Obj_s {
    u8 pad0[0x54];
    Unk_GameObject54 *p54; // 0x54
    u16 yaw58;             // 0x58
    u16 facing_angle;      // 0x5a
    nuvec_sLb1 position;   // 0x5c
    nuvec_sLb1 velocity;   // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_sLb1 v80; // 0x80
    nuvec_sLb1 v8c; // 0x8c
    u8 pad98[0x190 - 0x98];
    nuvec_sLb1 upper_position; // 0x190
    nuvec_sLb1 lower_position; // 0x19c
    u8 pad1a8[0x1e8 - 0x1a8];
    unsigned __int64 collide_mask; // 0x1e8
    unsigned __int64 contact_mask; // 0x1f0
    u32 flags1f8;                  // 0x1f8

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 13;
            u32 b1fc_13 : 1;
        };

        u8 b1fc;
    };

    u8 pad200[0x246 - 0x200];
    u16 u246; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    u8 pad258;
    u8 index; // 0x259
    u8 pad25a[0x270 - 0x25a];
    unsigned __int64 mask270; // 0x270
    u8 pad278[0x290 - 0x278];
    u8 process290[0x338 - 0x290];
    void *locator; // 0x338
    u8 pad33c[0x344 - 0x33c];
    u8 creature_set; // 0x344
    u8 pad345[0x364 - 0x345];
    u32 u364; // 0x364
    u8 pad368[0x36c - 0x368];
    u32 u36c;         // 0x36c
    f32 alert_timer;  // 0x370
    u32 alert_target; // 0x374
    u8 pad378[0x37c - 0x378];
    u32 u37c;      // 0x37c
    f32 metric380; // 0x380
    u8 pad384[0x3c8 - 0x384];
    u8 creature_index; // 0x3c8
    u8 pad3c9[0x3ce - 0x3c9];
    u8 reset_mode; // 0x3ce
    u8 pad3cf[0x3d4 - 0x3cf];
    MGO_Group_s *group; // 0x3d4
    u8 group_index;     // 0x3d8
    u8 pad3d9;
    u8 group_row; // 0x3da
    u8 pad3db[0x444 - 0x3db];
    void *respawn_locator; // 0x444
    u8 pad448[0x480 - 0x448];
    u32 flags480; // 0x480
    u8 pad484[0x494 - 0x484];
    u32 respawn_count; // 0x494
    f32 spawn_delay;   // 0x498
    u8 pad49c[0x9a8 - 0x49c];
    MGO_Obj_s *force_target; // 0x9a8
    u8 pad9ac[0x9db - 0x9ac];
    i8 context; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    GAMEPAD_s *p112c; // 0x112c
    u8 pad1130[0x114c - 0x1130];
    TORPEDOPACKET_s *torpedo; // 0x114c
    u8 pad1150[0x1158 - 0x1150];
    MGO_Obj_s *rider;         // 0x1158
    MGO_Obj_s *last_takeover; // 0x115c
    u8 pad1160[0x11b8 - 0x1160];
    MGO_Obj_s *collision_target; // 0x11b8
    u8 pad11bc[0x1304 - 0x11bc];
    u16 lean_angle; // 0x1304
    u8 pad1306[0x130c - 0x1306];
    u32 flags130c; // 0x130c
    u8 pad1310[0x131d - 0x1310];
    u8 weapon_draw_state; // 0x131d
    u8 pad131e[0x1321 - 0x131e];
    u8 shield_hitpoints; // 0x1321
    u8 shield_state;     // 0x1322
    u8 pad1323[0x13bc - 0x1323];
    MGO_Obj_s *reciprocal_target;      // 0x13bc
    void (*tag_callback)(MGO_Obj_s *); // 0x13c0
    u8 pad13c4[0x13c8 - 0x13c4];
    unsigned __int64 mask13c8; // 0x13c8
    unsigned __int64 mask13d0; // 0x13d0
    u32 u13d8;                 // 0x13d8
    f32 f13dc;                 // 0x13dc
    u8 pad13e0[0x140c - 0x13e0];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 24;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
        };
    };

    u32 flags1410; // 0x1410
    u8 pad1414[0x1418 - 0x1414];
    u32 flags1418; // 0x1418
    u8 pad141c[0x1534 - 0x141c];
    f32 f1534; // 0x1534
    u8 pad1538[0x153c - 0x1538];
    f32 death_timer;        // 0x153c
    f32 death_delay;        // 0x1540
    f32 invulnerable_timer; // 0x1544
    u8 pad1548[0x1574 - 0x1548];
    void *hat; // 0x1574
    u8 pad1578[0x15b0 - 0x1578];
    i16 id; // 0x15b0
    u8 pad15b2[0x15c6 - 0x15b2];
    u8 hitpoints;  // 0x15c6
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x15e8 - 0x15c8];
    u32 u15e8; // 0x15e8
    u8 pad15ec[0x1608 - 0x15ec];
    nuvec_sLb1 saved_position; // 0x1608
    u8 pad1614[0x1648 - 0x1614];
};

#define object ((MGO_Obj_s *)obj)

void FUN_00490fd0(Unk43eab0Obj *o, int a, f32 f) {
    KillParts((GameObject_s *)o, -1, -1, a, f, 0, 0, 0.0f);
    if (o->f1160) {
        KillParts((GameObject_s *)o->f1160, -1, -1, a, f, 0, 0, 0.0f);
    }
}

void PlaySfx(char *name, nuvec_s *position);

extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
void PlaySfx(char *name, nuvec_s *position);

extern WORLDINFO_s *WORLD;
extern WORLDINFO_s *WORLD;
