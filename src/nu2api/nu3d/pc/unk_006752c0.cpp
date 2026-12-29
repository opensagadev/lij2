// from lij1 nu2api/nu3d/pc/nutex_pc.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
extern "C" void NudxFw_D3DBeginCriticalSection();
extern "C" void NudxFw_D3DEndCriticalSection();
extern "C" void d3dxCreateTextureFromFileInMemory(int a, int b, IDirect3DTexture9 **out);

struct NuTex {
    int width;  // 0x0
    int height; // 0x4
    u8 pad08[0x6c];
    int unk74;                 // 0x74
    int unk78;                 // 0x78
    IDirect3DTexture9 *d3dtex; // 0x7c
};

void NuTexCreatePS(NuTex *tex) {
    D3DSURFACE_DESC desc;
    if (tex && tex->unk74 && tex->unk78) {
        NudxFw_D3DBeginCriticalSection();
        d3dxCreateTextureFromFileInMemory(tex->unk74, tex->unk78, &tex->d3dtex);
        tex->d3dtex->GetLevelDesc(0, &desc);
        NudxFw_D3DEndCriticalSection();
        tex->width = desc.Width;
        tex->height = desc.Height;
    }
}
