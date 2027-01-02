// from saga-pc nu2api/ShaderManagerHLSL.cpp

#include "../nu2api/nucore/common.h"
#include <intrin.h>
#include <windows.h>
#include <new.h>
struct PC_D3D9_DEVICE;
struct ShaderConditionNode;
struct ShaderMacroDefinition;
struct ShaderSourceNode;

static void NuError(const char *format, ...) {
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

struct ShaderLexicalSlice;

struct ShaderRegisterBlock {
    u8 pad00[0x10];
    i32 register_count; // 0x10
    ShaderRegisterBlock();
};

struct ShaderCompilerBufferAllocator { // size 0x10
    char *data;                        // 0x0
    i32 length;                        // 0x4
    i32 capacity;                      // 0x8
    u8 owns_memory;                    // 0xc
    ShaderCompilerBufferAllocator(i32, bool);
    ShaderCompilerBufferAllocator(VirtualStackAllocator &, i32);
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
    void AppendSlice(const ShaderLexicalSlice &slice);
    ShaderCompilerBufferAllocator &operator<<(const ShaderLexicalSlice &slice);
    void AppendChar(char value);
    char *TerminatedText();

    i32 GetLength();

    char *GetData();

    void Clear();

    void SetLength(i32 new_length);
};

struct ShaderLexicalReader { // size 0x1

    ShaderLexicalReader();

    bool IsDigitChar(char c);
    bool Next(ShaderCompilerBufferAllocator *input, i32 *cursor, struct ShaderLexicalSlice *slice);
    i32 IsWordChar(u8 c);
    i32 IsTokenChar(u8 c);
    i32 IsSpecialToken(const char *token);
};

struct ShaderCompilerDictionary {                  // size 0x9a4
    ShaderMacroDefinition *programs[300];          // 0x000
    i32 program_count;                             // 0x4b0
    ShaderSourceNode *definitions[250];            // 0x4b4
    i32 definition_count;                          // 0x89c
    ShaderRegisterBlock register_blocks[8];        // 0x8a0
    i32 register_block_count;                      // 0x940
    VirtualStackAllocator scratch;                 // 0x944
    VirtualStackAllocator output_memory;           // 0x954
    u8 emit_definitions;                           // 0x964
    u8 output_suppressed;                          // 0x965
    u8 emit_comments;                              // 0x966
    u8 emit_semantics;                             // 0x967
    u8 emit_registers;                             // 0x968
    u8 emit_centroid;                              // 0x969
    u8 unknown_96a[2];                             // 0x96a
    const char *register_format;                   // 0x96c
    bool force_mode;                               // 0x970
    u8 unknown_971[3];                             // 0x971
    i32 profile;                                   // 0x974
    i32 mode;                                      // 0x978
    i32 output_stage;                              // 0x97c
    i32 first_version;                             // 0x980
    i32 second_version;                            // 0x984
    const char *profile_name;                      // 0x988
    ShaderCompilerBufferAllocator register_buffer; // 0x98c

    ShaderCompilerBufferAllocator *active_output; // 0x99c

    ShaderLexicalReader lexer; // 0x9a0
    ShaderCompilerDictionary(VirtualStackAllocator &, i32);
    ~ShaderCompilerDictionary();
    void SetProfile(i32, i32, i32);

    bool GetForceMode() const;

    i32 GetProfile() const;

    void AddRegisterBlock(const char *, i32);
    i32 FindRegisterBlock(const char *);
    ShaderMacroDefinition *FindDefinition(const char *);
    void Expand(void *, ShaderCompilerBufferAllocator *);
    void AddDefinition(const char *, const char *, i32);
    void BindOutputBuffer(ShaderCompilerBufferAllocator *);
    bool IsNumericToken(const char *);
    bool EvaluateCondition(ShaderConditionNode *, i32 *);
    i32 EvaluateValue(ShaderConditionNode *);
    const char *RenderASTName(ShaderSourceNode *);
    ShaderSourceNode *FindASTExact(const char *, u32);
    ShaderSourceNode *FindASTUniform(const char *);
    void SetOutputStage(i32 stage);
    void ResetScratch();
    void ResetDefinitionExpansion();
    void EmitType(ShaderCompilerBufferAllocator *);
    void EmitRegister(ShaderCompilerBufferAllocator *);
    void EmitVertexInput(ShaderCompilerBufferAllocator *);
    void EmitAttribute(ShaderCompilerBufferAllocator *);
    void EmitProgram(ShaderCompilerBufferAllocator *);
    void AddASTDefinition(ShaderSourceNode *);
    void SetForceMode(bool force);
    void AppendConditionText(ShaderConditionNode *node, char *text);
    void RemoveProgram(const char *name);
};

struct ShaderLexicalSlice {
    ShaderLexicalSlice(const char *text, i32 size);
    u8 pad00[0x8];
};

typedef struct nushadermtldesc_s {
    // size 0x208
    u32 flags;
    u8 pad04[0x84];
    f32 shininess; // 0x88
    u8 pad8c[0x12c];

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
    // size 0x2c4

    union { // size 0x2
        u16 flags;

        struct {                // size 0x2
            i16 in_use : 1;     // 0x000:0 pool slot taken
            i16 flag_02 : 1;    // 0x000:1
            i16 flag_04 : 1;    // 0x000:2
            i16 flag_08 : 1;    // 0x000:3
            i16 sort_layer : 8; // 0x000:4 major display sort key
        };
    }; // 0x000

    u8 pad02[0xb2];
    NUSHADERMTLDESC shader; // 0xb4
    u8 pad2bc[0x8];
} NUMTL;

class NuShaderObject;
struct numtl_s;
extern "C" void PCShaderNativeUnInit(NuShaderObject *);
typedef struct PC_SHADER_PARAMETER_LOCAL PC_SHADER_PARAMETER_LOCAL;

struct PC_SHADER_PARAMETER_LOCAL {
    // size 0xc
    i16 register_index;
    u8 pad02[0x2];

    union { // size 0x4
        u32 metadata;

        struct {               // size 0x4
            u8 register_count; // 0x4
            u8 array_count;    // 0x5
            u8 semantic;       // 0x6
            u8 type_stage;     // 0x7
        };
    }; // 0x4

    u8 pad08[0x4];
};

struct PC_SHADER_PARAMETER_LOCAL;
extern "C" void PCShaderObjectCreateHLSLPc(NuShaderObject *);
struct PC_SHADER_LAYER_WORD;

struct PC_SHADER_MATERIAL_FILTER {
    const NUSHADERMTLDESC *descriptor;
    const NUMTL *material;
    i32 flags;
    i32 variant;
    i32 first_path;
    i32 deferred_path;
    i32 second_path;
    i32 layer_count;
    i32 parameter;

    bool IsVariant() const;

    i32 GetLayerCount() const;

    PC_SHADER_MATERIAL_FILTER(const NUSHADERMTLDESC *descriptor, i32 flags, i32 parameter);

    PC_SHADER_MATERIAL_FILTER(const NUSHADERMTLDESC *desc, const NUMTL *material, i32 flags, i32 variant) {
        Initialize(desc, material, flags, variant);
    }

    void Initialize(const NUSHADERMTLDESC *, const NUMTL *, i32, i32);
    bool UnfilteredHasLayer(i32) const;
    bool HasDiffuse(i32) const;
    bool HasLayer(i32) const;
    u32 GetVertexFlags() const;
    u8 HasTexCoordSets(i32 count) const;
    bool HasLayerVertexFlag8(i32 layer) const;
    bool HasVertexSkin() const;
    bool HasVertexSkinAlt() const;
    u8 HasAnisoFlip() const;
    u8 HasPhongLighting() const;
    u8 HasLayerFlag2() const;
    u8 HasLayerFlag5() const;
    i32 HasLayerFlags5And15() const;
    u8 HasLayerFlag15() const;
    u8 HasLayerFlag10() const;
    u8 HasLayerFlag21() const;
    u8 HasLayerFlag4() const;
    bool HasNoExtraLayer() const;
    u8 HasLayerFlag17() const;
    u8 HasLayerFlag19() const;
    bool HasNoExtraLighting() const;
    u8 HasLayerFlag18() const;
    u8 HasLayerFlag30() const;
    u8 HasLayerFlag9() const;
    u8 HasLayerFlag29() const;
    u8 HasUnfilteredLayerFlag22() const;
    i32 IsVariantOrLayerFlag12() const;
    bool LacksVariantAndLayerFlag12() const;
    u8 HasLayerFlag28() const;
    u8 HasLayerFlag27() const;
    u8 HasSelector0() const;
    u8 HasSelector1() const;
    const NUSHADERMTLDESC *GetDescriptor() const;
    const NUMTL *GetMaterial() const;
    bool HasBaseLayer() const;
    u8 HasSpecular() const;
    bool HasBaseLighting() const;
    i32 HasFirstPath() const;
    i32 HasDeferredPath() const;
    u8 HasLayerFlag20() const;
    u8 HasLayerFlag1() const;
    u8 HasNormalLayer1() const;
    u8 HasLayerFlag0() const;
    u8 HasNormalLayer0() const;
    u8 HasLayerFlag14() const;
    u8 HasLayerFlag13() const;
    bool HasFlag31With23() const;
    bool HasFlag31Without23() const;
    i32 HasSecondPath() const;
    bool HasExtraTexture() const;
    bool HasEnvironmentTexture() const;
    PC_SHADER_LAYER_WORD GetLayerWord() const;
    u8 HasSurfaceLayerAbove() const;
    u8 HasSurfaceLayerAtOrBelow() const;
    u8 HasVertexRaw() const;
    u8 HasVertexGroup() const;
    u8 HasWaterCoefAmplitude() const;
    bool HasShadowSet() const;
    i32 HasShadowSetLayer(i32 layer) const;
    i32 IsBaseVariant() const;
    u8 HasVertexPlant() const;
    u8 HasPrelightFx() const;
    u8 HasGlowOutput() const;
};

typedef struct PC_SHADER_MATERIAL_FILTER PC_SHADER_MATERIAL_FILTER;
struct PC_SHADER_MATERIAL_FILTER;

struct IDirect3DVertexShader9 {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0; // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE GetDevice(struct PC_D3D9_DEVICE **) = 0;  // 0x0c
    virtual HRESULT STDMETHODCALLTYPE GetFunction(void *, u32 *) = 0;           // 0x10
};

struct IDirect3DPixelShader9 {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0; // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE GetDevice(struct PC_D3D9_DEVICE **) = 0;  // 0x0c
    virtual HRESULT STDMETHODCALLTYPE GetFunction(void *, u32 *) = 0;           // 0x10
};

extern "C" void NuShaderObjectKeyGenerate4(u32 *, struct PC_SHADER_LAYER_WORD);

class NuShaderObject { // size 0x4d8
  public:
    NuShaderObject();

    ~NuShaderObject();

    i32 marker;                                   // 0x000
    i32 ref_count;                                // 0x004
    u32 key;                                      // 0x008
    u32 base_state;                               // 0x00c
    PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x010
    i32 version;                                  // 0x014
    u32 compiled_state;                           // 0x018
    PC_SHADER_PARAMETER_LOCAL parameters[100];    // 0x01c
    struct IDirect3DVertexShader9 *vertex_shader; // 0x4cc
    struct IDirect3DPixelShader9 *pixel_shader;   // 0x4d0
    u32 stage_flags;                              // 0x4d4

    void ShaderUnInit();
    bool HasMarker() const;
    void BindShaders();
    void UnbindShaders();
    void IncRefCount();
    void DecRefCount();
    i32 GetRefCount() const;
    u32 *GetKeyAddress();
    void InitHLSL(const u32 *key, i32 index, const char *vertex_source, i32 vertex_length, const char *pixel_source, i32 pixel_length,
                  i32 version);
    i32 GetMarker();
};

extern "C" void NuShaderObjectKeyGenerate3(u32 *, const struct PC_SHADER_MATERIAL_FILTER *, i32);

struct PC_SHADER_LAYER_WORD {
    u32 flags; // 0x0
    u8 pad04[0x4];
};

static void ClearKey(u32 *key) {
    *key = 0;
}

static bool KeysEqual(const u32 *a, const u32 *b) {
    return *a == *b;
}

struct ShaderObjectKey {
    ShaderObjectKey(const PC_SHADER_MATERIAL_FILTER &filter, bool pixel_stage) {
        ClearKey(&key);
        NuShaderObjectKeyGenerate3(&key, &filter, pixel_stage != 0);
    }

    ShaderObjectKey(PC_SHADER_LAYER_WORD layers) {
        ClearKey(&key);
        NuShaderObjectKeyGenerate4(&key, layers);
    }

    bool operator==(const ShaderObjectKey &other) const {
        return KeysEqual(&key, &other.key);
    }

    u32 key;
};

inline i32 ShaderCompilerDictionary::GetProfile() const {
    return profile;
}

class ShaderBuilderGen { // size 0xbd0
  public:
    char save_directory[0x100];                  // 0x004
    char include_directories[0x100];             // 0x104
    u32 build_flags;                             // 0x204
    void *parsed_source;                         // 0x208
    ShaderCompilerDictionary dictionary;         // 0x20c
    ShaderCompilerBufferAllocator source_buffer; // 0xbb0
    VirtualStackAllocator parser_memory;         // 0xbc0
    ShaderBuilderGen(VirtualStackAllocator &, i32);

    virtual ~ShaderBuilderGen();

    virtual void SetIncludeDirectories(const char *);
    virtual void SetSaveDirectory(const char *);
    virtual void SetProfile(i32, i32, i32);
    virtual void SetForceMode(bool);
    virtual void Prepare(const NUSHADERMTLDESC *, ShaderCompilerDictionary *);
    virtual void Configure(struct PC_SHADER_MATERIAL_FILTER *, ShaderCompilerDictionary *);
    bool LoadSource(const char *, i32);
    void *ParseSource(const char *, i32, ShaderCompilerBufferAllocator *, i32, VirtualStackAllocator *);
    void SaveFile(const char *suffix, const char *name, const void *data, i32 size);
    void *ParseFile(const char *name, ShaderCompilerBufferAllocator *buffer, i32 prefix, VirtualStackAllocator *memory);
    bool LoadFile(const char *name);
    i32 CompileEffect(const char *source, i32 length, void *output, i32 unused);
    void Generate(struct PC_SHADER_MATERIAL_FILTER *, ShaderCompilerBufferAllocator *, ShaderCompilerBufferAllocator *);
    void AddDictionaryRegisterBlock(const char *name, i32 count);
    bool GetDictionaryForceMode();
    i32 GetDictionaryProfile();
};

inline PC_SHADER_MATERIAL_FILTER::PC_SHADER_MATERIAL_FILTER(const NUSHADERMTLDESC *descriptor, i32 flags, i32 parameter) {
    Initialize(descriptor, NULL, flags, parameter);
}

inline i32 ShaderBuilderGen::GetDictionaryProfile() {
    return dictionary.GetProfile();
}

typedef ShaderBuilderGen ShaderCompilerBase;
extern "C" NuShaderObject *PCShaderCurrentObject(void);
extern "C" f32 PCShaderShininessFactorStorage;

template <class T> class ShaderManagerTemplate {
  public:
    ShaderManagerTemplate();
    virtual ~ShaderManagerTemplate();
    virtual bool CreateShader(const struct PC_SHADER_MATERIAL_FILTER *, bool, NuShaderObject *, i32);
    virtual void AdaptDescriptor(const NUSHADERMTLDESC *, const NUMTL *);
    T slots[400];
    i32 last_allocated;
    NuShaderObject *bound_slot;

    void LoadCompiledShaders(char *, VARIPTR *, VARIPTR) {
    }

    void ReleaseShader(T *slot) {
        slot->DecRefCount();
    }

    void DestroyShaders() {
        T *slot = slots;
        for (i32 i = 0; i < 400; ++i, ++slot) {
            if (slot->HasMarker()) {
                slot->ShaderUnInit();
            }
        }
    }

    void SetCurrentShader(T *slot) {
        bound_slot = slot;
    }

    T *GetCurrentShader() {
        return bound_slot;
    }

    /* Lets index 400 through, one past the last slot. */
    T *GetShader(u32 index) {
        if (index <= 400) {
            return &slots[index];
        }
        return NULL;
    }

    void BindShader(T *slot) {
        if (bound_slot == slot) {
            return;
        }
        if (bound_slot != NULL) {
            bound_slot->UnbindShaders();
        }
        bound_slot = slot;
        if (slot != NULL) {
            slot->BindShaders();
        }
    }

    static void SetShininessFactor(f32 shininess) {
        PCShaderShininessFactorStorage = shininess;
    }

    static f32 GetShininessFactor() {
        return PCShaderShininessFactorStorage;
    }

    T *FindShader(const ShaderObjectKey &key) {
        for (i32 i = 0; i < 400; ++i) {
            if (key == *reinterpret_cast<const ShaderObjectKey *>(slots[i].GetKeyAddress())) {
                return &slots[i];
            }
        }
        return NULL;
    }

    /* Takes the next slot without users after the last one given out, else the first one before it. */
    NuShaderObject *AllocateSlot(i32 *index) {
        i32 i;
        for (i = last_allocated + 1; i < 400; ++i) {
            if (slots[i].GetRefCount() <= 0) {
                last_allocated = i;
                slots[i].ShaderUnInit();
                *index = i;
                return &slots[i];
            }
        }
        for (i = 0; i < last_allocated; ++i) {
            if (slots[i].GetRefCount() <= 0) {
                last_allocated = i;
                slots[i].ShaderUnInit();
                *index = i;
                return &slots[i];
            }
        }
        return NULL;
    }

    NuShaderObject *Retrieve(const NUSHADERMTLDESC *desc, const NUMTL *material, i32 variant, i32 flags, bool pixel_stage) {
        AdaptDescriptor(desc, material);
        PC_SHADER_MATERIAL_FILTER filter(desc, material, variant, flags);
        ShaderObjectKey key(filter, pixel_stage);
        NuShaderObject *shader = FindShader(key);
        if (shader != NULL) {
            shader->IncRefCount();
            return shader;
        }
        i32 index;
        shader = AllocateSlot(&index);
        if (CreateShader(&filter, pixel_stage, shader, index)) {
            shader->IncRefCount();
            return shader;
        }
        return NULL;
    }
};

template <class T> ShaderManagerTemplate<T>::ShaderManagerTemplate() {
    bound_slot = NULL;
    last_allocated = -1;
    T *first = slots;
    first->IncRefCount();
}

template <class T> ShaderManagerTemplate<T>::~ShaderManagerTemplate() {
}

template <class T> bool ShaderManagerTemplate<T>::CreateShader(const PC_SHADER_MATERIAL_FILTER *, bool, NuShaderObject *, i32) {
    return false;
}

template <class T> void ShaderManagerTemplate<T>::AdaptDescriptor(const NUSHADERMTLDESC *, const NUMTL *) {
}

class ShaderManagerHLSL : public ShaderManagerTemplate<NuShaderObject> { // size 0x791b0
  public:
    ShaderCompilerBase *compiler;                // 0x7918c
    ShaderCompilerBufferAllocator vertex_source; // 0x79190
    ShaderCompilerBufferAllocator pixel_source;  // 0x791a0
    ShaderManagerHLSL(VirtualStackAllocator &);
    void SetUniformValues(i32 semantic, const f32 *values);
    void setElementfv(i32 semantic, i32 element, const f32 *values);
    void setElementsfv(i32 semantic, i32 first_element, i32 count, const f32 *values);
    void setElementsfv_transpose(i32 semantic, i32 first_element, i32 count, const f32 *values);
    void BuildPrecompiledShader(PC_SHADER_LAYER_WORD layers, const char *vertex_text, i32 vertex_length, const char *pixel_text,
                                i32 pixel_length);
    virtual ~ShaderManagerHLSL();
    virtual bool CreateShader(const PC_SHADER_MATERIAL_FILTER *, bool, NuShaderObject *, i32);
    virtual void AdaptDescriptor(const NUSHADERMTLDESC *, const NUMTL *);
};

#pragma pack(push, 4)
#pragma pack(pop)
#define PC_SHADER_MODEL_3_0 4
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct shader_uniform_record_s {
    u8 pad00[0x310];
    i32 value_count;    // 0x310
    i32 register_count; // 0x314
    i32 stage_mask;     // 0x318
    i32 register_index; // 0x31c
    u8 pad320[0x4];
    i32 binding_scope; // 0x324
    u8 pad328[0x308];
    f32 values[16]; // 0x630
} ShaderUniformRecord;

extern "C" void NuShaderObjectSetElementsfv_transpose(NuShaderObject *shader, i32 semantic, i32 first_element, i32 count,
                                                      const f32 *values);
extern "C" ShaderUniformRecord ShaderUniformRecords[100];
extern "C" void PCDeviceSetVertexShaderConstantsF(UINT start, const f32 *values, UINT count);
extern "C" void PCDeviceSetPixelShaderConstantsF(UINT start, const f32 *values, UINT count);
extern "C" void PCDeviceSetVertexShader(struct IDirect3DVertexShader9 *);
extern "C" void PCDeviceSetPixelShader(struct IDirect3DPixelShader9 *);

static bool NuShaderObjectBaseHasMarker(const NuShaderObject *shader) {
    return shader->marker >= 0;
}

static void NuShaderObjectBaseIncRefCount(NuShaderObject *shader) {
    shader->ref_count++;
}

static void NuShaderObjectBaseDecRefCount(NuShaderObject *shader) {
    shader->ref_count--;
}

static i32 NuShaderObjectBaseGetRefCount(const NuShaderObject *shader) {
    return shader->ref_count;
}

static u32 *NuShaderObjectBaseGetKeyAddress(NuShaderObject *shader) {
    return &shader->key;
}

static bool PCShaderObjectHasMarkerHLSLPc(const NuShaderObject *shader) {
    return NuShaderObjectBaseHasMarker(shader);
}

static void PCShaderObjectBeginHLSLPc(NuShaderObject *shader) {
}

static void PCShaderObjectEndHLSLPc(NuShaderObject *shader) {
}

static void PCShaderObjectIncRefCountHLSLPc(NuShaderObject *shader) {
    NuShaderObjectBaseIncRefCount(shader);
}

static void PCShaderObjectDecRefCountHLSLPc(NuShaderObject *shader) {
    NuShaderObjectBaseDecRefCount(shader);
}

static i32 PCShaderObjectGetRefCountHLSLPc(const NuShaderObject *shader) {
    return NuShaderObjectBaseGetRefCount(shader);
}

static u32 *PCShaderObjectGetKeyAddressHLSLPc(NuShaderObject *shader) {
    return NuShaderObjectBaseGetKeyAddress(shader);
}

static bool NuShaderObjectHasMarker(const NuShaderObject *shader) {
    return PCShaderObjectHasMarkerHLSLPc(shader);
}

static void NuShaderObjectBindShaders(NuShaderObject *shader) {
    PCShaderObjectBeginHLSLPc(shader);
    PCDeviceSetVertexShader(shader->vertex_shader);
    PCDeviceSetPixelShader(shader->pixel_shader);
}

static void NuShaderObjectUnbindShaders(NuShaderObject *shader) {
    PCShaderObjectEndHLSLPc(shader);
}

static void NuShaderObjectIncRefCount(NuShaderObject *shader) {
    PCShaderObjectIncRefCountHLSLPc(shader);
}

static void NuShaderObjectDecRefCount(NuShaderObject *shader) {
    PCShaderObjectDecRefCountHLSLPc(shader);
}

static u32 *NuShaderObjectGetKeyAddress(NuShaderObject *shader) {
    return PCShaderObjectGetKeyAddressHLSLPc(shader);
}

static i32 NuShaderObjectGetRefCount(const NuShaderObject *shader) {
    return PCShaderObjectGetRefCountHLSLPc(shader);
}

static i32 NuShaderObjectHasUniform(const NuShaderObject *shader, i32 uniform) {
    return shader->parameters[uniform].register_index >= 0;
}

inline void NuShaderObject::ShaderUnInit() {
    PCShaderNativeUnInit(this);
}

inline bool NuShaderObject::HasMarker() const {
    return NuShaderObjectHasMarker(this);
}

inline void NuShaderObject::BindShaders() {
    NuShaderObjectBindShaders(this);
}

inline void NuShaderObject::UnbindShaders() {
    NuShaderObjectUnbindShaders(this);
}

inline void NuShaderObject::IncRefCount() {
    NuShaderObjectIncRefCount(this);
}

inline void NuShaderObject::DecRefCount() {
    NuShaderObjectDecRefCount(this);
}

inline i32 NuShaderObject::GetRefCount() const {
    return NuShaderObjectGetRefCount(this);
}

inline u32 *NuShaderObject::GetKeyAddress() {
    return NuShaderObjectGetKeyAddress(this);
}

inline NuShaderObject::NuShaderObject() {
    PCShaderObjectCreateHLSLPc(this);
}

void ShaderManagerHLSL::setElementsfv_transpose(i32 semantic, i32 first_element, i32 count, const f32 *values) {
    ShaderUniformRecord *uniform = &ShaderUniformRecords[semantic];
    if (compiler->GetDictionaryProfile() != PC_SHADER_MODEL_3_0) {
        if (uniform->binding_scope != 0 || PCShaderCurrentObject() == NULL) {
            if (uniform->value_count <= 4) {
                memcpy(uniform->values, values, uniform->value_count * 16);
            } else if (PCShaderCurrentObject() != NULL) {
                NuError(__FUNCTION__);
            }
        }
        if ((uniform->binding_scope == 0 || uniform->binding_scope == 2) && PCShaderCurrentObject() != NULL) {
            NuShaderObject *bound = PCShaderCurrentObject();
            if (NuShaderObjectHasUniform(bound, semantic)) {
                NuShaderObjectSetElementsfv_transpose(PCShaderCurrentObject(), semantic, first_element, count, values);
            }
        }
        return;
    }
    switch (uniform->stage_mask & 3) {
        case 3:
            PCDeviceSetVertexShaderConstantsF(uniform->register_index + first_element, values, uniform->register_count * count);
            PCDeviceSetPixelShaderConstantsF(uniform->register_index + first_element, values, uniform->register_count * count);
            break;
        case 2:
            PCDeviceSetPixelShaderConstantsF(uniform->register_index + first_element, values, uniform->register_count * count);
            break;
        case 1:
            PCDeviceSetVertexShaderConstantsF(uniform->register_index + first_element, values, uniform->register_count * count);
            break;
    }
}
