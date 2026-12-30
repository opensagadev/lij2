// from lij1 gameapi/unk_005ca4a0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef struct GIZMO_s GIZMO;
struct nuvec_s;
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

typedef struct LEDGETYPE_s {
    u8 pad00[0xa];
    char code; // 0xa
    u8 pad0b;
    nuvec_s v0c; // 0xc
    nuvec_s v18; // 0x18
    u8 pad24[0x1c];
} LEDGETYPE;

typedef struct LEDGE_s {
    u8 pad00[0x8 - 0x0];
    nuvec_s position;
    u8 pad14[0x4a - 0x14];
    u16 angle;
    u8 pad4c[0x88 - 0x4c];
    nuvec_s min;
    // 0x88
    nuvec_s max;
    u8 pada0[0xb9 - 0xa0];
    // 0xbb
    u8 type;
    char code;
    // 0xba
    u8 active : 1;
    // 0xbb
    u8 visible : 1;
    u8 padbc[0xc2 - 0xbc];
    u16 turn;
    u8 padc4[0xc8 - 0xc4];
} LEDGE;

extern LEDGETYPE LedgeTypes[8];

void Ledge_Reset(LEDGE *ledge) {
    nuvec_s v;
    i32 i;
    for (i = 0; i < 8; i++) {
        if (ledge->code == LedgeTypes[i].code) {
            ledge->type = i;
            break;
        }
    }
    if (i == 8) {
        ledge->type = 2;
        ledge->code = LedgeTypes[2].code;
    }
    ledge->min.x = ledge->min.y = ledge->min.z = 999.0f;
    ledge->max.x = ledge->max.y = ledge->max.z = -999.0f;
    for (i = 0; i < 2; i++) {
        NuVecRotateY(&v, i == 0 ? &LedgeTypes[ledge->type].v0c : &LedgeTypes[ledge->type].v18, ledge->angle);
        if (v.x < ledge->min.x) {
            ledge->min.x = v.x;
        }
        if (v.x > ledge->max.x) {
            ledge->max.x = v.x;
        }
        if (v.y < ledge->min.y) {
            ledge->min.y = v.y;
        }
        if (v.y > ledge->max.y) {
            ledge->max.y = v.y;
        }
        if (v.z < ledge->min.z) {
            ledge->min.z = v.z;
        }
        if (v.z > ledge->max.z) {
            ledge->max.z = v.z;
        }
    }
    ledge->min.x -= 0.05f;
    ledge->min.y -= 0.05f;
    ledge->min.z -= 0.05f;
    ledge->max.x += 0.05f;
    ledge->max.y += 0.05f;
    ledge->max.z += 0.05f;
    NuVecAdd(&ledge->min, &ledge->min, &ledge->position);
    NuVecAdd(&ledge->max, &ledge->max, &ledge->position);
    ledge->active = 1;
    ledge->visible = 1;
    ledge->turn = 0;
}

struct Unk5cad10Obj {
    u8 pad00[0x14];
    f32 f5c; // 0x14
    u8 pad18[0x4];
    f32 f64; // 0x1c
    u8 pad20[0x210c];
    f32 f1dc; // 0x212c
};

struct Unk5e0970Cam {
    u8 pad00[0x208];
    i32 angle; // 0x208
};

extern struct GAMECAMERA_s *GameCam;
extern f32 g_unk00ecf684;

struct Unk5e1e80 {
    u8 pad00[0x7d0];
    f32 f958, f95c, f960; // 0x7d0
    u8 pad7dc[0x1568];
    f32 o1440, o1444, o1448; // 0x1d44
    u8 pad1d50[0x394];
    f32 f190, f194, f198; // 0x20e4
};

i32 FUN_008d5320(Unk5e1e80 *p) {
    p->o1440 = (f32)((p->f958 - p->f190) * 20.0);
    p->o1444 = (f32)((p->f95c - p->f194) * 20.0);
    p->o1448 = (f32)((p->f960 - p->f198) * 20.0);
    return 3;
}

i32 Ledge_LateralMiss(nuvec_s *pos, Unk5cad10Obj *obj) {
    nuvec_s v;
    v.x = pos->x - obj->f5c;
    v.z = pos->z - obj->f64;
    NuVecRotateY(&v, &v, -(*(Unk5e0970Cam **)&GameCam)->angle);
    f32 a = v.x;
    u32 bits = *(u32 *)&a;
    bits &= 0x7fffffff;
    a = *(f32 *)&bits;
    if (a > obj->f1dc * g_unk00ecf684) {
        return 1;
    }
    return 0;
}
