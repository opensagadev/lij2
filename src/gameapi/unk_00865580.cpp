// from lb1 gameapi/bolts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct AIPATHCNX_s;
struct BOLTTYPE_s;
struct Unk5e95a0;

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static f32 NuSinApprox(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

struct nuvec_s;
struct numtx_s;
extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

extern "C" struct numtx_s vumtx_identity;

static void NuMtxSetRotationYInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = NuSinApprox(a);
    m[0] = c;
    m[1] = 0.0f;
    m[2] = -s;
    m[3] = 0.0f;
    m[4] = id[4];
    m[5] = id[5];
    m[6] = id[6];
    m[7] = id[7];
    m[8] = s;
    m[9] = 0.0f;
    m[11] = 0.0f;
    m[10] = c;
    m[12] = id[12];
    m[13] = id[13];
    m[14] = id[14];
    m[15] = id[15];
}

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

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
void NuMtxPreRotateY(NUMTX *m, i32 a);
i32 FUN_00861f50(f32 dx, f32 dy);

typedef struct bolt_s {
    // size 0x138
    struct BoltTypeKw_s *type;
    u8 pad04[0x44];
    NUMTX effect_orientation; // 0x48
    NUVEC position;           // 0x88
    u8 pad94[0xc];
    NUVEC velocity;  // 0xa0
    NUVEC direction; // 0xac
    u8 padb8[0xc];
    f32 scale; // 0xc4
    f32 time;  // 0xc8
    u8 padcc[0x40];
    f32 speed;    // 0x10c
    f32 lifetime; // 0x110
    u8 pad114[0x10];
    f32 floor_height;      // 0x124
    f32 reflection_height; // 0x128
    u8 pad12c[0x4];
    unsigned __int64 flags; // 0x130
    u8 pad138[0x4];
    u16 surface_x_rotation; // 0x13c
    u16 surface_z_rotation; // 0x13e
    u8 pad140[0x2];
    u8 active;  // 0x142
    u8 type_id; // 0x143
    u8 drawn;   // 0x144
    u8 index;   // 0x145
    u8 pad146[0x42];
} BOLT;

typedef struct numtx_s NUMTX;

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);

struct nugscn_s;

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nugscn_s {
    u8 pad00[0x1d4];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCN;

i32 NuStrICmp(const char *a, const char *b);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x18];
    int buf_end; // 0x92c
    u8 pad930[0x44];
    int size; // 0x974
    u8 pad978[0xc];
} NUFPAR;

int qrand(void);
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

struct BoltTypeKw_s {
    u8 pad00[0x10];
    f32 speed;    // 0x10
    f32 duration; // 0x14
    u8 pad18[0x8];
    f32 scale;     // 0x20
    f32 scaletime; // 0x24
    u8 pad28[0x30];
    unsigned __int64 flags; // 0x58
    u8 pad60[0x14];
    nuhspecial_s obj;          // 0x74
    nuhspecial_s glow_obj;     // 0x80
    nuhspecial_s ref_obj;      // 0x8c
    nuhspecial_s ref_glow_obj; // 0x98
    nuhspecial_s shadow_obj;   // 0xa4
};

struct APIDEBRISSYS_s {
    u8 pad00[0xc];
};

extern i32 g_unk00962144;
struct AIPATH_s;

typedef struct AIPATHINFO_s {
    AIPATH_s *path; // 0x0
    u8 pad04[0x4];
    u8 direction; // 0x8
    u8 pad09[0x5];

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        u8 flags;
    };

    f32 distance; // 0x10
    u8 pad14[0xc];
} AIPATHINFO;

struct Unk_GameObject50 {
    u8 pad00[0x14];
    void *locator_present[1]; // 0x14
};

struct Unk_GameObject54_24 {
    u8 pad00[0x204];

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

    u8 pad10[0x4];
    char *file; // 0x14
    u8 pad18[0x14];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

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
    u8 pad9e[0x16a];

    union {
        struct {
            struct AIPATH_s *path;               // 0x3e8
            struct AIPATHCNX_s *path_connection; // 0x3ec
            u8 path_direction;                   // 0x3f0
            u8 pad3f1[0x3f6 - 0x3f1];
            u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        };

        AIPATHINFO path_info; // 0x3e8
    };

    u8 pad224[0x90];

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

    u8 pad2b8[0x590];
    i16 context_animation; // 0x848
    u8 pad84a[0x8];
    char character_context; // 0x852
    u8 pad853[0x9];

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

    u8 pad860[0x138];
    nuvec_s hand_position; // 0x998
    u8 pad9a4[0x6c];
    numtx_s locator_matrices[20]; // 0xa10
    u8 padf10[0x7f4];
    nuvec_s attack_target_position; // 0x1704
    u8 pad1710[0x4];
    nuvec_s attack_target_velocity; // 0x1714
    u8 pad1720[0xc4];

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

    u8 pad17f8[0x244];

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

    u8 pad1a44[0xb];
    u8 shot_flags; // 0x1a4f
    u8 pad1a50[0x1ec];
    nuvec_s aim_target;                      // 0x1c3c
    nuvec_s previous_script_target_position; // 0x1c48
    u8 pad1c54[0x48];
    GameObject_s *fire_target13b8; // 0x1c9c
    u8 pad1ca0[0x54];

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
    u8 pad1d50[0x192];
    u8 b15c2; // 0x1ee2
    u8 pad1ee3[0xa9];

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

    u8 pad1fc0[0xc];
    Unk_GameObject50 *p50; // 0x1fcc
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x4];
    nuvec_s velocity; // 0x1fd8
    u8 pad1fe4[0xc];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x1c];
    f32 scale; // 0x2018
    u8 pad201c[0x16f];
    u8 b254; // 0x218b
};

typedef struct nufpar_s NUFPAR;

struct BTWorld_s {
    u8 pad00[0x51a8];
};

typedef struct nufpcomjmp_s {
    u8 pad00[0x8];
} NUFPCOMJMP;

extern f32 BoltShootParameter;
extern BoltTypeKw_s GlobalBoltType_Default;
extern NUFPCOMJMP BoltType_ConfigKeywords[];
extern "C" nugscn_s *BT_scene;
extern i32 g_unk0105d1c0;
extern "C" BoltTypeKw_s *BT_bolttype;
extern i32 BT_gdeb_moving_count;
extern BTWorld_s *BT_worldinfo;
extern i32 g_unk0105d1a4;
extern NUVEC g_unk0105d1b4;
extern bolt_s Bolt[32];
extern i32 lb1_var_00ac9ccc;
void FUN_006238f0(NUMTX *m, i32 *a);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

static inline void BoltsMtxSetRotationXY(NUMTX *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    FUN_006238f0(m, a);
}

static void NuMtxSetRotationYInline(f32 *m, i32 a);
struct BoltTypeKw_s;
void FindAnglesXY(NUVEC *, u16 *, u16 *);
i32 NuFParGetWord(NUFPAR *parser);
struct WORLDINFO_s;
void FUN_00866250(Unk5e95a0 *obj, nuvec_s *positions, i32 mode);
extern nugscn_s *things_scene;
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);

struct GizForceBoltSys {
    BoltTypeKw_s *types; // 0x0
    u8 pad04[0x4];
    i32 count; // 0x8
    u8 pad0c[0x4];
    void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x10
    void (*shoot_origin)(GameObject_s *, NUVEC *);               // 0x14
    i32 (*shoot_direction)(GameObject_s *, NUVEC *, struct BoltTypeKw_s *);
    u8 pad1c[0x4];
    i32 (*alternate_fire)(GameObject_s *, i32); // 0x20
};

extern struct BoltSysIndy *g_unk00ecb160;

struct BTVec_s {
    i32 x, y, z;
};

struct BTObject_s {
    u8 pad00[0x80];
    BTVec_s collision_position; // 0x80
    u8 pad8c[0x28];
};

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
NUFPAR *NuFParOpen(i32 file_handle);
i32 NuFileOpen(char *path, i32 mode);
void FUN_008609a0(i32 file);
extern "C" void NuFParClose(NUFPAR *parser);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
struct APIDEBRISSYS_s;
extern APIDEBRISSYS_s *perm_debrissys;
extern u16 temp_yrot;
i32 qrand();

BOLT *Bolt_Add(struct BoltObj_s *owner, NUVEC *position, NUMTX *matrix, i32 type_id, u32 hit_flags);

void Bolt_GetShootOrigin_Default(BTObject_s *object, BTVec_s *position);

u16 Bolt_GetShootDirection_Default(BTObject_s *object, nuvec_s *direction, BOLTTYPE_s *type);

float FUN_00860720(struct GameObject_s *);
typedef f32 (*FUN_00860720_fn)(BTObject_s *object);

void BoltSys_FixUpBoltTypes(BTWorld_s *world);

void BoltSys_Init(char *path, GizForceBoltSys *system, void *buf, void *buf_end) {
    i32 file;
    i32 count;
    i32 inside;
    i32 perm_debris;
    NUFPAR *parser;

    if (system != 0) {
        (*(GizForceBoltSys **)&g_unk00ecb160) = system;
        if (system->debris == 0) {
            system->debris = (void (*)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32))FUN_00866250;
        }
        if ((*(GizForceBoltSys **)&g_unk00ecb160)->shoot_origin == 0) {
            (*(GizForceBoltSys **)&g_unk00ecb160)->shoot_origin = (void (*)(GameObject_s *, NUVEC *))Bolt_GetShootOrigin_Default;
        }
        if ((*(GizForceBoltSys **)&g_unk00ecb160)->shoot_direction == 0) {
            (*(GizForceBoltSys **)&g_unk00ecb160)->shoot_direction =
                (i32(*)(GameObject_s *, NUVEC *, struct BoltTypeKw_s *))Bolt_GetShootDirection_Default;
        }
    }
    if ((*(GizForceBoltSys **)&g_unk00ecb160) != 0) {
        file = NuFileOpen(path, 0);
        if (file != 0) {
            count = 0;
            parser = NuFParOpen(file);
            if (parser != 0) {
                while (NuFParGetLine(parser) != 0) {
                    if (NuFParGetWord(parser) != 0 && NuStrICmp("bolttype_start", parser->word_buf) == 0) {
                        count++;
                    }
                }
                NuFParClose(parser);
                if (count != 0) {
                    (*(GizForceBoltSys **)&g_unk00ecb160)->types =
                        (BoltTypeKw_s *)GameBufferAlloc((variptr_u *)buf, (variptr_u *)buf_end, count * 0xb0);
                    (*(GizForceBoltSys **)&g_unk00ecb160)->count = 0;
                    parser = NuFParOpen(file);
                    NuFParPushCom(parser, BoltType_ConfigKeywords);
                    inside = 0;
                    if (parser != 0) {
                        while (NuFParGetLine(parser) != 0) {
                            if (NuFParGetWord(parser) != 0) {
                                if (inside != 0) {
                                    if (NuStrICmp(parser->word_buf, "bolttype_end") == 0) {
                                        inside = 0;
                                        if (NuStrICmp((char *)BT_bolttype, "null") != 0) {
                                            (*(GizForceBoltSys **)&g_unk00ecb160)->count++;
                                        }
                                    } else {
                                        NuFParInterpretWord(parser);
                                    }
                                } else if (NuStrICmp(parser->word_buf, "bolttype_start") == 0) {
                                    inside = 1;
                                    perm_debris = (i32)perm_debrissys;
                                    BT_worldinfo = 0;
                                    BT_scene = things_scene;
                                    BT_bolttype =
                                        &(*(GizForceBoltSys **)&g_unk00ecb160)->types[(*(GizForceBoltSys **)&g_unk00ecb160)->count];
                                    g_unk0105d1a4 = perm_debris;
                                    *BT_bolttype = GlobalBoltType_Default;
                                    BT_gdeb_moving_count = 0;
                                }
                            }
                        }
                        NuFParClose(parser);
                    }
                }
            }
            FUN_008609a0(file);
        }
        BoltSys_FixUpBoltTypes(0);
    }
}

extern WORLDINFO_s *WORLD;
struct GameObject_s;
extern u16 temp_xrot;

extern "C" void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity, f32 speed, NUVEC *out, NUVEC *extra);

struct BoltCtxEntry_s {
    u32 id;    // 0x0
    u32 flags; // 0x4
};

struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
extern f32 FRAMETIME;

void Bolt_Shoot(GameObject_s *object, i32 type_id, i32 fire_flags) {
    i32 bolts[5];
    i32 bolt_count = 0;
    i32 used_locator = 0;
    u32 used_locators = 0;
    BoltTypeKw_s *type = BoltType_FindByID(type_id, ((BTWorld_s *)WORLD));
    i32 sound_count = 0;
    unsigned __int64 flags = type->flags;
    f32 speed = type->speed;
    f32 duration = type->duration;
    NUVEC aimed_position;
    NUVEC adjusted_position;
    NUVEC delta;
    NUVEC target_velocity;
    NUVEC origin;
    NUVEC direction;
    NUVEC *target_position;
    NUVEC *intercept_position;
    NUVEC *velocity;
    f32 target_distance;
    i16 sounds[8];
    NUVEC sound_positions[8];
    i32 index;
    u16 heading;

    if (object->flags1fc & 0x80) {
        flags |= 0x20;
        if ((u8)object->b24c == 0) {
            flags |= 1;
        } else if ((u8)object->b24c == 1) {
            flags |= 2;
        }
    }
    if (object->flags1410 & 0x80) {
        flags |= 0x40;
    }
    aimed_position = object->attack_target_position;
    (*(GizForceBoltSys **)&g_unk00ecb160)->shoot_origin(object, &origin);
    heading = (*(GizForceBoltSys **)&g_unk00ecb160)->shoot_direction(object, &direction, type);
    if ((i8)(u8)object->character_context != -1 && (u16)object->context_animation != 0xffff) {
        u32 anim_flags = ((BoltCtxEntry_s *)APIActionInfo)[(i16)(u16)object->context_animation].flags;
        if (anim_flags & 0x4000) {
            heading += 0x4000;
        } else if (anim_flags & 0x2000) {
            heading += 0xc000;
        } else if (anim_flags & 0x8000) {
            heading += 0x8000;
        }
    }
    if (object->flags130c & 0x800) {
        if ((object->flags140c & 0x80000) == 0 && object->fire_target13b8 == NULL && (u8)object->b24c != 0xff &&
            (object->attack_target_velocity.x != 0.0f || object->attack_target_velocity.y != 0.0f ||
             object->attack_target_velocity.z != 0.0f)) {
            target_distance = duration * speed;
            NuVecSub(&adjusted_position, &aimed_position, &origin);
            NuVecNorm(&adjusted_position, &adjusted_position);
            NuVecScale(&adjusted_position, &adjusted_position, target_distance);
            NuVecAdd(&aimed_position, &origin, &adjusted_position);
        } else {
            target_distance = NuVecDist(&origin, &aimed_position, NULL);
        }
    } else {
        target_distance = 0.0f;
    }
    target_position = NULL;
    intercept_position = NULL;
    velocity = NULL;
    if (object->flags140c & 0x80000) {
        target_position = intercept_position = &object->aim_target;
        if ((object->flags140c & 0x100000) == 0 && (object->flags140c & 0x200000)) {
            NuVecSub(&target_velocity, &object->aim_target, &object->previous_script_target_position);
            NuVecScale(&target_velocity, &target_velocity, 1.0f / FRAMETIME);
            velocity = &target_velocity;
        }
    } else if (object->fire_target13b8 != NULL) {
        GameObject_s *target = object->fire_target13b8;
        intercept_position = &target->collision_position;
        velocity = &target->velocity;
        if ((object->p54->model_flags & 0x2000) == 0 && (object->flags1f8 & 1)) {
            adjusted_position = target->collision_position;
            adjusted_position.y += ((FUN_00860720_fn)FUN_00860720)((BTObject_s *)target);
            target_position = &adjusted_position;
        } else {
            target_position = &target->collision_position;
        }
    } else if (object->flags130c & 0x800) {
        target_position = intercept_position = &aimed_position;
    }
    for (index = 0; index < 5; ++index) {
        NUVEC *shot_position;
        NUMTX matrix;
        BOLT *bolt;
        i32 locator;
        if ((fire_flags == 1 && index == 1) || (fire_flags == 2 && index == 0) || index == -1) {
            continue;
        }
        if ((*(GizForceBoltSys **)&g_unk00ecb160)->alternate_fire != NULL &&
            (*(GizForceBoltSys **)&g_unk00ecb160)->alternate_fire(object, index) == 0) {
            continue;
        }
        locator = -1;
        if (index == 4) {
            if (used_locator != 0) {
                break;
            }
            shot_position = &origin;
        } else {
            if (object->b254 == 0) {
                continue;
            }
            if (g_unk00962144 != 0 && (object->p54->p24->flags148 & 0x80000000) != 0x80000000 && (object->p54->model_flags & 0x2000) == 0 &&
                (object->p54->p24->flags13c & 0x800) == 0) {
                if (index != 0 && (fire_flags != 2 || used_locator != 0)) {
                    continue;
                }
                shot_position = &object->hand_position;
                used_locator = 1;
            } else {
                locator = object->p54->p24->weapon_shoot_joints[index];
                if (locator == -1 || object->p50->locator_present[locator] == NULL) {
                    locator = object->p54->p24->weapon_joints[index];
                }
                if (locator == -1 || object->p50->locator_present[locator] == NULL) {
                    continue;
                }
                if (used_locators & (1 << locator)) {
                    continue;
                }
                shot_position = (NUVEC *)&object->locator_matrices[locator].m30;
                used_locators |= 1 << locator;
                used_locator = 1;
            }
            if (shot_position == NULL) {
                continue;
            }
        }
        if ((flags & 0x600000) != 0) {
            u16 pitch;
            if ((flags & 0x40000000) != 0 && (object->flags1fc & 0x80) == 0 && object->fire_target13b8 != NULL) {
                f32 distance = NuVecXZDist(&object->fire_target13b8->collision_position, &object->collision_position, NULL);
                f32 degrees;
                if (distance > 2.0f) {
                    distance = 2.0f;
                }
                degrees = (flags & 0x200000) != 0 ? -10.0f : -20.0f;
                degrees = degrees * distance * 0.5;
                pitch = (u16)(i32)(((f64)degrees * 65536.0) / 360.0);
            } else {
                pitch = (flags & 0x200000) != 0 ? 0xf8e4 : 0xf1c8;
            }
            if (target_position != NULL) {
                heading = (u16)FUN_00861f50(target_position->x - shot_position->x, target_position->z - shot_position->z);
            }
            BoltsMtxSetRotationXY(&matrix, pitch, (u16)heading);
        } else if (target_position != NULL) {
            if (velocity != NULL && (object->flags140c & 0x200000)) {
                CalculateInterceptVector(shot_position, intercept_position, velocity, speed, &delta, NULL);
            } else {
                NuVecSub(&delta, target_position, shot_position);
            }
            FindAnglesXY(&delta, NULL, NULL);
            BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
        } else if (flags & 0x800000000ULL) {
            locator = object->p54->p24->weapon_shoot_joints[index];
            if (locator != -1 && object->p50->locator_present[locator] != NULL) {
                matrix = object->locator_matrices[locator];
                NuMtxPreRotateY(&matrix, 0x8000);
            } else {
                NuMtxSetRotationYInline((f32 *)&matrix, heading);
            }
        } else if (object->b15c2 == 4) {
            FindAnglesXY(&direction, NULL, NULL);
            BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
        } else {
            NuMtxSetRotationYInline((f32 *)&matrix, heading);
        }
        lb1_var_00ac9ccc = 1;
        bolt = Bolt_Add((struct BoltObj_s *)object, shot_position, &matrix, type_id, 0);
        if (bolt != NULL) {
            bolts[bolt_count++] = bolt->index;
        }
        if (g_unk0105d1c0 != -1 && sound_count < 8) {
            sounds[sound_count] = (i16)g_unk0105d1c0;
            sound_positions[sound_count++] = g_unk0105d1b4;
        }
        if ((type->flags & 0x2000000000ULL) != 0 && locator != -1) {
            object->hit_cooldown[index] = BoltShootParameter;
        }
    }
    object->shot_flags |= 1;
    if (sound_count > 0) {
        i32 sound = sound_count > 1 ? qrand() / (0xffff / sound_count + 1) : 0;
        GameAudio_PlaySfxById(sounds[sound], &sound_positions[sound], 0, 0);
    }
    if ((object->flags130c & 0x800) != 0 && bolt_count > 1) {
        for (index = 0; index < bolt_count; ++index) {
            BOLT *bolt = &Bolt[bolts[index]];
            f32 distance = bolt->speed * bolt->lifetime;
            f32 factor = NuFdiv(target_distance, distance);
            f32 lifetime = factor * type->duration;
            if (bolt->lifetime > lifetime) {
                bolt->lifetime = lifetime;
            }
        }
    }
}
