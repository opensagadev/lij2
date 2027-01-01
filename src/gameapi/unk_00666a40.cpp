// from lij1 legogame/cnuconsole_unk.cpp

#include "../nu2api/nucore/common.h"
#include <d3d9.h>
#include <signal.h>
#include <stdarg.h>
typedef struct IDirect3DDevice9 IDirect3DDevice9;
extern void *g_unk0103eb94;
extern "C" i32 PCDeviceLastResult;
extern struct PC_DEVICE_STATE_CACHE g_unk00fda2d0;
extern u8 PCDeviceStateCacheEnabled;

extern "C" void FUN_00666a40(IDirect3DIndexBuffer9 *indices) {
    if (PCDeviceStateCacheEnabled) {
        if ((*(void **)&g_unk00fda2d0) == indices) {
            return;
        }
        (*(void **)&g_unk00fda2d0) = indices;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk0103eb94;
    PCDeviceLastResult = device->SetIndices(indices);
}
