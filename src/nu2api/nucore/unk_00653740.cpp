// from lij1 nu2api/nucore/nupad_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>
struct VirtualStackAllocator;

struct VirtualStackAllocator {
    void TakeFrom(struct VirtualStackAllocator &, unsigned int);
};

struct NuPadUnk006ae2e0 {
    unsigned char b0;
    unsigned char pad[3];
    int i4;
    int i8;
    int ic;

    NuPadUnk006ae2e0 *Clear();
    NuPadUnk006ae2e0(int start, int length);
    NuPadUnk006ae2e0(int *pool, int size);
    NuPadUnk006ae2e0(int size);
    ~NuPadUnk006ae2e0();

    void SetPool(int *p0, int p1) {
        ((VirtualStackAllocator *)this)->TakeFrom((struct VirtualStackAllocator &)p0, (unsigned int)p1);
    }
};

NuPadUnk006ae2e0::NuPadUnk006ae2e0(int start, int length) {
    i4 = start;
    ic = start;
    b0 = 0;
    i8 = start + length;
}

NuPadUnk006ae2e0::NuPadUnk006ae2e0(int *pool, int size) {
    b0 = 0;
    i4 = 0;
    i8 = 0;
    ic = 0;
    SetPool(pool, size);
}
