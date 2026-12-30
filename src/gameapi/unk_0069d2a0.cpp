// from lb1 batman/pc/d3dCore.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d9.h>
struct D3DSurfaceHolder;
struct RtView;
struct Unk6e5270View;
struct Unk6e5270View;

static void NuVec4Copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static void NuVecScaleInline(f32 *dst, f32 *src, f32 s) {
    dst[0] = src[0] * s;
    dst[1] = src[1] * s;
    dst[2] = src[2] * s;
}

static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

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
    void FUN_006875d0();
    void FUN_0052b7b0();
    void FUN_0052b8b0();
    void FUN_0052d130(struct RtView *rt, i32 index);
    void FUN_0062b9f0(i32 index, IDirect3DSurface9 *surface);
    i32 HaveVideoChangesPending();
    u32 FUN_0052bec0();
    bool FUN_0052d3f0();
    void FUN_0069d0d0(char skip);
    void FUN_0069d2a0(u32 color);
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

struct NUVEC4 {
    f32 x, y, z, w;
    void SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw);

    void Set(const NUVEC4 &v) {
        NuVec4Copy(&x, (f32 *)&v.x);
    }
};

static inline NUVEC4 operator*(f32 scale, const NUVEC4 &v) {
    NUVEC4 result;
    NuVecScaleInline(&result.x, (f32 *)&v.x, scale);
    return result;
}

inline void NUVEC4::SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw) {
    x = nx;
    y = ny;
    z = nz;
    w = nw;
}

void SetUnk6e5290Value(Unk6e5270View *p);

void CD3DCore::FUN_0069d2a0(u32 color) {
    u8 *p = (u8 *)this;
    IDirect3DSurface9 *surf;
    if (*(i32 *)(p + 0x638) != 0) {
        FUN_006875d0();
        device->Clear(0, 0, 7, color, 1.0f, 0xc0);
        return;
    }
    FUN_0062b9f0(0, *(IDirect3DSurface9 **)(p + 0x6e8));
    device->SetDepthStencilSurface(depth_surface_724);
    if (depth_surface_724 != 0) {
        device->Clear(0, 0, 7, color, 1.0f, 0xc0);
    } else {
        device->Clear(0, 0, 1, color, 1.0f, 0);
    }
    if (*(i32 *)(p + 0x6fc) != 0) {
        SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6ec));
        FUN_0062b9f0(0, *(IDirect3DSurface9 **)(p + 0x6fc));
    } else {
        FUN_0062b9f0(0, *(IDirect3DSurface9 **)(p + 0x6e8));
    }
    surf = depth_surface_72c;
    IDirect3DDevice9 *d = device;
    if (surf != 0) {
        d->SetDepthStencilSurface(surf);
    } else {
        surf = depth_surface_724;
        d->SetDepthStencilSurface(surf);
    }
    device->Clear(0, 0, 7, color, 1.0f, 0xc0);
    if (*(i32 *)(p + 0x700) != 0) {
        SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f0));
        FUN_0062b9f0(1, 0);
        FUN_0062b9f0(0, *(IDirect3DSurface9 **)(p + 0x700));
        device->Clear(0, 0, 1, 0x008080ff, 1.0f, 0);
    }
    if (*(i32 *)(p + 0x704) != 0) {
        SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f4));
        FUN_0062b9f0(2, 0);
        FUN_0062b9f0(0, *(IDirect3DSurface9 **)(p + 0x704));
        device->Clear(0, 0, 1, 0xff000000, 1.0f, 0);
    }
    if (*(i32 *)(p + 0x708) != 0) {
        SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f8));
        FUN_0062b9f0(3, 0);
        FUN_0062b9f0(0, *(IDirect3DSurface9 **)(p + 0x708));
        device->Clear(0, 0, 1, 0xffffffff, 1.0f, 0);
    }
    FUN_0069d0d0(0);
}
