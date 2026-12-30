// from lb1 gameapi/unk_006334f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GIZMOPICKUPTYPE_s {
    u8 pad00[0xe];
    u8 flags;        // 0xe
    u8 pad_0xf[0x3]; // 0xf
    u16 score;       // 0x12
    u8 pad14[0x10];
    f32 f18; // 0x24
    u8 pad28[0xc];
    f32 f34; // 0x34
    f32 f38; // 0x38
};

struct GIZMOPICKUPSYS_s;
extern GIZMOPICKUPSYS_s *GizmoPickupSys;

typedef struct nuvec_s NUVEC;

struct Unk_WorldInfo5220Entry {
    u8 pad00[0x3c];
    nuvec_s position; // 0x3c
    u8 pad48;
    u8 b15; // 0x49
    u8 pad4a[0x2];

    union {
        struct {
            u16 state_bit0 : 1;  // 0x18
            u16 enabled : 1;     // bit 1
            u16 visible : 1;     // bit 2
            u16 collected : 1;   // bit 3
            u16 state_bits4 : 3; //
            u16 activated : 1;   // bit 7
            u16 state_hi : 8;    //
        };

        u16 state; // 0x18
    };

    u8 pad4e[0xb];
    u8 type_index; // 0x59
    u8 pad5a[0x2];
};

struct GIZMOPICKUPSYS_s {
    u8 pad00[0x1f84];
    GIZMOPICKUPTYPE_s *types; // 0x1f84
    u8 pad1f88[0x4];
    u16 count; // 0x1f8c
    u8 pad1f8e[0x2];
    i8 type_c; // 0x1f90
    u8 pad1f91;
    i8 type_e; // 0x1f92
    u8 pad1f93;
};

struct Pk6352d0Obj;
extern f32 AreaPickupScale;
extern i32 (*g_unk0105f764)(Pk6352d0Obj *, f32 *);
extern i32 VehicleArea;
struct Unk_WorldInfo5220Entry;
extern f32 g_unk00ecdaa8;

struct Pk6352d0Char {
    u8 pad00[0x4];
    u32 flags; // 0x4
};

struct Pk6352d0Obj {
    u8 pad00[0x54];
    Pk6352d0Char *cd; // 0x54
    u8 pad58[0x28];
    nuvec_s position; // 0x80
    u8 pad8c[0x20];
    f32 collision_radius; // 0xac
    u8 padb0[0xc8];
    nuvec_s min; // 0x178
    nuvec_s max; // 0x184
    u8 pad190[0x4c];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0xf74];
    i32 rider; // 0x1158
    u8 pad115c[0x11c];
    f32 powerup_time; // 0x1278
};

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float scale_a, nuvec_s *position_b, float radius_b, float scale_b);

Unk_WorldInfo5220Entry *GizmoPickups_CollideList(Pk6352d0Obj *obj, Unk_WorldInfo5220Entry *pickups, i32 count) {
    if (pickups == 0) {
        return 0;
    }
    i32 collide_2d = (obj->cd->flags & 0x2000) != 0 && VehicleArea != 0;
    f32 collide_scale = 1.0f;
    if (g_unk0105f764 != 0) {
        collide_2d = g_unk0105f764(obj, &collide_scale);
    }
    i32 magnet = Cheats_CheckFlags(0x8000) != 0 || obj->powerup_time > 0.0f;
    f32 normal = AreaPickupScale;
    f32 scaled = normal;
    if (magnet != 0) {
        scaled = g_unk00ecdaa8 * normal;
    }
    scaled *= collide_scale;
    if (collide_2d != 0 && VehicleArea != 0) {
        scaled += scaled;
    }
    Unk_WorldInfo5220Entry *p = pickups;
    for (i32 i = 0; i < count; i++, p++) {
        GIZMOPICKUPTYPE_s *type = &GizmoPickupSys->types[p->type_index];
        if ((type->flags & 0x10) || !(p->state & 1) || (p->state & 8) || !(p->state & 2) || (!(p->state & 0x10) && !(p->b15 & 4))) {
            continue;
        }
        if ((p->state & 0x40) && GizmoPickupSys->type_c != -1) {
            type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
        } else if ((p->state & 0x100) && GizmoPickupSys->type_e != -1) {
            type = &GizmoPickupSys->types[GizmoPickupSys->type_e];
        }
        if (type->pad_0xf[0] != 0) {
            continue;
        }
        if (p->b15 & 4) {
            return p;
        }
        f32 radius_y;
        f32 radius_x;
        if (type->score > 0) {
            radius_x = type->f34 * scaled;
            if (magnet != 0) {
                radius_y = type->f38 * scaled;
            } else {
                radius_y = type->f18 * scaled;
            }
        } else {
            radius_x = type->f34 * normal;
            if (magnet != 0) {
                radius_y = type->f38 * normal;
            } else {
                radius_y = type->f18 * normal;
            }
        }
        nuvec_s *pos = &p->position;
        if (obj->min.x > pos->x + radius_x || obj->max.x < pos->x - radius_x || obj->min.z > pos->z + radius_x ||
            obj->max.z < pos->z - radius_x) {
            continue;
        }
        i32 flat = collide_2d;
        if (flat != 0 && (type->flags & 0x80)) {
            flat = 0;
        }
        if (flat == 0) {
            if (obj->min.y > pos->y + radius_y || obj->max.y < pos->y - radius_y) {
                continue;
            }
            if (flat == 0 && obj->rider == 0) {
                if (SphereSphereOverlapScaleY(pos, radius_x, radius_y, &obj->position, obj->collision_radius, obj->height)) {
                    return p;
                }
                continue;
            }
        }
        f32 dx = pos->x - obj->position.x;
        f32 dz = pos->z - obj->position.z;
        radius_x += obj->radius;
        f32 radius = radius_x;
        if (!(dx * dx + dz * dz >= radius * radius)) {
            return p;
        }
    }
    return 0;
}
