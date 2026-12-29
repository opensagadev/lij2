// from lij1 legoapi/gizmopickups_00617d50.cpp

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
struct PART;
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

void NuMtxSetRotationY(NUMTX *matrix, NUANG angle);
void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void PartUpdate_Heart(struct PART *part);
extern f32 FRAMETIME;
struct nuvec_s;
extern f32 FRAMETIME;

struct Unk00617d50Obj {
    u8 pad00[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0x116];
    u16 s13e; // 0x152
};

void PartUpdate_Heart(Unk00617d50Obj *o) {
    nuvec_s pos = o->pos;
    o->s13e = (u16)(i32)((f64)o->s13e + FRAMETIME * 16384.0);
    NuMtxSetRotationY((numtx_s *)o, o->s13e);
    NuMtxTranslate((numtx_s *)o, &pos);
}
