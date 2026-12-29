// from lb1 nu2api/nu3d/unk_00528e10.cpp

#include "../numath/nuinline_unk.h"

// D3DSURFACE_DESC
struct PC_TEXTURE_LEVEL_DESC {
    u8 data[0x20];
};

// The IDirect3DTexture9 slots that are used: GetLevelCount at 0x34,
// GetLevelDesc at 0x44, GetSurfaceLevel at 0x48.
struct PC_TEXTURE_RESOURCE {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual u32 __stdcall GetLevelCount();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual long __stdcall GetLevelDesc(u32 level, PC_TEXTURE_LEVEL_DESC *desc);
    virtual long __stdcall GetSurfaceLevel(u32 level, void **surface);
    virtual long __stdcall LockRect(u32 level, void *locked_rect, const void *rect, u32 flags);
    virtual long __stdcall UnlockRect(u32 level);
};

extern "C" void PCTextureLock(PC_TEXTURE_RESOURCE *texture, u32 level, const void *rect, u32 flags, void *locked_rect) {
    if (texture != 0) {
        texture->LockRect(level, locked_rect, rect, flags);
    }
}

extern "C" void PCTextureUnlock(PC_TEXTURE_RESOURCE *texture, u32 level) {
    if (texture != 0) {
        texture->UnlockRect(level);
    }
}

extern "C" void PCTextureGetSurface(PC_TEXTURE_RESOURCE *texture, u32 level, void **surface) {
    if (texture != 0) {
        texture->GetSurfaceLevel(level, surface);
    }
}

extern "C" PC_TEXTURE_LEVEL_DESC *PCTextureGetLevelDesc(PC_TEXTURE_RESOURCE *texture, u32 level) {
    static PC_TEXTURE_LEVEL_DESC description;
    if (texture != 0) {
        return texture->GetLevelDesc(level, &description) < 0 ? 0 : &description;
    }
    return 0;
}
