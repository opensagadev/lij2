// from lij1 legogame/pc/d3dCore.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d9.h>

struct CD3DCoreRes {
    void BuildDeviceFromResolution(int);
};

class CD3DCore {
  public:
    i32 FindNearestMode(unsigned int width, unsigned int height, unsigned int depth) const;
    void FUN_0070a960();

    void BuildDeviceFromResolution(i32 p0) {
        ((CD3DCoreRes *)this)->BuildDeviceFromResolution((int)p0);
    }

    i32 f0;          // 0x0
    IDirect3D9 *d3d; // 0x4
    u8 pad08[0x618];
    i32 mode_count;        // 0x620
    D3DDISPLAYMODE *modes; // 0x624
    i32 current_mode;      // 0x628
    u8 pad62c[0x40];
    i32 next_mode; // 0x66c
    u8 next_vsync; // 0x670
    u8 pad671[0x3];
    i32 next_multisample; // 0x674
    u8 pad678[0x18];
    IDirect3DVertexDeclaration9 *position_uv_declaration; // 0x690
    IDirect3DVertexDeclaration9 *screen_uv_declaration;   // 0x694
    u8 pad698[0x5c];
};

i32 PCGraphicsModeCompare(const void *left_ptr, const void *right_ptr);
extern u8 g_unk00eb5289;
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 g_shadowMethod;
extern i32 g_unk00eb5270;
extern i32 g_unk00eb520c;
extern i32 g_unk00eb5210;
extern u32 g_unk00eb5224;
extern u8 g_unk00eb5228;
extern i32 g_unk00eb522c;
extern "C" void PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **decl);
extern D3DVERTEXELEMENT9 g_unk00e79d18[];
extern D3DVERTEXELEMENT9 g_unk00e79d48[];

void CD3DCore::FUN_0070a960() {
    u32 total = d3d->GetAdapterModeCount(0, D3DFMT_X8R8G8B8);
    D3DDISPLAYMODE *all_modes = new D3DDISPLAYMODE[total];
    f0 = 0;
    u32 minimum_width = 640;
    u32 minimum_height = 480;
    if (g_shadowMethod == 2 || g_unk00eb5270 == 2) {
        minimum_width = 800;
        minimum_height = 600;
    }

    mode_count = 0;
    for (u32 i = 0; i != total; ++i) {
        d3d->EnumAdapterModes(0, D3DFMT_X8R8G8B8, i, &all_modes[i]);
        if (all_modes[i].Width >= minimum_width && all_modes[i].Height >= minimum_height && all_modes[i].RefreshRate >= 60 &&
            all_modes[i].RefreshRate <= 120) {
            if (all_modes[i].Width >= 1600 && all_modes[i].RefreshRate > 85) {
                memset(&all_modes[i], 0, sizeof(D3DDISPLAYMODE));
            } else {
                ++mode_count;
            }
        } else {
            memset(&all_modes[i], 0, sizeof(D3DDISPLAYMODE));
        }
    }

    qsort(all_modes, total, sizeof(D3DDISPLAYMODE), PCGraphicsModeCompare);
    modes = new D3DDISPLAYMODE[mode_count];
    memcpy(modes, all_modes, mode_count * sizeof(D3DDISPLAYMODE));
    delete all_modes;
    if (g_unk00eb5289 != 0 && g_unk00eb522c != 6) {
        g_unk00eb522c = 0;
    }
    i32 selected = FindNearestMode(g_unk00eb520c, g_unk00eb5210, g_unk00eb5224);
    if (selected < mode_count) {
        next_mode = selected;
    } else {
        next_mode = current_mode;
    }
    next_vsync = g_unk00eb5228;
    next_multisample = g_unk00eb522c;
    BuildDeviceFromResolution(1);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_LIGHTING, 0);
    PCDeviceCreateVertexDeclaration(g_unk00e79d18, &position_uv_declaration);
    PCDeviceCreateVertexDeclaration(g_unk00e79d48, &screen_uv_declaration);
}
