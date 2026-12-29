// from lij1 legogame/torpedo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
struct GIZMOBLOWUP;
struct GIZTURRET_s;
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

extern "C" NUVEC g_unk010598c8;
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);
void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
f32 NuVecDot(NUVEC *a, NUVEC *b);
extern "C" void NuVecCross(NUVEC *dst, const NUVEC *a, const NUVEC *b);
f32 NuVecMag(NUVEC *vec);
void NuVecMtxRotate(NUVEC *dst, NUVEC *src, struct numtx_s *matrix);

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

void NuMtxSetIdentity(NUMTX *matrix);
void FUN_00619090(NUMTX *matrix, NUANG angle, NUVEC *axis);
struct WORLDINFO_s;
struct bolt_s;
struct gameobject_s;
struct APIDEBRISSYS;

typedef struct GAMEDEBRISENTRY {
    // size 0x14
    i32 effect;
    u8 pad04[0x10];
} GAMEDEBRISENTRY;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEDEBRISENTRY;

typedef struct TORPEDOPACKET {
    u8 pad00;
    u8 flags; // 0x1
    u8 pad02[0x2];
    u8 target_type; // 0x4
    u8 pad05[0x7];
    f32 ricochet_time; // 0xc
    u8 pad10[0x68];
    NUVEC ricochet_position; // 0x78

    union { // size 0x4 by target_type (TORPEDO_TARGET_*)
        void *target;
        struct GIZMOBLOWUP *target_blowup;
        struct GIZTURRET_s *target_turret;
        struct gizobstacle_s *target_obstacle;
    }; // 0x84
} TORPEDOPACKET;

typedef struct APIDEBRISSYS {
    u8 pad00[0x8];
    struct GAMEDEBRISENTRY *entries; // 0x8
} APIDEBRISSYS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x86c];
    struct TORPEDOPACKET *torpedo; // 0x86c
    u8 pad870[0x198];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    NUVEC velocity; // 0x68
    u8 pad74[0x38];
    f32 collision_radius; // 0xac
    u8 padb0[0x818];
    PLAYERPACKET player; // 0x8c8
    u8 pad12d0[0x2e0];
} GAMEOBJECT;

struct gizobstacle_s;

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0xc];
    NUVEC evaluated_position; // 0x28
    u8 pad34[0x38];
    f32 evaluated_radius; // 0x6c
    u8 pad70[0x5c];
} GIZOBSTACLE;

typedef struct WORLDINFO_s {
    u8 pad00[0x138];
    struct APIDEBRISSYS *game_debris_sys; // 0x138
    u8 pad13c[0x51f4];
} WORLDINFO;

extern "C" WORLDINFO *WORLD;

typedef struct bolt_s {
    u8 pad00[0x4];
    struct gameobject_s *owner; // 0x4
    NUMTX orientation;          // 0x8
    u8 pad48[0x80];
    NUVEC position; // 0xc8
    u8 padd4[0xc];
    NUVEC velocity;  // 0xe0
    NUVEC direction; // 0xec
    u8 padf8[0x10];
    f32 time;             // 0x108
    f32 speed;            // 0x10c
    f32 lifetime;         // 0x110
    f32 radius;           // 0x114
    f32 collision_radius; // 0x118
    u8 pad11c[0x14];

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u32 : 9;                // 0x0f0:0
            u32 single_point : 1;   // 0x0f0:9 the collision points are the position alone, not a line along the bolt
            u32 : 2;                // 0x0f0:10
            u32 faces_velocity : 1; // 0x0f0:12 turned along the velocity whenever it changes
        };
    }; // 0x0f0

    u8 pad134[0x18];
    NUVEC bounds_min; // 0x14c
    NUVEC bounds_max; // 0x158
    u8 pad164[0x1c];
} BOLT;

extern "C" void Torpedo_Ricochet(BOLT *, TORPEDOPACKET *);
extern f32 FRAMETIME;
void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16, NUMTX *);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" f32 TorpedoRatio(f32 numerator, f32 denominator);
extern "C" i16 TorpedoArcSine(f32 sin);

static i16 TorpedoACos(f32 cos) {
    return 0x4000 - TorpedoArcSine(cos);
}

void Torpedo_Ricochet(BOLT *bolt, TORPEDOPACKET *packet) {
    NUVEC axis;
    NUMTX matrix;
    f32 lengths;
    f32 dot;
    f32 ratio;
    f64 velocity_length;
    i32 angle;
    u8 flags;
    if (bolt == NULL || packet == NULL) {
        return;
    }
    flags = packet->flags;
    if ((flags & 8) != 0 && packet->ricochet_time == 0.0f) {
        NuVecCross(&axis, &packet->ricochet_position, &bolt->velocity);
        NuVecNorm(&axis, &axis);
        NuMtxSetIdentity(&matrix);
        velocity_length = NuVecMag(&bolt->velocity);
        lengths = (f32)(NuVecMag(&packet->ricochet_position) * velocity_length);
        dot = NuVecDot(&packet->ricochet_position, &bolt->velocity);
        ratio = TorpedoRatio(dot, lengths);
        angle = TorpedoACos(ratio);
        FUN_00619090(&matrix, 2 * (0x4000 - angle), &axis);
        NuVecMtxRotate(&bolt->velocity, &bolt->velocity, &matrix);
        NuVecScale(&bolt->velocity, &bolt->velocity, 0.8f);
        bolt->speed = (f32)(bolt->speed * (f64)0.8f);
        AddVariableShotDebrisEffectTimed1(WORLD->game_debris_sys->entries[71].effect, &bolt->position, 60, FRAMETIME, 0, 0, NULL);
        packet->ricochet_time += FRAMETIME;
        packet->flags |= 0x10;
    } else if ((flags & 8) != 0 && packet->ricochet_time < (f64)0.2f) {
        packet->ricochet_time += FRAMETIME;
    } else if ((flags & 8) != 0) {
        packet->flags = flags & ~0x18;
        packet->ricochet_position = g_unk010598c8;
    }
    bolt->lifetime = (f32)(bolt->time + (f64)0.0001f);
}
