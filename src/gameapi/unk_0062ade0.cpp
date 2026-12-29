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

struct CD3DCoreInit {
    u8 pad00[0x4];
    u32 d3d;               // 0x4
    u32 device;            // 0x8
    i32 adapter;           // 0xc
    u8 caps[0x130];        // 0x10
    u8 parameters[0x38];   // 0x140
    D3DVIEWPORT9 viewport; // 0x178
    u8 pad190[0x14];
    u32 f1a8;             // 0x1a4
    u8 identifier[0x44c]; // 0x1a8
    u32 device_type;      // 0x5f4
    u32 creation_flags;   // 0x5f8
    u8 f600;              // 0x5fc
    u8 pad5fd[0x3];
    u32 present_result;          // 0x600
    D3DDISPLAYMODE desktop_mode; // 0x604
    u8 pad614[0x8];
    u32 current_mode; // 0x61c
    u32 aspect_mode;  // 0x620
    u32 mode_count;   // 0x624
    void *modes;      // 0x628
    f32 aspect;       // 0x62c
    u32 aspect_mode2; // 0x630
    f32 aspect2;      // 0x634
    u8 f634;          // 0x638
    u8 pad639[0x3];
    u32 multisample_index; // 0x63c
    u8 multisample_tested; // 0x640
    u8 pad641[0x3];
    i32 quality[5]; // 0x644
    u8 pad658[0x4];
    u32 f658;              // 0x65c
    u32 f65c;              // 0x660
    u32 f660;              // 0x664
    u8 requested_windowed; // 0x668
    u8 pad669[0x3];
    u32 next_mode; // 0x66c
    u8 next_vsync; // 0x670
    u8 pad671[0x3];
    u32 next_multisample;       // 0x674
    u16 requested_target_count; // 0x678
    u8 pad67a[0x16];
    u32 buffers[12];        // 0x690
    u32 grid_rows;          // 0x6c0
    u32 grid_columns;       // 0x6c4
    u32 counts[10];         // 0x6c8
    u32 textures[4];        // 0x6f0
    u32 target_surfaces[4]; // 0x700
    i32 target_kinds[4];    // 0x710
    u16 target_count;       // 0x720
    u8 pad722[0x2];
    u32 surfaces[4];     // 0x724
    u32 target_cache[4]; // 0x734
    i32 f740;            // 0x744
    u32 f744;            // 0x748
    u32 f748;            // 0x74c
    u32 f74c;            // 0x750
    u8 f750;             // 0x754
    u8 f751;             // 0x755
    CD3DCoreInit();
    u8 pad756[0x2];
};

CD3DCoreInit::CD3DCoreInit() {
    aspect = 1.3333334f;
    aspect2 = 1.3333334f;
    d3d = 0;
    device = 0;
    adapter = -1;
    f1a8 = 0;
    device_type = 1;
    creation_flags = 0;
    f600 = 0;
    present_result = 0;
    mode_count = 0;
    modes = 0;
    current_mode = 0;
    aspect_mode = 0;
    aspect_mode2 = 0;
    f634 = 0;
    multisample_index = 0;
    multisample_tested = 0;
    f65c = 0;
    f660 = 0;
    requested_windowed = 1;
    next_mode = 0;
    next_vsync = 0;
    next_multisample = 0;
    requested_target_count = 1;
    buffers[0] = 0;
    buffers[1] = 0;
    buffers[2] = 0;
    buffers[3] = 0;
    buffers[4] = 0;
    buffers[5] = 0;
    buffers[6] = 0;
    buffers[7] = 0;
    buffers[8] = 0;
    buffers[9] = 0;
    buffers[10] = 0;
    buffers[11] = 0;
    grid_rows = 1;
    grid_columns = 1;
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    counts[3] = 0;
    counts[4] = 0;
    counts[5] = 0;
    counts[6] = 0;
    counts[7] = 0;
    counts[8] = 0;
    counts[9] = 0;
    target_count = 1;
    surfaces[0] = 0;
    surfaces[1] = 0;
    surfaces[2] = 0;
    surfaces[3] = 0;
    f744 = 0;
    f748 = 0;
    f74c = 0;
    f750 = 1;
    f751 = 0;
    memset(identifier, 0, sizeof(identifier));
    memset(caps, 0, sizeof(caps));
    memset(parameters, 0, sizeof(parameters));
    memset(&viewport, 0, sizeof(viewport));
    memset(&desktop_mode, 0, sizeof(desktop_mode));
    *(i32 *)(parameters + 0x20) = requested_windowed;
    for (i32 i = 1; i != 5; ++i) {
        quality[i] = -1;
    }
    quality[0] = 0;
    f658 = 0;
    for (i32 j = 0; j != 4; ++j) {
        textures[j] = 0;
        target_surfaces[j] = 0;
        target_kinds[j] = -1;
        target_cache[j] = 0;
    }
    f740 = -1;
}
