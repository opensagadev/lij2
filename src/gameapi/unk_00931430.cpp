// from lb1 gameapi/gizturret_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct BTWorld_s;
struct FRAME_PAD;
struct Unk_GameObject54;
struct bolt_s;
struct nupad_s;
struct BTWorld_s;
struct bolt_s;
struct nupad_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

struct GAMEPAD_s;

struct GameObject_s {
    u8 pad00[0x48];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad50[0x1c];
    char b24c; // 0x6c
    u8 pad6d[0x25];
    nuvec_s position; // 0x92
    u8 pad9e[0x216];

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad2b8[0x5a4];

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    u8 pad860[0xed0];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x34];
    GameObject_s *p1158; // 0x1768
    u8 pad176c[0x2d0];

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1a44[0x2b0];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    u8 pad1d04[0x40];
    nuvec_s target_velocity; // 0x1d44
    u8 pad1d50[0x1cc];
    GameObject_s *opponent; // 0x1f1c
    u8 pad1f20[0x14];
    i16 bolt_type; // 0x1f34
    u8 pad1f36[0x9a];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x4];
    nuvec_s velocity; // 0x1fd8
    u8 pad1fe4[0x8];
    nuvec_s collision_position; // 0x1fec
    u8 pad1ff8[0x130];
    f32 radius; // 0x2128
    u8 pad212c[0x5b];
    u8 b254; // 0x2187
};

struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

struct nuhspecial_s {
    u8 pad00[0xc];
};

struct WORLDINFO_s {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0x5290];
};

extern WORLDINFO_s *WORLD;

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);

typedef struct AREADATA_s {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
    u8 padc4[0x4];
    u8 index; // 0xc8
    u8 padc9[0x3];
} AREADATA;

typedef struct numtx_s NUMTX;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x20];
    f32 input_direction_z; // 0x2c
    f32 input_direction_x; // 0x30
    u8 pad34[0x26];

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u8 pad5c[0x4];
};

typedef struct GIZTURRET_s {
    u8 pad00[0x20];
    char *anim20;     // 0x20
    nuvec_s position; // 0x24
    nuvec_s v30;      // 0x30
    u8 pad3c[0xc];
    nuvec_s v48; // 0x48
    u8 pad54[0x38];
    char *anim1c; // 0x8c
    u8 pad90[0x10];
    nuvec_s v3c; // 0xa0
    u8 padac[0xc];
    i32 pitch;                       // 0xb8
    i32 i58;                         // 0xbc
    i32 i5c;                         // 0xc0
    i32 yaw;                         // 0xc4
    i32 i64;                         // 0xc8
    i32 i68;                         // 0xcc
    i32 i6c;                         // 0xd0
    i32 i70;                         // 0xd4
    nuvec_s v74[4];                  // 0xd8
    numtx_s mtxa4;                   // 0x108
    void *opponent;                  // 0x148
    struct GameObject_s *controller; // 0x14c
    f32 fec;                         // 0x150
    f32 ff0;                         // 0x154
    u8 pad158[0x4];
    f32 fire_cooldown; // 0x15c
    f32 ffc;           // 0x160
    f32 f100;          // 0x164
    f32 f104;          // 0x168
    u32 flags108;      // 0x16c
    u8 pad170[0x7e];
    i16 sfx126;       // 0x1ee
    i16 s128;         // 0x1f0
    i16 sfx12a;       // 0x1f2
    i8 opponent_type; // 0x1f4
    char b12d;        // 0x1f5
    u8 pad1f6[0x2];
    u8 b130; // 0x1f8
    u8 pad1f9[0x3];
    i16 s134; // 0x1fc
    u8 pad1fe[0x4];
    u16 b0 : 1;      // 0x202
    u16 active : 1;  // 0x202
    u16 visible : 1; // 0x202
    u16 b3 : 1;      // 0x202
    u16 b4 : 1;      // 0x202
    u16 b5 : 1;      // 0x202
    u16 b6 : 1;      // 0x202
    u16 b7 : 1;      // 0x202
    u16 b8 : 1;      // 0x202
    u16 b9 : 1;      // 0x202
    u16 b10 : 1;     // 0x202
    u16 b11 : 1;     // 0x202
    u16 b12 : 1;     // 0x202
    u16 b13 : 1;     // 0x202
} GIZTURRET_s;

typedef struct GIZTURRETSYS_s {
    GIZTURRET_s *turrets; // 0x0
    u8 pad04[0x4];
    u16 count; // 0x8
    u8 pad0a[0x2];
    i8 opponent_cursor; // 0xc
    u8 pad0d[0x3];
} GIZTURRETSYS_s;

struct GameObject_s;
struct nuhspecial_s;
struct BoltTypeKw_s;

struct BoltTypeIndy *FUN_00860550(int, struct WORLDINFO_s *);
typedef BoltTypeKw_s *(*FUN_00860550_fn)(i32 id, BTWorld_s *world);

extern GameObject_s *player;
nuvec_s *FUN_0066f990(nuhspecial_s *sp);

i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage);

struct BoltHitBolt {
    u8 pad00[0x4];
    GameObject_s *owner; // 0x4
    u8 pad08[0x80];
    nuvec_s position; // 0x88
    u8 pad94[0x18];
    nuvec_s direction; // 0xac
    u8 padb8[0x38];
    unsigned __int64 flags; // 0xf0
    u8 padf8[0xb];
    u8 type_id; // 0x103
    u8 pad104[0x1c];
    nuvec_s normal; // 0x120
    u8 pad12c[0x4];
};

struct BoltHitBoltType {
    u8 pad00[0x3a];
    u8 damage; // 0x3a
};

void FUN_00862f10(struct MagicBoltIndy *, struct nuvec_s *, struct nuvec_s *, unsigned char *);
typedef void (*FUN_00862f10_fn)(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *processed);

void GameCam_HitJudder(void);

void FUN_007f5260(void *);
typedef void (*FUN_007f5260_fn)(nupad_s *pad, f32 strength, i32 frames);

struct BoltHitObject {
    u8 pad00[0x1730];
    GAMEPAD_s *pad; // 0x1730
    u8 pad1734[0x8bc];
    nuvec_s collision_position; // 0x1ff0
};

struct GizTurretBoltSys {
    u8 pad00[0xc];
    void (*stop_targeting)(void *object, nuvec_s *points, i32 a); // 0xc
};

struct GizForceBoltSys;
extern struct BoltSysIndy *g_unk00ecb160;
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);
f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);

i32 GizTurrets_BoltHit(void *world, GIZTURRETSYS_s *system, BoltHitObject *object, nuvec_s *points, i32 point_count, f32 radius,
                       nuvec_s *minimum, nuvec_s *maximum, BoltHitBolt *bolt, i32 hit_type, u8 *hit_flags) {
    GIZTURRET_s *turret;
    GIZTURRET_s *best = 0;
    nuvec_s *centre;
    nuvec_s normal;
    f32 turret_radius;
    f32 distance;
    f32 best_distance = 1000000000.0f;
    i32 index;
    i32 point;
    i32 damage;
    if (system != 0) {
        turret = system->turrets;
        for (index = 0; index < system->count; ++index, ++turret) {
            if (!turret->visible || !turret->active || turret->b4 || turret->b5 || turret->anim1c == 0 || turret->b9) {
                continue;
            }
            turret_radius = NuSpecialGetOriginRadius((nuhspecial_s *)(turret->anim1c + 4));
            centre = FUN_0066f990((nuhspecial_s *)(turret->anim1c + 4));
            if (maximum->x < centre->x - turret_radius) {
                continue;
            }
            if (minimum->x > centre->x + turret_radius) {
                continue;
            }
            if (maximum->z < centre->z - turret_radius) {
                continue;
            }
            if (minimum->z > centre->z + turret_radius) {
                continue;
            }
            if (maximum->y < centre->y - turret_radius) {
                continue;
            }
            if (minimum->y > centre->y + turret_radius) {
                continue;
            }
            for (point = point_count - 1; point >= 0; --point) {
                if (SphereSphereOverlap(centre, turret_radius, &points[point], radius) != 0) {
                    distance = NuVecDistSqr(object != 0 ? &object->collision_position : &points[point], centre, 0);
                    if (distance < best_distance) {
                        best_distance = distance;
                        best = turret;
                    }
                    break;
                }
            }
        }
    }
    if (best != 0) {
        if (best->flags108 & 0x100000) {
            damage = 0;
        } else if ((best->flags108 & 0x80000) && !(bolt->flags & 0x400000000ui64)) {
            damage = 0;
        } else if (hit_type == 2 || hit_type == 7) {
            damage = -1;
        } else {
            damage = 1;
            if (bolt != 0) {
                damage = ((BoltHitBoltType *)((FUN_00860550_fn)FUN_00860550)(bolt->type_id, (BTWorld_s *)WORLD))->damage;
                if (Cheats_CheckFlags(2) && (bolt->flags & 3)) {
                    damage *= 2;
                }
            }
        }
        ((FUN_00860550_fn)FUN_00860550)(bolt->type_id, (BTWorld_s *)world);
        if (GizTurrets_Hit(world, best, &bolt->position, bolt->owner != 0 ? bolt->owner->b24c : -1, damage) != 0) {
            if (object != 0) {
                ((FUN_007f5260_fn)FUN_007f5260)(object->pad->pad, 0.4f, 0);
                GameCam_HitJudder();
            }
        } else {
            NuVecSub(&normal, &best->position, &bolt->position);
            NuVecNorm(&normal, &normal);
            ((FUN_00862f10_fn)FUN_00862f10)((bolt_s *)bolt, &bolt->direction, &normal, hit_flags);
        }
        if (((GizTurretBoltSys *)(*(GizForceBoltSys **)&g_unk00ecb160))->stop_targeting != 0) {
            ((GizTurretBoltSys *)(*(GizForceBoltSys **)&g_unk00ecb160))->stop_targeting(object, points, 1);
        }
        return 1;
    }
    return 0;
}
