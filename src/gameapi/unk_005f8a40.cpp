// from lb1 gameapi/unk_005f8a40.cpp

#include "../nu2api/nucore/numem.h"
#include <string.h>
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
extern TERRSURFACE_s SurfaceTypes[32];
// The layer surfaces, indexed by terrain layer. The last entry has no name; the
// original's unused name bytes there hold the tail of a 1.0f.
extern TERRSURFACE_s LayerTypes[17];

static u8 *g_unk0105d360 = 0;

static u8 *g_unk0105d364 = 0;

struct TERRSURFACE_s;
extern f32 FRAMETIME;

void FUN_00889770(nuvec_s *normal, nuvec_s *movement, nuvec_s *result, i32 mode) {
    f32 correction;
    correction = (-movement->x * normal->x) + (-movement->y * normal->y) + (-movement->z * normal->z);
    if (mode == 2) {
        correction = correction + FRAMETIME * (f64)0.015f;
    } else if (mode == 1) {
        correction = correction - FRAMETIME * (f64)0.006f;
    } else if (mode == 3) {
        correction = correction - FRAMETIME * (f64)0.05f;
    }
    result->x = movement->x + normal->x * correction;
    result->y = movement->y + normal->y * correction;
    result->z = movement->z + normal->z * correction;
}

i32 FindNameInTable(const char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(SurfaceTypes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

i32 FindNameInTable2(const char *name) {
    for (i32 i = 0; i < 17; i++) {
        if (NuStrICmp(LayerTypes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void CopyTables_00889bb0(u8 **cursor) {
    u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
    *cursor = p;
    g_unk0105d360 = p;
    memcpy(p, SurfaceTypes, 0x380);
    p = (u8 *)(((u32)*cursor + 0x383) & ~3);
    *cursor = p;
    g_unk0105d364 = p;
    memcpy(p, LayerTypes, 0x1dc);
    *cursor += 0x1dc;
}

i32 FindNameInTable(const char *name);

i32 FindNameInTable2(const char *name);

struct TERRSURFACE_s;

extern void *g_unk00aca1fc;

struct Obj00889610 {
    u8 pad00[0x1ff4 - 0x0];
    f32 a;
    u8 pad1ff8[0x2160 - 0x1ff8];
    f32 b;
    u8 pad2164[0x2185 - 0x2164];
    char surface;
};

struct GameObject_s;

// The fields of GameObject_s the surface functions touch.
struct SurfaceObjView {
    char pad0[0x54];
    char *character_data;
    char pad58[0x5c - 0x58];
    nuvec_s position;
    char pad68[0x21c - 0x68];
    f32 floor_height;
    f32 water_height;
    f32 roof_height;
    char pad228[0x24f - 0x228];
    i8 ground_layer;
    i8 roof_surface_id;
    u8 jump_animation_state;
    u8 in_water;
    u8 water_intersects;
    char pad254[0x132c - 0x254];
    u8 raw_surface_id;
    char pad132d[0x1418 - 0x132d];
    u32 flags1418_0 : 28;
    u32 flag_surface6 : 1;
    u32 flags1418_29 : 3;
    char pad141c[0x144c - 0x141c];
    nuvec_s surface_normal;
    nuvec_s water_normal;
    char pad1464[0x1548 - 0x1464];
    f32 reflection_height;
    char pad154c[0x159e - 0x154c];
    i16 shadow_pitch;
    i16 shadow_roll;
    i16 surface_pitch;
    i16 surface_roll;
    i16 tilt_target_pitch;
    i16 tilt_target_roll;
    char pad15aa[0x15b8 - 0x15aa];
    i16 terrain_platform_id;
    char pad15ba[0x15c3 - 0x15ba];
    u8 reflection_enabled;
};

extern nuvec_s v010;

extern i32 VehicleArea;

extern i16 temp_zrot;

extern u16 temp_xrot;

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields, f32 floor_height);

i32 Obj_CheckSurfaceHeight(Obj00889610 *obj) {
    char s = obj->surface;
    if (s != 9) {
        if (s < 0) {
            return 0;
        }
        if (s >= 0x11) {
            return 0;
        }
        if (!(LayerTypes[s].flags & 8)) {
            return 0;
        }
    }
    if (obj->a <= obj->b) {
        return 1;
    }
    return 0;
}

struct Unk5f9060View {
    u8 pad00[0x18 - 0x0];
    f32 f60;
    u8 pad1c[0x2160 - 0x1c];
    f32 f220;
    u8 pad2164[0x2185 - 0x2164];
    char f24f;
};

struct Unk5f9000View {
    u8 pad00[0x24 - 0x0];
    f32 f17c;
    u8 pad28[0x30 - 0x28];
    f32 f188;
    u8 pad34[0x2160 - 0x34];
    f32 f220;
    u8 pad2164[0x2185 - 0x2164];
    char f24f;
};

// Flag 8 marks a water-like ground layer (saga-pc twin: IntersectWater).
static inline bool Unk_GroundLayerIsLiquid(char layer) {
    if (layer < 0) {
        return false;
    }
    if (layer >= 0x11) {
        return false;
    }
    if (LayerTypes[layer].flags & 8) {
        return true;
    }
    return false;
}

i32 Unk_00889660(Unk5f9000View *o) {
    if (o->f24f == 9 || Unk_GroundLayerIsLiquid(o->f24f)) {
        if (o->f188 < o->f220) {
            return 0;
        }
        if (o->f17c > o->f220) {
            return 0;
        }
        return 1;
    }
    return 0;
}

i32 FUN_008896c0(Unk5f9060View *o) {
    if (o->f24f == 6 && o->f60 < o->f220) {
        return 1;
    }
    return 0;
}

struct Unk5f9090View {
    u8 pad00[0x1ff0 - 0x0];
    char v80[0xc];
    u8 pad1ffc[0x2130 - 0x1ffc];
    f32 f1e0;
    u8 pad2134[0x215c - 0x2134];
    f32 f21c;
    f32 f220;
};

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void FUN_008896f0(Unk5f9090View *o, i32 flag) {
    f32 d = o->f220 - o->f21c;
    i32 r;
    if (d >= 0.0f && o->f1e0 * 0.6666667f > d) {
        r = 1;
    } else {
        r = 0;
    }
    GameAudio_PlaySfx(flag == 0 ? (r ? 0x6a : 0x6b) : (r ? 0x6b : 0x6c), (nuvec_s *)o->v80, 0, 0);
}

u32 SurfaceBit_FindByName(char *name) {
    if (NuStrICmp(name, "kill") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "water") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "reflect") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "dust") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "ripple") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "hot") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "unsafe") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "damage") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "conveyor") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "grabber") == 0) {
        return 0x200;
    }
    if (NuStrICmp(name, "slippy") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "deflecto") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "detonator") == 0) {
        return 0x1000;
    }
    if (NuStrICmp(name, "instantpush") == 0) {
        return 0x2000;
    }
    if (NuStrICmp(name, "killnondroids") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "killnonparty") == 0) {
        return 0x8000;
    }
    if (NuStrICmp(name, "climb") == 0) {
        return 0x10000;
    }
    if (NuStrICmp(name, "push") == 0 || NuStrICmp(name, "pushslippy") == 0) {
        return 0x20000;
    }
    if (NuStrICmp(name, "trampoline") == 0) {
        return 0x40000;
    }
    if (NuStrICmp(name, "phobiakill") == 0) {
        return 0x80000;
    }
    if (NuStrICmp(name, "phobia1") == 0) {
        return 0x800000;
    }
    if (NuStrICmp(name, "phobia2") == 0) {
        return 0x1000000;
    }
    if (NuStrICmp(name, "phobia3") == 0) {
        return 0x2000000;
    }
    if (NuStrICmp(name, "nowallshuffle") == 0) {
        return 0x4000000;
    }
    if (NuStrICmp(name, "shop") == 0) {
        return 0x8000000;
    }
    if (NuStrICmp(name, "customiser") == 0) {
        return 0x10000000;
    }
    if (NuStrICmp(name, "missions") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "levels") == 0) {
        return 0x8000000;
    }
    if (NuStrICmp(name, "characters") == 0) {
        return 0x10000000;
    }
    if (NuStrICmp(name, "cutscenes") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "extras") == 0) {
        return 0x80000000;
    }
    return NuStrICmp(name, "codes") == 0 ? 0x100000 : 0;
}

u32 SurfaceBit_FindByName(char *name);

extern f32 g_unk00960afc;

extern u64 Cheats_CheckFlags(u64 flags);

struct GameObject_s;

struct GameObject_s;

void FUN_00889cd0(struct JObj *object, f32 *vec) {
    char *obj = (char *)object;
    if (*(u8 *)(obj + 0x6d) != 0 && *(u8 *)(obj + 0x2188) != 0xff && (*(u32 *)(obj + 0x1414) & 0x2000) == 0) {
        f32 s;
        if (VehicleArea == 0 && Cheats_CheckFlags(0x20000000ULL) != 0 && (*(u32 *)(obj + 0x140c) & 0x80000000) == 0) {
            s = g_unk00960afc;
        } else {
            s = SurfaceTypes[*(i8 *)(obj + 0x2188)].f0;
        }
        if (s != 1.0f) {
            vec[0] *= s;
            vec[2] *= s;
        }
    }
}

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

f32 FindReflectionNoPlatforms(nuvec_s *position);

void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields, f32 floor_height);

extern f32 g_unk009ca98c;

// from saga-pc legoapi/surfaces.cpp (InitSurfaceInfo)
void InitSurfaceInfo(GameObject_s *game_object) {
    SurfaceObjView *object = (SurfaceObjView *)game_object;

    object->floor_height = GameShadow(game_object, &object->position, g_unk009ca98c, -1);
    if (object->floor_height != 2000000.0) {
        GetSurfaceInfo(game_object, 1, object->floor_height);
        FindAnglesZX(&object->surface_normal, 0, 0);
        object->surface_pitch = temp_xrot;
        object->shadow_pitch = temp_xrot;
        object->surface_roll = temp_zrot;
        object->shadow_roll = temp_zrot;
    } else {
        GetSurfaceInfo(game_object, 0, object->floor_height);
        object->jump_animation_state = 0;
        object->raw_surface_id = 0;
        object->surface_normal = v010;
    }

    object->flag_surface6 = FUN_008896c0((Unk5f9060View *)object);
    object->in_water = Obj_CheckSurfaceHeight((Obj00889610 *)object);
    object->water_intersects = Unk_00889660((Unk5f9000View *)object);

    object->water_height = 2000000.0f;
    object->roof_height = 2000000.0f;
    object->ground_layer = -1;
    object->roof_surface_id = -1;
    GetSurfaceInfo(game_object, 1, object->floor_height);

    if ((*(u32 *)(*(char **)(object->character_data + 0x24) + 0x13c) & 0x8000) == 0 && object->reflection_height == 2000000.0 &&
        object->terrain_platform_id != -1) {
        f32 reflection = FindReflectionNoPlatforms(&object->position);
        if (reflection != 2000000.0) {
            object->reflection_height = reflection;
            object->reflection_enabled = 2;
        }
    }

    if ((*(void (*(*))(GameObject_s *obj)) & g_unk00aca1fc) != 0) {
        (*(void (*(*))(GameObject_s *obj)) & g_unk00aca1fc)(game_object);
    }
}
