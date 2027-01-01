// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "nudynamiclight_unk.h"
#include "pc/devicestatecache_unk.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"
#include "nulightstate_unk.h"
#include <math.h>
#include <string.h>
extern i32 PCDeviceSamplerInvalidation[][2];

// from lij1 nu2api/numath/nuvec4_unk.cpp
#include <stddef.h>
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdlib.h>

struct VirtualStackAllocator {
    u8 pad00[0x4];
    i32 current; // 0x4
    i32 Alloc(i32 size, i32 align);
    u8 pad08[0x8];
};

i32 VirtualStackAllocator::Alloc(i32 size, i32 align) {
    if (align <= 0) {
        align = size;
        if (size >= 0x10) {
            align = 0x10;
        }
    }
    i32 result = (current + align - 1) & ~(align - 1);
    current = result + size;
    return result;
}

// from lij1 nu2api/nu3d/unk_0066abe0.cpp
class PC_SHADER_MATERIAL_FILTER {
  public:
    struct VertexBits {
        u32 unk0 : 8;
        u32 has_diffuse : 1;
        u32 tex_coord_sets : 2;
        u32 unk11 : 5;
        u32 skin_a : 1;
        u32 skin_b : 1;
        u32 raw : 1;
        u32 group : 1;
        u32 unk20 : 2;
        u32 skin_alt : 1;
        u32 unk23 : 1;
        u32 water : 1;
        u32 plant : 1;
        u32 unk26 : 6;
    };

    struct Desc {
        u8 pad0[0x3c];
        i32 unk38;
        u8 pad3c[0x8];
        i32 unk48;
        u8 pad4c[0xf0];

        union {
            u32 flags13c;
            VertexBits vertex;
        };

        u8 pad140[0x74];
        u8 flags1b4;
        u8 pad1b5[3];
        u32 flags1b8;
        u32 flags1bc;
        u8 pad1c0[0x24];
        i32 extra_texture;
        i32 environment_texture;
    };

    Desc *desc;
    u32 pad4;
    i32 count;
    u32 padc;
    u8 filtered;
    u8 flag11;
    u8 flag12;
    u8 flag13;
    u8 flag14;
    u8 flag15;
    u8 flag16;
    u8 flag17;
    u32 pad18;
    i32 unk1c;

    // Force-inlined copies of the layer tests GetVertexFlags expands.
    bool LayerPresent(i32 layer) {
        switch (layer) {
            case 0:
                return true;
            case 1:
                return (desc->flags1b8 & 0x40) && ((u8 *)desc)[0x44] != 0xff;
            case 2:
                return (desc->flags1b8 & 0x80) && ((u8 *)desc)[0x45] != 0xff;
            case 3:
                return (desc->flags1b8 & 0x100) && ((u8 *)desc)[0x46] != 0xff;
            default:
                return false;
        }
    }

    bool LayerUsed(i32 layer) {
        if (layer != 0 && count <= 1) {
            return false;
        }
        if (filtered) {
            return LayerPresent(layer) && layer == 0 && (desc->flags1b4 & 1);
        }
        return LayerPresent(layer);
    }

    bool EnoughLayers(i32 layer) {
        if (filtered && (desc->flags1b4 & 0xf) == 0) {
            return false;
        }
        return LayerUsed(layer) && (i32)((desc->flags13c >> 9) & 3) >= layer;
    }

    bool LayerVertexFlag8(i32 layer) {
        if ((filtered && (desc->flags1b4 & 0xf) == 0) || layer != 0) {
            return false;
        }
        return (desc->flags13c >> 8) & 1 ? true : false;
    }

    bool HasVertexRaw() {
        return desc->vertex.raw;
    }

    bool HasVertexSkin() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && !desc->vertex.skin_alt;
    }

    bool HasVertexSkinAlt() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && desc->vertex.skin_alt;
    }

    bool HasVertexGroup() {
        return desc->vertex.group;
    }

    bool HasWaterCoefAmplitude() {
        return desc->vertex.water;
    }

    bool HasVertexPlant() {
        return desc->vertex.plant;
    }

    u8 HasPrelightFx() {
        return filtered || flag16 ? 0 : (u8)(desc->flags1b8 >> 31);
    }

    u32 GetVertexFlags();
    bool HasLayerVertexFlag8(i32 layer);

    struct LayerWord {
        u32 flags;
        u32 flags4;
    };

    LayerWord GetLayerWord();

    bool UnfilteredHasLayer(i32 layer);
    bool HasLayer(i32 layer);
    i32 HasEnoughLayers(i32 layer);
    i32 Unk_0066ae40();
    i32 Unk_0066ae90();
    i32 Unk_0066aea0();
    i32 Unk_0066aeb0();
    i32 Unk_0066aec0();
    i32 Unk_0066b050();
    i32 Unk_0066ae60();
    i32 Unk_0066aed0();
    i32 Unk_0066aef0();
    i32 Unk_0066af10();
    i32 Unk_0066af30();
    i32 FUN_005d7a30();
    i32 Unk_0066af80();
    i32 FUN_005d79e0();
    i32 Unk_0066afd0();
    i32 Unk_0066aff0();
    i32 Unk_0066b010();
    bool HasExtraTexture();
    bool HasEnvironmentTexture();
};

// from lij1 nu2api/shader_parser_util.cpp
#include <vector>

struct VirtualStackAllocatorLb1_5d74c0 { // size 0x10
    u8 owns_memory;                      // 0x0
    u8 *cursor;                          // 0x4
    u8 *end;                             // 0x8
    u8 *base;                            // 0xc
    VirtualStackAllocatorLb1_5d74c0();
    VirtualStackAllocatorLb1_5d74c0(i32);
    VirtualStackAllocatorLb1_5d74c0(void *, u32);
    VirtualStackAllocatorLb1_5d74c0(VirtualStackAllocatorLb1_5d74c0 &, u32);
    ~VirtualStackAllocatorLb1_5d74c0();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocatorLb1_5d74c0 &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(u32 size) {
        u8 *memory = cursor;
        cursor += size;
        return memory;
    }

    void Reset() {
        cursor = base;
    }
};

inline void *operator new(u32 size, VirtualStackAllocatorLb1_5d74c0 &allocator) {
    return allocator.Alloc(size);
}

extern "C" u32 ShaderDeclarationFlags(u8, u8, u8);

extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
    return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) | (pixel ? 0x1000u : 0u) | 0x20u;
}

// from lij1 nu2api/nu3d/unk_00671490.cpp
struct Unk_00671770 {
    u32 FUN_005d78b0();
    char *p; // 0x0
    u8 pad04[0xc];
    u8 flag; // 0x10
    u8 pad11[0x3];
};

u32 Unk_00671770::FUN_005d78b0() {
    if (flag == 0 && (*(u8 *)(p + 0x1b5) & 4)) {
        return *(f32 *)(p + 0x94) < 1.0f;
    }
    return 0;
}

i32 PC_SHADER_MATERIAL_FILTER::FUN_005d7a30() {
    if (!filtered && (desc->pad1b5[0] & 1) && desc->unk38 > unk1c) {
        return 1;
    }
    return 0;
}

i32 PC_SHADER_MATERIAL_FILTER::FUN_005d79e0() {
    if (!filtered && (desc->flags1bc & 8) && desc->unk38 > unk1c) {
        return 1;
    }
    return 0;
}

// from lij1 nu2api/nu3d/unk_00673d10.cpp
#include <stdio.h>

struct ShaderMtlVertexBits {
    u32 unk0 : 8;        // 0x0
    u32 has_diffuse : 1; // 0x0
    u32 unk9 : 7;        // 0x0
    u32 skin_a : 1;      // 0x0
    u32 skin_b : 1;      // 0x0
    u32 raw : 1;         // 0x0
    u32 group : 1;       // 0x0
    u32 unk20 : 2;       // 0x0
    u32 skin_alt : 1;    // 0x0
    u32 unk23 : 1;       // 0x0
    u32 water : 1;       // 0x0
    u32 plant : 1;       // 0x0
    u32 unk26 : 2;       // 0x0
    u32 fast_blend : 1;  // 0x0
    u32 unk29 : 3;       // 0x0
};

struct ShaderMtlLayerBits {
    u32 normal_map : 1;      // 0x0
    u32 parallax_map : 1;    // 0x0
    u32 fresnel : 1;         // 0x0
    u32 phong : 1;           // 0x0
    u32 aniso : 1;           // 0x0
    u32 envmap_cube : 1;     // 0x0
    u32 unk6 : 3;            // 0x0
    u32 water : 1;           // 0x0
    u32 refraction : 1;      // 0x0
    u32 unk11 : 2;           // 0x0
    u32 vertex_fetch : 1;    // 0x0
    u32 vtf_normal : 1;      // 0x0
    u32 shinemap : 1;        // 0x0
    u32 unk16 : 1;           // 0x0
    u32 gooch : 1;           // 0x0
    u32 car_paint : 1;       // 0x0
    u32 diffuse_env : 1;     // 0x0
    u32 reflectivity2 : 1;   // 0x0
    u32 dapple : 1;          // 0x0
    u32 wind : 1;            // 0x0
    u32 unk23 : 2;           // 0x0
    u32 aniso_flip : 1;      // 0x0
    u32 lightmapped : 1;     // 0x0
    u32 unk27 : 1;           // 0x0
    u32 fractal : 1;         // 0x0
    u32 refracted_glass : 1; // 0x0
    u32 lego : 1;            // 0x0
    u32 prelight_fx : 1;     // 0x0
};

struct ShaderMtlSelectorBits {
    u32 plant_wind : 1;           // 0x0
    u32 wind_only : 1;            // 0x0
    u32 lightmap_smooth : 1;      // 0x0
    u32 diffuse_env_specular : 1; // 0x0
    u32 diffuse_env_fresnel : 1;  // 0x0
    u32 smooth_specular : 1;      // 0x0
    u32 modulate_ambient : 1;     // 0x0
    u32 fractal_bump : 1;         // 0x0
    u32 dont_receive_shadow : 1;  // 0x0
    u32 fresnel_edge_alpha : 1;   // 0x0
    u32 fresnel_centre_alpha : 1; // 0x0
    u32 swizzle_normal_maps : 1;  // 0x0
    u32 fresnel_fin_alpha : 1;    // 0x0
    u32 unk13 : 4;                // 0x0
    u32 flip_parallax : 1;        // 0x0
    u32 lightmap_uv_set : 2;      // 0x0
    u32 unk20 : 12;               // 0x0
};

struct ShaderMtlFilterDesc {
    u8 pad00[0x48];
    i32 specular_tid; // 0x48
    u8 pad4c[0x44];
    f32 fresnel; // 0x90
    u8 pad94[0x14];
    u8 lightmap_uv; // 0xa8
    u8 pada9[0x93];

    union { // 0x13c
        u32 vertex_flags;
        ShaderMtlVertexBits vertex;
    };

    u8 pad140[0x74];
    u8 shadow_layers : 4; // 0x1b4
    u8 point_lights : 3;  // 0x1b4
    u8 spot_lights : 1;   // 0x1b4
    u8 pad1b5[0x3];

    union { // 0x1b8
        u32 layer_flags;
        ShaderMtlLayerBits layer;
    };

    ShaderMtlSelectorBits selector; // 0x1bc
    u8 pad1c0[0x2c];
};

struct ShaderMtlFilterMtl {
    u8 pad00[0x40];
    u32 attributes; // 0x40
};

struct ShaderMtlFilterView {
    ShaderMtlFilterDesc *descriptor; // 0x0
    ShaderMtlFilterMtl *material;    // 0x4
    i32 profile;                     // 0x8
    u8 flags;                        // 0xc
    u8 padd[0x10 - 0xd];
    u8 variant10;     // 0x10
    u8 unk11;         // 0x11
    u8 normal_path;   // 0x12
    u8 motion_path;   // 0x13
    u8 depth_path;    // 0x14
    u8 deferred_path; // 0x15
    u8 variant16;     // 0x16
    u8 blended_path;  // 0x17
    i8 target_count;  // 0x18
    u8 pad19[3];
    i32 parameter; // 0x1c
    bool LacksVariantAndLayerFlag12() const;

    u8 HasAniso() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.aniso;
    }

    u8 HasEnvmapCube() const {
        return variant10 != 0 ? 0 : descriptor->layer.envmap_cube;
    }

    u8 HasShinemap() const {
        return variant10 != 0 ? 0 : descriptor->layer.shinemap;
    }

    u8 HasWater() const {
        return variant10 != 0 ? 0 : descriptor->layer.water;
    }

    u8 HasVertexFetch() const {
        return variant10 != 0 ? 0 : descriptor->layer.vertex_fetch;
    }

    u8 HasVtfNormal() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.vtf_normal;
    }

    u8 HasGooch() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.gooch;
    }

    u8 HasCarPaint() const {
        return variant10 != 0 ? 0 : descriptor->layer.car_paint;
    }

    u8 HasDiffuseEnv() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.diffuse_env;
    }

    // Always false on PC (0x69a1f0, 0x69a2c0).
    bool HasNoExtraLayer() const {
        return false;
    }

    bool HasNoExtraLighting() const {
        return false;
    }

    u8 HasDapple() const {
        return variant10 != 0 ? 0 : descriptor->layer.dapple;
    }

    u8 HasFractal() const {
        return variant10 != 0 ? 0 : descriptor->layer.fractal;
    }

    u8 HasLego() const {
        return variant10 != 0 ? 0 : descriptor->layer.lego;
    }

    u8 HasPrelightFx() const {
        return variant10 != 0 || variant16 != 0 ? 0 : descriptor->layer.prelight_fx;
    }

    u8 HasDiffuseEnvFresnel() const {
        return variant10 != 0 ? 0 : descriptor->selector.diffuse_env_fresnel;
    }

    u8 HasSmoothSpecular() const {
        return variant10 != 0 ? 0 : descriptor->selector.smooth_specular;
    }

    u8 ModulatesAmbient() const {
        return variant10 != 0 ? 0 : descriptor->selector.modulate_ambient;
    }

    u8 HasFractalBump() const {
        return variant10 != 0 ? 0 : descriptor->selector.fractal_bump;
    }

    u8 HasFresnelEdgeAlpha() const {
        return variant10 != 0 ? 0 : descriptor->selector.fresnel_edge_alpha;
    }

    u8 HasFresnelCentreAlpha() const {
        return variant10 != 0 ? 0 : descriptor->selector.fresnel_centre_alpha;
    }

    u8 HasFresnelFinAlpha() const {
        return variant10 != 0 ? 0 : descriptor->selector.fresnel_fin_alpha;
    }

    u8 FlipsParallax() const {
        return variant10 != 0 ? 0 : descriptor->selector.flip_parallax;
    }

    u32 GetPointLightCount() const {
        return variant10 != 0 ? 0 : descriptor->point_lights;
    }

    u32 GetSpotLightCount() const {
        return variant10 != 0 ? 0 : descriptor->spot_lights;
    }

    u8 HasFresnel() const {
        if (variant10 == 0 && descriptor->layer.fresnel) {
            return descriptor->fresnel < 1.0f;
        }
        return 0;
    }

    u8 HasRefractedGlass() const {
        if (variant10 == 0 && descriptor->layer.refracted_glass && profile > 1) {
            return 1;
        }
        return 0;
    }

    u8 HasRefractedGlassSm11() const {
        if (variant10 == 0 && descriptor->layer.refracted_glass && profile == 1) {
            return 1;
        }
        return 0;
    }

    u8 HasSmoothLightmap() const {
        if (variant10 == 0 && descriptor->layer.lightmapped && (descriptor->selector.lightmap_smooth || (flags & 0x40)) &&
            descriptor->lightmap_uv > 0) {
            return 1;
        }
        return 0;
    }

    u8 IsVariantOrLayerFlag12() const {
        if (variant10 == 0 && variant16 == 0 && !(descriptor->layer_flags & 0x1000)) {
            return 0;
        }
        return 1;
    }

    bool HasLayerVertexFlag8() const {
        if (variant10 != 0 && descriptor->shadow_layers == 0) {
            return false;
        }
        return descriptor->vertex.has_diffuse;
    }

    bool HasSpecular() const {
        return variant10 == 0 ? descriptor->specular_tid > parameter : false;
    }

    u8 IsAlphaBlended() const {
        return (material->attributes & 0xf) != 0;
    }

    u8 HasWind() const {
        return descriptor->layer.wind;
    }

    u8 HasPlantWind() const {
        return descriptor->selector.plant_wind;
    }

    u8 HasWindOnly() const {
        return descriptor->selector.wind_only;
    }

    u8 ReceivesShadow() const {
        return !descriptor->selector.dont_receive_shadow;
    }

    u8 SwizzlesNormalMaps() const {
        return descriptor->selector.swizzle_normal_maps;
    }

    bool HasVertexRaw() const {
        return descriptor->vertex.raw;
    }

    bool HasVertexGroup() const {
        return descriptor->vertex.group;
    }

    bool HasWaterCoefAmplitude() const {
        return descriptor->vertex.water;
    }

    bool HasVertexPlant() const {
        return descriptor->vertex.plant;
    }

    u8 HasVertexFastBlend() const {
        return descriptor->vertex.fast_blend;
    }
};

bool ShaderMtlFilterView::LacksVariantAndLayerFlag12() const {
    i32 flagged = variant10 != 0 || variant16 != 0 || (descriptor->layer_flags & 0x10) != 0;
    return (u8)flagged == 0;
}

// from lij1 nu2api/shader_parser_util.cpp
#include <vector>

template <class T> class CSList {
  public:
    CSList() : first(NULL), last(NULL), count(0) {
    }

    T *First();
    T *First() const;
    T *Last();
    void Clear();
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

template <class T> T *CSList<T>::First() const {
    return first;
}

template <class T> T *CSList<T>::Last() {
    return last;
}

template <class T> void CSList<T>::Clear() {
    last = NULL;
    first = NULL;
    count = 0;
}

template <class T> void CSList<T>::InsertBefore(T *entry, T *position) {
    if (position != NULL) {
        entry->next = position;
        entry->previous = position->previous;
        if (position->previous != NULL) {
            position->previous->next = entry;
        } else {
            first = entry;
        }
        position->previous = entry;
        count++;
    } else {
        entry->next = first;
        entry->previous = NULL;
        if (first != NULL) {
            first->previous = entry;
        }
        if (last == NULL) {
            last = entry;
        }
        count++;
        first = entry;
    }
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

template <class T> i32 CSList<T>::Count() {
    return count;
}

struct VirtualStackAllocatorLb1 { // size 0x10
    u8 owns_memory;               // 0x0
    u8 *cursor;                   // 0x4
    u8 *end;                      // 0x8
    u8 *base;                     // 0xc
    VirtualStackAllocatorLb1();
    VirtualStackAllocatorLb1(i32);
    VirtualStackAllocatorLb1(void *, u32);
    VirtualStackAllocatorLb1(VirtualStackAllocatorLb1 &, u32);
    ~VirtualStackAllocatorLb1();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocatorLb1 &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(u32 size) {
        u8 *memory = cursor;
        cursor += size;
        return memory;
    }

    void Reset() {
        cursor = base;
    }
};

inline void *operator new(u32 size, VirtualStackAllocatorLb1 &allocator) {
    return allocator.Alloc(size);
}

struct ShaderLexicalSliceLb1;
extern char ShaderLexicalClasses[256];
extern "C" void ShaderLexicalClassesInit(void);
#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

struct ShaderCompilerBufferAllocator { // size 0x10
    char *data;                        // 0x0
    i32 length;                        // 0x4
    i32 capacity;                      // 0x8
    u8 owns_memory;                    // 0xc
    ShaderCompilerBufferAllocator(i32, bool);
    ShaderCompilerBufferAllocator(VirtualStackAllocatorLb1 &, i32);
    ~ShaderCompilerBufferAllocator();
    char *CopyText();
    void Resize(i32);
    void AppendBytes(const char *, i32);
    i32 Find(const char *text, i32 start);
    bool MatchesAt(i32 start, const char *text);
    void OverwriteText(i32 start, const char *text);
    void WriteBytes(i32 offset, const void *source, i32 count);
    void AppendText(const char *);
    ShaderCompilerBufferAllocator &operator<<(const char *);
    ShaderCompilerBufferAllocator &operator<<(i32);
    void AppendInt(i32);
    void AppendSlice(const ShaderLexicalSliceLb1 &slice);
    ShaderCompilerBufferAllocator &operator<<(const ShaderLexicalSliceLb1 &slice);
    void AppendChar(char value);
    char *TerminatedText();

    i32 GetLength() {
        return length;
    }

    char *GetData() {
        return data;
    }

    void Clear() {
        length = 0;
    }

    void SetLength(i32 new_length) {
        if (capacity < new_length) {
            Resize(new_length);
        }
        length = new_length;
    }
};

struct ShaderLexicalReader { // size 0x1

    ShaderLexicalReader() {
        ShaderLexicalClassesInit();
    }

    bool IsDigitChar(char c);
    bool Next(ShaderCompilerBufferAllocator *input, i32 *cursor, struct ShaderLexicalSliceLb1 *slice);
    i32 IsWordChar(u8 c);
    i32 IsTokenChar(u8 c);
    i32 IsSpecialToken(const char *token);
};

inline i32 ShaderLexicalReader::IsSpecialToken(const char *token) {
    return (ShaderLexicalClasses[(u8)token[0]] & SHADER_CHAR_OPERATOR) != 0 || strcmp(token, "defined") == 0;
}

struct ShaderLexicalSliceLb1 { // size 0x8
    const char *begin;         // 0x0
    i32 length;                // 0x4

    ShaderLexicalSliceLb1(const char *text, i32 size) : begin(text), length(size) {
    }

    bool Equals(const char *text);
    bool StartsWith(const char *text);
    char *HeapCopy();
    char *ArenaCopy(VirtualStackAllocatorLb1 *arena);
    i32 AsInteger(i32 skipped_prefix);
    const char *GetBegin();
    const char *At(i32 offset);
    bool NotEquals(const char *text);
};

struct ShaderLexicalTokenPredicate {
    i32 IsSpecialToken(const char *);
};

i32 ShaderLexicalTokenPredicate::IsSpecialToken(const char *token) {
    return (ShaderLexicalClasses[(u8)token[0]] & SHADER_CHAR_OPERATOR) != 0 || strcmp(token, "defined") == 0;
}

// from lij1 nu2api/nu3d/unk_00671490.cpp
struct Unk_00671550_def {
    u8 pad00[0x20];
    i32 expansion_state; // 0x20
};

struct Unk_00671550 {
    u8 pad00[0x57c];
    Unk_00671550_def *definitions[0x104]; // 0x57c
    u8 pad98c[0x3f0];
    i32 definition_count; // 0xd7c
    void ResetDefinitionExpansion();
};

void Unk_00671550::ResetDefinitionExpansion() {
    for (i32 i = 0; i < definition_count; ++i) {
        definitions[i]->expansion_state = 0;
    }
}

void Unk_005d84d0(void) {
    for (i32 i = 0; i != 16; i++) {
        ((u32(*)[2])PCDeviceSamplerInvalidation)[i][0] = 0xffffffff;
        ((u32(*)[2])PCDeviceSamplerInvalidation)[i][1] = 0xffffffff;
    }
}

struct NuMotionFilterGen_febd0 {
    u8 unk_00[0x30];
    NUMTX previous; // 0x30
    NUMTX current;  // 0x70
    f32 scale;      // 0xb0
    f32 maximum;    // 0xb4
    f32 falloff;    // 0xb8
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuMotionFilterGen_febd0::SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    this->previous = *previous;
    this->current = *current;
    this->scale = scale;
    this->maximum = maximum;
    this->falloff = falloff;
}

extern "C" f32 PostGaussianWeight(f32 x, f32 y, f32 sigma) {
    f32 exponent = -(x * x + y * y) / (2.0f * sigma * sigma);
    f32 numerator = (f32)exp((f64)exponent);
    f32 variance = 6.2831855f * sigma * sigma;
    f32 denominator = (f32)sqrt((f64)variance);
    return numerator / denominator;
}

struct nueffecttex_s;

struct NuPostFilterGen {
    NuPostFilterGen();

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void unk_vf1c();
    virtual void resetAll();
    virtual bool isEnabled();
    void releaseAllResources();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct nushaderprogram_s;

struct Unk006fe540Shaders {
    void *vertex;
    void *pixel;
};

extern NuPostFilterGen *g_filterParams;

extern NuPostFilterGen *g_unk029f3e08;

extern NuPostFilterGen *g_unk029f3e0c;

extern NuPostFilterGen *g_v6ff600B;

struct UnkRenderTexFilter;

struct UnkGraphicsRenderTexture;

struct Unk006fe540Shaders;

struct Unk006fe5bloom { // bloom parameters, only the fields used here
    u32 pad0[7];
    f32 iterations; // 0x1c
    u32 pad20;
    f32 threshold; // 0x24
};

struct NU_POST_DOF_PARAMETERS {
    u32 unk0;
    f32 strength;      // 0x04
    f32 near_distance; // 0x08
    f32 far_distance;  // 0x0c
    i32 unk10;
    i32 bias; // 0x14
    u8 mode;  // 0x18
};

struct NuMainFilterGen : NuPostFilterGen {
    void SetFilterEnabled(i32 filter, bool enable);
    void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
    void SetBloomParameters(Unk006fe5bloom *parameters);
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
    void Unk_005d8780(i32 a, f32 b, f32 c, i32 d);
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void reset();
    void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
    void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

    // +8 (program) .. +0x18: the dof / motion blur shader variants
    Unk006fe540Shaders *program0c;
    Unk006fe540Shaders *program10;
    Unk006fe540Shaders *program14;
    Unk006fe540Shaders *program18;
    u8 pad1c[0x44 - 0x1c];
    nushaderprogram_s *program44; // 0x44
    nushaderprogram_s *program48; // 0x48
    u8 pad4c[4];
    Unk006fe540Shaders *program50; // 0x50
    u8 pad54[0xc8 - 0x54];
    u16 u54;                  // 0xc8, saga's dof_enabled/bloom_enabled (one word store here)
    bool motion_blur_enabled; // 0xca
    u8 u57;                   // 0xcb
    u8 padcc[4];
    i32 active_filter_count; // 0xd0
    u8 padd4[0x175 - 0xd4];
    u8 dof_mode; // 0x175
    u8 pad176[2];
    f32 dof_strength; // 0x178
    f32 dof_near;     // 0x17c
    f32 dof_far;      // 0x180
    u8 pad184[0x18c - 0x184];
    i32 dof_bias; // 0x18c
    u8 pad190[0x1a8 - 0x190];
    NUMTX motion_previous; // 0x1a8
    NUMTX motion_current;  // 0x1e8
    f32 motion_scale;      // 0x228
    f32 motion_maximum;    // 0x22c
    f32 motion_falloff;    // 0x230
    u8 pad234[0x238 - 0x234];
    i32 unk124; // 0x238
    f32 unk128; // 0x23c
    f32 unk12c; // 0x240
    i32 unk130; // 0x244
};

inline NuPostFilterGen::NuPostFilterGen() : enabled(false) {
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::SetFilterEnabled(i32 filter, bool enable) {
    bool &flag = ((bool *)&u54)[filter];
    if (enable) {
        if (!flag) {
            ++active_filter_count;
            flag = true;
        }
    } else if (flag) {
        --active_filter_count;
        flag = false;
    }
}

void NuMainFilterGen::SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters) {
    dof_strength = parameters->strength;
    dof_near = parameters->near_distance;
    dof_far = parameters->far_distance;
    dof_bias = parameters->bias;
    dof_mode = parameters->mode;
}

void NuMainFilterGen::Unk_005d8780(i32 a, f32 b, f32 c, i32 d) {
    unk124 = a;
    unk128 = b;
    unk12c = c;
    unk130 = d;
}

struct UnkGraphicsRenderTexture;

struct UnkGraphicsRenderTexture;

struct PC_POST_BUFFER_PROXY {
    i32 unk00;
    i32 kind;
    u8 enabled;
    u8 resolved;
    void Resolve();
    void SetProxy(i32 a, i32 b, u8 c, u8 d);
};

void PC_POST_BUFFER_PROXY::SetProxy(i32 a, i32 b, u8 c, u8 d) {
    unk00 = a;
    kind = b;
    enabled = c;
    resolved = d;
}

struct Unk_006feff0_s {
    u8 unk_00[0x14];
    i32 current;  // 0x14
    f32 minimum;  // 0x18
    f32 maximum;  // 0x1c
    i32 step;     // 0x20
    i32 original; // 0x24
    void Init(i32 value, f32 low, f32 high, i32 count);
};

void Unk_006feff0_s::Init(i32 value, f32 low, f32 high, i32 count) {
    maximum = high;
    minimum = low;
    current = value;
    step = count < 1 ? 1 : count;
    original = value;
}

void NuPostFiltersResetAll(void) {
    if (g_unk029f3e08) {
        g_unk029f3e08->resetAll();
    }
    if ((NuPostFilterGen *)g_filterParams) {
        ((NuPostFilterGen *)g_filterParams)->resetAll();
    }
    if (g_unk029f3e0c) {
        g_unk029f3e0c->resetAll();
    }
    if ((NuPostFilterGen *)g_v6ff600B) {
        ((NuPostFilterGen *)g_v6ff600B)->resetAll();
    }
}

struct FilterParamsSrc {
    char pad0[4];
    f32 a, b, c;
    u32 unk10;
    u32 e;
    u8 d; // 0x18
};

struct FilterParamsDst {
    u8 pad00[0x175 - 0x0];
    u8 d; // 0x175
    u8 pad176[2];
    f32 a, b, c; // 0x178
    u8 pad184[0x18c - 0x184];
    u32 e; // 0x18c
};

void FilterParamsSet(FilterParamsSrc *s) {
    FilterParamsDst *p = (FilterParamsDst *)g_filterParams;
    if (p != 0) {
        p->a = s->a;
        p->b = s->b;
        p->c = s->c;
        p->e = s->e;
        p->d = s->d;
    }
}

struct Unk_006ff570Main {
    u8 pad00[0x1a8];
    NUMTX previous;
    // 0x98
    NUMTX current;
    // 0xd8
    f32 scale;
    // 0x118
    f32 maximum;
    // 0x11c
    f32 falloff; // 0x120
};

struct Unk_006ff570Motion {
    char pad0[0x30];
    NUMTX previous; // 0x30
    NUMTX current;  // 0x70
    f32 scale;      // 0xb0
    f32 maximum;    // 0xb4
    f32 falloff;    // 0xb8
};

// from saga-pc nu2api/nu3d_includes.cpp
void Unk_005da230(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    Unk_006ff570Main *main = (Unk_006ff570Main *)(NuPostFilterGen *)g_filterParams;
    if (main == 0) {
        return;
    }
    main->previous = *previous;
    main->current = *current;
    main->scale = scale;
    main->maximum = maximum;
    main->falloff = falloff;
    Unk_006ff570Motion *motion = (Unk_006ff570Motion *)g_unk029f3e0c;
    motion->previous = *previous;
    motion->current = *current;
    motion->scale = scale;
    motion->maximum = maximum;
    motion->falloff = falloff;
}

struct View6ff600A {
    u8 pad00[0x238 - 0x0];
    i32 f124;
    f32 f128;
    f32 f12c;
    i32 f130;
};

struct View6ff600B {
    u8 pad00[0x14 - 0x0];
    i32 f10;
    f32 f14;
    f32 f18;
    i32 f1c;
    i32 f20;
};

void FUN_005da2e0(i32 a, f32 b, f32 c, i32 d) {
    View6ff600A *p = (View6ff600A *)g_filterParams;
    if (p != 0) {
        p->f124 = a;
        p->f128 = b;
        p->f12c = c;
        p->f130 = d;
        if ((View6ff600B *)g_v6ff600B != 0) {
            View6ff600B *q = (View6ff600B *)g_v6ff600B;
            i32 *r = (i32 *)(View6ff600B *)g_v6ff600B + 0x14 / 4;
            q->f18 = c;
            q->f14 = b;
            q->f10 = a;
            if (d < 1) {
                d = 1;
            }
            q->f1c = d;
            q->f20 = *r;
        }
    }
}

struct nueffecttex_s;

struct UnkRenderTexFilter;

void NuDataPortEntry::Push(i32 v, i32 k) {
    ++refs;
    u04 = v;
    u00 = k;
}

void NuPostFilterGen::releaseAllResources() {
    destroyTextureResources();
    destroyResources();
}

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
#include <stdarg.h>
#include <float.h>
struct IDirect3DPixelShader9;
struct IDirect3DVertexShader9;
struct PCEffectTexView;
struct UnkGraphicsRenderTexture;
struct nueffecttex_s;
struct IDirect3DPixelShader9;
struct IDirect3DVertexShader9;
struct PCEffectTexView;
struct UnkGraphicsRenderTexture;
struct nueffecttex_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

extern "C" void NuVecCrossLb1(NUVECLb1 *out, const NUVECLb1 *left, const NUVECLb1 *right);
extern "C" float NuVecNormLb1(NUVECLb1 *out, NUVECLb1 *v);
struct nushaderprogram_s;
struct UnkRenderTexFilter;
struct NU_POST_DOF_PARAMETERSLb1;

struct Unk006fe540ShadersLb1 {
    IDirect3DVertexShader9 *vertex; // 0x0
    IDirect3DPixelShader9 *pixel;   // 0x4
};

struct NuPostFilterGenLb1 {
    NuPostFilterGenLb1();

    virtual ~NuPostFilterGenLb1() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();
    void releaseAllResources();

    bool enabled; // 0x04
};

struct NuPostFilter : NuPostFilterGenLb1 {
    NuPostFilter();

    virtual ~NuPostFilter() {
    }

    i32 program; // 0x08
    static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, nushaderprogram_s *program,
                     nueffecttex_s *extra);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
};

struct NuBloomParameters {
    u8 pad00[0x4];
    f32 near_angle; // 0x4
    f32 near_scale; // 0x8
    f32 far_angle;  // 0xc
    f32 far_scale;  // 0x10
    f32 intensity;  // 0x14
    u8 pad18[0x8];
    f32 blend; // 0x20
    u8 pad24[0x4];
    i32 directional;          // 0x28
    f32 direction[3];         // 0x2c
    f32 direction_near_angle; // 0x38
    f32 direction_far_scale;  // 0x3c
    f32 direction_far_angle;  // 0x40
    f32 direction_near_scale; // 0x44
    f32 direction_bias;       // 0x48
};

struct NuMainFilterGenLb1 : NuPostFilterGenLb1 {
    NuMainFilterGenLb1();

    virtual ~NuMainFilterGenLb1() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void render();
    virtual bool isEnabled();
    void SetFilterEnabled(i32 filter, bool enable);
    void SetDofParameters(const NU_POST_DOF_PARAMETERSLb1 *parameters);
    void SetBloomParameters(NuBloomParameters *parameters);
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
    void Unk_006fdda0(i32 a, f32 b, f32 c, i32 d);
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void reset();
    void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
    void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

    i32 program; // 0x08
    // 0x0c .. 0x18: the dof / motion blur shader variants, then render's
    Unk006fe540ShadersLb1 *programs[14]; // 0x0c
    nushaderprogram_s *program44;        // 0x44
    nushaderprogram_s *program48;        // 0x48
    u8 pad4c[4];
    Unk006fe540ShadersLb1 *program50; // 0x50

    union {
        u16 u54; // 0x54, one word store in initResources

        struct {
            bool dof_enabled;   // 0x54
            bool bloom_enabled; // 0x55
        };
    };

    bool motion_blur_enabled;          // 0x56
    u8 u57;                            // 0x57
    i32 active_filter_count;           // 0x58
    nueffecttex_s *blur_texture;       // 0x5c
    nueffecttex_s *downsample_texture; // 0x60
    nueffecttex_s *texture64;          // 0x64
    i32 texture64_size;                // 0x68
    u32 texture64_levels;              // 0x6c
    f32 blur_gain;                     // 0x70
    u32 downsample_lod;                // 0x74
    f32 blur_radius;                   // 0x78
    NuBloomParameters *bloom;          // 0x7c
    f32 dof_strength;                  // 0x80
    f32 dof_near;                      // 0x84
    f32 dof_far;                       // 0x88
    f32 dof_blur;                      // 0x8c
    i32 dof_mode;                      // 0x90
    i32 dof_bias;                      // 0x94
    NUMTX motion_previous;             // 0x98
    NUMTX motion_current;              // 0xd8
    f32 motion_scale;                  // 0x118
    f32 motion_maximum;                // 0x11c
    f32 motion_falloff;                // 0x120
    i32 unk124;                        // 0x124
    f32 unk128;                        // 0x128
    f32 unk12c;                        // 0x12c
    i32 unk130;                        // 0x130
};

struct NuSpeedBlurCam {
    u8 pad00[0x88];
    f32 scale; // 0x88
};

struct NuSpeedBlurFilterGen : NuPostFilterGenLb1 {
    NuSpeedBlurFilterGen();

    virtual ~NuSpeedBlurFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    NUVEC4 computeBlurVec();

    i32 program; // 0x08
    u8 pad0c[0x14 - 0xc];
    nueffecttex_s *texture; // 0x14
    NuSpeedBlurCam *cam;    // 0x18
};

typedef struct NU_POST_DOF_PARAMETERSLb1 {
    // size 0x18
    i32 enabled;
    u8 pad04[0xc];
    i32 mode; // 0x10
    u8 pad14[0x4];
} NU_POST_DOF_PARAMETERSLb1;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader);

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);

void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *tex, u32 low, u32 high);

void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first, i32 second, i32 third);

void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first, i32 second);

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
void FUN_006e84b0();
void FUN_006f49e0(i32 mode);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;
extern i32 PCDeviceSamplerInvalidation[][2];
extern struct NuPostFilterGen *g_filterParams;
extern nushaderprogram_s *g_unk029f3e2c;

struct nuvec_sLb1;
extern "C" f32 NuVecNormLb1(struct nuvec_sLb1 *out, struct nuvec_sLb1 *v);

extern "C" void NuVecCrossLb1(struct nuvec_sLb1 *out, const struct nuvec_sLb1 *left, const struct nuvec_sLb1 *right);

inline void NuMainFilterGenLb1::initResources() {
    u54 = 0;
    motion_blur_enabled = false;
    active_filter_count = 0;
}

inline void NuMainFilterGenLb1::destroyResources() {
}

struct D3DCOREVIEWPORT_s {
    // size 0x18
    u32 x, y;
    u32 width, height; // 0x8
    u8 pad10[0x8];
};

struct D3DCOREMODE_s {
    // size 0x10
    u32 width, height;
    u8 pad08[0x8];
};

struct CD3DCoreGrab { // size 0x754
    u32 f0;
    u32 d3d;      // 0x004
    void *device; // 0x008
    i32 adapter;  // 0x00c

    struct { // D3DCAPS9
        u32 unknown_00[15];
        u32 texture_caps;        // 0x04c
        u32 texture_filter_caps; // 0x050
        u32 unknown_44[10];
        u32 max_anisotropy; // 0x07c
        u32 unknown_70[6];
        u32 stencil_caps; // 0x098
        u32 unknown_8c[3];
        u32 max_simultaneous_textures; // 0x0a8
        u32 unknown_9c[37];
    } caps; // 0x010

    struct {                    // D3DPRESENT_PARAMETERS
        u32 back_buffer_width;  // 0x140
        u32 back_buffer_height; // 0x144
        i32 back_buffer_format; // 0x148
        u32 unknown_0c[5];
        i32 windowed; // 0x160
        u32 unknown_24[5];
    } parameters; // 0x140

    D3DCOREVIEWPORT_s viewport; // 0x178
    u8 pad190[0x1a8 - 0x190];
    u32 f1a8;

    struct { // D3DADAPTER_IDENTIFIER9
        char driver[0x200];
        char description[0x200];
        char device_name[0x20];
        u32 driver_version[2];
        i32 vendor_id; // 0x5d4
        i32 device_id; // 0x5d8
        u32 unknown_430[7];
    } identifier; // 0x1ac

    u32 device_type;    // 0x5f8
    u32 creation_flags; // 0x5fc
    u8 f600;
    u32 present_result;         // 0x604
    D3DCOREMODE_s desktop_mode; // 0x608
    u32 mode_count;             // 0x618
    void *modes;                // 0x61c
    i32 current_mode;           // 0x620
    u32 aspect_mode;            // 0x624
    f32 aspect;                 // 0x628
    i32 aspect_mode2;           // 0x62c
    f32 aspect2;                // 0x630
    u8 f634;
    i32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    i32 quality[5];        // 0x640
    u8 pad654[4];
    u32 f658;
    u32 f65c;
    u32 f660;
    u8 requested_windowed;      // 0x664
    i32 next_mode;              // 0x668
    u8 next_vsync;              // 0x66c
    i32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 pad676[0x68c - 0x676];
    u32 buffers[12];        // 0x68c
    u32 grid_rows;          // 0x6bc
    u32 grid_columns;       // 0x6c0
    u32 counts[10];         // 0x6c4
    u32 textures[4];        // 0x6ec
    u32 target_surfaces[4]; // 0x6fc
    i32 target_kinds[4];    // 0x70c
    u16 target_count;       // 0x71c
    u32 surfaces[4];        // 0x720
    u32 target_cache[4];    // 0x730
    i32 f740;               // 0x740
    i32 f744;
    i32 f748;
    i32 f74c;
    u8 f750;
    char f751;

    CD3DCoreGrab();
    // noinline: the atexit stub jumps to 0x52d440.
    __declspec(noinline) ~CD3DCoreGrab();
};

extern CD3DCoreGrab g_d3dCoreGrab;
void AnimationDiagnosticNoOp(void);
void FUN_006ea620();

static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage);

static void Nu3dSetShaders(Unk006fe540ShadersLb1 *shaders);
struct Unk6f3d80Tex;
extern f32 g_unk009a779c;
extern PCEffectTexView *g_unk029dcc0c;
extern i32 g_unk029dcc24;

inline void NuMainFilterGenLb1::render() {
    i32 mode = g_unk029dcc24;
    UnkGraphicsRenderTexture *color = (UnkGraphicsRenderTexture *)((PCEffectTexView *)g_d3dCoreGrab.textures[0]);
    UnkGraphicsRenderTexture *normal = (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[1]);
    UnkGraphicsRenderTexture *depth = (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) != 0
                                          ? (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2])
                                          : (UnkGraphicsRenderTexture *)((UnkRenderTexFilter *)g_d3dCoreGrab.textures[3]);
    if (bloom_enabled || dof_enabled) {
        preprocessBlurTextures((nueffecttex_s *)color, (UnkRenderTexFilter *)normal);
    }
    if (dof_enabled || motion_blur_enabled) {
        preprocessDofMotionBlur(depth);
    }
    Unk006fe540ShadersLb1 *program = 0;
    i32 selection = (bloom_enabled && bloom->directional ? 1 : 0) | (bloom_enabled && !bloom->directional ? 2 : 0) | (dof_enabled ? 4 : 0);
    switch (selection) {
        case 1:
            program = programs[7];
            break;
        case 2:
            program = programs[5];
            break;
        case 4:
            program = programs[4];
            break;
        case 5:
            program = programs[8];
            break;
        case 6:
            program = programs[6];
            break;
        case 9:
            program = programs[12];
            break;
        case 10:
            program = programs[10];
            break;
        case 12:
            program = programs[9];
            break;
        case 13:
            program = programs[13];
            break;
        case 14:
            program = programs[11];
            break;
        default:
            AnimationDiagnosticNoOp();
            break;
    }
    Nu3dSetShaders(program);
    if (dof_enabled) {
        f32 params[4] = {dof_blur, g_unk009a779c, 0.0f, 0.0f};
        f32 jitter[4] = {(f32)(rand() / 32767.0), (f32)(rand() / 32767.0), 0.0f, 0.0f};
        PCDeviceSetVertexShaderConstantsF(0x80, params, 1);
        PCDeviceSetVertexShaderConstantsF(0x81, jitter, 1);
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)blur_texture, 2, 2, 2);
        PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)blur_texture, 2, 2);
        PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)blur_texture, 0, 13);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)blur_texture, 1);
    }
    if (bloom_enabled) {
        f32 blend = bloom->blend / 10.0;
        f32 params[4] = {bloom->intensity * blur_gain, blend, 0.0f, 0.0f};
        PCDeviceSetVertexShaderConstantsF(0x82, params, 1);
        f32 scale_range = (bloom->far_scale - bloom->near_scale) * bloom->intensity;
        f32 angle_start = bloom->near_angle / 180.0;
        f32 angle_range = 180.0 / (bloom->far_angle - bloom->near_angle);
        f32 angle[4] = {bloom->near_scale * bloom->intensity, scale_range, angle_start, angle_range};
        PCDeviceSetVertexShaderConstantsF(0x88, angle, 1);
        if (bloom->directional) {
            f32 direction_scale_range = (bloom->direction_far_scale - bloom->direction_near_scale) * bloom->intensity;
            f32 direction_angle_start = bloom->direction_near_angle * 3.1415927410125732 / 180.0;
            f32 direction_angle_range = 180.0 / ((bloom->direction_far_angle - bloom->direction_near_angle) * 3.1415927410125732);
            f32 directional[4] = {bloom->direction_near_scale * bloom->intensity, direction_scale_range, direction_angle_start,
                                  direction_angle_range};
            PCDeviceSetVertexShaderConstantsF(0x89, directional, 1);
            const f32 *source = bloom->direction;
            f32 direction_y = source[1];
            f32 direction_z = source[2];
            __declspec(align(16)) NUVEC4 direction = {source[0], direction_y, direction_z, 1.0f};
            // Inlined in the original: the normalise leaves w at 1.
            NuVecNormLb1((nuvec_sLb1 *)(&direction), (nuvec_sLb1 *)(&direction));
            (&direction)->w = 1.0f;
            direction.w = bloom->direction_bias;
            PCDeviceSetVertexShaderConstantsF(0x8a, &direction.x, 1);
        }
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)downsample_texture, 2, 2, 0);
        PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)downsample_texture, 2, 2);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)downsample_texture, 3);
    }
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
    Nu3dIncludesBindEffectTexture(color, 0);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)texture64, 2, 2, 2);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)texture64, 2, 2);
    PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)texture64, 0, texture64_levels);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)texture64, 4);
    if (normal != 0) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)normal, 2, 2, 0);
        PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)normal, 2, 2);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029dcc0c, 5);
    }
    if (depth != 0) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 1, 1, 0);
        Nu3dIncludesBindEffectTexture(depth, 2);
    }
    if (mode != 3) {
        FUN_006ea620();
    }
    FUN_006f49e0(mode);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    FUN_006e84b0();
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 1);
    PCGraphicsBindEffectTexture(0, 2);
    PCGraphicsBindEffectTexture(0, 3);
    PCGraphicsBindEffectTexture(0, 4);
    PCGraphicsBindEffectTexture(0, 5);
}

inline NuPostFilterGenLb1::NuPostFilterGenLb1() : enabled(false) {
}

static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage) {
    if (texture != 0) {
        u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
        if ((u32)((u32(*)[2])PCDeviceSamplerInvalidation)[stage][0] != sampler_tuple[0] ||
            (u32)((u32(*)[2])PCDeviceSamplerInvalidation)[stage][1] != sampler_tuple[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture((struct PCEffectTexView *)texture, stage);
}

static void Nu3dSetShaders(Unk006fe540ShadersLb1 *shaders) {
    if (shaders != 0) {
        if (g_nutex_029dcbec != shaders->vertex) {
            PCDeviceSetVertexShader(shaders->vertex);
            g_nutex_029dcbec = shaders->vertex;
        }
        if (g_nutex_029dcbf0 != shaders->pixel) {
            PCDeviceSetPixelShader(shaders->pixel);
            g_nutex_029dcbf0 = shaders->pixel;
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029dcbec = 0;
        g_nutex_029dcbf0 = 0;
    }
}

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

struct Blk28 {
    i32 d[13];
};

void FUN_005da360(Blk28 *src) {
    if ((*(NuPostFilterGenLb1 **)&g_filterParams) != 0) {
        *(Blk28 *)((char *)(*(NuPostFilterGenLb1 **)&g_filterParams) + 0x258) = *src;
    }
}

inline NuSpeedBlurFilterGen::NuSpeedBlurFilterGen() {
}

extern f32 g_unk009a22e0;

struct __declspec(align(16)) NuSpeedBlurConstants {
    NuSpeedBlurConstants(NuSpeedBlurFilterGen *filter)
        : zero(0.0f), scale(filter->cam->scale * g_unk009a22e0), blur(filter->computeBlurVec()) {
    }

    f32 zero;
    f32 scale;
    f32 pad[2];
    NUVEC4 blur;
};

inline void NuSpeedBlurFilterGen::render() {
    i32 mode = g_unk029dcc24;
    UnkGraphicsRenderTexture *color = (UnkGraphicsRenderTexture *)g_d3dCoreGrab.textures[0];
    UnkGraphicsRenderTexture *depth = (UnkGraphicsRenderTexture *)g_d3dCoreGrab.surfaces[2] != 0
                                          ? (UnkGraphicsRenderTexture *)g_d3dCoreGrab.surfaces[2]
                                          : (UnkGraphicsRenderTexture *)g_d3dCoreGrab.textures[3];
    NuSpeedBlurConstants values(this);
    if (texture != 0) {
        NuPostFilter::copy(texture, 0, (nueffecttex_s *)color, 0, g_unk029f3e2c, 0);
    }
    Unk006fe540ShadersLb1 *shaders = (Unk006fe540ShadersLb1 *)program;
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    Nu3dSetShaders(shaders);
    PCDeviceSetVertexShaderConstantsF(0x80, &values.zero, 2);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 1);
    PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)color, 0, 2);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
    Nu3dIncludesBindEffectTexture(color, 0);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 2, 2, 1);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)depth, 2, 2);
    Nu3dIncludesBindEffectTexture(depth, 4);
    Nu3dIncludesBindEffectTexture(texture != 0 ? (UnkGraphicsRenderTexture *)texture : color, 9);
    FUN_006f49e0(mode);
    FUN_006e84b0();
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 1);
    PCGraphicsBindEffectTexture(0, 4);
    PCGraphicsBindEffectTexture(0, 9);
}

typedef struct nuvec_sLb1 NUVECLb1;

struct __declspec(align(16)) PostVuVec {
    union {
        struct {
            f32 x, y, z;
        };

        NUVECLb1 xyz;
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
            NUVECLb1 &difference_ = difference.xyz;
            const NUVECLb1 &a = xyz;
            const NUVECLb1 &b = o.xyz;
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

static inline void OccluderCross(NUVECLb1 *dst, const PostVuVec &a, const PostVuVec &b) {
    NuVecCrossLb1(dst, (const NUVECLb1 *)&a, (const NUVECLb1 *)&b);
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

struct CD3DCoreGrab;

extern "C" f32 NuVecNormLb1(NUVECLb1 *out, NUVECLb1 *input);

extern "C" void NuVecCrossLb1(nuvec_sLb1 *out, const nuvec_sLb1 *left, const nuvec_sLb1 *right);

#pragma pack(push, 2)
#pragma pack(pop)
struct NuPostFilterGenLb1;

struct Unk00723da0Entry {
    NUVECLb1 a; // 0x0
    NUVECLb1 b; // 0xc
    NUVECLb1 c; // 0x18
    u8 pad24[0x10];
    u8 t; // 0x34
    u8 pad35[0x3];
    u32 color; // 0x38
    u8 pad3c[0x8];
};

extern Unk00723da0Entry g_unk029e6520[16];
extern "C" f32 NuVecNormLb1(nuvec_sLb1 *out, nuvec_sLb1 *v);
#define e (&g_unk029e6520[j])
extern "C" f32 NuVecNormLb1(NUVECLb1 *out, NUVECLb1 *v);
extern "C" float NuVecNormLb1(nuvec_sLb1 *out, nuvec_sLb1 *v);

void PCGraphicsEffectTextureSetFilterFields(struct nueffecttex_s *tex, i32 first, i32 second, i32 third);
