// from lij1 nu2api/nu3d/unk_0066d090.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct D3DX_CONSTANT_DESCRIPTION;
struct Obj0066bc60;
struct Obj0066bc60;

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

    void *Alloc(i32 size) {
        u8 *memory = (u8 *)((u32)(cursor + 0xf) & 0xfffffff0);
        cursor = memory + size;
        return memory;
    }
};

void FUN_0066bc60(Obj0066bc60 *o) throw();

struct NuShaderObject {
    i32 state;
    i32 refs;
    u32 key;
    char pad[0x5a4];
    NuShaderObject();
    ~NuShaderObject();

    void AddRef() {
        refs++;
    }

    void ShaderUnInit() {
        FUN_0066bc60((Obj0066bc60 *)this);
    }

    i32 GetMarker();
    u32 *GetKeyAddress();
};

static i32 NuShaderObjectBaseGetMarker(const NuShaderObject *shader) {
    return shader->state;
}

static u32 *NuShaderObjectBaseGetKeyAddress(NuShaderObject *shader) {
    return &shader->key;
}

static i32 PCShaderObjectGetMarkerHLSLPc(const NuShaderObject *shader) {
    return NuShaderObjectBaseGetMarker(shader);
}

static u32 *PCShaderObjectGetKeyAddressHLSLPc(NuShaderObject *shader) {
    return NuShaderObjectBaseGetKeyAddress(shader);
}

static i32 NuShaderObjectGetMarker(const NuShaderObject *shader) {
    return PCShaderObjectGetMarkerHLSLPc(shader);
}

static u32 *NuShaderObjectGetKeyAddress(NuShaderObject *shader) {
    return PCShaderObjectGetKeyAddressHLSLPc(shader);
}

inline i32 NuShaderObject::GetMarker() {
    return NuShaderObjectGetMarker(this);
}

inline u32 *NuShaderObject::GetKeyAddress() {
    return NuShaderObjectGetKeyAddress(this);
}

inline void *operator new(size_t size, VirtualStackAllocator &a, i32 = 0) throw() {
    return a.Alloc(size);
}

struct Unklb1x00692f20Mgr {
    u8 pad00[0x4];
    NuShaderObject slots[1000]; // 0x4
    int cur;                    // 0x163784
    Obj0066bc60 *Alloc(int *out_index);
};

inline Obj0066bc60 *Unklb1x00692f20Mgr::Alloc(int *out_index) {
    i32 i;
    for (i = cur + 1; i < 1000; ++i) {
        if (slots[i].refs <= 0) {
            cur = i;
            slots[i].ShaderUnInit();
            *out_index = i;
            return (Obj0066bc60 *)&slots[i];
        }
    }
    for (i = 0; i < cur; ++i) {
        if (slots[i].refs <= 0) {
            cur = i;
            slots[i].ShaderUnInit();
            *out_index = i;
            return (Obj0066bc60 *)&slots[i];
        }
    }
    return 0;
}

struct ShaderUniformRecord {
    u8 pad00[0x10];
    u32 stage_mask;     // 0x10
    i32 register_index; // 0x14
    u8 pad18[0x44];
};

struct ID3DXConstantTable {
    virtual long __stdcall v0();
    virtual long __stdcall v1();
    virtual long __stdcall v2();
    virtual long __stdcall v3();
    virtual long __stdcall v4();
    virtual long __stdcall v5();
    virtual long __stdcall GetConstantDesc(const char *handle, D3DX_CONSTANT_DESCRIPTION *desc, u32 *count);
    virtual long __stdcall v7();
    virtual long __stdcall v8();
    virtual const char *__stdcall GetConstantByName(const char *parent, const char *name);
};

const char *PCShaderFindConstant(ShaderUniformRecord *uniform, ID3DXConstantTable *table, const char *name, i32 stage) {
    const char *handle;
    if (name != NULL && table != NULL) {
        handle = table->GetConstantByName(NULL, name);
    } else {
        handle = NULL;
    }
    if (handle != NULL && uniform->register_index >= 0) {
        uniform->stage_mask |= stage;
    }
    return handle;
}
