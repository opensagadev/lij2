// from lij1 nu2api/nulgt_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
extern "C" f32 NuFsqrt(f32 f);
extern "C" float _ftol2_sse(float a, float b);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct nuwind_s {
    u8 pad00[0x54];
    f32 phase;                   // 0x54
    f32 phase_speed_scale;       // 0x58
    f32 accumulated_time;        // 0x5c
    f32 scaled_accumulated_time; // 0x60
    f32 scale64;                 // 0x64
} NUWIND;

const f64 nu_wind_phase_scale = 1.0 / 256.0;

void NuWindAnimate(NUWIND *wind, f32 frame_time) {
    if (wind != NULL) {
        f32 phase = (f32)(nu_wind_phase_scale * wind->phase_speed_scale * frame_time + wind->phase);
        wind->phase = phase;
        if (phase >= 1.0f) {
            wind->phase = _ftol2_sse(phase, 1.0f);
        }
        wind->accumulated_time += frame_time;
        wind->scaled_accumulated_time += wind->scale64 * frame_time;
    }
}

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

typedef struct nuvec4_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
    f32 w; // 0xc
} NUVEC4;

struct numtx_s;
struct nuvec_s;
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m);
extern u32 g_unk00fd6d38;
extern u32 g_unk00fd6d34;
extern void *lij1_var_029ef2f4;

struct Unk6fcc10Vtx {
    f32 x, y, z;
};

extern u32 g_unk00fd6d3c;
extern NUVEC g_unk00f8c2c8[8];
extern i32 lij1_var_029f2794;

static f32 Unk726b80Fdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// from saga-pc nu2api/nu3d_includes.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
struct numtx_sTcs;
void NuVecMax(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecMax_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);
extern "C" void saga_fn_NuVecMin(NUVEC *dst, const NUVEC *a, const NUVEC *b);
void NuVecMin(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecMin_fn)(NUVEC *dst, const NUVEC *src, const struct numtx_sTcs *matrix);

typedef struct NUVEC4Tcs {
    u8 pad00[0x1f7c];

    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0x1f88
} NUVEC4Tcs;

struct NUVEC4Tcs;
typedef struct VuVec VuVec;
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVec : NUVEC4Tcs { // size 0x10

    VuVec();

    VuVec(f32 x, f32 y, f32 z, f32 w);

    VuVec(const VuVec *v);

    VuVec(const NUVEC4Tcs &v);

    VuVec &SetPoint(const NUVEC &v);
    VuVec &SetPoint(const NUVEC *v);
    VuVec &Set(const VuVec &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVec &a, const VuVec &b);
    f32 Dot(const VuVec &other) const;
    void Transform(VuVec *out, const struct numtx_sTcs *matrix) const;
    VuVec &operator=(const VuVec &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &operator[](i32 index);
    f32 operator[](i32 index) const;
    VuVec DividedBy(f32 value) const;
    f32 DotPc(const VuVec &other) const;
    VuVec &operator*=(f32 scale);
    VuVec &operator/=(f32 scale);
    VuVec &operator+=(const VuVec &other);
    VuVec &operator-=(const VuVec &other);
    VuVec operator+(const VuVec &other) const;
    VuVec operator-(const VuVec &other) const;
    VuVec operator-() const;
    VuVec operator*(f32 scale) const;
    VuVec operator*(i32 scale) const;
};

extern "C" f32 NuFsqrt(f32 f);

typedef struct numtx_sTcs { // size 0x40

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

        NUVEC4Tcs rows[4];
    }; // 0x00
} NUMTXTcs;

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

static inline void NuVecScaleInline(NUVEC &product, const NUVEC &v, f32 scale) {
    product.x = v.x * scale;
    product.y = v.y * scale;
    product.z = v.z * scale;
}

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    // size 0xc
    struct NUGSCN_s *scene;
    NUMTXTcs *special; // 0x4
    u8 pad08[0xbc];
    struct nudisplay_special_s *display_special; // 0xc4
};

struct NUGSCN_s;
struct nudisplay_list_s;
extern "C" void DisplayListUpdateSpecialTransformPS(struct nuhspecial_s *special, struct numtx_sTcs *matrix);

typedef struct NUGSCN_s {
    u8 pad00[0x110];
    struct nudisplay_list_s *display_list; // 0x110
    u8 pad114[0xc0];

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

typedef struct nudisplay_special_s {
    u8 pad00[0x80];
    NUVEC4Tcs bounds_min; // 0x80
    NUVEC4Tcs bounds_max; // 0x90
    NUVEC center;         // 0xa0
    u8 padac[0x14];
    i32 instance_ix; // 0xc0
    u8 padc4[0xc];
} NUDISPLAY_SPECIAL;

typedef struct nudisplay_list_s {
    u8 pad00[0x44];
    NUVEC4Tcs *clip_bounds; // 0x44
    u8 pad48[0x2c];

    union { // size 0x4
        u32 render_flags;

        struct {                               // size 0x4
            u32 used_this_frame : 1;           // 0x74:0
            u32 dynamic_used_this_frame : 1;   // 0x74:1 a material of the scene was given dynamic geometry
            u32 scene_used_this_frame : 1;     // 0x74:2 the visible instances were clipped this frame
            u32 sorted_this_frame : 1;         // 0x74:3
            u32 scene_supports_instancing : 1; // 0x74:4
            u32 material_layer_mask : 8;       // 0x74:5
            u32 is_a_clone : 1;                // 0x74:13
            u32 center_extent_bounds : 1;      // 0x74:14 portal boxes hold centre and half extent, not minimum and maximum
            u32 buffer : 1;                    // 0x74:15 index of the material_used and clip_used pair in use
            u32 scene_specials : 1;            // 0x74:16 the specials are not drawn with the scene
        };
    }; // 0x74

    u8 pad78[0x18];
} NUDISPLAY_LIST;

#pragma pack(push, 1)
#pragma pack(pop)

struct VuVec;
#pragma pack(push, 1)
#pragma pack(pop)

struct numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *);
typedef NUMTXTcs *(*NuSpecialGetDrawMtx_fn)(nuhspecial_s *special);

inline VuVec::VuVec() {
}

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

inline VuVec::VuVec(const VuVec *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVec::VuVec(const NUVEC4Tcs &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuVec operator*(f32 scale, const VuVec &v) {
    VuVec result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

inline void *VirtualStackAllocator::Alloc(u32 size) {
    u8 *memory = cursor;
    cursor += size;
    return memory;
}

inline void *operator new(u32 size, VirtualStackAllocator &allocator) {
    return allocator.Alloc(size);
}

extern "C" void xxxNuDisplayListUpdateSpecial(nuhspecial_s *special) {
    NUDISPLAY_LIST *scene = special->scene->display_list;
    NUDISPLAY_SPECIAL *display = special->display_special;
    NUMTXTcs matrix = *((NuSpecialGetDrawMtx_fn)NuSpecialGetDrawMtx)(special);
    NUVEC4Tcs corners[8];
    NUVEC4Tcs maximum;
    NUVEC4Tcs minimum;

    corners[0].x = display->bounds_min.x;
    corners[0].y = display->bounds_min.y;
    corners[0].z = display->bounds_min.z;
    corners[1].x = display->bounds_max.x;
    corners[1].y = display->bounds_max.y;
    corners[1].z = display->bounds_max.z;
    corners[2].x = display->bounds_min.x;
    corners[2].y = display->bounds_min.y;
    corners[2].z = display->bounds_max.z;
    corners[3].x = display->bounds_max.x;
    corners[3].y = display->bounds_max.y;
    corners[3].z = display->bounds_min.z;
    corners[4].x = display->bounds_min.x;
    corners[4].y = display->bounds_max.y;
    corners[4].z = display->bounds_min.z;
    corners[5].x = display->bounds_min.x;
    corners[5].y = display->bounds_max.y;
    corners[5].z = display->bounds_max.z;
    corners[6].x = display->bounds_max.x;
    corners[6].y = display->bounds_min.y;
    corners[6].z = display->bounds_min.z;
    corners[7].x = display->bounds_max.x;
    corners[7].y = display->bounds_min.y;
    corners[7].z = display->bounds_max.z;
    ((NuVecMin_fn)NuVecMin)(&corners[0].xyz, &corners[0].xyz, &matrix);
    ((NuVecMin_fn)NuVecMin)(&corners[1].xyz, &corners[1].xyz, &matrix);
    ((NuVecMin_fn)NuVecMin)(&corners[2].xyz, &corners[2].xyz, &matrix);
    ((NuVecMin_fn)NuVecMin)(&corners[3].xyz, &corners[3].xyz, &matrix);
    ((NuVecMin_fn)NuVecMin)(&corners[4].xyz, &corners[4].xyz, &matrix);
    ((NuVecMin_fn)NuVecMin)(&corners[5].xyz, &corners[5].xyz, &matrix);
    ((NuVecMin_fn)NuVecMin)(&corners[6].xyz, &corners[6].xyz, &matrix);
    ((NuVecMin_fn)NuVecMin)(&corners[7].xyz, &corners[7].xyz, &matrix);
    saga_fn_NuVecMin(&minimum.xyz, &corners[0].xyz, &corners[1].xyz);
    saga_fn_NuVecMin(&minimum.xyz, &minimum.xyz, &corners[2].xyz);
    saga_fn_NuVecMin(&minimum.xyz, &minimum.xyz, &corners[3].xyz);
    saga_fn_NuVecMin(&minimum.xyz, &minimum.xyz, &corners[4].xyz);
    saga_fn_NuVecMin(&minimum.xyz, &minimum.xyz, &corners[5].xyz);
    saga_fn_NuVecMin(&minimum.xyz, &minimum.xyz, &corners[6].xyz);
    saga_fn_NuVecMin(&minimum.xyz, &minimum.xyz, &corners[7].xyz);
    ((NuVecMax_fn)NuVecMax)(&maximum.xyz, &corners[0].xyz, &corners[1].xyz);
    ((NuVecMax_fn)NuVecMax)(&maximum.xyz, &maximum.xyz, &corners[2].xyz);
    ((NuVecMax_fn)NuVecMax)(&maximum.xyz, &maximum.xyz, &corners[3].xyz);
    ((NuVecMax_fn)NuVecMax)(&maximum.xyz, &maximum.xyz, &corners[4].xyz);
    ((NuVecMax_fn)NuVecMax)(&maximum.xyz, &maximum.xyz, &corners[5].xyz);
    ((NuVecMax_fn)NuVecMax)(&maximum.xyz, &maximum.xyz, &corners[6].xyz);
    ((NuVecMax_fn)NuVecMax)(&maximum.xyz, &maximum.xyz, &corners[7].xyz);
    if ((scene->render_flags & 0x4000) != 0) {
        NUVEC4Tcs center;
        __declspec(align(16)) NUVEC4Tcs extent;
        center.x = minimum.x + maximum.x;
        center.y = minimum.y + maximum.y;
        center.z = minimum.z + maximum.z;
        NuVecScaleInline(center.xyz, center.xyz, 0.5f);
        extent.x = maximum.x - minimum.x;
        extent.y = maximum.y - minimum.y;
        extent.z = maximum.z - minimum.z;
        NuVecScaleInline(extent.xyz, extent.xyz, 0.5f);
        center.w = NuFsqrt(extent.y + extent.x + extent.z);
        scene->clip_bounds[display->instance_ix * 2] = center;
        scene->clip_bounds[display->instance_ix * 2 + 1] = extent;
    } else {
        scene->clip_bounds[display->instance_ix * 2] = minimum;
        scene->clip_bounds[display->instance_ix * 2 + 1] = maximum;
    }
    DisplayListUpdateSpecialTransformPS(special, &matrix);
}

void FUN_0064adc0(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value, f32 far_value) {
    NUVEC4 v[32];
    NUVEC4 centre;
    NUVEC axis[8];
    i32 i;

    v[4].x = axes[0].x;
    v[4].y = axes[0].y;
    v[4].z = axes[0].z;
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = axes[2].x + axes[0].x;
    v[0].y = axes[2].y + axes[0].y;
    v[0].z = axes[2].z + axes[0].z;
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = axes[1].x + axes[0].x;
    v[1].y = axes[1].y + axes[0].y;
    v[1].z = axes[1].z + axes[0].z;
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = axes[3].x + axes[0].x;
    v[2].y = axes[3].y + axes[0].y;
    v[2].z = axes[3].z + axes[0].z;
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    axis[4].x = Unk726b80Fdiv(1.0f, NuFsqrt(axis[0].x * axis[0].x + axis[0].y * axis[0].y + axis[0].z * axis[0].z));
    axis[4].y = Unk726b80Fdiv(1.0f, NuFsqrt(axis[1].x * axis[1].x + axis[1].y * axis[1].y + axis[1].z * axis[1].z));
    axis[4].z = Unk726b80Fdiv(1.0f, NuFsqrt(axis[2].x * axis[2].x + axis[2].y * axis[2].y + axis[2].z * axis[2].z));
    if (g_unk00fd6d3c < 250) {
        ((u32 *)g_unk00fd6d34)[g_unk00fd6d3c] = g_unk00fd6d34;
        ((u32 *)lij1_var_029ef2f4)[g_unk00fd6d3c] = 8;
        g_unk00fd6d3c++;
    }
    for (i = 0; i < 8; i++) {
        NUVEC4 *second = &v[1];
        lij1_var_029f2794 += 2;
        axis[3].x = (g_unk00f8c2c8[i].x * axis[0].x + g_unk00f8c2c8[i].y * axis[0].y + g_unk00f8c2c8[i].z * axis[0].z) * axis[4].x;
        axis[3].y = (g_unk00f8c2c8[i].x * axis[1].x + g_unk00f8c2c8[i].y * axis[1].y + g_unk00f8c2c8[i].z * axis[1].z) * axis[4].y;
        axis[3].z = (g_unk00f8c2c8[i].x * axis[2].x + g_unk00f8c2c8[i].y * axis[2].y + g_unk00f8c2c8[i].z * axis[2].z) * axis[4].z;
        v[0].x = axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
        v[0].y = axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
        v[0].z = axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
        axis[3].x = (g_unk00f8c2c8[(i + 1) & 7].x * axis[0].x + g_unk00f8c2c8[(i + 1) & 7].y * axis[0].y +
                     g_unk00f8c2c8[(i + 1) & 7].z * axis[0].z) *
                    axis[4].x;
        axis[3].y = (g_unk00f8c2c8[(i + 1) & 7].x * axis[1].x + g_unk00f8c2c8[(i + 1) & 7].y * axis[1].y +
                     g_unk00f8c2c8[(i + 1) & 7].z * axis[1].z) *
                    axis[4].y;
        axis[3].z = (g_unk00f8c2c8[(i + 1) & 7].x * axis[2].x + g_unk00f8c2c8[(i + 1) & 7].y * axis[2].y +
                     g_unk00f8c2c8[(i + 1) & 7].z * axis[2].z) *
                    axis[4].z;
        second->x = axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
        second->y = axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
        second->z = axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
        v[0].x += centre.x;
        v[0].y += centre.y;
        v[0].z += centre.z;
        second->x += centre.x;
        second->y += centre.y;
        second->z += centre.z;
        v[2].x = v[0].x + offset->x * 5.0;
        v[2].y = v[0].y + offset->y * 5.0;
        v[2].z = v[0].z + offset->z * 5.0;
        v[3].x = second->x + offset->x * 5.0;
        v[3].y = second->y + offset->y * 5.0;
        v[3].z = second->z + offset->z * 5.0;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34].x = v[0].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34].y = v[0].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34].z = v[0].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 1].x = v[2].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 1].y = v[2].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 1].z = v[2].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 2].x = v[3].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 2].y = v[3].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 2].z = v[3].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 3].x = v[0].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 3].y = v[0].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 3].z = v[0].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 4].x = v[3].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 4].y = v[3].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 4].z = v[3].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 5].x = second->x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 5].y = second->y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 5].z = second->z;
        g_unk00fd6d34 += 6;
    }
}
