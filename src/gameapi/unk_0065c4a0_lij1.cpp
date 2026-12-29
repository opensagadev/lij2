// from lij1 legogame/pc/d3dCore.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d9.h>

class CD3DCore {
  public:
    i32 FindNearestMode(unsigned int width, unsigned int height, unsigned int depth) const;
    void SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth);
    void SetDepthSurfaceFrom(struct D3DSurfaceHolder *holder);
    u8 pad00[0x4];
    IDirect3DDevice9 *device; // 0x4
    u8 pad08[0x610];
    i32 mode_count; // 0x618
    u8 pad61c[0xc];
    i32 current_mode; // 0x628
    u8 pad62c[0x40];
    i32 next_mode; // 0x66c
    u8 pad670[0x80];
    IDirect3DSurface9 *depth_surface_740; // 0x6f0
};

struct D3DSurfaceHolder {
    u8 pad00[0x8];
    IDirect3DSurface9 *surface; // 0x8
};

void CD3DCore::SetDepthSurfaceFrom(D3DSurfaceHolder *holder) {
    if (holder != 0 && holder->surface != 0) {
        if (depth_surface_740 != holder->surface) {
            device->SetDepthStencilSurface(holder->surface);
            depth_surface_740 = holder->surface;
        }
    } else if (depth_surface_740 != 0) {
        device->SetDepthStencilSurface(0);
        depth_surface_740 = 0;
    }
}

void CD3DCore::SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth) {
    i32 mode = FindNearestMode(width, height, depth);
    if (mode >= mode_count) {
        mode = current_mode;
    }
    next_mode = mode;
}
