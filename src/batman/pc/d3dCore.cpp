// from lb1 batman/pc/d3dCore.cpp

#include "../../nu2api/nu3d/pc/pc_types.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nuapi_unk.h"
#include "../../nu2api/nucore/numem.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "../../nu2api/nu2api_types.h"
#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../batman_types.h"
#include "../pcsettings_unk.h"
#include "../windowoptions_unk.h"
#include <d3d9.h>

class CD3DCore {
  public:
    i32 FindNearestMode(unsigned int width, unsigned int height, unsigned int depth) const;
    void SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth);
    i32 DetermineNominalAspectRatio(unsigned int width, unsigned int height) const;
    void PreInitialize();
    void FUN_0052c160();
    void FUN_0052c230();
    void FUN_0052ac00();
    void FUN_0052ada0();
    void FUN_0052af60();
    i32 FUN_0052afb0();
    void SetDepthSurfaceFrom(struct D3DSurfaceHolder *holder);
    i32 FUN_0052b020();
    i32 FUN_0052b050();
    void FUN_0052b070(char flag);
    void FUN_0052b0e0(char flag);
    void FUN_0052b1c0();
    void FUN_0052b200();
    void DrawGrid();
    void FUN_0052b2f0(char flag);
    void FUN_0052b370(char flag);
    void FUN_0052b3f0(char flag);
    void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag);
    void FUN_0052bb00(char a, char b, i32 mode);
    void SetViewport(const D3DVIEWPORT9 *vp);
    void ApplyAspectMode(i32 mode);
    void CopySurfaceTarget(char *target, D3DTEXTUREFILTERTYPE filter);
    i32 FUN_0052bac0();
    void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
    void FUN_0052ab90();
    void FUN_0052a870(i32 mode);
    void FUN_0052a890();
    void FUN_0052a9a0();
    void FUN_0052aab0();
    void FUN_0052ab20();
    i32 FUN_0052bae0();
    void FUN_0052d030();
    void FUN_0052d040();
    void FUN_0052b7b0();
    void FUN_0052b8b0();
    void FUN_0052d130(struct RtView *rt, i32 index);
    void FUN_0052bb90(i32 index, IDirect3DSurface9 *surface);
    i32 HaveVideoChangesPending();
    u32 FUN_0052bec0();
    bool FUN_0052d3f0();
    void FUN_0052ddc0(char skip);
    void FUN_0052df40(u32 color);
    void FUN_0052e2d0();
    void FUN_0052e160();
    void BuildDeviceFromResolution(i32 reposition);

    i32 f0;                   // 0x000
    IDirect3D9 *d3d;          // 0x004
    IDirect3DDevice9 *device; // 0x008
    u8 padc[0x10 - 0xc];
    u8 caps[0x130]; // 0x010, D3DCAPS9
    u32 back_width; // 0x140
    u8 pad144[0x178 - 0x144];
    D3DVIEWPORT9 viewport; // 0x178
    u8 pad190[0x1ac - 0x190];
    u8 identifier[0x450]; // 0x1ac, D3DADAPTER_IDENTIFIER9
    u8 pad5fc[0x608 - 0x5fc];
    D3DDISPLAYMODE desktop_mode; // 0x608
    i32 mode_count;              // 0x618
    D3DDISPLAYMODE *modes;       // 0x61c
    i32 current_mode;            // 0x620
    i32 nominal_aspect;          // 0x624
    f32 aspect;                  // 0x628
    i32 nominal_aspect2;         // 0x62c
    f32 aspect2;                 // 0x630
    u8 pad634[0x65c - 0x634];
    u8 flags65c; // 0x65c
    u8 pad65d[0x664 - 0x65d];
    u8 requested_windowed; // 0x664
    u8 pad665[3];
    i32 next_mode; // 0x668
    u8 next_vsync; // 0x66c
    u8 pad66d[3];
    i32 next_multisample; // 0x670
    u8 pad674[0x68c - 0x674];
    IDirect3DVertexDeclaration9 *position_uv_declaration; // 0x68c
    void *vb690;
    void *vb694;
    void *grid_vertex_buffer; // 0x698
    void *grid_index_buffer;  // 0x69c
    void *vb6a0;
    void *ib6a4;
    void *vb6a8;
    void *ib6ac;
    void *vb6b0;
    void *ib6b4;
    u8 pad6b8[0x6c4 - 0x6b8];
    u32 grid_vertex_count;   // 0x6c4
    u32 grid_triangle_count; // 0x6c8
    u32 f6cc;
    u32 f6d0;
    u32 f6d4;
    u32 f6d8;
    u32 f6dc;
    u32 f6e0;
    IDirect3DVertexDeclaration9 *screen_uv_declaration; // 0x6e4
    IDirect3DSurface9 *back_buffer;                     // 0x6e8
    u32 f6ec;
    u8 pad6f0[4];
    u32 f6f4;
    u8 pad6f8[4];
    u32 f6fc;
    u8 pad700[4];
    u32 f704;
    u8 pad708[0x720 - 0x708];
    IDirect3DSurface9 *current_surface;   // 0x720
    IDirect3DSurface9 *depth_surface_724; // 0x724
    u8 pad728[4];
    IDirect3DSurface9 *depth_surface_72c; // 0x72c
    u8 pad730[0x10];
    IDirect3DSurface9 *depth_surface_740; // 0x740
};

typedef struct GRAPHICS_DISPLAY_MODE { // size 0x10
    u32 width;                         // 0x0
    u32 height;                        // 0x4
    u32 refresh_rate;                  // 0x8
    i32 format;                        // 0xc
} GRAPHICS_DISPLAY_MODE;

i32 PCGraphicsModeCompare(const void *left_ptr, const void *right_ptr) {
    const GRAPHICS_DISPLAY_MODE *left = static_cast<const GRAPHICS_DISPLAY_MODE *>(left_ptr);
    const GRAPHICS_DISPLAY_MODE *right = static_cast<const GRAPHICS_DISPLAY_MODE *>(right_ptr);
    if (left->width == 0 && left->height == 0 && left->refresh_rate == 0) {
        return 1;
    }
    if (right->width == 0 && right->height == 0 && right->refresh_rate == 0) {
        return -1;
    }
    if (left->width < right->width) {
        return -1;
    }
    if (left->width > right->width) {
        return 1;
    }
    if (left->height < right->height) {
        return -1;
    }
    if (left->height > right->height) {
        return 1;
    }
    if (left->refresh_rate < right->refresh_rate) {
        return -1;
    }
    return left->refresh_rate > right->refresh_rate;
}

// 0: 4:3, 1: 16:9, 2: 16:10, whichever the desktop is closest to.
// from saga-pc nu2api/nuwin32/d3dCore.cpp
i32 CD3DCore::DetermineNominalAspectRatio(unsigned int width, unsigned int height) const {
    i32 result = 0;
    f32 ratio = (f32)width / (f32)height;
    f32 best = 1000.0f;
    f32 diff;
    diff = ratio - 1.3333334f;
    diff = (f32)fabs((f64)diff);
    if (diff < best) {
        best = diff;
        result = 0;
    }
    diff = ratio - 1.7777778f;
    diff = (f32)fabs((f64)diff);
    if (diff < best) {
        best = diff;
        result = 1;
    }
    diff = ratio - 1.6f;
    diff = (f32)fabs((f64)diff);
    if (diff < best) {
        best = diff;
        result = 2;
    }
    return result;
}

struct D3DSurfaceHolder {
    u8 pad0[8];
    IDirect3DSurface9 *surface;
};

struct Unk6e5270View;

struct RtView {
    Unk6e5270View *p0;
    u8 pad4[4];
    IDirect3DSurface9 *surface;
    u8 padc[8];
    u16 w;
    u16 h;
};

i32 CD3DCore::FindNearestMode(unsigned int width, unsigned int height, unsigned int depth) const {
    u32 closest_width = 10000;
    u32 closest_height = 10000;
    u32 closest_refresh = 10000;
    u32 selected = 0;
    for (u32 i = 0; i != mode_count; ++i) {
        if (abs((i32)(modes[i].Width - width)) <= abs((i32)(closest_width - width))) {
            selected = i;
            closest_width = modes[i].Width;
        }
    }
    for (u32 i = 0; i != mode_count; ++i) {
        if (modes[i].Width == closest_width && abs((i32)(modes[i].Height - height)) <= abs((i32)(closest_height - height))) {
            selected = i;
            closest_height = modes[i].Height;
        }
    }
    if (depth != 0) {
        for (u32 i = 0; i != mode_count; ++i) {
            if (modes[i].Width == closest_width && modes[i].Height == closest_height &&
                abs((i32)(modes[i].RefreshRate - depth)) <= abs((i32)(closest_refresh - depth))) {
                selected = i;
                closest_refresh = modes[i].RefreshRate;
            }
        }
    }
    if (requested_windowed != 0) {
        if (modes[selected].Width != width) {
            modes[selected].Width = width;
        }
        if (modes[selected].Height != height) {
            modes[selected].Height = height;
        }
    }
    return selected;
}
