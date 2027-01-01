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

struct Unk006d30f0Tag {
    char c;
};

unsigned int *CopyPairs(unsigned int *, unsigned int *, unsigned int *);
typedef u32 *(*CopyPairs_fn)(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat, Unk006d30f0Tag t);

unsigned int *CopyPairs2(unsigned int *, unsigned int *, unsigned int *);
typedef u32 *(*CopyPairs2_fn)(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat, Unk006d30f0Tag t);

static inline Unk006fbCat Unk006fbMoveCat(u32 *const &) {
    Unk006fbCat cat;
    return cat;
}

static inline u32 *Unk006fbUninitCopy(u32 *first, u32 *last, u32 *dest, void *al) {
    Unk006d30f0Tag t;
    t.c = 0;
    return ((CopyPairs_fn)CopyPairs)(first, last, dest, al, Unk006fbPtrCat(), t);
}

static inline u32 *Unk006fbUninitMove(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat) {
    return Unk006fbUninitCopy(first, last, dest, al);
}

static inline u32 *Unk006fbUninitCopy2(u32 *first, u32 *last, u32 *dest, void *al) {
    Unk006d30f0Tag t;
    t.c = 0;
    return ((CopyPairs2_fn)CopyPairs2)(first, last, dest, al, Unk006fbPtrCat(), t);
}

static inline u32 *Unk006fbUninitMove2(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat) {
    return Unk006fbUninitCopy2(first, last, dest, al);
}

u32 *FUN_006b1e40(u32 *first, u32 *last, u32 *dest, void *al) {
    return Unk006fbUninitMove(first, last, dest, al, Unk006fbMoveCat(dest));
}

u32 *FUN_006b1e10(u32 *first, u32 *last, u32 *dest, void *al) {
    return Unk006fbUninitMove2(first, last, dest, al, Unk006fbMoveCat(dest));
}
