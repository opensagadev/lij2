// from lb1 nu2api/nucore/pc/nucore_pc_includes.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>
#include <math.h>
#include <string.h>
extern "C" i32 NuPSFileClose(i32 fh);
extern HANDLE g_nuPSFileHandles[33];

i32 NuPSFileClose(i32 fh) {
    BOOL ok = CloseHandle(g_nuPSFileHandles[fh]);
    g_nuPSFileHandles[fh] = NULL;
    return ok == FALSE;
}
