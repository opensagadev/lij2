// from lb1 gameapi/unk_005f8a40.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct GameObject_s;

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct TERRSURFACE_s {
    u8 pad00[0x14];
    u32 flags; // 0x14
    u8 pad18[0x4];
};

#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)
extern i32 BonusArea;
extern u32 lb1_var_00aca1f0;
extern u32 lb1_var_009623b4;
extern TERRSURFACE_s SurfaceTypes[32];
extern void *g_unk0105d35c;
struct TERRSURFACE_s;

struct Ent005f8b30 {
    u8 flags; // 0x0
    u8 pad01[0x1b];
};

struct ClimbType_s;
struct GameObject_s;

struct SurfaceObjView {
    u8 pad00[0x1a61];
    u8 raw_surface_id; // 0x1a61
    u8 pad1a62[0x2ee];
    nuvec_s surface_normal; // 0x1d50
    nuvec_s water_normal;   // 0x1d5c
    u8 pad1d68[0xec];
    f32 reflection_height; // 0x1e54
    u8 pad1e58[0x66];
    i16 tilt_target_pitch; // 0x1ebe
    i16 tilt_target_roll;  // 0x1ec0
    u8 pad1ec2[0x16];
    i16 terrain_platform_id; // 0x1ed8
    u8 pad1eda[0x9];
    u8 reflection_enabled; // 0x1ee3
    u8 pad1ee4[0xec];
    char *character_data; // 0x1fd0
    u8 pad1fd4[0x188];
    f32 floor_height; // 0x215c
    f32 water_height; // 0x2160
    f32 roof_height;  // 0x2164
    u8 pad2168[0x1d];
    i8 ground_layer; // 0x2185
    u8 pad2186;
    i8 roof_surface_id;      // 0x2187
    u8 jump_animation_state; // 0x2188
    u8 pad2189[0x3];
};

extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
extern "C" i32 ShadowRoofInfo(void);
extern "C" i32 NewShadowOnPlatform(void);
extern nuvec_s g_unk01084150;
extern "C" f32 EShadY;
extern "C" f32 ShadRoofY;
extern "C" nuvec_s EShadNorm;
extern nuvec_s v010;
extern i32 VehicleArea;
extern i16 temp_zrot;
extern u16 temp_xrot;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields, f32 floor_height) {
    SurfaceObjView *object = (SurfaceObjView *)game_object;
    i32 raw_surface;
    i32 surface_index;

    if (floor_height != 2000000.0) {
        surface_index = ShadowInfo();
        raw_surface = surface_index;
        if (surface_index < 0 || surface_index >= 32) {
            surface_index = 0;
        }
        object->reflection_enabled = 2;
        if ((*(u32 *)(*(char **)(object->character_data + 0x2c) + 0x204) & 0x8000) == 0 &&
            (((Ent005f8b30 *)ClimbTypes)[surface_index].flags & 2) != 0) {
            object->reflection_height = floor_height;
        } else {
            object->reflection_height = 2000000.0f;
        }
        object->terrain_platform_id = (i16)NewShadowOnPlatform();
    } else {
        surface_index = 0;
        raw_surface = 0;
        object->reflection_height = 2000000.0f;
        object->reflection_enabled = 0;
        object->terrain_platform_id = -1;
    }

    if (update_fields != 0) {
        object->raw_surface_id = (u8)raw_surface;
        if (object->floor_height == 2000000.0) {
            object->jump_animation_state = (u8)surface_index;
            object->surface_normal = v010;
        } else {
            object->jump_animation_state = (u8)surface_index;
            object->surface_normal = g_unk01084150;
        }
    }

    object->water_height = EShadY;
    if (object->water_height != 2000000.0) {
        object->ground_layer = (i8)EShadowInfo();
        if (VehicleArea != 0 && BonusArea != 0 && (object->ground_layer == 7 || object->ground_layer == 16)) {
            object->water_height = 2000000.0f;
            object->ground_layer = -1;
            object->water_normal = v010;
            object->tilt_target_pitch = 0;
            object->tilt_target_roll = 0;
        } else {
            if (object->ground_layer < 0 || object->ground_layer >= 17) {
                object->ground_layer = 0;
            }
            object->ground_layer &= ~((u8)lb1_var_00aca1f0 | (u8)lb1_var_009623b4 | 0x40);
            FindAnglesZX(&EShadNorm, 0, 0);
            object->water_normal = EShadNorm;
            FindAnglesZX(&object->water_normal, 0, 0);
            object->tilt_target_pitch = temp_xrot;
            object->tilt_target_roll = temp_zrot;
        }
    } else {
        object->ground_layer = -1;
        object->water_normal = v010;
        object->tilt_target_pitch = 0;
        object->tilt_target_roll = 0;
    }

    object->roof_height = ShadRoofY;
    if (object->roof_height != 2000000.0) {
        object->roof_surface_id = (i8)ShadowRoofInfo();
        if (object->roof_surface_id < 0 || object->roof_surface_id >= 32) {
            object->roof_surface_id = 0;
        }
    } else {
        object->roof_surface_id = -1;
    }

    if ((*(void (*(*))(GameObject_s *obj)) & g_unk0105d35c) != 0) {
        (*(void (*(*))(GameObject_s *obj)) & g_unk0105d35c)(game_object);
    }
}

void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields, f32 floor_height);
