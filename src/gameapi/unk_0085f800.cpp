// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct BTWorld_s;
struct BoltTypeKw_s;
struct FRAME_PAD;
struct GIZMOSYS_s;
struct JCreature;
struct JModel;
struct JNearest;
struct JPull;
struct JTube;
struct Unk631c30Obj;
struct nupad_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;
struct GAMEPAD_s;
struct nupad_s;

struct GameObject_s {
    u8 pad00[0x40];
    i16 previous_animation; // 0x40
    u8 pad42[0x1a];
    nuvec_s position; // 0x5c
    u8 pad68[0x18];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x16c];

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

    u8 pad200[0x280];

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

    u8 pad484[0x508];
    f32 context_timer; // 0x98c
    u8 pad990[0x8];
    f32 context_duration; // 0x998
    u8 pad99c[0x34];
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

    u8 pad9e8[0x720];
    nuvec_s attack_target_position; // 0x1108
    nuvec_s attack_target_velocity; // 0x1114
    u8 pad1120[0xd4];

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

    u8 pad1208[0x104];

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

    u8 pad1314[0x6];
    u8 b131a; // 0x131a
    u8 pad131b[0xd];
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a[0xe2];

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

    u8 pad141c[0x22c];
};

struct ANIMPACKET_s {
    u8 pad00[0x10];

    union {
        f32 blend_source_time;
        f32 time;
    };

    u8 pad14[0x1c];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 pad31[0x7];

    union {
        i16 previous_animation;
        i16 field_0x38;
    };

    u8 pad3a[0x8];

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    u8 pad44[0x4];
};

struct CHARACTERMODEL_s {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03[0x69];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

typedef struct CHEAT_s {
    u8 pad00[0x8];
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

struct nuvec_s;

struct PLAYERITEM_s {
    u8 pad00[0x27];
    u8 flags; // 0x27
};

extern i32 BonusWinner;
extern i32 lb1_var_g_unk00962144;
extern i32 g_unk00962144;

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];             // 0x0
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    NUVEC target;   // 0x128
    u8 pad134[0xc0];
    f32 lateral; // 0x1f4
    u8 pad1f8[0x48];
} GAMECAMERA;

typedef struct nuvec_s NUVEC;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x56];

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

extern TIMER_s GameTimer;
float NuFmod(float a, float b);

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

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
f32 FUN_0085c960(f32 dx, f32 dy);
extern CHEAT_s lb1_var_00936f10[71];
struct GIZMOSYS_s;
struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad0[0x80]; // 0x0
    u8 pad80[0x2a8c];
    GIZMOSYS_s *gizmo_sys; // 0x2b0c
    u8 pad2b10[0x28b8];
};

extern WORLDINFO_s *WORLD;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct SGO_Action_s {
    u8 pad00[0x4];
    u32 flags; // 0x4
};

extern CHARCONTEXTINFO *CInfo;
struct SGO_Action_s;
extern SGO_Action_s *g_unk00e098fc;
struct ANIMPACKET_s;
struct WORLDINFO_s;
struct JPad;
struct JGameChar;
struct JCharData;
struct JBolt;
struct JObj;

struct JPad {
    u32 pad0[1]; // 0x0
    u8 pad04[0x54];
};

struct JGameChar {
    u32 pad0[41]; // 0x0
    u8 pada4[0xa4];
    u32 flags_148; // 0x148
    u8 pad14c[0xec];
};

struct JCharData {
    u32 pad0[1];     // 0x0
    u32 model_flags; // 0x4
    u8 pad08[0x1c];
    JGameChar *game_character; // 0x24
    u8 pad28[0x18];
};

struct JBolt {
    u32 pad0[1]; // 0x0
    u8 pad04[0x84];
    nuvec_s position; // 0x88
    u8 pad94[0x18];
    nuvec_s direction; // 0xac
};

struct JObj {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e;
    u8 floor_surface; // 0x24f
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects; // 0x253
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870;
    i8 sock_index; // 0x871
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898;
    u8 pad899;
    u8 candidate_count; // 0x89a
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u32 pad97c[3];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u32 pad990[2];
    f32 context_duration; // 0x998
    u32 pad99c[3];
    JObj *force_target; // 0x9a8
    u32 blowup_target;  // 0x9ac
    u32 b9b0;           // 0x9b0
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9bc
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation; // 0x9d0
    u8 pad9d2;
    u8 pad9d3;
    u8 pad9d4;
    u8 turn_direction; // 0x9d5
    u8 pad9d6;
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da;
    u8 character_context; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de;
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags; // 0x9e4
    u32 pad9e8[96];
    u32 glow_pending; // 0xb68
    u32 padb6c[3];
    f32 glow_radius; // 0xb78
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind; // 0xb83
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 pad10e0[19];
    JPad *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObj *takeover_source; // 0x1158
    u32 pad115c[16];
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
    u32 pad11b0[2];
    u32 p11b8; // 0x11b8
    u32 pad11bc[3];
    f32 f11c8; // 0x11c8
    u32 pad11cc[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 pad125c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[35];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;          // 0x130c
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b;
    u8 b131c; // 0x131c
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket; // 0x1325
    u8 pad1326;
    u8 pad1327;
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e; // 0x132e
    u32 pad1330[4];
    f32 turn_seek; // 0x1340
    u32 pad1344[42];
    f32 run_speed_override; // 0x13ec
    u32 pad13f0[7];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u32 pad141c[1];
    u8 use_action; // 0x1420
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x1440
    u32 pad144c[68];
    f32 hover_height_override; // 0x155c
    u32 pad1560[15];
    u16 w159c; // 0x159c
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle; // 0x15aa
    u32 pad15ac[1];
    i16 id; // 0x15b0
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1;
    u8 movement_mode; // 0x15c2
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull; // 0x15fc
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1608
    u32 pad1614[11];
    u16 jump_anim; // 0x1640
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

static f32 NuSinApprox(i32 angle);
extern i32 VehicleArea;
extern nuvec_s v001;
void SetWeaponIn(GameObject_s *object);
void PlayerItems_Consume(struct JObj *object, u8 amount);

int FUN_007901c0(struct GameObject_s *, int);
typedef u16 (*FUN_007901c0_fn)(GameObject_s *object, GAMEPAD_s *pad);

extern GameObject_s *player;
extern nuvec_s v000;
extern f32 FRAMETIME;
i32 qrand(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
struct Unk631c30Obj;
i32 FUN_00791e10(Unk631c30Obj *o);
#define OF(T, off) (*(T *)(o + (off)))
i32 FUN_00786bb0(GameObject_s *object);

struct JHeld {
    u32 pad0[5]; // 0x0
    u8 pad14[0x4];
};

f32 FUN_007aef20(i32, i32, f32, f32, i32);
extern i32 Cheat_IsOn(CHEAT_s *cheat);

static void lb1_fn_FUN_004c0be0(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != 0xff) {
        return;
    }
    if ((object->character_data->model_flags & 0x2000) != 0) {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 1, 0);
    } else {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 2, 0);
    }
    object->b1328 = (u8)bolt_id;
    object->b131a = (u8)flags;
    object->flags_140c |= 0x8000;
    if (bolt != NULL) {
        object->b1329 = ((u8 *)bolt)[0xfe];
    }
    if (object->character_data->game_character->flags_148 & 0x4000) {
        SetWeaponIn((GameObject_s *)object);
    }
    PlayerItems_Consume(object, 1);
}

void FastWeaponOut(GameObject_s *object, i32 force_sound);

void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET_s *packet, i32 animation);

void FUN_008c9910(GameObject_s *object, i32 force_sound);
i32 FUN_00852af0(GameObject_s *obj_);
extern i32 g_unk00ec6e58;
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 a, f32 b, i32 c);
void SetWeaponOut(GameObject_s *object);

struct ItemLinkIndy *FUN_007a3500(struct GameObject_s *, unsigned __int64, unsigned __int64, int, int);
typedef u8 *(*FUN_007a3500_fn)(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void SlowWeaponOut(GameObject_s *object);
void SlowWeaponIn(GameObject_s *object);
#undef OF
#define OF(T, off) (*(T *)((char *)object + (off)))

struct MoveCharConfig {
    char pad0[0xbc]; // 0x0
    u8 padbc[0x8c];
    u32 flags_148; // 0x148
    u8 pad14c[0xc8];
};

struct MoveCharacter {
    char pad0[4];    // 0x0
    u32 model_flags; // 0x4
    u8 pad08[0x1c];
    MoveCharConfig *config; // 0x24
};

struct MovePad {
    u8 pad00[0x5c];
};

struct MoveObj;

struct MoveObj {
    u8 pad00[0x48];

    union {
        u8 flags_1f8; // 0x1f8
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc; // 0x1fc

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1; // 0x80
            u32 mid : 4;
            u32 character : 1; // 0x1000
        } b1fc;
    };

    u8 pad50[0x1c];
    i8 player_index; // 0x6c
    u8 pad6d;
    u8 dead; // 0x6e
    u8 pad6f[0x23];
    nuvec_s position; // 0x92
    u8 pad9e[0x766];
    f32 context_timer; // 0x804
    u8 pad808[0x8];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    u8 pad84a[0x8];

    union {
        u8 character_context; // 0x9db
        i8 context_id;
    };

    u8 pad853[0xeb1];
    nuvec_s attack_target_position; // 0x1704
    u8 pad1710[0x4];
    u32 attack_target_velocity[3]; // 0x1714
    u8 pad1720[0x10];
    MovePad *pad; // 0x1730
    u8 pad1734[0x134];
    f32 quick_shoot_timer; // 0x1868
    u8 pad186c[0x1d0];

    union {
        u32 flags_e20; // 0x130c

        struct {
            u32 low : 7;
            u32 choke : 1;          // 0x80
            u32 lightning : 1;      // 0x100
            u32 take_over : 1;      // 0x200
            u32 highlight_only : 1; // 0x400
            u32 mid : 9;
            u32 glowing : 1; // 0x100000
        } e20;
    };

    u8 pad1a40[0x17];
    u8 bolt_fire_phase; // 0x1a57
    u8 pad1a58[0x48a];
    u8 movement_mode; // 0x1ee2
    u8 pad1ee3[0xa1];
    char pad0[0x8]; // 0x1f84
    u8 pad1f8c[0x44];
    MoveCharacter *character_data; // 0x1fd0
    u8 pad1fd4[0x4];
    f32 velocity_x; // 0x1fd8
    f32 velocity_y; // 0x1fdc
    f32 velocity_z; // 0x1fe0
    u8 pad1fe4[0xc];
    nuvec_s collision_position; // 0x1ff0
};

static inline f32 MoveFabs(f32 value);

struct Unk004cb750Src {
    char pad0[0x58]; // 0x0
    u8 pad58[0xc];
};

struct Unk004cb750Obj {
    char pad0[0x1108]; // 0x0
    u8 pad1108[0x204];
    u32 flags; // 0x130c
};

f32 NuFmod(f32 a, f32 b);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);

union MoveFloatBits {
    f32 f;
    u32 u;
};

static inline f32 MoveFabs(f32 value) {
    MoveFloatBits in;
    MoveFloatBits out;
    in.f = value;
    out.u = in.u & 0x7fffffff;
    return out.f;
}

struct MvActInfo004cab90 {
    u8 pad00[0x1f88];
    u32 flags; // 0x1f88
};

struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;

struct MoveBolt {
    char pad0[0x10]; // 0x0
    f32 speed;       // 0x10
    f32 duration;    // 0x14
    u8 pad18[0x40];
    u64 flags; // 0x58
};

int FUN_0085d730(struct GameObject_s *, struct GameObject_s *);
typedef i32 (*FUN_0085d730_fn)(char *a, char *b);

i32 lb1_fn_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src);

struct Unk004cb7e0Src {
    char pad0[0x30]; // 0x0
    u8 pad30[0x5c];
};

struct Unk004cb7e0Obj {
    char pad0[0x1108];              // 0x0
    nuvec_s attack_target_position; // 0x1108
    nuvec_s attack_target_velocity; // 0x1114
    u8 pad1120[0x1ec];
    u32 flags; // 0x130c
};

int FUN_0085c5d0(struct GameObject_s *, struct ShootPartIndy *);
typedef i32 (*FUN_0085c5d0_fn)(Unk004cb7e0Obj *object, Unk004cb7e0Src *target);

struct MoveBoltSys {
    char pad0[0x14];                                        // 0x0
    void (*shoot_origin)(MoveObj *object, nuvec_s *origin); // 0x14
    i32 (*shoot_direction)(MoveObj *object, nuvec_s *direction, MoveBolt *bolt);
};

int FUN_00860c20(struct GameObject_s *);
typedef i32 (*FUN_00860c20_fn)(GameObject_s *obj_, i32 fallback);

struct BTWorld_s;
struct BoltTypeKw_s;

struct BoltTypeIndy *FUN_00860550(int, struct WORLDINFO_s *);
typedef BoltTypeKw_s *(*FUN_00860550_fn)(i32 id, BTWorld_s *world);

u32 Techno_GetFlag25(struct TechnoFlagView *t);

struct GameObject_s *FUN_00789ea0(struct GameObject_s *, struct nuvec_s *, struct nuvec_s *, float, float, int, int, int, int, float, int,
                                  int, float);
typedef GameObject_s *(*FUN_00789ea0_fn)(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared,
                                         u32 model_mask, i32 directional, i32 require_drawn, i32 bolt_id, f32 min_range_squared,
                                         GameObject_s *only, i32 any_side);

int FUN_004f9080(void *, struct WORLDINFO_s *, struct GameObject_s *, struct nuvec_s *, struct nuvec_s *, float, float, int, int, int);
typedef i32 (*FUN_004f9080_fn)(GIZMOSYS_s *gizmo_sys, WORLDINFO_s *world, char *object, nuvec_s *origin, nuvec_s *direction, f32 range,
                               f32 range_squared, i32 target_mode, i32 zero, i32 bolt_id);

void *lb1_fn_005ddcd0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                      i32 planar, i32 bolt_id, i32 require);

struct Part8380 *FUN_008fafb0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                              i32 bolt_id);

struct GizForceBoltSys;
extern struct BoltSysIndy *g_unk00ecb160;
extern f32 BoltOverridePlayerSpeed;
extern f32 BoltOverridePlayerDuration;
extern i32 FireBoltCreatureMinikit;
extern i32 FireBoltCreatureDefault;
extern i32 FireBoltCreatureLarge;
extern i32 FireBoltCreatureSmall;

void FireCode(MoveObj *object, i32 pressed, i32 held, f32 fire_delay, f32 delay_threshold);

static i32 FUN_0085c4f0(char *obj, char *other, i32 a, i32 b) {
    u32 v = (*(u32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x24) + 0x148) >> 2) & 1;
    if (other != 0 && *(u16 *)(other + 0xc8) == 0x56) {
        v = 1;
    }
    if (b == 0 && obj[0x6d] == 0 && *(i32 *)(obj + 0x1164) != 2) {
        if (obj[0x9db] != 0 || a == 0 || v != 0) {
            return 0;
        }
    }
    char c = obj[0x9db];
    if (c != 0x25 && (c != 0 || (*(u8 *)(obj + 0x9e0) <= 1 && *(u8 *)(obj + 0x9df) == c))) {
        return 1;
    }
    return 0;
}

void FireCode(MoveObj *object, i32 pressed, i32 held, f32 fire_delay, f32 delay_threshold) {
    MoveBolt *bolt;
    MoveObj *target;
    void *blowup;
    void *part;
    nuvec_s origin;
    nuvec_s direction;
    nuvec_s lateral;
    nuvec_s position;
    f32 range;
    f32 range_squared;
    f32 lead;
    i32 bolt_id;
    i32 target_mode;
    i32 angle;
    i32 animation;

    if (object->quick_shoot_timer > 0.0f) {
        object->quick_shoot_timer -= FRAMETIME;
    }
    if (BonusWinner != -1 || object->dead != 0) {
        return;
    }
    if ((i8)object->character_context != -1 && FUN_00791e10((Unk631c30Obj *)object) == 0 && object->character_context != 0x36 &&
        object->character_context != 0x3a && object->character_context != 0x4b) {
        return;
    }
    if (object->character_context == 0x36) {
        lead = 1.0f - object->context_timer / object->context_duration;
        if (lead > (f64)0.2f && lead < 0.666f) {
            return;
        }
    }
    if ((delay_threshold > 0.0f && object->quick_shoot_timer >= delay_threshold) ||
        (pressed == 0 && (held == 0 || !(object->quick_shoot_timer <= 0.0f)))) {
        return;
    }
    if ((object->character_data->model_flags & 0x4000000) != 0) {
        bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureMinikit);
    } else if ((object->character_data->model_flags & 0x2000) != 0) {
        if ((object->character_data->config->flags_148 & 0x200000) != 0) {
            bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureLarge);
        } else {
            bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureSmall);
        }
    } else {
        bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureDefault);
    }
    bolt = (MoveBolt *)((FUN_00860550_fn)FUN_00860550)(bolt_id, (BTWorld_s *)WORLD);
    target_mode = (bolt->flags & 0x4000) != 0 ? 0 : 1;
    if ((object->flags_1fc & 0x1ff0) != 0 || Techno_GetFlag25((struct TechnoFlagView *)object) != 0) {
        ((MoveBoltSys *)(*(GizForceBoltSys **)&g_unk00ecb160))->shoot_direction(object, &direction, bolt);
        range = BoltOverridePlayerSpeed != 0.0f && BoltOverridePlayerDuration != 0.0f ? BoltOverridePlayerSpeed * BoltOverridePlayerDuration
                                                                                      : bolt->speed * bolt->duration;
        animation = object->context_animation;
        object->context_animation = 2;
        range_squared = range * range;
        ((MoveBoltSys *)(*(GizForceBoltSys **)&g_unk00ecb160))->shoot_origin(object, &origin);
        if ((bolt->flags & 0x1000) == 0) {
            target = (MoveObj *)((FUN_00789ea0_fn)FUN_00789ea0)((GameObject_s *)object, &origin, &direction, range, range_squared, 0,
                                                                target_mode, 0, bolt_id, 0.0f, NULL, 0);
            if (target != NULL) {
                ((FUN_0085d730_fn)FUN_0085d730)((char *)object, (char *)target);
                if (((void *)VehicleArea) != 0 && (target->character_data->model_flags & 0x2000) != 0) {
                    angle = (i32)(FUN_0085c960(target->velocity_x, target->velocity_z) * (65536.0f / (2.0f * 3.1415927f))) + 0x4000;
                    NuVecRotateY(&lateral, &v001, angle);
                    lead = MoveFabs(lateral.x * direction.x + lateral.z * direction.z);
                    f64 half = lead * 0.5;
                    lead = half * bolt->duration;
                    position.x = target->collision_position.x + target->velocity_x * lead;
                    position.y = target->collision_position.y + target->velocity_y * lead;
                    position.z = target->collision_position.z + target->velocity_z * lead;
                    NuVecSub(&position, &position, &origin);
                    NuVecNorm(&position, &position);
                    NuVecScale(&position, &position, range);
                    NuVecAdd(&object->attack_target_position, &origin, &position);
                }
            } else if ((bolt->flags & 0x1000000000ull) == 0) {
                if (((FUN_004f9080_fn)FUN_004f9080)(WORLD->gizmo_sys, WORLD, (char *)object, &origin, &direction, range, range_squared,
                                                    target_mode, 0, bolt_id) == 0) {
                    blowup = lb1_fn_005ddcd0((GameObject_s *)object, &origin, &direction, range, range_squared, target_mode, 0, bolt_id, 0);
                    if (blowup != NULL) {
                        lb1_fn_004cb750((Unk004cb750Obj *)object, (Unk004cb750Src *)blowup);
                    } else {
                        part =
                            (void *)FUN_008fafb0((GameObject_s *)object, &origin, &direction, range, range_squared, target_mode, bolt_id);
                        if (part != NULL) {
                            ((FUN_0085c5d0_fn)FUN_0085c5d0)((Unk004cb7e0Obj *)object, (Unk004cb7e0Src *)part);
                        } else if ((bolt->flags & 0x400) != 0) {
                            object->attack_target_position.x = direction.x * range + origin.x + object->velocity_x * bolt->duration;
                            object->attack_target_position.z = direction.z * range + origin.z + object->velocity_z * bolt->duration;
                            object->attack_target_position.y = object->movement_mode == 4
                                                                   ? direction.y * range + origin.y + object->velocity_y * bolt->duration
                                                                   : origin.y;
                            object->attack_target_velocity[0] = ((u32 *)&v000)[0];
                            object->attack_target_velocity[1] = ((u32 *)&v000)[1];
                            object->attack_target_velocity[2] = ((u32 *)&v000)[2];
                            object->flags_e20 |= 0x1000;
                        }
                    }
                }
            }
        }
        object->context_animation = animation;
    } else if ((object->flags_e20 & 0x1000) != 0) {
        object->flags_e20 |= 0x1000;
    }
    lb1_fn_FUN_004c0be0((JObj *)object, (JBolt *)NULL, bolt_id, 3);
    object->quick_shoot_timer = fire_delay;
    object->bolt_fire_phase = object->bolt_fire_phase == 0;
}

void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                     unsigned char green, unsigned char blue, u32 flags, float duration);

extern i32 (*g_unk00ed1624)(GameObject_s *);

f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

f32 NuSinApprox(i32 angle);

struct DragWorld {
    char pad0[0x130]; // 0x0
    u8 pad130[0x4];
};

struct CHARACTERMODEL_s;

struct MoveVehBoltSys {
    char pad0[0x14];                                             // 0x0
    void (*shoot_origin)(GameObject_s *object, nuvec_s *origin); // 0x14
    void (*shoot_direction)(GameObject_s *object, nuvec_s *direction, BoltTypeKw_s *bolt);
};

void SetWeaponIn(GameObject_s *o);
i32 FUN_00799c40(GameObject_s *o);

struct MoveVehCInfoEntry {
    u64 pad0;
    u64 flags; // 0x08
};

#undef OF
#define OF(T, off) (*(T *)(object + (off)))
void FUN_0085d820(GameObject_s *o, i32 action);

unsigned __int64 FUN_0079a270(struct GameObject_s *);
typedef __int64 (*FUN_0079a270_fn)(char *p);

void Move_CANNON(GameObject_s *go);
extern u16 id_STOMPYROBOT;
u64 lb1_fn_PlayerItems_GetAllCarriedItemFlags(GameObject_s *o);
struct Unk62c8e0Rgb;
extern Unk62c8e0Rgb lb1_var_00960694[];
extern f32 animduration_blendouttime;
void FUN_007f0eb0(char *obj, i32 flag);

int FUN_0079a1c0(struct GameObject_s *);
typedef i32 (*FUN_0079a1c0_fn)(struct Unk5f10c0View *p);

unsigned __int64 FUN_0079a2b0(struct GameObject_s *);
typedef __int64 (*FUN_0079a2b0_fn)(GameObject_s *p_);

struct ItemLinkIndy *FUN_0079a320(struct GameObject_s *, unsigned __int64);
typedef struct PLAYERITEM_s *(*FUN_0079a320_fn)(GameObject_s *obj, u64 mask);

void lb1_fn_005f25e0(struct Unk005f25e0Msg *message, nuvec_s *position, f32 scale);
#define SHOOT_CONFIG (*(char **)(OF(char *, 0x54) + 0x24))

#define SHOOT_HAS_ANIM(anim) ((*(void ***)(OF(char *, 0x50) + 0xc))[anim] != NULL)
