// from lij1 legogame/pc/d3dCore.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d9.h>
extern i32 g_unk00eb5230;

struct CD3DCoreRes {
    u8 pad00[0x15c];
    i32 f160; // 0x15c
    u8 pad160[0x4ac];
    u8 f634; // 0x60c
    u8 pad60d[0x1b];
    i32 f620; // 0x628
    u8 pad62c[0x10];
    i32 f638; // 0x63c
    u8 pad640[0x3a];
    u8 f676; // 0x67a
    u8 pad67b;
    i32 f678; // 0x67c
    u8 f67c;  // 0x680
    u8 pad681[0x3];
    i32 f680; // 0x684
    u16 f684; // 0x688
    u8 pad68a[0x2];
    i32 f688; // 0x68c
    u8 pad690[0x3c];
    u16 f71c; // 0x6cc
    void SaveSettings();
    u8 pad6ce[0x2];
};

void CD3DCoreRes::SaveSettings() {
    f676 = f160 == 1;
    f678 = f620;
    f67c = f634;
    f680 = f638;
    f684 = f71c;
    f688 = g_unk00eb5230;
}
