// from lij1 legoapi/gizmopickups.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
struct bolt_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct WORLDINFO_s;
struct gameobject_s;
struct GIZMOPICKUP;
typedef struct GIZMOPICKUPRUNTIMESYS_s GIZMOPICKUPRUNTIMESYS_s;

struct GIZMOPICKUPRUNTIMESYS_s {
    // size 0x1c
    struct GIZMOPICKUP *pickups;
    u8 pad04[0x4];
    i32 pickup_count; // 0x8
    u8 pad0c[0x10];
};

typedef struct GIZMO_PICKUP_TYPE {
    u8 pad00[0xe];
    u8 flags; // 0xe
    /* switched off for this area (GizmoPickups_SetOnOff) */
    u8 disabled;
    u8 pad10[0x24];
    f32 shadow_extent_x; // 0x34
    u8 pad38[0x4];
} GIZMO_PICKUP_TYPE;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x1548];
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZMO_PICKUP_TYPE;
#define GIZMOPICKUP_STATE_ENABLED 0x2
#define GIZMOPICKUP_STATE_VISIBLE 0x4
#define GIZMOPICKUP_STATE_COLLECTED 0x8

typedef struct GIZMOPICKUP {
    u8 pad00[0x3c];
    NUVEC position; // 0x3c
    u8 pad48[0x3];

    union { // size 0x1
        u8 flags;

        struct {                         // size 0x1
            u8 state_active : 1;         // 0x17:0
            u8 state_enabled : 1;        // 0x17:1
            u8 state_visible : 1;        // 0x17:2
            u8 state_collected : 1;      // 0x17:3
            u8 state_drawn : 1;          // 0x17:4
            u8 state_draw_visible : 1;   // 0x17:5
            u8 state_alternate_type : 1; // 0x17:6
            u8 state_activated : 1;      // 0x17:7
        };
    }; // 0x17

    u8 pad4c[0x55];
    u8 type_index; // 0xa1
    u8 pada2[0x6];
} GIZMOPICKUP;

extern f32 AreaPickupScale;

typedef struct PICKUP_TYPE_SYSTEM {
    // size 0x10
    struct GIZMO_PICKUP_TYPE *types;
    u8 pad04[0xc];
} PICKUP_TYPE_SYSTEM;

extern "C" GIZMOPICKUP *GizmoPickup_InBox(struct WORLDINFO_s *world, i32 type_index, NUVEC *minimum, NUVEC *maximum);

typedef struct WORLDINFO_s {
    u8 pad00[0x51b0];
    struct GIZMOPICKUPRUNTIMESYS_s *pickup_runtime_sys; // 0x51b0
    u8 pad51b4[0x17c];
} WORLDINFO;

struct nuvec_s;
typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

extern PICKUP_TYPE_SYSTEM *GizmoPickupSys;

GIZMOPICKUP *GizmoPickup_InBox(WORLDINFO *world, i32 type_index, NUVEC *minimum, NUVEC *maximum) {
    GIZMOPICKUPRUNTIMESYS_s *runtime = world->pickup_runtime_sys;
    GIZMOPICKUP *pickup = runtime->pickups;
    GIZMO_PICKUP_TYPE *type;
    f32 radius;
    NUVEC low;
    NUVEC high;
    i32 index;
    if (pickup == NULL) {
        return NULL;
    }
    type = &GizmoPickupSys->types[type_index];
    if (type->disabled != 0) {
        return NULL;
    }
    radius = type->shadow_extent_x * AreaPickupScale;
    low.x = minimum->x - radius;
    high.x = maximum->x + radius;
    low.y = minimum->y - radius;
    high.y = maximum->y + radius;
    low.z = minimum->z - radius;
    high.z = maximum->z + radius;
    for (index = 0; index < runtime->pickup_count; ++index, ++pickup) {
        if (pickup->type_index != type_index) {
            continue;
        }
        if ((pickup->flags & GIZMOPICKUP_STATE_ENABLED) == 0) {
            continue;
        }
        if ((pickup->flags & GIZMOPICKUP_STATE_VISIBLE) == 0) {
            continue;
        }
        if ((pickup->flags & GIZMOPICKUP_STATE_COLLECTED) != 0) {
            continue;
        }
        if (low.x > pickup->position.x || pickup->position.x > high.x || low.z > pickup->position.z || pickup->position.z > high.z ||
            low.y > pickup->position.y || pickup->position.y > high.y) {
            continue;
        }
        return pickup;
    }
    return NULL;
}

extern f32 AreaPickupScale;
