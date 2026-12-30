// from lb1 gameapi/unk_005dfcf0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct FRAME_PAD;
struct Unk_GameObject50_0c;
struct nupad_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;

void FUN_007afbd0(void *, int);
typedef f32 (*FUN_007afbd0_fn)(f32 f);

static f32 FUN_008d5870(i32 angle) {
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

struct nuvec_s;

typedef struct nuvec_s NUVEC;

struct Unk_GameObject1144 {
    u8 pad00[0x18];

    union {
        i32 flags14; // 0x14
        u8 b14;      // 0x14 low byte

        struct {
            u32 : 7;
            u32 b14_7 : 1; // 0x14 bit 7
        };
    };

    u8 pad1c[0x34];
};

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GAMEPAD_s;

struct Unk_GameObject50 {
    u8 pad00[0x1f90];

    union {
        Unk_GameObject50_0c *p0c; // 0x0c
        i32 *animations;          // 0x0c, indexed by animation, 0 = none
    };
};

struct Unk_GameObject54_24 {
    u8 pad00[0x178];
    f32 gravity; // 0x178
    u8 pad17c[0x88];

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

    u8 pad21c[0x1c];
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

    u8 pad3c[0x14];
    Unk_GameObject50 *p50;     // 0x50
    Unk_GameObject54 *p54;     // 0x54
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    u8 pad74[0x34];
    f32 scale; // 0xa8
    u8 padac[0xcc];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;
    nuvec_s collision_max;  // 0x184
    nuvec_s upper_position; // 0x190
    u8 pad19c[0x40];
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

    u8 pad200[0x46];
    u16 movement_angle; // 0x246
    u8 pad248[0x2];
    i16 supporting_platform_id; // 0x24a
    u8 pad24c;
    i8 ground_flags; // 0x24d
    u8 pad24e[0x232];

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

    u8 pad484[0x3ac];

    union {
        void *context_object;          // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;   // 0x9bc
        struct GIZPANEL_s *gizpanel;   // 0x9bc
        struct GRAPPLE_s *grapple;     // 0x9bc
        struct LEDGE_s *ledge;         // 0x9bc
        struct LEVER_s *lever;         // 0x9bc
        struct SIGNAL_s *signal;       // 0x9bc
        struct TECHNO_s *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope; // 0x9bc
        struct TUBE_s *tube;           // 0x9bc
        struct ZIPUP_s *zipup;         // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad834[0x10];
    i16 context_animation; // 0x844
    u8 pad846[0x9];
    char character_context; // 0x84f
    u8 pad850[0xc];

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

    u8 pad860[0xf0];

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

    union {
        nuvec_s attach_offset; // 0x970, on a ledge or a zip line

        struct {
            u8 pad970[8];
            f32 jump_press_timer; // 0x978
        };
    };

    u8 pad980[0xc];
    f32 f988;          // 0x98c
    f32 context_timer; // 0x990
    u8 pad994[0x14];
    f32 jump_start_height; // 0x9a8
    u8 pad9ac[0x5f8];
    GAMEPAD_s *p112c; // 0xfa4
    u8 padfa8[0x14];
    struct Unk_GameObject1144 *p1144;
    u8 padfc0[0x1c4];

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

    u8 pad118c[0xf8];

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

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    };

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    u8 pad129c[0x104];
    f32 top1528; // 0x13a0
    u8 pad13a4[0x84];
    i16 character_id; // 0x1428
    u8 pad142a[0xe];
    u8 contact_count; // 0x1438
    u8 pad1439[0x87];
};

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x4];
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x1c];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2e];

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

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

typedef struct GAMECAMERA_s {
    u8 pad00[0x110];
    NUVEC dir;      // 0x110
    NUVEC position; // 0x11c
    u8 pad128[0xd4];

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    u8 pad200[0x40];
} GAMECAMERA;

extern i32 g_unk00ecf688;
extern i32 g_unk01060174;
static f32 FUN_008d5870(i32 angle);

typedef struct LEDGE_s {
    u8 pad00[0x40];
    i16 s4c;         // 0x40
    u16 local_angle; // 0x42
    u16 turn;        // 0x44
    u8 pad46[0x33];
    nuvec_s position;     // 0x79
    nuvec_s min;          // 0x85
    nuvec_s max;          // 0x91
    nuhspecial_s special; // 0x9d
    u8 pada9[0xc];
    u16 angle; // 0xb5
    u8 padb7;
    u8 active : 1;  // 0xb8
    u8 visible : 1; // 0xb8
    u8 type;        // 0xb9

    union {
        struct {
            u8 hot : 1;   // 0x49
            u8 b49_1 : 1; // 0x49 bit 1
            u8 b49_2 : 1; // 0x49 bit 2
        };

        u8 b49; // 0x49
    };

    i16 s4a; // 0xbb
    u8 padbd[0x3];
} LEDGE;

extern i32 g_unk0096048c;
struct GameObject_s;
int NuSpecialExistsFn(nuhspecial_s *sp);
i32 RotDiff(u16 current, u16 target);

struct Unk5e0870Obj {
    u8 pad00[0x5a];
    u16 angle; // 0x5a
    u8 pad5c[0x180];
    f32 f1dc; // 0x1dc
    u8 pad1e0[0x7e0];
};

void Ledge_SetPlayerAttach(Unk5e0870Obj *o, nuvec_s *pos, u16 angle);

static f32 LedgeFabs(f32 value) {
    f32 result;
    *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
    return result;
}

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);

extern i16 g_unk00ec7b50;
extern i16 g_unk00ec7b54;
extern i16 g_unk00ec7b58;
extern i32 g_unk0096049c;
i32 Ledge_AttachTo(GameObject_s *obj, u32 a, nuvec_s *pos, u16 angle);
extern i16 lb1_var_00961900;
extern i16 lb1_var_00961904;
extern u32 g_unk00ec63c0;
extern u32 lb1_var_0095f730;
extern i32 g_unk00ec6e30;
extern i32 g_unk00ec6e10;
extern u32 lb1_var_00aca1f0;
extern u32 lb1_var_009623b4;
extern f32 FRAMETIME;
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
void FUN_00852750(char *obj, i32 type, i32 sfx);
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);

int FUN_007901c0(struct GameObject_s *, int);
typedef u16 (*FUN_007901c0_fn)(GameObject_s *obj, GAMEPAD_s *pad);

f32 PushingTowardsAngle(u16 a, u16 b);

extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
i32 ObjHitObj(GameObject_s *a, GameObject_s *obj, i32 b, i32 c, i32 d, i32 e);

#define Ledge_Drop(obj)                                                                                                                    \
    do {                                                                                                                                   \
        (obj)->character_context = -1;                                                                                                     \
        (obj)->flags1310 |= 0x400000;                                                                                                      \
        (obj)->velocity.x = 0.0f;                                                                                                          \
        (obj)->velocity.y = 0.0f;                                                                                                          \
        (obj)->velocity.z = 0.0f;                                                                                                          \
    } while (0)

void FUN_008d7080(void *world, GameObject_s *obj) {
    nuvec_s minimum;
    nuvec_s maximum;
    nuvec_s position;
    u16 angle;
    i32 is_player;
    i32 ground;
    f32 radius;
    LEDGE *ledge;
    nuvec_s ray;
    i32 can_right;
    i32 can_left;

    if (g_unk0096048c == -1) {
        return;
    }
    if ((obj->p54->p24->flags13c & 0x80000000) || (obj->p54->p24->flags14c & 0x200000)) {
        if (g_unk00ec7b58 == -1 || obj->p50->animations[g_unk00ec7b58] == 0) {
            return;
        }
    }
    if (obj->character_context == g_unk0096048c && !obj->player_active && obj->use_action != 6) {
        obj->character_context = -1;
    }
    is_player = obj->player_active;
    ground = is_player ? obj->ground_flags : 0;
    if (obj->character_context == g_unk0096048c) {
        if (is_player) {
            GameObjectSetCanUse((GameObject_s *)obj, 0, 6, 0, 1.0f);
        }
        ledge = obj->ledge;
        f32 magnitude = obj->p112c->input_magnitude;
        i32 held = 0;
        if (ledge->active && ledge->visible) {
            if (g_unk00ec63c0 & obj->p112c->buttons_pressed) {
                FUN_00852750((char *)obj, 0, -1);
                obj->flags1310 |= 0x8000;
                obj->velocity.x = 0.0f;
                obj->velocity.z = 0.0f;
                f32 height = obj->external_force.y + (f64)0.2f - obj->jump_start_height;
                if (height > 0.0f) {
                    obj->velocity.y = ((FUN_007afbd0_fn)FUN_007afbd0)(obj->p54->p24->gravity * -2.0 * height);
                }
                return;
            }
            if (!(lb1_var_0095f730 & obj->p112c->buttons_pressed)) {
                if (ground & 2) {
                    obj->character_context = -1;
                    return;
                }
                held = 1;
                if (obj->player_active && (ledge->b49 & 8) && obj->contact_count != 0 && NuSpecialExistsFn(&ledge->special)) {
                    i32 platform = FindPlatInst(NuSpecialGetInstanceix(&obj->ledge->special));
                    if (platform == -1 || obj->supporting_platform_id != platform) {
                        held = 0;
                    }
                }
                if (held) {
                    if (obj->grabbing) {
                        if (AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->context_animation, 1, 0)) {
                            obj->f988 -= FRAMETIME;
                            if (obj->f988 <= 0.0f) {
                                obj->grabbing = 0;
                            } else {
                                magnitude = 0.0f;
                            }
                        } else {
                            magnitude = 0.0f;
                        }
                    }
                    if (!(magnitude > 0.0f) && g_unk00ecf688 == 0) {
                        obj->context_animation = g_unk00ec7b58;
                        return;
                    }
                }
            }
        }
        if (!held) {
            Ledge_Drop(obj);
            return;
        }
        f32 push;
        f32 speed;
        if (magnitude > 0.0f && !obj->grabbing) {
            u16 input = ((FUN_007901c0_fn)FUN_007901c0)((GameObject_s *)obj, (GAMEPAD_s *)obj->p112c);
            angle = obj->movement_facing_angle + 0x4000;
            push = PushingTowardsAngle(input, angle);
        } else {
            if (obj->ledge) {
                obj->movement_facing_angle += obj->ledge->turn;
            }
            angle = obj->movement_facing_angle;
            push = 0.0f;
        }
        if (!obj->grabbing && push > FUN_008d5870(0x6aaa)) {
            if (lb1_var_00961904 != -1 && obj->p50->animations[lb1_var_00961904] != 0) {
                if (obj->end_left) {
                    obj->context_animation = g_unk00ec7b58;
                } else {
                    obj->context_animation = lb1_var_00961904;
                }
                speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->p50, obj->context_animation);
            } else {
                speed = 0.5f;
            }
        } else if (!obj->grabbing && push < -FUN_008d5870(0x6aaa)) {
            if (lb1_var_00961900 != -1 && obj->p50->animations[lb1_var_00961900] != 0) {
                if (obj->end_right) {
                    obj->context_animation = g_unk00ec7b58;
                } else {
                    obj->context_animation = lb1_var_00961900;
                }
                speed = -AnimSpeedZ((CHARACTERMODEL_s *)obj->p50, obj->context_animation);
            } else {
                speed = -0.5f;
            }
        } else {
            if (!obj->grabbing) {
                obj->context_animation = g_unk00ec7b58;
            }
            speed = 0.0f;
        }
        if (speed == 0.0f && g_unk00ecf688 == 0) {
            return;
        }
        nuvec_s offset;
        NuVecRotateY(&offset, &obj->v964, obj->ledge->angle);
        NuVecAdd(&obj->launch_origin, &offset, &obj->ledge->position);
        NuVecRotateY(&offset, &obj->attach_offset, obj->ledge->angle);
        NuVecAdd(&obj->external_force, &offset, &obj->ledge->position);
        radius = obj->radius;
        minimum.x = obj->launch_origin.x;
        minimum.x -= radius;
        maximum.x = obj->launch_origin.x;
        maximum.x += radius;
        minimum.y = obj->launch_origin.y - (obj->collision_max.y - obj->collision_min.y) * 0.5;
        maximum.y = obj->launch_origin.y;
        minimum.z = obj->launch_origin.z;
        minimum.z -= radius;
        maximum.z = obj->launch_origin.z;
        maximum.z += radius;
        nuvec_s move = {FUN_008d5870(angle) * (FRAMETIME * speed), 0.0f, FUN_008d5870(angle + 0x4000) * (FRAMETIME * speed)};
        NuVecAdd(&position, &obj->external_force, &move);
        NuVecAdd(&minimum, &minimum, &move);
        NuVecAdd(&maximum, &maximum, &move);
        nuvec_s previous = obj->external_force;
        {
            ledge = (LEDGE *)Ledge_AttachPoint(obj, world, (f32 *)&position, (f32 *)&minimum, (f32 *)&maximum, (i32 *)&angle, &can_right,
                                               &can_left, 0);
            if (ledge != NULL) {
                if (((i32)(!(ledge->b49 & 1) || (obj->p1144 && (obj->p1144->flags14 & 1))))) {
                    obj->ledge = ledge;
                    Ledge_SetPlayerAttach((Unk5e0870Obj *)obj, &position, angle + 0x8000);
                    obj->end_right = can_right != 0;
                    obj->end_left = can_left != 0;
                    if (speed != 0.0f) {
                        f32 limit = LedgeFabs(speed) * FRAMETIME * 0.75;
                        if (NuVecXZDist(&obj->external_force, &previous, NULL) < limit) {
                            if ((g_unk00ec7b50 == -1 || obj->context_animation != g_unk00ec7b50) &&
                                (g_unk00ec7b54 == -1 || obj->context_animation != g_unk00ec7b54)) {
                                obj->context_animation = g_unk00ec7b58;
                            }
                        }
                    }
                } else {
                    Ledge_Drop(obj);
                    ObjHitObj(0, (GameObject_s *)obj, 1, 0, 0, 1);
                }
            } else {
                obj->context_animation = g_unk00ec7b58;
            }
        }
        return;
    }
    if (g_unk0096048c == -1 || g_unk00ec7b58 == -1 || ground != 0) {
        return;
    }
    if (!(obj->velocity.y <= 0.0f) && is_player) {
        return;
    }
    if (obj->character_context != -1 && (g_unk00ec6e30 == -1 || obj->character_context != g_unk00ec6e30) &&
        (g_unk0096049c == -1 || obj->character_context != g_unk0096049c || !(obj->context_timer >= (f64)0.1f)) &&
        (g_unk00ec6e10 == -1 || obj->character_context != g_unk00ec6e10)) {
        return;
    }
    if (!is_player && obj->use_action != 6) {
        return;
    }
    radius = obj->radius * 3.0;
    minimum.x = obj->position.x - radius;
    maximum.x = obj->position.x + radius;
    maximum.y = obj->top1528 * obj->scale + obj->position.y;
    minimum.y = maximum.y - obj->height;
    minimum.z = obj->position.z - radius;
    maximum.z = obj->position.z + radius;
    position.x = (maximum.x + minimum.x) * 0.5;
    position.y = (maximum.y + minimum.y) * 0.5;
    position.z = (maximum.z + minimum.z) * 0.5;
    if (is_player) {
        g_unk01060174 = 1;
    }
    {
        ledge = (LEDGE *)Ledge_AttachPoint(obj, world, (f32 *)&position, (f32 *)&minimum, (f32 *)&maximum, (i32 *)&angle, &can_right,
                                           &can_left, 0);
        if (ledge != NULL) {
            if (obj->flags1310 & 0x400000) {
                return;
            }
            if (!obj->player_active && obj->can_use_object == NULL) {
                if (abs(RotDiff(obj->movement_angle + 0x8000, angle)) > 0x2000) {
                    return;
                }
            }
            if ((ledge->b49 & 8) && obj->player_active) {
                NuVecSub(&ray, &position, &obj->upper_position);
                if (NewRayCastScaleYMask(&obj->upper_position, &ray, 0.0f, 1.0f, 0, lb1_var_009623b4 | lb1_var_00aca1f0 | 0x5f)) {
                    return;
                }
            }
            Ledge_AttachTo((GameObject_s *)obj, (u32)ledge, &position, angle);
            obj->end_right = can_right != 0;
            obj->end_left = can_left != 0;
            GameCam_Blend(GameCam, 0.4f, 0.0f, 1);
        } else {
            obj->flags1310 &= 0xffbfffff;
        }
    }
}
