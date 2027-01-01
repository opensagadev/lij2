// from lb1 batman/unk_0067aeb0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
extern char g_savePath1[256];
extern char g_savePath4[256];
extern void PcCreateUserFolder(char *path);

// from lij1 legogame/unk_00652470.cpp
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
extern void PcCreateUserFolder(char *path);
extern char g_savePath1[];

char *FUN_00657570(void) {
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    return g_savePath1;
}

char *FUN_00657720(void) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "Saved Games");
    i = 0;
    do {
        g_savePath4[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    strcat(g_savePath4, "\\");
    strcat(g_savePath4, "code.bin");
    return g_savePath4;
}
