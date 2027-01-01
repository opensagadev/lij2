// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>

inline void *operator new(size_t sz, char **cur) {
    u32 p = ((u32)*cur + 15) & ~15;
    *cur = (char *)(p + sz);
    return (void *)p;
}

inline void *operator new(size_t, void *p) {
    return p;
}

struct Unk00710350 {
    u8 pad00[0x180];
    char sub[6][0x2d0]; // 0x180
    Unk00710350 *Init();
};

struct Unk0070ed90 {
    void Init();
};

Unk00710350 *Unk00710350::Init() {
    char *p = sub[0];
    for (int i = 5; i >= 0; i--) {
        ((Unk0070ed90 *)p)->Init();
        p += 0xc;
    }
    return this;
}
