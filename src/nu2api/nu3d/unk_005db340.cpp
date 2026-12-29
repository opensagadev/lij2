// from lij1 nu2api/nu3d/unk_006db8f0.cpp

#include "../../nu2api/nucore/common.h"
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>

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

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);
struct numtx_s;
typedef struct numtx_s NUMTX;

static void OccluderVecSub(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

struct __declspec(align(16)) NUVEC4 {
    union {
        struct {
            f32 x, y, z;
        };

        NUVEC xyz;
    };

    f32 w;

    NUVEC4() {
    }

    NUVEC4(f32 x, f32 y, f32 z, f32 w);
    f32 Dot(const NUVEC4 &o) const;
    void Cross(const NUVEC4 &a, const NUVEC4 &b);

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }

    NUVEC4 &Set(const NUVEC4 &v) {
        SetXYZW(v.x, v.y, v.z, v.w);
        return *this;
    }

    NUVEC4 operator-(const NUVEC4 &o) const {
        NUVEC4 difference;
        OccluderVecSub(difference.xyz, xyz, o.xyz);
        return difference;
    }

    NUVEC4 operator+(const NUVEC4 &o) const {
        NUVEC4 result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    NUVEC4 operator-() const {
        NUVEC4 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        result.w = 1.0f;
        return result;
    }
};

struct nuvec_s;

static inline void OccluderVertexSet(NUVEC4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline NUVEC4 operator*(f32 scale, const NUVEC4 &v) {
    NUVEC4 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

struct Unk_006db8f0_item {
    nuvec_s angle;    // 0x0
    nuvec_s velocity; // 0xc
};

struct Unk_006db8f0_buf {
    struct Unk_006db8f0_src *src;   // 0x0
    Unk_006db8f0_item items[0x100]; // 0x4
};

struct Unk_006db8f0_src {
    u8 pad00[0x170];
    i32 count; // 0x170
    u8 pad174[0x84];
    struct Unk_006db8f0_params *p1f0; // 0x1f8
    i32 i1f4;                         // 0x1fc
};

struct Unk_006db8f0_params {
    u8 pad00[0x8];
};

Unk_006db8f0_buf *FUN_005db340(Unk_006db8f0_src *src, VARIPTR *buf) {
    if (!src) {
        return 0;
    }
    if (src->i1f4 < 2) {
        return 0;
    }
    if (!src->p1f0) {
        return 0;
    }
    Unk_006db8f0_buf *p = (Unk_006db8f0_buf *)((buf->addr + 0xf) & ~0xf);
    buf->addr = ((buf->addr + 0xf) & ~0xf) + sizeof(Unk_006db8f0_buf);
    memset(p, 0, sizeof(Unk_006db8f0_buf));
    p->src = src;
    for (i32 i = 0; i < p->src->count; i++) {
        p->items[i].angle.x = p->items[i].angle.y = p->items[i].angle.z = 0.0f;
        p->items[i].velocity.x = p->items[i].velocity.y = p->items[i].velocity.z = 0.0f;
    }
    return p;
}

static inline void OccluderCross(NUVEC *dst, const NUVEC4 &a, const NUVEC4 &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

static f32 OccluderDot(const NUVEC4 &a, const NUVEC4 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline NUVEC4::NUVEC4(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSet(this, x, y, z, w);
}

inline f32 NUVEC4::Dot(const NUVEC4 &o) const {
    return OccluderDot(*this, o);
}

inline void NUVEC4::Cross(const NUVEC4 &a, const NUVEC4 &b) {
    OccluderCross(&xyz, a, b);
}
