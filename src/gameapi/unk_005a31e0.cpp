// from lb1 batman/unk_004f6ca0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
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

struct numtl_s;
struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
i32 NuStrICmp(const char *a, const char *b);

static void NuVec4Copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static void NuVecAddInline(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static void NuVecSubInline(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static void NuVecScaleInline(f32 *dst, f32 *src, f32 s) {
    dst[0] = src[0] * s;
    dst[1] = src[1] * s;
    dst[2] = src[2] * s;
}

extern "C" void NuVecCross(struct nuvec_s *out, const struct nuvec_s *left, const struct nuvec_s *right);

void NuVecMtxTransform(struct nuvec_s *out, struct nuvec_s *v, struct numtx_s *m);

static void NuVecCrossInline(f32 *out, f32 *a, f32 *b) {
    NuVecCross((struct nuvec_s *)out, (struct nuvec_s *)a, (struct nuvec_s *)b);
}

static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m) {
    NuVecMtxTransform((struct nuvec_s *)out, (struct nuvec_s *)v, (struct numtx_s *)m);
}

static void NuMtxMulAffineInline(f32 *dst, f32 *a, f32 *b) {
    __declspec(align(16)) f32 t[16];
    t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
    t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
    t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
    t[3] = 0.0f;
    t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
    t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
    t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
    t[7] = 0.0f;
    t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
    t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
    t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
    t[11] = 0.0f;
    t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
    t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
    t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
    t[15] = 1.0f;
    NuMtxCopyInline(dst, t);
}

struct nuvec4_s;

struct __declspec(align(16)) VuVec {
    f32 x, y, z, w;

    VuVec(f32 x, f32 y, f32 z, f32 w) {
        NuVec4Set(&this->x, x, y, z, w);
    }

    VuVec() {
    }

    VuVec(const nuvec_s &v) {
        NuVec4Set(&x, ((f32 *)&v)[0], ((f32 *)&v)[1], ((f32 *)&v)[2], 1.0f);
    }

    VuVec(const nuvec4_s &v) {
        NuVec4Set(&x, ((f32 *)&v)[0], ((f32 *)&v)[1], ((f32 *)&v)[2], ((f32 *)&v)[3]);
    }

    VuVec &operator=(const VuVec &v) {
        NuVec4Copy(&x, (f32 *)&v.x);
        return *this;
    }

    VuVec &operator=(const nuvec_s &v) {
        f32 *src = (f32 *)&v;
        NuVec4Set(&x, src[0], src[1], src[2], 1.0f);
        return *this;
    }

    VuVec &operator+=(const VuVec &v) {
        NuVecAddInline(&x, &x, (f32 *)&v.x);
        return *this;
    }

    VuVec &operator-=(const VuVec &v) {
        f32 *src = (f32 *)&v;
        NuVecSubInline(&x, &x, src);
        return *this;
    }

    VuVec &operator*=(f32 s) {
        NuVecScaleInline(&x, &x, s);
        return *this;
    }

    VuVec &operator/=(f32 s) {
        f32 inv = 1.0f / s;
        NuVecScaleInline(&x, &x, inv);
        return *this;
    }

    VuVec operator+(const VuVec &v) const {
        VuVec r;
        NuVecAddInline(&r.x, (f32 *)&x, (f32 *)&v.x);
        return r;
    }

    VuVec operator-(const VuVec &v) const {
        f32 *a = (f32 *)&x;
        VuVec r;
        NuVecSubInline(&r.x, a, (f32 *)&v.x);
        return r;
    }

    VuVec operator*(f32 s) const {
        VuVec r;
        NuVecScaleInline(&r.x, (f32 *)&x, s);
        return r;
    }

    VuVec operator/(f32 s) const {
        VuVec r;
        f32 inv = 1.0f / s;
        r.x = x * inv;
        r.y = y * inv;
        r.z = z * inv;
        return r;
    }

    VuVec operator^(const VuVec &v) const {
        VuVec r;
        NuVecCrossInline(&r.x, (f32 *)&x, (f32 *)&v.x);
        return r;
    }
};

inline VuVec operator*(f32 s, const VuVec &v) {
    f32 *src = (f32 *)&v;
    VuVec r;
    NuVecScaleInline(&r.x, src, s);
    return r;
}

struct __declspec(align(16)) VuMtx {
    f32 m[16];

    VuMtx(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i, f32 j, f32 k, f32 l, f32 m, f32 n, f32 o, f32 p) {
        NuVec4Set(this->m, a, b, c, d);
        NuVec4Set(this->m + 4, e, f, g, h);
        NuVec4Set(this->m + 8, i, j, k, l);
        NuVec4Set(this->m + 12, m, n, o, p);
    }

    VuMtx() {
    }

    VuMtx(const f32 *s) {
        NuMtxCopyInline(m, (f32 *)s);
    }

    VuMtx &operator=(const VuMtx &s) {
        NuMtxCopyInline(m, (f32 *)s.m);
        return *this;
    }

    VuMtx &operator*=(const VuMtx &b) {
        NuMtxMulAffineInline(m, m, (f32 *)b.m);
        return *this;
    }

    VuMtx operator*(const VuMtx &b) const {
        VuMtx r;
        NuMtxMulAffineInline(r.m, (f32 *)m, (f32 *)b.m);
        return r;
    }
};

inline VuVec operator*(const VuVec &v, const VuMtx &m) {
    VuVec r;
    NuVecMtxTransformInline(&r.x, (f32 *)&v.x, (f32 *)m.m);
    return r;
}

extern "C" void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
class InteractiveDisplay;
struct WORLDINFO_s;
struct nugscn_s;
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
struct nuhspecial_s;
union variptr_u;

struct nuhspecial_s {
    struct nugscn_s *scene; // 0x0
    u8 pad04[0x8];
};

typedef struct numtl_s {
    u8 pad00[0x54];
    f32 diffuse_r; // 0x54
    f32 diffuse_g; // 0x58
    f32 diffuse_b; // 0x5c
    u8 pad60[0x264];
} NUMTL;

class DynamicMaterialManager {
  public:
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static u32 StringToHash(char const *str);
    static i32 IsDynamicMaterial(numtl_s *mtl);
    numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

    static DynamicMaterialManager m_oSingleton;

    numtl_s *mtls[0x20]; // 0x000
    u32 b[0x40];         // 0x080
    u32 c[0x40];         // 0x180
};

struct IDMTL_s;
struct IDVEC2_s;

class InteractiveDisplay {
  public:
    InteractiveDisplay();

    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
    virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
    virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
    virtual void DumpLevel(WORLDINFO_s *world);                              // 3
    virtual i32 GetDoesLevelLoadRender() const;                              // 4
    virtual const char *GetClassNameA() const;                               // 5
    virtual i32 GetUsesStrobePattern() const;                                // 6
    virtual i32 GetUsesWhiteNoise() const;                                   // 7
    virtual i32 GetUsesInterlacePattern() const;                             // 8
    virtual i32 GetUsesOverlayTexture() const;                               // 9
    virtual void Update(f32 dt);                                             // 10
    virtual void Render();                                                   // 11
    virtual i32 ShouldUpdate() const;                                        // 12
    virtual i32 IsVisible() const;                                           // 13
    virtual i32 RenderWhenPaused() const;                                    // 14
    virtual i32 IsCameraTarget() const;                                      // 15
    virtual i32 IsInteractiveMode() const;                                   // 16
    virtual f32 GetDisplayAspectRatio() const;                               // 17
    virtual void LoadSettings(char *name);                                   // 18
    virtual f32 GetTextScaleMultiplier() const;                              // 19
    virtual void UpdateGameCamera(nuvec_s &pos, nuvec_s &target);            // 20
    virtual i32 IsCameraTransitioning() const;                               // 21

    // The colour scaled by the material's; a dynamic material's only with force.
    static u32 MakeColour32(u8 r, u8 g, u8 b, u8 a, numtl_s *mtl, i32 force) {
        i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
        if (mtl != 0 && (!dyn || force != 0)) {
            r = (u8)(i32)(mtl->diffuse_r * (f32)r);
            g = (u8)(i32)(mtl->diffuse_g * (f32)g);
            b = (u8)(i32)(mtl->diffuse_b * (f32)b);
        }
        return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
    }

    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
    void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl, f32 depth) const;
    i32 Unk005c3ed0(WORLDINFO_s *world);
    void UpdateWhiteNoise(f32 dt);
    void RenderWhiteNoise(f32 alpha) const;
    void UpdateInGameSurfaceData();
    void UpdateBackgroundAlpha(f32 dt);
    void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character, i32 alt) const;
    void Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame, f32 alpha, f32 alpha2, i32 u0, i32 u1);
    i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw);
    void Unk005c5070(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
    void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
    void Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl, u32 colour, i32 closed, i32 aspect, f32 *cap_a, f32 *cap_b);
    void Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
    void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
    void Unk005c3f20(const VuVec &v);
    static const char *Unk005c3f50();
    char *Unk005c3f60();
    IDMTL_s *Unk005c3f70() const;
    char *Unk005c3f80();
    u8 Unk005c3f90() const;
    void RenderStrobePattern();
    void RenderInterlacePattern();
    void RenderOverlay();
    void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
    void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl, f32 depth, i32 flag) const;
    void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *colour, numtl_s *mtl, f32 depth) const;
    void Unk005c3fd0(void *a, void *b);
    void Unk005c40b0(f32 *out, f32 *in) const;
    void Unk005c4310(f32 *out, f32 x, f32 y, f32 z) const;
    void Unk005c4550(f32 *screen, f32 x, f32 y, f32 z) const;
    __declspec(noinline) void Unk005c45a0(f32 x, f32 y, f32 z) const;
    void FUN_00512eb0(f32 level, numtl_s *mtl); // levels_unk.cpp
    char *Unk004f7000();
    i32 Unk004f6d40() const;

    // Defined in credits_unk.cpp.
    static i32 m_bForceAllVisible;

    // The 16-aligned members make VC8 start the fields at 0x10.
    u8 pad_level_name[0x4];
    char level_name[0x40];      // 0x010
    char transition_name[0x40]; // 0x050
    nuhspecial_s screen;        // 0x090
    f32 f9c;                    // 0x09c, length of vc0
    f32 fa0;                    // 0x0a0, length of v0d0
    u8 pad0a4[0x8];
    VuVec vb0;  // 0x0b0
    VuVec vc0;  // 0x0c0
    VuVec v0d0; // 0x0d0
    VuVec ve0;  // 0x0e0, vc0 x v0d0
    VuVec vf0;  // 0x0f0
    VuVec v100; // 0x100
    VuVec v110; // 0x110, camera - vb0
    VuMtx m120; // 0x120
    VuMtx m160; // 0x160
    f32 f1a0;   // 0x1a0, length of v1d0
    u8 pad1a4[0x1b0 - 0x1a4];
    VuVec v1b0;                 // 0x1b0
    VuVec v1c0;                 // 0x1c0
    VuVec v1d0;                 // 0x1d0
    VuVec v1e0;                 // 0x1e0, v1c0 x v1d0
    VuVec v1f0;                 // 0x1f0
    VuVec v200;                 // 0x200
    VuVec v210;                 // 0x210
    f32 f220;                   // 0x220
    i32 i224;                   // 0x224
    i32 i228;                   // 0x228
    f32 depth;                  // 0x22c
    i32 reverse_direction;      // 0x230
    f32 f234;                   // 0x234
    f32 f238;                   // 0x238, strobe phase
    char background_name[0x40]; // 0x23c
    char overlay_name[0x40];    // 0x27c
    IDMTL_s *background_mtl;    // 0x2bc
    IDMTL_s *overlay_mtl;       // 0x2c0
    IDMTL_s *interlace_mtl;     // 0x2c4
    IDMTL_s *strobe_mtl;        // 0x2c8
    IDMTL_s *white_noise_mtl;   // 0x2cc
    u16 noise[50];              // 0x2d0
    f32 f334;                   // 0x334
    f32 transition;             // 0x338
    i32 i33c;                   // 0x33c
};

extern WORLDINFO_s *WORLD;

i32 InteractiveDisplay::IsCameraTarget() const {
    if (IsInteractiveMode() || IsCameraTransitioning()) {
        return 1;
    }
    return 0;
}

i32 InteractiveDisplay::ShouldUpdate() const {
    if (i228 && !NuStrICmp((char *)WORLD, level_name)) {
        return 1;
    }
    return 0;
}
