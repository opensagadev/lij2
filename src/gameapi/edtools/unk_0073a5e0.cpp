// from lij1 gameapi/edtools/unk_00773c10.cpp

#include "../../nu2api/nucore/common.h"
#include <d3d9.h>
struct ChainNodeB;
union variptr_u;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

typedef struct numtx_s NUMTX;
struct ChainNodeB;
struct nuvec_s;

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

extern ChainOwnerB *g_chain_owner;

struct ScenePool : public ChainOwnerB {
    void Free(void *memory, i32 size) {
        i32 slot = (size - 1) / 32;
        Unlink((char *)memory, size);
        *(ChainNodeB **)memory = bucket[slot];
        bucket[slot] = (ChainNodeB *)memory;
        count += 1;
        bucket_count[slot] += 1;
    }

    // ChainOwnerB::Release, inlined with the size rounded at run time.
    void ReleaseBlock(void *memory, i32 size) {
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

    void Delete(void *memory, i32 size) {
        if (memory == NULL) {
            return;
        }
        Free(memory, size);
    }
};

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

struct EdSubSystem : CSListLink<EdSubSystem> {
    virtual void Unk00();
    virtual void SubInitialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front);
    virtual void SubReset();
    virtual void Unk0c(f32 value);
    virtual void Unk10(f32 value);
    virtual void Unk14();
};

struct EdSystem {
    u8 pad00[0x8];
    CSList<EdSubSystem> subsystems; // 0x8
    void Reset();
};

void EdSystem::Reset() {
    for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL; subsystem = subsystem->next) {
        subsystem->SubReset();
    }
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
