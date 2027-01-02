// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct NUVEC4 {
    // size 0x10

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

struct numtl_s;
struct NUVEC4;
typedef struct VuVec VuVec;
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVec : NUVEC4 { // size 0x10

    VuVec();

    VuVec(f32 x, f32 y, f32 z, f32 w);

    VuVec(const VuVec *v);

    VuVec(const NUVEC4 &v);

    VuVec &SetPoint(const NUVEC &v);
    VuVec &SetPoint(const NUVEC *v);
    VuVec &Set(const VuVec &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVec &a, const VuVec &b);
    f32 Dot(const VuVec &other) const;
    void Transform(VuVec *out, const struct numtx_s *matrix) const;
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

f32 NuFloorF(f32 value);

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

extern "C" f32 NuTrigTable[32768];

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

typedef struct numtluvanim_s {
    // size 0x14
    u8 u_mode;
    u8 v_mode; // 0x1
    u8 pad02[0x2];
    f32 u_amplitude; // 0x4
    f32 v_amplitude; // 0x8
    f32 u_frequency; // 0xc
    f32 v_frequency; // 0x10
} NUMTLUVANIM;

typedef struct nushadermtldesc_s {
    u8 pad00[0x10c];
    i32 animation_ids[4];        // 0x10c
    f32 animation_offsets[4][2]; // 0x11c
    u8 pad13c[0x8];
    NUMTLUVANIM uv_animations[4]; // 0x144
    u8 pad194[0x24];

    union {              // size 0x4
        u32 layer_flags; /* PC_SHADER_LAYER_* */

        struct {                         // size 0x4
            u32 normal_map : 1;          // 0x1b8:0
            u32 parallax_map : 1;        // 0x1b8:1
            u32 fresnel : 1;             // 0x1b8:2
            u32 phong : 1;               // 0x1b8:3
            u32 aniso : 1;               // 0x1b8:4
            u32 envmap_cube : 1;         // 0x1b8:5
            u32 layer1 : 1;              // 0x1b8:6
            u32 layer2 : 1;              // 0x1b8:7
            u32 layer3 : 1;              // 0x1b8:8
            u32 water : 1;               // 0x1b8:9
            u32 refraction : 1;          // 0x1b8:10
            u32 layer_bit_11 : 1;        // 0x1b8:11
            u32 variant : 1;             // 0x1b8:12
            u32 vertex_displacement : 1; // 0x1b8:13
            u32 vtf_normal_map : 1;      // 0x1b8:14
            u32 shinemap : 1;            // 0x1b8:15
            u32 glow : 1;                // 0x1b8:16
            u32 gooch : 1;               // 0x1b8:17
            u32 layer_bit_18 : 1;        // 0x1b8:18
            u32 envmap_lighting : 1;     // 0x1b8:19
            u32 reflectivity2 : 1;       // 0x1b8:20
            u32 dapple : 1;              // 0x1b8:21
            u32 wind : 1;                // 0x1b8:22
            u32 layer_bit_23 : 1;        // 0x1b8:23
            u32 layer_bit_24 : 1;        // 0x1b8:24
            u32 aniso_flip : 1;          // 0x1b8:25
            u32 layer_bit_26 : 1;        // 0x1b8:26
            u32 edge_lighting : 1;       // 0x1b8:27
            u32 fractal : 1;             // 0x1b8:28
            u32 refracted_glass : 1;     // 0x1b8:29
            u32 lego : 1;                // 0x1b8:30
            u32 prelight_fx : 1;         // 0x1b8:31
        } layer;
    }; // 0x1b8

    u8 pad1bc[0x4c];
} NUSHADERMTLDESC;

typedef struct numtl_s {
    u8 pad00[0x30];
    struct numtl_s *next; // 0x30
    u8 pad34[0x47];
    u8 disable_u_animation; // 0x7b
    u8 disable_v_animation; // 0x7c
    u8 pad7d[0x37];
    NUSHADERMTLDESC shader; // 0xb4
    u8 pad2bc[0x8];
} NUMTL;

extern "C" void NuMtlSetUVOffsetPS(NUMTL *material, u32 layer, f32 u, f32 v);
struct nudisplay_list_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern "C" void NuDisplayListAnimateMtls(f32 frame_time);

typedef struct nudisplay_list_s {
    u8 pad00[0x4c];
    u32 material_count;        // 0x4c
    NUMTL **display_materials; // 0x50
    u8 pad54[0x38];
    struct PC_MATERIAL_ANIM_SET *material_animations; // 0x8c
} NUDISPLAY_LIST;

typedef struct PC_MATERIAL_ANIM_SET {
    // size 0x10
    NUDISPLAY_LIST *scene;
    i32 material_count;                // 0x4
    i32 *material_indices;             // 0x8
    struct PC_MATERIAL_ANIM_SET *next; // 0xc
} PC_MATERIAL_ANIM_SET;

typedef struct nudisplaylistmanager_s {
    u8 pad00[0x5ec];
    i32 loading_critical_section;              // 0x5ec
    PC_MATERIAL_ANIM_SET *material_animations; // 0x5f0
} NUDISPLAYLISTMANAGER;

extern "C" NUDISPLAYLISTMANAGER display_list_manager;
#pragma pack(push, 1)
#pragma pack(pop)
struct VuVec;
#pragma pack(push, 1)
#pragma pack(pop)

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

extern "C" void NuThreadCriticalSectionBegin(i32);
extern "C" void NuThreadCriticalSectionEnd(i32);

inline VuVec::VuVec(const VuVec *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVec::VuVec(const NUVEC4 &v) {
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

extern NUDISPLAYLISTMANAGER display_list_manager;

void NuDisplayListAnimateMtls(f32 frame_time) {
    static f32 FrameMaterialAnimationTime = 0;
    PC_MATERIAL_ANIM_SET *set;
    FrameMaterialAnimationTime += frame_time;
    NuThreadCriticalSectionBegin(display_list_manager.loading_critical_section);
    for (set = display_list_manager.material_animations; set != NULL; set = set->next) {
        i32 index;
        NUDISPLAY_LIST *scene = set->scene;
        for (index = 0; index < set->material_count; ++index) {
            NUMTL *material = scene->display_materials[set->material_indices[index]];
            i32 layer;
            if (material->disable_u_animation == 1 || material->disable_v_animation == 1) {
                continue;
            }
            for (layer = 0; layer < 4; ++layer) {
                NUMTLUVANIM *animation;
                f32 u;
                f32 v;
                if (material->shader.animation_ids[layer] == -1) {
                    continue;
                }
                animation = &material->shader.uv_animations[layer];
                u = 0.0f;
                switch (animation->u_mode) {
                    case 2:
                        material->shader.animation_offsets[layer][0] += frame_time * animation->u_frequency;
                        material->shader.animation_offsets[layer][0] -= NuFloorF(material->shader.animation_offsets[layer][0]);
                        u = material->shader.animation_offsets[layer][0];
                        break;
                    case 3:
                        u = NuTrigTable[((i32)(animation->u_frequency * FrameMaterialAnimationTime * 65536.0) >> 1) & 0x7fff] *
                            animation->u_amplitude;
                        break;
                    case 4:
                        u = NuTrigTable[((0x4000 - (i32)(animation->u_frequency * FrameMaterialAnimationTime * -65536.0)) >> 1) & 0x7fff] *
                            animation->u_amplitude;
                        break;
                }
                v = 0.0f;
                switch (animation->v_mode) {
                    case 2:
                        material->shader.animation_offsets[layer][1] += frame_time * animation->v_frequency;
                        material->shader.animation_offsets[layer][1] -= NuFloorF(material->shader.animation_offsets[layer][1]);
                        v = material->shader.animation_offsets[layer][1];
                        break;
                    case 3:
                        v = NuTrigTable[((i32)(animation->v_frequency * FrameMaterialAnimationTime * 65536.0) >> 1) & 0x7fff] *
                            animation->v_amplitude;
                        break;
                    case 4:
                        v = NuTrigTable[((0x4000 - (i32)(animation->v_frequency * FrameMaterialAnimationTime * -65536.0)) >> 1) & 0x7fff] *
                            animation->v_amplitude;
                        break;
                }
                NuMtlSetUVOffsetPS(material, layer, u, v);
            }
        }
    }
    NuThreadCriticalSectionEnd(display_list_manager.loading_critical_section);
}
