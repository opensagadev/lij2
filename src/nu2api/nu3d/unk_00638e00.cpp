// from lij1 nu2api/nu3d/unk_0066c000.cpp

#include "../../nu2api/nucore/common.h"
struct StringBuffer;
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
};

class ShaderBuilderUnk20c {
  public:
    ~ShaderBuilderUnk20c();
    u8 pad[0xca0 - 0x20c];
};

class ShaderBuilderUnkca0 {
  public:
    ~ShaderBuilderUnkca0();
    u8 pad[0x10];
};

class ShaderBuilderUnkcb0 {
  public:
    ~ShaderBuilderUnkcb0();
    u8 pad[4];
};

class ShaderBuilderGen {
  public:
    virtual ~ShaderBuilderGen();
    virtual void Vfn1();
    virtual void Vfn2();
    virtual void Vfn3();
    virtual void Vfn4();
    virtual void buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp);
    virtual void buildFilterHeader(ShaderMtlDescFilter const *filter, PreInterpretor &interp);

    void buildShaderCode(ShaderMtlDescFilter const *filter, StringBuffer *a, StringBuffer *b);
    void SetIncludeDirectories(char const *dirs);
    void SetSaveDirectory(char const *dir);

    char save_dir[0x100];     // 0x4
    char include_dirs[0x104]; // 0x104
    i32 f208;                 // 0x208
    ShaderBuilderUnk20c m20c; // 0x20c
    ShaderBuilderUnkca0 mca0; // 0xca0
    ShaderBuilderUnkcb0 mcb0; // 0xcb0
};

void ShaderBuilderGen::buildHeader(nushadermtldesc_s const *desc, PreInterpretor &interp) {
    ShaderMtlDescFilter filter(desc, 0, 0, 0);
    buildFilterHeader(&filter, interp);
}
