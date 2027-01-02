// from saga-pc nu2api/nu3d_pc_includes.cpp

#include "../nu2api/nucore/common.h"
#include <vector>
struct PC_TEXTURE_RESOURCE;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct gameobject_s;

typedef struct NUVEC4 {
    u8 pad00[0x10];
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

struct bolt_s;
struct NUVEC4;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GRAPHICS_RENDER_TEXTURE;
typedef struct PC_EFFECT_SURFACE PC_EFFECT_SURFACE;

struct PC_EFFECT_SURFACE {                                                                             // size 0x1c
    struct GRAPHICS_RENDER_TEXTURE *texture;                                                           // 0x00
    u8 owns_texture; /* 0x05..0x07 alignment padding; no char arrays, so locals carry no /GS cookie */ // 0x04
    struct PC_TEXTURE_RESOURCE *surface;                                                               // 0x08
    u16 level;                                                                                         // 0x0c
    u16 unknown_0e;                                                                                    // 0x0e
    u32 face;                                                                                          // 0x10
    u16 width;                                                                                         // 0x14
    u16 height;                                                                                        // 0x16
    i16 registry_index; /* 0x1a..0x1b alignment padding */                                             // 0x18
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
    void Attach(struct GRAPHICS_RENDER_TEXTURE *, i32, bool);
    static void ReleaseResources();
    static void RestoreResources();
    struct GRAPHICS_RENDER_TEXTURE *GetTexture();
    u16 GetLevel();
    u32 GetFace();
    u16 GetWidth();
    u16 GetHeight();
    void CopyFrom(PC_EFFECT_SURFACE *source);
};

typedef struct GRAPHICS_RENDER_TEXTURE GRAPHICS_RENDER_TEXTURE;
typedef struct PC_FRAMEBUFFER PC_FRAMEBUFFER;
typedef struct NU_POST_BLOOM_PARAMETERS NU_POST_BLOOM_PARAMETERS;

struct NU_POST_BLOOM_PARAMETERS {
    // size 0x54
    i32 enabled;
    u8 pad04[0x1c];
    f32 blend; // 0x20
    u8 pad24[0x30];
};

typedef struct NU_POST_DOF_PARAMETERS {
    // size 0x18
    i32 enabled;
    u8 pad04[0xc];
    i32 mode; // 0x10
    u8 pad14[0x4];
} NU_POST_DOF_PARAMETERS;

struct POST_SHADER_PROGRAM {
    u8 pad00[0x10];
};

struct GRAPHICS_RENDER_TEXTURE {
    u8 pad00[0x8];
    u16 depth; // 0x8
    u8 pad0a[0x2];

    union { // size 0x1c
        u8 unknown_0c[0x1c];

        struct {                    // size 0x1c
            u16 original_mip_count; // 0x0c
            u16 reserved_0e;        // 0x0e
            u32 texture_type;       // 0x10
            i32 format;             // 0x14
            i32 usage;              // 0x18
            i32 pool;               // 0x1c

            union { // size 0x4
                u32 flags;

                struct {                        // size 0x4
                    u32 sampler_unknown_0 : 8;  // 0x20:0
                    u32 address_u : 3;          // 0x20:8
                    u32 address_v : 3;          // 0x20:11
                    u32 address_w : 3;          // 0x20:14
                    u32 min_filter : 3;         // 0x20:17
                    u32 mag_filter : 3;         // 0x20:20
                    u32 mip_filter : 3;         // 0x20:23
                    u32 sampler_unknown_26 : 6; // 0x20:26
                };
            }; // 0x20

            // Second word of the sampler tuple.
            u32 sampler_extra; // 0x24
        };
    }; // 0x0c

    u8 pad28[0x8];
};

struct PC_FRAMEBUFFER {           // size 0xa4
    PC_EFFECT_SURFACE targets[5]; // 0x00
    u32 clear_colour[5];          // 0x8c
    i32 changed;                  // 0xa0
    PC_FRAMEBUFFER();
    ~PC_FRAMEBUFFER();
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x10d8];
} GAMEOBJECT;

typedef struct bolt_s {
    u8 pad00[0xc4];
    f32 scale; // 0xc4
    u8 padc8[0x3b];
    u8 index; // 0x103
    u8 pad104[0x34];
} BOLT;

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

#pragma pack(push, 1)
#pragma pack(pop)
struct PC_FRAMEBUFFER;

class NuPostFilterGen { // size 0xc
  public:
    NuPostFilterGen();

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();

    virtual void initTextureResources(i32, i32) {
    }

    virtual void destroyTextureResources() {
    }

    virtual void render() {
    }

    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();
    virtual PC_FRAMEBUFFER *getInputFbo();
    void releaseAllResources();
    static void copy(GRAPHICS_RENDER_TEXTURE *, PC_FRAMEBUFFER *);
    static void copy(GRAPHICS_RENDER_TEXTURE *, GRAPHICS_RENDER_TEXTURE *, PC_FRAMEBUFFER *);
    bool enabled;              // 0x4
    u8 unknown_005[3];         // 0x5
    PC_FRAMEBUFFER *input_fbo; // 0x8
};

class NuPostFilter : public NuPostFilterGen { // size 0xc
};

struct NU_POST_BLOOM_PARAMETERS;

class NuMainFilterGen : public NuPostFilter { // size 0x128
  public:
    NuMainFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32, i32);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();

    virtual bool isEnabled() {
        return active_filter_count != 0;
    }

    void preprocessBlurTextures(GRAPHICS_RENDER_TEXTURE *color, GRAPHICS_RENDER_TEXTURE *normal);
    void preprocessDofMotionBlur(GRAPHICS_RENDER_TEXTURE *depth);
    void SetFilterEnabled(i32 filter, bool enable);
    bool isFilterEnabled(i32 filter);
    void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
    void setBloomParameters(const NU_POST_BLOOM_PARAMETERS *parameters);
    void SetMotionBlur(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
    void setAccumulationParameters(i32 frames, f32 blend, f32 mode);
    POST_SHADER_PROGRAM *programs[18];           // 0x00c
    GRAPHICS_RENDER_TEXTURE *blur_texture;       // 0x054
    PC_FRAMEBUFFER *blur_fbo;                    // 0x058
    GRAPHICS_RENDER_TEXTURE *downsample_texture; // 0x05c
    f32 blur_gain;                               // 0x060
    i32 downsample_lod;                          // 0x064
    const NU_POST_BLOOM_PARAMETERS *bloom;       // 0x068
    f32 blur_radius;                             // 0x06c
    f32 dof_strength;                            // 0x070
    f32 dof_near;                                // 0x074
    f32 dof_far;                                 // 0x078
    f32 dof_blur;                                // 0x07c
    i32 dof_mode;                                // 0x080
    i32 dof_bias;                                // 0x084
    bool dof_enabled;                            // 0x088
    bool bloom_enabled;                          // 0x089
    bool motion_blur_enabled;                    // 0x08a
    u8 unknown_08b;                              // 0x08b
    i32 active_filter_count;                     // 0x08c
    NUMTX motion_previous;                       // 0x090
    NUMTX motion_current;                        // 0x0d0
    f32 motion_scale;                            // 0x110
    f32 motion_maximum;                          // 0x114
    f32 motion_falloff;                          // 0x118
    i32 accumulation_frames;                     // 0x11c
    f32 accumulation_blend;                      // 0x120
    f32 accumulation_weight_exponent;            // 0x124
};

class NuMainFilter : public NuMainFilterGen { // size 0x160
  public:
    NuMainFilter();
    void RenderBloom();
    void ResizeTextures(i32 width, i32 height);
    virtual void initResources();
    virtual void initTextureResources(i32, i32);
    virtual void destroyResources();
    virtual void destroyTextureResources();
    virtual void render();
    PC_EFFECT_SURFACE texture_surface;                // 0x128
    PC_FRAMEBUFFER *platform_fbo;                     // 0x144
    struct POST_SHADER_PROGRAM *platform_programs[2]; // 0x148
    i32 platform_uniforms[4];                         // 0x150
};

template <class T, i32 COUNT> class NuObjectPool {
  public:
    struct Slot {
        u8 storage[(sizeof(T) + 15) & ~15];
    };

    NuObjectPool();

    i32 GetSize() {
        return COUNT;
    }

    T *Get(i32 index) {
        return reinterpret_cast<T *>(&slots[index]);
    }

    bool Contains(T *object);
    i32 IsOccupied(i32 index);
    void SetOccupied(i32 index, bool used);
    void Free(T *object);
    T *Allocate();
    Slot slots[COUNT];
    i8 occupied[(COUNT + 7) / 8];
    i32 next;
};

template <class T, i32 COUNT> NuObjectPool<T, COUNT>::NuObjectPool() {
    memset(occupied, 0, sizeof(occupied));
    next = 0;
}

template <class T, i32 COUNT> bool NuObjectPool<T, COUNT>::Contains(T *object) {
    i32 index = reinterpret_cast<Slot *>(object) - slots;
    return index >= 0 && index < COUNT;
}

template <class T, i32 COUNT> i32 NuObjectPool<T, COUNT>::IsOccupied(i32 index) {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, i32 COUNT> void NuObjectPool<T, COUNT>::SetOccupied(i32 index, bool used) {
    i32 bit = index & 7;
    if (used) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

template <class T, i32 COUNT> void NuObjectPool<T, COUNT>::Free(T *object) {
    i32 index = reinterpret_cast<Slot *>(object) - slots;
    SetOccupied(index, false);
    next = index;
}

template <class T, i32 COUNT> T *NuObjectPool<T, COUNT>::Allocate() {
    i32 i;
    for (i = next; i < COUNT; ++i) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            next = (i + 1) % COUNT;
            return reinterpret_cast<T *>(&slots[i]);
        }
    }
    for (i = 0; i < next; ++i) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            next = (i + 1) % COUNT;
            return reinterpret_cast<T *>(&slots[i]);
        }
    }
    return NULL;
}

template <class T, i32 COUNT> void *operator new(size_t, NuObjectPool<T, COUNT> &pool) {
    return pool.Allocate();
}

struct POST_SHADER_PROGRAM;

extern "C" NuObjectPool<POST_SHADER_PROGRAM, 64> PostShaderProgramPool;
