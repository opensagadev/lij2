// from lij1 gameapi/edtools/unk_00773c10.cpp

#include "../../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <d3d9.h>
#include <stddef.h>
#include <string.h>
int NuStrNCpy(char *dst, const char *src, int n);
struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct numtx_s NUMTX;

struct VuVec {
    // size 0x10

    union {
        struct {
            f32 x;
            f32 y;
            f32 z;
        };

        NUVEC xyz;
    };

    u8 pad0c[0x4];
};

struct EdFlagBits {
    u8 pad00[0x4];
};

class EdStream;

struct MemoryBuffer {  // size 0x10
    VARIPTR *position; // 0x0
    VARIPTR *end;      // 0x4
    u32 used;          // 0x8
    u32 remaining;     // 0xc

    MemoryBuffer() {
        position = NULL;
        end = NULL;
    }

    void *Allocate(u32 size) {
        void *allocation = NULL;
        if (size < end->addr - position->addr) {
            position->addr = (position->addr + 15) & ~15;
            allocation = position->void_ptr;
            position->addr += size;
            memset(allocation, 0, size);
            used += size;
            remaining -= size;
        }
        return allocation;
    }

    void Skip(u32 size) {
        if (size < end->addr - position->addr) {
            position->addr += size;
            used += size;
            remaining -= size;
        }
    }

    void Set(VARIPTR *start, VARIPTR *limit) {
        position = start;
        end = limit;
        used = 0;
        remaining = end->addr - position->addr;
    }
};

class EdStream { // size 0x24
  public:
    EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
        memory_buffer = buffer;
        secondary_buffer = secondary;
        version = 6;
        mode = 0;
        swap_endianness = 0;
        flags = 0;
    }

    virtual ~EdStream() {
    }

    virtual i32 Eat(i32, i32) = 0;
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
    // Overloaded virtuals are laid out in reverse declaration order.
    virtual i32 SerialiseString(char *text, i32 count) = 0;
    virtual i32 SerialiseString(char **text) = 0;
    virtual i32 SerialiseString(char **text, i32 count) = 0;
    virtual char const *BeginBlock(char const *name) = 0;
    virtual void EndBlock() = 0;

    i32 version;                    // 0x04
    i32 mode;                       // 0x08
    i32 swap_endianness;            // 0x0c
    i32 led_file;                   // 0x10
    i32 layer;                      // 0x14
    MemoryBuffer *memory_buffer;    // 0x18
    MemoryBuffer *secondary_buffer; // 0x1c

    union {
        i32 flags; // 0x20
        EdFlagBits flag_bits;
    };
};

class EdInputStream : public EdStream {
  public:
    EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary) : EdStream(buffer, secondary) {
        mode = 1;
    }

    virtual i32 SerialiseString(char *text, i32 count);
    virtual i32 SerialiseString(char **text);
    virtual i32 SerialiseString(char **text, i32 count);
};

void lij1_fn_0076b1f0(char *a, ...);

i32 EdInputStream::SerialiseString(char *text, i32 count) {
    i32 length;
    char buffer[256];
    SerialiseBuffer(&length, sizeof(length), 1);
    if (length > count) {
        SerialiseBuffer(buffer, 1, sizeof(buffer));
        NuStrNCpy(text, buffer, count);
        text[count - 1] = 0;
        lij1_fn_0076b1f0(buffer, text);
        return count;
    }
    return SerialiseBuffer(text, 1, length);
}

i32 EdInputStream::SerialiseString(char **text) {
    i32 length;
    SerialiseBuffer(&length, sizeof(length), 1);
    char *allocation = (char *)memory_buffer->Allocate(length);
    *text = allocation;
    return SerialiseBuffer(allocation, 1, length);
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
    VuVec difference;
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
    return difference;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
    VuVec sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

static inline VuVec operator*(const VuVec &a, f32 scale) {
    VuVec product;
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
    return product;
}
