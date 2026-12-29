// from lij1 legogame/pc/windows.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct HINSTANCE__;
struct HWND__;
extern "C" __declspec(noinline) void FUN_0069e720(void);
extern "C" __declspec(noreturn) void exit(int);
typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam, u32 lparam, i32 *handled);

struct Unk00518bf0 {
    void Set(float a, int b);
};

extern PcWindowCallback g_pcWindowCallbacks[];
extern i32 g_pcWindowCallbackCount;
extern "C" i32 PcWindowQuit;
extern "C" i32 SoundVoiceEnabledGate;
extern i32 g_pcClientX;
extern i32 g_pcClientY;
extern u32 g_unk00eb2bb8;
extern u32 g_unk00eb2bbc;
extern i32 g_unk00eb5214;
extern i32 lij1_var_009207c8;
extern f32 g_pcMouseX;
extern f32 g_pcMouseY;
extern i32 lij1_var_009cc758;
extern void *lij1_var_009cc560;
extern "C" Unk00518bf0 nu_keyboard_owner;
__declspec(dllimport) void __stdcall PostQuitMessage(i32 code);
__declspec(dllimport) i32 __stdcall DefWindowProcA(void *hwnd, u32 msg, u32 wparam, u32 lparam);
__declspec(dllimport) void *__stdcall SetCursor(void *cursor);
extern "C" __declspec(noreturn) void __cdecl exit(int);
i32 lij1_fn_00527f90();
extern "C" i32 PcKeyDown(i32 show);
extern "C" void PcKeyUp(i32 scan_code);

i32 __stdcall FUN_006b05f0(void *hwnd, u32 msg, u32 wparam, u32 lparam) {
    for (i32 i = 0; i < g_pcWindowCallbackCount; i++) {
        i32 handled = 0;
        i32 r = g_pcWindowCallbacks[i](hwnd, msg, wparam, lparam, &handled);
        if (handled != 0) {
            return r;
        }
    }
    switch (msg) {
        case 8:
            SoundVoiceEnabledGate = 0;
            return 0;
        case 3: {
            u32 w = (u16)lparam;
            u32 h = lparam >> 16;
            g_pcClientX = w;
            g_pcClientY = h;
        }
            return 0;
        case 5: {
            u32 w = (u16)lparam;
            u32 h = lparam >> 16;
            g_unk00eb2bb8 = w;
            g_unk00eb2bbc = h;
            g_unk00eb5214 = w;
            lij1_var_009207c8 = h;
        }
            return 0;
        case 2:
            PcWindowQuit = 1;
            PostQuitMessage(0);
            return 0;
        case 0x10:
            PcWindowQuit = 1;
            FUN_0069e720();
            exit(0);
        case 0x1c:
            if (wparam == 0) {
                wparam = 0;
            } else {
                wparam = 1;
            }
        case 6:
            if ((u16)wparam != 0) {
                SoundVoiceEnabledGate = 1;
                if (lij1_fn_00527f90()) {
                    return 0;
                }
                if (lij1_var_009cc758 == 1) {
                    SetCursor(lij1_var_009cc560);
                    PcKeyDown(1);
                    return 0;
                }
                SetCursor(0);
                PcKeyDown(0);
                return 0;
            }
            SoundVoiceEnabledGate = 0;
            return 0;
        case 0x20:
            if (lij1_fn_00527f90()) {
                return 0;
            }
            if (lij1_var_009cc758 == 1) {
                SetCursor(lij1_var_009cc560);
                PcKeyDown(1);
                return 0;
            }
            SetCursor(0);
            PcKeyDown(0);
            return 0;
        case 0x101:
            PcKeyUp((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
            return 0;
        case 0x100:
            PcKeyDown((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
            return 0;
        default:
            return DefWindowProcA(hwnd, msg, wparam, lparam);
        case 0x281:
            return DefWindowProcA(hwnd, 0x281, wparam, 0);
        case 0x219:
            if (wparam == 7 || wparam == 0x8000) {
                nu_keyboard_owner.Set(2.0f, 3);
            }
        case 0x104:
            return 1;
        case 0x200:
            g_pcMouseX = (f32)(u16)lparam / (f32)g_unk00eb2bb8;
            g_pcMouseY = (f32)(u16)(lparam >> 16) / (f32)g_unk00eb2bbc;
            return 0;
    }
}

struct HINSTANCE__;
struct HWND__;

struct PC_WNDCLASSEXA {
    u32 cbSize;                                                               // 0x0
    u32 style;                                                                // 0x4
    i32(__stdcall *lpfnWndProc)(void *hwnd, u32 msg, u32 wparam, u32 lparam); // 0x8
    i32 cbClsExtra;                                                           // 0xc
    i32 cbWndExtra;                                                           // 0x10
    HINSTANCE__ *hInstance;                                                   // 0x14
    void *hIcon;                                                              // 0x18
    void *hCursor;                                                            // 0x1c
    void *hbrBackground;                                                      // 0x20
    const char *lpszMenuName;                                                 // 0x24
    const char *lpszClassName;                                                // 0x28
    void *hIconSm;                                                            // 0x2c
};

struct PC_MSG {
    u32 data[7];
};

struct PC_RECT {
    i32 left;   // 0x0
    i32 top;    // 0x4
    i32 right;  // 0x8
    i32 bottom; // 0xc
};

__declspec(dllimport) void *__stdcall LoadIconA(HINSTANCE__ *instance, const char *name);
__declspec(dllimport) void *__stdcall LoadCursorA(HINSTANCE__ *instance, const char *name);
__declspec(dllimport) u16 __stdcall RegisterClassExA(const PC_WNDCLASSEXA *window_class);
__declspec(dllimport) i32 __stdcall MessageBoxA(HWND__ *hwnd, const char *text, const char *caption, u32 type);
__declspec(dllimport) i32 __stdcall AdjustWindowRect(PC_RECT *rect, u32 style, i32 menu);

__declspec(dllimport)
HWND__ *__stdcall CreateWindowExA(u32 ex_style, const char *class_name, const char *window_name, u32 style, i32 x, i32 y, i32 width,
                                  i32 height, HWND__ *parent, void *menu, HINSTANCE__ *instance, void *param);

__declspec(dllimport) i32 __stdcall ShowWindow(HWND__ *hwnd, i32 show);
__declspec(dllimport) i32 __stdcall UpdateWindow(HWND__ *hwnd);
__declspec(dllimport) i32 __stdcall SendMessageA(HWND__ *hwnd, u32 msg, u32 wparam, void *lparam);
i32 NuPCCreateWindowFromHWnd(HWND__ *hwnd, i32 show);
extern PC_WNDCLASSEXA g_pcWindowClass;
extern PC_MSG g_pcWindowMessage;
extern i32 lij1_var_009cbe30;
extern i32 g_unk0103f1a0;
extern i32 g_unk0103f1a4;
extern i32 g_unk00eb521c;
extern i32 g_unk00eb5220;
extern char *g_unk0094d3a4;

i32 NuPCCreateWindow(HINSTANCE__ *instance, i32 show, i32 icon_resource) {
    void *icon = LoadIconA(instance, (const char *)(u32)(u16)icon_resource);
    memset(&g_pcWindowMessage, 0, sizeof(g_pcWindowMessage));
    g_pcWindowClass.cbSize = sizeof(g_pcWindowClass);
    g_pcWindowClass.style = 3;
    g_pcWindowClass.lpfnWndProc = FUN_006b05f0;
    g_pcWindowClass.cbClsExtra = 0;
    g_pcWindowClass.cbWndExtra = 0;
    g_pcWindowClass.hInstance = instance;
    g_pcWindowClass.hIcon = icon;
    g_pcWindowClass.hIconSm = icon;
    g_pcWindowClass.hCursor = LoadCursorA(0, (const char *)0x7f00);
    g_pcWindowClass.hbrBackground = (void *)6;
    g_pcWindowClass.lpszMenuName = 0;
    g_pcWindowClass.lpszClassName = "TTalesWindow";
    if (!RegisterClassExA(&g_pcWindowClass)) {
        MessageBoxA(0, "Window Registration Failed!", "Error!", 0x30);
        return 0;
    }
    u32 style = lij1_var_009cbe30 == 1 ? 0xcf0000 : 0x90000000;
    PC_RECT rect;
    rect.left = g_unk00eb521c;
    rect.top = g_unk00eb5220;
    i32 width = g_unk00eb5214;
    i32 height = lij1_var_009207c8;
    if (rect.left < 0) {
        rect.left = (u32)(g_unk0103f1a0 - width) >> 1;
    }
    if (rect.top < 0) {
        rect.top = (u32)(g_unk0103f1a4 - height) >> 1;
    }
    rect.right = rect.left + width;
    rect.bottom = rect.top + height;
    AdjustWindowRect(&rect, style, 0);
    rect.right -= rect.left;
    rect.bottom -= rect.top;
    HWND__ *window = CreateWindowExA(0, "TTalesWindow", (const char *)(*(i32 *)&g_unk0094d3a4), style, rect.left, rect.top, rect.right,
                                     rect.bottom, 0, 0, instance, 0);
    if (!window) {
        MessageBoxA(window, "Window Creation Failed!", "Error!", 0x30);
        return 0;
    }
    i32 result = NuPCCreateWindowFromHWnd(window, show);
    if (result == 1) {
        ShowWindow(window, show);
        UpdateWindow(window);
    }
    SendMessageA(window, 0x80, 1, icon);
    SendMessageA(window, 0x80, 0, icon);
    return result;
}
