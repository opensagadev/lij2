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
extern f32 g_unk0093af50[4];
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

static void FUN_0048df30(Unk43d9d0Obj *o, f32 f) {
    f32 t[3];
    t[0] = o->dx * f + o->px;
    t[1] = o->dy * f + o->py;
    t[2] = o->dz * f + o->pz;
    NuMtxRotateZ((numtx_s *)o, o->f140);
    o->px = t[0];
    o->py = t[1];
    o->pz = t[2];
    AddVariableShotDebrisEffectTimed1(((Unk43d9d0World *)WORLD)->p138->p8->f960, (nuvec_s *)t, 10, FRAMETIME, 0, 0, 0);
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
    AddVariableShotDebrisEffectTimed3(((Unk43d9d0World *)WORLD)->p138->p8->f960, (nuvec_s *)&o->px, (nuvec_s *)v, 10, FRAMETIME, 0, 0);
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
