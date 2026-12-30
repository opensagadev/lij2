// from lb1 batman/unk_0041d1c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct AIGROUP_s;
struct AIPATHCNX_s;
struct AIPATH_s;
class FadeBase;
struct PlayerObj005a2b30;
struct Unk631c30Obj;
struct Unk_GameObject50;
struct Unk_GameObject54;
struct PlayerObj005a2b30;
struct Unk631c30Obj;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nugspline_s {
    u8 pad00[0x4];
    char *name; // 0x4
    u8 pad08[0x4];
};

typedef struct AIPATHINFO_s {
    u8 pad00[0xe];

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
    u8 pad14[0x8];
} AIPATHINFO;

struct SPLINEPOS_s {
    // size 0x20
    struct nugspline_s *spline;
    u8 pad04[0x2];
    i8 looping; // 0x6
    u8 pad07;
    f32 distance; // 0x8
    u8 pad0c[0x4];
    nuvec_s position; // 0x10
    f32 along;        // 0x1c
};

struct GAMEPAD_s;
struct nupad_s;

struct GameObject_s {
    u8 pad00[0x50];
    Unk_GameObject50 *p50;      // 0x50
    Unk_GameObject54 *p54;      // 0x54
    u16 facing_angle;           // 0x58
    u16 movement_facing_angle;  // 0x5a
    nuvec_s position;           // 0x5c
    nuvec_s velocity;           // 0x68
    nuvec_s previous_velocity;  // 0x74
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    u8 pad98[0x10];
    f32 scale; // 0xa8
    u8 padac[0x108];
    nuvec_s last_safe_position; // 0x1b4
    u8 pad1c0[0xc];
    nuvec_s respawn_position; // 0x1cc
    u8 pad1d8[0x20];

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

    u8 pad200[0x18];
    f32 previous_floor_height; // 0x218
    u8 pad21c[0x28];
    u16 pitch_angle;    // 0x244
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    char b24c;                // 0x24c
    i8 ground_flags;          // 0x24d
    u8 previous_ground_flags; // 0x24e
    u8 pad24f[0x185];
    struct AIGROUP_s *group; // 0x3d4
    u8 pad3d8[0x10];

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

    u8 pad404[0x7c];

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

    u8 pad484[0x538];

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

    u8 pad9c0[0x1b];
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

    u8 pad9e8[0x5];

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    };

    u8 pad9ee[0x6f6];
    u8 pad10e4[0x10f0 - 0x10e4]; // 0x10e4
    u8 pad10f0[0xf4];
    f32 delayed_turn_timer; // 0x11e4
    u8 pad11e8[0xa4];
    nuvec_s reset_velocity; // 0x128c
    u8 pad1298[0x6c];
    u16 movement_lean_angle; // 0x1304
    u8 pad1306[0x6];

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

    u8 pad1314[0x68];

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    };

    nuvec_s movement_spline_offset;    // 0x139c
    f32 movement_spline_lateral_speed; // 0x13a8
    u8 pad13ac[0x18];
    nuvec_s *context_target_position; // 0x13c4
    u8 pad13c8[0x24];
    f32 run_speed_override;  // 0x13ec
    f32 walk_speed_override; // 0x13f0
    u8 pad13f4[0x18];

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

    u8 pad141c[0x1c];
    f32 offscreen_time; // 0x1438
    u8 pad143c[0x10c];
    f32 f1548; // 0x1548
    u8 pad154c[0x2c];
    void *p1578; // 0x1578
    u8 pad157c[0x2e];
    u16 previous_movement_angle; // 0x15aa
    u8 pad15ac[0x4];
    i16 character_id; // 0x15b0
    u8 pad15b2[0x8];
    i16 excluded_platform_id; // 0x15ba
    u8 pad15bc[0x7];
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x3];
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x80];
};

struct ANIMPACKET_s {
    u8 pad00[0x30];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 pad31[0x17];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct CHEAT_s {
    char *name; // 0x0
    u8 pad04[0x4];
    unsigned __int64 flags; // 0x8
} CHEAT_s;

enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

struct FADETYPE;

struct FADEINFO_s {
    u8 pad00[0x4];
    f32 fade; // 0x4
    u8 pad08[0x8];
    u32 flags; // 0x10
};

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
typedef i32 NUANG;

typedef struct FRAME_PAD {
    u8 pad00[0x4];
    i32 slot; // 0x4
    u8 pad08[0x4];
    i32 id; // 0xc
    u8 pad10[0x70];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad84[0xe];
    u8 analog_left_x; // 0x92
    u8 analog_left_y; // 0x93
    u8 pad94[0x10];
} FRAME_PAD;

struct FADETYPE {
    i32 type;
};

extern i32 g_unk00ec6ec4;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0xcc];
    f32 lateral; // 0x1f4
    i32 pitch;   // 0x1f8
    u8 pad1fc[0x4];
    i32 roll; // 0x200
    u8 pad204[0x10];
    i8 mode; // 0x214
    u8 pad215[0x2b];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x19];
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    u8 pad40[0x14];
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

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

    u16 animation_input_angle; // 0x5c
    u8 pad5e[0x2];
};

struct nugspline_s;
extern "C" f32 FUN_00461df0(f32 f);
float NuFmod(float a, float b);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
i32 FUN_004623f0(f32 dx, f32 dy);
struct GAMECAMERA_s;
extern f32 g_unk00df9e08;
extern f32 g_unk00df9e0c;
extern f32 g_unk00df9e10;
extern f32 g_unk00df9e14;
static f32 NuFabs(f32 f);
struct GameObject_s;

template <class T> static inline T &At(void *base, int off) {
    return *(T *)((char *)base + off);
}

i32 qrand(void);
extern GameObject_s *Player[8];
extern f32 FRAMETIME;

f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

extern i32 MiniCutCam;
extern i32 lb1_var_009cae58;
i32 GetMenuID();
i32 RotDiff(u16 current, u16 target);
extern f32 g_unk009ca98c;
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void MoveSplinePosition(struct SPLINEPOS_s *position, f32 distance);

void PointAlongSpline(nugspline_s *spline, f32 along, nuvec_s *position, u16 *angle, u16 *pitch, i32 looping);

f32 FUN_00574310(GameObject_s *obj, f32 *out);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

void APIObjectVelocities(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
i32 FUN_00791e10(Unk631c30Obj *o);

struct Unk41f700BoundPad {
    u8 pad00[0x92];
    u8 analog_left_x; // 0x92
    u8 analog_left_y; // 0x93
};

struct Unk41f150Pad {
    Unk41f700BoundPad *bound_pad; // 0x0
    u32 buttons_held;             // 0x4
    u32 buttons_pressed;          // 0x8
    u8 pad0c[0x19];
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    u8 pad40[0x14];
    void *operator_data;      // 0x54
    u16 previous_input_angle; // 0x58

    union {
        u16 flags5a; // 0x5a

        struct {
            u16 flags5a_0 : 3;
            u16 waggle : 1;
            u16 flags5a_4 : 2;
            u16 magnitude_changed : 1;
            u16 flags5a_7 : 9;
        };
    };

    u16 animation_input_angle; // 0x5c
    u8 pad5e[0x2];
};

struct Unk41f150SplinePos {
    u8 pad00[0x1f84];
    void *spline; // 0x1f84
    u8 pad1f88[0x2];
    i8 looping; // 0x1f8a
    u8 pad1f8b[0x15];
    f32 along; // 0x1fa0
};

struct Unk41f150GameChar {
    u8 pad00[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u8 padb4[0x7c];
    f32 banking; // 0x130
    u8 pad134[0x8];

    union {
        u32 flags13c; // 0x13c

        struct {
            u32 flags13c_0 : 3;
            u32 no_tiptoe : 1;
            u32 flags13c_4 : 3;
            u32 dont_move : 1;
            u32 flags13c_8 : 24;
        };
    };

    u8 pad140[0x4];

    union {
        u32 flags144; // 0x144

        struct {
            u32 flags144_0 : 3;
            u32 flag144_8 : 1;
            u32 flags144_4 : 28;
        };
    };

    u32 flags148_0 : 29; // 0x148
    u32 on_rails : 1;    // 0x148
    u32 flags148_30 : 2; // 0x148
};

struct Unk41f150CharData {
    u8 pad00[0x4];

    union {
        u32 model_flags; // 0x04

        struct {
            u32 model_flags_0 : 5;
            u32 protocol : 1;
            u32 model_flags_6 : 7;
            u32 vehicle : 1;
            u32 model_flags_14 : 18;
        };
    };

    u8 pad08[0x24];
    Unk41f150GameChar *game_character; // 0x2c
};

struct Unk41f150Obj;

struct Unk41f700Techno {
    u8 pad00[0x127];
    u8 target_mode; // 0x127
    u8 pad128[0x34];
    Unk41f150Obj *controlled_player; // 0x15c
};

struct Unk41f150Obj {
    u8 pad00[0x1c4];
    nuvec_s ai_movement_position; // 0x1c4
    u8 pad1d0[0x1f];
    u8 ai_goal_speed_mode;  // 0x1ef
    u8 ai_movement_stopped; // 0x1f0
    u8 pad1f1[0xab];
    void *ai_movement_look_target; // 0x29c

    union {
        u32 ai_flags; // 0x480

        struct {
            u32 ai_flags_0 : 3;
            u32 ai_following_formation : 1;
            u32 ai_flags_4 : 14;
            u32 ai_zero_acceleration : 1;
            u32 ai_intermediate_target : 1;
            u32 ai_flags_20 : 12;
        };
    };

    u8 pad2a4[0x52c];
    nuvec_s context_position; // 0x7d0
    u8 pad7dc[0x28];
    f32 turn_braking; // 0x804
    u8 pad808[0x2d];
    Unk41f700Techno *techno; // 0x835
    u8 pad839[0x1b];
    i8 character_context; // 0x854
    u8 pad855;
    u8 context_state; // 0x856
    u8 pad857[0xf];
    u8 tag_flags_0 : 1;  // 0x866
    u8 tag_disabled : 1; // 0x866
    u8 tag_flags_2 : 6;  // 0x866
    u8 pad867[0xec9];
    Unk41f150Pad *pad; // 0x1730
    u8 pad1734[0xb4];
    f32 delayed_turn_timer; // 0x17e8
    u8 pad17ec[0x24c];
    u16 movement_lean_angle; // 0x1a38
    u8 pad1a3a[0x6];
    u32 flags130c; // 0x1a40
    u8 pad1a44[0x12];
    u8 vehicle_secondary_hp; // 0x1a56
    u8 pad1a57[0x1fd];
    Unk41f150SplinePos movement_spline_position; // 0x1c54
    nuvec_s movement_spline_offset;              // 0x1c74
    f32 movement_spline_lateral_speed;           // 0x1c80
    u8 pad1c84[0x18];
    void *context_target_position; // 0x1c9c
    u8 pad1ca0[0x24];
    f32 run_speed_override;  // 0x1cc4
    f32 walk_speed_override; // 0x1cc8
    u8 pad1ccc[0x18];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 portal_flags_0 : 29;
            u32 catch_up_forbidden : 1;
            u32 portal_flags_30 : 2;
        };
    };

    union {
        u32 flags_ef0; // 0x1410

        struct {
            u32 flags1410_0 : 8;
            u32 dont_move : 1;
            u32 flags1410_9 : 5;
            u32 catch_up : 1;
            u32 flags1410_15 : 17;
        };
    };

    union {
        u32 flags_ef4; // 0x1414

        struct {
            u32 flags1414_0 : 24;
            u32 flag1414_24 : 1;
            u32 flags1414_25 : 3;
            u32 flag1414_10000000 : 1;
            u32 flags1414_29 : 3;
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u8 flags1418_0 : 2;
            u8 can_move_when_deactivated : 1;
            u8 flags1418_3 : 5;
        };

        struct {
            u32 : 14;
            u32 flag1418_14 : 1;
            u32 : 13;
            u32 flag1418_28 : 1; // FUN_005f9060
        };
    };

    u8 pad1cf4[0x1c];
    f32 offscreen_time; // 0x1d10
    u8 pad1d14[0x17c];
    void *p1578; // 0x1e90
    u8 pad1e94[0x20];

    union {
        u16 lift_clear_state;  // 0x159c
        u8 terrain_contact[2]; // 0x159c, NewTerrainScaleYMask hit flags
    };

    u8 pad1eb6[0xc];
    u16 previous_movement_angle; // 0x1ec2
    u8 pad1ec4[0x16];
    i16 excluded_platform_id; // 0x1eda
    u8 pad1edc[0x6];
    u8 movement_mode; // 0x1ee2
    u8 pad1ee3[0x4];
    i8 current_hp; // 0x1ee7
    u8 pad1ee8[0xdc];
    Unk41f150CharData *character_data; // 0x1fc4
    u16 facing_angle;                  // 0x1fc8
    u16 movement_facing_angle;         // 0x1fca
    nuvec_s position;                  // 0x1fcc
    nuvec_s velocity;                  // 0x1fd8
    nuvec_s previous_velocity;         // 0x1fe4
    nuvec_s collision_position;        // 0x1ff0
    nuvec_s start_position;            // 0x1ffc
    nuvec_s initial_position;          // 0x2008
    u8 pad2014[0xdc];

    union {
        nuvec_s lower_position; // 0x19c

        struct {
            f32 lower_position_x;
            f32 lower_position_y; // 0x1a0
        };
    };

    u8 pad20fc[0x3c];

    union {
        u32 flags1f8; // 0x1f8

        struct {
            u32 flags1f8_0 : 10;
            u32 creature : 1;
            u32 flags1f8_11 : 21;
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 flags1fc_0 : 7;
            u32 player_active : 1;
            u32 flag1fc_100 : 1;
            u32 flags1fc_9 : 7;
            u32 flag1fc_10000 : 1;
            u32 flags1fc_17 : 15;
        };

        struct {
            u32 : 3;
            u32 flag1fc_3 : 1;
            u32 flag1fc_4 : 1;
            u32 : 1;
            u32 flag1fc_6 : 1;
        };
    };

    u8 pad2140[0x18];
    f32 previous_floor_height; // 0x2158
    f32 floor_height;          // 0x215c
    u8 pad2160[0x1b];
    u16 pitch_angle;    // 0x217b
    u16 movement_angle; // 0x217d
    u8 pad217f[0x4];
    i8 player_index;          // 0x2183
    u8 ground_flags;          // 0x2184
    u8 previous_ground_flags; // 0x2185
    u8 pad2186[0x5];
    u8 model_draw_result; // 0x218b
    u8 pad218c[0x2];
    u8 dead; // 0x218e
    u8 pad218f;
};

void FUN_00468f40(GameObject_s *obj) {
    Unk41f150Obj *object = (Unk41f150Obj *)obj;
    Unk41f150Pad *pad = object->pad;
    f32 speed;
    f32 distance;
    f32 hover;
    nuvec_s position;
    nuvec_s offset;
    u32 pitch;
    u32 angle;
    i32 diff;
    i32 roll;

    object->previous_floor_height = object->floor_height;
    object->start_position = object->position;
    object->initial_position = object->collision_position;
    object->previous_ground_flags = object->ground_flags;
    pad->previous_input_angle = pad->input_angle;
    pad->previous_input_magnitude = pad->input_magnitude;
    object->previous_movement_angle = object->movement_angle;
    object->flags_ef0 &= ~0x40000;

    if (object->model_draw_result != 0) {
        object->offscreen_time = 0.0f;
    } else {
        object->offscreen_time += FRAMETIME;
    }
    if (object->character_context == 0x2b) {
        f32 braking = object->turn_braking;
        object->turn_braking = braking + FRAMETIME;
    }

    if ((f64)object->run_speed_override != 1000000000.0) {
        speed = object->run_speed_override;
    } else {
        speed = object->character_data->game_character->run_speed;
    }
    distance = FRAMETIME * speed;
    MoveSplinePosition((struct SPLINEPOS_s *)&object->movement_spline_position, distance);
    PointAlongSpline((nugspline_s *)object->movement_spline_position.spline, object->movement_spline_position.along, &position,
                     (u16 *)&angle, (u16 *)&pitch, object->movement_spline_position.looping);
    if (distance < 0.0f) {
        angle += 0x8000;
        pitch = (u16)-pitch;
    }
    object->movement_facing_angle = angle;
    object->movement_angle = object->facing_angle = SeekRot(object->facing_angle, angle, g_unk00df9e0c);
    object->pitch_angle = SeekRot(object->pitch_angle, -pitch, g_unk00df9e0c);

    object->movement_spline_lateral_speed =
        SeekValF(object->movement_spline_lateral_speed, -object->movement_spline_offset.x, g_unk00df9e10);
    object->movement_spline_offset.x += object->movement_spline_lateral_speed * FRAMETIME;
    if (object->movement_spline_offset.x != 0.0f || object->movement_spline_offset.y != 0.0f || object->movement_spline_offset.z != 0.0f) {
        NuVecRotateX(&offset, &object->movement_spline_offset, object->pitch_angle);
        NuVecRotateY(&offset, &offset, object->movement_angle);
        NuVecAdd(&position, &position, &offset);
    }

    if ((object->flags_ef4 & 0x8000) != 0) {
        hover = FUN_00574310(obj, 0);
        hover += object->collision_position.y - object->lower_position_y;
        object->floor_height = GameShadow(obj, &position, g_unk009ca98c, 0x1f);
        if (object->floor_height == 2000000.0) {
            position.y = SeekValF(object->position.y, hover, 5.0f);
        } else {
            hover += object->floor_height;
            position.y = SeekValF(object->position.y, hover, 5.0f);
            if (position.y < object->floor_height) {
                position.y = object->floor_height;
            }
        }
    }
    if (object->delayed_turn_timer > 0.0f && FUN_00791e10((Unk631c30Obj *)obj) == 0 && object->character_context != 0x36 &&
        object->character_context != 0x3a) {
        object->delayed_turn_timer -= FRAMETIME;
    }

    SeekVec(&object->position, &object->position, &position, g_unk00df9e08);
    NuVecSub(&object->velocity, &object->position, &object->start_position);
    NuVecScale(&object->velocity, &object->velocity, 1.0f / FRAMETIME);
    object->movement_mode = 0;

    if (object->character_data->game_character->banking > 0.0f) {
        if (object->character_context != 0x2a && object->character_context != 0x36 && object->character_context != 0x3a) {
            roll = (i32)((f32)(RotDiff(object->previous_movement_angle, object->movement_angle) *
                               object->character_data->game_character->banking) /
                         FRAMETIME);
            f32 lateral = object->movement_spline_lateral_speed;
            roll += (i32)(lateral * g_unk00df9e14);
        } else {
            roll = 0;
        }
        object->movement_lean_angle = SeekRot(object->movement_lean_angle, roll, 5.0f);
    }
    APIObjectVelocities(obj);
    GameObjectOrigin(obj);
}

struct CHARCONTEXTINFO_s;
typedef struct CHARCONTEXTINFO_s CHARCONTEXTINFO;
extern CHARCONTEXTINFO *CInfo;
extern u32 g_unk00ec63d8;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_DLEFT;
extern "C" u32 GAMEPAD_DRIGHT;
extern u32 GAMEPAD_LIFT;
extern f32 g_unk00ec6418;
extern f32 g_unk00ec7a34;
extern f32 ai_moveradius;
extern f32 drop_back_in_timer;
extern u16 g_unk01056ba4[2];
extern f32 g_unk01056b90[2];
extern u16 g_unk01056ba0[2];
extern f32 g_unk01056b98[2];
extern f32 g_unk01056bb8[2];
extern i32 LIFTPLAYER;
extern u16 g_unk0105d580[2];
extern f32 lb1_var_00acb6b4[2];
f32 FUN_0078eaa0(PlayerObj005a2b30 *object);
i32 GamePad_Waggle(GAMEPAD_s *pad);
i32 FUN_004590e0();
NUANG NuAngSub(NUANG a, NUANG b);

void ShoveSystemCheckGameObject(struct gameobject_s *);
typedef void (*ShoveSystemCheckGameObject_fn)(GameObject_s *game_object);

i32 MovePlayer_Rails(GameObject_s *obj);
void FUN_0057e6b0(GameObject_s *go);
i32 FUN_0057f360(char *o);
void FUN_00591650(GameObject_s *obj);
void FUN_0058cbc0(struct Unk4d1100Obj *object);
i32 FUN_0057e550(GameObject_s *obj);

void MovePlayer(GameObject_s *obj) {
    Unk41f150Obj *object = (Unk41f150Obj *)obj;
    Unk41f150Pad *pad = object->pad;
    i32 analog_x;
    i32 analog_y;
    i32 menu_id;
    i32 index;
    f32 x;
    f32 z;
    f32 magnitude;
    f32 inverse;
    f32 speed;
    f32 run_speed;
    f32 walk_speed;
    nuvec_s input;
    nuvec_s axis;
    nuvec_s delta;
    i32 angle;

    Unk41f700BoundPad *bound_pad = pad->bound_pad;
    object->flags130c &= ~0x800000;
    if (bound_pad != NULL) {
        analog_x = bound_pad->analog_left_x;
        analog_y = bound_pad->analog_left_y;
    } else {
        analog_x = analog_y = 0;
    }
    if (pad->input_magnitude != pad->previous_input_magnitude) {
        pad->magnitude_changed = 1;
    }
    object->previous_floor_height = object->floor_height;
    object->start_position = object->position;
    object->initial_position = object->collision_position;
    object->previous_ground_flags = object->ground_flags;
    pad->previous_input_angle = pad->input_angle;
    pad->previous_input_magnitude = pad->input_magnitude;
    object->previous_movement_angle = object->movement_angle;
    object->flags_ef0 &= ~0x40000;
    if (object->model_draw_result != 0) {
        object->offscreen_time = 0.0f;
    } else {
        object->offscreen_time += FRAMETIME;
    }
    if (object->character_context == 0x2b) {
        object->turn_braking += FRAMETIME;
    }
    if (!object->flag1414_10000000) {
        if (object->dead) {
            if (object->character_data->game_character->on_rails) {
                MovePlayer_Rails(obj);
            }
            return;
        }
        pad->waggle = 0;
        pad->waggle_magnitude = 0.0f;
        object->excluded_platform_id = -1;
        object->catch_up = 0;
        menu_id = GetMenuID();
        if (object->player_active && !object->flag1fc_100) {
            if (FadeSys.fade > 0.0f || lb1_var_009cae58 != 0 || MiniCutCam == 2 ||
                (menu_id != -1 && menu_id != 14 && menu_id != 15 && menu_id != 16)) {
                input.x = input.z = 0.0f;
                pad->input_mode = 1;
                pad->input_direction_x = pad->input_direction_z = pad->input_magnitude = 0.0f;
            } else if ((i32)object->pad == FUN_004590e0()) {
                pad->input_magnitude = 0.0f;
            } else {
                if ((pad->buttons_held & (g_unk00ec63d8 | GAMEPAD_DDOWN | GAMEPAD_DLEFT | GAMEPAD_DRIGHT)) != 0) {
                    x = (pad->buttons_held & GAMEPAD_DLEFT) != 0 ? -127.5f : (pad->buttons_held & GAMEPAD_DRIGHT) != 0 ? 127.5f : 0.0f;
                    z = (pad->buttons_held & GAMEPAD_DDOWN) != 0 ? -127.5f : (pad->buttons_held & g_unk00ec63d8) != 0 ? 127.5f : 0.0f;
                    if (x != 0.0f || z != 0.0f) {
                        pad->input_mode = 1;
                    }
                } else {
                    x = (f32)((f64)analog_x - 127.5);
                    z = (f32) - ((f64)analog_y - 127.5);
                    if (x * x + z * z < 1806.25) {
                        z = x = 0.0f;
                    } else if (x != 0.0f || z != 0.0f) {
                        pad->input_mode = 2;
                    }
                }
                input.x = (f32)(x * (f64)0.007843138f);
                input.z = (f32)(z * (f64)0.007843138f);
                angle = FUN_004623f0(input.x, input.z);
                axis.x = axis.y = 0.0f;
                axis.z = NuFabs(input.x) > NuFabs(input.z) ? NuFabs(input.x) : NuFabs(input.z);
                NuVecRotateY(&input, &axis, angle);
                magnitude = FUN_00461df0(input.x * input.x + input.z * input.z);
                if (magnitude < (f64)0.2f) {
                    speed = 0.0f;
                } else if (object->character_data->protocol && ((object->player_index != -1 && object->vehicle_secondary_hp < 3) ||
                                                                (object->player_index == -1 && object->current_hp < 3))) {
                    speed = object->character_data->game_character->walk_speed;
                } else if (magnitude < 0.5f && !object->character_data->game_character->no_tiptoe) {
                    speed = object->character_data->game_character->tiptoe_speed;
                } else if (magnitude < (f64)0.8f) {
                    speed = object->character_data->game_character->walk_speed;
                } else {
                    speed = object->character_data->game_character->run_speed;
                }
                index = -1;
                if ((char *)object == ((char **)Player)[0]) {
                    index = 0;
                } else if ((char *)object == ((char **)Player)[1]) {
                    index = 1;
                }
                if (index != -1) {
                    if (pad->input_mode == 1) {
                        if (g_unk01056bb8[index] <= 0.0f ||
                            (speed != 0.0f && (speed != g_unk01056b98[index] || pad->input_angle != g_unk01056ba4[index]))) {
                            g_unk01056b90[index] = g_unk01056b98[index];
                            g_unk01056ba0[index] = g_unk01056ba4[index];
                            g_unk01056b98[index] = pad->input_magnitude;
                            g_unk01056ba4[index] = pad->input_angle;
                            g_unk01056bb8[index] = g_unk00ec6418;
                        }
                    } else {
                        g_unk01056b90[index] = g_unk01056b98[index];
                        g_unk01056ba0[index] = g_unk01056ba4[index];
                        g_unk01056b98[index] = pad->input_magnitude;
                        g_unk01056ba4[index] = pad->input_angle;
                        g_unk01056bb8[index] = 0.0f;
                    }
                }
                pad->input_magnitude = speed;
                pad->input_direction_z = input.x;
                pad->input_direction_x = input.z;
                if (pad->input_magnitude > 0.0f) {
                    pad->input_angle = FUN_004623f0(pad->input_direction_z, input.z);
                }
                pad->waggle = GamePad_Waggle((GAMEPAD_s *)object->pad);
                pad->waggle_magnitude = (char *)object == ((char **)Player)[0] || (char *)object == ((char **)Player)[1]
                                            ? FUN_0078eaa0((PlayerObj005a2b30 *)object)
                                            : 0.0f;
            }
        } else {
            if (object->dont_move) {
                pad->input_magnitude = 0.0f;
                object->pad->buttons_held = 0;
                object->pad->buttons_pressed = 0;
            } else if (object->ai_movement_stopped == 1) {
                pad->input_direction_x = pad->input_direction_z = pad->input_magnitude = 0.0f;
                pad->input_mode = 1;
            } else if (object->character_context == 0x17 && !object->can_move_when_deactivated) {
                pad->input_magnitude = 0.0f;
            } else {
                if (object->character_context == 0x43 && object->context_state == 5 && object->p1578 != NULL) {
                    if (object->ai_movement_position.x == object->position.x && object->ai_movement_position.y == object->position.y &&
                        object->ai_movement_position.z == object->position.z) {
                        pad->input_angle = 0;
                        pad->input_direction_x = pad->input_direction_z = pad->input_magnitude = 0.0f;
                    } else {
                        magnitude = NuVecDist(&object->ai_movement_position, &object->context_position, NULL);
                        pad->input_magnitude = magnitude / ai_moveradius;
                        if (pad->input_magnitude > 1.0f) {
                            pad->input_magnitude = 1.0f;
                        }
                        pad->input_angle = 0;
                        pad->input_direction_x = pad->input_direction_z = 0.0f;
                    }
                } else {
                    delta.x = object->ai_movement_position.x - object->position.x;
                    delta.z = object->ai_movement_position.z - object->position.z;
                    if (delta.x == 0.0f && delta.z == 0.0f) {
                        pad->input_angle = 0;
                        pad->input_direction_x = pad->input_direction_z = pad->input_magnitude = 0.0f;
                    } else {
                        magnitude = FUN_00461df0(delta.x * delta.x + delta.z * delta.z);
                        pad->input_magnitude = magnitude / ai_moveradius;
                        if (pad->input_magnitude > 1.0f) {
                            pad->input_magnitude = 1.0f;
                        }
                        inverse = 1.0f / magnitude;
                        pad->input_direction_x = inverse * delta.x;
                        inverse *= delta.z;
                        pad->input_direction_z = inverse;
                        pad->input_angle = FUN_004623f0(pad->input_direction_x, inverse);
                        pad->input_angle = NuAngSub(pad->input_angle, At<NUANG>(GameCam, 0x4c));
                    }
                }
                pad->input_mode = 1;
            }
            if (object->context_target_position != NULL) {
                pad->input_magnitude = 0.0f;
            } else {
                run_speed = object->run_speed_override != 1000000000.0 ? object->run_speed_override
                                                                       : object->character_data->game_character->run_speed;
                walk_speed = object->walk_speed_override != 1000000000.0 ? object->walk_speed_override
                                                                         : object->character_data->game_character->walk_speed;
                if (object->ai_zero_acceleration) {
                    pad->input_magnitude = 0.0f;
                } else {
                    pad->input_magnitude *= run_speed;
                }
                if (!object->ai_intermediate_target && pad->input_magnitude < object->character_data->game_character->tiptoe_speed * 0.5) {
                    pad->input_magnitude = 0.0f;
                }
                if (!object->ai_following_formation) {
                    if (object->ai_goal_speed_mode != 0) {
                        if (object->ai_goal_speed_mode == 1) {
                            if (pad->input_magnitude > walk_speed) {
                                pad->input_magnitude = walk_speed;
                            }
                        } else if (object->ai_goal_speed_mode == 2) {
                            if (pad->input_magnitude > object->character_data->game_character->tiptoe_speed) {
                                pad->input_magnitude = object->character_data->game_character->tiptoe_speed;
                            }
                        }
                    }
                }
                if (!object->creature && !object->catch_up_forbidden &&
                    (object->offscreen_time >= g_unk00ec7a34 ||
                     (object->model_draw_result == 0 && !object->tag_disabled && drop_back_in_timer > 0.0f)) &&
                    pad->input_magnitude + (f64)0.001f >= walk_speed) {
                    object->catch_up = 1;
                }
            }
            object->pad->operator_data = object->ai_movement_look_target;
        }
        if (object->player_active && ((char *)object == ((char **)Player)[0] || (char *)object == ((char **)Player)[1]) &&
            (menu_id == 14 || menu_id == 15 || menu_id == 16)) {
            index = (char *)object != ((char **)Player)[0];
            lb1_var_00acb6b4[index] = pad->input_magnitude;
            g_unk0105d580[index] = pad->input_angle;
            pad->input_mode = 1;
            pad->input_magnitude = 0.0f;
            pad->input_direction_x = pad->input_direction_z = 0.0f;
        }
        if (pad->input_magnitude > 0.0f) {
            pad->animation_input_magnitude = pad->input_magnitude;
            pad->animation_input_angle = pad->input_angle;
        }
        if (object->character_context == 0x3b || object->character_context == 0x1fbd) {
            return;
        }
        object->movement_mode = 2;
        ((ShoveSystemCheckGameObject_fn)ShoveSystemCheckGameObject)(obj);
        if (object->character_data->game_character->flag144_8) {
            FUN_0057e6b0(obj);
        } else if (!FUN_0057e550(obj) && !MovePlayer_Rails(obj) && !FUN_0057f360((char *)obj)) {
            if (object->character_data->vehicle) {
                FUN_00591650(obj);
            } else {
                FUN_0058cbc0((struct Unk4d1100Obj *)obj);
            }
        }
        if (LIFTPLAYER != 0 && menu_id == -1 && !object->dead && object->character_context != 0x2b &&
            !object->character_data->game_character->dont_move && (CInfo[object->character_context].flags & 0x10000000000) == 0 &&
            object->player_active && (pad->buttons_held & GAMEPAD_LIFT) != 0 && (i32)pad != FUN_004590e0()) {
            if (object->character_context == 0x51 && object->techno != NULL && object->techno->target_mode == 1 &&
                object->techno->controlled_player != NULL) {
                object->techno->controlled_player->position.y += FRAMETIME * 1.5;
                object->techno->controlled_player->velocity.y = 0.0f;
                object->techno->controlled_player->ground_flags = 0;
                object->techno->controlled_player->lift_clear_state = 0;
                if (object->techno->controlled_player->character_context == 0x33) {
                    object->techno->controlled_player->character_context = -1;
                }
            } else {
                object->position.y += FRAMETIME * 1.5;
                object->velocity.y = 0.0f;
                object->ground_flags = 0;
                object->lift_clear_state = 0;
                if (object->character_context == 0x33) {
                    object->character_context = -1;
                }
            }
        }
        object->flag1fc_10000 = 1;
        object->previous_velocity.x = object->velocity.x;
        object->previous_velocity.y = object->velocity.y;
        object->previous_velocity.z = object->velocity.z;
    }
    APIObjectVelocities(obj);
    GameObjectOrigin(obj);
}

extern i32 g_unk00ec6f18;
extern i32 g_unk00ec6ec0;
extern CHEAT_s g_unk00dfb1b0[71];
extern f32 g_unk00ecf594;
extern i16 g_unk00ec7b70;
extern i16 g_unk00ec7b74;
extern i16 g_unk00ec7b78;
extern i16 g_unk00ec7b7c;
extern "C" i16 LEGOACT_MAGNET_WALK_METAL;
extern f32 g_unk00ecf574;
void FUN_007f0eb0(char *obj, i32 a);
f32 GizBuildItMul(GameObject_s *obj);
f32 GizDig_GetSpeed(struct DigObjView *obj);
f32 FUN_00871d90(char *obj);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_007b7e10(struct Unk5a7970Obj *obj, i32 anim, f32 *out);

void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);

void lb1_fn_005f4e00(GameObject_s *obj);
void lb1_fn_0063a020(GameObject_s *obj);
void AddFootSteps(struct HeadObj *object);

float FUN_007ad2f0(struct CHARACTERMODEL_s *, int);
typedef float (*FUN_007ad2f0_fn)(void *animation_data);

struct Unk00424090Flags {
    u32 low : 15;   // 0x0
    u32 parity : 1; // 0x0
};

void FUN_0046adf0(char *obj) {
    f32 v18 = 1.0f;
    char *ch = *(char **)(obj + 0x1730);
    if (g_unk00ec6f18 != -1) {
        if (*(i8 *)(obj + 0x9db) == g_unk00ec6f18) {
            return;
        }
        if (*(u32 *)(obj + 0x1418) & 0x4000) {
            return;
        }
    }
    FUN_007f0eb0(obj, 0);
    u16 a = *(u16 *)(obj + 0x1fc2);
    u16 b = *(u16 *)(obj + 0xa16);
    char *anim = *(char **)(obj + 0x1fcc);
    *(u16 *)(obj + 0x1fc4) = a;
    *(u16 *)(obj + 0xa18) = b;
    if (!(*(u32 *)(obj + 0x48) & 0x40000)) {
        (*(void (**)(char *))(*(char **)(obj + 0x1fd0) + 0x1c))(obj);
    }
    u16 t = *(u16 *)(obj + 0x1d6);
    if (t != 0xffff && ((t == 0x1a3 && *(u8 *)(obj + 0x9db) != 0x1c) || *(u16 *)(obj + 0x1fc6) == t)) {
        *(u16 *)(obj + 0x1fc6) = *(u16 *)(obj + 0x1d8);
    }
    if (anim == 0) {
        return;
    }
    u8 cl = *(u8 *)(obj + 0x6e);
    if (cl != 0 && *(f32 *)(obj + 0x1e4c) == 0.0f) {
        return;
    }
    if (cl == 1) {
        return;
    }
    f32 sign = 1.0f;
    if (*(u32 *)(obj + 0x1cf8) & 0x40000) {
        sign = -1.0f;
    }
    f32 s10;
    if ((*(void ***)(*(char **)(obj + 0x1fcc) + 0xc))[*(i16 *)(obj + 0x1f68)] == 0) {
        char *c24 = *(char **)(*(char **)(obj + 0x1fd0) + 0x2c);
        if (*(u32 *)(c24 + 0x13c) & 0x100000) {
            s10 = *(f32 *)(obj + 0x146c) * *(f32 *)(obj + 0x70) + *(f32 *)(obj + 0x1464) * *(f32 *)(obj + 0x1fd8);
            if (s10 < 0.0f) {
                s10 = 0.0f;
            }
        } else {
            s10 = *(f32 *)(ch + 0x28);
        }
    } else if (*(u8 *)(obj + 0x9db) == 0x4b) {
        s10 = *(f32 *)(ch + 0x28);
    } else {
        s10 = *(f32 *)(ch + 0x34);
    }
    u8 mode = *(u8 *)(obj + 0x9db);
    f32 m;
    if (mode == 0x2d && *(i32 *)(obj + 0x830) != 0) {
        m = GizBuildItMul((GameObject_s *)obj);
    } else if (*(u8 *)(obj + 0x9db) == 0x64 && *(i32 *)(obj + 0x830) != 0) {
        m = GizDig_GetSpeed((struct DigObjView *)obj);
    } else if (((i8)mode == g_unk00ec6ec0 || (i8)mode == g_unk00ec6ec4) && *(u8 *)(obj + 0x857) != 0) {
        m = FUN_00871d90(obj);
    } else if (mode == 0x43 && *(u8 *)(obj + 0x856) == 5 && Cheat_IsOn(&g_unk00dfb1b0[CHEAT_MAGNETMOVE]) &&
               *(u16 *)(obj + 0x848) != 0xffff &&
               (*(u16 *)(obj + 0x848) == (u16)g_unk00ec7b70 || *(u16 *)(obj + 0x848) == (u16)g_unk00ec7b74 ||
                *(u16 *)(obj + 0x848) == (u16)g_unk00ec7b78 || *(u16 *)(obj + 0x848) == (u16)g_unk00ec7b7c ||
                *(u16 *)(obj + 0x848) == (u16)LEGOACT_MAGNET_WALK_METAL)) {
        m = g_unk00ecf594;
    } else if (*(u8 *)(obj + 0x9db) == 0x4e && Cheat_IsOn(&g_unk00dfb1b0[CHEAT_MAGNETMOVE]) && *(u8 *)(obj + 0x856) == 5 &&
               (*(u16 *)(obj + 0x848) == 0xc6 || *(u16 *)(obj + 0x848) == 0xc8)) {
        m = g_unk00ecf594;
    } else {
        if (FUN_007b7e10((struct Unk5a7970Obj *)obj, 0xe2, &m) == 0) {
            m = 1.0f;
        }
    }
    if ((*(u32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x14c) & 0x80000) && *(i32 *)(obj + 0x1768) == 0) {
        m = 0.0f;
    }
    f32 big = FRAMETIME * 30.0 * m;
    f32 small = FRAMETIME * m;
    if ((*(u32 *)(obj + 0x1418) & 0x20000) && *(u8 *)(obj + 0x9db) == 0x26) {
        v18 = g_unk00ecf574;
    }
    UpdateAnimPacket((struct CHARACTER_MODEL_LAYERS *)anim, (ANIMPACKET_s *)(obj + 8), big * v18, s10 * sign, small,
                     *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0xb4));
    if (*(u8 *)(obj + 0x1fbc) & 4) {
        f32 *p = 0;
        if (*(u8 *)(obj + 0x1fbd) != 0) {
            if (*(u16 *)(obj + 0x1fc0) == 0x5f) {
                p = (f32 *)(obj + 0x1c);
            }
        } else if (*(u16 *)(obj + 0x1fc2) == 0x5f) {
            p = (f32 *)(obj + 8);
        }
        if (p != 0) {
            f32 dur = FUN_007aef20(*(i16 *)(obj + 0x1ec8), 0x5f, 0.0f, 0.0f, 0);
            i32 n = (i32)(dur / (f64)0.3f);
            if (NuFmod(dur, 3.0f) > 0.15f) {
                n++;
            }
            i32 idx = qrand() / (0xffff / n + 1);
            f32 lim = *(i8 *)(*(char **)(*(char **)(*(char **)(obj + 0x1fcc) + 8) + 0x17c) + 0xe) * 0.3f * idx + 1.0f;
            if ((f64)lim < ((FUN_007ad2f0_fn)FUN_007ad2f0)(*(void **)(*(char **)(*(char **)(obj + 0x1fcc) + 0xc) + 0x17c))) {
                *p = lim;
            }
            ((Unk00424090Flags *)(obj + 0x1a3c))->parity = idx;
        }
    }
    lb1_fn_005f4e00((GameObject_s *)obj);
    lb1_fn_0063a020((GameObject_s *)obj);
    AddFootSteps((struct HeadObj *)obj);
}

f32 NuFmod(f32 a, f32 b);
i32 GetMenuID(void);
struct ANIMPACKET_s;
