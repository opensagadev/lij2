// from lij1 gameapi/menu_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
struct PrimMtl;

struct Unk029dde20 {
    u8 pad00[0xc];
    u32 colour; // 0xc
    u8 pad10[0x8];
};

extern u8 lij1_var_029ddd03;
extern struct Unk029dde20 **lij1_var_029dde20;
extern i32 NuPrimCSPos;
extern i32 NuPrimCoordSystemStack[];
void NuPrimSetCoordinateSystem(i32 cs);

static void NuPrim2DAddCLR(u32 c) {
    if (lij1_var_029ddd03) {
        (*lij1_var_029dde20)->colour = ((c >> 4) & 0xff) + ((c & 0xff) << 4) + (c & 0xff000000) + (c & 0xff00);
    } else {
        (*lij1_var_029dde20)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) + ((c >> 17) & 0x7f) + (c & 0xff000000);
    }
}

static void NuPrimPushCoordSystemInline(i32 cs) {
    NuPrimCSPos++;
    NuPrimSetCoordinateSystem(cs);
}

static void NuPrimPopCoordSystemInline(void) {
    NuPrimCSPos--;
    NuPrimSetCoordinateSystem(NuPrimCoordSystemStack[NuPrimCSPos]);
}

struct numtl_s;

typedef struct numtl_s {
    u8 pad00[0x2c4];
} NUMTL;

extern NUMTL *MenuFadeMtl;
i32 FUN_009aac00(void);
struct PrimMtl;
void FUN_006d4900(u32 primitive_type, u32 vertex_format, PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
extern i32 MenuMemCardFade;

void MenuDrawMemCardFade(void) {
    if (FUN_009aac00()) {
        if (MenuMemCardFade < 0x80) {
            MenuMemCardFade += 8;
        }
    } else if (MenuMemCardFade > 0) {
        MenuMemCardFade -= 5;
    }
    if (MenuMemCardFade > 0) {
        NuPrimPushCoordSystemInline(2);
        FUN_006d4900(0x4, 5, (PrimMtl *)MenuFadeMtl);
        NuPrim2DAddCLR(MenuMemCardFade << 24);
        NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
        NuPrim2DAddCLR(MenuMemCardFade << 24);
        NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
        NuPrimFlushCount();
        NuPrimPopCoordSystemInline();
    }
}
