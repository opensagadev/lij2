// from lb1 batman/cnuconsole_unk.cpp

#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <d3d9.h>
extern "C" i32 PCDeviceLastResult;
extern CD3DCoreGrab g_d3dCoreGrab;

extern "C" void PCDeviceSetVertexShaderMatrix(u32 start, const f32 *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShaderConstantF(start, matrix, 4);
}

extern "C" void PCDeviceSetVertexShaderRows(u32 start, const f32 *rows) {
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetVertexShaderConstantF(start, rows, 1);
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetVertexShaderConstantF(start + 1, rows + 3, 1);
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetVertexShaderConstantF(start + 2, rows + 6, 1);
}
