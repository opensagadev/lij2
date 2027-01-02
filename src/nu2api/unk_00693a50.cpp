// from saga-pc nu2api/nu3d_pc_includes.cpp

#include "../nu2api/nucore/common.h"
#include <vector>
struct GRAPHICS_RENDER_TEXTURE;
struct PC_TEXTURE_RESOURCE;
struct nutexdim_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct NUTEXCHECKSUM {
    // size 0x10
    u8 bytes[0x10];
    void Clear();
} NUTEXCHECKSUM;

typedef struct nutexdim_s {
    // size 0x28
    i32 width;
    i32 height;                    // 0x4
    NUTEXCHECKSUM checksum;        // 0x8
    i32 ref_count;                 // 0x18
    void *image_data;              // 0x1c
    u32 image_size;                // 0x20
    PC_TEXTURE_RESOURCE *resource; // 0x24
} NUTEXDIM;

extern "C" NUTEXDIM *NuTextureGetDimensions(i32);
void NuTexDestroyId(i32 texture_id);
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct FRAME_NATIVE_TEXTURE {
    // size 0x30
    NUTEXDIM dimensions;
    struct GRAPHICS_RENDER_TEXTURE *render_texture; // 0x28
    i32 texture_id;                                 // 0x2c
} FRAME_NATIVE_TEXTURE;

template <class T, i32 COUNT> class NuObjectPool {
  public:
    struct Slot {
        u8 storage[(sizeof(T) + 15) & ~15];
    };

    NuObjectPool();

    i32 GetSize() {
        return COUNT;
    }

    T *Get(i32 index) {
        return reinterpret_cast<T *>(&slots[index]);
    }

    bool Contains(T *object);
    i32 IsOccupied(i32 index);
    void SetOccupied(i32 index, bool used);
    void Free(T *object);
    T *Allocate();
    Slot slots[COUNT];
    i8 occupied[(COUNT + 7) / 8];
    i32 next;
};

template <class T, i32 COUNT> NuObjectPool<T, COUNT>::NuObjectPool() {
    memset(occupied, 0, sizeof(occupied));
    next = 0;
}

template <class T, i32 COUNT> bool NuObjectPool<T, COUNT>::Contains(T *object) {
    i32 index = reinterpret_cast<Slot *>(object) - slots;
    return index >= 0 && index < COUNT;
}

template <class T, i32 COUNT> i32 NuObjectPool<T, COUNT>::IsOccupied(i32 index) {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, i32 COUNT> void NuObjectPool<T, COUNT>::SetOccupied(i32 index, bool used) {
    i32 bit = index & 7;
    if (used) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

template <class T, i32 COUNT> void NuObjectPool<T, COUNT>::Free(T *object) {
    i32 index = reinterpret_cast<Slot *>(object) - slots;
    SetOccupied(index, false);
    next = index;
}

template <class T, i32 COUNT> T *NuObjectPool<T, COUNT>::Allocate() {
    i32 i;
    for (i = next; i < COUNT; ++i) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            next = (i + 1) % COUNT;
            return reinterpret_cast<T *>(&slots[i]);
        }
    }
    for (i = 0; i < next; ++i) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            next = (i + 1) % COUNT;
            return reinterpret_cast<T *>(&slots[i]);
        }
    }
    return NULL;
}

template <class T, i32 COUNT> void *operator new(size_t, NuObjectPool<T, COUNT> &pool) {
    return pool.Allocate();
}

extern "C" NuObjectPool<FRAME_NATIVE_TEXTURE, 16> FrameNativeTexturePool;

extern "C" void FrameNativeTextureRelease(void *, i32 texture_id) {
    FRAME_NATIVE_TEXTURE *texture = (FRAME_NATIVE_TEXTURE *)NuTextureGetDimensions(texture_id);
    if (texture != NULL) {
        NuTexDestroyId(texture_id);
        FrameNativeTexturePool.Free(texture);
    }
}
