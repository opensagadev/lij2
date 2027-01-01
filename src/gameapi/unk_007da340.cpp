// from lij1 legogame/unk_00485820.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct BOLT_s;
struct BTWorld_s;
typedef struct GIZMOSET_s GIZMOSET;
struct Unk0048acaBolt;
typedef i32 NUANG;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern NUVEC v001;
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);
f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
f32 NuVecXZDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
f32 NuVecDot(NUVEC *a, NUVEC *b);
typedef i32 NUANG;
struct nuvec_s;
struct GIZMOSYS_s;

typedef struct GIZMO_s {
    void *object; // 0x0
    u8 pad04[0x4];
} GIZMO;

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
typedef void (*GIZMOUPDATEFN)(void *world, void *data, f32 delta_time);
typedef i32 (*GIZMOGETOUTPUTFN)(GIZMO *gizmo, i32 output, i32 mode);
typedef char *(*GIZMOGETOUTPUTNAMEFN)(GIZMO *gizmo, i32 output);
typedef void (*GIZMOACTIVATEFN)(GIZMO *gizmo, i32 active);
typedef i32 (*GIZMOACTIVATEREVFN)(GIZMO *gizmo, i32 reverse, i32 query);
typedef void (*GIZMOSETVISIBILITYFN)(GIZMO *gizmo, i32 visible);
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
typedef i32 (*GIZMOBOLTHITPLATFN)(void *world, void *data, struct BOLT_s *bolt, u8 *hit_flags);
typedef void (*GIZMOCLEARPROGRESSFN)(void *world, void *progress);
typedef void (*GIZMOPROGRESSFN)(void *world, void *data, void *progress);
typedef i32 (*GIZMOLOADFN)(void *world, void *data);
typedef void (*GIZMOPOSTLOADFN)(void *world, void *data);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct GIZMOSYS_s {
    u8 pad00[0x8];
    u16 flags; // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

struct GameObject_s;
extern "C" i32 FUN_007d6090(f32 dx, f32 dy);

struct GameObject_s {
    u8 pad00[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x174];
    f32 radius; // 0x1dc
    u8 pad1e0[0x13d0];
};

struct GIZMO_s;

struct WORLDINFO_s {
    u8 pad00[0x5330];
};

extern "C" WORLDINFO_s *WORLD;

static f32 FUN_007d61d0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

struct GIZFORCE_s {
    u8 pad00[0x94];
    nuvec_s position; // 0x94
    u8 pada0[0x3c];
    f32 f64; // 0xdc
    u8 pade0[0x38];

    union {
        u32 flags; // 0xa0

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
            u32 flags_lo : 2;
            u32 bit4 : 1;
            u32 in_stack : 1;
            u32 bit6 : 1;
            u32 on_screen : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 bit13 : 1;
            u32 bit14 : 1;
            u32 bit15 : 1;
            u32 bit16 : 1;
            u32 flags_17 : 4;
            u32 being_used : 1; // bit 21
        };
    };
};

struct GizForceHitSys {
    u8 pad00[0x8];
    GIZMO_s **gizmos; // 0x8
    u8 pad0c[0x6];
    u16 count; // 0x12
};

struct BoltTypeKw_s;
struct BTWorld_s;
typedef nuvec_s NUVEC;

struct BoltTypeIndy *FUN_00860550(int, struct WORLDINFO_s *);
typedef BoltTypeKw_s *(*FUN_00860550_fn)(i32 id, BTWorld_s *world);

struct GizForceBoltType {
    u8 pad00[0x58];
    u64 flags; // 0x58
    u8 pad60[0x4];
    f32 near_dist2; // 0x64
    f32 mid_dist2;  // 0x68
    u16 near_angle; // 0x6c
    u16 mid_angle;  // 0x6e
    u16 far_angle;  // 0x70
    u8 pad72[0x6];
};

struct GizForceSetRef {
    u8 pad00[0x10];
    GizForceHitSys *sys; // 0x10
};

extern nuvec_s v001;

GIZMO_s *GizForces_GetBestBoltTarget(GizForceSetRef *set, f32 *result_distance, nuvec_s *result_position, nuvec_s *result_velocity,
                                     GameObject_s *object_ptr, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared,
                                     i32 directional, i32 planar, i32 bolt_id) {
    GizForceBoltType *type = (GizForceBoltType *)((FUN_00860550_fn)FUN_00860550)(bolt_id, (BTWorld_s *)WORLD);
    GizForceHitSys *system;
    nuvec_s aim;
    nuvec_s min;
    nuvec_s max;
    f32 nearest_distance;
    GameObject_s *object;
    nuvec_s *best_position;
    nuvec_s *previous_position;
    GIZMO_s *best;
    GIZMO_s *previous;
    i32 i;
    if (set && set->sys && type) {
        nearest_distance = 1.0e9f;
        best = NULL;
        previous = NULL;
        previous_position = NULL;
        best_position = NULL;
        aim = *direction;
        min.x = position->x - radius;
        min.z = position->z - radius;
        max.x = position->x + radius;
        max.z = position->z + radius;
        if (directional && (type->flags & 0x20000)) {
            aim.y = 0.0f;
            NuVecNorm(&aim, &aim);
        }
        system = set->sys;
        object = object_ptr;
        for (i = 0; i < system->count; ++i) {
            GIZMO_s *gizmo = system->gizmos[i];
            GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
            nuvec_s *target;
            nuvec_s delta;
            f32 distance;
            f32 dot;
            u16 angle;
            if (!(force->flags & 2) || !(force->flags & 1) || (force->flags & 0x10000)) {
                continue;
            }
            target = &force->position;
            if (force->position.x < min.x || force->position.x > max.x || force->position.z < min.z || force->position.z > max.z) {
                continue;
            }
            distance = !planar ? NuVecDistSqr(target, position, &delta) : NuVecXZDistSqr(target, position, &delta);
            if (!(distance < range_squared)) {
                continue;
            }
            if (!directional) {
                NuVecRotateY(&aim, &v001, FUN_007d6090(force->position.x - position->x, force->position.z - position->z));
            }
            if (type->flags & 0x20000) {
                delta.y = 0.0f;
            }
            NuVecNorm(&delta, &delta);
            dot = NuVecDot(&delta, &aim);
            if (distance < type->near_dist2 && directional) {
                angle = type->near_angle;
            } else if (type->mid_dist2 > distance) {
                angle = type->mid_angle;
            } else {
                angle = type->far_angle;
            }
            if (!(dot > FUN_007d61d0(angle + 0x4000))) {
                continue;
            }
            if (distance < nearest_distance) {
                if (object && gizmo == *(GIZMO_s **)((u8 *)object + 0x1150)) {
                    previous = gizmo;
                    previous_position = target;
                } else {
                    nearest_distance = distance;
                    best = gizmo;
                    best_position = target;
                }
            }
        }
        if (best) {
            *result_position = *best_position;
            *result_distance = nearest_distance;
            result_velocity->x = 0.0f;
            result_velocity->y = 0.0f;
            result_velocity->z = 0.0f;
            return best;
        }
        if (previous) {
            *result_position = *previous_position;
            *result_distance = 1.0e9f;
            result_velocity->x = 0.0f;
            result_velocity->y = 0.0f;
            result_velocity->z = 0.0f;
            return previous;
        }
    }
    return NULL;
}

typedef void *(*UnkGizmoBestBoltTargetFn)(GIZMOSET *set, f32 *distance, nuvec_s *target_position, nuvec_s *target_velocity, char *object,
                                          nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                                          i32 bolt_id);

typedef i32 (*UnkGizmoBoltHitFn)(void *world, void *data, void *owner, nuvec_s *points, i32 mode, f32 radius, nuvec_s *minimum,
                                 nuvec_s *maximum, Unk0048acaBolt *bolt, i32 a, u8 *hit_flags);
