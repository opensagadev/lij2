// from lij1 nu2api/nu3d/unk_00673d10.cpp

#include "../../nu2api/nucore/common.h"
struct ShaderParserNode;
struct VirtualStackAllocator;
struct nushadermtldesc_s;
struct numtl_s;
struct nushadermtldesc_s;

class ShaderMtlDescFilter {
  public:
    i32 p0;
    i32 p1;
    i32 p2;
    i32 p3;
    i32 p4;
    i32 p5;
    i32 p6;
    i32 p7;

    ShaderMtlDescFilter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b) {
        Init(desc, mtl, a, b);
    }

    void Init(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a, i32 b);
};

class PreInterpretor {
  public:
    void addSymbol(char const *name, char const *value, bool constant);
    u8 pad00[0xa68];
};

class ShaderCompilerBufferAllocator {
  public:
    void Resize(i32 size);

    char *GetData() {
        return buffer;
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

    char *buffer; // 0x0
    i32 length;   // 0x4
    i32 capacity; // 0x8
};

class ShaderBuilderGen {
  public:
    u8 pad4[0x100];
    char include_directories[0x100]; // 0x104
    u8 pad204[4];
    ShaderParserNode *parsed_source; // 0x208
    u8 pad20c[0xca0 - 0x20c];
    ShaderCompilerBufferAllocator source_buffer; // 0xca0
    u8 padcac[0xcb0 - 0xcac];
    u8 parser_memory[4]; // 0xcb0

    bool LoadFile(const char *name);

    ShaderParserNode *ParseFile(const char *filename, ShaderCompilerBufferAllocator *input, i32 offset, VirtualStackAllocator *memory);
    virtual void Vfn0();
    virtual void Vfn1();
    virtual void Vfn2();
    virtual void Vfn3();
    virtual void Vfn4();
    // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
    virtual void buildHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp);
    virtual void buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp);
};

class HLSLShaderBuilder : public ShaderBuilderGen {
  public:
    void lij1_fn_006725e0(ShaderMtlDescFilter const *filter, PreInterpretor &interp); // ShaderBuilderGen::buildHeader, not written yet
    // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
    virtual void buildHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp);
    virtual void buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp);
};

void HLSLShaderBuilder::buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp) {
    ShaderMtlDescFilter filter(desc, 0, 0, 0);
    buildHeader(&filter, interp);
}

void HLSLShaderBuilder::buildHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp) {
    lij1_fn_006725e0(filter, interp);
    interp.addSymbol("BUILD_VERTEX_SHADER", 0, false);
    interp.addSymbol("BUILD_PIXEL_SHADER", 0, false);
    interp.addSymbol("HLSL_LANGUAGE", 0, false);
    interp.addSymbol("COLOR_FACTOR", "2.0", true);
}
