// from lb1 batman/pc/d3dCore.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d9.h>

class CNuConsole {
  public:
    u8 active;
    u8 debug_enabled;
    u8 pad_0x2[0x2];
    i32 cursor_x;
    i32 cursor_y;
    i32 line_count;
    i32 i10;
    i32 i14;
    i32 i18;
    i32 font_size;
    char font[0x80];
    u32 colours[5];
    i32 *pb4;
    f32 fb8;
    f32 fbc;
    f32 fc0;
    f32 fc4;
    u8 pad_0xc8[0x438];
    void *output;
    u8 output_enabled;
    u8 pad_0x505[0x3];
    // noinline: the start-up and atexit stubs call 0x52fcd0 and 0x52fcf0.
    __declspec(noinline) CNuConsole();
    __declspec(noinline) ~CNuConsole();
    void SendError(char *fmt, ...);
    void SendDebugText(char *fmt, ...);
    void ExitNow(char *fmt, ...);
    void SendWarning(char *fmt, ...);
    void SendD3DWarning(LONG hr, char *fmt, ...);
    void ResetFontUnk0052e580();
    void Unk0052e8e0();
    void Initialize();
    void CloseOutputUnk0052e540();
};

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
    i32 DetermineNominalAspectRatio(unsigned int width, unsigned int height) const;
    void PreInitialize();
    void FUN_0052c230();
    void FUN_0052ac00();
    void FUN_0052d040();
    u32 FUN_0052bec0();
    void BuildDeviceFromResolution(i32 reposition);
    i32 f0;                   // 0x0
    IDirect3D9 *d3d;          // 0x4
    IDirect3DDevice9 *device; // 0x8
    u8 pad0c[0x4];
    u8 caps[0x130]; // 0x10
    u8 pad140[0x6c];
    u8 identifier[0x450]; // 0x1ac
    u8 pad5fc[0x14];
    D3DDISPLAYMODE desktop_mode; // 0x610
    u8 pad620[0x4];
    D3DDISPLAYMODE *modes; // 0x624
    i32 current_mode;      // 0x628
    i32 nominal_aspect;    // 0x62c
    f32 aspect;            // 0x630
    i32 nominal_aspect2;   // 0x634
    f32 aspect2;           // 0x638
    u8 pad63c[0x30];
    u8 requested_windowed; // 0x66c
    u8 pad66d[0x3];
    i32 next_mode; // 0x670
    u8 next_vsync; // 0x674
    u8 pad675[0x3];
    i32 next_multisample; // 0x678
    u8 pad67c[0xd0];
};

extern CNuConsole g_nuConsole;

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

void CD3DCore::PreInitialize() {
    d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (d3d == NULL) {
        g_nuConsole.ExitNow("Failed to initialize DirectX");
    }
    d3d->GetDeviceCaps(0, D3DDEVTYPE_HAL, (D3DCAPS9 *)caps);
    d3d->GetAdapterIdentifier(0, 0, (D3DADAPTER_IDENTIFIER9 *)identifier);
    d3d->GetAdapterDisplayMode(0, &desktop_mode);
    u32 width = desktop_mode.Width;
    u32 height = desktop_mode.Height;
    nominal_aspect = DetermineNominalAspectRatio(width, height);
    f32 ratio = (f32)width / (f32)height;
    nominal_aspect2 = nominal_aspect;
    aspect = ratio;
    aspect2 = ratio;
}
