// from lb1 gameapi/unk_005d5590.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
i32 NuStrCpy(char *dst, const char *src);
int NuStrNCpy(char *dst, const char *src, int n);

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct nuvec_s NUVEC;

typedef struct DETONATOR_s {
    u8 pad00[0x60];
} DETONATOR_s;

typedef struct DETONATORTYPE_s {
    f32 f00;     // 0x0
    f32 f04;     // 0x4
    i16 u08;     // 0x8
    i16 u0a;     // 0xa
    i16 light;   // 0xc
    i16 u0e;     // 0xe
    nuvec_s v10; // 0x10
    u8 pad1c[0x2];
    i16 u1e;         // 0x1e
    i16 u20;         // 0x20
    i16 u22;         // 0x22
    i16 u24;         // 0x24
    i16 u26;         // 0x26
    i16 u28;         // 0x28
    i16 u2a;         // 0x2a
    char name[0x10]; // 0x2c
    void *callback;  // 0x3c
} DETONATORTYPE;

typedef struct DETONATORSYS_s {
    u8 pad00[0x80];
    DETONATOR_s *detonators; // 0x80
    DETONATORTYPE bombs[3];  // 0x84
    u8 count;                // 0x144
    u8 bomb_count;           // 0x145
    u8 pad146[0x2];
    i16 param_c8;                             // 0x148
    i16 param_ca;                             // 0x14a
    i16 param_cc;                             // 0x14c
    i16 param_ce;                             // 0x14e
    void (*callback)(DETONATOR_s *, float &); // 0x150
} DETONATORSYS_s;

extern DETONATORSYS_s *Detonator;

u16 DetonatorSys_RegisterType(DETONATORTYPE *type) {
    if (Detonator != 0 && Detonator->bomb_count < 5) {
        Detonator->bombs[Detonator->bomb_count].u08 = type->u08;
        Detonator->bombs[Detonator->bomb_count].f00 = type->f00;
        Detonator->bombs[Detonator->bomb_count].f04 = type->f04;
        Detonator->bombs[Detonator->bomb_count].u0a = type->u0a;
        Detonator->bombs[Detonator->bomb_count].light = type->light;
        Detonator->bombs[Detonator->bomb_count].u0e = type->u0e;
        Detonator->bombs[Detonator->bomb_count].v10 = type->v10;
        Detonator->bombs[Detonator->bomb_count].u28 = type->u28;
        Detonator->bombs[Detonator->bomb_count].u2a = type->u2a;
        if (type->name[0] != 0) {
            NuStrNCpy(Detonator->bombs[Detonator->bomb_count].name, type->name, 16);
        } else {
            NuStrCpy(Detonator->bombs[Detonator->bomb_count].name, "default");
        }
        Detonator->bombs[Detonator->bomb_count].u1e = type->u1e;
        Detonator->bombs[Detonator->bomb_count].u20 = type->u20;
        Detonator->bombs[Detonator->bomb_count].u22 = type->u22;
        Detonator->bombs[Detonator->bomb_count].u24 = type->u24;
        Detonator->bombs[Detonator->bomb_count].u26 = type->u26;
        Detonator->bombs[Detonator->bomb_count].callback = type->callback;
        Detonator->bomb_count++;
        return Detonator->bomb_count - 1;
    }
    return 0xffff;
}

void DetonatorSys_Init(int count, int a, int b, int c, int d, variptr_u *buf, variptr_u end) {
    if (count < 1) {
        return;
    }
    buf->addr = (buf->addr + 3) & ~3;
    Detonator = (DETONATORSYS_s *)buf->addr;
    buf->addr = (buf->addr + sizeof(DETONATORSYS_s) + 3) & ~3;
    Detonator->detonators = (DETONATOR_s *)buf->addr;
    Detonator->count = count;
    Detonator->param_c8 = a;
    Detonator->param_ca = b;
    Detonator->param_cc = c;
    Detonator->param_ce = d;
    buf->addr += count * sizeof(DETONATOR_s);
}

DETONATOR_s *DetonatorSys_GetList(int *count) {
    if (Detonator != 0) {
        if (count != 0) {
            *count = Detonator->count;
        }
        return *(DETONATOR_s **)Detonator;
    }
    if (count != 0) {
        *count = 0;
    }
    return 0;
}
