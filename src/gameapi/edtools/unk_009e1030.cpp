// from lij1 gameapi/edtools/unk_00773c10.cpp

#include "../../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <d3d9.h>
#include <stddef.h>
#include <string.h>
struct ChainNodeB;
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
struct ChainNodeB;

struct ChainOwnerB {
    i32 count; // 0x0
    i32 peak;  // 0x4
    u8 pad08[0x4];
    i32 bucket_count[0x8b]; // 0xc
    u8 pad238[0x20];
    ChainNodeB *bucket[0x8b]; // 0x258
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
    void Unlink(char *arg, i32 unused);
    i32 Fn586bc0(ChainNodeB *node, i32 size);
    void Release(ChainNodeB *node, i32 size, char keep);
};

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

template <class T> class CSListLink {
  public:
    CSListLink() {
        CSListLink *link = this;
        if (link != NULL) {
            link->next = NULL;
            link->previous = NULL;
        }
    }

    T *next;
    T *previous;
};

template <class T> class CSList {
  public:
    CSList() : first(NULL), last(NULL), count(0) {
    }

    T *First();
    T *Last();

    void Clear() {
        last = NULL;
        first = NULL;
        count = 0;
    }

    void InsertBefore(T *entry, T *position);
    void InsertAfter(T *entry, T *position);
    void Remove(T *entry);
    i32 Count();

    T *first;
    T *last;
    i32 count;
};

template <class T> T *CSList<T>::First() {
    return first;
}

template <class T> T *CSList<T>::Last() {
    return last;
}

template <class T> void CSList<T>::Remove(T *entry) {
    if (entry->next != NULL) {
        entry->next->previous = entry->previous;
    } else {
        last = entry->previous;
    }
    if (entry->previous != NULL) {
        entry->previous->next = entry->next;
    } else {
        first = entry->next;
    }
    entry->next = NULL;
    entry->previous = NULL;
    count--;
}

template <class T> void CSList<T>::InsertAfter(T *entry, T *position) {
    if (position != NULL) {
        entry->previous = position;
        entry->next = position->next;
        if (position->next != NULL) {
            position->next->previous = entry;
        } else {
            last = entry;
        }
        position->next = entry;
        count++;
    } else {
        entry->next = NULL;
        entry->previous = last;
        if (last != NULL) {
            last->next = entry;
        }
        last = entry;
        if (first == NULL) {
            first = entry;
        }
        count++;
    }
}

struct EdFlagBits {
    u8 pad00[0x4];
};

extern ChainOwnerB *g_chain_owner;

struct ScenePool : public ChainOwnerB {
    __forceinline void Free(void *memory, i32 size) {
        i32 slot = (size - 1) / 32;
        Unlink((char *)memory, size);
        *(ChainNodeB **)memory = bucket[slot];
        bucket[slot] = (ChainNodeB *)memory;
        count += 1;
        bucket_count[slot] += 1;
    }

    // ChainOwnerB::Release, inlined with the size rounded at run time.
    __forceinline void ReleaseBlock(void *memory, i32 size) {
        if (memory == NULL) {
            return;
        }
        i32 rounded = ((((size - 1) > 0 ? size - 1 : 0) / 32) + 1) * 32;
        i32 slot = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
        Unlink((char *)memory, rounded);
        if (slot < 0x8b) {
            *(ChainNodeB **)memory = bucket[slot];
            bucket[slot] = (ChainNodeB *)memory;
            count++;
            bucket_count[slot]++;
            return;
        }
        i32 used = Fn586bc0((ChainNodeB *)memory, rounded);
        if (used > peak) {
            peak = used;
        }
    }

    __forceinline void Delete(void *memory, i32 size) {
        if (memory == NULL) {
            return;
        }
        Free(memory, size);
    }
};

class EdStream;

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
  public:
    static void *operator new(size_t size) {
        return g_chain_owner->Alloc(size, 1, (i32) "SplinePointBlock", 0);
    }

    SplinePointBlock();
    SplinePointBlock(i32 requested_capacity);

    virtual ~SplinePointBlock() {
        if (points != NULL) {
            g_chain_owner->Release((ChainNodeB *)points, capacity * sizeof(VuVec), 0);
        }
    }

    static void operator delete(void *memory) {
        ((ScenePool *)g_chain_owner)->Free(memory, 0x20);
    }

    i32 capacity;    // 0x0c
    i32 point_count; // 0x10
    VuVec *points;   // 0x14
};

struct SplinePointArray {
    i16 count; // 0x0
    u8 pad02[0x6];
    NUVEC *points; // 0x8
};

struct SplinePointList : public CSList<SplinePointBlock> {
    i32 Count();
    void AddPoint(VuVec &point);
    void Clear();
    i32 GetPoint(i32 index, VuVec &point);

    SplinePointArray *array; // 0x0c
};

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

class EdOutputStream : public EdStream {
  public:
    EdOutputStream() : EdStream(NULL, NULL) {
        mode = 2;
    }

    virtual i32 SerialiseString(char *text, i32 count);
    virtual i32 SerialiseString(char **text);
    virtual i32 SerialiseString(char **text, i32 count);
};

static void Unk0076b1e0(...) {
}

template <class T, i32 N> class EdStack {
  public:
    EdStack() {
        EdStack *stack = this;
        if (stack != NULL) {
            stack->count = 0;
        }
    }

    i32 Count() {
        return count;
    }

    void Push(T item) {
        if (count < N) {
            items[count++] = item;
        } else {
            Unk0076b1e0();
        }
    }

    T Pop() {
        if (count < 1) {
            Unk0076b1e0();
        }
        return items[--count];
    }

    T &Top() {
        if (count < 1) {
            Unk0076b1e0();
        }
        return items[count - 1];
    }

    T items[N];
    i32 count;
};

class EdFileOutputStream : public EdOutputStream {
  public:
    EdFileOutputStream() {
        file = 0;
    }

    void Open(i32 handle);

    void Close() {
        file = 0;
    }

    virtual i32 Eat(i32 size, i32 count);
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
    virtual char const *BeginBlock(char const *name);
    virtual void EndBlock();

    u8 pad24[0x1c];
    EdStack<i32, 32> block_positions; // 0x40
    i32 file;                         // 0xc4
};

__int64 NuFilePos(int);
typedef i32 (*NuFilePos_fn)(i32 file);

__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

inline i32 SplinePointList::Count() {
    i32 total = 0;
    if (array != NULL) {
        total = array->count;
    } else {
        for (SplinePointBlock *block = first; block != NULL; block = block->next) {
            total += block->point_count;
        }
    }
    return total;
}

char const *EdFileOutputStream::BeginBlock(char const *name) {
    i32 position = ((NuFilePos_fn)NuFilePos)(file);
    if (block_positions.count < 32) {
        block_positions.items[block_positions.count++] = position;
    } else {
        Unk0076b1e0();
    }
    SerialiseBuffer(&position, sizeof(position), 1);
    SerialiseString((char *)name, 0);
    return name;
}

void EdFileOutputStream::EndBlock() {
    i32 position;
    i32 end;
    i32 size;
    if (block_positions.count < 1) {
        Unk0076b1e0();
    }
    position = block_positions.items[--block_positions.count];
    end = ((NuFilePos_fn)NuFilePos)(file);
    size = end - position;
    NuFileSeek(file, position, 0);
    SerialiseBuffer(&size, sizeof(size), 1);
    NuFileSeek(file, end, 0);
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
