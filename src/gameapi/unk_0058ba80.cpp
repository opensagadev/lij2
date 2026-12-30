// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct Unk_GameObject50_0c;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;

struct SPLINEPOS_s {
    u8 pad00[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[0x4];
};

struct GAMEPAD_s;

struct Unk_GameObject50 {
    u8 pad00[0xc];

    union {
        Unk_GameObject50_0c *p0c; // 0x0c
        i32 *animations;          // 0x0c, indexed by animation, 0 = none
    };

    u8 pad10[0x8];
};

struct Unk_GameObject54_24 {
    u8 pad00[0x178];
    f32 gravity; // 0x178
    u8 pad17c[0x20];
    f32 jump_hold_duration; // 0x19c
    u8 pad1a0[0x64];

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

    u8 pad21c[0x116];

    union {
        u8 hover_fall_mode; // 0x22b
        i8 b22b;
    };

    u8 pad333;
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
    u8 pad30[0x10];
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

    u8 pad3c[0x2];
    i16 animation_index; // 0x3e
    u8 pad40[0x10];
    Unk_GameObject50 *p50; // 0x50
    u8 pad54[0x8];
    nuvec_s position; // 0x5c
    u8 pad68[0x5];
    i8 ground_flags; // 0x6d
    u8 pad6e[0x7ea];
    u8 action_movement_state; // 0x858
    u8 pad859[0x1017];
    f32 fall_recovery_timer; // 0x1870
    u8 pad1874[0x14];
    f32 fall_hover_height; // 0x1888
    u8 pad188c[0x1c4];
    u8 jump_variant_state; // 0x1a50
    u8 pad1a51[0x417];
    f32 hover_height_override; // 0x1e68
    u8 pad1e6c[0x164];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x4];
    nuvec_s velocity;           // 0x1fd8
    nuvec_s previous_velocity;  // 0x1fe4
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x1c];
    f32 scale; // 0x2018
    u8 pad201c[0xe4];
    nuvec_s upper_position;   // 0x2100
    nuvec_s lower_position;   // 0x210c
    nuvec_s collision_origin; // 0x2118
    u8 pad2124[0x2c];
    f32 height; // 0x2150
    u8 pad2154[0xc];
    f32 water_height; // 0x2160
    u8 pad2164[0x4];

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

    u8 pad2170[0x18];
    i8 surface; // 0x2188
    u8 pad2189[0x2];
    u8 b254;  // 0x218b
    f32 f21c; // 0x218c
    u8 pad2190[0x2c];
    char b24c; // 0x21bc
    u8 pad21bd[0x2];
    i8 ground_layer; // 0x21bf
    u8 pad21c0[0x1f7];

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

    u8 pad23bb[0x424];
    nuvec_s contact_position; // 0x27df
    u8 pad27eb[0xd4];
    f32 f988;          // 0x28bf
    f32 context_timer; // 0x28c3
    u8 pad28c7[0x18];
    GameObject_s *force_target; // 0x28df
    u8 pad28e3[0x24];
    i16 context_animation; // 0x2907
    u8 pad2909[0x7];
    u8 context_phase; // 0x2910
    u8 pad2911;
    char character_context; // 0x2912
    u8 pad2913[0x8];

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

    u8 pad291f[0x744];
    GAMEPAD_s *p112c; // 0x3063
    u8 pad3067[0x28];
    GameObject_s *p1158; // 0x308f
    u8 pad3093[0x4];
    GameObject_s *coupled_trailer; // 0x3097
    i32 i1164;                     // 0x309b
    u8 pad309f[0xa8];
    f32 jump_variant_timer; // 0x3147
    u8 pad314b[0x10];
    f32 terrain_origin_floor_offset; // 0x315b
    u8 pad315f[0x54];
    f32 f127c; // 0x31b3
    u8 pad31b7[0x8c];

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

    u8 pad324b[0x68];

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    };

    u8 pad32d3[0x70];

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

    u8 pad3353[0x24];
    nuvec_s target_velocity; // 0x3377
    nuvec_s surface_normal;  // 0x3383
    u8 pad338f[0xcc];
    f32 bottom1524; // 0x345b
    f32 top1528;    // 0x345f
    u8 pad3463[0x44];
    f32 fall_acceleration_timer; // 0x34a7
    u8 pad34ab[0x3c];
    i16 character_id; // 0x34e7
    u8 pad34e9[0xe];
    u8 contact_count; // 0x34f7
    u8 pad34f8;
    u8 b15c2; // 0x34f9
    u8 pad34fa[0x31];
    void *p15f4; // 0x352b
    u8 pad352f[0x51];
};

struct nuvec_s;

struct TERRSURFACE_s {
    u8 pad00[0x14];
    u32 flags; // 0x14
    u8 pad18[0x4];
};

#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)
extern i16 lb1_var_009618d0;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

typedef struct nuvec_s NUVEC;

struct GAMEPAD_s {
    u8 pad00[0x4];
    u32 buttons_held; // 0x4
    u8 pad08[0x52];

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

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;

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

extern i32 g_unk00ec6f18;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern WORLDINFO_s *WORLD;
extern CHARCONTEXTINFO *CInfo;
extern f32 g_unk00e0b77c;
extern f32 g_unk00e0b780;
extern f32 g_unk00f107e8;
extern f32 lb1_var_009cb0bc;
extern i32 lb1_var_009cb0c0;
struct WORLDINFO_s;
static f32 NuSinApprox(i32 angle);
extern i32 VehicleArea;
#define ACTION_FALL 5
#define ACTION_FALL2 40
#define ACTION_FALL3 75
#define ACTION_FALL4 76
#define ACTION_EXTRA_FALL 116

static i32 IsAFallAnim(i32 animation) {
    if (animation == ACTION_FALL) {
        return 1;
    }
    if (animation == ACTION_FALL2) {
        return 1;
    }
    if (animation == ACTION_FALL3) {
        return 1;
    }
    if (animation == ACTION_FALL4) {
        return 1;
    }
    return animation == ACTION_EXTRA_FALL;
}

extern "C" f32 VehicleTurnOrLoopOffset(GameObject_s *o);
f32 FUN_00574310(GameObject_s *obj, f32 *out);
extern i16 lb1_var_00961a88;
extern f32 FRAMETIME;
extern TIMER g_unk0105857c;
extern u32 g_unk00ec63c0;
f32 SeekValF(f32 current, f32 target, f32 rate);
extern u16 id_JOKERCOPTER;
extern u16 id_CLOWNWALKERP2;
struct GravityLevel;

struct Unk4cd9a0World {
    u8 pad00[0x12c];
    GravityLevel *level; // 0x12c
    u8 pad130[0x29d8];
};

extern i16 id_PENGUIN;
i32 Unk_00920730(char *obj);
extern GravityLevel *lb1_var_009ca80c;
extern GravityLevel *lb1_var_009ca810;
extern GravityLevel *lb1_var_009ca878;
extern GravityLevel *lb1_var_009ca85c;
extern GravityLevel *lb1_var_009ca860;
extern GravityLevel *lb1_var_009ca864;
extern u16 id_MANBAT;
extern u16 id_KILLERMOTH;
extern u16 id_CLOWNWALKER;
struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern f32 g_unk00ecac70;
f32 NuSinApprox(i32 angle);
i32 lb1_fn_009cf408(void);
bool IsByte9e1NotEight(struct Byte9e1View *p);

struct GravityLevel {
    u8 pad00[0x64];
    u32 flags; // 0x64
};

void ApplyGravity(void *obj, f32 *gravity, f32 hover_height, f32 seek_rate, f32 *ground_height) {
    GameObject_s *object = (GameObject_s *)obj;
    GameObject_s *target;
    f32 acceleration;
    f32 target_ground_height;
    f32 target_velocity;
    f32 floor_height;
    f32 offset;
    f32 middle;
    f32 origin_height;
    f32 previous_velocity;
    f32 duration;
    u32 flags;
    i32 special = 0;
    i32 hover_mode = 0;
    i32 hold_jump;

    f32 extra_hover_offset = lb1_var_009cb0bc;
    lb1_var_009cb0bc = 0.0f;
    if ((u16)object->character_id == (u16)id_PENGUIN && ((Unk4cd9a0World *)WORLD)->level == lb1_var_009ca80c && (u8)object->b24c == 0xff &&
        object->character_context == 0x4f) {
        special = 1;
        hover_height = 1.0f;
    } else if ((u16)object->character_id == id_MANBAT && ((Unk4cd9a0World *)WORLD)->level == lb1_var_009ca810 && (u8)object->b24c == 0xff &&
               object->character_context == 0x4f) {
        special = 1;
        hover_height = 1.4f;
    } else if ((u16)object->character_id == id_KILLERMOTH && ((Unk4cd9a0World *)WORLD)->level == lb1_var_009ca878 &&
               (u8)object->b24c == 0xff && object->character_context == 0x4f) {
        if (lb1_fn_009cf408() == 1) {
            special = 1;
            hover_height = 1.5f;
        }
    }
    if ((object->p54->p24->flags14c & 0x2000) != 0 && object->surface >= 0 && object->surface < 0x20 &&
        (((u32(*)[7])ClimbTypes)[object->surface][0] & 0x200) != 0) {
        hover_height = 0.1f;
    }
    if ((u16)object->character_id == (u16)id_CLOWNWALKERP2 && object->i1164 == 2 &&
        (u16)object->coupled_trailer->character_id == id_CLOWNWALKER) {
        return;
    }
    if (object->movement_spline != 0 || (object->flags1fc & 0x20) != 0 || object->p15f4 != 0) {
        return;
    }
    if (special == 0 && (CInfo[object->character_context].flags & 0x400) != 0 &&
        (object->character_context != 0x44 ||
         (((*(u16 *)&lb1_var_00961a88) == 0xffff || (u16)object->context_animation != (*(u16 *)&lb1_var_00961a88)) &&
          ((u16)lb1_var_009618d0 == 0xffff || (u16)object->context_animation != (u16)lb1_var_009618d0)))) {
        return;
    }
    if (object->character_context == 0x5f && (object->context_variant_flags & 0x200) != 0) {
        return;
    }
    if (object->character_context == 0x62 && !((i32(*)(void *))IsByte9e1NotEight)(object)) {
        return;
    }
    if (object->character_context == 0x4b) {
        if (!Unk_00920730((char *)object)) {
            return;
        }
        if (g_unk00ec6f18 != -1 && (object->character_context == g_unk00ec6f18 || (object->flags1418 & 0x4000) != 0)) {
            return;
        }
        acceleration = -1.0f;
        gravity = &acceleration;
    } else if (object->f127c > 0.0f && Unk_00920730((char *)object)) {
        if (object->f127c >= 0.3f && object->character_context == -1 && (object->p112c->buttons_held & g_unk00ec63c0) != 0 &&
            (object->p54->p24->flags144 & 0x10) == 0) {
            return;
        }
        if ((u8)object->ground_flags == 0 && object->velocity.y < 0.0f) {
            if (object->velocity.y < -1.0f) {
                object->velocity.y = -1.0f;
            }
            acceleration = -1.0f;
            gravity = &acceleration;
        }
    }
    flags = object->flags1fc;
    if ((flags & 4) != 0 || (object->b1410 & 8) != 0 || object->character_context == 0x2c) {
        return;
    }
    if ((object->flags130c & 0x20) != 0 ||
        ((object->p54->model_flags & 0x2000) == 0 && (object->character_context == 0x23 || object->character_context == 0x24))) {
        object->velocity.y = 0.0f;
        return;
    }
    if ((((Unk4cd9a0World *)WORLD)->level->flags & 0x40000) != 0 && gravity == NULL && !object->p54->p24->gravity) {
        return;
    }
    if (object->b15c2 == 4) {
        return;
    }

    if (object->character_context == 0x22) {
        hover_height = g_unk00f107e8;
        seek_rate = 8.0f;
    } else if (object->character_context == 0x42) {
        hover_height = g_unk00e0b780;
        seek_rate = 8.0f;
    } else if (object->character_context == 0x1c && object->force_target != NULL &&
               ((object->force_target->flags130c & 0x80) != 0 || (object->force_target->flags130c & 0x100) != 0)) {
        target = object->force_target;
        if (target->context_phase == 1) {
            return;
        }
        if ((target->flags130c & 0x400) == 0 && ((target->flags130c & 0x100) == 0 || (object->p54->p24->flags13c & 0x4000) == 0)) {
            target_ground_height = target->lower_position.y;
            ground_height = &target_ground_height;
            hover_height = (target->upper_position.y - target->lower_position.y) * 0.0;
            seek_rate = 8.0f;
        }
    } else if (object->character_context == 0x5d && object->f988 != 1.0e9 && object->context_phase != 2) {
        target_velocity = (object->position.y - object->f988) * object->p54->p24->gravity * 0.333f;
        object->velocity.y = SeekValF(object->velocity.y, target_velocity, 8.0f);
        goto done;
    }

    if (object->hover_height_override != 1.0e9) {
        hover_height = object->hover_height_override;
    }
    if (hover_height != 0.0f && object->fall_recovery_timer > 0.0f) {
        if ((i8)object->p54->p24->hover_fall_mode == 2 && (flags & 0x80) != 0) {
            if (object->fall_recovery_timer > 0.0f && object->fall_hover_height != 2.0e6) {
                hover_mode = 2;
                if (object->fall_recovery_timer >= 0.6f) {
                    object->fall_hover_height = object->fall_hover_height - FRAMETIME * 3.0;
                }
            }
        } else {
            hover_height = hover_height - object->fall_recovery_timer * 0.5;
        }
    }
    if (object->character_context != 0x33) {
        if (((u8)object->ground_flags & 1) != 0 && object->contact_count == 0 && !object->velocity.y &&
            object->surface_normal.y > NuSinApprox(0x438e)) {
            object->ground_flags &= ~1;
        }
        if (!hover_height && ((u8)object->ground_flags & 1) != 0) {
            object->velocity.y = 0.0f;
            return;
        }
    }

    hold_jump = 0;
    if (gravity != NULL) {
        acceleration = *gravity;
    } else {
        if (object->f21c != 2.0e6 && hover_height != 0.0f) {
            if (object->character_context == 0x2b) {
                goto default_gravity;
            }
            if (hover_mode == 2) {
                object->terrain_origin_floor_offset = 0.0f;
                target_velocity = (object->position.y - object->fall_hover_height) * object->p54->p24->gravity * 0.333f;
                object->velocity.y = SeekValF(object->velocity.y, target_velocity, seek_rate);
                return;
            }
            if (((u8)object->ground_layer == 7 || (u8)object->ground_layer == 0x10) &&
                (VehicleArea != 0 || (object->p54->p24->flags13c & 0x40) == 0 || object->p1158 != 0)) {
                if ((u16)object->character_id == (*(u16 *)(i16 *)&id_JOKERCOPTER) && ((Unk4cd9a0World *)WORLD)->level == lb1_var_009ca85c &&
                    (u8)object->b24c == 0xff) {
                    object->water_height = 14.0f;
                }
                if ((u16)object->character_id == (*(u16 *)(i16 *)&id_JOKERCOPTER) && ((Unk4cd9a0World *)WORLD)->level == lb1_var_009ca860 &&
                    (u8)object->b24c == 0xff) {
                    object->water_height = 20.0f;
                }
                if ((u16)object->character_id == (*(u16 *)(i16 *)&id_JOKERCOPTER) && ((Unk4cd9a0World *)WORLD)->level == lb1_var_009ca864 &&
                    (u8)object->b24c == 0xff) {
                    object->water_height = 40.0f;
                }
                FUN_00574310((GameObject_s *)object, &target_velocity);
                floor_height = object->water_height + target_velocity;
                if (object->hover_height_override != 1.0e9) {
                    floor_height = object->hover_height_override + floor_height;
                }
                floor_height += VehicleTurnOrLoopOffset((GameObject_s *)object);
                if (object->b254 != 0 || FRAMETIME < 0.016666668f) {
                    target_velocity = (object->collision_position.y - floor_height) * object->p54->p24->gravity * 0.333f;
                } else {
                    target_velocity = (object->collision_position.y - floor_height) * object->p54->p24->gravity / (FRAMETIME * 180.0);
                }
                object->velocity.y = SeekValF(object->velocity.y, target_velocity, seek_rate);
                return;
            }
            floor_height = ground_height != NULL && *ground_height != 2.0e6 ? *ground_height : object->f21c;
            if (object->water_height != 2.0e6 && object->water_height > floor_height && (u8)object->ground_layer != 5 &&
                (u8)object->ground_layer != 7 && (u8)object->ground_layer != 0x10) {
                floor_height = object->water_height;
            }
            floor_height += extra_hover_offset;
            offset = VehicleTurnOrLoopOffset((GameObject_s *)object);
            floor_height += offset;
            hover_height += offset;
            origin_height = object->collision_origin.y;
            if ((object->p54->p24->flags144 & 0x20000) != 0 || !(g_unk0105857c.time_elapsed >= 1.0f) ||
                !((f32)(hover_height * 5.0) + floor_height < origin_height)) {
                object->terrain_origin_floor_offset = hover_height;
                acceleration = object->p54->p24->gravity;
                if (object->b254 != 0 || FRAMETIME < 0.016666668f) {
                    target_velocity = (origin_height - (floor_height + hover_height)) * acceleration * 0.333f;
                } else {
                    target_velocity = (origin_height - (floor_height + hover_height)) * acceleration / (FRAMETIME * 180.0);
                }
                object->velocity.y = SeekValF(object->velocity.y, target_velocity, seek_rate);
                return;
            }
            goto default_gravity;
        }

        if (object->character_context == 0 && object->action_movement_state == 4) {
            acceleration = g_unk00ecac70;
            goto check_fall;
        }
        if (object->character_context == 0 && object->action_movement_state == 5) {
            i32 released = 0;
            if (object->surface == 0x1a) {
                object->jump_variant_state = 3;
                released = 1;
            }
            if (released || (object->p112c->buttons_held & g_unk00ec63c0) == 0) {
                if (object->jump_variant_state == 2) {
                    object->jump_variant_state = 3;
                }
                object->jump_variant_timer = 0.0f;
            } else if (object->jump_variant_state == 3) {
                acceleration = -1.0f;
                goto check_fall;
            } else if (object->jump_variant_state == 2) {
                object->velocity.y = 0.0f;
                return;
            } else {
                hold_jump = 1;
            }
        }
    default_gravity:
        if ((object->flags1418 & 0x20000) != 0 && object->contact_count == 1) {
            acceleration = object->p54->p24->gravity * 3.0;
        } else {
            acceleration = object->p54->p24->gravity;
        }
        if (object->character_context == 0x2b) {
            if (object->action_movement_state == 3) {
                acceleration = -acceleration;
            } else if (object->action_movement_state == 2) {
                acceleration = g_unk00e0b77c;
            } else if (object->action_movement_state == 4) {
                acceleration = -2.0f;
            }
        } else if (VehicleArea != 0 && object->character_context == 0x70 && (object->context_variant_flags & 0x200) != 0 &&
                   object->context_timer >= 2.0f) {
            f32 scale = object->context_timer - 2.0 + 1.0;
            if (scale > 5.0f) {
                scale = 5.0f;
            }
            acceleration = scale * acceleration;
        }
    check_fall:
        if (((u8)object->ground_flags == 0 && object->contact_count != 0 &&
             object->contact_position.y < (middle = (object->position.y - object->bottom1524 * object->scale) +
                                                    (object->top1528 - object->bottom1524) * 0.5 * object->scale) &&
             object->anim_blending == 0 && object->p50->animations[object->animation_index] != NULL &&
             IsAFallAnim(object->animation_index) != 0) ||
            object->fall_acceleration_timer > 0.0f) {
            acceleration += acceleration;
            if (acceleration > -5.0f) {
                acceleration = -5.0f;
            }
        }
    }
    previous_velocity = object->velocity.y;
    if ((u8)object->ground_flags == 0 || (u8)object->ground_flags == 2) {
        object->velocity.y = FRAMETIME * acceleration + object->velocity.y;
    }
    if (object->character_context == 0x2b) {
        if (object->action_movement_state == 3) {
            if (object->velocity.y < (f64)0.1f) {
                object->velocity.y = 0.1f;
            }
        } else if (object->velocity.y > (f64)-0.1f) {
            object->velocity.y = -0.1f;
        }
    }
    if (hold_jump && previous_velocity > 0.0f && object->velocity.y <= 0.0f) {
        if (object->p54->p24->jump_hold_duration > 0.0f) {
            object->velocity.y = 0.0f;
            duration = object->p54->p24->jump_hold_duration;
            object->jump_variant_timer = duration;
            if ((flags & 0x80) == 0) {
                object->jump_variant_timer = duration * 1.5;
            }
            object->jump_variant_state = 2;
        } else {
            object->jump_variant_state = 3;
        }
    }
done:
    return;
}

void FUN_0058ca00(GameObject_s *obj) {
    Unk_GameObject54 *character = obj->p54;
    if (character->model_flags == 0x2000) {
        u8 *data = (u8 *)character->p24;
        if ((*(u32 *)(data + 0x144) & 0x20000) == 0) {
            if (*(f32 *)(data + 0x17c) > 0.0f) {
                f32 height = FUN_00574310((GameObject_s *)obj, 0);
                if (height != 0.0f || lb1_var_009cb0c0 != 0) {
                    ApplyGravity(obj, 0, height, 10.0f, 0);
                    return;
                }
            }
            f32 height = obj->character_context == 0x17 ? 0.0f : *(f32 *)((u8 *)obj->p54->p24 + 0xbc);
            ApplyGravity(obj, 0, height, 8.0f, 0);
        }
    } else if (obj->ground_flags != 0 || *(f32 *)((char *)obj + 0x184c) >= *(f32 *)((u8 *)character->p24 + 0x19c) || obj->surface == 0x1a) {
        u8 *data = (u8 *)character->p24;
        if (data[0x22b] == 2 && *(u8 *)((char *)obj + 0x1a50) == 1) {
            ApplyGravity(obj, 0, *(f32 *)(data + 0xbc), 8.0f, 0);
        } else {
            ApplyGravity(obj, 0, 0.0f, 8.0f, 0);
        }
    }
}

extern TERRSURFACE_s SurfaceTypes[32];
void ApplyGravity(void *o, f32 *a, f32 b, f32 c, f32 *d);
