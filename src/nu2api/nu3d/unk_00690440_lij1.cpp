// from lij1 nu2api/nu3d/nudeferredfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
i32 NuFileWriteInt(i32 file, i32 value);
u32 NuFileWriteUnsignedInt(i32 file, u32 value);
i32 NuFileWriteUnsignedShort(i32 file, u16 value);

struct Unk708e10Data {
    u32 a, b, c;          // 0x0
    u16 d, e;             // 0xc
    u32 f, g, h, i, j, k; // 0x10
};

void Unk_WriteHeader(i32 file, Unk708e10Data *s) {
    NuFileWriteUnsignedInt(file, s->a);
    NuFileWriteUnsignedInt(file, s->b);
    NuFileWriteUnsignedInt(file, s->c);
    NuFileWriteUnsignedShort(file, s->d);
    NuFileWriteUnsignedShort(file, s->e);
    NuFileWriteUnsignedInt(file, s->f);
    NuFileWriteUnsignedInt(file, s->g);
    NuFileWriteUnsignedInt(file, s->h);
    NuFileWriteUnsignedInt(file, s->i);
    NuFileWriteUnsignedInt(file, s->j);
    NuFileWriteUnsignedInt(file, s->k);
}

void FUN_006904c0(i32 file, u32 *values) {
    NuFileWriteInt(file, values[0]);
    NuFileWriteInt(file, values[1]);
    NuFileWriteInt(file, values[2]);
    NuFileWriteInt(file, values[3]);
}

void FUN_006904f0(i32 file, u32 *header) {
    NuFileWriteInt(file, header[0]);
    NuFileWriteInt(file, header[1]);
    NuFileWriteInt(file, header[2]);
    NuFileWriteInt(file, header[3]);
    NuFileWriteInt(file, header[4]);
    NuFileWriteInt(file, header[5]);
    NuFileWriteInt(file, header[6]);
    NuFileWriteInt(file, header[7]);
    NuFileWriteInt(file, header[8]);
    NuFileWriteInt(file, header[9]);
    NuFileWriteInt(file, header[10]);
    NuFileWriteInt(file, header[11]);
    NuFileWriteInt(file, header[12]);
    NuFileWriteInt(file, header[13]);
}

i32 NuFileWriteShort(i32 file, i16 value);

struct Unk708f60Data {
    i32 i[12];                    // 0x0
    u16 left, top, right, bottom; // 0x30
};

void Unk_WriteBody(i32 file, Unk708f60Data *d) {
    NuFileWriteInt(file, d->i[0]);
    NuFileWriteInt(file, d->i[1]);
    NuFileWriteInt(file, d->i[2]);
    NuFileWriteInt(file, d->i[3]);
    NuFileWriteInt(file, d->i[4]);
    NuFileWriteInt(file, d->i[5]);
    NuFileWriteInt(file, d->i[6]);
    NuFileWriteInt(file, d->i[7]);
    NuFileWriteInt(file, d->i[8]);
    NuFileWriteInt(file, d->i[9]);
    NuFileWriteInt(file, d->i[10]);
    NuFileWriteInt(file, d->i[11]);
    NuFileWriteShort(file, d->left);
    NuFileWriteShort(file, d->top);
    NuFileWriteShort(file, d->right);
    NuFileWriteShort(file, d->bottom);
}
