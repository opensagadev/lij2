// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp

#include "../nu3d/pc/devicestatecache_unk.h"
#include "../nu3d/pc/pc_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include <d3d9.h>
#include <stddef.h>
#include <stdio.h>
#include <windows.h>
extern i32 PCDeviceLastResult;
extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemoryEx(void *device, const void *data, u32 size, u32 width, u32 height, u32 levels,
                                                             u32 usage, i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
                                                             void *information, void *palette, void **resource);

extern "C" i32 __stdcall D3DXCreateRenderToSurface(void *device, u32 width, u32 height, i32 format, i32 depth_stencil,
                                                   i32 depth_stencil_format, void **render);

extern "C" i32 __stdcall D3DXCreateFontA(void *device, i32 height, u32 width, u32 weight, u32 mip_levels, i32 italic, u32 char_set,
                                         u32 output_precision, u32 quality, u32 pitch_and_family, const char *face_name, void **font);

extern "C" i32 __stdcall D3DXCreateEffectFromFileA(void *device, const char *path, const void *defines, void *include, u32 flags,
                                                   void *pool, void **effect, void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateRenderToSurface(u32 width, u32 height, i32 format, i32 depth_stencil, i32 depth_stencil_format,
                                              void **render) {
    PCDeviceLastResult =
        D3DXCreateRenderToSurface(g_d3dCoreGrab.device, width, height, format, depth_stencil, depth_stencil_format, render);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateFont(i32 height, u32 width, u32 weight, u32 mip_levels, i32 italic, u32 char_set, u32 output_precision,
                                   u32 quality, u32 pitch_and_family, const char *face_name, void **font) {
    PCDeviceLastResult = D3DXCreateFontA(g_d3dCoreGrab.device, height, width, weight, mip_levels, italic, char_set, output_precision,
                                         quality, pitch_and_family, face_name, font);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffectFromFile(const char *path, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                             void **errors) {
    PCDeviceLastResult = D3DXCreateEffectFromFileA(g_d3dCoreGrab.device, path, defines, include, flags, pool, effect, errors);
}

extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource) {
    PCDeviceLastResult = D3DXCreateTextureFromFileInMemoryEx(g_d3dCoreGrab.device, data, size, width, height, levels, usage, format, pool,
                                                             filter, mip_filter, colour_key, information, palette, resource);
}

extern "C" i32 __stdcall D3DXCreateEffect(void *device, const void *data, u32 size, const void *defines, void *include, u32 flags,
                                          void *pool, void **effect, void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffect(const void *data, u32 size, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                     void **errors) {
    PCDeviceLastResult = D3DXCreateEffect(g_d3dCoreGrab.device, data, size, defines, include, flags, pool, effect, errors);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceReleaseResource(IDirect3DResource9 *resource) {
    PCDeviceLastResult = resource->Release();
}

extern "C" i32 __stdcall D3DXCreateCubeTextureFromFileInMemory(void *device, const void *data, u32 size, void **texture);

extern "C" void PCDeviceUnk0065c280(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = D3DXCreateCubeTextureFromFileInMemory(g_d3dCoreGrab.device, (const void *)a, b, (void **)c);
}
