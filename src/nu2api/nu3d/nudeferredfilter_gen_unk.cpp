// from lb1 nu2api/nu3d/nudeferredfilter_gen_unk.cpp

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../numath/numtx.h"
#include "pc/devicestatecache_unk.h"
#include "pc/pc_types.h"
i32 NuFileWriteInt(i32 file, i32 value);

u32 NuFileWriteUnsignedInt(i32 file, u32 value);

u32 NuFileWriteUnsignedInt(i32 file, u32 value);

i32 NuFileWriteUnsignedShort(i32 file, u16 value);

struct Unk708e10Data {
    u32 a, b, c;
    u16 d, e;
    u32 f, g, h, i, j, k;
};

static void Unk_WriteHeader(i32 file, Unk708e10Data *s) {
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

static void FUN_006904f0(i32 file, u32 *header) {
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
    i32 i[12];
    u16 left, top, right, bottom;
};

static void Unk_WriteBody(i32 file, Unk708f60Data *d) {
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

#include <stdio.h>
