// from lij1 gameapi/unk_0057a8f0.cpp

#include "../nu2api/nucore/common.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct PART_s;

struct PART_s {
    u8 pad00[0x250];
};

struct PartX;

struct PartX {
    u8 pad00[0x10c];

    union {
        u32 flags; // 0x10c

        struct {
            u32 : 10;
            u32 ignore_terrain : 1; // 0x10c:10
            u32 : 8;
            u32 record_platform_impact : 1; // 0x10c:19
            u32 : 12;
        };
    };

    u8 pad110[0x38];

    union {
        u32 active; // 0x148

        struct {
            u32 : 1;
            u32 stopped : 1;        // 0x148:1
            u32 impact_pending : 1; // 0x148:2
            u32 : 1;
            u32 impact_on_platform : 1; // 0x148:4
            u32 : 27;
        };
    };

    u8 pad14c[0x104];
};

struct PARTTYPE_s {
    u8 pad00[0x90];
    i16 effect_ids[8];  // 0x90
    i8 effect_pages[8]; // 0xa0
    u8 pada8[0x114];
};

struct PART_EMIT {
    u8 pad00[0xc];
    i32 effect_id; // 0xc
    u8 pad10[0xe0];
};

extern PART_s *Part;
extern i32 MAXPARTS;
extern i32 lij1_var_0093226c;

union PartVariPtr {
    u32 addr;
    void *void_ptr;
};

extern PARTTYPE_s part_types[128];
extern PART_EMIT part_emits[40];
extern i32 g_unk0109b3bc;
extern i32 part_emits_used;
extern i32 g_unk010937f0[8];
extern i32 edpart_page_stop[8];
extern i32 g_unk010763f8[32];
extern i32 g_unk01093f60[32];
extern i32 lij1_var_00a30ce8;

void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end) {
    i32 i;
    i32 j;
    MAXPARTS = count;
    buffer->addr = (buffer->addr + 15) & ~(u32)15;
    Part = (PART_s *)buffer->void_ptr;
    buffer->addr += MAXPARTS * sizeof(PartX);
    if (Part != NULL) {
        memset(Part, 0, MAXPARTS * sizeof(PartX));
    }
    lij1_var_0093226c = 0;
    memset(part_types, 0, sizeof(part_types));
    for (i = 0; i < 128; ++i) {
        for (j = 0; j < 8; ++j) {
            part_types[i].effect_ids[j] = -1;
            part_types[i].effect_pages[j] = -1;
        }
    }
    g_unk0109b3bc = 0;
    memset(part_emits, 0, sizeof(part_emits));
    for (i = 0; i < 40; ++i) {
        part_emits[i].effect_id = -1;
    }
    for (i = 0; i < 32; ++i) {
        g_unk010763f8[i] = -1;
    }
    part_emits_used = 0;
    for (i = 0; i < 8; ++i) {
        g_unk010937f0[i] = 0;
        edpart_page_stop[i] = 0;
    }
    for (i = 0; i < 32; ++i) {
        g_unk01093f60[i] = 0;
    }
    lij1_var_00a30ce8 = 0;
}
