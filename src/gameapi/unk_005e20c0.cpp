// from lb1 gameapi/unk_005e20c0.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "ai/aisys_alloc.h"
#include "emptystring_unk.h"
#include <string.h>
i32 g_unkac74ec = 0;

struct Unk5e22c0Inner {
    i32 id;
    char pad[8];
    u8 b0c;
    u8 b0d;
};

struct Unk5e22c0 {
    u8 pad00[0x20c - 0x0];
    i32 f3ec;
    u8 f3f0;
    u8 pad211[0x1ef4 - 0x211];
    Unk5e22c0Inner *inner;
};

struct Unk5e2220Entry {
    i32 id;

    union {
        char pad[8];
        i32 target;
    };

    u8 b0c;
    u8 b0d;
    char pad0e[6];
};

struct Unk5e2220Table {
    i16 f0;
    i16 count;
    Unk5e2220Entry *entries;
};

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8);

struct Unk5e20e0Buf {
    u16 count;
    void *data;
};

Unk5e20e0Buf *FUN_0092c860(void *cursor, void *end, i32 n) {
    Unk5e20e0Buf *b = 0;
    if (n != 0) {
        b = (Unk5e20e0Buf *)AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, 8);
        if (b != 0) {
            b->data = AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, n * 20);
            if (b->data != 0) {
                b->count = (u16)n;
            }
        }
    }
    return b;
}

struct Unk5e2130Buf {
    unsigned short pad0;
    short count;
    void *data;
};

struct WORLDINFO_s;

void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, Unk5e2130Buf *b) {
    if (b != 0) {
        if (b->count != 0) {
            memset(b->data, 0, b->count * 20);
            b->count = 0;
        }
        if ((*(void (*(*))(void *)) & g_unkac74ec) != 0) {
            (*(void (*(*))(void *)) & g_unkac74ec)(ctx);
        }
    }
}

struct Ai445Entry *FUN_0092c9a0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, i16 b, Unk5e2220Cb cb) {
    if (b < 0) {
        return 0;
    }
    Unk5e22c0 *p = (Unk5e22c0 *)p_;
    if (id == 0 && p != 0) {
        id = p->f3ec;
        a = p->f3f0;
    }
    if (t != 0 && id != 0) {
        Unk5e2220Entry *e = t->entries;
        for (i32 i = 0; i < t->count; i++, e++) {
            if (e->id == id && (e->b0c == 0xff || e->b0c == a) && b == *(i16 *)((u8 *)e + 0xe)) {
                if (cb == 0 || !cb(e, p, id, a, b)) {
                    return (struct Ai445Entry *)e;
                }
            }
        }
    }
    return 0;
}

i32 FUN_0092ca50(struct Ai445Obj *p_, i16 v) {
    Unk5e22c0 *p = (Unk5e22c0 *)p_;
    Unk5e22c0Inner *in = p->inner;
    if (in != 0 && v >= 0 && p->f3ec == in->id && (in->b0c == 0xff || p->f3f0 == in->b0c)) {
        return v == *(i16 *)((u8 *)in + 0xe);
    }
    return 0;
}
