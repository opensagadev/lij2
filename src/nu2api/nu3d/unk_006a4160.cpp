// from lij1 nu2api/nu3d/unk_00701d50.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <float.h>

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

struct numtx_s;
typedef struct numtx_s NUMTX;
extern NUMTX g_unk010495f0;

struct Unk00586900Obj {
    void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};

struct Unk005868d0Obj {
    void Fn();
};

Unk00586900Obj *FUN_00679dc0(i32 key);
extern i32 g_unk00fd64a4;
extern i32 g_unk00fda670;
extern f32 g_unk00fdf980[16];
extern i32 lij1_var_00869690;

struct Unk00701d50Obj {
    u8 pad00[0x10];
    i32 count; // 0x10
    u8 pad14[0x1c];
    void *buf30[2]; // 0x30
    u8 pad38[0x4];
    i32 f3c; // 0x3c
    u8 pad40[0x4];
    void *f44; // 0x44
    u8 pad48[0x2c];
    u32 flags74;                // 0x74
    struct Unk00701d50Src *p78; // 0x78
};

struct Unk00701d50Src {
    u8 pad00[0x12c];
    void *f12c; // 0x12c
};

void FUN_006a4160(Unk00701d50Obj *obj) {
    __declspec(align(16)) f32 m[16];
    i32 n;
    i32 sz;
    Unk00586900Obj *o;

    if (g_unk00fd64a4 != 0) {
        g_unk00fdf980[0] = 5.0f;
        g_unk00fdf980[1] = 5.0f;
        g_unk00fdf980[2] = -10.0f;
        g_unk00fdf980[3] = 1.0f;
        g_unk00fdf980[4] = -5.0f;
        g_unk00fdf980[6] = -5.0f;
        g_unk00fdf980[8] = -5.0f;
        g_unk00fdf980[9] = -5.0f;
        g_unk00fdf980[10] = -5.0f;
        g_unk00fdf980[13] = -5.0f;
        g_unk00fdf980[5] = 5.0f;
        g_unk00fdf980[12] = 5.0f;
        g_unk00fdf980[7] = 1.0f;
        g_unk00fdf980[11] = 1.0f;
        g_unk00fdf980[15] = 1.0f;
        g_unk00fdf980[14] = -10.0f;
        n = (obj->count + 7) / 8;
        sz = (((obj->count + 7) / 8) * 2 + 0xf) & ~0xf;
        {
            f32 *s = (f32 *)&g_unk010495f0;
            m[0] = s[0];
            m[1] = s[1];
            m[2] = s[2];
            m[3] = s[3];
            m[4] = s[4];
            m[5] = s[5];
            m[6] = s[6];
            m[7] = s[7];
            m[8] = s[8];
            m[9] = s[9];
            m[10] = s[10];
            m[11] = s[11];
            m[12] = s[12];
            m[13] = s[13];
            m[14] = s[14];
            m[15] = s[15];
        }
        o = FUN_00679dc0(g_unk00fda670);
        o->Add((i32)obj->buf30[(obj->flags74 >> 15) & 1], sz, 0, &obj->f3c, 4, 1, 1);
        o->Add((i32)obj->p78->f12c, n, 0, &obj->count, 4, 1, 0);
        o->Add((i32)obj->f44, obj->f3c << 5, 0x100, &m, 0x40, 1, 0);
        o->Add((i32)g_unk00fdf980, 0x40, 0, &lij1_var_00869690, 4, 1, 0);
        ((Unk005868d0Obj *)o)->Fn();
    }
}
