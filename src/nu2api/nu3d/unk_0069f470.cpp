// from lij1 nu2api/nu3d/unk_006d2240.cpp

#include "../../nu2api/nucore/common.h"
#include <stdexcept>
#include <xutility>
#include <stdarg.h>
#include <vector>

struct Unk006fbCat {};

static inline Unk006fbCat Unk006fbPtrCat() {
    Unk006fbCat cat;
    return cat;
}

struct Unk006d2f90Tag {
    char c;
};

void FillPairs(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat, Unk006d2f90Tag t);
void FillPairs2(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat, Unk006d2f90Tag t);

void FUN_0069f4a0(u32 *dest, u32 count, u32 *src, void *al) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs(dest, count, src, al, Unk006fbPtrCat(), t);
}

void FUN_0069f470(u32 *dest, u32 count, u32 *src, void *al) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs2(dest, count, src, al, Unk006fbPtrCat(), t);
}
