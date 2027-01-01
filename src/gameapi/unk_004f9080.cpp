// from lij1 legogame/unk_00485820.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct BOLT_s;
typedef struct GIZMO_s GIZMO;
struct Unk0048acaBolt;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuvec_s;
struct GIZMOSYS_s;
typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
typedef void (*GIZMOUPDATEFN)(void *world, void *data, f32 delta_time);
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
typedef i32 (*GIZMOBOLTHITPLATFN)(void *world, void *data, struct BOLT_s *bolt, u8 *hit_flags);
typedef void (*GIZMOCLEARPROGRESSFN)(void *world, void *progress);
typedef void (*GIZMOPROGRESSFN)(void *world, void *data, void *progress);
typedef i32 (*GIZMOLOADFN)(void *world, void *data);
typedef void (*GIZMOPOSTLOADFN)(void *world, void *data);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct GIZMOFNS_s {
    u8 pad00[0x44];
    void *get_best_bolt_target_fn; // 0x44
    u8 pad48[0x28];
} GIZMOFNS;

typedef struct GIZMOTYPE_s {
    u8 pad00[0x54];
    GIZMOFNS fns; // 0x54
    u8 padc4[0x4];
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
    i32 count; // 0x0
    u8 pad04[0x4];
    GIZMOTYPE *types; // 0x8
} GIZMOTYPES;

typedef struct GIZMOSET_s {
    struct GIZMOTYPE_s *type; // 0x0
    i32 count;                // 0x4
    u8 pad08[0x10];
} GIZMOSET;

typedef struct GIZMOSYS_s {
    GIZMOSET *sets; // 0x0
    u8 pad04[0x8];
} GIZMOSYS;

struct GameObject_s;

struct GameObject_s {
    u8 pad00[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0xc];
    nuvec_s previous_velocity; // 0x74
    u8 pad80[0x15c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1c];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1; // 0x480 bit 18
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1; // Action_SetSide clears it on a side change
        };
    };

    u8 pad484[0x548];

    union {
        u32 flags9e4; // 0x9cc

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9cc bit 7, ObjOpponentStillThere
        };
    };

    u8 pad9d0[0x9a0];

    union {
        u32 flags140c; // 0x1370

        struct {
            u32 : 6;
            u32 keep_weapon_out : 1; // 0x1370 bit 6
            u32 : 4;
            u32 can_attack : 1; // 0x1370 bit 11
            u32 : 7;
            u32 predictive_aim : 1; // 0x1370 bit 19, EngageBlowup "predictive"
            u32 : 2;
            u32 respawnable : 1;        // 0x1370 bit 22
            u32 respawn_at_origin : 1;  // 0x1370 bit 23
            u32 portal_enabled : 1;     // 0x1370 bit 24, PortalGameObject
            u32 portal_update_room : 1; // 0x1370 bit 25, PortalGameObject
            u32 : 1;
            u32 catch_up_forbidden : 1; // 0x1370 bit 27
            u32 cannot_drop_in : 1;     // 0x1370 bit 28
        };
    };

    union {
        u32 flags1410; // 0x1374

        struct {
            u32 : 6;
            u32 dont_move : 1;        // 0x1374 bit 6
            u32 dont_set_stopped : 1; // 0x1374 bit 7
            u32 : 5;
            u32 doomed_take_damage : 1;     // 0x1374 bit 13
            u32 still_do_take_hit_anim : 1; // 0x1374 bit 14
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1374 bit 23, ResetPlayerAI clears it
            u32 invulnerable : 1; // 0x1374 bit 24
            u32 : 1;
            u32 not_with_party : 1; // 0x1374 bit 26
        };
    };

    union {
        u32 flags1414; // 0x1378

        struct {
            u32 : 2;
            u32 can_be_carried : 1; // 0x1378 bit 2
            u32 : 3;
            u32 no_time_based_update : 1; // 0x1378 bit 6
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1378 bit 8
            u32 : 2;
            u32 ignore_slide_terrain : 1; // 0x1378 bit 11
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1378 bit 13
            u32 use_one_at_once : 1;       // 0x1378 bit 14
            u32 : 8;
            u32 item_ignore_los : 1;           // 0x1378 bit 23
            u32 ignore_last_safe_path_pos : 1; // 0x1378 bit 24
            u32 no_idle_speed : 1;             // 0x1378 bit 25
        };
    };

    union {
        u32 flags1418; // 0x137c

        struct {
            u32 : 1;
            u32 process_when_deactivated : 1; // 0x137c bit 1
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x137c bit 5
            u32 ignore_phobia : 1;               // 0x137c bit 6
            u32 can_be_targetted_by_cable : 1;   // 0x137c bit 7
            u32 deflect_bolts : 1;               // 0x137c bit 8
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x137c bit 11
            u32 : 3;
            u32 woozy : 1; // 0x137c bit 15
            u32 : 4;
            u32 whip_disabled : 1; // 0x137c bit 20
        };
    };

    u8 pad1380[0x230];
};

struct WORLDINFO_s {
    u8 pad00[0x5330];
};

typedef nuvec_s NUVEC;
extern GIZMOTYPES *gizmotypes;
i32 ObjHitObj_Flags(GameObject_s *object);

typedef void *(*UnkGizmoBestBoltTargetFn)(GIZMOSET *set, f32 *distance, nuvec_s *target_position, nuvec_s *target_velocity, char *object,
                                          nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                                          i32 bolt_id);

extern i32 VehicleArea;

i32 FUN_004f9080(void *system_, WORLDINFO_s *world, struct GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius,
                 f32 range_squared, i32 directional, i32 planar, i32 bolt_id) {
    GIZMOSYS_s *system = (GIZMOSYS_s *)system_;
    char *object = (char *)object_;
    GIZMOTYPE *type;
    GIZMOSET *set;
    void *best = NULL;
    void *previous = NULL;
    void *target;
    f32 best_distance = 1e9f;
    f32 distance;
    nuvec_s best_position;
    nuvec_s best_velocity;
    nuvec_s previous_position;
    nuvec_s previous_velocity;
    nuvec_s target_position;
    nuvec_s target_velocity;
    i32 i;
    if (gizmotypes != NULL && system != NULL && object != NULL && (ObjHitObj_Flags((GameObject_s *)object) & 0x800) != 0) {
        type = gizmotypes->types;
        set = system->sets;
        for (i = 0; i < gizmotypes->count; ++i, ++type, ++set) {
            if (type->fns.get_best_bolt_target_fn == NULL) {
                continue;
            }
            target = ((UnkGizmoBestBoltTargetFn)type->fns.get_best_bolt_target_fn)(set, &distance, &target_position, &target_velocity,
                                                                                   object, position, direction, radius, range_squared,
                                                                                   directional, planar, bolt_id);
            if (target == NULL) {
                continue;
            }
            if (target == *(void **)(object + 0x1758)) {
                previous = target;
                previous_position = target_position;
                previous_velocity = target_velocity;
            } else if (distance < best_distance) {
                best = target;
                best_position = target_position;
                best_velocity = target_velocity;
                best_distance = distance;
            }
        }
        if (best != NULL) {
            *(nuvec_s *)(object + 0x10f0) = best_position;
            *(nuvec_s *)(object + 0x10fc) = best_velocity;
            *(u32 *)(object + 0x1288) |= 0x800;
            *(void **)(object + 0x1758) = VehicleArea != 0 ? NULL : best;
            return 1;
        }
        if (previous != NULL) {
            *(nuvec_s *)(object + 0x10f0) = previous_position;
            *(nuvec_s *)(object + 0x10fc) = previous_velocity;
            *(u32 *)(object + 0x1288) |= 0x800;
            *(void **)(object + 0x1758) = VehicleArea != 0 ? NULL : previous;
            return 1;
        }
    }
    return 0;
}

typedef i32 (*UnkGizmoBoltHitFn)(void *world, void *data, void *owner, nuvec_s *points, i32 mode, f32 radius, nuvec_s *minimum,
                                 nuvec_s *maximum, Unk0048acaBolt *bolt, i32 a, u8 *hit_flags);
