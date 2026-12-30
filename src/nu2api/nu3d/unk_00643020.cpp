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

struct vufnt_s;
typedef struct nuvec_s NUVEC;
typedef struct vufnt_s VUFNT;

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

struct vufnt_s {
    u8 pad00[0x8];
    i32 size; // 0x8
    u8 pad0c[0x40];
};

typedef struct vufnt_s VUFNT;
f32 NuQFntStringWidthUTF8Unk(VUFNT *font, char *text);

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

#pragma pack(push, 2)
#pragma pack(pop)

struct QFntUtf8Unk {
    u8 pad00[0x3c];
};

f32 NuQFntStringWidthUTF8Unk(vufnt_s *font_, char *str);

f32 NuQFntPrintLenV(vufnt_s *font_, const char *fmt, va_list args) {
    QFntUtf8Unk *font = (QFntUtf8Unk *)font_;
    char buf[1024];
    vsprintf(buf, fmt, args);
    return NuQFntStringWidthUTF8Unk((vufnt_s *)font, buf);
}

typedef struct vufnt_s VUFNT;
