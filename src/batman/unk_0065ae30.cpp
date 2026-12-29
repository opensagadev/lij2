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
// Declared here so the extern "C" functions below name the C++ objects.
extern "C" i32 PCDeviceHardwareVertexProcessingPC;
extern "C" i32 PCDeviceLastResult;
extern u8 PCDeviceStateCacheEnabled;

extern PC_DEVICE_STATE_CACHE g_unk00fda2d0;
extern i32 PCDeviceSamplerInvalidation[][2];

inline PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() {
    Invalidate();
}

extern CD3DCoreGrab g_d3dCoreGrab;
extern "C" i32 PCDeviceHardwareVertexProcessingPC;

extern "C" void PCDeviceClear(u32 count, const RECT *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->Clear(count, (const D3DRECT *)rectangles, flags, colour, depth, stencil);
}

extern "C" void PCDeviceColorFill(IDirect3DSurface9 *surface, const RECT *rect, u32 colour) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->ColorFill(surface, rect, colour);
}

extern "C" void PCDeviceCreateAdditionalSwapChain(D3DPRESENT_PARAMETERS *parameters, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateAdditionalSwapChain(parameters, swap_chain);
}

extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format, i32 multisample, u32 quality, BOOL discard, void **surface,
                                           HANDLE *shared_handle) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateDepthStencilSurface(width, height, (D3DFORMAT)format, (D3DMULTISAMPLE_TYPE)multisample, quality,
                                                           discard, (IDirect3DSurface9 **)surface, shared_handle);
}

extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, HANDLE *shared_handle) {
    if (PCDeviceHardwareVertexProcessingPC == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult =
        device->CreateIndexBuffer(size, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DIndexBuffer9 **)resource, shared_handle);
}

extern "C" void PCDeviceCreateOffscreenPlainSurface(u32 width, u32 height, i32 format, i32 pool, void **surface, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult =
        device->CreateOffscreenPlainSurface(width, height, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DSurface9 **)surface, shared);
}

extern "C" void PCDeviceCreatePixelShader(const DWORD *function, IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreatePixelShader(function, shader);
}

extern "C" void PCDeviceCreateQuery(D3DQUERYTYPE type, IDirect3DQuery9 **query) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateQuery(type, query);
}

extern "C" void PCDeviceCreateStateBlock(D3DSTATEBLOCKTYPE type, IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateStateBlock(type, block);
}

extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult =
        device->CreateTexture(width, height, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DTexture9 **)texture, NULL);
}

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource) {
    if (PCDeviceHardwareVertexProcessingPC == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVertexBuffer(size, usage, vertex_format, (D3DPOOL)pool, (IDirect3DVertexBuffer9 **)resource, NULL);
}

extern "C" void PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **decl) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVertexDeclaration(elements, decl);
}

extern "C" void PCDeviceCreateVertexShader(const DWORD *function, IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVertexShader(function, shader);
}

extern "C" void PCDeviceCreateVolumeTexture(u32 width, u32 height, u32 depth, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVolumeTexture(width, height, depth, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool,
                                                     (IDirect3DVolumeTexture9 **)texture, NULL);
}

// from lij1 legogame/cnuconsole_unk.cpp
#include <xmmintrin.h>
extern void *g_unk0103eb94;

extern "C" void PCDeviceDrawIndexedPrimitiveUPPc(i32 type, u32 minimum_vertex, u32 vertex_count, u32 primitive_count, const void *indices,
                                                 i32 index_format, const void *vertices, u32 stride) {
    extern i32 lij1_var_009cc488;
    extern void *g_unk00fda2d4;
    extern void *g_unk00fda2e4;
    extern i32 PCDeviceLastResult;
    ++lij1_var_009cc488;
    g_unk00fda2e4 = NULL;
    g_unk00fda2d4 = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk0103eb94;
    PCDeviceLastResult = device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)type, minimum_vertex, vertex_count, primitive_count, indices,
                                                        (D3DFORMAT)index_format, vertices, stride);
}

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride) {
    extern i32 lij1_var_009cc484;
    extern void *g_unk00fda2d4;
    extern void *g_unk00fda2e4;
    extern i32 PCDeviceLastResult;
    ++lij1_var_009cc484;
    g_unk00fda2e4 = NULL;
    g_unk00fda2d4 = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk0103eb94;
    PCDeviceLastResult = device->DrawPrimitiveUP((D3DPRIMITIVETYPE)type, count, vertices, stride);
}

extern "C" i32 PCDeviceLastResult;
extern void *g_unk00fda2d4;

extern "C" void PCDeviceEndStateBlock(IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->EndStateBlock(block);
}

extern "C" void PCDeviceEvictManagedResources() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->EvictManagedResources();
}

extern "C" i32 PCDeviceGetAvailableTextureMem() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetAvailableTextureMem();
    return 0;
}

extern "C" void PCDeviceGetClipPlane(u32 index, f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetClipPlane(index, plane);
}

extern "C" void PCDeviceGetClipStatus(D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetClipStatus(status);
}

extern "C" void PCDeviceGetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *parameters) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetCreationParameters(parameters);
}

extern "C" void PCDeviceGetCurrentTexturePalette(u32 *palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetCurrentTexturePalette((UINT *)palette);
}

extern "C" void PCDeviceGetDepthStencilSurface(IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetDepthStencilSurface(surface);
}

extern "C" void PCDeviceGetDisplayMode(u32 swap_chain, D3DDISPLAYMODE *mode) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetDisplayMode(swap_chain, mode);
}

extern "C" void PCDeviceGetFrontBufferData(u32 swap_chain, IDirect3DSurface9 *surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetFrontBufferData(swap_chain, surface);
}

extern "C" void PCDeviceGetFVFPc(u32 *fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetFVF((DWORD *)fvf);
}

extern "C" void PCDeviceGetIndices(IDirect3DIndexBuffer9 **indices) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetIndices(indices);
}

extern "C" void PCDeviceGetLight(u32 index, D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetLight(index, light);
}

extern "C" void PCDeviceGetLightEnable(u32 index, BOOL *enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetLightEnable(index, enable);
}

extern "C" void PCDeviceGetMaterial(D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetMaterial(material);
}

extern "C" i32 PCDeviceGetNumberOfSwapChains() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetNumberOfSwapChains();
    return 0;
}

extern "C" void PCDeviceGetPaletteEntries(u32 palette, PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetPaletteEntries(palette, entries);
}

extern "C" void PCDeviceGetPixelShader(IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetPixelShader(shader);
}

extern "C" void PCDeviceGetPixelShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetPixelShaderConstantB(start, data, count);
}

extern "C" void PCDeviceGetPixelShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetPixelShaderConstantF(start, data, count);
}

extern "C" void PCDeviceGetPixelShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetPixelShaderConstantI(start, (int *)data, count);
}

extern "C" void PCDeviceGetRasterStatus(u32 swap_chain, D3DRASTER_STATUS *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetRasterStatus(swap_chain, status);
}

extern "C" void PCDeviceGetRenderState(u32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetRenderState((D3DRENDERSTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetRenderTarget(u32 index, IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetRenderTarget(index, surface);
}

extern "C" void PCDeviceGetRenderTargetData(IDirect3DSurface9 *target, IDirect3DSurface9 *dest) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetRenderTargetData(target, dest);
}

extern "C" void PCDeviceGetSamplerState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetScissorRect(RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetScissorRect(rect);
}

extern "C" i32 PCDeviceGetSoftwareVertexProcessing() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetSoftwareVertexProcessing();
    return 0;
}

extern "C" void PCDeviceGetStreamSource(u32 stream, void **buffer, u32 *offset, u32 *stride) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetStreamSource(stream, (IDirect3DVertexBuffer9 **)buffer, offset, stride);
}

extern "C" void PCDeviceGetStreamSourceFreq(u32 stream, u32 *setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetStreamSourceFreq(stream, (UINT *)setting);
}

extern "C" void PCDeviceGetSwapChain(u32 index, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetSwapChain(index, swap_chain);
}

extern "C" void PCDeviceGetTexture(u32 stage, IDirect3DBaseTexture9 **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetTexture(stage, texture);
}

extern "C" void PCDeviceGetTextureStageState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetTransform(state, matrix);
}

extern "C" void PCDeviceGetVertexDeclaration(IDirect3DVertexDeclaration9 **declaration) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetVertexDeclaration(declaration);
}

extern "C" void PCDeviceGetVertexShader(IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetVertexShader(shader);
}

extern "C" void PCDeviceGetVertexShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetVertexShaderConstantB(start, data, count);
}

extern "C" void PCDeviceGetVertexShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetVertexShaderConstantF(start, data, count);
}

extern "C" void PCDeviceGetVertexShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->GetVertexShaderConstantI(start, (int *)data, count);
}

extern "C" void PCDeviceLightEnable(u32 index, i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->LightEnable(index, enable);
}

extern "C" void PCDeviceMultiplyTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->MultiplyTransform(state, matrix);
}

extern "C" void PCDeviceProcessVertices(u32 source_start, u32 destination_index, u32 vertex_count, void *destination, void *declaration,
                                        u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->ProcessVertices(source_start, destination_index, vertex_count, (IDirect3DVertexBuffer9 *)destination,
                                                 (IDirect3DVertexDeclaration9 *)declaration, flags);
}

extern "C" void PCDeviceSetClipPlane(u32 index, const f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetClipPlane(index, plane);
}

extern "C" void PCDeviceSetClipStatus(const D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetClipStatus(status);
}

extern "C" void PCDeviceSetCurrentTexturePalette(u32 palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetCurrentTexturePalette(palette);
}

extern "C" void PCDeviceSetCursorProperties(u32 x_hot_spot, u32 y_hot_spot, IDirect3DSurface9 *bitmap) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetCursorProperties(x_hot_spot, y_hot_spot, bitmap);
}

extern "C" void PCDeviceSetDialogBoxMode(i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetDialogBoxMode(enable);
}

extern "C" void PCDeviceSetLight(u32 index, const D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetLight(index, light);
}

extern "C" void PCDeviceSetMaterial(const D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetMaterial(material);
}

extern "C" void PCDeviceSetNPatchMode(f32 segments) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetNPatchMode(segments);
}

extern "C" void PCDeviceSetPaletteEntries(u32 palette, const PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPaletteEntries(palette, entries);
}

extern "C" void PCDeviceSetPixelShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPixelShaderConstantB(start, data, count);
}

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPixelShaderConstantF(reg, data, count);
}

extern "C" void PCDeviceSetPixelShaderConstantIPc(u32 start, const i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPixelShaderConstantI(start, (const int *)data, count);
}

// identifier
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value) {
    PCDeviceSamplerInvalidation[stage][0] = -1;
    PCDeviceSamplerInvalidation[stage][1] = -1;
    if (PCDeviceStateCacheEnabled != 0 && stage < 8 && state < 14 && state != 4) {
        if ((u32)g_unk00fda2d0.sampler_states[stage][state] == value) {
            return;
        }
        g_unk00fda2d0.sampler_states[stage][state] = (i32)value;
    }
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, value);
}

extern "C" void PCDeviceSetScissorRect(const RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetScissorRect(rect);
}

extern "C" void PCDeviceSetSoftwareVertexProcessing(BOOL software) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetSoftwareVertexProcessing(software);
}

extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetStreamSourceFreq(stream, setting);
}

extern "C" void PCDeviceSetTexture(u32 stage, void *texture) {
    if (PCDeviceStateCacheEnabled != 0 && stage < 5) {
        if (g_unk00fda2d0.textures[stage] == texture) {
            return;
        }
        g_unk00fda2d0.textures[stage] = texture;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetTexture(stage, (IDirect3DBaseTexture9 *)texture);
}

extern "C" void PCDeviceSetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetTextureStageState(stage, type, value);
}

extern "C" void PCDeviceSetTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetTransform(state, matrix);
}

extern "C" void PCDeviceSetVertexShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShaderConstantB(start, data, count);
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShaderConstantF(reg, data, count);
}

extern "C" void PCDeviceSetVertexShaderConstantI(u32 reg, const i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShaderConstantI(reg, data, count);
}

extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const RECT *dst_rect,
                                    D3DTEXTUREFILTERTYPE filter) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->StretchRect(src, src_rect, dst, dst_rect, filter);
}

extern "C" void PCDeviceUpdateSurface(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const POINT *dst_point) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->UpdateSurface(src, src_rect, dst, dst_point);
}

extern "C" void PCDeviceUpdateTexture(IDirect3DBaseTexture9 *src, IDirect3DBaseTexture9 *dst) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->UpdateTexture(src, dst);
}

extern "C" void PCDeviceValidateDevice(DWORD *passes) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->ValidateDevice(passes);
}

class CD3DCore {
  public:
    void FUN_0052af60();
    i32 FUN_0052afb0();
    void SetViewport(const D3DVIEWPORT9 *vp);
};

extern "C" void PCDeviceCreateCubeTexture(u32 edge_length, u32 levels, u32 usage, i32 format, i32 pool, void **texture, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult =
        device->CreateCubeTexture(edge_length, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DCubeTexture9 **)texture, NULL);
}

extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex, u32 vertex_count, u32 start_index,
                                             u32 primitive_count) {
    IDirect3DDevice9 *device;
    device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult =
        device->DrawIndexedPrimitive((D3DPRIMITIVETYPE)type, base_vertex, minimum_vertex, vertex_count, start_index, primitive_count);
}

extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->DrawPrimitive(type, start, count);
}

extern CD3DCore g_unk0103eb90;

extern "C" void NuVpSubmit(const void *viewport) {
    if (viewport != NULL) {
        g_unk0103eb90.SetViewport((const D3DVIEWPORT9 *)viewport);
    }
}

extern "C" void PCDeviceSetFVFPc(DWORD fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    g_unk00fda2d0.vertex_declaration = NULL;
    PCDeviceLastResult = device->SetFVF(fvf);
}

extern "C" void PCDeviceSetIndices(IDirect3DIndexBuffer9 *indices) {
    if (PCDeviceStateCacheEnabled) {
        if (g_unk00fda2d0.index_buffer == indices) {
            return;
        }
        g_unk00fda2d0.index_buffer = indices;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetIndices(indices);
}

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl) {
    if (PCDeviceStateCacheEnabled) {
        if (g_unk00fda2d0.vertex_declaration == decl) {
            return;
        }
        g_unk00fda2d0.vertex_declaration = decl;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexDeclaration(decl);
}
