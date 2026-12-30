// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>
#include <xmemory>
#include <float.h>
#include <stdarg.h>
struct Unk6f8c00Params;
void lb1_fn_006e40d0(...);

struct PCSettingsManager {
    u8 pad00[0x477];
    u8 f477; // 0x477
    u8 pad478[0x2];
    bool allow_vendor_extensions; // 0x47a
    u8 use_hires;                 // 0x47b
    PCSettingsManager();
    u8 pad47c[0x8];
};

extern PCSettingsManager g_unk00eb4e0e;

struct D3DCOREVIEWPORT_s {
    // size 0x18
    u32 x, y;
    u32 width, height; // 0x8
    u8 pad10[0x8];
};

struct D3DCOREMODE_s {
    // size 0x10
    u32 width, height;
    u8 pad08[0x8];
};

struct CD3DCoreGrab { // size 0x754
    u32 f0;
    u32 d3d;      // 0x004
    void *device; // 0x008
    i32 adapter;  // 0x00c

    struct { // D3DCAPS9
        u32 unknown_00[15];
        u32 texture_caps;        // 0x04c
        u32 texture_filter_caps; // 0x050
        u32 unknown_44[10];
        u32 max_anisotropy; // 0x07c
        u32 unknown_70[6];
        u32 stencil_caps; // 0x098
        u32 unknown_8c[3];
        u32 max_simultaneous_textures; // 0x0a8
        u32 unknown_9c[37];
    } caps; // 0x010

    struct {                    // D3DPRESENT_PARAMETERS
        u32 back_buffer_width;  // 0x140
        u32 back_buffer_height; // 0x144
        i32 back_buffer_format; // 0x148
        u32 unknown_0c[5];
        i32 windowed; // 0x160
        u32 unknown_24[5];
    } parameters; // 0x140

    D3DCOREVIEWPORT_s viewport; // 0x178
    u8 pad190[0x1a8 - 0x190];
    u32 f1a8;

    struct { // D3DADAPTER_IDENTIFIER9
        char driver[0x200];
        char description[0x200];
        char device_name[0x20];
        u32 driver_version[2];
        i32 vendor_id; // 0x5d4
        i32 device_id; // 0x5d8
        u32 unknown_430[7];
    } identifier; // 0x1ac

    u32 device_type;    // 0x5f8
    u32 creation_flags; // 0x5fc
    u8 f600;
    u32 present_result;         // 0x604
    D3DCOREMODE_s desktop_mode; // 0x608
    u32 mode_count;             // 0x618
    void *modes;                // 0x61c
    i32 current_mode;           // 0x620
    u32 aspect_mode;            // 0x624
    f32 aspect;                 // 0x628
    i32 aspect_mode2;           // 0x62c
    f32 aspect2;                // 0x630
    u8 f634;
    i32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    i32 quality[5];        // 0x640
    u8 pad654[4];
    u32 f658;
    u32 f65c;
    u32 f660;
    u8 requested_windowed;      // 0x664
    i32 next_mode;              // 0x668
    u8 next_vsync;              // 0x66c
    i32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 pad676[0x68c - 0x676];
    u32 buffers[12];        // 0x68c
    u32 grid_rows;          // 0x6bc
    u32 grid_columns;       // 0x6c0
    u32 counts[10];         // 0x6c4
    u32 textures[4];        // 0x6ec
    u32 target_surfaces[4]; // 0x6fc
    i32 target_kinds[4];    // 0x70c
    u16 target_count;       // 0x71c
    u32 surfaces[4];        // 0x720
    u32 target_cache[4];    // 0x730
    i32 f740;               // 0x740
    i32 f744;
    i32 f748;
    i32 f74c;
    u8 f750;
    char f751;

    CD3DCoreGrab();
    // noinline: the atexit stub jumps to 0x52d440.
    __declspec(noinline) ~CD3DCoreGrab();
};

extern CD3DCoreGrab g_unk0103eb40;

struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();

    virtual void initTextureResources(i32 width, i32 height) {
    }

    virtual void destroyTextureResources() {
    }

    virtual void render() {
    }

    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuSSAOFilterGen : NuPostFilterGen {
    NuSSAOFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
};

struct NuSSAOFilter : NuSSAOFilterGen {
    NuSSAOFilter();
    virtual void initResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    i32 program2;                   // 0x0c
    struct Unk6f8c00Params *params; // 0x10
    i32 sample_count;               // 0x14

    struct {
        f32 x, y, z, w;
    } samples[8]; // 0x18
};

struct Unk6f3d80Tex;
i32 FUN_006fd8d0(i32 count, ...);
extern u32 g_unk00ceef10[];

struct Unk6f3d80Tex {
    u8 pad00[0x28];
};

#pragma pack(push, 1)
#pragma pack(pop)
extern u32 g_unk00cee170[];
extern u32 g_unk00cecf20[];
extern u32 g_unk00cedda8[];
extern u32 g_unk00ceb8f0[];
extern u32 g_unk00cee0b0[];

void NuSSAOFilter::initResources() {
    NuSSAOFilterGen::initResources();
    if (g_unk00eb4e0e.use_hires) {
        if (((Unk6f3d80Tex *)g_unk0103eb40.surfaces[2])) {
            if (!g_unk0103eb40.f751) {
                program = FUN_006fd8d0(2, g_unk00cee170, g_unk00cecf20);
            } else {
                program = FUN_006fd8d0(2, g_unk00cee170, g_unk00cedda8);
            }
        } else if (g_unk00eb4e0e.allow_vendor_extensions && g_unk0103eb40.f751) {
            lb1_fn_006e40d0();
        } else {
            program = FUN_006fd8d0(2, g_unk00cee170, g_unk00ceb8f0);
        }
        program2 = FUN_006fd8d0(2, g_unk00ceef10, g_unk00cee0b0);
    }
    if (program == 0) {
        g_unk00eb4e0e.f477 = 0;
    }
}

struct CD3DCoreGrab;
