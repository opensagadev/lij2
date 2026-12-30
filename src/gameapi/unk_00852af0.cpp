// gameapi/, file unknown: shooting, and the context ShootTargetting.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct CHARCONTEXTINFO_s { // size 0x10
    char *name;
    void *unk4;
    u64 flags; // 0x8
};

extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk00ec6eb0;
extern i32 g_unk00ec6e40;
extern i32 VehicleArea;
extern i32 Arcade;
extern nuvec_s v000;

// Standing still enough to start something with the item in the hand.
i32 FUN_00852af0(GameObject_s *object) {
    i32 context = OBJ(object)->context;
    if ((CInfo[context].flags & 0x1004) != 0 && !(g_unk00ec6eb0 != -1 && context == g_unk00ec6eb0 && OBJ(object)->phase < 1) &&
        !(g_unk00ec6e40 != -1 && context == g_unk00ec6e40)) {
        return 1;
    }
    return 0;
}

struct ShootPartIndy {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
};

// from lb1 gameapi/unk_005cf5c0.cpp
#include <xmmintrin.h>

struct nuvec_sLb1;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct nuvec_sLb1 NUVECLb1;

struct Unk_GameObject54 {
    u8 pad00[0x10];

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

    u8 pad14[0x38];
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

    u8 pad3c[0x788];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1 launch_origin;
            nuvec_sLb1 v964; // 0x964
        };

        nuvec_sLb1 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad7e8[0x28];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    u8 pad84a[0x12];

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

    u8 pad860[0x14d8];
    f32 big_jump_height; // 0x1d38
    u8 pad1d3c[0x294];
    Unk_GameObject54 *p54;     // 0x1fd0
    u16 facing_angle;          // 0x1fd4
    u16 movement_facing_angle; // 0x1fd6
    nuvec_sLb1 position;       // 0x1fd8
    u8 pad1fe4[0x40];
    f32 scale; // 0x2024
    u8 pad2028[0x134];
    f32 height; // 0x215c
    u8 pad2160[0x14];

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

    u8 pad217c[0x46];
    u16 movement_angle; // 0x21c2
    u8 pad21c4[0x1d0];
    u32 path_target; // 0x2394
    u8 pad2398[0x64];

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

    u8 pad2400[0x508];
    f32 context_timer; // 0x2908
    u8 pad290c[0x2c];

    union {
        void *context_object;             // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;      // 0x9bc
        struct GIZPANEL_s *gizpanel;      // 0x9bc
        struct GRAPPLE_s *grapple;        // 0x9bc
        struct LEDGE_s *ledge;            // 0x9bc
        struct LEVER_s *lever;            // 0x9bc
        struct SIGNAL_s *signal;          // 0x9bc
        struct TECHNO_s *techno;          // 0x9bc
        struct TIGHTROPE_s *tightrope;    // 0x9bc
        struct TUBE_s *tube;              // 0x9bc
        struct ZIPUP_s *zipup;            // 0x9bc
        nuvec_sLb1 *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad293c[0x19];
    u8 context_phase;       // 0x2955
    u8 big_jump_animation;  // 0x2956
    char character_context; // 0x2957
    u8 pad2958[0x930];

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

    u8 pad3290[0xf8];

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

    u8 pad3398[0x108];
    f32 bottom1524; // 0x34a0
    u8 pad34a4[0x88];
    i16 character_id; // 0x352c
    u8 pad352e[0x96];
};

struct GameObject_s;
extern GameObject_s *Player[8];

#define HASFLAGS005D0A60(obj, flags) ((obj) && (*(u32 *)(*(char **)((char *)(obj)->p54 + 0x24) + 0x13c) & (flags)))

i32 FUN_00853900(void) {
    GameObject_s *obj = HASFLAGS005D0A60(Player[0], 0x800000) ? Player[0] : HASFLAGS005D0A60(Player[1], 0x800000) ? Player[1] : 0;
    if (obj && (*(u8 *)((char *)obj + 0x4c) & 0x1ff0)) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005cf5c0.cpp
struct AIPACKET_s;
struct AISYS_s;
struct Unk_GameObject54;
struct AIPACKET_s;
struct AISYS_s;

static f32 FUN_00853dd0(i32 angle) {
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

struct nuvec_sLb1_8541a0;

typedef struct nuvec_sLb1_8541a0 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_8541a0;

void lb1_fn_NuVecSub(NUVECLb1_8541a0 *out, NUVECLb1_8541a0 *a, NUVECLb1_8541a0 *b);
void NuVecScale(struct nuvec_s *, struct nuvec_s *, float);
typedef void (*NuVecScale_fn)(NUVECLb1_8541a0 *out, NUVECLb1_8541a0 *v, float s);

extern i16 g_unk00ec7b0c;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVECLb1_8541a0 position; // 0x11c
    u8 pad128[0xec];
    i8 mode; // 0x214
    u8 pad215[0x2b];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;
typedef struct nuvec_sLb1_8541a0 NUVECLb1_8541a0;

struct GameObject_sLb1_8541a0 {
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

    u8 pad3c[0x788];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1_8541a0 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1_8541a0 launch_origin;
            nuvec_sLb1_8541a0 v964; // 0x964
        };

        nuvec_sLb1_8541a0 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad7e8[0x28];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    u8 pad84a[0x12];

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

    u8 pad860[0x14d8];
    f32 big_jump_height; // 0x1d38
    u8 pad1d3c[0x294];
    Unk_GameObject54 *p54;      // 0x1fd0
    u16 facing_angle;           // 0x1fd4
    u16 movement_facing_angle;  // 0x1fd6
    nuvec_sLb1_8541a0 position; // 0x1fd8
    u8 pad1fe4[0x40];
    f32 scale; // 0x2024
    u8 pad2028[0x134];
    f32 height; // 0x215c
    u8 pad2160[0x14];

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

    u8 pad217c[0x46];
    u16 movement_angle; // 0x21c2
    u8 pad21c4[0x1d0];
    u32 path_target; // 0x2394
    u8 pad2398[0x64];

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

    u8 pad2400[0x508];
    f32 context_timer; // 0x2908
    u8 pad290c[0x2c];

    union {
        void *context_object;                    // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;             // 0x9bc
        struct GIZPANEL_s *gizpanel;             // 0x9bc
        struct GRAPPLE_s *grapple;               // 0x9bc
        struct LEDGE_s *ledge;                   // 0x9bc
        struct LEVER_s *lever;                   // 0x9bc
        struct SIGNAL_s *signal;                 // 0x9bc
        struct TECHNO_s *techno;                 // 0x9bc
        struct TIGHTROPE_s *tightrope;           // 0x9bc
        struct TUBE_s *tube;                     // 0x9bc
        struct ZIPUP_s *zipup;                   // 0x9bc
        nuvec_sLb1_8541a0 *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad293c[0x19];
    u8 context_phase;       // 0x2955
    u8 big_jump_animation;  // 0x2956
    char character_context; // 0x2957
    u8 pad2958[0x930];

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

    u8 pad3290[0xf8];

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

    u8 pad3398[0x108];
    f32 bottom1524; // 0x34a0
    u8 pad34a4[0x88];
    i16 character_id; // 0x352c
    u8 pad352e[0x96];
};

extern i16 (*g_unk00ecac68)(char *);
extern void *g_unk0105d150;
static f32 FUN_00853dd0(i32 angle);
extern i16 g_unk00ec7b00;
void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(struct ANIMPACKET_s *packet, i32 animation);
void FUN_008528a0(char *obj);

f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

extern i32 g_unk00ec6e3c;
void FUN_005cfc30(struct Unk5cfc30Obj *, struct nuvec_s *, struct nuvec_s *);
typedef void (*FUN_005cfc30_fn)(GameObject_sLb1_8541a0 *obj, nuvec_sLb1_8541a0 *start, nuvec_sLb1_8541a0 *end);
struct GameObject_sLb1_8541a0;
void PlayLandSfx(GameObject_sLb1_8541a0 *object, i32 type, i32 unk);
struct GAMECAMERA_s;
void GameCam_Judder(struct GAMECAMERA_s *, float, int, struct nuvec_s *);
typedef void (*GameCam_Judder_fn)(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_sLb1_8541a0 *source);
extern f32 FRAMETIME;

struct V3_5d0400 {
    u8 pad00[0x1f84];
    f32 x; // 0x1f84
    f32 y; // 0x1f88
    f32 z; // 0x1f8c
};

struct WORLDINFO_s;
struct EXPLOSION;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void FUN_0078ed80(float strength, float duration, i32 frames, i32);
float GameShadow(struct GameObject_s *, struct nuvec_s *, float, int);
typedef f32 (*GameShadow_fn)(GameObject_sLb1_8541a0 *object, nuvec_sLb1_8541a0 *position, f32 probe_height, i32 terrain_mask);
struct EXPLOSION *AddExplosion(struct nuvec_s *, float, float, struct GameObject_s *, int, int, int);
typedef EXPLOSION *(*AddExplosion_fn)(nuvec_sLb1_8541a0 *position, float radius, float strength, GameObject_sLb1_8541a0 *object, i32 effect,
                                      i32 flags, i32 b);
void AISysGetCharacterPathPos(struct AISYS_s *, struct GameObject_s *, struct AIPACKET_s *, int, int);
typedef void (*AISysGetCharacterPathPos_fn)(AISYS_s *system, GameObject_sLb1_8541a0 *obj, AIPACKET_s *packet, i32 checks, i32 ground);
extern f32 g_unk009ca98c;

void FUN_008541a0(char *obj) {
    WORLDINFO_s *world;
    f32 fraction;
    f32 height;
    f32 origin[3];
    if (g_unk00ec6e3c == -1 || *(i8 *)(obj + 0x852) != g_unk00ec6e3c) {
        return;
    }
    if (*(V3_5d0400 **)(obj + 0x830) != 0) {
        char *height;
        *(V3_5d0400 *)(obj + 0x7d0) = **(V3_5d0400 **)(obj + 0x830);
        height = obj + 0x7d4;
        *(f32 *)height = *(f32 *)(obj + 0x7d4) - *(f32 *)(obj + 0x2018) * *(f32 *)(obj + 0xa8);
    }
    *(f32 *)(obj + 0x1d8) = 0.0f;
    if (*(u8 *)(obj + 0x852) != 0 && *(u8 *)(obj + 0x1ee0) != 0) {
        *(i8 *)(obj + 0x852) = -1;
        return;
    }
    if (*(u8 *)(obj + 0x851) == 2) {
        *(f32 *)(obj + 0x804) += FRAMETIME;
        if (*(f32 *)(obj + 0x804) >= *(f32 *)(obj + 0x810)) {
            *(i8 *)(obj + 0x852) = -1;
            if ((*(void (*(*))(char *)) & g_unk0105d150) != 0) {
                (*(void (*(*))(char *)) & g_unk0105d150)(obj);
            }
        }
    } else if (*(u8 *)(obj + 0x851) == 1) {
        *(f32 *)(obj + 0x804) += FRAMETIME;
        if (*(f32 *)(obj + 0x804) >= *(f32 *)(obj + 0x810)) {
            if (g_unk00ec7b0c != -1 && *(i16 *)(obj + 0x848) == g_unk00ec7b0c) {
                *(i8 *)(obj + 0x852) = -1;
            } else {
                world = WorldInfo_CurrentlyActive();
                if (g_unk00ec7b00 != -1 && *(i16 *)(obj + 0x848) == g_unk00ec7b00) {
                    *(u16 *)(obj + 0x1fd4) += 0x8000;
                    *(u16 *)(obj + 0x90) += 0x8000;
                    *(u16 *)(obj + 0x64) += 0x8000;
                    ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(obj + 8), -1);
                }
                if ((*(u32 *)(obj + 0x85c) & 0x200) && *(u8 *)(obj + 0x6d) == 0) {
                    height = ((GameShadow_fn)GameShadow)(0, (nuvec_sLb1_8541a0 *)(obj + 0x7d0), g_unk009ca98c, -1);
                    if (height != 2000000.0f && *(f32 *)(obj + 0x7d4) - height >= 0.1f) {
                        FUN_008528a0(obj);
                        return;
                    }
                }
                ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(obj + 8), -1);
                *(u8 *)(obj + 0x851) = 2;
                *(i16 *)(obj + 0x848) = g_unk00ecac68(obj);
                *(f32 *)(obj + 0x810) = FUN_007aef20(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x848), 0.0f, 0.0f, 1);
                if (*(f32 *)(obj + 0x810) == 0.0f) {
                    *(f32 *)(obj + 0x810) = 1.0f;
                }
                *(f32 *)(obj + 0x804) = 0.0f;
                if ((*(u32 *)(obj + 0x1cf4) & 0x80000000) || (*(u32 *)(obj + 0x1410) & 0x20000)) {
                    ((GameCam_Judder_fn)GameCam_Judder)(GameCam, -0.3f, 0, (nuvec_sLb1_8541a0 *)(obj + 0x1ff0));
                    PlayLandSfx((GameObject_sLb1_8541a0 *)obj, 3, 0);
                    FUN_0078ed80(0.6f, 0.0f, 0, 0);
                } else if (*(u8 *)(obj + 0x4c) & 0x1ff0) {
                    ((GameCam_Judder_fn)GameCam_Judder)(GameCam, -0.2f, 0, (nuvec_sLb1_8541a0 *)(obj + 0x1ff0));
                    PlayLandSfx((GameObject_sLb1_8541a0 *)obj, 3, 0);
                } else {
                    PlayLandSfx((GameObject_sLb1_8541a0 *)obj, 0, 0);
                }
                *(V3_5d0400 *)(obj + 0x7c4) = *(V3_5d0400 *)(obj + 0x5c);
                *(f32 *)(obj + 0x1fd8) = *(f32 *)(obj + 0x1fdc) = *(f32 *)(obj + 0x1fe0) = 0.0f;
                if (*(u32 *)(obj + 0x1410) & 0x20000) {
                    ((FUN_005cfc30_fn)FUN_005cfc30)((GameObject_sLb1_8541a0 *)obj, (nuvec_sLb1_8541a0 *)origin, 0);
                    ((AddExplosion_fn)AddExplosion)((nuvec_sLb1_8541a0 *)origin, 2.0f, 0.4f, (GameObject_sLb1_8541a0 *)obj,
                                                    *(i8 *)(obj + 0x1a5f), 0x19, -1);
                }
                ((AISysGetCharacterPathPos_fn)AISysGetCharacterPathPos)(*(AISYS_s **)((char *)world + 0x2bf8),
                                                                        (GameObject_sLb1_8541a0 *)obj, (AIPACKET_s *)(obj + 0xb0), 0xff, 1);
            }
        } else {
            fraction = *(f32 *)(obj + 0x804) / *(f32 *)(obj + 0x810);
            *(f32 *)(obj + 0x5c) = *(f32 *)(obj + 0x7c4) + (*(f32 *)(obj + 0x7d0) - *(f32 *)(obj + 0x7c4)) * fraction;
            *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x7c8) + (*(f32 *)(obj + 0x7d4) - *(f32 *)(obj + 0x7c8)) * fraction;
            *(f32 *)(obj + 0x64) = *(f32 *)(obj + 0x7cc) + (*(f32 *)(obj + 0x960) - *(f32 *)(obj + 0x7cc)) * fraction;
            *(f32 *)(obj + 0x18) += FUN_00853dd0((i32)(fraction * 32768.0)) * *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x24) + 0xd4) *
                                    2.0f * *(f32 *)(obj + 0x1d38);
            lb1_fn_NuVecSub((nuvec_sLb1_8541a0 *)(obj + 0x1fd8), (nuvec_sLb1_8541a0 *)(obj + 0x5c), (nuvec_sLb1_8541a0 *)(obj + 0x8c));
            ((NuVecScale_fn)NuVecScale)((nuvec_sLb1_8541a0 *)(obj + 0x1fd8), (nuvec_sLb1_8541a0 *)(obj + 0x1fd8), 1.0f / FRAMETIME);
        }
    }
    if (*(i8 *)(obj + 0x852) != -1) {
        *(u32 *)(obj + 0x2b4) |= 0x2000000;
    }
}

// from lb1 gameapi/unk_005cf5c0.cpp
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;

static f32 NuCosApproxLb1_854650(i32 angle) {
    return FUN_00853dd0(angle + 0x4000);
}

extern f32 g_unk0105d160;
static f32 FUN_00853dd0(i32 angle);
static f32 NuCosApproxLb1_854650(i32 angle);
extern f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_00854650(struct JObj *object) {
    char *obj = (char *)object;
    i32 anim = *(i16 *)(obj + 0x848);
    f32 speed;
    if (*(i32 *)(*(char **)(*(char **)(obj + 0x1fcc) + 0xc) + anim * 4) != 0) {
        speed = AnimSpeedZ((CHARACTERMODEL_s *)(*(void **)(obj + 0x1fcc)), anim);
    } else if (*(u32 *)(*(char **)(obj + 0x1fd0) + 16) & 0x2000) {
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x1730) + 0x2c) + 0x168);
    } else {
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x16c);
    }
    u32 bit = (*(u32 *)(obj + 0x4c) >> 8) & 1;
    if (bit == 0) {
        f32 r = *(f32 *)(*(char **)(obj + 0x1730) + 0x28) / *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x16c);
        speed = r * speed;
    }
    i32 held = *(i32 *)(obj + 0x830);
    if (held != 0) {
        speed = (f32)(speed * 0.25);
    }
    u16 angle;
    if (g_unk0105d160 != 0.0f) {
        angle = *(u16 *)(obj + 0x1fd4);
    } else {
        angle = *(u16 *)(obj + 0x90);
    }
    *(f32 *)(obj + 0x1d44) = FUN_00853dd0(angle) * speed;
    *(f32 *)(obj + 0x1d4c) = NuCosApproxLb1_854650(angle) * speed;
    if (held == 0) {
        if (bit != 0) {
            *(f32 *)(obj + 0x1d48) = -0.5f;
        } else if (*(u32 *)(*(char **)(obj + 0x1fd0) + 16) & 0x2000) {
            *(f32 *)(obj + 0x1d48) = -2.0f;
        } else {
            *(f32 *)(obj + 0x1d48) = -0.375f;
        }
        if (*(f32 *)(obj + 0x804) < 0.5f) {
            *(f32 *)(obj + 0x1d48) = *(f32 *)(obj + 0x804) * 2.0f * *(f32 *)(obj + 0x1d48);
        }
    }
    return 1;
}

i32 FUN_0085c5d0(GameObject_s *object, ShootPartIndy *part) {
    OBJ(object)->shoot_position = part->position;
    OBJ(object)->shoot_velocity = part->velocity;
    OBJ(object)->flags1a3c |= 0x1000;
    OBJ(object)->shoot_target = VehicleArea ? NULL : part;
    return 1;
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 unk, i32 unk2);
extern i16 g_unk00ec7b48;
extern i16 g_unk00ec7fa4;

struct CameraIndy {
    void FUN_00671ab0(nuvec_s *screen, nuvec_s *position, i32 unk, i32 unk2);
};

extern "C" CameraIndy global_camera;

// Starts aiming a gun: the cursor begins on the character.
i32 FUN_0085cab0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if ((FUN_0079a270(object_) & 1) == 0) {
        ItemLinkIndy *link = FUN_007a3500(object_, 1, 0, 1, 1);
        if (link == NULL) {
            return 0;
        }
        if (FUN_007ad700(object->model, link->item->type->shoot_animation)) {
            object->shoot_animation = link->item->type->shoot_animation;
        }
    }
    void *context = &object->cursor;
    FUN_007afbd0(context, g_unk00ec6f7c);
    if (FUN_007ad700(object->model, g_unk00ec7b48)) {
        object->animation = g_unk00ec7b48;
    } else if (FUN_007ad700(object->model, g_unk00ec7fa4)) {
        object->animation = g_unk00ec7fa4;
    } else {
        object->animation = object->shoot_animation;
    }
    object->timer = 0.0f;
    object->aim_flags &= ~0x200;
    global_camera.FUN_00671ab0((nuvec_s *)context, &object->centre, 0, 1);
    object->cursor.z = 1.0f;
    object->cursor_velocity = v000;
    GameAudio_PlaySfx(0xb5, &object->centre, 0, 0);
    return 1;
}

struct BoltTypeIndy { // size 0xc8
    u8 pad00[0x10];
    f32 speed; // 0x10
    f32 time;  // 0x14
    u8 pad18[0x166 - 0x18];
    u8 category; // 0x166
};

void FUN_0078ed40(i32 *rumble, i32 a, i32 b);
void FUN_007a2fb0(GameObject_s *object, i32 unk);
void SetWeaponIn(GameObject_s *object);

// Queues a shot.
void FUN_0085d680(GameObject_s *object_, i32 type, i32 shots, BoltTypeIndy *bolt) {
    ItemObjIndy *object = OBJ(object_);
    if ((object->flags48 & 0x40000) != 0 && object->player != 0xff) {
        return;
    }
    if ((object->character_data->flags10 & 0x2000) != 0) {
        FUN_0078ed40(object->pad->rumble, 1, 0);
    } else {
        FUN_0078ed40(object->pad->rumble, 2, 0);
    }
    object->shoot_type = type;
    object->flags1cf4 |= 0x20000;
    object->shots = shots;
    if (bolt != NULL) {
        object->shoot_category = bolt->category;
        FUN_007a2fb0(object_, 1);
    }
    if ((object->character_data->config->flags214 & 0x4000) != 0) {
        SetWeaponIn(object_);
    }
}

f32 FUN_00860720(GameObject_s *object);

i32 FUN_0085d730(GameObject_s *object_, GameObject_s *enemy_) {
    ItemObjIndy *object = OBJ(object_);
    ItemObjIndy *enemy = OBJ(enemy_);
    object->shoot_position = enemy->centre;
    if ((object->character_data->flags10 & 0x2000) == 0 && (object->flags48 & 1) != 0) {
        object->shoot_position.y += FUN_00860720(enemy_);
    }
    if ((u8)enemy->use_head) {
        object->shoot_position = enemy->head;
    }
    object->shoot_velocity = v000;
    object->flags1a3c |= 0x1000;
    object->shoot_target = VehicleArea ? NULL : enemy;
    object->shoot_enemy = enemy;
    if (*(u8 *)&Arcade != 0) {
        object->flags1cf4 |= 0x800000;
        object->unk1c9c = enemy;
    }
    return 1;
}

struct WORLDINFO_s;
struct GAMESYS_s;
struct Part8380;

struct BoltSysIndy {
    u8 pad00[0x18];
    void (*aim)(GameObject_s *object, nuvec_s *direction, BoltTypeIndy *bolt); // 0x18
};

struct ShootWorldIndy {
    u8 pad000[0x354];
    void *gizmos; // 0x354
};

extern WORLDINFO_s *WORLD;
extern BoltSysIndy *g_unk00ecb160;
extern i32 g_unk00ec6f78;
extern i16 g_unk00ec7c4c;
i32 FUN_00860c20(GameObject_s *object);
BoltTypeIndy *FUN_00860550(i32 type, WORLDINFO_s *world);
GameObject_s *FUN_00789ea0(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2, i32 unk, i32 unk2, i32 unk3,
                           i32 bolt, f32 unk4, i32 unk5, i32 unk6, f32 unk7);
i32 FUN_004f9080(void *gizmos, WORLDINFO_s *world, GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2,
                 i32 unk, i32 unk2, i32 bolt);
Part8380 *FUN_008fafb0(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2, i32 unk, i32 bolt);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
void FUN_007a9e50(void *packet, i32 animation);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 which);
void SetWeaponOut(GameObject_s *object);

// Starts a shot: looks for something in front of the character, then plays
// the animation.
void FUN_0085d820(GameObject_s *object_, i32 animation) {
    ItemObjIndy *object = OBJ(object_);
    object->flags1a3c &= ~0x1000;
    i32 bolt = FUN_00860c20(object_);
    nuvec_s direction;
    BoltTypeIndy *type = FUN_00860550(bolt, WORLD);
    g_unk00ecb160->aim(object_, &direction, type);
    f32 range = FUN_00860550(bolt, WORLD)->time * FUN_00860550(bolt, WORLD)->speed;
    f32 range_squared = range * range;
    GameObject_s *enemy = FUN_00789ea0(object_, &object->centre, &direction, range, range_squared, 0, 1, 0, bolt, 0.0f, 0, 0, 10922.0f);
    if (enemy != NULL) {
        FUN_0085d730(object_, enemy);
    } else if ((object->flags4c & 0x100) != 0) {
        if (FUN_004f9080(((ShootWorldIndy *)WORLD)->gizmos, WORLD, object_, &object->centre, &direction, range, range_squared, 1, 0,
                         bolt) == 0) {
            Part8380 *part = FUN_008fafb0(object_, &object->centre, &direction, range, range_squared, 1, bolt);
            if (part != NULL) {
                FUN_0085c5d0(object_, (ShootPartIndy *)part);
            } else {
                enemy = FUN_00789ea0(object_, &object->centre, &direction, range, range_squared, 0x200, 1, 0, bolt, 0.0f, 0, 0, 10922.0f);
                if (enemy != NULL) {
                    FUN_0085d730(object_, enemy);
                }
            }
        }
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f78);
    object->animation = animation;
    object->lock_timer = object->timer =
        FUN_007aef20(*(i16 *)((u8 *)object + 0x1ec8), object->animation, 0.0f, 0.0f, animation == -1 || animation != g_unk00ec7c4c);
    FUN_007a9e50(object->anim_packet, -1);
    ((u8 *)object)[0x1fbc] |= 0x10;
    FUN_0085d680(object_, FUN_00860c20(object_), AnimListFrame(object->model, object->animation, 1) > 1.0f ? 3 : 1, NULL);
    object->fired++;
    object->unk1838 = 0.0f;
    SetWeaponOut(object_);
}

// What the gun's cursor is on.
struct GunTargetIndy {
    void *target;
    nuvec_s position; // 0x04
    i32 kind;         // 0x10: 1 a thing to blow up, 3 an obstacle, 4 a character, 5 an item
    u8 blocked;       // 0x14: 2 when something is in the way
    i32 part;         // 0x18
};

struct ScreensIndy {
    bool FUN_005bef40();
    void FUN_005bf890(i32 screen, nuvec_s *position, nuvec_s *out);
};

struct GunManagerIndy {
    u8 pad00[0x14];
    u8 *first; // 0x14
};

struct GunObstacleKindIndy {
    u8 pad00[0x14];
    i32 state; // 0x14
};

struct GunObstacleIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x4e - 0x10];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x94 - 0x50];
    nuvec_s position;          // 0x94
    GunObstacleKindIndy *kind; // 0xa0
    u8 pada4[0x118 - 0xa4];
    u32 flags118; // 0x118
    u8 pad11c[0x170 - 0x11c];
    i32 flags170; // 0x170
};

struct GunBlowupTypeIndy {
    u8 pad00[0x38];
    u64 flags; // 0x38
};

struct GunBlowupPartsIndy {
    i32 FUN_008062d0();
};

struct GunBlowupIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x18 - 0x10];
    void *unk18; // 0x18
    u8 pad1c[0x4e - 0x1c];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x88 - 0x50];
    GunBlowupTypeIndy *type;   // 0x88
    GunBlowupPartsIndy *parts; // 0x8c
    nuvec_s position;          // 0x90
    u8 pad9c[0xd4 - 0x9c];
    u8 flagsd4; // 0xd4
};

struct GunItemIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x4e - 0x10];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x94 - 0x50];
    nuvec_s position; // 0x94
    u8 pada0[0xa8 - 0xa0];
    ItemTypeIndy *type; // 0xa8
    u8 padac[0xda - 0xac];
    u8 flagsda; // 0xda
    u8 paddb;
    u8 flagsdc; // 0xdc
};

struct GunBoltIndy {
    u8 pad00[0x5c];
    u32 flags; // 0x5c
};

#define GIZMO(type, p) ((p) != NULL ? (type *)((p) - 0xc) : NULL)

extern i32 g_unk00ec6e5c;
extern i32 g_unk00ec6eb8;
extern i32 g_unk00ec6e60;
extern ScreensIndy g_unk00f144d0;
extern u8 g_unk0105d198; // set to leave the characters out once
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern i32 obstacle_gizmotype_id;
extern i32 blowup_gizmotype_id;
extern i32 g_unk00ec6520; // the gizmo type of the items
extern u8 g_unk00f08094;
extern i32 (*g_unk01058620)(GameObject_s *object, void *blowup);
extern i32 g_unk010585f0;
extern i32 (*g_unk0105d188)(i32 unk);
extern i32 (*g_unk0106017c)(GameObject_s *object, i32 unk);
extern i32 g_unk00ec7a2c;
extern i32 g_unk00ec7a30;
i32 FUN_00462570(GameObject_s *object);
void *FUN_007ddc00(void *gizmos, i32 type);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *from, nuvec_s *delta, f32 radius, f32 scale, i32 unk, i32 unk2, i32 mask);
i32 FUN_0099e7b0(void);
i32 FUN_007d5c20(void *obstacle, nuvec_s *from, nuvec_s *delta, nuvec_s *aim, i32 surface);
i32 FUN_007f8580(void *blowup, nuvec_s *from, nuvec_s *delta, nuvec_s *aim, i32 surface);

static f32 FUN_0085c670(f32 value) {
    return value >= 0.0f ? value : -value;
}

static __forceinline void GunScreenPoint(i32 screen, nuvec_s *position, nuvec_s *out) {
    if (g_unk00f144d0.FUN_005bef40()) {
        g_unk00f144d0.FUN_005bf890(screen, position, out);
    } else {
        global_camera.FUN_00671ab0(out, position, 0, 1);
    }
}

// Finds what is nearest to the cursor on the screen: first the characters,
// then obstacles, things to blow up and items. A target must be within 0.1 of
// the screen's width and 0.2 of its height.
void *FUN_0085cc00(WORLDINFO_s *world, GameObject_s *object_, GunBoltIndy *bolt, GunTargetIndy *out) {
    ItemObjIndy *object = OBJ(object_);
    GunObstacleIndy *obstacle = NULL;
    GunBlowupIndy *blowup = NULL;
    GunItemIndy *item = NULL;
    ItemObjIndy *enemy = NULL;
    i32 look = 1;
    i32 screen = FUN_00462570(object_);
    out->target = NULL;
    out->kind = 0;
    out->part = -1;
    if (bolt == NULL) {
        return 0;
    }
    f32 best = 10000.0f;
    f32 dx;
    f32 dy;
    f32 distance;
    nuvec_s point;
    nuvec_s position;
    nuvec_s found = v000;
    out->target = NULL;
    if (g_unk0105d198) {
        g_unk0105d198 = 0;
    } else {
        ItemObjIndy *other = OBJ(Obj);
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other = (ItemObjIndy *)((u8 *)other + 0x22d0)) {
            if ((other->flags4c & 1) == 0 || (other->flags4c & 0x2000) == 0 || other->dead != 0 || other == object ||
                ((u8 *)other)[0x218b] == 0) {
                continue;
            }
            if ((CInfo[other->context].flags & 0x8000) != 0 || (*(u32 *)((u8 *)other + 0x1d04) & 0x400) != 0) {
                continue;
            }
            CharConfigIndy *config = other->character_data->config;
            if ((*(u32 *)((u8 *)config + 0x220) & 0x800) == 0) {
                if (other->player == 0xff || (object->flags48 & 0x10004) != 0 || ((other->flags48 ^ object->flags48) & 0x10001) == 0) {
                    continue;
                }
            }
            if (other->context != -1 &&
                (other->context == g_unk00ec6e5c || other->context == g_unk00ec6eb8 || other->context == g_unk00ec6e60)) {
                continue;
            }
            i32 joint = ((i8 *)config)[0x321];
            if ((joint == 0 || ((((u8 *)other)[0x1a40] & 0x80) != 0 && (u8)FUN_007adb60(other->model, joint))) && joint != -1) {
                position = *(nuvec_s *)&other->joints[joint].m30;
            } else {
                position = other->centre;
            }
            GunScreenPoint(screen, &position, &point);
            dx = point.x - object->cursor.x;
            if (FUN_0085c670(dx) < 0.1f) {
                dy = point.y - object->cursor.y;
                if (FUN_0085c670(dy) < 0.2f) {
                    distance = dx * dx + dy * dy;
                    if (distance < best) {
                        best = distance;
                        enemy = other;
                        found = position;
                    }
                }
            }
        }
        if (enemy != NULL) {
            out->target = enemy;
            out->position = found;
            out->kind = 4;
            out->part = -1;
        }
    }

    GunManagerIndy *manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, obstacle_gizmotype_id);
    if (manager != NULL) {
        for (GunObstacleIndy *gizmo = GIZMO(GunObstacleIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunObstacleIndy, gizmo->next)) {
            if (gizmo->active && gizmo->visible && (gizmo->flags170 & 1) == 0 && (gizmo->flags118 & 0x1800) != 0 &&
                (gizmo->kind == NULL || gizmo->kind->state != 2)) {
                GunScreenPoint(screen, &gizmo->position, &point);
                if (point.z > 0.0f) {
                    dx = point.x - object->cursor.x;
                    if (FUN_0085c670(dx) < 0.1f) {
                        dy = point.y - object->cursor.y;
                        if (FUN_0085c670(dy) < 0.2f) {
                            distance = dx * dx + dy * dy;
                            if (distance < best) {
                                best = distance;
                                obstacle = gizmo;
                            }
                        }
                    }
                }
            }
        }
        if (obstacle != NULL) {
            out->target = obstacle;
            out->position = obstacle->position;
            out->kind = 3;
            out->part = ((u32)obstacle->flags170 >> 10) | ~1;
        }
    }

    manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, blowup_gizmotype_id);
    if (manager != NULL) {
        for (GunBlowupIndy *gizmo = GIZMO(GunBlowupIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunBlowupIndy, gizmo->next)) {
            if ((gizmo->flagsd4 & 2) != 0 || !gizmo->active || !gizmo->visible) {
                continue;
            }
            if (gizmo->unk18 == NULL && g_unk00f08094 == 0) {
                continue;
            }
            if (g_unk01058620 != NULL && g_unk01058620(object_, gizmo)) {
                continue;
            }
            u64 flags = gizmo->type->flags;
            if ((flags & 0x10100) != 0) {
                u64 has = g_unk010585f0 != 0 ? FUN_0079a270(object_) : PlayerItems_GetAllCarriedItemFlags(object_);
                if ((has & 0x400000000) == 0) {
                    continue;
                }
                if (g_unk0105d188 != NULL && g_unk0105d188(g_unk00ec7a2c) == 0) {
                    continue;
                }
            } else if ((flags & 0x100000) != 0) {
                if ((bolt->flags & 2) == 0) {
                    continue;
                }
            } else if ((flags & 0x840) == 0) {
                continue;
            }
            GunScreenPoint(screen, &gizmo->position, &point);
            if (point.z > 0.0f) {
                dx = point.x - object->cursor.x;
                if (FUN_0085c670(dx) < 0.1f) {
                    dy = point.y - object->cursor.y;
                    if (FUN_0085c670(dy) < 0.2f) {
                        distance = dx * dx + dy * dy;
                        if (distance < best) {
                            best = distance;
                            blowup = gizmo;
                        }
                    }
                }
            }
        }
        if (blowup != NULL) {
            out->target = blowup;
            out->position = blowup->position;
            out->kind = 1;
            if ((blowup->type->flags & 0x40000) != 0) {
                look = 0;
            } else {
                look = 1;
                out->part = blowup->parts != NULL ? blowup->parts->FUN_008062d0() : -1;
            }
        }
    }

    if (g_unk0106017c != NULL && g_unk0106017c(object_, g_unk00ec7a30) && g_unk00f08094 != 0) {
        manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, g_unk00ec6520);
        if (manager != NULL) {
            for (GunItemIndy *gizmo = GIZMO(GunItemIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunItemIndy, gizmo->next)) {
                if (gizmo->visible && gizmo->active && (gizmo->flagsdc & 1) == 0 && (gizmo->flagsda & 0x20) == 0 &&
                    (gizmo->type->flags & 0x10c000000) == 0) {
                    GunScreenPoint(screen, &gizmo->position, &point);
                    if (point.z > 0.0f) {
                        dx = point.x - object->cursor.x;
                        if (FUN_0085c670(dx) < 0.1f) {
                            dy = point.y - object->cursor.y;
                            if (FUN_0085c670(dy) < 0.2f) {
                                distance = dx * dx + dy * dy;
                                if (distance < best) {
                                    best = distance;
                                    item = gizmo;
                                }
                            }
                        }
                    }
                }
            }
            if (item != NULL) {
                out->target = item;
                out->position = item->position;
                out->kind = 5;
                out->part = -1;
                look = 1;
            }
        }
    }

    // Is there a wall in the way?
    if (out->target != NULL) {
        out->blocked = 0;
        if (look) {
            nuvec_s from;
            nuvec_s to;
            nuvec_s delta;
            from.x = object->centre.x;
            from.y = (*(f32 *)((u8 *)object + 0x20e8) + object->centre.y) * 0.5;
            from.z = object->centre.z;
            NuVecSub(&to, &out->position, &from);
            delta = to;
            if (NewRayCastScaleYMask(&from, &delta, 0.0f, 1.0f, 0, 0x1f, 0xffff)) {
                if (!(out->kind == 3 && FUN_007d5c20(out->target, &from, &delta, &to, FUN_0099e7b0())) &&
                    !(out->kind == 1 && FUN_007f8580(out->target, &from, &delta, &to, FUN_0099e7b0()))) {
                    out->blocked = 2;
                }
            }
        }
    }
    return out->target;
}
