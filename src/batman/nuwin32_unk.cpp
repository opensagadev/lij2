// from lb1 batman/nuwin32_unk.cpp

#include <windows.h>
// needs windows.h first

#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"
extern i32 g_nuWin32Unk009d1354; // launched from Media Center

void RelaunchMediaCenterIfNecessary() {
    char path[MAX_PATH];
    if (GetSystemMetrics(SM_MEDIACENTER) && g_nuWin32Unk009d1354 &&
        ExpandEnvironmentStringsA("%SystemRoot%\\ehome\\ehshell.exe", path, MAX_PATH) &&
        GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
        ShellExecuteA(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);
    }
}

extern i32 g_unk0094d3b0;
extern i32 g_unk0094d3b0;
extern i32 g_unk009d1350;

extern "C" void PcRegisterSaveFolder(i32 a, i32 b, i32 c, i32 d) {
    g_unk0094d3a8 = (char *)a;
    g_unk0094d3ac = (char *)b;
    g_unk0094d3a4 = (char *)c;
    g_unk0094d3b0 = d;
    g_unk009d1350 = 1;
}

extern f32 g_pcMouseX;
extern f32 g_pcMouseY;

void Unk_00632fd0(f32 *a, f32 *b) {
    if (a) {
        *a = g_pcMouseX;
    }
    if (b) {
        *b = g_pcMouseY;
    }
}
