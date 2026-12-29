// from lij1 legoapi/shovesys.cpp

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
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

void NuVecMtxTransform(struct nuvec_s *, struct nuvec_s *, struct numtx_s *);
typedef void (*NuVecMtxTransform_fn)(NUVEC *dst, const NUVEC *src, const struct numtx_s *matrix);

extern "C" i32 BoundingBoxToLine(NUVEC *, NUVEC *, struct numtx_s *, NUVEC *, NUVEC *, f32, NUVEC *);

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define APIOBJECT_IGNORE_SHOVE_SYSTEM 0x4 /* IgnoreShoveSystem */
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x110];
    NUVEC collision_min; // 0x178
    NUVEC collision_max; // 0x184
    u8 pad190[0x594];
    NUVEC contact_normal; // 0x724
    u8 pad730[0x18c0];
    NUVEC collision_position; // 0x1ff0
    u8 pad1ffc[0x130];
    f32 bounds_radius; // 0x212c
    u8 pad2130[0x1c];

    union { // size 0xc
        NUVEC movement_direction;

        struct {                      // size 0xc
            f32 movement_direction_x; // 0x0200
            u8 unknown_0204[4];       // 0x0204
            f32 movement_direction_z; // 0x0208
        };
    }; // 0x0200

    u8 pad2158[0x3e];
    i16 supporting_platform_id; // 0x2196
    u8 pad2198[0x1128];

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x1374
            u8 unknown_ef1;   // 0x1375
            u8 turning_flags; // 0x1376
            u8 flags_ef3;     // 0x1377
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x1374:0
            u32 alternate_variant : 1;         // 0x1374:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x1374:10
            u32 doomed_escape_take_damage : 1; // 0x1374:11
            u32 still_take_hit : 1;            // 0x1374:12
            u32 : 8;                           // 0x1374:13
            u32 character_toggled : 1;         // 0x1374:21
            u32 invulnerable : 1;              // 0x1374:22
            u32 : 5;                           // 0x1374:23
            u32 cannot_be_forced_back : 1;     // 0x1374:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x1374

    u8 pad32c4[0x19e];
    i16 excluded_platform_id; // 0x3462
    u8 pad3464[0x98];
} GAMEOBJECT;

extern "C" void NuSpecialGetBounds(nuhspecial_s *, NUVEC *, NUVEC *);
NUMTX *NuSpecialGetDrawMtx(nuhspecial_s *special);
extern "C" f32 NuFsqrt(f32 f);
extern f32 ShoveMaximumSpeed;
extern f32 ShoveMaximumPenetration;
extern f32 ShoveCollisionExpansion;

typedef struct shove_object_s {
    // size 0x18
    nuhspecial_s *special;
    NUVEC position;  // 0x4
    f32 radius;      // 0x10
    i16 platform_id; // 0x14
    u8 pad16[0x2];
} SHOVE_OBJECT;

typedef struct shove_system_s {
    // size 0x184
    SHOVE_OBJECT objects[16];
    i32 count; // 0x180
} SHOVE_SYSTEM;

extern SHOVE_SYSTEM ShoveSystem;

static f32 ShovesysFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

void ShoveSystemCheckGameObject(GAMEOBJECT *object) {
    f32 best_penetration = 0.0f;
    SHOVE_OBJECT *shove;
    i32 i;
    if (object->flags_ef0 & APIOBJECT_IGNORE_SHOVE_SYSTEM) {
        return;
    }
    for (i = 0, shove = ShoveSystem.objects; i < ShoveSystem.count; ++i, ++shove) {
        f64 reach;
        f32 delta;
        f32 absolute_x;
        f32 absolute_z;
        f32 distance;
        f32 penetration;
        f32 speed;
        NUVEC offset;
        NUMTX *matrix;
        NUVEC minimum;
        NUVEC maximum;
        NUVEC point;
        if (shove->platform_id != -1 && shove->platform_id == object->supporting_platform_id && object->contact_normal.y > 0.707f) {
            continue;
        }
        delta = object->collision_position.x - shove->position.x;
        absolute_x = ShovesysFabs(delta);
        reach = (f64)object->bounds_radius + shove->radius + ShoveCollisionExpansion;
        if (!(reach > absolute_x)) {
            continue;
        }
        delta = object->collision_position.z - shove->position.z;
        absolute_z = ShovesysFabs(delta);
        if (!(reach > absolute_z)) {
            continue;
        }
        if (!(object->collision_min.y < shove->position.y + shove->radius)) {
            continue;
        }
        matrix = NuSpecialGetDrawMtx(shove->special);
        NuSpecialGetBounds(shove->special, &minimum, &maximum);
        if (!BoundingBoxToLine(&minimum, &maximum, matrix, &object->collision_min, &object->collision_max,
                               object->bounds_radius + ShoveCollisionExpansion, &point)) {
            continue;
        }
        if (point.x == 0.0f && point.y == 0.0f && point.z == 0.0f) {
            point = object->collision_position;
        } else {
            ((NuVecMtxTransform_fn)NuVecMtxTransform)(&point, &point, matrix);
        }
        offset.x = point.x - shove->position.x;
        offset.z = point.z - shove->position.z;
        if (offset.x == 0.0f && offset.z == 0.0f) {
            object->movement_direction_x = ShoveMaximumSpeed;
            object->movement_direction_z = 0.0f;
            object->excluded_platform_id = shove->platform_id;
            return;
        }
        distance = NuFsqrt(offset.x * offset.x + offset.z * offset.z);
        penetration = shove->radius + ShoveCollisionExpansion - distance;
        if (!(penetration > best_penetration)) {
            continue;
        }
        best_penetration = penetration;
        if (penetration > ShoveMaximumPenetration) {
            penetration = ShoveMaximumPenetration;
        }
        speed = (penetration * ShoveMaximumSpeed) / ShoveMaximumPenetration;
        object->movement_direction_x = (offset.x * speed) / distance;
        object->movement_direction_z = (offset.z * speed) / distance;
        object->excluded_platform_id = shove->platform_id;
    }
}
