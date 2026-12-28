// from lb1 nu2api/nu3d/unk_0069c7f0.cpp

#include "../../gameapi/emptystring_unk.h"
#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
struct ShaderBlob;

struct ShaderBlobVtbl {
    void *pad[2];
    void(__stdcall *Release)(ShaderBlob *self);
    void *(__stdcall *GetData)(ShaderBlob *self);
    i32(__stdcall *GetSize)(ShaderBlob *self);
};

struct ShaderBlob {
    ShaderBlobVtbl *vtbl;
};

struct ShaderCompiler;

struct ShaderCompilerVtbl {
    void *pad[2];
    void(__stdcall *Release)(ShaderCompiler *self);
    void *pad2[56];
    void(__stdcall *Run)(ShaderCompiler *self, i32 a, ShaderBlob **out, i32 b);
};

struct ShaderCompiler {
    ShaderCompilerVtbl *vtbl;
};

extern "C" i32 __stdcall D3DXCreateBuffer(u32 size, ShaderBlob **out);
extern "C" i32 __stdcall D3DXCreateEffectCompiler(const char *src, u32 len, const void *defines, void *include, u32 flags,
                                                  ShaderCompiler **compiler, ShaderBlob **errors);

i32 __stdcall ShaderBlob_Compile(const char *src, i32 len, void *dest, i32 unused) {
    ShaderBlob *blob;
    ShaderCompiler *compiler;
    D3DXCreateBuffer(0x80, &blob);
    D3DXCreateEffectCompiler(src, len, 0, 0, 0, &compiler, 0);
    compiler->vtbl->Run(compiler, 0, &blob, 0);
    i32 size = blob->vtbl->GetSize(blob);
    NuMemCpy(dest, blob->vtbl->GetData(blob), size);
    blob->vtbl->Release(blob);
    if (compiler) {
        compiler->vtbl->Release(compiler);
    }
    return size;
}
