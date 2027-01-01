// from lb1 nu2api/numath/nuvec4_unk.cpp

#include "../nu2api_types.h"
#include "./nuinline_unk.h"
#include "./nutrig_unk.h"
#include "numath.h"
#include "numath_types.h"
#include "nuvec4.h"
#include "nuvec4_state.h"
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

struct VirtualStackAllocator {
    i32 base;    // 0x0
    i32 current; // 0x4
    i32 end;     // 0x8
    i32 start;   // 0xc

    VirtualStackAllocator();
    ~VirtualStackAllocator() throw();
    // NOLINTNEXTLINE(google-runtime-int)
    void setExternalMemoryPool(void *pool, unsigned long size) throw();
    i32 GetUsed2() const;
    i32 Alloc(i32 size, i32 align);
};

// from saga-pc nu3d/ShaderObjectKey.h: two words of the shader material
// description from layer_flags on, passed by value.
struct PC_SHADER_LAYER_WORD {
    u32 flags;
    u32 selectors;
};

struct ShaderManagerHLSL {
    ShaderManagerHLSL(VirtualStackAllocator &a) throw();
    void BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers, const char *vertex_text, i32 vertex_length, const char *pixel_text,
                                i32 pixel_length);
    void FUN_006954e0(u32 idx, f32 *data);
    void FUN_00695610(u32 idx, u32 off, f32 *data);
    void FUN_00695760(u32 idx, u32 first, i32 count, f32 *data);
    void FUN_00695920(u32 idx, u32 first, i32 count, f32 *data);
    u8 data[0x1637b0];
};

char g_unk00969d60[256] = "shaders";
f32 g_unk00969f00 = 1.0f;
static NUVEC tempvec = {0};
static NUVEC4 tempvec4 = {0};
ShaderManagerHLSL *PCShaderSlots = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

extern "C" D3DXMATRIX *__stdcall D3DXMatrixMultiply(D3DXMATRIX *, const D3DXMATRIX *, const D3DXMATRIX *);

typedef struct nuplane_s NUPLANE;
struct NUANGVEC;
struct NuAngVecUnk;

i32 NuPlnLine(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out);

void NuMtxSetRotateXYZUnk(numtx_s *m, struct CutAngVec3 *angles);
void NuMtxScale(NUMTX *m, NUVEC *s);

void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);

void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale);

void NuMtxPreScale(NUMTX *m, NUVEC *s);

extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m) {
    f32 y = in->x * m->m01 + in->y * m->m11 + in->z * m->m21 + in->w * m->m31;
    f32 z = in->x * m->m02 + in->y * m->m12 + in->z * m->m22 + in->w * m->m32;
    f32 w = in->x * m->m03 + in->y * m->m13 + in->z * m->m23 + in->w * m->m33;
    out->x = in->x * m->m00 + in->y * m->m10 + in->z * m->m20 + in->w * m->m30;
    out->y = y;
    out->z = z;
    out->w = w;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix) {
    f32 y = matrix->m01 * input->x + matrix->m11 * input->y + matrix->m21 * input->z;
    f32 z = matrix->m02 * input->x + matrix->m12 * input->y + matrix->m22 * input->z;
    out->x = matrix->m10 * input->y + input->x * matrix->m00 + matrix->m20 * input->z;
    out->y = y;
    out->z = z;
    out->w = input->w;
}

// from saga-pc nu2api/numaths.c
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right) {
    D3DXMatrixMultiply((D3DXMATRIX *)result, (D3DXMATRIX *)left, (D3DXMATRIX *)right);
}

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// from lij1 nu2api/nu3d/numainfilter_gen_unk.cpp
#include <xmmintrin.h>
struct numtx_sLb1;

typedef struct nuvec4_sLb1 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Lb1;

typedef struct numtx_sLb1 { // size 0x40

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

        NUVEC4Lb1 rows[4];
    }; // 0x00
} NUMTXLb1;

extern "C" void NuMtxMulArrayVU0(NUMTXLb1 *, NUMTXLb1 *, NUMTXLb1 *, i32);

static void Unk_006d5160(NUMTXLb1 *out, NUMTXLb1 *left, NUMTXLb1 *right, i32 count) {
    NuMtxMulArrayVU0(out, left, right, count);
}

void FUN_00623860(NUMTXLb1 *out, NUMTXLb1 *left, NUMTXLb1 *right, i32 count) {
    Unk_006d5160(out, left, right, count);
    Unk_006d5160(out + 1, left + 1, right + 1, count);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
void NuMtxPreScaleUVU0(NUMTX *matrix, f32 scale) {
    matrix->m00 *= scale;
    matrix->m01 *= scale;
    matrix->m02 *= scale;
    matrix->m10 *= scale;
    matrix->m11 *= scale;
    matrix->m12 *= scale;
    matrix->m20 *= scale;
    matrix->m21 *= scale;
    matrix->m22 *= scale;
}

void FUN_006238f0(NUMTX *m, i32 *a) {
    f32 cosx = NuCosApprox(a[0]);
    f32 sinx = NuSinApprox(a[0]);
    f32 cosy = NuCosApprox(a[1]);
    f32 siny = NuSinApprox(a[1]);
    f32 cosz = NuSinApprox(0x4000);
    f32 sinz = NuSinApprox(0);

    m->m00 = cosy * cosz;
    m->m01 = cosy * sinz;
    m->m02 = -siny;
    m->m03 = 0.0f;
    m->m10 = sinx * siny * cosz - cosx * sinz;
    m->m11 = sinx * siny * sinz + cosx * cosz;
    m->m12 = sinx * cosy;
    m->m13 = 0.0f;
    m->m20 = cosx * siny * cosz + sinx * sinz;
    m->m21 = cosx * siny * sinz - sinx * cosz;
    m->m22 = cosx * cosy;
    m->m23 = 0.0f;
    m->m30 = 0.0f;
    m->m31 = 0.0f;
    m->m32 = 0.0f;
    m->m33 = 1.0f;
}

void FUN_006239f0(NUMTX *m, NUMTX *m0) {
    f32 t;

    f32 tx = -m0->m30;
    f32 ty = -m0->m31;
    f32 tz = -m0->m32;

    t = m0->m01;
    m->m01 = m0->m10;
    m->m10 = t;
    t = m0->m02;
    m->m02 = m0->m20;
    m->m20 = t;
    t = m0->m12;
    m->m12 = m0->m21;
    m->m21 = t;
    m->m00 = m0->m00;
    m->m11 = m0->m11;
    m->m22 = m0->m22;
    m->m30 = m->m00 * tx + m->m10 * ty + m->m20 * tz;
    m->m31 = m->m01 * tx + m->m11 * ty + m->m21 * tz;
    m->m32 = m->m02 * tx + m->m12 * ty + m->m22 * tz;
    m->m23 = 0.0f;
    m->m13 = m->m23;
    m->m03 = m->m13;
    m->m33 = 1.0f;
}

void NuVecInvMtxRotateTranslate_00623ad0(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 x = v->x - m->m30;
    f32 y = v->y - m->m31;
    f32 z = v->z - m->m32;
    out->x = x * m->m00 + y * m->m01 + z * m->m02;
    out->y = x * m->m10 + y * m->m11 + z * m->m12;
    out->z = x * m->m20 + y * m->m21 + z * m->m22;
}

// from saga-pc nu2api/numaths.c
u32 NuVecToRGBA(NUVEC *v, f32 alpha) {
    u32 red = (v->x + 1.0f) * 127.5f;
    u32 green = (v->y + 1.0f) * 127.5f;
    u32 blue = (v->z + 1.0f) * 127.5f;
    u32 opacity = alpha * 255.0f;
    return (opacity << 24) + (red << 16) + (green << 8) + blue;
}

// TCS layout, from saga-pc nu2api/numath/nuquat.h

void NuMtxInv(numtx_s *m, numtx_s *m0);

static __forceinline f32 FsqrtInl(f32 f) {
    f32 r = (f32)sqrt((double)f);
    return r;
}

static __forceinline f32 VecMagSqrInl(NUVEC *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __forceinline f32 VecMagInl(NUVEC *v) {
    f32 m = FsqrtInl(VecMagSqrInl(v));
    return m;
}

f32 NuVecNormVU0(NUVEC *out, NUVEC *v) {
    f32 magnitude = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    NUVEC normalized;
    if (magnitude != 0.0f) {
        normalized.x = v->x / magnitude;
        normalized.y = v->y / magnitude;
        normalized.z = v->z / magnitude;
    } else {
        normalized.x = 0.0f;
        normalized.y = 0.0f;
        normalized.z = 0.0f;
    }
    out->x = normalized.x;
    out->y = normalized.y;
    out->z = normalized.z;
    return magnitude;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
void NuVec4MtxInvRotVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *m) {
    f32 y = v->x * m->m10 + v->y * m->m11 + v->z * m->m12;
    f32 z = v->x * m->m20 + v->y * m->m21 + v->z * m->m22;
    f32 w = v->x * m->m30 + v->y * m->m31 + v->z * m->m32;
    out->x = v->x * m->m00 + v->y * m->m01 + v->z * m->m02;
    out->y = y;
    out->z = z;
    out->w = w;
}

f32 NuVecMagVU0(NUVEC *v) {
    return VecMagInl(v);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
f32 NuVecDiffSqrVU0(NUVEC *a, NUVEC *b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    f32 squared = x * x + y * y + z * z;
    return squared;
}

// from saga-pc nu2api/numaths.c
void NuQuatLerp2(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
    f32 dot = to->x * from->x + to->y * from->y + to->z * from->z + to->w * from->w;
    if (dot < 0.0f) {
        out->x = (to->x + from->x) * t - from->x;
        out->y = (to->y + from->y) * t - from->y;
        out->z = (to->z + from->z) * t - from->z;
        out->w = (to->w + from->w) * t - from->w;
    } else {
        out->x = (to->x - from->x) * t + from->x;
        out->y = (to->y - from->y) * t + from->y;
        out->z = (to->z - from->z) * t + from->z;
        out->w = (to->w - from->w) * t + from->w;
    }
}

// from saga-pc nushadermanager_gen.cpp: ref_count at 0x4 (ShaderManager.h
// NuShaderObject)
struct Unk00693010Shader {
    i32 marker;
    i32 ref_count;
};

void FUN_00623f10(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 y = m->m01 * v->x + m->m11 * v->y + m->m21 * v->z + m->m31;
    f32 z = m->m02 * v->x + m->m12 * v->y + m->m22 * v->z + m->m32;
    out->x = m->m10 * v->y + v->x * m->m00 + m->m20 * v->z + m->m30;
    out->y = y;
    out->z = z;
}

// Nothing in the exe calls this one; its callers build the filter in place.
struct Unk692960Filter : ShaderMtlDescFilter {
    Unk692960Filter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b);
};

Unk692960Filter::Unk692960Filter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b) : ShaderMtlDescFilter(desc, mtl, a, b) {
}

static __declspec(noinline) void Unk_00692990(i32 *p) {
    *p = 0;
}

// Keeps Unk_00692990 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_00692990(i32 *p) {
    Unk_00692990(p);
}

static __declspec(noinline) i32 Unk_006929a0(i32 *a, i32 *b) {
    return *a == *b;
}

// Keeps Unk_006929a0 alive and static: it has no direct caller in the exe.
i32 Unk_InlineUser_006929a0(i32 *a, i32 *b) {
    return Unk_006929a0(a, b);
}

void FUN_00693c70(u32 *out, class ShaderMtlDescFilter *filter_, i32 pixel_stage);

class ShaderObjectKey {
  public:
    u32 key; // 0x0

    ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag);
    bool operator==(const ShaderObjectKey &other) const;
};

ShaderObjectKey::ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag) {
    key = 0;
    FUN_00693c70(&key, filter, flag != 0);
}

bool ShaderObjectKey::operator==(const ShaderObjectKey &other) const {
    return key == other.key;
}

i32 VirtualStackAllocator::GetUsed2() const {
    return current - start;
}

void *operator new(size_t size, VirtualStackAllocator &allocator, i32 align = 0) throw();

void *operator new(size_t size, VirtualStackAllocator &allocator, i32 align) throw() {
    if (align <= 0) {
        align = (i32)size < 0x10 ? (i32)size : 0x10;
    }
    allocator.current = (allocator.current + align - 1) & ~(align - 1);
    i32 result = allocator.current;
    allocator.current += (i32)size;
    return (void *)result;
}

void operator delete(void *, VirtualStackAllocator &, i32) {
}

extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);

struct Unk00692c00Obj {
    void Unk00692c00();
    char pad[0x5a4];
    void *vertex_shader;
    void *pixel_shader;
};

struct Unk_00692aa0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_00692aa0_s::Get() {
    return value >= 0;
}

// Handle accessors (the value and the payload after the header). Static and
// noinline: the original takes the pointer in eax.
struct Unk_00692ad0_s {
    i32 marker;    // 0x0
    i32 ref_count; // 0x4
    u8 data[4];    // 0x8
};

static __declspec(noinline) void Unk_00692ab0(Unk_00692ad0_s *p) {
    p->ref_count++;
}

static __declspec(noinline) void Unk_00692ac0(Unk_00692ad0_s *p) {
    p->ref_count--;
}

static __declspec(noinline) i32 Unk_00692ad0(Unk_00692ad0_s *p) {
    return p->ref_count;
}

static __declspec(noinline) u8 *Unk_00692ae0(Unk_00692ad0_s *p) {
    return p->data;
}

struct Unk_00692af0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_00692af0_s::Get() {
    return value >= 0;
}

static __declspec(noinline) void Unk_00692b20(Unk_00692ad0_s *p) {
    p->ref_count++;
}

static __declspec(noinline) void Unk_00692b30(Unk_00692ad0_s *p) {
    p->ref_count--;
}

static __declspec(noinline) i32 Unk_00692b40(Unk_00692ad0_s *p) {
    return p->ref_count;
}

static __declspec(noinline) u8 *Unk_00692b50(Unk_00692ad0_s *p) {
    return p->data;
}

struct Unk_00692b60_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_00692b60_s::Get() {
    return value >= 0;
}

static __declspec(noinline) void Unk_00692b70(Unk00692c00Obj *s) {
    PCDeviceSetVertexShader(s->vertex_shader);
    PCDeviceSetPixelShader(s->pixel_shader);
}

// Keeps Unk_00692b70 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_00692b70(Unk00692c00Obj *s) {
    Unk_00692b70(s);
    Unk_00692b70(s);
}

static __declspec(noinline) void Unk_00692ba0(Unk_00692ad0_s *p) {
    p->ref_count++;
}

static __declspec(noinline) void Unk_00692bb0(Unk_00692ad0_s *p) {
    p->ref_count--;
}

static __declspec(noinline) u8 *Unk_00692bc0(Unk_00692ad0_s *p) {
    return p->data;
}

static __declspec(noinline) i32 Unk_00692bd0(Unk_00692ad0_s *p) {
    return p->ref_count;
}

struct Unk_00692bf0_s {
    i32 value; // 0x0
    i32 Get();
};

struct Obj00694660;
void FUN_00694660(Obj00694660 *o);

i32 Unk_00692bf0_s::Get() {
    return value >= 0;
}

// Keeps the accessors above alive and static until their callers are in this
// file.
void Unk_InlineUser_00692ad0(Unk_00692ad0_s **p, i32 *v, u8 **d) {
    v[0] = Unk_00692ad0(p[0]);
    d[0] = Unk_00692ae0(p[1]);
    v[1] = Unk_00692b40(p[2]);
    d[1] = Unk_00692b50(p[3]);
    d[2] = Unk_00692bc0(p[4]);
    v[2] = Unk_00692bd0(p[5]);
    Unk_00692ab0(p[6]);
    Unk_00692ac0(p[7]);
    Unk_00692b20(p[8]);
    Unk_00692b30(p[9]);
    Unk_00692ba0(p[10]);
    Unk_00692bb0(p[11]);
}

void Unk00692c00Obj::Unk00692c00() {
    PCDeviceSetVertexShader(vertex_shader);
    PCDeviceSetPixelShader(pixel_shader);
}

struct Obj00694660;
void FUN_00694660(Obj00694660 *o);

struct Unk00692f20Slot {
    int marker; // 0x0, < 0 = unused
    int count;  // 0x4
    u32 key;    // 0x8
    char padc[0x5a4 - 0xc];
    void *vertex_shader; // 0x5a4
    void *pixel_shader;  // 0x5a8
    int pad5ac;
};

struct Unk00692f20Mgr {
    char pad0[4];
    Unk00692f20Slot slots[1000];
    int cur;                // 0x163784
    Unk00692f20Slot *bound; // 0x163788
    Obj00694660 *Alloc(int *out_index);
    void DestroyShaders();
    void BindShader(Unk00692f20Slot *slot);
    Unk00692f20Slot *FindShader(const u32 *key);
    void DestroyShader(u32 index);
    Unk00692f20Slot *GetShader(u32 index);
};

struct Unk_00692c50_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

struct NuShaderObject {
    i32 marker;    // 0x0
    i32 ref_count; // 0x4
    void IncRefCount();
    void DecRefCount();
};

void NuShaderObject::IncRefCount() {
    ref_count++;
}

void NuShaderObject::DecRefCount() {
    ref_count--;
}

i32 Unk_00692c50_s::Get() {
    return value;
}

struct Unk_00692c60_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 *Get();
};

i32 *Unk_00692c60_s::Get() {
    return &value;
}

void Unk00692f20Mgr::DestroyShaders() {
    Unk00692f20Slot *slot = slots;
    for (i32 i = 0; i < 1000; ++i, ++slot) {
        if (slot->marker >= 0) {
            FUN_00694660((Obj00694660 *)slot);
        }
    }
}

void Unk00692f20Mgr::DestroyShader(u32 index) {
    if (index <= 999) {
        Unk00692f20Slot *slot = &slots[index];
        if (slot->marker >= 0) {
            FUN_00694660((Obj00694660 *)slot);
        }
    }
}

struct Unk_00692e40_s {
    u8 unk_00[0x163788];
    i32 value; // 0x163788
    void Set(i32 v);
};

void Unk_00692e40_s::Set(i32 v) {
    value = v;
}

struct Unk_00692e50_s {
    u8 unk_00[0x163788];
    i32 value; // 0x163788
    i32 Get();
};

i32 Unk_00692e50_s::Get() {
    return value;
}

Unk00692f20Slot *Unk00692f20Mgr::GetShader(u32 index) {
    if (index <= 1000) {
        return &slots[index];
    }
    return 0;
}

void Unk00692f20Mgr::BindShader(Unk00692f20Slot *slot) {
    if (bound == slot) {
        return;
    }
    bound = slot;
    if (slot != 0) {
        PCDeviceSetVertexShader(slot->vertex_shader);
        PCDeviceSetPixelShader(slot->pixel_shader);
    }
}

Unk00692f20Slot *Unk00692f20Mgr::FindShader(const u32 *key) {
    for (i32 i = 0; i < 1000; ++i) {
        if (*key == slots[i].key) {
            return &slots[i];
        }
    }
    return 0;
}

inline Obj00694660 *Unk00692f20Mgr::Alloc(int *out_index) {
    i32 i;
    for (i = cur + 1; i < 1000; ++i) {
        if (slots[i].count <= 0) {
            cur = i;
            FUN_00694660((Obj00694660 *)&slots[i]);
            *out_index = i;
            return (Obj00694660 *)&slots[i];
        }
    }
    for (i = 0; i < cur; ++i) {
        if (slots[i].count <= 0) {
            cur = i;
            FUN_00694660((Obj00694660 *)&slots[i]);
            *out_index = i;
            return (Obj00694660 *)&slots[i];
        }
    }
    return 0;
}

static __declspec(noinline) void Unk_00692fa0(NUVEC4 *out, f32 x, f32 y, f32 z, f32 w) {
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

// Keeps Unk_00692fa0 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_00692fa0(NUVEC4 *out, f32 *v) {
    Unk_00692fa0(out, v[0], v[1], v[2], v[3]);
    Unk_00692fa0(out + 1, v[4], v[5], v[6], v[7]);
}

struct ShaderPair {
    char pad0[0x5a4];
    void *vs;
    void *ps;
};

struct RenderState {
    char pad0[0x163788];
    ShaderPair *cur;
};

extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);

struct nushadermtldesc_s;
struct numtl_s;

struct ShaderSlotEntry {
    i32 unk0;
    i32 refcount;
    u32 key;
    char pad[0x5b0 - 12];
};

class ShaderSlotsRetr {
  public:
    virtual void v0();
    virtual bool v1(ShaderMtlDescFilter *filter, char c, ShaderSlotEntry *slot, u32 key);
    virtual void v2(nushadermtldesc_s const *desc, numtl_s const *mtl);
    ShaderSlotEntry entries[1000];
    ShaderSlotEntry *Retrieve(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b, char c);
};

ShaderSlotEntry *ShaderSlotsRetr::Retrieve(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b, char c) {
    ShaderSlotsRetr *self = this;
    self->v2(desc, mtl);
    ShaderMtlDescFilter filter(desc, mtl, a, b);
    u32 key = 0;
    u32 out;
    ShaderSlotEntry *slot;
    i32 i;
    FUN_00693c70(&key, &filter, c != 0);
    for (i = 0; i < 1000; i++) {
        if (key == self->entries[i].key) {
            slot = &self->entries[i];
            if (slot) {
                slot->refcount++;
                return slot;
            }
            break;
        }
    }
    slot = (ShaderSlotEntry *)((Unk00692f20Mgr *)self)->Alloc((int *)&out);
    if (self->v1(&filter, c, slot, out)) {
        slot->refcount++;
        return slot;
    }
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
f32 NuVecDiffVU0(NUVEC *a, NUVEC *b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    f32 squared = x * x + y * y + z * z;
    return NuFsqrt(squared);
}

NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
    return (NUMTX *)D3DXMatrixMultiply((D3DXMATRIX *)dst, (D3DXMATRIX *)a, (D3DXMATRIX *)b);
}
