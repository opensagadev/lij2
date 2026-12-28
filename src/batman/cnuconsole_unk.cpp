// from lb1 batman/cnuconsole_unk.cpp

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/pc/devicestatecache_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nu3d/pc/pcframestats.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nufile.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <d3d9.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// Declared here so the extern "C" functions below name the C++ objects.
u8 PCDeviceStateCacheEnabled = 1;
static char g_error_msg[0x800] = {0};
static char PCNativeDebugFormatBuffer[0x800] = {0};
i32 PCDeviceLastResult = 0;
PC_DEVICE_STATE_CACHE g_unk00fda2f0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern HWND g_hwnd;
extern i32 PCDeviceSamplerInvalidation[][2];

void Unk_0052e500(char *msg);
int NuFileWriteString(int output, char *msg);
extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);
extern "C" const char *WINAPI DXGetErrorDescription9A(HRESULT hr);

struct Unk_0052e530_s {
    Unk_0052e530_s *Get();
};

Unk_0052e530_s *Unk_0052e530_s::Get() {
    return this;
}

struct Unk_0052e560_s {
    u8 unk_00[0x1];
    u8 value; // 0x1
    void Set(u8 v);
};

void Unk_0052e560_s::Set(u8 v) {
    value = v;
}

void Unk_0062bdb0(void) {
}

void CNuConsole::ResetFontUnk0062bdc0() {
    i14 = -1;
    i10 = -1;
    i18 = -1;
    font_size = 12;
    strcat(font, "Arial");
    colours[0] = 0xff;
    colours[1] = 0xff4c5844;
    colours[2] = 0xff889180;
    colours[3] = 0xff2d3128;
    colours[4] = 0xff3e4637;
}

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_VERTEX { // size 0x14
    f32 x;                              // 0x00
    f32 y;                              // 0x04
    f32 z;                              // 0x08
    f32 w;                              // 0x0c
    u32 colour;                         // 0x10
} PC_NATIVE_DEBUG_VERTEX;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_HEADER { // size 0xa4
    i32 first;                          // 0x00
    i32 second;                         // 0x04
    i32 third;                          // 0x08
    i32 font_size;                      // 0x0c
    char label[128];                    // 0x10
    u32 shadow_colour;                  // 0x90
    u32 face_colour;                    // 0x94
    u32 high_colour;                    // 0x98
    u32 low_colour;                     // 0x9c
    u32 inner_colour;                   // 0xa0
} PC_NATIVE_DEBUG_HEADER;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_STATE {      // size 0x508
    u8 initialised;                         // 0x000
    u8 enabled;                             // 0x001
    u8 unknown_002[2];                      // 0x002
    i32 cursor_x;                           // 0x004
    i32 cursor_y;                           // 0x008
    i32 line_count;                         // 0x00c
    PC_NATIVE_DEBUG_HEADER header;          // 0x010
    PC_NATIVE_DEBUG_HEADER *current_header; // 0x0b4
    f32 top;                                // 0x0b8
    f32 left;                               // 0x0bc
    f32 right;                              // 0x0c0
    f32 bottom;                             // 0x0c4
    PC_NATIVE_DEBUG_VERTEX vertices[54];    // 0x0c8
    i32 log_file;                           // 0x500
    u8 write_log;                           // 0x504
    u8 unknown_505[3];                      // 0x505
#ifdef __cplusplus
    void InitializeHeader();
    void UpdateGeometry();
    void Initialize();
    void Shutdown();
    PC_NATIVE_DEBUG_STATE *DebugState();
    void SetDebugEnabled(u8 value);
#endif
} PC_NATIVE_DEBUG_STATE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
extern "C" void PCNativeDebugPrintAt(PC_NATIVE_DEBUG_STATE *state, i32 x, i32 y, u32 colour, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        va_start(arguments, format);
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        va_end(arguments);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
extern "C" void PCNativeDebugFormat(PC_NATIVE_DEBUG_STATE *state, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        va_start(arguments, format);
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        va_end(arguments);
    }
}

i32 NuFileOpen(char *name, i32 mode);

struct PC_NATIVE_DEBUG_POSITION {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

static void DebugPoint(PC_NATIVE_DEBUG_VERTEX *vertex, f32 x, f32 y) {
    PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)vertex;
    PC_NATIVE_DEBUG_POSITION position;
    position.x = x;
    position.y = y;
    position.z = 0.5f;
    position.w = 1.0f;
    *out = position;
}

#define DEBUG_RECT(vertex, left, top, right, bottom)                                                                                       \
    DebugPoint(&(vertex)[0], left, top);                                                                                                   \
    DebugPoint(&(vertex)[1], right, top);                                                                                                  \
    DebugPoint(&(vertex)[2], right, bottom);                                                                                               \
    DebugPoint(&(vertex)[3], left, top);                                                                                                   \
    DebugPoint(&(vertex)[4], right, bottom);                                                                                               \
    DebugPoint(&(vertex)[5], left, bottom)

void CNuConsole::Unk0062be70() {
    PC_NATIVE_DEBUG_STATE *self = (PC_NATIVE_DEBUG_STATE *)this;
    PC_NATIVE_DEBUG_VERTEX *vertex = self->vertices;
    DEBUG_RECT(&vertex[0], self->left + 1, self->top + 1, self->right, self->bottom);
    DEBUG_RECT(&vertex[6], self->left, self->top, self->right - 1, self->bottom - 1);
    DEBUG_RECT(&vertex[12], self->left + 1, self->top + 1, self->right - 1, self->bottom - 1);
    for (i32 i = 0; i < 6; i++) {
        self->vertices[i].colour = self->current_header->low_colour;
    }
    for (i32 i = 6; i < 12; i++) {
        self->vertices[i].colour = self->current_header->high_colour;
    }
    for (i32 i = 12; i < 18; i++) {
        self->vertices[i].colour = self->current_header->face_colour;
    }
    DEBUG_RECT(&vertex[18], self->left + 5, self->top + 15, (self->right - 5) - 1, (self->bottom - 40) - 1);
    DEBUG_RECT(&vertex[24], (self->left + 5) + 1, (self->top + 15) + 1, self->right - 5, self->bottom - 40);
    DEBUG_RECT(&vertex[30], (self->left + 5) + 1, (self->top + 15) + 1, (self->right - 5) - 1, (self->bottom - 40) - 1);
    for (i32 i = 18; i < 24; i++) {
        self->vertices[i].colour = self->current_header->low_colour;
    }
    for (i32 i = 24; i < 30; i++) {
        self->vertices[i].colour = self->current_header->high_colour;
    }
    for (i32 i = 30; i < 36; i++) {
        self->vertices[i].colour = self->current_header->inner_colour;
    }
    DEBUG_RECT(&vertex[36], (self->left + 5) + 1, (self->bottom - 35) + 1, self->right - 5, self->bottom - 5);
    DEBUG_RECT(&vertex[42], self->left + 5, self->bottom - 35, (self->right - 5) - 1, (self->bottom - 5) - 1);
    DEBUG_RECT(&vertex[48], (self->left + 5) + 1, (self->bottom - 35) + 1, (self->right - 5) - 1, (self->bottom - 5) - 1);
    for (i32 i = 36; i < 42; i++) {
        self->vertices[i].colour = self->current_header->high_colour;
    }
    for (i32 i = 42; i < 48; i++) {
        self->vertices[i].colour = self->current_header->low_colour;
    }
    for (i32 i = 48; i < 54; i++) {
        self->vertices[i].colour = self->current_header->inner_colour;
    }
}

CNuConsole g_nuConsole;

CNuConsole::CNuConsole() {
    debug_enabled = 1;
    output_enabled = 0;
    cursor_x = 0;
    cursor_y = 0;
    line_count = 0;
    output = 0;
}

CNuConsole::~CNuConsole() {
    if (active) {
        active = 0;
        if (output_enabled) {
            NuFileClose((int)output);
        }
    }
}

void CNuConsole::Initialize() {
    char path[0x400];
    fb8 = 100.0f;
    active = 1;
    fbc = 100.0f;
    fc0 = 600.0f;
    fc4 = 500.0f;
    ResetFontUnk0062bdc0();
    pb4 = &i10;
    Unk0062be70();
    if (output_enabled) {
        sprintf(path, "Log.txt");
        output = (void *)NuFileOpen(path, 1);
        if (output != NULL) {
            NuFileWriteString((int)output, "-- Log Started --\n\n");
        }
    }
}

inline PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() {
    Invalidate();
}

// noinline: the start-up stub jumps here.
__declspec(noinline) void PC_DEVICE_STATE_CACHE::Invalidate() {
    vertex_declaration = (void *)-1;
    index_buffer = (void *)-1;
    vertex_buffer = (void *)-1;
    stream_stride = (u32)-1;
    stream_number = (u32)-1;
    stream_offset = (u32)-1;
    for (i32 stage = 0; stage < 5; ++stage) {
        textures[stage] = (void *)-1;
    }
    for (i32 index = 0; index < 8 * 14; ++index) {
        sampler_states[0][index] = -1;
    }
    state_key = -1;
    render_states[0] = -1;
    render_states[1] = -1;
    render_states[2] = -1;
    render_states[3] = -1;
    render_states[4] = -1;
    render_states[5] = -1;
    render_states[6] = -1;
    render_states[7] = -1;
    render_states[8] = -1;
    render_states[9] = -1;
    render_states[10] = -1;
    render_states[11] = -1;
}

static __declspec(noinline) void Unk_0052fe40(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

// Keeps Unk_0052fe40 alive and static; its callers are not known.
void Unk_InlineUser_0052fe40(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    Unk_0052fe40(out, x, y, z, w);
}

extern CD3DCoreGrab g_d3dCoreGrab;

class CD3DCore {
  public:
    void FUN_0052af60();
    i32 FUN_0052afb0();
    void SetViewport(const D3DVIEWPORT9 *vp);
};

struct Unk_0052fe60_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0052fe60_s::Get() {
    return value;
}

struct Unk_0052fe70_s {
    u8 unk_00[0x178];
    i32 value; // 0x178
    i32 *Get();
};

i32 *Unk_0052fe70_s::Get() {
    return &value;
}

struct Unk_0052fe80_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

i32 Unk_0052fe80_s::Get() {
    return value;
}

extern i32 PCDeviceHardwareVertexProcessingPC;

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);

struct Unk_VtObj {
    struct Unk_Vt *vt;
};

struct Unk_Vt {
    char pad[0x30];
    i32(__stdcall *fn)(Unk_VtObj *);
};

struct Unk_Vt2 {
    char pad[0x2c];
    i32(__stdcall *fn)(void *, i32, i32, i32, i32);
};

struct Unk_VtObj2 {
    struct Unk_Vt2 *vt;
};
