// from lb1 nu2api/nu3d/nu3dall_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include <stdarg.h>
#include <float.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

extern "C" void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
struct numtl_s;

extern "C" void *NuAllocUntracked(int size, const char *file, int line);

struct nuvec_s;

extern "C" void NuVecCross(struct nuvec_s *out, const struct nuvec_s *left, const struct nuvec_s *right);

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

typedef struct nuvec_s NUVEC;

struct __declspec(align(16)) PostVuVec {
    union {
        struct {
            f32 x, y, z;
        };

        NUVEC xyz;
    };

    f32 w;

    PostVuVec() {
    }

    PostVuVec(f32 x, f32 y, f32 z, f32 w);
    f32 Dot(const PostVuVec &o) const;
    void Cross(const PostVuVec &a, const PostVuVec &b);

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }

    PostVuVec &Set(const PostVuVec &v) {
        SetXYZW(v.x, v.y, v.z, v.w);
        return *this;
    }

    PostVuVec operator-(const PostVuVec &o) const {
        PostVuVec difference;
        {
            NUVEC &difference_ = difference.xyz;
            const NUVEC &a = xyz;
            const NUVEC &b = o.xyz;
            difference_.x = a.x - b.x;
            difference_.y = a.y - b.y;
            difference_.z = a.z - b.z;
        }
        return difference;
    }

    PostVuVec operator+(const PostVuVec &o) const {
        PostVuVec result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    PostVuVec operator-() const {
        PostVuVec result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        result.w = 1.0f;
        return result;
    }
};

static inline void OccluderVertexSet(PostVuVec *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void OccluderCross(NUVEC *dst, const PostVuVec &a, const PostVuVec &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

typedef struct numtl_s {
    u8 pad00[0x2c4];
} NUMTL;

inline PostVuVec::PostVuVec(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSet(this, x, y, z, w);
}

inline f32 PostVuVec::Dot(const PostVuVec &o) const {
    return x * o.x + y * o.y + z * o.z;
}

inline void PostVuVec::Cross(const PostVuVec &a, const PostVuVec &b) {
    OccluderCross(&xyz, a, b);
}

static inline PostVuVec operator*(f32 scale, const PostVuVec &v) {
    PostVuVec result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

typedef struct numtl_s NUMTL;

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

#pragma pack(push, 2)
#pragma pack(pop)

typedef struct PC_TEXTURE_ANIM_ENV {
    // size 0xec
    void *program;
    u8 pad04[0xd8];
    struct numtl_s *material; // 0xdc
    u16 *texture_ids;         // 0xe0
    u8 pade4[0x8];
} PC_TEXTURE_ANIM_ENV;

struct TEXTURE_ANIMATION {
    // size 0x20
    TEXTURE_ANIMATION *next;
    TEXTURE_ANIMATION *previous; // 0x4
    u16 *texture_ids;            // 0x8
    i16 texture_count;           // 0xc
    u8 pad0e[0x2];
    struct numtl_s *material;         // 0x10
    PC_TEXTURE_ANIM_ENV *environment; // 0x14
    char *name;                       // 0x18
    u8 pad1c[0x4];
};

struct NuTexAnm {
    u8 pad00[0xec];
};

NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4);

TEXTURE_ANIMATION *NuTexAnimCreate(VARIPTR *buffer, void *program, struct numtl_s *material, u16 *texture_ids, i32 texture_count) {
    TEXTURE_ANIMATION *animation;
    if (buffer != NULL) {
        animation = (TEXTURE_ANIMATION *)((buffer->addr + 3) & ~3u);
        buffer->addr = (u32)(animation + 1) + texture_count * 2;
    } else {
        animation = (TEXTURE_ANIMATION *)NuAllocUntracked(sizeof(*animation) + texture_count * 2,
                                                          SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 0x6e8);
    }
    animation->previous = NULL;
    animation->next = NULL;
    animation->texture_ids = (u16 *)(animation + 1);
    animation->texture_count = (i16)texture_count;
    animation->material = material;
    animation->name = NULL;
    memcpy(animation->texture_ids, texture_ids, texture_count * 2);
    animation->environment =
        (PC_TEXTURE_ANIM_ENV *)NuTexAnimEnvCreate((int *)buffer, (int)material, (int)animation->texture_ids, (int)program);
    return animation;
}

struct NuTexAnm;
