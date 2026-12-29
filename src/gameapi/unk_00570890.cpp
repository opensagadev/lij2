// from lij1 gameapi/saveload_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
extern i32 MenuA;
extern f32 MenuTextScale;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);

void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha);

extern unsigned short *g_txt_PC_FAILEDTOSAVE;

void FUN_00570890(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((*(char **)&g_txt_PC_FAILEDTOSAVE), 0.0f, 0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB,
                    1.5f, 2, NULL, 0, MenuA);
}
