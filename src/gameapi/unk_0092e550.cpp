// from lij1 gameapi/gizturret_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
typedef struct GIZMO_s GIZMO;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
struct nuvec_s;
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);

typedef struct GIZTURRET_s {
    u8 pad00[0x8];
    char name[0x10]; // 0x8
    void *parts;     // 0x18
    u8 pad1c[0x8];
    nuvec_s position; // 0x24
    u8 pad30[0xc];
    nuvec_s v3c; // 0x3c
    u8 pad48[0x4c];
    nuvec_s v30; // 0x94
    u8 pada0[0xc];
    nuvec_s v48; // 0xac
    u8 padb8[0x4];
    i32 i58; // 0xbc
    i32 i5c; // 0xc0
    u8 padc4[0x4];
    i32 i64;        // 0xc8
    i32 i68;        // 0xcc
    i32 i6c;        // 0xd0
    i32 i70;        // 0xd4
    nuvec_s v74[4]; // 0xd8
    u8 pad108[0x48];
    f32 fec; // 0x150
    f32 ff0; // 0x154
    f32 ff4; // 0x158
    u8 pad15c[0x4];
    f32 ffc;      // 0x160
    f32 f100;     // 0x164
    f32 f104;     // 0x168
    u32 flags108; // 0x16c
    i16 s10c;     // 0x170
    u8 pad172[0x2];
    i16 s110;     // 0x174
    i16 s112;     // 0x176
    nuvec_s v114; // 0x178
    f32 f120;     // 0x184
    i16 s124;     // 0x188
    i16 sfx126;   // 0x18a
    i16 s128;     // 0x18c
    i16 sfx12a;   // 0x18e
    u8 pad190;
    char b12d; // 0x191
    u8 pad192;
    u8 b12f;  // 0x193
    u8 b130;  // 0x194
    u8 shots; // 0x195
    u8 pad196[0x2];
    i16 s134; // 0x198
    u8 pad19a[0x2];
    i16 sfx138;      // 0x19c
    u16 b0 : 1;      // 0x19e
    u16 active : 1;  // 0x19e
    u16 visible : 1; // 0x19e
    u16 b3 : 1;      // 0x19e
    u16 b4 : 1;      // 0x19e
    u16 b5 : 1;      // 0x19e
    u16 b6 : 1;      // 0x19e
    u16 b7 : 1;      // 0x19e
    u16 b8 : 1;      // 0x19e
    u16 b9 : 1;      // 0x19e
    u16 b10 : 1;     // 0x19e
    u16 b11 : 1;     // 0x19e
    u16 b12 : 1;     // 0x19e
    u16 b13 : 1;     // 0x19e
} GIZTURRET_s;

i32 GizTurretPointWithinBounds(GIZTURRET_s *turret, nuvec_s *position) {
    nuvec_s local;
    if (turret->flags108 & 1) {
        NuVecSub(&local, position, &turret->v30);
        NuVecRotateY(&local, &local, -(u16)turret->s134);
        if (local.x > turret->v48.x) {
            return 0;
        }
        if (local.x < -turret->v48.x) {
            return 0;
        }
        if (local.y > turret->v48.y) {
            return 0;
        }
        if (local.y < 0.0f) {
            return 0;
        }
        if (local.z > turret->v48.z) {
            return 0;
        }
        if (local.z < -turret->v48.z) {
            return 0;
        }
    }
    return 1;
}
