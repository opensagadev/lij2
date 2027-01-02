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

// from saga-pc nu2api/nuwin32/d3dCalls.cpp
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <excpt.h>
struct PC_EFFECT_SURFACE;
struct PC_LOCKED_RECT;
struct PC_TEXTURE_LEVEL_DESC;
struct PC_VERTEX_ELEMENT;
struct numtx_sTcs;

typedef struct nuvec_sTcs { // size 0xc
    f32 x;                  // 0x0
    f32 y;                  // 0x4
    f32 z;                  // 0x8
} NUVECTcs;

typedef struct NUVEC4 {
    u8 pad00[0x10];
} NUVEC4;

typedef struct numtx_sTcs { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVECTcs translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXTcs;

struct PC_TEXTURE_RESOURCE;

typedef struct GRAPHICS_CAPS {
    // size 0x130
    i32 device_type;
    u8 pad04[0x12c];
} GRAPHICS_CAPS;

#pragma pack(push, 4)

typedef struct GRAPHICS_ADAPTER_IDENTIFIER {
    u8 pad00[0x428];
    u32 vendor;    // 0x428
    u32 device_id; // 0x42c
    u8 pad430[0x1c];
} GRAPHICS_ADAPTER_IDENTIFIER;

#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define PC_ASPECT_4_3 0
#define PC_ASPECT_16_9 1
#define PC_ASPECT_16_10 2
#define PC_ASPECT_AUTO 3

typedef struct PC_WINDOW_OPTIONS { // size 0x460
    i32 context;                   // 0x000
    char file_name[1024];          // 0x004
    i32 device_width;              // 0x404
    i32 device_height;             // 0x408
    i32 client_width;              // 0x40c
    i32 client_height;             // 0x410
    i32 window_x;                  // 0x414
    i32 window_y;                  // 0x418
    i32 refresh_rate;              // 0x41c
    i32 multisample;               // 0x420
    i32 aspect_mode;               // 0x424
    i32 sfxvolume;                 // 0x428
    i32 musicvolume;               // 0x42c
    i32 mastervolume;              // 0x430
    u8 musicenabled;               // 0x434
    u8 unknown_435[3];             // 0x435
    i32 mousesensitivity;          // 0x438
    u8 inverty;                    // 0x43c
    u8 vibration;                  // 0x43d
    u8 unknown_43e[2];             // 0x43e
    i32 bloommethod;               // 0x440
    i32 desiredbloommethod;        // 0x444
    u8 bloomenabled;               // 0x448
    u8 unknown_449[3];             // 0x449
    i32 shadowmethod;              // 0x44c
    i32 desiredshadowmethod;       // 0x450
    u8 shadowsenabled;             // 0x454
    u8 speedblursupported;         // 0x455
    u8 speedblurenabled;           // 0x456
    u8 usehires;                   // 0x457
    u8 usehirespending;            // 0x458
    u8 option459;                  // 0x459
    u8 unknown_45a[2];             // 0x45a
    i32 forceshadermodel;          // 0x45c
    PC_WINDOW_OPTIONS();
    void SetWidth(i32 value);
    void SetHeight(i32 value);
    void SetDeviceWidth(i32 value);
    void SetDeviceHeight(i32 value);
    void SetRefresh(i32 value);
    void SetMultisample(i32 value);
    void SetSfxVolume(i32 value);
    void SetMusicVolume(i32 value);
    void SetMasterVolume(i32 value);

    i32 GetSfxVolume() {
        return sfxvolume;
    }

    i32 GetMusicVolume() {
        return musicvolume;
    }

    i32 GetMasterVolume() {
        return mastervolume;
    }

    i32 GetAspectMode() {
        return aspect_mode;
    }

    void SetMusicEnabled(u8 value);
    void SetBloomMethod(i32 value);
    void SetShadowMethod(i32 value);

    i32 GetShadowMethod() {
        return shadowmethod;
    }

    i32 GetForceShaderModel() {
        return forceshadermodel;
    }

    void SetSpeedBlurSupported(u8 value);
    void Save();
    void Defaults();
    void Validate();
    void InitializePath();
    void Load();
    void SetDesiredBloomMethod(i32 value);
    void SetDesiredShadowMethod(i32 value);
    void SetSpeedBlurEnabled(u8 value);
    void SetUseHires(u8 value);
    void SetOption459(u8 value);
    void SetWindowX(i32 value);
    void SetWindowY(i32 value);
    i32 GetDeviceWidth();
    i32 GetDeviceHeight();
    i32 GetRefresh();
    i32 GetMultisample();
    i32 GetBloomMethod();
    i32 GetDesiredBloomMethod();
    i32 GetDesiredShadowMethod();
    u8 GetSpeedBlurSupported();
    i32 GetClientWidth();
    i32 GetClientHeight();
    i32 GetWindowX();
    i32 GetWindowY();
    void SetMouseSensitivity(i32 value);
    void SetInvertY(u8 value);
    void SetVibration(u8 value);
    void SetForceShaderModel(i32 value);

    void SetAspectMode(i32);
    void SetShadowsEnabled(u8);
    void SetBloomEnabled(u8);
    void SetUseHiresPending(u8);
    u8 IsBloomEnabled();
    u8 AreShadowsEnabled();
    u8 IsSpeedBlurEnabled();
    u8 IsHiresEnabled();
    u8 IsHiresPending();
    u8 fun_00509080();
} PC_WINDOW_OPTIONS;

struct PC_BUFFER_RESOURCE;
struct GRAPHICS_FACTORY;
struct GRAPHICS_RENDER_TEXTURE;
struct PC_D3D9_DEVICE;
typedef struct PC_TEXTURE_RESOURCE PC_TEXTURE_RESOURCE;

typedef struct PC_VIEWPORTTcs {
    u8 pad00[0x8];
    u32 width;  // 0x8
    u32 height; // 0xc
    u8 pad10[0x8];
} PC_VIEWPORTTcs;

struct PC_TEXTURE_RESOURCE {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                 // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE GetDevice(struct PC_D3D9_DEVICE **) = 0;                  // 0x0c
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(const GUID *, const void *, u32, u32) = 0; // 0x10
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(const GUID *, void *, u32 *) = 0;          // 0x14
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(const GUID *) = 0;                        // 0x18
    virtual u32 STDMETHODCALLTYPE SetPriority(u32) = 0;                                         // 0x1c
    virtual u32 STDMETHODCALLTYPE GetPriority() = 0;                                            // 0x20
    virtual void STDMETHODCALLTYPE PreLoad() = 0;                                               // 0x24
    virtual i32 STDMETHODCALLTYPE GetType() = 0;                                                // 0x28
    virtual u32 STDMETHODCALLTYPE SetLOD(u32) = 0;                                              // 0x2c
    virtual u32 STDMETHODCALLTYPE GetLOD() = 0;                                                 // 0x30
    virtual u32 STDMETHODCALLTYPE GetLevelCount() = 0;                                          // 0x34
    virtual HRESULT STDMETHODCALLTYPE SetAutoGenFilterType(i32) = 0;                            // 0x38
    virtual i32 STDMETHODCALLTYPE GetAutoGenFilterType() = 0;                                   // 0x3c
    virtual void STDMETHODCALLTYPE GenerateMipSubLevels() = 0;                                  // 0x40
    virtual HRESULT STDMETHODCALLTYPE GetLevelDesc(u32, PC_TEXTURE_LEVEL_DESC *) = 0;           // 0x44
    virtual HRESULT STDMETHODCALLTYPE GetSurfaceLevel(u32, PC_TEXTURE_RESOURCE **) = 0;         // 0x48
    virtual HRESULT STDMETHODCALLTYPE LockRect(u32, PC_LOCKED_RECT *, const void *, u32) = 0;   // 0x4c
    virtual HRESULT STDMETHODCALLTYPE UnlockRect(u32) = 0;                                      // 0x50
};

typedef struct GRAPHICS_DISPLAY_MODE {
    // size 0x10
    u32 width;
    u32 height;       // 0x4
    u32 refresh_rate; // 0x8
    u8 pad0c[0x4];
} GRAPHICS_DISPLAY_MODE;

typedef struct GRAPHICS_PRESENT_PARAMETERS {
    // size 0x38
    u32 width;
    u32 height; // 0x4
    u8 pad08[0x4];
    u32 count; // 0xc
    u8 pad10[0x10];
    BOOL windowed; // 0x20
    u8 pad24[0xc];
    u32 refresh_rate; // 0x30
    u8 pad34[0x4];
} GRAPHICS_PRESENT_PARAMETERS;

extern "C" PC_WINDOW_OPTIONS PcWindowOptions;
typedef void *PC_DEVICE_TEXTURE_CACHE[5];

typedef struct PC_DEVICE_STATE_CACHETcs {
    u8 pad00[0x8];
    struct PC_BUFFER_RESOURCE *vertex_buffer; // 0x8
    u32 stream_stride;                        // 0xc
    u32 stream_number;                        // 0x10
    u32 stream_offset;                        // 0x14
    PC_DEVICE_TEXTURE_CACHE textures;         // 0x18
    PC_DEVICE_STATE_CACHETcs();
    u8 pad2c[0x1f4];
} PC_DEVICE_STATE_CACHETcs;

extern "C" PC_DEVICE_STATE_CACHETcs PCDeviceStateCache;

typedef struct PC_DEVICE_BACKEND {          // size 0x700
    struct GRAPHICS_FACTORY *factory;       // 0x000
    struct PC_D3D9_DEVICE *device;          // 0x004
    GRAPHICS_CAPS caps;                     // 0x008
    GRAPHICS_PRESENT_PARAMETERS parameters; // 0x138
    PC_VIEWPORTTcs requested_viewport;      // 0x170
    PC_VIEWPORTTcs full_viewport;           // 0x188
    u32 adapter;                            // 0x1a0
    GRAPHICS_ADAPTER_IDENTIFIER identifier; // 0x1a4
    i32 device_type;                        // 0x5f0
    u32 creation_flags;                     // 0x5f4
    u8 force_software;                      // 0x5f8
    u8 force_reference;                     // 0x5f9
    u8 multithreaded;                       // 0x5fa
    u8 unknown_5fb;                         // 0x5fb
    HRESULT present_result;                 // 0x5fc
    u32 enabled_option_0;                   // 0x600
    u32 enabled_option_1;                   // 0x604
    GRAPHICS_DISPLAY_MODE desktop_mode;     // 0x608
    u32 mode_count;                         // 0x618
    GRAPHICS_DISPLAY_MODE *modes;           // 0x61c
    u32 active_mode;                        // 0x620
    u32 aspect_mode;                        // 0x624
    f32 aspect;                             // 0x628
    u32 active_aspect_mode;                 // 0x62c
    f32 active_aspect;                      // 0x630
    u8 active_feature;                      // 0x634
    u8 unknown_635[3];                      // 0x635
    i32 multisample_index;                  // 0x638
    u8 multisample_tested;                  // 0x63c
    u8 unknown_63d[3];                      // 0x63d
    i32 quality[5];                         // 0x640

    union { // size 0x4
        u32 shader_flags;
        u8 shader_caps;
    }; // 0x654

    u32 render_target_flags;                           // 0x658
    u8 requested_windowed;                             // 0x65c
    u8 unknown_65d[3];                                 // 0x65d
    u32 requested_mode;                                // 0x660
    u8 requested_feature;                              // 0x664
    u8 unknown_665[3];                                 // 0x665
    i32 requested_multisample;                         // 0x668
    u16 requested_target_count;                        // 0x66c
    u8 saved_windowed;                                 // 0x66e
    u8 unknown_66f;                                    // 0x66f
    u32 saved_mode;                                    // 0x670
    u8 saved_feature;                                  // 0x674
    u8 unknown_675[3];                                 // 0x675
    i32 saved_multisample;                             // 0x678
    u16 saved_target_count;                            // 0x67c
    u16 unknown_67e;                                   // 0x67e
    i32 saved_aspect;                                  // 0x680
    PC_TEXTURE_RESOURCE *screen_uv_declaration;        // 0x684
    struct PC_BUFFER_RESOURCE *triangle_buffer;        // 0x688
    PC_TEXTURE_RESOURCE *position_uv_declaration;      // 0x68c
    struct PC_BUFFER_RESOURCE *quad_buffer;            // 0x690
    struct PC_BUFFER_RESOURCE *grid_vertex_buffer;     // 0x694
    struct PC_BUFFER_RESOURCE *grid_index_buffer;      // 0x698
    u32 grid_rows;                                     // 0x69c
    i32 grid_columns;                                  // 0x6a0
    i32 grid_vertex_count;                             // 0x6a4
    i32 grid_triangle_count;                           // 0x6a8
    PC_TEXTURE_RESOURCE *screen_colour_uv_declaration; // 0x6ac
    PC_TEXTURE_RESOURCE *back_buffer;                  // 0x6b0
    struct GRAPHICS_RENDER_TEXTURE *textures[4];       // 0x6b4
    PC_TEXTURE_RESOURCE *target_surfaces[4];           // 0x6c4
    i32 target_kinds[4];                               // 0x6d4
    u16 target_count;                                  // 0x6e4
    u16 unknown_6e6;                                   // 0x6e6
    PC_TEXTURE_RESOURCE *current_surface;              // 0x6e8
    PC_TEXTURE_RESOURCE *depth_surface;                // 0x6ec
    PC_TEXTURE_RESOURCE *target_cache[4];              // 0x6f0

    PC_DEVICE_BACKEND();
    ~PC_DEVICE_BACKEND();

    struct PC_D3D9_DEVICE *GetDevice() {
        return device;
    }

    struct GRAPHICS_FACTORY *GetFactory() {
        return factory;
    }

    GRAPHICS_ADAPTER_IDENTIFIER *GetIdentifier() {
        return &identifier;
    }

    u32 GetVendorId() {
        return GetIdentifier()->vendor;
    }

    u32 GetDeviceId() {
        return GetIdentifier()->device_id;
    }

    void SetForceSoftware(u8 value) {
        force_software = value;
    }

    i32 ShaderVariant16();
    i32 ShaderVariant1();
    void Shutdown();
    void DrawScreenTriangle(u8 without_pixel_shader);
    void DrawPostEffectQuad();
    void DrawPostEffectIndexed();
    void PostEffectBarrier();
    HRESULT EndScene();
    HRESULT CopySurfaceTarget(PC_EFFECT_SURFACE *target, i32 filter, i32 unused);
    void SetColorWriteMask(u8 colour_enabled, u8 alpha_enabled, i32 target);
    void ReleaseDefaultPoolResources();
    void ApplyViewport(const PC_VIEWPORTTcs *viewport);
    void InitializeFactory();
    i32 FindAspect(u32 width, u32 height);
    u32 FindMode(u32 width, u32 height, u32 refresh);
    u32 GetMultisampleType();

    /* The aspect mode in use: the option, or the device's own choice when the option is automatic. */
    i32 GetAspectMode() {
        if (PcWindowOptions.aspect_mode == PC_ASPECT_AUTO) {
            return active_aspect_mode;
        }
        return PcWindowOptions.aspect_mode;
    }

    /* The width-to-height ratio of the aspect mode the options ask for. */
    f32 GetActiveAspect() {
        switch (PcWindowOptions.GetAspectMode()) {
            case PC_ASPECT_16_9:
                return 1.7777778f;
            case PC_ASPECT_16_10:
                return 1.6f;
            case PC_ASPECT_AUTO:
                return active_aspect;
            case PC_ASPECT_4_3:
                return 1.3333334f;
            default:
                return 1.3333334f;
        }
    }

    void CreateOrResetDevice(i32 reposition_window);
    void InitializeAdapter();
    void Present(const RECT *, const RECT *, HWND, const RGNDATA *);
    void BeginScene();
    void BuildDefaultPoolResources();
    void ConfigureTargetKinds();
    void ResetTargets();
    void SetRenderTarget(i32 index, PC_TEXTURE_RESOURCE *surface);
    u32 CaptureScreenshot(u32 width, u32 height, void **data);
    void ResetViewport();
    void ConfigureCurrentTargets();
    void BeginDefaultTargets();
    void RequestMode(u32 mode);
    void NextResolution();
    void PreviousResolution();
    void NextRefresh();
    void PreviousRefresh();
    void ResetRequestedMode();
    PC_VIEWPORTTcs *GetRequestedViewport();
    void SetSurfaceRenderTarget(PC_EFFECT_SURFACE *, u32);
    void SetDepthStencilSurface(PC_EFFECT_SURFACE *);
    void ClearDepthStencilSurface();
    void RestoreDefaultPoolResources();
    void CopyBackBuffer(struct GRAPHICS_RENDER_TEXTURE *);
    void CopyCurrentSurface(struct GRAPHICS_RENDER_TEXTURE *);

    GRAPHICS_DISPLAY_MODE *GetDisplayMode(i32 index);
    i32 GetMultisampleIndex();
    bool SupportsMultisample(i32);
    bool HasRequestedModeChanged();
    void RestoreSavedMode();

    u8 SupportsAnyMultisample();
    u32 GetRequestedMode();
    i32 GetRequestedMultisample();
    void SetRequestedMultisample(i32 multisample);
    void ApplyAspectMode(i32 mode);
    GRAPHICS_RENDER_TEXTURE *GetTargetTexture(u16 index);
    i32 GetMultisampleQuality();
    GRAPHICS_CAPS *GetCaps();
    GRAPHICS_PRESENT_PARAMETERS *GetPresentParameters();
    u16 GetTargetCount();
    i32 RequiresPow2Textures();
    void SetScreenColourUvDeclaration();
    u16 GetSimultaneousRenderTargets();
    void RestoreDepthStencil();
    HRESULT CopyBackBufferTo(PC_EFFECT_SURFACE *target, i32 filter);
    void SwapTargets();
    void SaveSettings();
    void RequestDisplayMode(u32 width, u32 height, u32 refresh);
    i32 IsMultisampled();
    u32 GetEnabledOption0();
    u32 GetEnabledOption1();
    i32 IsDeviceLost();
    void SetRequestedFeature(u8 feature);
    void SetRequestedTargetCount(u16 count);
    i32 GetDeviceType();
    i32 IsWindowed();
    GRAPHICS_DISPLAY_MODE *GetDesktopMode();
    u32 GetShaderFlags();
    u32 GetRenderTargetFlags();
    void SetRequestedWindowed(u8 windowed);
} PC_DEVICE_BACKEND;

extern "C" PC_DEVICE_BACKEND PCDeviceBackend;
typedef struct GRAPHICS_RENDER_TEXTURE GRAPHICS_RENDER_TEXTURE;

struct GRAPHICS_RENDER_TEXTURE {
    u8 pad00[0x4];
    u16 width;  // 0x4
    u16 height; // 0x6
    u8 pad08[0x20];
    PC_TEXTURE_RESOURCE *surface; // 0x28
    u8 pad2c[0x4];
};

typedef struct PC_BUFFER_RESOURCE PC_BUFFER_RESOURCE;

struct PC_BUFFER_RESOURCE {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                 // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE GetDevice(struct PC_D3D9_DEVICE **) = 0;                  // 0x0c
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(const GUID *, const void *, u32, u32) = 0; // 0x10
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(const GUID *, void *, u32 *) = 0;          // 0x14
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(const GUID *) = 0;                        // 0x18
    virtual u32 STDMETHODCALLTYPE SetPriority(u32) = 0;                                         // 0x1c
    virtual u32 STDMETHODCALLTYPE GetPriority() = 0;                                            // 0x20
    virtual void STDMETHODCALLTYPE PreLoad() = 0;                                               // 0x24
    virtual i32 STDMETHODCALLTYPE GetType() = 0;                                                // 0x28
    virtual HRESULT STDMETHODCALLTYPE Lock(u32, u32, void **, u32) = 0;                         // 0x2c
    virtual HRESULT STDMETHODCALLTYPE Unlock() = 0;                                             // 0x30
    virtual HRESULT STDMETHODCALLTYPE GetDesc(void *) = 0;                                      // 0x34
};

extern "C" void PCDeviceSetStreamSource(u32, PC_BUFFER_RESOURCE *, u32, u32);
struct NUVEC4;
struct GRAPHICS_ADAPTER_IDENTIFIER;
struct GRAPHICS_CAPS;
struct GRAPHICS_DISPLAY_MODE;
struct GRAPHICS_PRESENT_PARAMETERS;
struct PC_VIEWPORTTcs;
typedef struct PC_D3D9_DEVICE PC_D3D9_DEVICE;

struct PC_D3D9_DEVICE {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                                                 // 0x000
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                                                               // 0x004
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                                                              // 0x008
    virtual HRESULT STDMETHODCALLTYPE TestCooperativeLevel() = 0;                                                               // 0x00c
    virtual u32 STDMETHODCALLTYPE GetAvailableTextureMem() = 0;                                                                 // 0x010
    virtual HRESULT STDMETHODCALLTYPE EvictManagedResources() = 0;                                                              // 0x014
    virtual HRESULT STDMETHODCALLTYPE GetDirect3D(struct GRAPHICS_FACTORY **) = 0;                                              // 0x018
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(struct GRAPHICS_CAPS *) = 0;                                                // 0x01c
    virtual HRESULT STDMETHODCALLTYPE GetDisplayMode(u32, void *) = 0;                                                          // 0x020
    virtual HRESULT STDMETHODCALLTYPE GetCreationParameters(void *) = 0;                                                        // 0x024
    virtual HRESULT STDMETHODCALLTYPE SetCursorProperties(u32, u32, struct PC_TEXTURE_RESOURCE *) = 0;                          // 0x028
    virtual void STDMETHODCALLTYPE SetCursorPosition(i32, i32, DWORD) = 0;                                                      // 0x02c
    virtual HRESULT STDMETHODCALLTYPE ShowCursor(BOOL) = 0;                                                                     // 0x030
    virtual HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(void *, void **) = 0;                                           // 0x034
    virtual HRESULT STDMETHODCALLTYPE GetSwapChain(u32, void **) = 0;                                                           // 0x038
    virtual u32 STDMETHODCALLTYPE GetNumberOfSwapChains() = 0;                                                                  // 0x03c
    virtual HRESULT STDMETHODCALLTYPE Reset(struct GRAPHICS_PRESENT_PARAMETERS *) = 0;                                          // 0x040
    virtual HRESULT STDMETHODCALLTYPE Present(const RECT *, const RECT *, HWND, const RGNDATA *) = 0;                           // 0x044
    virtual HRESULT STDMETHODCALLTYPE GetBackBuffer(u32, u32, i32, struct PC_TEXTURE_RESOURCE **) = 0;                          // 0x048
    virtual HRESULT STDMETHODCALLTYPE GetRasterStatus(u32, void *) = 0;                                                         // 0x04c
    virtual HRESULT STDMETHODCALLTYPE SetDialogBoxMode(BOOL) = 0;                                                               // 0x050
    virtual void STDMETHODCALLTYPE SetGammaRamp(u32, u32, const void *) = 0;                                                    // 0x054
    virtual void STDMETHODCALLTYPE GetGammaRamp(u32, void *) = 0;                                                               // 0x058
    virtual HRESULT STDMETHODCALLTYPE CreateTexture(u32, u32, u32, u32, u32, u32, struct PC_TEXTURE_RESOURCE **, HANDLE *) = 0; // 0x05c
    virtual HRESULT STDMETHODCALLTYPE CreateVolumeTexture(u32, u32, u32, u32, u32, i32, i32, struct PC_TEXTURE_RESOURCE **,
                                                          HANDLE *) = 0;                                                       // 0x060
    virtual HRESULT STDMETHODCALLTYPE CreateCubeTexture(u32, u32, u32, i32, i32, struct PC_TEXTURE_RESOURCE **, HANDLE *) = 0; // 0x064
    virtual HRESULT STDMETHODCALLTYPE CreateVertexBuffer(u32, u32, u32, i32, struct PC_BUFFER_RESOURCE **, HANDLE *) = 0;      // 0x068
    virtual HRESULT STDMETHODCALLTYPE CreateIndexBuffer(u32, u32, i32, i32, struct PC_BUFFER_RESOURCE **, HANDLE *) = 0;       // 0x06c
    virtual HRESULT STDMETHODCALLTYPE CreateRenderTarget(u32, u32, i32, i32, u32, BOOL, struct PC_TEXTURE_RESOURCE **,
                                                         HANDLE *) = 0; // 0x070
    virtual HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(u32, u32, i32, i32, u32, BOOL, struct PC_TEXTURE_RESOURCE **,
                                                                HANDLE *) = 0; // 0x074
    virtual HRESULT STDMETHODCALLTYPE UpdateSurface(struct PC_TEXTURE_RESOURCE *, const RECT *, struct PC_TEXTURE_RESOURCE *,
                                                    const POINT *) = 0;                                                    // 0x078
    virtual HRESULT STDMETHODCALLTYPE UpdateTexture(struct PC_TEXTURE_RESOURCE *, struct PC_TEXTURE_RESOURCE *) = 0;       // 0x07c
    virtual HRESULT STDMETHODCALLTYPE GetRenderTargetData(struct PC_TEXTURE_RESOURCE *, struct PC_TEXTURE_RESOURCE *) = 0; // 0x080
    virtual HRESULT STDMETHODCALLTYPE GetFrontBufferData(u32, struct PC_TEXTURE_RESOURCE *) = 0;                           // 0x084
    virtual HRESULT STDMETHODCALLTYPE StretchRect(struct PC_TEXTURE_RESOURCE *, const RECT *, struct PC_TEXTURE_RESOURCE *, const RECT *,
                                                  i32) = 0;                                                                         // 0x088
    virtual HRESULT STDMETHODCALLTYPE ColorFill(struct PC_TEXTURE_RESOURCE *, const RECT *, u32) = 0;                               // 0x08c
    virtual HRESULT STDMETHODCALLTYPE CreateOffscreenPlainSurface(u32, u32, i32, i32, struct PC_TEXTURE_RESOURCE **, HANDLE *) = 0; // 0x090
    virtual HRESULT STDMETHODCALLTYPE SetRenderTarget(u32, struct PC_TEXTURE_RESOURCE *) = 0;                                       // 0x094
    virtual HRESULT STDMETHODCALLTYPE GetRenderTarget(u32, struct PC_TEXTURE_RESOURCE **) = 0;                                      // 0x098
    virtual HRESULT STDMETHODCALLTYPE SetDepthStencilSurface(struct PC_TEXTURE_RESOURCE *) = 0;                                     // 0x09c
    virtual HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(struct PC_TEXTURE_RESOURCE **) = 0;                                    // 0x0a0
    virtual HRESULT STDMETHODCALLTYPE BeginScene() = 0;                                                                             // 0x0a4
    virtual HRESULT STDMETHODCALLTYPE EndScene() = 0;                                                                               // 0x0a8
    virtual HRESULT STDMETHODCALLTYPE Clear(u32, const void *, u32, u32, f32, u32) = 0;                                             // 0x0ac
    virtual HRESULT STDMETHODCALLTYPE SetTransform(i32, const struct numtx_sTcs *) = 0;                                             // 0x0b0
    virtual HRESULT STDMETHODCALLTYPE GetTransform(i32, struct numtx_sTcs *) = 0;                                                   // 0x0b4
    virtual HRESULT STDMETHODCALLTYPE MultiplyTransform(i32, const struct numtx_sTcs *) = 0;                                        // 0x0b8
    virtual HRESULT STDMETHODCALLTYPE SetViewport(const struct PC_VIEWPORTTcs *) = 0;                                               // 0x0bc
    virtual HRESULT STDMETHODCALLTYPE GetViewport(struct PC_VIEWPORTTcs *) = 0;                                                     // 0x0c0
    virtual HRESULT STDMETHODCALLTYPE SetMaterial(const void *) = 0;                                                                // 0x0c4
    virtual HRESULT STDMETHODCALLTYPE GetMaterial(void *) = 0;                                                                      // 0x0c8
    virtual HRESULT STDMETHODCALLTYPE SetLight(u32, const void *) = 0;                                                              // 0x0cc
    virtual HRESULT STDMETHODCALLTYPE GetLight(u32, void *) = 0;                                                                    // 0x0d0
    virtual HRESULT STDMETHODCALLTYPE LightEnable(u32, BOOL) = 0;                                                                   // 0x0d4
    virtual HRESULT STDMETHODCALLTYPE GetLightEnable(u32, BOOL *) = 0;                                                              // 0x0d8
    virtual HRESULT STDMETHODCALLTYPE SetClipPlane(u32, const f32 *) = 0;                                                           // 0x0dc
    virtual HRESULT STDMETHODCALLTYPE GetClipPlane(u32, f32 *) = 0;                                                                 // 0x0e0
    virtual HRESULT STDMETHODCALLTYPE SetRenderState(i32, u32) = 0;                                                                 // 0x0e4
    virtual HRESULT STDMETHODCALLTYPE GetRenderState(i32, u32 *) = 0;                                                               // 0x0e8
    virtual HRESULT STDMETHODCALLTYPE CreateStateBlock(i32, void **) = 0;                                                           // 0x0ec
    virtual HRESULT STDMETHODCALLTYPE BeginStateBlock() = 0;                                                                        // 0x0f0
    virtual HRESULT STDMETHODCALLTYPE EndStateBlock(void **) = 0;                                                                   // 0x0f4
    virtual HRESULT STDMETHODCALLTYPE SetClipStatus(const void *) = 0;                                                              // 0x0f8
    virtual HRESULT STDMETHODCALLTYPE GetClipStatus(void *) = 0;                                                                    // 0x0fc
    virtual HRESULT STDMETHODCALLTYPE GetTexture(u32, void **) = 0;                                                                 // 0x100
    virtual HRESULT STDMETHODCALLTYPE SetTexture(u32, void *) = 0;                                                                  // 0x104
    virtual HRESULT STDMETHODCALLTYPE GetTextureStageState(u32, i32, u32 *) = 0;                                                    // 0x108
    virtual HRESULT STDMETHODCALLTYPE SetTextureStageState(u32, i32, u32) = 0;                                                      // 0x10c
    virtual HRESULT STDMETHODCALLTYPE GetSamplerState(u32, i32, u32 *) = 0;                                                         // 0x110
    virtual HRESULT STDMETHODCALLTYPE SetSamplerState(u32, i32, u32) = 0;                                                           // 0x114
    virtual HRESULT STDMETHODCALLTYPE ValidateDevice(u32 *) = 0;                                                                    // 0x118
    virtual HRESULT STDMETHODCALLTYPE SetPaletteEntries(u32, const PALETTEENTRY *) = 0;                                             // 0x11c
    virtual HRESULT STDMETHODCALLTYPE GetPaletteEntries(u32, PALETTEENTRY *) = 0;                                                   // 0x120
    virtual HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(u32) = 0;                                                            // 0x124
    virtual HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(u32 *) = 0;                                                          // 0x128
    virtual HRESULT STDMETHODCALLTYPE SetScissorRect(const RECT *) = 0;                                                             // 0x12c
    virtual HRESULT STDMETHODCALLTYPE GetScissorRect(RECT *) = 0;                                                                   // 0x130
    virtual HRESULT STDMETHODCALLTYPE SetSoftwareVertexProcessing(BOOL) = 0;                                                        // 0x134
    virtual BOOL STDMETHODCALLTYPE GetSoftwareVertexProcessing() = 0;                                                               // 0x138
    virtual HRESULT STDMETHODCALLTYPE SetNPatchMode(f32) = 0;                                                                       // 0x13c
    virtual f32 STDMETHODCALLTYPE GetNPatchMode() = 0;                                                                              // 0x140
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitive(i32, u32, u32) = 0;                                                             // 0x144
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(i32, i32, u32, u32, u32, u32) = 0;                                       // 0x148
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(i32, u32, const void *, u32) = 0;                                             // 0x14c
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(i32, u32, u32, u32, const void *, i32, const void *, u32) = 0;         // 0x150
    virtual HRESULT STDMETHODCALLTYPE ProcessVertices(u32, u32, u32, struct PC_BUFFER_RESOURCE *, struct PC_TEXTURE_RESOURCE *,
                                                      u32) = 0;                                                                     // 0x154
    virtual HRESULT STDMETHODCALLTYPE CreateVertexDeclaration(const struct PC_VERTEX_ELEMENT *, struct PC_TEXTURE_RESOURCE **) = 0; // 0x158
    virtual HRESULT STDMETHODCALLTYPE SetVertexDeclaration(struct PC_TEXTURE_RESOURCE *) = 0;                                       // 0x15c
    virtual HRESULT STDMETHODCALLTYPE GetVertexDeclaration(struct PC_TEXTURE_RESOURCE **) = 0;                                      // 0x160
    virtual HRESULT STDMETHODCALLTYPE SetFVF(u32) = 0;                                                                              // 0x164
    virtual HRESULT STDMETHODCALLTYPE GetFVF(u32 *) = 0;                                                                            // 0x168
    virtual HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD *, struct IDirect3DVertexShader9 **) = 0;                      // 0x16c
    virtual HRESULT STDMETHODCALLTYPE SetVertexShader(struct IDirect3DVertexShader9 *) = 0;                                         // 0x170
    virtual HRESULT STDMETHODCALLTYPE GetVertexShader(struct IDirect3DVertexShader9 **) = 0;                                        // 0x174
    virtual HRESULT STDMETHODCALLTYPE SetVertexShaderConstantF(UINT, const f32 *, UINT) = 0;                                        // 0x178
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderConstantF(u32, f32 *, u32) = 0;                                                // 0x17c
    virtual HRESULT STDMETHODCALLTYPE SetVertexShaderConstantI(u32, const i32 *, u32) = 0;                                          // 0x180
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderConstantI(u32, i32 *, u32) = 0;                                                // 0x184
    virtual HRESULT STDMETHODCALLTYPE SetVertexShaderConstantB(u32, const BOOL *, u32) = 0;                                         // 0x188
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderConstantB(u32, BOOL *, u32) = 0;                                               // 0x18c
    virtual HRESULT STDMETHODCALLTYPE SetStreamSource(u32, struct PC_BUFFER_RESOURCE *, u32, u32) = 0;                              // 0x190
    virtual HRESULT STDMETHODCALLTYPE GetStreamSource(u32, struct PC_BUFFER_RESOURCE **, u32 *, u32 *) = 0;                         // 0x194
    virtual HRESULT STDMETHODCALLTYPE SetStreamSourceFreq(u32, u32) = 0;                                                            // 0x198
    virtual HRESULT STDMETHODCALLTYPE GetStreamSourceFreq(u32, u32 *) = 0;                                                          // 0x19c
    virtual HRESULT STDMETHODCALLTYPE SetIndices(struct PC_BUFFER_RESOURCE *) = 0;                                                  // 0x1a0
    virtual HRESULT STDMETHODCALLTYPE GetIndices(struct PC_BUFFER_RESOURCE **) = 0;                                                 // 0x1a4
    virtual HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD *, struct IDirect3DPixelShader9 **) = 0;                        // 0x1a8
    virtual HRESULT STDMETHODCALLTYPE SetPixelShader(struct IDirect3DPixelShader9 *) = 0;                                           // 0x1ac
    virtual HRESULT STDMETHODCALLTYPE GetPixelShader(struct IDirect3DPixelShader9 **) = 0;                                          // 0x1b0
    virtual HRESULT STDMETHODCALLTYPE SetPixelShaderConstantF(UINT, const f32 *, UINT) = 0;                                         // 0x1b4
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderConstantF(u32, f32 *, u32) = 0;                                                 // 0x1b8
    virtual HRESULT STDMETHODCALLTYPE SetPixelShaderConstantI(u32, const i32 *, u32) = 0;                                           // 0x1bc
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderConstantI(u32, i32 *, u32) = 0;                                                 // 0x1c0
    virtual HRESULT STDMETHODCALLTYPE SetPixelShaderConstantB(u32, const BOOL *, u32) = 0;                                          // 0x1c4
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderConstantB(u32, BOOL *, u32) = 0;                                                // 0x1c8
    virtual HRESULT STDMETHODCALLTYPE DrawRectPatch(u32, const f32 *, const void *) = 0;                                            // 0x1cc
    virtual HRESULT STDMETHODCALLTYPE DrawTriPatch(u32, const f32 *, const void *) = 0;                                             // 0x1d0
    virtual HRESULT STDMETHODCALLTYPE DeletePatch(u32) = 0;                                                                         // 0x1d4
    virtual HRESULT STDMETHODCALLTYPE CreateQuery(i32, void **) = 0;                                                                // 0x1d8
};

typedef struct GRAPHICS_FACTORY GRAPHICS_FACTORY;

struct GRAPHICS_FACTORY {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                                 // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE RegisterSoftwareDevice(void *) = 0;                                       // 0x0c
    virtual u32 STDMETHODCALLTYPE GetAdapterCount() = 0;                                                        // 0x10
    virtual HRESULT STDMETHODCALLTYPE GetAdapterIdentifier(u32, u32, struct GRAPHICS_ADAPTER_IDENTIFIER *) = 0; // 0x14
    virtual u32 STDMETHODCALLTYPE GetAdapterModeCount(u32, i32) = 0;                                            // 0x18
    virtual HRESULT STDMETHODCALLTYPE EnumAdapterModes(u32, i32, u32, struct GRAPHICS_DISPLAY_MODE *) = 0;      // 0x1c
    virtual HRESULT STDMETHODCALLTYPE GetAdapterDisplayMode(u32, struct GRAPHICS_DISPLAY_MODE *) = 0;           // 0x20
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceType(u32, i32, i32, i32, BOOL) = 0;                            // 0x24
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceFormat(u32, i32, i32, u32, i32, i32) = 0;                      // 0x28
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceMultiSampleType(u32, i32, i32, BOOL, i32, u32 *) = 0;          // 0x2c
    virtual HRESULT STDMETHODCALLTYPE CheckDepthStencilMatch(u32, i32, i32, i32, i32) = 0;                      // 0x30
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceFormatConversion(u32, i32, i32, i32) = 0;                      // 0x34
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(u32, i32, struct GRAPHICS_CAPS *) = 0;                      // 0x38
    virtual HMONITOR STDMETHODCALLTYPE GetAdapterMonitor(u32) = 0;                                              // 0x3c
    virtual HRESULT STDMETHODCALLTYPE CreateDevice(u32, i32, HWND, u32, struct GRAPHICS_PRESENT_PARAMETERS *,
                                                   PC_D3D9_DEVICE **) = 0; // 0x40
};

extern "C" void PCDeviceSetStreamSource(u32 stream, PC_BUFFER_RESOURCE *buffer, u32 offset, u32 stride) {
    if (PCDeviceStateCacheEnabled != 0) {
        if (PCDeviceStateCache.vertex_buffer == buffer && PCDeviceStateCache.stream_stride == stride &&
            PCDeviceStateCache.stream_number == stream && PCDeviceStateCache.stream_offset == offset) {
            return;
        }
        PCDeviceStateCache.vertex_buffer = buffer;
        PCDeviceStateCache.stream_number = stream;
        PCDeviceStateCache.stream_stride = stride;
        PCDeviceStateCache.stream_offset = offset;
    }
    PCDeviceLastResult = PCDeviceBackend.device->SetStreamSource(stream, buffer, offset, stride);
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
