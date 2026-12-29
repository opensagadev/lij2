// from lij1 legogame/unk_0051f580.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
extern HWND g_nuPCWindow;
extern HWND g_hwnd;

int NuPCCreateWindowFromHWnd(HWND hwnd, int show) {
    HANDLE mutex = CreateMutexA(NULL, TRUE, "TTales-{BB049982-BDFA-42a0-8584-3917255CBA0E} ");
    bool already_running = GetLastError() == ERROR_ALREADY_EXISTS;
    if (mutex) {
        ReleaseMutex(mutex);
    }
    if (already_running) {
        HWND other = g_nuPCWindow;
        if (other) {
            SetForegroundWindow(other);
            if (IsIconic(other)) {
                ShowWindow(other, SW_RESTORE);
            }
        }
        CoUninitialize();
        return 0;
    }
    g_nuPCWindow = hwnd;
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    g_hwnd = hwnd;
    return 1;
}
