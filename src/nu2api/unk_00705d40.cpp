// from lij1 nu2api/nudebug_pc.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <signal.h>
#include <process.h>
#include <string.h>
extern "C" char PCNativeDebugFormatBuffer[];
extern "C" char PCNativeDebugOutputBuffer[];

typedef struct PC_NATIVE_DEBUG_HEADER {
    u8 pad00[0xa4];
} PC_NATIVE_DEBUG_HEADER;

typedef struct PC_NATIVE_DEBUG_VERTEX {
    u8 pad00[0x14];
} PC_NATIVE_DEBUG_VERTEX;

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
    PC_NATIVE_DEBUG_STATE();
    ~PC_NATIVE_DEBUG_STATE();
    void InitializeHeader();
    void UpdateGeometry();
    void Initialize();
    void Shutdown();
    PC_NATIVE_DEBUG_STATE *DebugState();
    void SetDebugEnabled(u8 value);
} PC_NATIVE_DEBUG_STATE;

extern "C" void PCNativeDebugPrint(PC_NATIVE_DEBUG_STATE *state, const char *format, ...);
extern "C" void PCNativeWarningPrint(PC_NATIVE_DEBUG_STATE *state, const char *format, ...);
typedef i32 NUFILE;
extern "C" void NuFileWriteString(NUFILE file, const char *text);
extern HWND g_hwnd;
extern "C" char PCNativeDebugOutputBuffer[2048];
extern "C" char PCNativeDebugFormatBuffer[2048];

void PCNativeDebugPrint(PC_NATIVE_DEBUG_STATE *state, const char *format, ...) {
    va_list args;
    if (format != NULL) {
        va_start(args, format);
        vsprintf(PCNativeDebugFormatBuffer, format, args);
        va_end(args);
    }
    sprintf(PCNativeDebugOutputBuffer, "NUDEBUG: %s", PCNativeDebugFormatBuffer);
    if (state->enabled != 0) {
        OutputDebugStringA(PCNativeDebugOutputBuffer);
    }
}

extern "C" void PCNativeMessagePrint(PC_NATIVE_DEBUG_STATE *state, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        va_start(arguments, format);
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        va_end(arguments);
    }
    sprintf(PCNativeDebugOutputBuffer, "\n%s\n", PCNativeDebugFormatBuffer);
    MessageBoxA(g_hwnd, PCNativeDebugOutputBuffer, "", 0x30);
}

// from lij1 nu2api/nudebug_pc.cpp
extern "C" char PCNativeDebugFormatBuffer[];
extern "C" char PCNativeDebugOutputBuffer[];
extern "C" void lij1_fn_PCNativeErrorHook(char *text);
extern "C" void PCNativeErrorPrint(PC_NATIVE_DEBUG_STATE *state, const char *format, ...);
extern "C" void NuFileWriteString(NUFILE file, const char *text);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern HWND g_hwnd;
extern "C" char PCNativeDebugOutputBuffer[2048];
extern "C" char PCNativeDebugFormatBuffer[2048];

extern "C" void PCNativeErrorPrint(PC_NATIVE_DEBUG_STATE *state, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        va_start(arguments, format);
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        va_end(arguments);
    }
    sprintf(PCNativeDebugOutputBuffer, "Important. Do not ignore!\n\n%s\n\n(Your application has generated an error message)\n\n",
            PCNativeDebugFormatBuffer);
    lij1_fn_PCNativeErrorHook(PCNativeDebugOutputBuffer);
    switch (MessageBoxA(g_hwnd, PCNativeDebugOutputBuffer, "Nu2Api Runtime Error!", 0x12)) {
        case IDABORT:
            raise(22);
            _exit(3);
        case IDRETRY:
            DebugBreak();
            break;
    }
    sprintf(PCNativeDebugOutputBuffer, "NUERROR: %s\r\n", PCNativeDebugFormatBuffer);
    OutputDebugStringA(PCNativeDebugOutputBuffer);
    if (state->write_log && state->log_file != 0) {
        NuFileWriteString(state->log_file, PCNativeDebugOutputBuffer);
    }
}

extern "C" void PCNativeWarningPrint(PC_NATIVE_DEBUG_STATE *state, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        va_start(arguments, format);
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        va_end(arguments);
    }
    sprintf(PCNativeDebugOutputBuffer, "NUWARNING: %s\r\n", PCNativeDebugFormatBuffer);
    OutputDebugStringA(PCNativeDebugOutputBuffer);
    if (state->write_log && state->log_file != 0) {
        NuFileWriteString(state->log_file, PCNativeDebugOutputBuffer);
    }
}

extern "C" const char *WINAPI DXGetErrorString9A(HRESULT result);
extern "C" const char *WINAPI DXGetErrorDescription9A(HRESULT result);

extern "C" void PCNativeD3DWarningPrint(PC_NATIVE_DEBUG_STATE *state, HRESULT result, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        va_start(arguments, format);
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        va_end(arguments);
    }
    sprintf(PCNativeDebugOutputBuffer, "NUD3DWARNING: %s, DirectDescription: %s, %s\r\n", PCNativeDebugFormatBuffer,
            DXGetErrorString9A(result), DXGetErrorDescription9A(result));
    OutputDebugStringA(PCNativeDebugOutputBuffer);
    if (state->write_log && state->log_file != 0) {
        NuFileWriteString(state->log_file, PCNativeDebugOutputBuffer);
    }
}
