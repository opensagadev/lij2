// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>

struct NuDataPortManager {
    int registerPort(char const *, void *);
};

struct Unk734c60Entry {
    i32 a, b, count;
};

struct Unk70aa90Table {
    i32 FUN_006d9ae0(const char *p0, i32 p1) {
        return (i32)((NuDataPortManager *)this)->registerPort((char const *)p0, (void *)p1);
    }
};

struct Unk70aa90Holder {
    i32 idx;                 // 0x0
    Unk734c60Entry *entries; // 0x4
    void Set(const char *name, i32 value, Unk70aa90Table *table);
    void Set2(const char *name, i32 value, Unk70aa90Table *table);
};

void Unk70aa90Holder::Set(const char *name, i32 value, Unk70aa90Table *table) {
    if (idx >= 0) {
        Unk734c60Entry *e = &entries[idx];
        e->count--;
        e = entries + idx;
    }
    entries = (Unk734c60Entry *)table;
    idx = table->FUN_006d9ae0(name, value);
}

void Unk70aa90Holder::Set2(const char *name, i32 value, Unk70aa90Table *table) {
    if (idx >= 0) {
        Unk734c60Entry *e = &entries[idx];
        e->count--;
        e = entries + idx;
    }
    entries = (Unk734c60Entry *)table;
    idx = table->FUN_006d9ae0(name, value);
}
