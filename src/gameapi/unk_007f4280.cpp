// from lij1 legogame/move.cpp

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
#include <stdio.h>
#include <float.h>
#include <stdlib.h>
typedef i32 NUANG;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

void NuVecRotateX(NUVEC *out, NUVEC *input, NUANG angle);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

struct gameobject_s;
extern "C" f32 CurrentSpeed;

typedef struct sockrot_s {
    // size 0x4
    u16 x;
    u16 y; // 0x2
} SOCKROT;

typedef struct sockposition_s {
    u8 pad00;
    i8 sock_index; // 0x1
    u8 pad02[0x22];

    union { // size 0x4
        SOCKROT midpoint_rotation;

        struct {                // size 0x4
            u16 midpoint_pitch; // 0x24
            u16 heading;        // 0x26
        };
    }; // 0x24

    u8 pad28[0x10];
} SOCKPOSITION;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x7fc];
    f32 current_speed_bias; // 0x7fc
    u8 pad800[0x208];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x6e0];

    union { // size 0x38
        SOCKPOSITION sock_position;

        struct {                  // size 0x30
            u8 unknown_0670;      // 0x0870
            i8 sock_index;        // 0x0871
            u8 unknown_672[0x14]; // 0x0872
            u16 yrot;             // 0x0886
            u8 unknown_688[0x4];  // 0x0888
            f32 unknown_68c;      // 0x088c
            u8 unknown_690[0x6];  // 0x0890
            u16 sock_heading;     // 0x0896
            u8 unknown_0698[8];   // 0x0898
        };
    }; // 0x0870

    u8 pad718[0x7c4];
    PLAYERPACKET player; // 0xedc
    u8 pad18e4[0x460];
    NUVEC target_velocity; // 0x1d44
    u8 pad1d50[0x200];
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
extern "C" GAMEOBJECT *player;
extern "C" f32 avg_currentspeed_mul;

extern "C" f32 ForceAlongSock(GAMEOBJECT *object) {
    NUVEC force;
    f32 speed = 0.0f;
    if (object->sock_index != -1 && CurrentSpeed != 0.0f) {
        speed = CurrentSpeed * avg_currentspeed_mul;
        speed = (f32)((1.0 + object->player.current_speed_bias) * speed);
        force.x = force.y = 0.0f;
        force.z = speed;
        NuVecRotateX(&force, &force, object->sock_position.midpoint_pitch);
        NuVecRotateY(&force, &force, object->sock_heading);
        ((NuVecAdd_fn)NuVecAdd)(&object->target_velocity, &object->target_velocity, &force);
    }
    return speed;
}

extern f32 avg_currentspeed_mul;
extern f32 CurrentSpeed;
