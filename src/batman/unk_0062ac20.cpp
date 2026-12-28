// from lb1 batman/cnuconsole_unk.cpp

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/pc/devicestatecache_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nu3d/pc/pcframestats.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nufile.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <d3d9.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
extern CD3DCoreGrab g_d3dCoreGrab;

extern "C" HRESULT PCDeviceCheckFormat(i32 format, i32 resource_type, u32 usage) {
    D3DCAPS9 caps;
    D3DDISPLAYMODE mode;
    ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->GetDeviceCaps(&caps);
    ((IDirect3D9 *)((i32)g_d3dCoreGrab.d3d))->GetAdapterDisplayMode(caps.AdapterOrdinal, &mode);
    return ((IDirect3D9 *)((i32)g_d3dCoreGrab.d3d))
        ->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, mode.Format, usage, (D3DRESOURCETYPE)resource_type, (D3DFORMAT)format);
}

extern "C" void NuPs2GetViewport(PC_VIEWPORT *viewport) {
    if (viewport != NULL) {
        viewport->x = g_d3dCoreGrab.viewport.x;
        viewport->y = g_d3dCoreGrab.viewport.y;
        viewport->width = g_d3dCoreGrab.viewport.width;
        viewport->height = g_d3dCoreGrab.viewport.height;
        memcpy(&viewport->min_z, &g_d3dCoreGrab.viewport.min_z, sizeof(viewport->min_z));
        memcpy(&viewport->max_z, &g_d3dCoreGrab.viewport.max_z, sizeof(viewport->max_z));
    }
}

extern "C" void PCDeviceSetCursorPositionEx(i32 x, i32 y, u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->SetCursorPosition(x, y, flags);
}

extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->SetCursorPosition(x, y, 0);
    return 0;
}

extern "C" void PCDeviceSetGammaRamp(const D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->SetGammaRamp(0, D3DSGR_CALIBRATE, ramp);
}

extern "C" void PCDeviceGetGammaRamp(D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->GetGammaRamp(0, ramp);
}

extern "C" void PCDeviceReleaseTexture(IDirect3DBaseTexture9 **texture) {
    if (*texture != NULL) {
        (*texture)->Release();
        *texture = NULL;
    }
}
