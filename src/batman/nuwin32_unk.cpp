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

// from lij1 legogame/unk_0051f580.cpp
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
extern "C" void NudxFw_D3DBeginCriticalSection(void);
extern "C" void NudxFw_D3DEndCriticalSection(void);
extern struct PC_MSG g_pcWindowMessage;

i32 NuProcessSystemEvents(void) {
    NudxFw_D3DBeginCriticalSection();
    while (PeekMessageA(&(*(MSG *)&g_pcWindowMessage), NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&(*(MSG *)&g_pcWindowMessage));
        DispatchMessageA(&(*(MSG *)&g_pcWindowMessage));
        if ((*(MSG *)&g_pcWindowMessage).message == WM_QUIT) {
            NudxFw_D3DEndCriticalSection();
            return 0;
        }
    }
    NudxFw_D3DEndCriticalSection();
    return 1;
}

// from lij1 nu2api/platform_files.cpp
extern i32 g_unk0094d3b0;
extern char PcUserFolder[260];

extern "C" char *PcGetUserFolder(const char *unused_company, const char *unused_product) {
    i32 folder = CSIDL_APPDATA;
    if (g_unk0094d3b0) {
        folder = CSIDL_PERSONAL;
    }
    HRESULT result = SHGetFolderPathA(NULL, folder, NULL, 0, PcUserFolder);
    if (FAILED(result)) {
        return NULL;
    }
    return PcUserFolder;
}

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
