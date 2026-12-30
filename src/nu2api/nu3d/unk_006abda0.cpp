// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>
#include <xmemory>
#include <float.h>
#include <stdarg.h>
struct Unk6f8c00Params;

extern "C" void d3dxCreateTextureFromFileInMemory(int data, int size, void *out);

struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();

    virtual void initTextureResources(i32 width, i32 height) {
    }

    virtual void destroyTextureResources() {
    }

    virtual void render() {
    }

    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuSSAOFilterGen : NuPostFilterGen {
    NuSSAOFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
};

struct NuSSAOFilter : NuSSAOFilterGen {
    NuSSAOFilter();
    virtual void initResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    i32 program2;                   // 0x0c
    struct Unk6f8c00Params *params; // 0x10
    i32 sample_count;               // 0x14

    struct {
        f32 x, y, z, w;
    } samples[8]; // 0x18
};

template <class T, int N> struct NuStaticPool {
    T items[N];
    i8 occupied[(N + 7) / 8];
    i32 cursor;

    NuStaticPool();
    bool Contains(const T *item) const;
    bool IsOccupied(i32 index) const;
    void SetOccupied(i32 index, bool set);
    void Free(T *item);
    T *Alloc();
};

template <class T, int N> NuStaticPool<T, N>::NuStaticPool() {
    memset(occupied, 0, sizeof(occupied));
    cursor = 0;
}

template <class T, int N> bool NuStaticPool<T, N>::Contains(const T *item) const {
    i32 index = item - items;
    return index >= 0 && index < N;
}

template <class T, int N> bool NuStaticPool<T, N>::IsOccupied(i32 index) const {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, int N> void NuStaticPool<T, N>::SetOccupied(i32 index, bool set) {
    i32 bit = index & 7;
    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

template <class T, int N> void NuStaticPool<T, N>::Free(T *item) {
    i32 index = item - items;
    SetOccupied(index, false);
    cursor = index;
}

template <class T, int N> T *NuStaticPool<T, N>::Alloc() {
    i32 i;
    for (i = cursor; i < N; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    for (i = 0; i < cursor; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    return 0;
}

template <class T, int N> inline void *operator new(size_t size, NuStaticPool<T, N> &pool) {
    return pool.Alloc();
}

static inline void *Alloc(u32 *p, i32 size) {
    void *r = (void *)((*p + 0x7f) & ~0x7f);
    *p = ((*p + 0x7f) & ~0x7f) + size;
    return r;
}

#pragma pack(push, 1)

struct Unk006e8d00Tga {
    u8 id_length;     // 0x0
    u8 colormap_type; // 0x1
    u8 image_type;    // 0x2
    u16 cmap_first;   // 0x3
    u16 cmap_length;  // 0x5
    u8 cmap_bits;     // 0x7
    u16 x_origin;     // 0x8
    u16 y_origin;     // 0xa
    u16 width;        // 0xc
    u16 height;       // 0xe
    u8 bits;          // 0x10
    u8 descriptor;    // 0x11
    u8 pad12[0x4000];
};

#pragma pack(pop)
extern u32 lb1_var_029dcc1c;

void NuSSAOFilter::initTextureResources(i32 width, i32 height) {
    Unk006e8d00Tga tga;
    i32 i;

    tga.id_length = 0;
    tga.colormap_type = 0;
    tga.image_type = 2;
    tga.cmap_first = 0;
    tga.cmap_length = 0;
    tga.cmap_bits = 0;
    tga.x_origin = 0;
    tga.y_origin = 0;
    tga.width = 0x200;
    tga.height = 0x200;
    tga.bits = 0x20;
    tga.descriptor = 0;
    u8 *p = (u8 *)&tga;
    for (i = 0x12; i < 0x4012; i += 4) {
        f32 r = (f32)rand();
        f32 angle = r * (f64)6.2831855f / 32767.0 / sample_count;
        p[i] = (u8)((f32)cos((f64)angle) * 127.0 + 128.0);
        p[i + 1] = (u8)((f32)sin((f64)angle) * 127.0 + 128.0);
        i32 rv = rand();
        p[i + 3] = 0;
        f32 q = (f32)rv / 32767.0;
        p[i + 2] = (u8)(q * 255.0);
    }
    d3dxCreateTextureFromFileInMemory((int)&tga, 0x4012, &lb1_var_029dcc1c);
}
