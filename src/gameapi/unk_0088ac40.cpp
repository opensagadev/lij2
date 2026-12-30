// from lb1 gameapi/unk_005f8a40.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct GameObject_s;
struct Unk4b63e0View;
struct GameObject_s;
struct Unk4b63e0View;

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
extern i16 lb1_var_009618d0;
extern TERRSURFACE_s SurfaceTypes[32];
struct TERRSURFACE_s;
struct ClimbType_s;
extern i32 VehicleArea;
void FUN_007851a0(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 FRAMETIME;
extern i32 (*ClimbCheckFn)(char *);

static i32 ClimbTypeAllowed(u32 type, void *obj) {
    if (type <= 0x1f && (((u32(*)[7])ClimbTypes)[type][0] & 0x400)) {
        if (type == 5 && (*(i32(*(*))(void *obj)) & ClimbCheckFn) != 0 && (*(i32(*(*))(void *obj)) & ClimbCheckFn)(obj) != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

extern i32 g_unk00ec6e8c;
extern i32 g_unk0105d100;
extern i32 g_unk00ec6e24;
extern i32 g_unk00ec6e3c;
extern i16 g_unk00ec7b0c;
void FUN_008da6c0(Unk4b63e0View *p);
void Player_ClearContext(GameObject_s *obj, i32 mode);

i32 FUN_0088ac40(char *obj, i32 flag) {
    u32 vx;
    u32 vy;
    u32 vz;
    if (g_unk00ec6e8c == -1) {
        return 0;
    }
    if ((VehicleArea != 0 && g_unk0105d100 == 0) || (*(u32 *)(obj + 0x1414) & 0x2000) != 0 ||
        (g_unk00ec6e24 != -1 && *(i16 *)(obj + 0x854) == g_unk00ec6e24) ||
        (g_unk00ec6e3c != -1 && *(i16 *)(obj + 0x854) == g_unk00ec6e3c)) {
        return 0;
    }
    f32 lim = (*(f32 *)(obj + 0x30) - *(f32 *)(obj + 0x24)) * 0.3330000042915344;
    f32 base = *(f32 *)(obj + 0x2018) * *(f32 *)(obj + 0x1e28) + *(f32 *)(obj + 0x18);
    f32 sum = base + lim;
    i32 ret = 0;
    if ((flag == 0 || (*(u8 *)(obj + 0x6d) & 2)) && ClimbTypeAllowed(*(i8 *)(obj + 0x2188), obj)) {
        vx = *(u32 *)(obj + 0x1d50);
        vy = *(u32 *)(obj + 0x1d54);
        vz = *(u32 *)(obj + 0x1d58);
        ret = 1;
    } else if (*(i8 *)(obj + 0x1ee0) != 0 && sum > *(f32 *)(obj + 0x71c) && ClimbTypeAllowed(*(i8 *)(obj + 0x730), obj) &&
               (!((*(u8 *)(obj + 0x6d) & 2) || (*(f32 *)(obj + 0x215c) != 2000000.0 && base - *(f32 *)(obj + 0x215c) < lim)) ||
                ClimbTypeAllowed(*(i8 *)(obj + 0x2188), obj))) {
        vx = *(u32 *)(obj + 0x724);
        vy = *(u32 *)(obj + 0x728);
        vz = *(u32 *)(obj + 0x72c);
        ret = 1;
    }
    if (ret) {
        FUN_008da6c0((Unk4b63e0View *)obj);
        Player_ClearContext((GameObject_s *)obj, 0);
        *(i16 *)(obj + 0x854) = (u8)g_unk00ec6e8c;
        i16 s = g_unk00ec7b0c;
        if (s == -1 || *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + s * 4) == 0) {
            s = lb1_var_009618d0;
        }
        *(u32 *)(obj + 0x7c4) = vx;
        *(f32 *)(obj + 0x810) = 0.25f;
        *(u32 *)(obj + 0x7c8) = vy;
        *(i16 *)(obj + 0x9d0) = s;
        *(u32 *)(obj + 0x7cc) = vz;
        *(u8 *)(obj + 0x1a50) = 0;
    }
    return ret;
}

void FUN_0088ae90(char *obj) {
    if (g_unk00ec6e8c == -1 || *(i16 *)(obj + 0x854) != g_unk00ec6e8c) {
        FUN_0088ac40(obj, 1);
        return;
    }
    if (*(u8 *)(obj + 0x6d) != 0 && ClimbTypeAllowed(*(i8 *)(obj + 0x2188), obj)) {
        u32 vx = *(u32 *)(obj + 0x1d50);
        u32 vy = *(u32 *)(obj + 0x1d54);
        u32 vz = *(u32 *)(obj + 0x1d58);
        *(u32 *)(obj + 0x7c4) = vx;
        *(f32 *)(obj + 0x810) = 0.25f;
        *(u32 *)(obj + 0x7c8) = vy;
        *(u32 *)(obj + 0x7cc) = vz;
    } else if (*(u8 *)(obj + 0x1ee0) != 0 && *(f32 *)(obj + 0x1ff4) > *(f32 *)(obj + 0x71c) &&
               ClimbTypeAllowed(*(i8 *)(obj + 0x730), obj)) {
        u32 vx = *(u32 *)(obj + 0x724);
        u32 vy = *(u32 *)(obj + 0x728);
        u32 vz = *(u32 *)(obj + 0x72c);
        *(u32 *)(obj + 0x7c4) = vx;
        *(f32 *)(obj + 0x810) = 0.25f;
        *(u32 *)(obj + 0x7c8) = vy;
        *(u32 *)(obj + 0x7cc) = vz;
    } else if (*(f32 *)(obj + 0x810) > 0.0f) {
        f32 t = *(f32 *)(obj + 0x810) - FRAMETIME;
        *(f32 *)(obj + 0x810) = t;
        if (t <= 0.0f) {
            *(i16 *)(obj + 0x854) = -1;
        }
    }
    if (*(u8 *)(obj + 0x6d) != 0) {
        FUN_007851a0(0xa1, (nuvec_s *)(obj + 0x20f0), 0, 0);
    }
}
