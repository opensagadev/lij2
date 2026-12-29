// from lb1 nu2api/nu3d/unk_00696180.cpp

#include "../nucore/nuapi_unk.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "nu3d_types.h"
#include "pc/pc_types.h"
#include "shader_builder_unk.h"
#include <string.h>

struct ShaderUniformRecord {
    const char *vertex_name;   // 0x00
    const char *fragment_name; // 0x04
    u32 pad08[2];
    u32 stage_mask;     // 0x10
    i32 register_index; // 0x14
    i32 binding_scope;  // 0x18
    f32 values[16];     // 0x1c
};

const char *g_unk0099ac20[22] = {"undefined", "float",     "float",     "float2",    "float3",      "float4",  "float3x3", "float4x4",
                                 "half",      "half",      "half2",     "half3",     "half4",       "half3x3", "half4x4",  "bool",
                                 "int",       "sampler1D", "sampler2D", "sampler3D", "samplerCUBE", "hook"};
ShaderUniformRecord ShaderUniformRecords[118] = {
    {"ambientColor", "ambientColor", 1, 1, 7, -1, 0, {0.0f}},
    {"vs_sceneAmbientColor", "sceneAmbientColor", 1, 1, 3, 28, 2, {0.0f}},
    {"incandescentGlow", "incandescentGlow", 1, 1, 7, -1, 0, {0.0f}},
    {"vs_lightColor0", "lightColor0", 1, 1, 3, 29, 2, {0.0f}},
    {"vs_lightColor1", "lightColor1", 1, 1, 3, 30, 2, {0.0f}},
    {"vs_lightColor2", "lightColor2", 1, 1, 3, 31, 2, {0.0f}},
    {"vs_lightPosition0", "lightPosition0", 1, 1, 3, 32, 2, {0.0f}},
    {"vs_lightPosition1", "lightPosition1", 1, 1, 3, 33, 2, {0.0f}},
    {"vs_lightPosition2", "lightPosition2", 1, 1, 3, 34, 2, {0.0f}},
    {"bitangentFlip", 0, 1, 1, 1, -1, 0, {0.0f}},
    {0, "surface_params", 1, 1, 6, -1, 0, {0.0f}},
    {0, "surface_params2", 1, 1, 6, -1, 0, {0.0f}},
    {0, "specular_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "envmap_params", 1, 1, 6, -1, 0, {0.0f}},
    {"vtf_kHeight", 0, 1, 1, 5, -1, 0, {0.0f}},
    {0, "vtf_kNormal", 1, 1, 6, -1, 0, {0.0f}},
    {0, "gooch_params", 1, 1, 2, -1, 0, {0.0f}},
    {"world", 0, 4, 4, 1, 16, 0, {0.0f}},
    {"vs_view", 0, 4, 4, 1, 12, 1, {0.0f}},
    {"viewProj", 0, 4, 4, 1, 0, 2, {0.0f}},
    {"worldViewProj", 0, 4, 4, 1, 20, 0, {0.0f}},
    {"worldView", 0, 4, 4, 1, 24, 0, {0.0f}},
    {"motion", 0, 4, 4, 1, 41, 0, {0.0f}},
    {"waterTable", 0, 32, 1, 1, -1, 0, {0.0f}},
    {"skinMatrix", 0, 32, 4, 1, -1, 0, {0.0f}},
    {"blendShapesCount", 0, 1, 1, 1, 55, 0, {0.0f}},
    {"blendShapes", 0, 16, 1, 1, -1, 0, {0.0f}},
    {"blendShapes[0]", 0, 1, 1, 1, 56, 0, {0.0f}},
    {"blendShapes[1]", 0, 1, 1, 1, 57, 0, {0.0f}},
    {"blendShapes[2]", 0, 1, 1, 1, 58, 0, {0.0f}},
    {"blendShapes[3]", 0, 1, 1, 1, 69, 0, {0.0f}},
    {"blendShapes[4]", 0, 1, 1, 1, 60, 0, {0.0f}},
    {"blendShapes[5]", 0, 1, 1, 1, 61, 0, {0.0f}},
    {"blendShapes[6]", 0, 1, 1, 1, 62, 0, {0.0f}},
    {"blendShapes[7]", 0, 1, 1, 1, 63, 0, {0.0f}},
    {0, "fs_lightParams", 6, 1, 2, 29, 1, {0.0f}},
    {0, "layer0_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "layer1_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "layer2_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "layer3_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "specular_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "specular2_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "surface_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "surface2_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "detailSurface_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"vertexFetch_sampler", 0, 0, 0, 1, -1, 0, {0.0f}},
    {0, "envmap_samplerCube", 0, 0, 2, -1, 0, {0.0f}},
    {0, "envmap_samplerSphere", 0, 0, 2, -1, 0, {0.0f}},
    {0, "ps2_shinemap_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "vtfNormal_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "fragmentUniforms_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"layer0_diffuse", "layer0_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {0, "layer1_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {0, "layer2_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {0, "layer3_diffuse", 1, 1, 6, -1, 0, {0.0f}},
    {"kTint", 0, 1, 1, 1, 40, 2, {0.0f}},
    {0, "specular_specular", 1, 1, 6, -1, 0, {0.0f}},
    {0, "specular2_specular", 1, 1, 6, -1, 0, {0.0f}},
    {0, "refraction_color", 1, 1, 6, -1, 0, {0.0f}},
    {0, "refraction_kIndex", 1, 1, 6, -1, 0, {0.0f}},
    {0, "backBuffer_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"vs_screenSize", "fs_screenSize", 1, 1, 3, 45, 1, {0.0f}},
    {0, "time", 1, 1, 2, 46, 1, {0.0f}},
    {"uvOffset0", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"uvOffset1", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"uvOffset2", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"uvOffset3", 0, 1, 1, 1, -1, 0, {0.0f}},
    {0, "fog_color", 1, 1, 2, 47, 1, {0.0f}},
    {"fog_params", 0, 1, 1, 1, 48, 1, {0.0f}},
    {"vs_projection_params", "fs_projection_params", 1, 1, 3, 49, 1, {0.0f}},
    {"vs_frustum_params", "fs_frustum_params", 1, 1, 3, 50, 1, {0.0f}},
    {0, "lego_params", 1, 1, 2, -1, 0, {0.0f}},
    {"ps2ShineMtx", 0, 4, 4, 1, 35, 1, {0.0f}},
    {"vs_lightingAdjust", "fs_lightingAdjust", 1, 1, 3, 64, 2, {0.0f}},
    {0, "averageLightColor", 1, 1, 2, 0, 2, {0.0f}},
    {0, "averageLightDir", 1, 1, 2, 1, 2, {0.0f}},
    {"lightRotationMtx", 0, 4, 4, 1, 67, 1, {0.0f}},
    {"offsetTable", 0, 8, 1, 1, 71, 0, {0.0f}},
    {"vertexGroupStates", 0, 32, 1, 1, 79, 0, {0.0f}},
    {"fxAttributes", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"dappleLimit", 0, 1, 1, 1, -1, 0, {0.0f}},
    {0, "diffenvmap_samplerCube", 0, 0, 2, -1, 0, {0.0f}},
    {0, "carpaint_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "carpaint_tints", 4, 1, 2, -1, 0, {0.0f}},
    {"worldParams", 0, 12, 4, 1, 16, 0, {0.0f}},
    {"wind_sampler", 0, 0, 0, 1, -1, 0, {0.0f}},
    {"wind_params", 0, 1, 1, 1, -1, 0, {0.0f}},
    {"worldViewInverseTranspose", 0, 4, 4, 1, 24, 1, {0.0f}},
    {"vs_viewInverseTranspose", 0, 4, 4, 1, 12, 1, {0.0f}},
    {"worldCamPos", 0, 1, 1, 1, 39, 0, {0.0f}},
    {0, "diffenv_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "fractal_params", 1, 1, 2, -1, 0, {0.0f}},
    {0, "perm_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "permgrad_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "specularDirection", 1, 1, 2, 51, 2, {0.0f}},
    {"lightmapOffset", 0, 1, 1, 1, 52, 2, {0.0f}},
    {0, "texAnimMap_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {0, "texAnimCurves_sampler", 0, 0, 2, -1, 0, {0.0f}},
    {"shadowCastingObject", 0, 1, 1, 1, 111, 0, {0.0f}},
    {0, "dynamicPointLight_Color", 4, 1, 2, 65, 0, {0.0f}},
    {0, "dynamicPointLight_Position", 4, 1, 2, 69, 0, {0.0f}},
    {0, "dynamicPointLightData", 9, 1, 2, 65, 0, {0.0f}},
    {0, "spotLightColor", 1, 1, 2, 74, 0, {0.0f}},
    {0, "spotLightPosRadius", 1, 1, 2, 75, 0, {0.0f}},
    {0, "spotLightFactors", 1, 1, 2, 76, 0, {0.0f}},
    {0, "spotLightData", 7, 1, 2, 74, 0, {0.0f}},
    {0, "envRotation", 4, 4, 2, -1, 0, {0.0f}},
    {"vs_fastBlendWeights", 0, 1, 1, 1, 4, 2, {0.0f}},
    {"vtf_kOffset", 0, 1, 1, 5, -1, 0, {0.0f}},
    {0, "dynamicPointLight_Ambient", 1, 1, 2, 73, 0, {0.0f}},
    {0, "spotLightViewProj", 4, 4, 2, 77, 0, {0.0f}},
    {0, "specLightColor0", 1, 1, 2, 81, 2, {0.0f}},
    {0, "specLightColor1", 1, 1, 2, 82, 2, {0.0f}},
    {0, "specLightColor2", 1, 1, 2, 83, 2, {0.0f}},
    {0, "specLightPosition0", 1, 1, 2, 84, 2, {0.0f}},
    {0, "specLightPosition1", 1, 1, 2, 85, 2, {0.0f}},
    {0, "specLightPosition2", 1, 1, 2, 86, 2, {0.0f}},
    {0, "specLightData", 6, 1, 2, 81, 2, {0.0f}},
};

static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Takes lo in eax and hi in edx.
static i32 Unk_00696240(i32 value, i32 lo, i32 hi) {
    return value < lo ? lo : value > hi ? hi : value;
}

// Keeps Unk_00696240 alive and static until its caller is found.
void Unk_InlineUser_00696240(i32 *v, i32 lo, i32 hi) {
    v[0] = Unk_00696240(v[0], lo, hi);
    v[1] = Unk_00696240(v[1], lo, hi);
    v[2] = Unk_00696240(v[2], lo, hi);
}

// TCS layout, from saga-pc nu2api/nu3d/nushaderobject.h
struct PC_SHADER_PARAMETER_LOCAL { // size 0xc
    i16 register_index;            // 0x0
    u16 unknown_02;                // 0x2

    union { // size 0x4
        u32 metadata;

        struct {               // size 0x4
            u8 register_count; // 0x4
            u8 array_count;    // 0x5
            u8 semantic;       // 0x6
            u8 type_stage;     // 0x7
        };
    }; // 0x4

    PC_SHADER_PARAMETER_LOCAL *next; // 0x8
#ifdef __cplusplus
    void SetScalarValues(i32 first_element, i32 count, const f32 *values);
    void SetVectorValues(i32 first_element, i32 count, const f32 *values);
    void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
    void SetTransposedMatrixValues(i32 first_element, i32 count, const f32 *values);
    void SetScalar(f32 value);
    void SetVector(const f32 *values);
    void SetVectorElement(i32 index, const f32 *values);
    void SetFloat2(const f32 *values);
    void SetFloat3(const f32 *values);
    void SetValues(i32 first_element, i32 count, const f32 *values);
    void SetValuesByType(i32 first_element, i32 count, const f32 *values);
    i32 GetRegisterIndex();
    PC_SHADER_PARAMETER_LOCAL *GetNext();
    void SetNext(PC_SHADER_PARAMETER_LOCAL *parameter);
    PC_SHADER_PARAMETER_LOCAL *fun_007421b0();
    void SetMatrixValue(i32 first_element, const f32 *values);
    void SetElementValues(i32 index, const f32 *values);
    i32 IsBound();
    void SetClassValues(i32 first_element, i32 count, const f32 *values);
    void SetFirstMatrix(const f32 *values);
#endif
};

void SetMatrixValues(i32 first_element, i32 count, const f32 *values);

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetScalar(f32 value) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, &value, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, &value, 1);
    }
}

void PC_SHADER_PARAMETER_LOCAL::SetVector(const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
    }
}

// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetVectorElement(i32 index, const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index + index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index + index, values, 1);
    }
}

void PC_SHADER_PARAMETER_LOCAL::SetFirstMatrix(const f32 *values) {
    SetMatrixValues(0, 1, values);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValue(i32 first_element, const f32 *values) {
    SetMatrixValues(first_element, 1, values);
}

struct NuShaderObject {                           // size 0x4d8
    i32 marker;                                   // 0x000
    i32 ref_count;                                // 0x004
    u32 key;                                      // 0x008
    u32 base_state;                               // 0x00c
    PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x010
    i32 version;                                  // 0x014
    u32 compiled_state;                           // 0x018
    PC_SHADER_PARAMETER_LOCAL parameters[100];    // 0x01c
    struct PC_TEXTURE_RESOURCE *vertex_shader;    // 0x4cc
    struct PC_TEXTURE_RESOURCE *pixel_shader;     // 0x4d0
    u32 stage_flags;                              // 0x4d4
};

void NuShaderObjectBaseUnInit(NuShaderObject *);

void NuShaderObjectBaseDestroy(struct nushaderobjectbase_s *shader);

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
void PC_SHADER_PARAMETER_LOCAL::SetElementValues(i32 index, const f32 *values) {
    switch ((i32)(metadata << 4) >> 28) {
        case 1:
            SetValuesByType(index, 1, values);
            break;
        case 2:
            SetVectorElement(index, values);
            break;
        case 3:
            SetMatrixValues(index, 1, values);
            break;
        case 4:
            return;
    }
}

extern "C" void ShaderLexicalClassesInit(void);

struct ShaderLexicalClassesHolder {
    ShaderLexicalClassesHolder();
};

void PC_SHADER_PARAMETER_LOCAL::SetFloat2(const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
    }
}

void PC_SHADER_PARAMETER_LOCAL::SetFloat3(const f32 *values) {
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index, values, 1);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index, values, 1);
    }
}

// Shader part of the material, only the fields the constants come from (names
// after saga-pc's NUSHADERMTLDESC; parameter_* carry the offset).
struct Unk006964a0Desc {
    u32 flags;             // 0x0
    i32 tex[4];            // 0x4
    u32 layer_colours[4];  // 0x14
    f32 layer_alphas[4];   // 0x24
    i32 lightmap_tids[2];  // 0x34
    f32 texture_lerp;      // 0x3c
    u32 reflection_colour; // 0x40
    u8 pad44[3];
    u8 flip_sign;           // 0x47
    i32 specular_map_tid;   // 0x48
    i32 normal_map_tid;     // 0x4c
    i32 envmap_cubic_tid;   // 0x50
    i32 shine_map_tid;      // 0x54
    i32 vtf_height_map_tid; // 0x58
    i32 vtf_normal_map_tid; // 0x5c
    f32 parameter_060;      // 0x60
    f32 parameter_064;      // 0x64
    u32 diffuse_colour;     // 0x68
    u32 specular_colour;    // 0x6c
    u32 tint_colour;        // 0x70
    u32 shadow_colour;      // 0x74
    f32 parameter_078;      // 0x78
    f32 parameter_07c;      // 0x7c
    f32 parameter_080;      // 0x80
    f32 parameter_084;      // 0x84
    f32 shininess;          // 0x88
    f32 parameter_08c;      // 0x8c
    f32 parameter_090;      // 0x90
    f32 parameter_094;      // 0x94
    f32 parameter_098;      // 0x98
    f32 parameter_09c;      // 0x9c
    f32 parameter_0a0;      // 0xa0
    f32 parameter_0a4;      // 0xa4
    u8 pada8[0xb0 - 0xa8];
    i32 *anisotropy[10];  // 0xb0
    f32 texture_bias[10]; // 0xd8
    f32 parameter_100;    // 0x100
    f32 parameter_104;    // 0x104
    f32 parameter_108;    // 0x108
    u8 pad10c[0x11c - 0x10c];
    f32 animation_offsets[4][2]; // 0x11c
    u8 pad13c[0x194 - 0x13c];
    f32 parameter_194;      // 0x194
    i32 clamp_map_tid;      // 0x198
    u32 palette_colours[4]; // 0x19c
    f32 parameter_1ac;      // 0x1ac
    f32 parameter_1b0;      // 0x1b0
    u8 pad1b4[4];
    u32 layer_flags; // 0x1b8
    u8 pad1bc[4];
    f32 parameter_1c0;       // 0x1c0
    f32 parameter_1c4;       // 0x1c4
    f32 parameter_1c8;       // 0x1c8
    f32 parameter_1cc;       // 0x1cc
    f32 parameter_1d0;       // 0x1d0
    f32 parameter_1d4;       // 0x1d4
    f32 rotation[3];         // 0x1d8
    i32 extra_texture;       // 0x1e4
    i32 environment_texture; // 0x1e8
    f32 parameter_1ec;       // 0x1ec
    f32 parameter_1f0;       // 0x1f0
    f32 parameter_1f4;       // 0x1f4
    f32 parameter_1f8;       // 0x1f8
    f32 parameter_1fc;       // 0x1fc
    f32 parameter_200;       // 0x200
};

struct Unk006f6410Obj {
    u8 pad0[0x40];
    u32 attribs; // 0x40
    u8 pad44[0x60 - 0x44];
    f32 transform_scale; // 0x60
    f32 effect_scale;    // 0x64
    f32 effect_factor;   // 0x68
    u8 pad6c[0x74 - 0x6c];
    i16 tex74; // 0x74
    u8 pad76[0xb4 - 0x76];
    Unk006964a0Desc shader; // 0xb4
};

typedef struct nunativetex_s NUNATIVETEX;

struct nunativetex_s {
    u8 pad0[0x7c];
    void *resource; // 0x7c
};

NUNATIVETEX *NuTextureGetDimensions(i32 tex_id);

struct NuAngVecUnk {
    i32 x, y, z;
};

void NuMtxSetRotateXYZUnk2(numtx_s *m, NuAngVecUnk *a);

struct NUWIND {
    u8 pad0[0x4c];
    f32 f4c; // 0x4c
    u8 pad50[4];
    f32 f54; // 0x54
    u8 pad58[4];
    f32 f5c; // 0x5c
    f32 f60; // 0x60
    u8 pad64[4];
    f32 f68; // 0x68
};

struct ShaderParamTableView;
struct Unk0069cb00Material;
struct PCEffectTexView;
void FUN_0069cb00(ShaderParamTableView *shader, Unk0069cb00Material *material);
void FUN_006ea520(i32 v);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
f32 NuVec4Unk00969f00(void);
i32 ClampPositiveF32(f32 x);

extern i32 PCDeviceHardwareVertexProcessingPC;
struct NuTexMat16;
extern NuTexMat16 g_unk00b109d0;
struct nueffecttex_s;
extern nueffecttex_s *g_unk029dcc08;
extern f32 g_unk029f3f7c;
struct IDirect3DBaseTexture9;
struct IDirect3DTexture9;
extern IDirect3DBaseTexture9 *g_LegoEnvTexture;
extern IDirect3DBaseTexture9 *g_PhongEnvTexture;
extern IDirect3DTexture9 *g_permTexture2d;
extern IDirect3DTexture9 *g_permGradTexture;

// The next three are copies of 0x00695cf0, 0x00695d50 and 0x00695df0
// (unk_006951b0.cpp), statics that take register arguments: the original file
// held both address ranges.
struct PCShaderColour : NUVEC4 {
    PCShaderColour() {
    }
};

static PCShaderColour PCShaderUnpackColour(u32 colour) {
    PCShaderColour result;
    result.x = (f32)(colour & 0xff) / 255.0;
    result.y = (f32)((colour >> 8) & 0xff) / 255.0;
    result.z = (f32)((colour >> 16) & 0xff) / 255.0;
    result.w = (f32)(colour >> 24) / 255.0;
    return result;
}

static PCShaderColour PCShaderUnpackColour(u32 colour, f32 alpha) {
    PCShaderColour result;
    result.x = (f32)(colour & 0xff) / 255.0;
    result.y = (f32)((colour >> 8) & 0xff) / 255.0;
    result.z = (f32)((colour >> 16) & 0xff) / 255.0;
    result.w = alpha;
    return result;
}

static void PCShaderSamplerWrap(i32 u_mode, u32 stage, i32 v_mode) {
    switch (u_mode) {
        case 1:
            PCDeviceSetSamplerState(stage, 1, 3);
            break;
        case 2:
            PCDeviceSetSamplerState(stage, 1, 2);
            break;
        case 3:
            PCDeviceSetSamplerState(stage, 1, 4);
            break;
        default:
            PCDeviceSetSamplerState(stage, 1, 1);
            break;
    }
    switch (v_mode) {
        case 1:
            PCDeviceSetSamplerState(stage, 2, 3);
            break;
        case 2:
            PCDeviceSetSamplerState(stage, 2, 2);
            break;
        case 3:
            PCDeviceSetSamplerState(stage, 2, 4);
            break;
        default:
            PCDeviceSetSamplerState(stage, 2, 1);
            break;
    }
}

// Same as FUN_00695c40 (unk_006951b0.cpp), inlined.
static __forceinline void *MaterialLayerTexture(Unk006f6410Obj *material, u8 layer) {
    if (layer == 0 && material->tex74 != 0) {
        return NuTextureGetDimensions(material->tex74)->resource;
    }
    if (material->shader.tex[layer] != 0) {
        return NuTextureGetDimensions(material->shader.tex[layer])->resource;
    }
    return NULL;
}

// D3DSAMP_MIPMAPLODBIAS, with the global offset added.
static __forceinline void SetSamplerLodBias(PC_SHADER_PARAMETER_LOCAL *parameter, f32 texture_bias) {
    f32 bias = texture_bias + g_unk029f3f7c;
    PCDeviceSetSamplerState(parameter->register_index, 8, ClampPositiveF32(bias));
}

// Bump allocator with the cursor at 0x4.
struct Unk00697a90Buffer {
    i32 f0;
    u32 cursor;
};

ShaderLexicalClassesHolder::ShaderLexicalClassesHolder() {
    ShaderLexicalClassesInit();
}

extern char ShaderLexicalClasses[256];

static inline bool IsDigitChar(char c) {
    return (ShaderLexicalClasses[(u8)c] & 2) != 0;
}

// TCS layout, from saga-pc gamelib/util/CRC16.h
struct ShaderSourceNode {        // size 0x24
    u32 flags;                   // 0x00
    i32 type;                    // 0x04
    i32 array_count;             // 0x08
    const char *name;            // 0x0c
    i32 semantic;                // 0x10
    const char *custom_semantic; // 0x14
    i32 vertex_register;         // 0x18
    i32 pixel_register;          // 0x1c
    i32 expansion_state;         // 0x20
    i32 unk24;                   // 0x24
    ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32, i32);
    const char *SemanticName();
    i32 GetComponentCount();
    const char *GetTypeName();
};

struct ShaderMacroDefinition { // size 0xc
    const char *name;          // 0x0
    const char *value;         // 0x4
    u8 emit;                   // 0x8
    ShaderMacroDefinition(const char *, const char *, u8);
};

ShaderMacroDefinition::ShaderMacroDefinition(const char *input_name, const char *input_value, u8 input_emit) {
    name = input_name;
    value = input_value;
    emit = input_emit;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
ShaderSourceNode::ShaderSourceNode(u32 input_flags, i32 input_type, i32 input_array_count, const char *input_name, i32 input_semantic,
                                   const char *input_custom_semantic, i32 input_vertex_register, i32 input_pixel_register,
                                   i32 input_unk24) {
    flags = input_flags;
    type = input_type;
    array_count = input_array_count;
    name = input_name;
    semantic = input_semantic;
    custom_semantic = input_custom_semantic;
    vertex_register = input_vertex_register;
    pixel_register = input_pixel_register;
    unk24 = input_unk24;
    expansion_state = 0;
}

struct ShaderConditionNode {
    ShaderConditionNode *first; // 0x00
    ShaderConditionNode *next;  // 0x04
    const char *text;           // 0x08
};

ShaderCompilerBufferAllocator &ShaderCompilerBufferAllocator::operator<<(i32 v) {
    AppendInt(v);
    return *this;
}

extern const i32 g_unk0086f9d0[22] = {-1, 1, 1, 2, 3, 4, 9, 16, 1, 1, 2, 3, 4, 9, 16, 1, 1, -1, -1, -1, -1, -1}; // component count per type

i32 ShaderSourceNode::GetComponentCount() {
    return g_unk0086f9d0[type];
}

const char *ShaderSourceNode::GetTypeName() {
    return g_unk0099ac20[type];
}

struct ShaderRegisterBlock {
    char name[0x10];    // 0x00
    i32 register_count; // 0x10
    ShaderRegisterBlock();
    void SetRegisterBlock(const char *block_name, i32 count);
};

ShaderRegisterBlock::ShaderRegisterBlock() {
    name[0] = 0;
    register_count = 0;
}

void ShaderRegisterBlock::SetRegisterBlock(const char *block_name, i32 count) {
    NuMemCpy(name, block_name, NuStrLen(block_name) + 1);
    register_count = count;
}

PreInterpretor::~PreInterpretor() {
}

i32 PreInterpretor::FUN_006297e0(const char *name) {
    char *e = (char *)entries;
    char *end = (char *)entries + entry_count * 20;
    for (; e < end; e += 20) {
        if (strcmp(name, e) == 0) {
            return *(i32 *)(e + 0x10);
        }
    }
    return 0;
}

struct Unk00697fb0Entry {
    const char *name;
    const char *value;
    char enabled;
};

// from saga-pc nu2api/shader_dictionary.cpp
void ShaderCompilerDictionary::AppendConditionText(ShaderConditionNode *node, char *buffer) {
    while (true) {
        if (node->first != NULL) {
            AppendConditionText(node->first, buffer);
        }
        strcat(buffer, node->text);
        if (node->next == NULL) {
            break;
        }
        node = node->next;
    }
}

bool ShaderCompilerDictionary::IsNumericToken(const char *text) {
    if (!IsDigitChar(*text)) {
        return false;
    }
    while (*++text != 0) {
        if (!IsDigitChar(*text)) {
            return false;
        }
    }
    return true;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
const char *ShaderRegisterComponents(i32 first, i32 count) {
    switch (first) {
        case 0:
            if (count == 1) {
                return ".x";
            }
            if (count == 2) {
                return ".xy";
            }
            if (count == 3) {
                return ".xyz";
            }
            if (count == 4) {
                return ".xyzw";
            }
            return "????";
        case 1:
            if (count == 1) {
                return ".y";
            }
            if (count == 2) {
                return ".yz";
            }
            if (count == 3) {
                return ".yzw";
            }
            return "????";
        case 2:
            if (count == 1) {
                return ".z";
            }
            if (count == 2) {
                return ".zw";
            }
            return "????";
        case 3:
            if (count == 1) {
                return ".w";
            }
            return "????";
        default:
            return "??????";
    }
}

struct Table698350 {
    ShaderMacroDefinition *items[0x15e];
    i32 count;
    void Remove(const char *name);
};

void Table698350::Remove(const char *name) {
    i32 i;
    for (i = 0; i < count; ++i) {
        if (strcmp(items[i]->name, name) == 0) {
            break;
        }
    }
    if (i < count - 1) {
        items[i] = items[count - 1];
    }
    count--;
}

ShaderMacroDefinition *ShaderCompilerDictionary::FindDefinition(const char *name) {
    Table698350 *table = (Table698350 *)this;
    for (i32 i = 0; i < table->count; i++) {
        if (strcmp(table->items[i]->name, name) == 0) {
            return table->items[i];
        }
    }
    return 0;
}

struct Unk00698450Entry {
    i32 key;
    char pad4[8];
    const char *name;
};

struct Unk00698450Table {
    char pad0[0x57c];
    Unk00698450Entry *entries[0x200];
    i32 count;
    Unk00698450Entry *Find(const char *name, i32 key);
    Unk00698450Entry *FindFlagged(const char *name);
    void InsertSorted(Unk00698450Entry *entry);
};

struct Unk006983c0Entry {
    char pad0[4];
    i32 key;
};

void Unk00698450Table::InsertSorted(Unk00698450Entry *entry) {
    i32 i;
    i32 j;
    for (i = 0; i < count; i++) {
        if (g_unk0086f9d0[((Unk006983c0Entry *)entries[i])->key] < g_unk0086f9d0[((Unk006983c0Entry *)entry)->key]) {
            for (j = count; j > i; j--) {
                entries[j] = entries[j - 1];
            }
            entries[i] = entry;
            count++;
            return;
        }
    }
    entries[count] = entry;
    count++;
}

Unk00698450Entry *Unk00698450Table::Find(const char *name, i32 key) {
    for (i32 i = 0; i < count; i++) {
        Unk00698450Entry *e = entries[i];
        if (e->key == key && strcmp(e->name, name) == 0) {
            return e;
        }
    }
    return 0;
}

Unk00698450Entry *Unk00698450Table::FindFlagged(const char *name) {
    for (i32 i = 0; i < count; i++) {
        Unk00698450Entry *e = entries[i];
        if ((e->key & 0x4020) == 0x4020 && strcmp(e->name, name) == 0) {
            return e;
        }
    }
    return 0;
}
