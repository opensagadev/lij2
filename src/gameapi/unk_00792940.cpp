// from lij1 gameapi/unk_0060d480.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
int qrand(void);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct nuvec_s;
extern i32 lij1_var_009c307c;
extern i32 g_unk01056e70;
extern unsigned char g_unk01056e5c;

void Tag_SetDone(char *obj) {
    if (*(u32 *)(obj + 0x4c) & 0x100) {
        if (g_unk01056e70 == 0) {
            g_unk01056e70 = 1;
        } else if (g_unk01056e70 == 1) {
            g_unk01056e70 = 2;
        }
    }
}

struct Unk006380a0Entry {
    void *src;      // 0x0
    nuvec_s pts[3]; // 0x4
    f32 r[3];       // 0x28
    f32 f34;        // 0x34
};

extern struct PolyjuiceIndy g_unk01056c70[];

struct Unk0060de50Src {
    u8 pad00[0x24 - 0x0];
    f32 f17c;
    u8 pad28[0x30 - 0x28];
    f32 f188;
    u8 pad34[0x80 - 0x34];
    f32 f80;
    u8 pad84[0x1ff8 - 0x84];
    f32 f88;
    u8 pad1ffc[0x20fc - 0x1ffc]; // 0x20f8
};

struct Unk0060de50Player {
    u8 pad00[0x6c];
    i8 b24c; // 0x6c
};

void FUN_00793190(Unk0060de50Src *s, Unk0060de50Player *p) {
    if ((*(i32 *)&g_unk01056e5c) & 2) {
        if (p->b24c == 0 || p->b24c == 1) {
            ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].src = s;
            ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].f34 = 0.0f;
            for (i32 i = 0; i < 3; i++) {
                ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].r[i] = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
                f32 r = ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].r[i];
                nuvec_s *pt = &((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].pts[i];
                pt->x = s->f80;
                pt->z = s->f88;
                f32 a = s->f17c;
                pt->y = a + (s->f188 - a) * r;
            }
        }
    }
}
