// from lij1 gameapi/edtools/unk_0076b500.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>

struct MemoryManager {
    void Free(void *, int, int);
};

struct nuvec_s;
struct VuVec;

struct EdString { // size 0x4
    char *data;   // 0x0

    EdString() : data(NULL) {
    }

    void Set(const char *value);
    ~EdString();
    i32 RoundedCapacity(i32 size);
    char *GetText();
};

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct VuVec { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;

    VuVec &operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    VuVec &operator/=(i32 scale);
    f32 Dot(const VuVec &other) const;
};

struct ChainNodeB {
    ChainNodeB *next;
};

static __forceinline i32 PoolMax(i32 a, i32 b) {
    return a > b ? a : b;
}

struct ChainOwnerB {
    i32 count;              // 0x00
    i32 peak;               // 0x04
    i32 flag8;              // 0x08
    i32 bucket_count[0x8b]; // 0x0c
    u8 pad_0x238[0x20];
    ChainNodeB *bucket[0x8b]; // 0x258
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
    void Unlink(char *arg, i32 unused);

    void Release(ChainNodeB *p0, i32 p1, char p2) {
        ((MemoryManager *)this)->Free((void *)p0, (int)p1, (int)p2);
    }

    // Release() with a constant size, as inlined into the class deletes.
    __forceinline void Free(void *p, i32 size) {
        if (p != NULL) {
            Unlink((char *)p, size);
            i32 index = (size - 1) / 32;
            ((ChainNodeB *)p)->next = bucket[index];
            bucket[index] = (ChainNodeB *)p;
            count++;
            bucket_count[index]++;
        }
    }

    // A string block with its capacity (rounded up to 32) in the first byte.
    __forceinline void AllocString(char *&out, i32 size) {
        i32 last = PoolMax(size - 1, 0);
        out = Alloc(size, 1, (i32) "c:\\projects\\indy_branch\\gameapi\\edlevel\\edstring.cpp", 0x28);
        *out = (char)((last / 32 + 1) * 32);
    }
};

extern ChainOwnerB *g_chain_owner;
i32 NuStrLen(const char *str);
int NuStrNCpy(char *dst, const char *src, int n);

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
    VuVec sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
    VuVec difference;
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
    return difference;
}

static inline VuVec operator*(const VuVec &a, f32 scale) {
    VuVec product;
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
    return product;
}

void EdString::Set(const char *value) {
    if (value != NULL) {
        u32 size = NuStrLen(value) + 2;
        if (data != NULL && size > *(u8 *)data) {
            g_chain_owner->Release((ChainNodeB *)data, *(u8 *)data, 0);
            data = NULL;
        }
        if (data == NULL) {
            g_chain_owner->AllocString(data, size);
        }
        NuStrNCpy(data + 1, value, 250);
    } else if (data != NULL) {
        g_chain_owner->Release((ChainNodeB *)data, *(u8 *)data, 0);
        data = NULL;
    }
}
