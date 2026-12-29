// from lij1 nu2api/nu3d/unk_0058b090.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
extern "C" void *NuAllocManagerAllocateAligned(void *heap, u32 size, u32 alignment, i32 unk);

class NuFmvBuffer {
  public:
    virtual ~NuFmvBuffer();
    virtual void Unlock();
    virtual void *Alloc(i32 size, i32 align);
    virtual void Free(void *ptr);

    u8 pad04[0x10 - 4];
    void *heap; // 0x10
    i32 count;  // 0x14
};

struct Unk58b050Varip {
    char *ptr;
};

extern "C++" void *NuHeapCreate(Unk58b050Varip *buffer, void *buffer_end, u32 size, const char *name);

struct Unk58b050 {
    u8 pad00[0x8];
    char *start; // 0x8
    u32 size;    // 0xc
    void *heap;  // 0x10
    i32 f14;     // 0x14
    bool Init(Unk58b050Varip *buf, char *end, i32 unused);
};

bool Unk58b050::Init(Unk58b050Varip *buf, char *end, i32 unused) {
    f14 = 0;
    start = buf->ptr;
    u32 sz = end - buf->ptr;
    Unk58b050Varip v;
    v.ptr = start;
    size = sz;
    char *e = v.ptr + sz;
    heap = NuHeapCreate(&v, e, sz, "fmv_stream");
    return true;
}

void *NuFmvBuffer::Alloc(i32 size, i32 align) {
    void *ptr = NuAllocManagerAllocateAligned(heap, size, align, 0);
    count++;
    return ptr;
}
