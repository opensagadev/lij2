// from lb1 batman/pc/windows.cpp

#include "../../nu2api/nu3d/pc/pc_types.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../pcsettings_unk.h"
#include "../windowoptions_unk.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
// gameux.h needs windows.h and rpcsal.h before it; the blank lines keep
// clang-format from sorting them back.
#include <windows.h>

#include <rpcsal.h>
#include <errno.h>
#include <gameux.h>

struct PC_STICKYKEYS { // size 0x8
    u32 cbSize;
    u32 dwFlags;
};

struct PC_FILTERKEYS { // size 0x18
    u32 cbSize;
    u32 dwFlags;
    u32 iWaitMSec;
    u32 iDelayMSec;
    u32 iRepeatMSec;
    u32 iBounceMSec;
};

typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam, u32 lparam, i32 *handled);

PC_STICKYKEYS PcStickyKeys = {sizeof(PC_STICKYKEYS)};

PC_STICKYKEYS PcToggleKeys = {sizeof(PC_STICKYKEYS)};

PC_FILTERKEYS PcFilterKeys = {sizeof(PC_FILTERKEYS)};

__declspec(dllimport) i32 __stdcall SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);

// from saga-pc nu2api/pc_window.cpp
extern "C" void PCUnmaskFloatExceptions(u32 mask) {
    u32 control = _controlfp(0, 0);
    control &= ~mask;
    _controlfp(control, _MCW_EM);
}

// from saga-pc nu2api/pc_window.cpp
extern "C" void SetAccessibility(u8 restore) {
    if (restore) {
        SystemParametersInfoA(0x3b, sizeof(PcStickyKeys), &PcStickyKeys, 0);
        SystemParametersInfoA(0x35, sizeof(PcToggleKeys), &PcToggleKeys, 0);
        SystemParametersInfoA(0x33, sizeof(PcFilterKeys), &PcFilterKeys, 0);
    } else {
        PC_STICKYKEYS sticky = PcStickyKeys;
        if (!(sticky.dwFlags & 1)) {
            sticky.dwFlags &= ~12;
            SystemParametersInfoA(0x3b, sizeof(sticky), &sticky, 0);
        }
        PC_STICKYKEYS toggle = PcToggleKeys;
        if (!(toggle.dwFlags & 1)) {
            toggle.dwFlags &= ~12;
            SystemParametersInfoA(0x35, sizeof(toggle), &toggle, 0);
        }
        PC_FILTERKEYS filter = PcFilterKeys;
        if (!(filter.dwFlags & 1)) {
            filter.dwFlags &= ~12;
            SystemParametersInfoA(0x33, sizeof(filter), &filter, 0);
        }
    }
}

char *ParseArgumentToken(char *p, char delim, char **out) {
    int n = 0;
    if (*p == delim) {
        p++;
    }
    *out = p;
    if (*p) {
        do {
            if (*p == delim) {
                *p = 0;
                p++;
                break;
            }
            p++;
            n++;
        } while (*p);
    }
    if (!n) {
        *out = 0;
    }
    return p;
}

struct HWND__;
extern "C" {
    __declspec(dllimport) void __stdcall CoUninitialize(void);
    __declspec(dllimport) i32 __stdcall SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);
    __declspec(dllimport) void *__stdcall GetCurrentThread(void);
}

extern "C" __declspec(noinline) void FUN_00527f00(void);
extern "C" void SetAccessibility(u8 restore);
extern "C" void FUN_00527f00(void);
extern "C" __declspec(noreturn) void exit(int);
typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam, u32 lparam, i32 *handled);

extern "C" {
    __declspec(dllimport) void __stdcall PostQuitMessage(i32 code);
}

extern "C" __declspec(noreturn) void __cdecl exit(int);
struct HWND__;
extern "C" {
    __declspec(dllimport) i32 __stdcall MessageBoxA(HWND__ *hwnd, const char *text, const char *caption, u32 type);
    __declspec(dllimport) i32 __stdcall ShowWindow(HWND__ *hwnd, i32 show);
    __declspec(dllimport) i32 __stdcall UpdateWindow(HWND__ *hwnd);
}

const char *SkipArgumentSpaces(const char *p) {
    while (*p == ' ') {
        p++;
    }
    return p;
}

extern "C" {
    __declspec(dllimport) void __stdcall CoUninitialize(void);
    __declspec(dllimport) i32 __stdcall SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);
    __declspec(dllimport) void *__stdcall GetCurrentThread(void);
}

extern "C" {
    __declspec(dllimport) void __stdcall PostQuitMessage(i32 code);
}

extern "C" {
    __declspec(dllimport) i32 __stdcall MessageBoxA(HWND__ *hwnd, const char *text, const char *caption, u32 type);
    __declspec(dllimport) i32 __stdcall ShowWindow(HWND__ *hwnd, i32 show);
    __declspec(dllimport) i32 __stdcall UpdateWindow(HWND__ *hwnd);
}

extern "C" BOOL PcIsWindowsVistaOrLater(void) {
    OSVERSIONINFOEXA info;
    DWORDLONG condition;
    memset(&info, 0, sizeof(info));
    info.dwOSVersionInfoSize = sizeof(info);
    info.dwMajorVersion = 6;
    info.dwMinorVersion = 0;
    condition = VerSetConditionMask(0, VER_MAJORVERSION, VER_GREATER_EQUAL);
    condition = VerSetConditionMask(condition, VER_MINORVERSION, VER_GREATER_EQUAL);
    return VerifyVersionInfoA(&info, VER_MAJORVERSION | VER_MINORVERSION, condition);
}

extern "C" {
    __declspec(dllimport) void __stdcall CoUninitialize(void);
    __declspec(dllimport) i32 __stdcall SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);
    __declspec(dllimport) void *__stdcall GetCurrentThread(void);
}

extern "C" {
    __declspec(dllimport) void __stdcall PostQuitMessage(i32 code);
}

extern "C" {
    __declspec(dllimport) i32 __stdcall MessageBoxA(HWND__ *hwnd, const char *text, const char *caption, u32 type);
    __declspec(dllimport) i32 __stdcall ShowWindow(HWND__ *hwnd, i32 show);
    __declspec(dllimport) i32 __stdcall UpdateWindow(HWND__ *hwnd);
}

extern "C" void *memset(void *dst, int value, unsigned int size);
