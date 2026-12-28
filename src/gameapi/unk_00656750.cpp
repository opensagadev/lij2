// from lb1 gameapi/unk_00656750.cpp

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
i32 g_unk00ed1520 = 1;

struct Obj00916960 {
    char pad0[1];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 2;
    char pad2[0x3d0 - 2];
    f32 f3d0;
    f32 f3d4;

    void Set(i32 unused, i32 randomise, i32 flag);
};

struct ParticleView {
    u8 b0;
    u8 flags;
    char pad2[0x3c6];
    f32 f3c8;
    char pad3cc[4];
    f32 f3d0;
    f32 f3d4;
    f32 f3d8;
    void Init(i32 flag, i32 bit);
    void Update();
    void SetFlag10(i32 on);
};

struct Pick00916840 {
    char pad0[2];
    char n;
    char pad3[5];
    char slots[1][12];
    char *Pick();
};

char *Pick00916840::Pick() {
    if (n == 0) {
        return 0;
    }
    return slots[(int)(NuRandFloat() * n)];
}

void ParticleView::Init(i32 flag, i32 bit) {
    g_unk00ed1520 = 1;
    u8 r = (u8)(NuRandFloat() * -3.0);
    flags |= 1;
    b0 = (u8)(3 - r);
    if (flag != 0) {
        f32 v = (f32)(NuRandFloat() + 1.5);
        flags |= 8;
        f3d0 = v;
        f3d4 = v;
    }
    flags = (flags & 0xdb) | ((bit & 1) << 5);
}

void Obj00916960::Set(i32 unused, i32 randomise, i32 flag) {
    f0 = 1;
    g_unk00ed1520 = 1;
    if (randomise) {
        f32 r = (f32)(NuRandFloat() + 3.5);
        f3 = 1;
        f3d0 = r;
        f3d4 = r;
    }
    f2 = 0;
    f5 = flag;
}

extern f32 FRAMETIME;

void ParticleView::Update() {
    if ((flags & 0x10) && b0 == 0) {
        if (f3c8 <= 0.0f && f3d0 <= 0.0f) {
            if (f3d8 <= 0.0f) {
                f3d8 = (f32)(NuRandFloat() * 10.0 + 5.0);
            } else {
                f32 t = f3d8 - FRAMETIME;
                f3d8 = t;
                if (t <= 0.0f) {
                    Init(0, 0);
                }
            }
        }
    }
}
