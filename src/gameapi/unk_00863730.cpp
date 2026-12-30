// from lb1 gameapi/bolts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct TechnoFlagView;
struct Unk0048acaBolt;
struct WORLDINFO_s;
struct nupad_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct TechnoFlagView;
struct Unk0048acaBolt;
struct WORLDINFO_s;
struct nupad_s;

struct nuvec_s;
struct numtx_s;
extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecMag(NUVEC *v);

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

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
void NuMtxSetRotationX(NUMTX *m, i32 a);

void AddVariableShotDebrisEffectTimed5(int, struct nuvec_s *, struct nuvec_s *, struct nuvec_s *, int, float, struct numtx_s *,
                                       struct numtx_s *, unsigned short, signed char);
typedef void (*AddVariableShotDebrisEffectTimed5_fn)(NUMTX *m, i32 a);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);

typedef struct bolt_s {
    // size 0x138
    struct BoltTypeKw_s *type;
    struct GameObject_s *owner; // 0x4
    NUMTX orientation;          // 0x8
    NUMTX effect_orientation;   // 0x48
    NUVEC position;             // 0x88
    u8 pad94[0x18];
    NUVEC direction; // 0xac
    NUVEC ray_end;   // 0xb8
    f32 scale;       // 0xc4
    f32 time;        // 0xc8
    u8 padcc[0x14];
    NUVEC velocity; // 0xe0
    u8 padec[0x20];
    f32 speed;            // 0x10c
    f32 lifetime;         // 0x110
    f32 radius;           // 0x114
    f32 collision_radius; // 0x118
    f32 ray_time;         // 0x11c
    u8 pad120[0x4];
    f32 floor_height;      // 0x124
    f32 reflection_height; // 0x128
    f32 acceleration_y;    // 0x12c
    u8 pad130[0x8];
    unsigned __int64 flags; // 0x138
    u32 hit_flags;          // 0x140
    u16 surface_x_rotation; // 0x144
    u16 surface_z_rotation; // 0x146
    i16 hit_platform;       // 0x148
    u8 active;              // 0x14a
    u8 type_id;             // 0x14b
    u8 drawn;               // 0x14c
    u8 index;               // 0x14d
    u8 pad14e[0x3];
    i8 impact_surface; // 0x151
    u8 pad152;
    NUVEC bounds_min;            // 0x153
    NUVEC bounds_max;            // 0x15f
    NUVEC hit_normal;            // 0x16b
    NUVEC dogfight_hit_position; // 0x177
    u8 pad183[0x11];
} BOLT;

typedef struct numtx_s NUMTX;

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

struct BoltTypeKw_s {
    u8 pad00[0x10];
    f32 speed;    // 0x10
    f32 duration; // 0x14
    u8 pad18[0x4];
    f32 radius;    // 0x1c
    f32 scale;     // 0x20
    f32 scaletime; // 0x24
    u8 pad28[0x8];
    i16 debris_moving[2];       // 0x30
    u16 debris_moving_count[2]; // 0x34
    u8 pad38[0x2];
    u8 damage; // 0x3a
    u8 pad3b[0x5];
    void (*fn[5])(struct bolt_s *); // 0x40
    u8 pad54[0x4];
    unsigned __int64 flags; // 0x58
    u8 pad60[0x2];
    i16 sfx_hit; // 0x62
    u8 pad64[0x10];
    nuhspecial_s obj;          // 0x74
    nuhspecial_s glow_obj;     // 0x80
    nuhspecial_s ref_obj;      // 0x8c
    nuhspecial_s ref_glow_obj; // 0x98
    nuhspecial_s shadow_obj;   // 0xa4
};

struct TERRSURFACE_s {
    u8 pad00[0x14];
    u32 flags; // 0x14
    i16 sfx;   // 0x18
    u8 pad1a[0x2];
};

extern i32 BonusArea;
extern "C" i32 IgnoreWallSplines;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

struct Unk_GameObject50 {
    u8 pad00[0x14];
    void *locator_present[1]; // 0x14
};

struct Unk_GameObject54_24 {
    u8 pad00[0x1a0];
    f32 collision_radius; // 0x1a0
    u8 pad1a4[0x60];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    };

    u8 pad208[0x8];

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    };

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    };

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 21;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    };

    u8 pad21c[0xd0];
    i8 weapon_joints[4];       // 0x2ec
    i8 weapon_shoot_joints[4]; // 0x2f0
};

struct Unk_GameObject54 {
    u8 pad00[0xc];

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
        };
    };

    u8 pad10[0x1c];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x4];
    f32 collision_radius; // 0x34
    u8 pad38[0x8];
};

struct GameObject_s {
    u8 pad00[0x8];

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    };

    u8 pad3c[0x14];
    Unk_GameObject50 *p50; // 0x50
    u8 pad54[0x8];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0xc];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1c];
    f32 scale;            // 0xa8
    f32 collision_radius; // 0xac
    u8 padb0[0xc8];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;
    nuvec_s collision_max; // 0x184
    u8 pad190[0x4c];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0x14];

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

    u8 pad200[0x20];
    f32 water_height; // 0x220
    u8 pad224[0x22];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    char b24c; // 0x24c
    u8 pad24d[0x4];
    i8 surface; // 0x251
    u8 pad252[0x2];
    u8 b254; // 0x254
    u8 pad255[0x2];
    char b257; // 0x257
    u8 pad258[0x228];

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

    u8 pad484[0x4c8];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_s external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_s launch_origin;
            nuvec_s v964; // 0x964
        };

        nuvec_s carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad970[0x60];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9];
    char character_context; // 0x9db
    u8 pad9dc[0x8];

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

    u8 pad9e8[0x144];
    nuvec_s hand_position; // 0xb2c
    u8 padb38[0x60];
    numtx_s locator_matrices[20]; // 0xb98
    u8 pad1098[0x70];
    nuvec_s attack_target_position; // 0x1108
    nuvec_s attack_target_velocity; // 0x1114
    u8 pad1120[0x648];
    GameObject_s *p1158; // 0x1768
    u8 pad176c[0x4];
    GameObject_s *coupled_trailer; // 0x1770
    u8 pad1774[0x90];

    union {
        f32 hit_cooldown[5]; // 0x11f4

        struct {
            f32 f11f4;             // 0x11f4
            f32 f11f8;             // 0x11f8
            f32 f11fc;             // 0x11fc
            f32 f1200;             // 0x1200
            f32 quick_shoot_timer; // 0x1204
        };
    };

    u8 pad1818[0x224];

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

    u8 pad1a40[0x590];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x7c];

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

    u8 pad2054[0x7];
    u8 shot_flags; // 0x205b
    u8 pad205c[0x48];
    nuvec_s aim_target;                      // 0x20a4
    nuvec_s previous_script_target_position; // 0x20b0
    u8 pad20bc[0x3c];
    GameObject_s *fire_target13b8; // 0x20f8
    u8 pad20fc[0x50];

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

    u8 pad215c[0x4];

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    u8 pad2164[0x1c];
    nuvec_s target_velocity; // 0x2180
    u8 pad218c[0x170];
    i16 platform_id; // 0x22fc
    u8 pad22fe[0x4];
    u8 b15c2; // 0x2302
    u8 pad2303[0x85];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

struct BTWorld_s {
    u8 pad00[0x2b0c];
    struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
    u8 pad2b10[0x2698];
};

extern i32 (*Bolt_HitPlatFn)(BOLT *);
extern void (*Bolt_HitCustomFn)(BOLT *, NUVEC *);
extern bolt_s Bolt[32];
struct BoltTypeKw_s;
void FindAnglesXY(NUVEC *, u16 *, u16 *);

extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);

extern "C" i32 TerrainPlatId(void);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
extern "C" void PlatOnOff(i32 index, i32 enabled);

static i32 Bolt_RayCastPrivate(BOLT *bolt, NUVEC *start, NUVEC *movement) {
    NUVEC end;
    NuVecAdd(&end, start, movement);
    GameObject_s *owner = bolt->owner;
    i32 platform = -1;
    if (owner && owner->platform_id != -1) {
        platform = owner->platform_id;
        PlatOnOff(platform, 0);
    }
    i32 hit;
    if (NewRayCastScaleYMask(start, movement, 0.0f, 1.0f, 0, 0) != 0) {
        bolt->hit_platform = (i16)TerrainPlatId();
        bolt->impact_surface = (i8)NewRayCastGetImpactTerrainType();
        NuVecAdd(&bolt->dogfight_hit_position, start, movement);
        NewRayCastGetImpactNormal(&bolt->hit_normal);
        hit = 1;
    } else {
        bolt->hit_platform = -1;
        bolt->impact_surface = -1;
        hit = 0;
    }
    if (platform != -1) {
        PlatOnOff(platform, 1);
    }
    bolt->ray_end = end;
    IgnoreWallSplines = 0;
    return hit;
}

static void Bolt_OrientationPrivate(BOLT *bolt) {
    u16 x;
    u16 y;
    FindAnglesXY(&bolt->direction, &x, &y);
    NuMtxSetRotationX(&bolt->effect_orientation, x + 0x4000);
    ((AddVariableShotDebrisEffectTimed5_fn)AddVariableShotDebrisEffectTimed5)(&bolt->effect_orientation, y);
    NuMtxSetRotationX(&bolt->orientation, x);
    ((AddVariableShotDebrisEffectTimed5_fn)AddVariableShotDebrisEffectTimed5)(&bolt->orientation, y);
}

static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed);
void Bolt_Reflect(nuvec_s *normal, nuvec_s *dir, nuvec_s *out);
void Bolt_PlayHitSfx(BOLT *bolt);
void Bolt_End(BOLT *bolt, i32 run_callback);

struct Unk5e9370Obj {
    u8 pad00[0x8];
};

struct GizForceBoltSys {
    u8 pad00[0x8];
    i32 count;                                                   // 0x8
    void (*stop_targeting)(GameObject_s *, NUVEC *, i32);        // 0xc
    void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x10
    void (*shoot_origin)(GameObject_s *, NUVEC *);               // 0x14
    i32 (*shoot_direction)(GameObject_s *, NUVEC *, struct BoltTypeKw_s *);
    u8 pad1c[0x4];
    i32 (*alternate_fire)(GameObject_s *, i32); // 0x20
};

extern struct BoltSysIndy *g_unk00ecb160;

struct BoltPart_s {
    u8 pad00[0x30];
    NUVEC position; // 0x30
    u8 pad3c[0x44];
    NUVEC velocity;      // 0x80
    NUVEC collision_min; // 0x8c
    NUVEC collision_max; // 0x98
    u8 pada4[0x40];
    f32 collision_radius; // 0xe4
    u8 pade8[0x24];
    u32 flags; // 0x10c
    u8 pad110[0x38];
    u8 active; // 0x148
    u8 pad149[0x107];
};

struct BoltPad_s {
    nupad_s *pad; // 0x00
};

struct BoltPlayerRef_s {
    u8 pad00[0x112c];
    BoltPad_s *pad112c; // 0x112c
};

void NewRumble(nupad_s *pad, f32 strength, i32 unused);
struct TERRSURFACE_s;
extern TERRSURFACE_s SurfaceTypes[32];

void FUN_00862f10(struct MagicBoltIndy *, struct nuvec_s *, struct nuvec_s *, unsigned char *);
typedef void (*FUN_00862f10_fn)(BOLT *bolt, NUVEC *incoming, NUVEC *normal, u8 *processed);

i32 FUN_00860760(Unk5e9370Obj *o);

BoltPart_s *Bolt_HitParts(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, i32 reason);

struct BoltBlowup_s {
    u8 pad00[0xa4];
    u32 flags; // 0xa4
    i16 f0a8;  // 0xa8
    u8 padaa[0x2];
};

struct BoltOwner_s {
    u8 pad00[0x112c];
    BoltPad_s *pad112c; // 0x112c
    u8 pad1130[0x28];
    i32 f1158; // 0x1158
};

extern WORLDINFO_s *WORLD;
extern i32 lb1_var_00ac7390;

i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, bolt_s *bolt_, unsigned char *hit);

GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
struct GameObject_s;

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *obj, i32 flag);

void GameCam_HitJudder(void);

static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed) {
    BoltBlowup_s *blowup;
    BoltOwner_s *owner;
    i32 found = 0;
    BoltTypeKw_s *type;
    i32 dmg;
    u32 tflags;
    i16 sfx = bolt->type->sfx_hit;

    if (sfx != (i16)0xfffe) {
        if (sfx != (i16)0xffff) {
            GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
        } else {
            GameAudio_PlaySfx(0x3b, &bolt->position, 0, 0);
        }
    }
    if ((bolt->hit_flags & 0x800) != 0 &&
        GizmoSys_BoltHitPlat((GIZMOSYS_s *)(*(void **)((u8 *)WORLD + 0x2b0c)), ((BTWorld_s *)WORLD), (bolt_s *)bolt, processed) != 0) {
        return 1;
    }
    blowup = (BoltBlowup_s *)GizmoBlowUp_FindFromPlatID((WORLDINFO_s *)WORLD, bolt->hit_platform);
    if (blowup != 0) {
        if (lb1_var_00ac7390 == 0 && blowup->f0a8 != 0) {
            return 0;
        }
        tflags = blowup->flags;
        if ((tflags & 0x8000) != 0 || ((tflags & 2) != 0 && (bolt->type->flags & 0x100000000ULL) != 0)) {
            owner = (BoltOwner_s *)bolt->owner;
            if (owner != 0 && (tflags & 0x80000) != 0 && owner->f1158 == 0) {
                return 0;
            }
            if ((tflags & 2) != 0 && (bolt->type->flags & 0x100000000ULL) == 0) {
                return 0;
            }
            type = bolt->type;
            if ((type->flags & 0x200000000ULL) != 0) {
                dmg = type->damage;
                GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 0xe, dmg, 0, 1);
            } else if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 3, dmg = type->damage, 0, 1) == 0) {
                return 1;
            }
            if (bolt->owner != 0) {
                NewRumble(*(nupad_s **)((BoltOwner_s *)bolt->owner)->pad112c, 0.4f, 0);
            }
            return 1;
        }
        found = 1;
    }
    if (((bolt->impact_surface != -1 && (SurfaceTypes[bolt->impact_surface].flags & 0x1800) != 0 && (bolt->flags & 0x100000100ULL) == 0) ||
         found != 0) &&
        (bolt->flags & 0x100) == 0) {
        GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
        ((FUN_00862f10_fn)FUN_00862f10)(bolt, &bolt->direction, &bolt->hit_normal, processed);
        owner = (BoltOwner_s *)bolt->owner;
        if (owner != 0 && (((GameObject_s *)owner)->flags1fc & 0x80) != 0) {
            NewRumble(*(nupad_s **)owner->pad112c, 0.4f, 0);
            GameCam_HitJudder();
        }
    }
    return 0;
}

i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags) {
    NUVEC *hit_points;
    i32 count;
    if (bolt->flags & 0x200) {
        hit_points = &points[1];
        count = 1;
    } else {
        hit_points = points;
        count = 3;
    }
    if (GizmoBlowUp_Hit((GameObject_s *)bolt->owner, (nuvec_s *)hit_points, count, radius, (nuvec_s *)minimum, (nuvec_s *)maximum,
                        (bolt_s *)bolt, 1, hit_flags)) {
        (*(GizForceBoltSys **)&g_unk00ecb160)->debris(bolt, points, -1, NULL, 0);
        if (bolt->owner) {
            NewRumble(*(nupad_s **)((BoltPlayerRef_s *)bolt->owner)->pad112c, 0.6f, 0);
        }
        Bolt_End(bolt, 1);
        Bolt_PlayHitSfx(bolt);
        return 1;
    }
    return 0;
}

int NuSpecialExistsFn(nuhspecial_s *sp);

struct BoltCInfo_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 VehicleArea;
extern f32 FRAMETIME;
extern nuvec_s v010;
extern nuvec_s g_unk01084150;
extern f32 g_unk009ca98c;
extern i32 g_unk0105d100;

i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, Unk0048acaBolt *bolt, nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum, f32 radius,
                     u8 *hit_flags);

u32 Techno_GetFlag25(TechnoFlagView *t);
extern "C" f32 NewRayCastGetTOFI(void);
extern "C" void NewTerrHitInfo(u8 *info);
extern "C" i32 ShadowInfo(void);
extern "C" i32 NewShadowOnPlatform(void);

int FUN_007adb60(struct CHARACTERMODEL_s *, int);
typedef void (*FUN_007adb60_fn)(i32 effect_index, nuvec_s *position, nuvec_s *momentum, nuvec_s *position_delta, i32 count, f32 duration,
                                numtx_s *emitter_orientation, numtx_s *particle_orientation, u16 render_priority, i8 timed_flags);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern "C" f32 FindReflectionNoPlatforms(nuvec_s *position);

i32 Bolt_HitGameObject(BOLT *bolt, struct BoltObj_s *object, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

i32 FUN_00863730(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

i32 FUN_00863730(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags) {
    GameObject_s *o = (GameObject_s *)Obj;
    GameObject_s *p;
    i32 i = 0;
    unsigned __int64 flag80;
    unsigned __int64 flag8000000;

    if (0 < HIGHGAMEOBJECT) {
        do {
            if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 && (u8)o->b257 == 0) {
                p = bolt->owner;
                if (o != p && (o->flags130c & 0x1c) == 0 && (p == 0 || p->p1158 == 0 || o != p->p1158)) {
                    flag80 = bolt->flags & 0x80;
                    if ((flag80 == 0 || (u8)o->b24c != 0xff || (o->p1158 != 0 && (u8)o->p1158->b24c != 0xff)) &&
                        (((BoltCInfo_s *)CInfo)[(i8)(u8)o->character_context].flags & 0x8080) == 0 && (o->flags1310 & 0x40000) == 0 &&
                        (VehicleArea == 0 || BonusArea != 0 || p == 0 || (u8)p->b24c == 0xff || (u8)o->b24c == 0xff) &&
                        (o->p54->p24->flags13c & 0x8000) == 0 && !(o->collision_max.x < minimum->x) && !(o->collision_min.x > maximum->x) &&
                        !(o->collision_max.z < minimum->z) && !(o->collision_min.z > maximum->z)) {
                        flag8000000 = bolt->flags & 0x8000000;
                        if ((flag8000000 != 0 || (!(o->collision_max.y < minimum->y) && !(o->collision_min.y > maximum->y))) &&
                            o->coupled_trailer != p && (p == 0 || p->p1158 == 0 || o != p->p1158) &&
                            (flag80 == 0 || (u8)o->b24c != 0xff || (o->p1158 != 0 && (u8)o->p1158->b24c != 0xff)) &&
                            (VehicleArea == 0 || BonusArea != 0 || p == 0 || (u8)p->b24c == 0xff || (u8)o->b24c == 0xff) &&
                            !(o->collision_max.x < minimum->x) && !(o->collision_min.x > maximum->x) &&
                            !(o->collision_max.z < minimum->z) && !(o->collision_min.z > maximum->z) &&
                            (flag8000000 != 0 || (!(o->collision_max.y < minimum->y) && !(o->collision_min.y > maximum->y)))) {
                            if (Bolt_HitGameObject(bolt, (struct BoltObj_s *)o, points, minimum, maximum, radius, hit_flags) != 0) {
                                return 1;
                            }
                        }
                    }
                }
            }
            i++;
            o++;
        } while (i < HIGHGAMEOBJECT);
    }
    return 0;
}

void Bolts_Update(BTWorld_s *world) {
    NUVEC offset;
    NUVEC points[3];
    NUVEC normal = v010;
    u8 processed[28] = {};
    BOLT *bolt = Bolt;
    for (i32 index = 0; index < 28; ++index, ++bolt) {
        if (!bolt->active || processed[index]) {
            continue;
        }
        if (bolt->owner != NULL) {
            u32 owner_flags = bolt->owner->flags1fc;
            if ((owner_flags & 1) == 0 || (owner_flags & 0x1000) == 0) {
                bolt->owner = NULL;
            }
        }
        BoltTypeKw_s *type = bolt->type;
        if ((bolt->flags & 4) == 0) {
            bolt->ray_time -= FRAMETIME;
            if (bolt->ray_time <= 0.0f) {
                NUVEC movement;
                NuVecScale(&movement, &bolt->direction, (f32)((f64)0.2f * bolt->speed));
                bolt->ray_time = 0.2f;
                if (bolt->acceleration_y != 0.0f) {
                    movement.y = (f32)((f64)0.2f * bolt->velocity.y + (f64)bolt->acceleration_y * .5 * 0.04000000283122063);
                }
                NuVecAdd(&offset, &bolt->position, &movement);
                NuVecSub(&movement, &offset, &bolt->ray_end);
                if (Bolt_RayCastPrivate(bolt, &bolt->ray_end, &movement)) {
                    u8 info[4];
                    NewRayCastGetImpactNormal(&normal);
                    NewTerrHitInfo(info);
                    bolt->lifetime = NewRayCastGetTOFI() * bolt->ray_time + bolt->time;
                    void (*ricochet_callback)(BOLT *, NUVEC *) = (void (*)(BOLT *, NUVEC *))bolt->type->fn[3];
                    if (ricochet_callback != NULL) {
                        ricochet_callback(bolt, &normal);
                    }
                }
                bolt->reflection_height = 2000000.0f;
                f32 height = GameShadow(NULL, &bolt->position, g_unk009ca98c, -1);
                if (height != 2000000.0f) {
                    if (NuSpecialExistsFn(&type->shadow_obj)) {
                        bolt->floor_height = height;
                        FindAnglesZX(&g_unk01084150, &bolt->surface_x_rotation, &bolt->surface_z_rotation);
                    }
                    u32 surface = ShadowInfo();
                    if (surface <= 31 && ((SurfaceTypes[surface].flags >> 1) & 1) != 0) {
                        bolt->reflection_height = height;
                    } else if (static_cast<f32>(NewShadowOnPlatform()) != -1.0f) {
                        bolt->reflection_height = FindReflectionNoPlatforms(&bolt->position);
                    }
                }
            }
        }
        bolt->time += FRAMETIME;
        if (type->fn[1] != NULL) {
            type->fn[1](bolt);
        }
        if (bolt->acceleration_y != 0.0f || (bolt->flags & 0x400000000) != 0) {
            bolt->velocity.y += FRAMETIME * bolt->acceleration_y;
            bolt->speed = NuVecMag(&bolt->velocity);
            NuVecNorm(&bolt->direction, &bolt->velocity);
            if (((bolt->flags >> 12) & 1) != 0) {
                Bolt_OrientationPrivate(bolt);
            }
        }
        bolt->position.x += bolt->velocity.x * FRAMETIME;
        bolt->position.y += bolt->velocity.y * FRAMETIME;
        bolt->position.z += bolt->velocity.z * FRAMETIME;
        points[1] = bolt->position;
        if (((bolt->flags >> 9) & 1) == 0) {
            offset.x = offset.y = 0.0f;
            offset.z = bolt->collision_radius + bolt->collision_radius;
            NuVecMtxRotate(&offset, &offset, &bolt->orientation);
            NuVecSub(&points[0], &bolt->position, &offset);
            NuVecAdd(&points[2], &bolt->position, &offset);
        }
        bolt->bounds_min.x = bolt->position.x - bolt->radius;
        bolt->bounds_min.y = bolt->position.y - bolt->radius;
        bolt->bounds_min.z = bolt->position.z - bolt->radius;
        bolt->bounds_max.x = bolt->position.x + bolt->radius;
        bolt->bounds_max.y = bolt->position.y + bolt->radius;
        bolt->bounds_max.z = bolt->position.z + bolt->radius;
        if (bolt->time >= bolt->lifetime) {
            i32 surface_hit = 0;
            if (bolt->impact_surface != -1) {
                NUVEC reflection;
                Bolt_Reflect(&bolt->hit_normal, &bolt->velocity, &reflection);
                NuVecScale(&reflection, &reflection, 0.2f);
                surface_hit = 1;
                if (bolt->hit_platform != -1 && bolt->impact_surface != -1 && (SurfaceTypes[bolt->impact_surface].flags & 0x1000) != 0) {
                    (*(GizForceBoltSys **)&g_unk00ecb160)->debris(bolt, points, -1, &reflection, 1);
                } else {
                    (*(GizForceBoltSys **)&g_unk00ecb160)->debris(bolt, points, -1, &reflection, 0);
                }
            } else {
                (*(GizForceBoltSys **)&g_unk00ecb160)->debris(bolt, points, -1, NULL, 0);
            }
            Bolt_End(bolt, 1);
            if ((bolt->flags & 0x10000) != 0 ||
                FUN_00863730(bolt, points, &bolt->bounds_min, &bolt->bounds_max, bolt->collision_radius, NULL) != 0) {
                continue;
            }
            i32 hit = 0;
            if ((bolt->flags & 0x13) != 0 || (bolt->owner != NULL && ((bolt->owner->flags1410 & 1) != 0 || bolt->owner->use_action == 5 ||
                                                                      Techno_GetFlag25((TechnoFlagView *)bolt->owner) != 0))) {
                if (bolt->hit_platform != -1) {
                    if (Bolt_HitPlatFn == NULL || !Bolt_HitPlatFn(bolt)) {
                        Bolt_HitPlatformPrivate(bolt, processed);
                    }
                    hit = 1;
                } else if (GizmoSys_BoltHit(world->gizmo_sys, world, (Unk0048acaBolt *)bolt, points, &bolt->bounds_min, &bolt->bounds_max,
                                            bolt->collision_radius, NULL)) {
                    hit = 1;
                } else if (Bolt_HitBlowupPrivate(bolt, points, &bolt->bounds_min, &bolt->bounds_max, bolt->collision_radius, NULL)) {
                    hit = 1;
                } else if (Bolt_HitParts(bolt, points, &bolt->bounds_min, &bolt->bounds_max, bolt->collision_radius,
                                         FUN_00860760((Unk5e9370Obj *)bolt))) {
                    hit = 1;
                }
            } else if (surface_hit && bolt->hit_platform != -1 && bolt->impact_surface != -1 &&
                       (SurfaceTypes[bolt->impact_surface].flags & 0x1000) != 0) {
                GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
                ((FUN_00862f10_fn)FUN_00862f10)(bolt, &bolt->direction, &bolt->hit_normal, processed);
            }
            if (!hit) {
                if (surface_hit && bolt->impact_surface >= 0 && bolt->impact_surface < 28 &&
                    (SurfaceTypes[bolt->impact_surface].flags & 0x800) != 0 && (bolt->flags & 0x8000) == 0) {
                    GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
                    ((FUN_00862f10_fn)FUN_00862f10)(bolt, &bolt->velocity, &bolt->hit_normal, processed);
                } else if ((bolt->flags & 0x80000) == 0) {
                    Bolt_PlayHitSfx(bolt);
                }
            }
            if ((*(GizForceBoltSys **)&g_unk00ecb160)->stop_targeting != NULL && bolt->owner != NULL &&
                (bolt->owner->flags1fc & 0x80) != 0) {
                (*(GizForceBoltSys **)&g_unk00ecb160)->stop_targeting(bolt->owner, &bolt->position, 1);
            }
        } else {
            if (Bolt_HitCustomFn != NULL) {
                Bolt_HitCustomFn(bolt, points);
            }
            for (i32 i = 0; i < 2; ++i) {
                if (type->debris_moving[i] != -1 && type->debris_moving_count[i] > 0) {
                    NUMTX matrix;
                    NuMtxSetRotationX(&matrix, -0x4000);
                    if (bolt->owner != NULL) {
                        NuMtxSetRotationX(&matrix, 0x4000);
                        ((AddVariableShotDebrisEffectTimed5_fn)AddVariableShotDebrisEffectTimed5)(&matrix, bolt->owner->movement_angle);
                        Unk_GameObject54_24 *game_character = bolt->owner->p54->p24;
                        i32 joint = game_character->weapon_shoot_joints[0];
                        if (joint == -1 || bolt->owner->p50->locator_present[joint] == NULL) {
                            joint = game_character->weapon_joints[0];
                        }
                        if ((bolt->flags & 0x80000000) != 0 && VehicleArea == 0 && joint != -1 &&
                            bolt->owner->p50->locator_present[joint] != NULL) {
                            ((FUN_007adb60_fn)FUN_007adb60)(type->debris_moving[i], (NUVEC *)&bolt->owner->locator_matrices[joint].m30,
                                                            NULL, &bolt->velocity, type->debris_moving_count[i], FRAMETIME, &matrix, NULL,
                                                            20000, 0);
                        }
                        NuMtxSetRotationX(&matrix, 0x4000);
                        ((AddVariableShotDebrisEffectTimed5_fn)AddVariableShotDebrisEffectTimed5)(&matrix, bolt->owner->movement_angle);
                    }
                    if ((bolt->flags & 0x400000000) != 0 && g_unk0105d100 != 0 && bolt->owner != NULL && bolt->owner->v964.x <= 0.0f) {
                        bolt->position.y = bolt->owner->water_height;
                    }
                    ((FUN_007adb60_fn)FUN_007adb60)(type->debris_moving[i], &bolt->position, NULL, &bolt->velocity,
                                                    type->debris_moving_count[i], FRAMETIME, &matrix, NULL, 20000, 0);
                }
            }
            if ((bolt->flags & 0x10000) != 0) {
                continue;
            }
            i32 hit = 0;
            GameObject_s *object = (GameObject_s *)Obj;
            for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
                if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) || (u8)object->b257 != 0) {
                    continue;
                }
                GameObject_s *owner = bolt->owner;
                if (object == owner || (object->flags130c & 0x1c) != 0) {
                    continue;
                }
                if (owner != NULL && owner->p1158 != NULL && object == owner->p1158) {
                    continue;
                }
                unsigned __int64 flags = bolt->flags;
                if ((flags & 0x80) != 0 && (u8)object->b24c == 0xff && (object->p1158 == NULL || (u8)object->p1158->b24c == 0xff)) {
                    continue;
                }
                if ((((BoltCInfo_s *)CInfo)[(i8)(u8)object->character_context].flags & 0x8080) != 0 || (object->flags1310 & 0x40000) != 0) {
                    continue;
                }
                if (VehicleArea != 0 && BonusArea == 0 && owner != NULL && (u8)owner->b24c != 0xff && (u8)object->b24c != 0xff) {
                    continue;
                }
                if ((object->p54->p24->flags13c & 0x8000) != 0) {
                    continue;
                }
                if (object->collision_max.x < bolt->bounds_min.x || object->collision_min.x > bolt->bounds_max.x ||
                    object->collision_max.z < bolt->bounds_min.z || object->collision_min.z > bolt->bounds_max.z) {
                    continue;
                }
                if ((flags & 0x8000000) == 0 &&
                    (object->collision_max.y < bolt->bounds_min.y || object->collision_min.y > bolt->bounds_max.y)) {
                    continue;
                }
                if (Bolt_HitGameObject(bolt, (struct BoltObj_s *)object, points, &bolt->bounds_min, &bolt->bounds_max,
                                       bolt->collision_radius, processed)) {
                    hit = 1;
                    break;
                }
            }
            if (hit) {
                continue;
            }
            if ((bolt->flags & 0x13) != 0 || (bolt->owner != NULL && ((bolt->owner->flags1410 & 1) != 0 || bolt->owner->use_action == 5))) {
                if (GizmoSys_BoltHit(world->gizmo_sys, world, (Unk0048acaBolt *)bolt, points, &bolt->bounds_min, &bolt->bounds_max,
                                     bolt->collision_radius, processed)) {
                    continue;
                }
                if (Bolt_HitBlowupPrivate(bolt, points, &bolt->bounds_min, &bolt->bounds_max, bolt->collision_radius, processed)) {
                    continue;
                }
                Bolt_HitParts(bolt, points, &bolt->bounds_min, &bolt->bounds_max, bolt->collision_radius,
                              FUN_00860760((Unk5e9370Obj *)bolt));
            }
        }
    }
}
