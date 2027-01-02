// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>

static inline i32 NuChecksumEqual(const u8 *a, const u8 *b) {
    for (i32 i = 0; i < 16; ++i) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

struct NUGSCN_s;
struct nutexdim_s;

typedef struct NUGSCN_s {
    // size 0x20c
    i32 *texture_ids;
    u8 pad04[0x4];
    struct nutexdim_s **textures; // 0x8
    u8 pad0c[0x1c8];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCN;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct NUTEXCHECKSUM {
    // size 0x10
    u8 bytes[0x10];
} NUTEXCHECKSUM;

typedef struct nutexdim_s {
    u8 pad00[0x8];
    NUTEXCHECKSUM checksum; // 0x8
    i32 ref_count;          // 0x18
    u8 pad1c[0xc];
} NUTEXDIM;

extern int *g_unk00fb48e8;
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

int FUN_005e6e40(struct Unk00731760Scene *, int);

struct VirtualStackAllocator { // size 0x10
    u8 owns_memory;            // 0x0
    u8 *cursor;                // 0x4
    u8 *end;                   // 0x8
    u8 *base;                  // 0xc
    VirtualStackAllocator();
    VirtualStackAllocator(i32);
    VirtualStackAllocator(void *, u32);
    VirtualStackAllocator(VirtualStackAllocator &, u32);
    ~VirtualStackAllocator();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocator &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(u32 size);

    void Reset();
};

extern "C" void NuTexAddReference(i32 texture_id);

inline void *VirtualStackAllocator::Alloc(u32 size) {
    u8 *memory = cursor;
    cursor += size;
    return memory;
}

inline void *operator new(u32 size, VirtualStackAllocator &allocator) {
    return allocator.Alloc(size);
}

extern "C" i32 NuTextureCapacityPC = 0;
extern i32 *NuTextureLoadOrderPC;

i32 FUN_005e6e40(struct Unk00731760Scene *scene_, i32 tid) {
    NUGSCN *scene = (NUGSCN *)scene_;
    i32 index;
    i32 resolved = 0;
    u32 latest = 0;
    if ((tid & 0x4000) == 0) {
        return scene->texture_ids[tid];
    }
    for (index = 0; index != NuTextureCapacityPC; ++index) {
        NUTEXDIM *texture = (*(NUTEXDIM ***)&g_unk00fb48e8)[index];
        if (texture == NULL || texture->ref_count < 0) {
            continue;
        }
        if (NuChecksumEqual(texture->checksum.bytes, scene->textures[tid & 0x3fff]->checksum.bytes) &&
            (u32)NuTextureLoadOrderPC[index] > latest) {
            resolved = index + 1;
            latest = NuTextureLoadOrderPC[index];
        }
    }
    if (resolved != 0) {
        NuTexAddReference(resolved);
        scene->texture_ids[tid & 0x3fff] = resolved;
    }
    return resolved;
}
