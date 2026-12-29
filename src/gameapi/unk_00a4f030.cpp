// from lij1 gameapi/unk_0057a8f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct PARTTYPE_s {
    u8 pad00[0xb2];
    i8 page; // 0xb2
    u8 padb3[0xe5];
};

extern PARTTYPE_s part_types[128];
extern i32 g_unk0109b3bc;
extern i32 part_emits_used;
extern i32 g_unk010937f0[8];
extern i32 edpart_page_stop[8];
extern i32 g_unk010763f8[32];
extern i32 g_unk01093f60[32];

struct PARTEMIT_s {
    u8 pad00[0x26];
    char page; // 0x26
    u8 pad27[0x45];
};

extern PARTEMIT_s part_slots[40];
void KillPartsByScene(void *scene);
void KillPartsByScene(i32 a);

void FUN_00a4f030(char page) {
    i32 pg = page;
    if (edpart_page_stop[pg] != 0) {
        edpart_page_stop[pg] = 0;
    }
    char *p = (char *)part_types;
    while ((i32)p < (i32)&part_types[128]) {
        if (p[0xba] == page && p[0] != 0) {
            p[0] = 0;
            *(i16 *)(p + 0x90) = -1;
            g_unk0109b3bc--;
        }
        p += 0x1bc;
    }
    char *s = (char *)part_slots;
    while ((i32)s < (i32)&part_slots[40]) {
        if (s[0x26] == page && *(i32 *)s != -1) {
            *(i32 *)s = -1;
            part_emits_used--;
        }
        s += 0xf0;
    }
    for (i32 i = 0; i < 32; i++) {
        if (g_unk010763f8[i] == pg) {
            KillPartsByScene(g_unk01093f60[i]);
            g_unk01093f60[i] = 0;
            g_unk010763f8[i] = -1;
        }
    }
    g_unk010937f0[pg] = 0;
}
