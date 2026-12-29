// from lij1 nu2api/nu3d/unk_006bf7f0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdlib.h>
struct PC_EFFECT_SURFACE;
extern PC_EFFECT_SURFACE *PcSurfaceRegistry[256];
struct PC_SURFACE_OBJ;

struct PC_TEXLEVEL_DESC {
    u8 pad00[0x18];
    u32 width;  // 0x18
    u32 height; // 0x1c
};

struct PC_RESOURCE_OBJ;

struct PC_RESOURCE_VTBL {
    u8 pad00[0x44];
    i32(__stdcall *get_level_desc)(PC_RESOURCE_OBJ *self, u32 level, PC_TEXLEVEL_DESC *desc);  // 0x44
    i32(__stdcall *get_surface_level)(PC_RESOURCE_OBJ *self, u32 level, PC_SURFACE_OBJ **out); // 0x48
};

struct PC_RESOURCE_OBJ {
    PC_RESOURCE_VTBL *methods;
};

struct PC_SURFACE_VTBL {
    u8 pad00[0x8];
    void(__stdcall *release)(void *self); // 0x8
};

struct PC_SURFACE_OBJ {
    PC_SURFACE_VTBL *methods;
};

struct PC_EFFECT_TEXTURE {
    PC_RESOURCE_OBJ *resource; // 0x0
    u16 width;                 // 0x4
    u16 height;                // 0x6
    u8 pad08[0x80];
    PC_SURFACE_OBJ *surface; // 0x88
    u8 pad8c[0x8];
};

struct PC_EFFECT_SURFACE {
    PC_EFFECT_TEXTURE *texture; // 0x0
    u8 owns_texture;            // 0x4
    u8 pad05[0x3];
    PC_SURFACE_OBJ *surface; // 0x8
    u16 level;               // 0xc
    u8 pad0e[0x2];
    i32 face;   // 0x10
    u16 width;  // 0x14
    u16 height; // 0x16
    void Reset();
    static void ReleaseResources();
    static void RestoreResources();
};

void NuEffectTexDestroy(struct nueffecttex_s *);
typedef void (*NuEffectTexDestroy_fn)(PC_EFFECT_TEXTURE *tex);

void PC_EFFECT_SURFACE::Reset() {
    if (texture != 0 && texture->surface != 0) {
        surface = 0;
    }
    if (surface != 0) {
        surface->methods->release(surface);
        surface = 0;
    }
    if (texture != 0 && owns_texture) {
        ((NuEffectTexDestroy_fn)NuEffectTexDestroy)(texture);
    }
    texture = 0;
    owns_texture = 0;
    level = 0;
    face = 0;
    height = width = 0;
}

void PC_EFFECT_SURFACE::ReleaseResources() {
    for (u32 index = 0; index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]); ++index) {
        PC_EFFECT_SURFACE *item = PcSurfaceRegistry[index];
        if (item != 0 && item->surface != 0) {
            if (item->texture->surface == 0) {
                item->surface->methods->release(item->surface);
            }
            PcSurfaceRegistry[index]->surface = 0;
        }
    }
}

void PC_EFFECT_SURFACE::RestoreResources() {
    for (u32 index = 0; index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]); ++index) {
        if (PcSurfaceRegistry[index] != 0) {
            if (PcSurfaceRegistry[index]->texture != 0) {
                if (PcSurfaceRegistry[index]->texture->surface != 0) {
                    PcSurfaceRegistry[index]->surface = PcSurfaceRegistry[index]->texture->surface;
                    PcSurfaceRegistry[index]->width = PcSurfaceRegistry[index]->texture->width;
                    PcSurfaceRegistry[index]->height = PcSurfaceRegistry[index]->texture->height;
                } else {
                    PC_TEXLEVEL_DESC description;
                    PcSurfaceRegistry[index]->texture->resource->methods->get_surface_level(
                        PcSurfaceRegistry[index]->texture->resource, PcSurfaceRegistry[index]->level, &PcSurfaceRegistry[index]->surface);
                    PcSurfaceRegistry[index]->texture->resource->methods->get_level_desc(PcSurfaceRegistry[index]->texture->resource,
                                                                                         PcSurfaceRegistry[index]->level, &description);
                    PcSurfaceRegistry[index]->width = (u16)description.width;
                    PcSurfaceRegistry[index]->height = (u16)description.height;
                }
            } else {
                PcSurfaceRegistry[index]->surface = 0;
            }
        }
    }
}

#pragma pack(push, 1)
#pragma pack(pop)
