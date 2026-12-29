// from lij1 legogame/unk_0051e520.cpp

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
extern "C" void *NuDatSet(void *value);
extern i32 StartupDatCount;
extern void *g_unk00f8bd78[];
extern void *NuDatOpen(const char *filepath, void *buf, i32 *unused);
extern "C" void NuSound3SetDat(int value);

void NuWin32InitDATFiles(const char **names, i32 count, void *arena) {
    i32 index;

    StartupDatCount = count;
    if (names != NULL && count > 0) {
        for (index = 0; index < StartupDatCount; index++) {
            g_unk00f8bd78[index] = NuDatOpen(names[index], arena, NULL);
        }
        NuDatSet(g_unk00f8bd78[0]);
        NuSound3SetDat((int)g_unk00f8bd78[0]);
    }
}
