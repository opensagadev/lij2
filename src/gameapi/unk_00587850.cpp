// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct BoltTypeKw_s;
struct Deflector00435ea0;
struct GAMEPAD_s;
struct GIZMOBLOWUP_s;
struct JBolt;
struct JCreature;
struct JHeld;
struct JNearest;
struct JPull;
struct JTube;
struct LEVEL_OBJECT_RUNTIME_s;
struct MoveBolt;
struct MoveObj;
struct MovePart;
struct Obj005dfb50;
struct Unk004fdce0Obj;
struct Unk426f80Obj;
struct Unk42f3a0;
struct Unk5d7ee0Node;
struct Unk631040Obj;
struct Unk_GameObject1144;
struct Unk_GameObject50;
struct Unk_GameObject54;
struct bolt_s;
struct nupad_s;
struct Deflector00435ea0;
struct GIZMOBLOWUP_s;
struct Obj005dfb50;
struct Unk004fdce0Obj;
struct Unk426f80Obj;
struct Unk42f3a0;
struct Unk5d7ee0Node;
struct Unk631040Obj;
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

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x1f88];
    struct nuspecial_s *special; // 0x1f88
};

struct nuspecial_s {
    u8 pad00[0x48];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct GameObject_s;
struct PART_s;
typedef void (*PART_ACTION)(PART_s *part);
typedef void (*PART_MOVE)(PART_s *part, f32 elapsed);
typedef i32 (*PART_DRAW)(PART_s *part);
typedef void (*PART_KILL)(PART_s *part, i32 mode);

struct AddPartParams {
    // size 0xd8
    NUMTX *matrix;
    NUVEC *position;                // 0x4
    NUVEC *velocity;                // 0x8
    struct GameObject_s *owner;     // 0xc
    struct GameObject_s *recipient; // 0x10
    f32 start_radius;               // 0x14
    f32 end_radius;                 // 0x18
    f32 gravity;                    // 0x1c
    u8 pad20[0x4];
    nuhspecial_s *special; // 0x24
    i32 part_id;           // 0x28
    u32 flags;             // 0x2c
    u8 pad30[0x4];
    PART_MOVE move_fn;      // 0x34
    PART_ACTION deflect_fn; // 0x38
    u8 pad3c[0x4];
    PART_ACTION collision_fn; // 0x40
    PART_KILL kill_fn;        // 0x44
    u8 pad48[0x8];
    PART_ACTION stop_fn; // 0x50
    u8 pad54[0x4];
    PART_DRAW draw_fn; // 0x58
    u8 pad5c[0x40];
    f32 time_step;       // 0x9c
    u32 hostility_group; // 0xa0
    u8 pada4[0x10];
    f32 fade_time; // 0xb4
    u8 padb8[0x20];
};

struct BlowupTarget_s {
    u8 pad00[0xa4];
};

struct GameObject_s {
    u8 pad00[0x20];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;
    nuvec_s collision_max; // 0x2c
    u8 pad38[0x10];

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

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x6];
    char b24c;       // 0x6c
    i8 ground_flags; // 0x6d
    u8 pad6e[0x24];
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

    u8 pad2b8[0x56c];
    BlowupTarget_s *blowup_target; // 0x824
    u8 pad828[0x20];
    i16 context_animation; // 0x848
    u8 pad84a[0x7];
    u8 context_phase;       // 0x851
    char character_context; // 0x852
    u8 pad853[0x5];
    u8 action_movement_state; // 0x858
    u8 pad859[0x3];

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

    u8 pad860[0x1b0];
    numtx_s locator_matrices[20]; // 0xa10
    u8 padf10[0x820];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x18];
    struct Unk_GameObject1144 *p1144;
    u8 pad1750[0x20];
    void *streaks[4][2]; // 0x1770
    u8 pad1790[0x6c];
    f32 weapon_scale; // 0x17fc
    u8 pad1800[0x4];
    f32 sabre_collision_radius; // 0x1804
    u8 pad1808[0x78];
    f32 fall_animation_timer; // 0x1880
    u8 pad1884[0x1c];
    f32 f1254; // 0x18a0
    u8 pad18a4[0x18c];
    i16 s1300; // 0x1a30
    i16 s1302; // 0x1a32
    u8 pad1a34[0x8];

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

    u8 pad1a44[0xc];
    u8 jump_variant_state; // 0x1a50
    u8 pad1a51;
    u8 sabre_flags;  // 0x1a52
    u8 sabre_damage; // 0x1a53
    u8 pad1a54[0x18];
    i8 blade; // 0x1a6c
    u8 pad1a6d[0x287];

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

    u8 pad1d04[0x20];

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    u8 pad1d28[0x1bb];
    u8 reflection_enabled; // 0x1ee3
    u8 pad1ee4[0x84];
    i16 s162c; // 0x1f68
    u8 pad1f6a[0x22];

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

    u8 pad1fc0[0x6];
    i16 requested_anim; // 0x1fc6
    u8 pad1fc8[0x4];
    Unk_GameObject50 *p50; // 0x1fcc
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x4];
    nuvec_s velocity; // 0x1fd8
    u8 pad1fe4[0xc];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0xe8];
    nuvec_s upper_position; // 0x20e4
    nuvec_s lower_position; // 0x20f0
    u8 pad20fc[0x30];
    f32 radius; // 0x212c
};

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    u8 pad40[0x40];
    nuvec_s velocity;      // 0x80
    nuvec_s collision_min; // 0x8c
    nuvec_s collision_max; // 0x98
    u8 pada4[0x30];
    GameObject_s *owner;     // 0xd4
    GameObject_s *recipient; // 0xd8
    f32 radius;              // 0xdc
    u8 pade0[0x8];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x54];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xb8];
    u16 damage; // 0x214
    u8 pad216[0x16];

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    };

    u8 pad230[0x20];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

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

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct APIDEBRISENTRY_s {
    i32 effect; // 0x0
    u8 pad04[0x10];
};

struct APIDEBRISSYS_s {
    u8 pad00[0x8];
    APIDEBRISENTRY_s *entries; // 0x8
};

extern i32 g_unk00962144;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
extern "C" f32 NuFsqrt(f32 f);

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

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void NuMtxSetRotationX(NUMTX *m, i32 a);
void NuMtxPreRotateX(NUMTX *m, i32 a);
void NuMtxRotateY(NUMTX *m, i32 a);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
int qrand(void);
extern CHEAT_s lb1_var_00936f10[71];

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct AREADATA_s *area; // 0x130
    u8 pad134[0x29d0];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2b04
    u8 pad2b08[0x28c0];
};

extern WORLDINFO_s *WORLD;

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct CInfoEntry {
    u8 pad00[0x8];
    u64 flags; // 0x8
};

extern f32 ForceThrowGravity;
extern f32 ForceThrowSpeed;
extern f32 testlaser_sizew;
extern f32 testlaser_sizel;
extern f32 testlaser_sizewab;
extern f32 testlaser_endw;
extern CHARCONTEXTINFO *CInfo;
extern i16 g_unk00941770[4][8];
extern f32 rocket_speed;
extern f32 g_unk00f107d8;
extern i32 testlaser_type;
extern i32 lb1_var_009cb0d8;
struct WORLDINFO_s;
struct JPad;
struct JModel;
struct JGameChar;
struct JCharData;
struct JObj;

struct JPad {
    u8 pad00[0x4];
    u32 buttons_held; // 0x4
    u8 pad08[0x20];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2c];
};

struct JModel {
    u8 pad00[0x14];
    void *poi[0x40]; // 0x14
};

struct JGameChar {
    u8 pad00[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u8 padb4[0x88];
    u32 flags_13c; // 0x13c
    u8 pad140[0x4];
    u32 flags_144; // 0x144
    u8 pad148[0x4];
    u32 flags_14c; // 0x14c
    u8 pad150[0xa8];
    i8 streak_joints[0x20][2]; // 0x1f8
};

struct JCharData {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x1c];
    JGameChar *game_character; // 0x24
    u8 pad28[0x18];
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
static f32 NuCosApprox(i32 angle);
extern i32 VehicleArea;
extern nuvec_s v001;
i32 RotDiff(u16 current, u16 target);
extern i32 lb1_var_00965618;

struct Unk4c3920World {
    u8 pad00[0x12c];
    char *p12c; // 0x12c
    u8 pad130[0x8];
    void *p138; // 0x138
};

extern f32 FRAMETIME;
i32 qrand(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 lb1_fn_00426f80(Unk426f80Obj *obj);
struct AREADATA_s;
extern i32 g_unk0105d100;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
#define OF(T, off) (*(T *)(o + (off)))
extern i32 Cheat_IsOn(CHEAT_s *cheat);

extern int GizmoBlowUp_Hit(GameObject_s *p, nuvec_s *pos, i32 a, f32 r, nuvec_s *lo, nuvec_s *hi, bolt_s *b, i32 c, unsigned char *d);

i32 CannotKill(struct Obj005dfb50 *obj);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern i32 g_unk0105d0f8;

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b, i32 c, i32 d);

struct AddPartParams;
extern struct MagicPartIndy g_unk00ed5a10;

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *part);

i32 ObjHitObj_Flags(GameObject_s *object);
void FUN_008fa8f0(PART_s *part);
void Bolt_Shoot(struct GameObject_s *object, i32 type_id, i32 fire_flags);
u32 ObjBlocking(GameObject_s *object);

static i32 GetBladeJoints(JObj *object, i32 joints[2], i32 blade, i32 *streak_blade) {
    i32 local_blade;
    if (object->origin_joint_ready == 0 || (object->flags_130c & 0x20000000) == 0) {
        return 0;
    }
    i32 *out = streak_blade ? streak_blade : &local_blade;
    streak_blade = out;
    *streak_blade = blade;
    joints[0] = object->character_data->game_character->streak_joints[*out][0];
    if (joints[0] == -1 || object->character_model->poi[joints[0]] == NULL) {
        return 0;
    }
    joints[1] = object->character_data->game_character->streak_joints[*streak_blade][1];
    if (joints[1] == -1 || object->character_model->poi[joints[1]] == NULL) {
        return 0;
    }
    return 1;
}

struct Unk4c4d10 {
    u8 pad00[0x9db];
    u8 f9db; // 0x9db
    u8 pad9dc[0x3];
    u8 f9df; // 0x9df
    u8 pad9e0[0x93e];
    u8 f131e; // 0x131e
};

struct StreakModel {
    u8 pad00[0x14];
    void *poi[0x40]; // 0x14
};

struct StreakData {
    u8 pad00[0xac];
    f32 walk_speed; // 0xac
    f32 run_speed;  // 0xb0
    u8 padb4[0x88];
    u32 flags_13c; // 0x13c
    u8 pad140[0xc0];
    u8 streak_time[0x2b]; // 0x200
    u8 variant;           // 0x22b
};

struct StreakCharData {
    u8 pad00[0x24];
    StreakData *game_character; // 0x24
};

struct StreakMatrix {
    u8 pad00[0x30];
    nuvec_s translation; // 0x30
    f32 w;               // 0x3c
};

struct StreakPad {
    struct nupad_s *bound_pad;
};

struct StreakObj {
    u8 pad00[0x39];
    u8 anim_blending; // 0x39
    u8 pad3a[0x16];
    StreakModel *character_model;   // 0x50
    StreakCharData *character_data; // 0x54
    u8 pad58[0x10];
    nuvec_s velocity; // 0x68
    u8 pad74[0xc];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0xec];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x4];
    nuvec_s upper_position; // 0x194
    nuvec_s lower_position; // 0x1a0
    u8 pad1ac[0x30];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x18];
    u32 in_use : 1;           // 0x1fc
    u32 push_immune : 1;      // 0x1fc
    u32 flag_bits_2 : 5;      // 0x1fc
    u32 player_active : 1;    // 0x1fc
    u32 flag_bits_8 : 4;      // 0x1fc
    u32 on_screen : 1;        // 0x1fc
    u32 flag_bits_13 : 19;    // 0x1fc
    f32 movement_direction_x; // 0x200
    u8 pad204[0x4];
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x3a];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    i8 player_index; // 0x24c
    u8 pad24d[0x7];
    u8 model_draw_result; // 0x254
    u8 pad255[0x2];
    u8 dead; // 0x257
    u8 pad258[0x754];
    void *blowup_target; // 0x9ac
    u8 pad9b0[0x20];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x6];
    u8 combo_stage;   // 0x9d8
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    u8 pad9dc[0x3];
    u8 action_movement_state; // 0x9df
    u8 pad9e0[0x1b8];
    StreakMatrix locator_matrices[0x15]; // 0xb98
    u8 pad10d8[0x54];
    StreakPad *pad; // 0x112c
    u8 pad1130[0x4c];
    struct Unk5d7ee0Node *streaks[4][2]; // 0x117c
    u8 pad119c[0x3c];
    f32 weapon_scale; // 0x11d8
    u8 pad11dc[0x4];
    f32 sabre_collision_radius; // 0x11e0
    u8 pad11e4[0x13a];
    u8 sabre_flags;  // 0x131e
    u8 sabre_damage; // 0x131f
    u8 pad1320[0x10];
    i8 blade_states[4]; // 0x1330
    u8 pad1334[0xd8];
    u32 flags_140c; // 0x140c
    u8 pad1410[0x4];
    u32 flags_1414; // 0x1414
    u8 pad1418[0x8];
    u8 use_action; // 0x1420
    u8 pad1421[0x127];
    f32 reflection_height; // 0x1548
    u8 pad154c[0x64];
    i16 id; // 0x15b0
    u8 pad15b2[0xf];
    u8 use_model_origin; // 0x15c1
    u8 pad15c2;
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x84];
};

struct StreakClass {
    u8 pad00[0x1f4];
    i8 blade_colour[4]; // 0x1f4
    u8 pad1f8[0x48];
};

struct BladeInfo {
    u8 pad00[0x4];
    i16 hit_effect; // 0x4
    u8 pad06[0x4];
    u8 colour[3]; // 0xa
    u8 pad0d[0x3];
};

struct SoundOwnerInfo {
    u8 pad00[0xf4];
    i16 sfx; // 0xf4
};

struct APIDEBRISSYS_s;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
i32 Cheat_PowerUpActive(i32 index);
f32 StreakTimeFloatFromChar(u8 time);

void FUN_0091a450(nuvec_s *points, f32 duration, u32 colour, Unk5d7ee0Node **handle, i32 mode, void *owner);

i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float y_radius_a, nuvec_s *position_b, float radius_b, float y_radius_b);

i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, u16 z_rotation, u16 y_rotation);

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 d);
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);

i32 GizmoBlowUp_Hit(GameObject_s *owner, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

PART_s *HitParts(GameObject_s *excluded_owner, nuvec_s *points, i32 point_count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, u32 flags);

void KillPart(PART_s *part, i32 reason);

void DeflectPart(PART_s *part, Deflector00435ea0 *object, f32 speed, f32 gravity, i32 deflect, i32 debris);

void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, int flag);
u8 *lb1_fn_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

static void FUN_004c3ab0(StreakObj *object, i32 blade, i32 effect) {
    i32 joints[2];
    i32 streak_blade;
    StreakData *data;
    i32 joint_a;
    i32 joint_b;
    nuvec_s points[3];
    nuvec_s difference;
    nuvec_s minimum;
    nuvec_s maximum;
    nuvec_s direction;
    f32 length;
    f32 extent;
    StreakObj *nearest;
    i32 nearest_point;
    f32 nearest_distance;
    i32 i;
    if (object->weapon_scale < 1.0f) {
        return;
    }
    if ((object->character_context == 0 && (object->action_movement_state == 2 || object->action_movement_state == 4)) ||
        object->character_context == 4 || object->character_context == 0x10 || object->character_context == 0xd ||
        object->character_context == 0xe || (object->character_context == 0x1f && object->context_phase == 1) ||
        (object->player_active && Cheat_PowerUpActive(object->player_index))) {
        object->sabre_flags |= 2;
    }
    if (object->sabre_flags == 0) {
        return;
    }
    if (!GetBladeJoints((JObj *)object, joints, blade, &streak_blade)) {
        if (g_unk00962144 == 0) {
            return;
        }
        joint_a = 0;
        joint_b = 1;
    } else {
        joint_b = joints[1];
        joint_a = joints[0];
    }
    object->blade_states[blade] = -1;
    nuvec_s *source = &object->locator_matrices[joint_a].translation;
    points[0] = *source;
    source = &object->locator_matrices[joint_b].translation;
    points[1] = *source;
    if (lb1_var_009cb0d8 != 0 && (object->sabre_flags & 2) != 0) {
        BladeInfo *info;
        u32 packed;
        if (object->player_index != -1 && Cheat_IsOn(&lb1_var_00936f10[CHEAT_DARKSIDE])) {
            object->blade_states[blade] = 0;
        } else if (object->player_index != -1 && lb1_fn_00426f80((Unk426f80Obj *)object)) {
            object->blade_states[blade] = 3;
        } else {
            object->blade_states[blade] = ((StreakClass *)GCDataList)[object->id].blade_colour[blade];
        }
        info = &((BladeInfo *)g_unk00941770)[object->blade_states[blade]];
        packed = 0xff000000u | info->colour[0] | (info->colour[1] << 8) | (info->colour[2] << 16);
        if (object->model_draw_result != 0) {
            length = StreakTimeFloatFromChar(object->character_data->game_character->streak_time[streak_blade]);
            FUN_0091a450(points, length, packed, &object->streaks[streak_blade][0], 0, object);
            if (object->reflection_enabled != 0 && object->reflection_height != 2000000.0f) {
                f32 plane = *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0) != 2000000.0f
                                ? *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0)
                                : object->reflection_height;
                nuvec_s reflected[2] = {{points[0].x, plane - (points[0].y - plane), points[0].z},
                                        {points[1].x, plane - (points[1].y - plane), points[1].z}};
                FUN_0091a450(reflected, length, packed, &object->streaks[streak_blade][1], 1, object);
            }
        }
    }
    if (lb1_var_009cb0d8 == 0) {
        object->sabre_flags &= ~1;
    }
    if ((object->sabre_flags & 7) == 0) {
        return;
    }
    if (object->player_index != -1 && Cheat_IsOn(&lb1_var_00936f10[CHEAT_DARKSIDE])) {
        effect = ((BladeInfo *)g_unk00941770)[0].hit_effect;
    } else if (object->player_index != -1 && lb1_fn_00426f80((Unk426f80Obj *)object)) {
        effect = ((BladeInfo *)g_unk00941770)[3].hit_effect;
    }
    data = object->character_data->game_character;
    if (data->variant == 6 && object->character_context == 5 && object->combo_stage == 2 && object->context_animation == 0x34 &&
        object->character_model->poi[4] != NULL) {
        points[0] = object->locator_matrices[4].translation;
        NuVecAdd(&points[1], &points[0], &object->collision_position);
        NuVecScale(&points[1], &points[1], 0.5f);
    }
    length = NuVecDist(&points[0], &points[1], &difference);
    points[2].x = difference.x * 0.5f + points[1].x;
    points[2].y = difference.y * 0.5f + points[1].y;
    points[2].z = difference.z * 0.5f + points[1].z;
    object->sabre_collision_radius = length * 0.25f;
    extent = length * 1.5f;
    minimum.x = points[2].x - extent;
    minimum.y = points[2].y - extent;
    minimum.z = points[2].z - extent;
    maximum.x = points[2].x + extent;
    maximum.y = points[2].y + extent;
    maximum.z = points[2].z + extent;
    if ((object->sabre_flags & 4) != 0) {
        NuVecRotateY(&direction, &v001,
                     (u16)(object->character_context == 0x10 ? (u16)(object->movement_angle + 0x8000) : object->movement_angle));
        NuVecScale(&difference, &direction, 0.2f);
        NuVecAdd(&points[0], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.5f);
        NuVecAdd(&points[1], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.35f);
        NuVecAdd(&points[2], &object->collision_position, &difference);
        if (object->character_context == 0xd) {
            points[0].y = points[1].y = points[2].y =
                (object->upper_position.x - object->lower_position.x) * 0.333f + object->lower_position.x;
        }
        length = NuVecDist(&points[0], &points[1], &difference);
        points[2].x = difference.x * 0.5f + points[1].x;
        points[2].y = difference.y * 0.5f + points[1].y;
        points[2].z = difference.z * 0.5f + points[1].z;
        object->sabre_collision_radius = length * 0.25f;
        extent = length * 1.5f;
        minimum.x = points[2].x - extent;
        minimum.y = points[2].y - extent;
        minimum.z = points[2].z - extent;
        maximum.x = points[2].x + extent;
        maximum.y = points[2].y + extent;
        maximum.z = points[2].z + extent;
    }
    if ((object->sabre_flags & 5) != 0) {
        StreakObj *target;
        nearest = NULL;
        nearest_point = 0;
        nearest_distance = 1000000.0f;
        if (object->player_index != -1 && Cheat_IsOn(&lb1_var_00936f10[CHEAT_DARKSIDE])) {
            effect = ((BladeInfo *)g_unk00941770)[0].hit_effect;
        } else if (object->player_index != -1 && lb1_fn_00426f80((Unk426f80Obj *)object)) {
            effect = ((BladeInfo *)g_unk00941770)[3].hit_effect;
        }
        target = (StreakObj *)Obj;
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
            i32 point;
            if (target == object || !target->in_use || !target->on_screen || target->use_model_origin < 2 || target->dead != 0 ||
                target->character_context == 0x3b || target->character_context == 0x1fbd || target->character_context == 0x3c ||
                (((CInfoEntry *)CInfo)[target->character_context].flags & 0x8000) != 0) {
                continue;
            }
            if ((target->character_data->game_character->flags_13c & 0x8000) != 0) {
                continue;
            }
            if (lb1_var_00965618 == 0 && (object->flags_1414 & 0x4000) == 0 && (target->flags_1414 & 0x4000) != 0 &&
                object->player_index >= 0 && target->player_index >= 0) {
                continue;
            }
            if (maximum.x < target->collision_min.x || minimum.x > target->collision_max.x || maximum.z < target->collision_min.z ||
                minimum.z > target->collision_max.z || maximum.y < target->collision_min.y || minimum.y > target->collision_max.y) {
                continue;
            }
            for (point = 2; point >= 0; --point) {
                f32 distance;
                if (!SphereSphereOverlapScaleY(&target->collision_position, target->bounds_radius, target->bounds_half_height,
                                               &points[point], object->sabre_collision_radius, object->sabre_collision_radius)) {
                    continue;
                }
                if ((object->sabre_flags & 1) != 0) {
                    if (!target->push_immune && (target->character_data->game_character->flags_13c & 0x1040) == 0) {
                        f32 maximum_speed;
                        f32 magnitude_squared;
                        NuVecSub((nuvec_s *)&difference, (nuvec_s *)&target->collision_position, (nuvec_s *)&object->collision_position);
                        if (difference.x == 0.0f && difference.z == 0.0f) {
                            difference.x = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                            difference.z = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                        }
                        NuVecNorm(&difference, &difference);
                        target->movement_direction_x =
                            target->character_data->game_character->walk_speed * difference.x + target->velocity.x;
                        target->movement_direction_z =
                            target->velocity.z + (target->character_data->game_character->walk_speed * difference.z);
                        maximum_speed = target->character_data->game_character->run_speed;
                        magnitude_squared = target->movement_direction_x * target->movement_direction_x +
                                            target->movement_direction_z * target->movement_direction_z;
                        if (magnitude_squared > maximum_speed * maximum_speed) {
                            length = maximum_speed / NuFsqrt(magnitude_squared);
                            target->movement_direction_x = length * target->movement_direction_x;
                            target->movement_direction_z = length * target->movement_direction_z;
                        }
                    }
                    AddGameDebrisRot((APIDEBRISSYS_s *)((Unk4c3920World *)WORLD)->p138, effect, &points[point],
                                     ParticlesPerSecond(10.0f, FRAMETIME), 0, 0);
                    if (g_unk00f107d8 <= 0.0f && object->anim_blending == 0 && object->character_context != 5 &&
                        object->character_context != 0x10 && object->character_context != 0xd && object->character_context != 0xe &&
                        !ObjBlocking((GameObject_s *)object) && target->character_context != 5 && target->character_context != 0x10 &&
                        target->character_context != 0xd && target->character_context != 0xe && !ObjBlocking((GameObject_s *)target)) {
                        GameAudio_PlaySfx(0x57, &points[point], 0, 0);
                        g_unk00f107d8 = (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.3f + 0.3f);
                        NewRumble(object->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                        NewRumble(target->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                    }
                }
                distance = NuVecDistSqr(&object->collision_position, &target->collision_position, NULL);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = target;
                    nearest_point = point;
                }
            }
        }
        if (nearest != NULL && (object->sabre_flags & 4) != 0) {
            AddGameDebris((APIDEBRISSYS_s *)(((Unk4c3920World *)WORLD)->p138), effect, &points[nearest_point]);
            if (!CannotKill((Obj005dfb50 *)nearest) && !ObjBlocking((GameObject_s *)nearest)) {
                i32 damage = object->sabre_damage;
                if (damage > 0 && nearest->player_active) {
                    damage = 1;
                    if (object->player_active && Player_HasDoubleWeaponDamage((GameObject_s *)object)) {
                        damage = 2;
                    }
                }
                ObjHitObj((GameObject_s *)object, (GameObject_s *)nearest, damage, ObjHitObj_Flags((GameObject_s *)object) | 0x100, 0, 1);
            } else {
                NewRumble(object->pad->bound_pad, 0.5f, 0);
                NewRumble(nearest->pad->bound_pad, 0.5f, 0);
            }
            return;
        }
        if ((object->player_active || (object->flags_140c & 0x400) != 0 || object->use_action == 5) && (object->sabre_flags & 4) != 0) {
            if (!object->player_active && object->model_draw_result == 0) {
                if (object->blowup_target != NULL) {
                    if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)object->blowup_target, 1, -1, 1, NULL, 1) && g_unk00962144 != 0) {
                        u8 *found = lb1_fn_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
                        if (found != NULL) {
                            i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                            if (sfx != -1) {
                                GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                            }
                        }
                    }
                    AlertSurroundingCreatures((GameObject_s *)object, &points[0], 1);
                }
                return;
            }
            if (GizmoBlowUp_Hit((GameObject_s *)object, points, 3, object->sabre_collision_radius, &minimum, &maximum, NULL, 0, NULL)) {
                for (i = 0; i < 3; ++i) {
                    AddGameDebris((APIDEBRISSYS_s *)(((Unk4c3920World *)WORLD)->p138), effect, &points[i]);
                }
                NewRumble(object->pad->bound_pad, 0.75f, 0);
                if (g_unk00962144 != 0) {
                    u8 *found = lb1_fn_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
                    if (found != NULL) {
                        i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                        if (sfx != -1) {
                            GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                        }
                    }
                }
                return;
            }
        }
    }
    if ((object->sabre_flags & 6) != 0) {
        PART_s *part = HitParts((GameObject_s *)object, points, 3, object->sabre_collision_radius, &minimum, &maximum, 0x8000008);
        if (part != NULL) {
            if ((*(u32 *)((u8 *)part + 0x10c) & 8) == 0) {
                KillPart(part, 0);
            } else {
                DeflectPart(part, (Deflector00435ea0 *)object, ForceThrowSpeed, ForceThrowGravity, 0, effect);
            }
            AlertSurroundingCreatures((GameObject_s *)object, &points[0], 0);
        }
    }
}

static void FUN_00585df0(Unk4c4d10 *p, i32 x) {
    if (p->f9db == 0 && p->f9df == 3) {
        p->f131e |= 2;
    }
    FUN_004c3ab0((StreakObj *)p, 0, x);
}

i32 GameAudio_GetSfxId(i32 sfx);
void FUN_00786030(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
#undef OF
#define OF(T, off) (*(T *)((char *)object + (off)))

void AlertSurroundingCreatures(GameObject_s *obj, struct nuvec_s *pos, i32 flag);

void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos, nuvec_s *dir, i32 col, f32 endw, f32 len);

void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble, nuvec_s *start, nuvec_s *delta, i32 colour, f32 end_width,
                f32 length);

i32 CannotKill(Obj005dfb50 *obj);
struct nuhspecial_s;
void NewRumble(nupad_s *pad, f32 strength, i32 a);
void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, i32 a);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 ignored);

i32 CannotKill(GameObject_s *obj);
extern "C" int abs(int);
void BobaRocket_Move(MovePart *part, f32 elapsed);
void BobaRocket_Kill(MovePart *part);
void Unk_00579a00(char *part);

struct MoveBoltSys {
    u8 pad00[0x18];
    i32 (*shoot_direction)(MoveObj *object, nuvec_s *direction, MoveBolt *bolt);
};

struct GameObject_s *FUN_00789ea0(struct GameObject_s *, struct nuvec_s *, struct nuvec_s *, float, float, int, int, int, int, float, int,
                                  int, float);
typedef GameObject_s *(*FUN_00789ea0_fn)(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared,
                                         u32 model_mask, i32 directional, i32 require_drawn, i32 bolt_id, f32 min_range_squared,
                                         GameObject_s *only, i32 any_side);

struct GizForceBoltSys;
extern struct BoltSysIndy *g_unk00ecb160;

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, short b, short c);

int ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);
extern i32 LEGOCONTEXT_SPECIALMOVE;

void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       struct numtx_s *particle_orientation);

void NewRumble(nupad_s *pad, float strength, i32 a);

void AddVariableShotDebrisEffectTimed5(i32 effect_index, nuvec_s *position, nuvec_s *momentum, nuvec_s *position_delta, i32 count,
                                       f32 duration, numtx_s *emitter_orientation, numtx_s *particle_orientation, u16 a, i8 b);

void Cheat_SpecialHits(float damage, nuvec_s *position);
f32 NuSinApprox(i32 angle);

struct DragWorld {
    u8 pad00[0x130];
    char *area; // 0x130
};

struct MoveVehBoltSys {
    u8 pad00[0x18];
    void (*shoot_direction)(GameObject_s *object, nuvec_s *direction, BoltTypeKw_s *bolt);
};

struct MoveVehBladeInfo {
    u8 pad00[0x2];
    i16 hit_effect; // 0x2
    i16 effect_6;   // 0x4
    i16 effect_8;   // 0x6
    u8 colour[3];   // 0x8
    u8 pad0b[0x5];
};

#define BladeTab ((MoveVehBladeInfo *)&g_unk00941770[0][1])
#undef OF
#define OF(T, off) (*(T *)(object + (off)))
void NewRumble(nupad_s *pad, f32 strength, i32 frames);

struct Unk004d6360Special {
    u32 words[4];
};

extern i32 lb1_var_00961c14;
extern i32 g_unk01060138;
extern i32 g_unk01060134;
extern u16 id_POLICECHOPPERBOSS;
extern u32 lb1_var_009623b4;
extern u16 id_BATCAR;
extern i32 lb1_var_0093a4c4[2];
void FUN_0080a7c0(Unk004fdce0Obj *obj);

unsigned __int64 FUN_0079a270(struct GameObject_s *);
typedef __int64 (*FUN_0079a270_fn)(char *p);

void FUN_00484980(char *obj);
void FUN_008c50a0(char *object, i32 mode);
void FUN_007b31c0(char *obj, i32 mode);
void FUN_0087e590(GameObject_s *object);
void FUN_0087ea00(GameObject_s *object, i32 mode, f32 spread, i32 idx);
char *FUN_008db480(Unk42f3a0 *o);

void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

void AddVariableShotDebrisEffectTimed5(i32 effect_index, nuvec_s *position, nuvec_s *momentum, nuvec_s *position_delta, i32 count,
                                       f32 duration, NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 render_priority,
                                       i8 timed_flags);

extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);

extern "C" f32 NewRayCastGetTOFI(void);
i32 GetMenuID();
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void DebFreeInstantly(i32 *handle);
void FUN_00870ac0(char *world, nuvec_s *pos);

void FUN_00791470(struct Unk636440Obj *, float *, struct nuvec_s *);
typedef void (*FUN_00791470_fn)(Unk631040Obj *obj, f32 *m, nuvec_s *out);

struct GameDebrisEntry {
    i32 effect; // 0x0
    u8 pad04[0x10];
};

struct GameDebrisSys {
    u8 pad00[0x8];
    GameDebrisEntry *entries; // 0x8
};

struct Unk004d6360GameChar {
    u8 pad00[0xb0];
    f32 run_speed; // 0xb0
    u8 padb4[0x88];
    u32 flags_13c; // 0x13c
    u8 pad140[0x4];
    u32 flags_144; // 0x144
    u8 pad148[0x4];
    u32 flags_14c; // 0x14c
    u8 pad150[0x28];
    u32 spark_joints; // 0x178
    u8 pad17c[0x78];
    i8 streak_colours[4];   // 0x1f4
    i8 streak_joints[4][2]; // 0x1f8
    u8 streak_times[4];     // 0x200
    u8 pad204[0xc];
    i8 foot_joints[2]; // 0x210
    i8 rocket_joint;   // 0x212
    u8 pad213;
};

struct Unk004d6360CharData {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x24];
    Unk004d6360GameChar *game_character; // 0x2c
};

struct Unk004d6360Anim {
    u8 pad00[0xa];
    i8 locator; // 0xa
};

struct Unk004d6360Model {
    u8 pad00[0x8];
    Unk004d6360Anim **animations; // 0x8
    u8 pad0c[0x8];
    void *points_of_interest[20]; // 0x14
};

#define GAMECHAR (OF(Unk004d6360CharData *, 0x54)->game_character)
#define POI(joint) (OF(Unk004d6360Model *, 0x50)->points_of_interest[joint])
#define LOCATOR(joint) (((NUMTX *)(object + 0xb98))[joint])
#define LOCATOR_POS(joint) (*(nuvec_s *)&LOCATOR(joint).m30)
#define DEBRIS_SYS (*(GameDebrisSys **)((char *)WORLD + 0x138))
#define DEBRIS_EFFECT(index) (DEBRIS_SYS->entries[index].effect)
#define LEVEL_OBJECTS (*(Unk004d6360Special **)((char *)WORLD + 0x2b04))
struct StreakObj;
void FUN_004c3ab0(StreakObj *object, i32 blade, i32 effect);

void FUN_00587850(void) {
    nuvec_s points[2];
    nuvec_s point;
    i32 joints[2];
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s corners[4];
    NUMTX matrix;
    nuvec_s delta;
    nuvec_s direction;
    AddPartParams part;
    i32 i;
    f32 value;
    f32 rate;
    char *object = (char *)Obj;

    for (i = 0; i < HIGHGAMEOBJECT; ++i, object += 0x1648) {
        i32 drawn;
        if ((OF(u32, 0x4c) & 1) == 0 || (OF(u32, 0x4c) & 0x1000) == 0 || OF(u8, 0x6e) != 0 || OF(u8, 0x218c) == 0) {
            continue;
        }
        if (OF(u8, 0x218b) != 0) {
            drawn = 1;
        } else {
            drawn = 0;
        }
        if (drawn || (OF(u8, 0x1e94) & 4) != 0) {
            if (OF(char *, 0x1c9c) != NULL && (*(u8 *)(OF(char *, 0x1c9c) + 0x4c) & 1) == 0) {
                OF(char *, 0x1c9c) = NULL;
            }
            if (OF(i8, 0x1a5d) != -1) {
                Bolt_Shoot((struct GameObject_s *)object, OF(i8, 0x1a5d), OF(u8, 0x1a4e));
                if (OF(i8, 0x1a5d) == lb1_var_00961c14) {
                    OF(u32, 0x85c) |= 0x40;
                }
            }
            if ((OF(u32, 0x1a3c) & 0x10000000) != 0 && ((OF(u8, 0x4c) & 0x1ff0) != 0 || OF(i8, 0x6c) == -1)) {
                FUN_0080a7c0((Unk004fdce0Obj *)object);
            }
        }
        if (drawn && (OF(u8, 0x1a40) & 0x80) != 0) {
            if ((OF(Unk004d6360CharData *, 0x1fd0)->model_flags & 0x2000) != 0) {
                if ((OF(u8, 0x9db) == 0x70 && g_unk0105d0f8 != 0) || OF(u8, 0x9db) != 0x17) {
                    i32 streak;
                    for (streak = 0; streak < 4; ++streak) {
                        joints[0] = GAMECHAR->streak_joints[streak][0];
                        if (joints[0] == -1 || POI(joints[0]) == NULL) {
                            continue;
                        }
                        joints[1] = GAMECHAR->streak_joints[streak][1];
                        if (joints[1] == -1 || POI(joints[1]) == NULL) {
                            continue;
                        }
                        i32 r;
                        i32 g;
                        i32 b;
                        i32 colour;
                        points[0] = LOCATOR_POS(joints[0]);
                        points[1] = LOCATOR_POS(joints[1]);
                        colour = GAMECHAR->streak_colours[streak];
                        if (colour != -1) {
                            r = BladeTab[colour].colour[0];
                            g = BladeTab[colour].colour[1];
                            b = BladeTab[colour].colour[2];
                        } else {
                            r = g = b = 0xff;
                        }
                        OF(u32, 0x4c) |= 0x200000;
                        FUN_0091a450(points, StreakTimeFloatFromChar(GAMECHAR->streak_times[streak]),
                                     ((0xff << 24) | ((b & 0xff) << 16) | ((g & 0xff) << 8) | (r & 0xff)),
                                     &((Unk5d7ee0Node **)(object + 0x1770))[streak * 2], 0, object);
                    }
                }
            } else if (g_unk00962144 != 0) {
                if ((((FUN_0079a270_fn)FUN_0079a270)(object) & 0x100000000) != 0) {
                    FUN_00585df0((Unk4c4d10 *)object, OF(i8, 0x1a6c) != -1 ? BladeTab[OF(i8, 0x1a6c)].hit_effect : -1);
                }
            } else if ((OF(Unk004d6360CharData *, 0x1fd0)->model_flags & 8) != 0) {
                FUN_00585df0((Unk4c4d10 *)object, OF(i8, 0x1a6c) != -1 ? BladeTab[OF(i8, 0x1a6c)].hit_effect : -1);
            }
        }
        if ((OF(u8, 0x4c) & 0x1ff0) != 0 && OF(i8, 0x1a5c) != -1) {
            if (g_unk01060138 != 0) {
                AddGameDebris((APIDEBRISSYS_s *)DEBRIS_SYS, ((OF(u32, 0x1a40) & 0x800) | 0x22000) >> 11, &LOCATOR_POS(OF(i8, 0x1a5c)));
            }
            Cheat_SpecialHits((f32)((OF(u32, 0x1a40) >> 11) & 1), &LOCATOR_POS(OF(i8, 0x1a5c)));
        }
        if (g_unk01060134 != 0 && (OF(u8, 0x4c) & 0x1ff0) != 0 && (OF(i8, 0x9db) == 0x26 || OF(i8, 0x9db) == LEGOCONTEXT_SPECIALMOVE)) {
            i32 joint;
            if (OF(Unk004d6360Model *, 0x1fcc)->animations[OF(i16, 0x9d0)] != NULL &&
                (joint = OF(Unk004d6360Model *, 0x1fcc)->animations[OF(i16, 0x9d0)]->locator) != -1 &&
                ((OF(u8, 0x85c) & 0x40) == 0 || OF(i8, 0x1a5c) != -1)) {
                i32 r;
                i32 g;
                i32 b;
                i32 a;
                i32 colour;
                f32 time;
                points[0] = points[1] = LOCATOR_POS(joint);
                points[0].y += OF(f32, 0x2130) * 0.1f;
                points[1].y -= OF(f32, 0x2130) * 0.1f;
                colour = GAMECHAR->streak_colours[0];
                if (colour != -1) {
                    r = BladeTab[colour].colour[0];
                    g = BladeTab[colour].colour[1];
                    b = BladeTab[colour].colour[2];
                } else {
                    r = g = b = 0xff;
                }
                if (OF(u8, 0x9db) == 0x26) {
                    time = 0.15f;
                    a = 0xbf;
                } else {
                    time = 0.25f;
                    a = 0xff;
                }
                FUN_0091a450(points, time, ((a << 24) | ((b & 0xff) << 16) | ((g & 0xff) << 8) | (r & 0xff)),
                             (Unk5d7ee0Node **)(object + 0x1770), 0, object);
            }
        }
        if (OF(i8, 0x1a5f) != -1) {
            FUN_00484980(object);
        }
        if (OF(u8, 0x1a5a) != 0) {
            FUN_008c50a0(object, OF(u8, 0x1a5a));
        }
        if ((OF(u32, 0x1a3c) & 0x2000000) != 0) {
            FUN_007b31c0(object, 0);
        }
        if ((OF(u8, 0x1a3c) & 0x10) != 0) {
            i32 joint = drawn ? GAMECHAR->rocket_joint : -1;
            if (joint != -1 && POI(joint) != NULL) {
                matrix = LOCATOR(joint);
            } else {
                NuMtxSetRotationX(&matrix, 0x1555);
                NuMtxRotateY(&matrix, OF(u16, 0x64) + 0x8000);
                matrix.m30 = OF(f32, 0x1ff0);
                matrix.m31 = OF(f32, 0x1ff4);
                matrix.m32 = OF(f32, 0x1ff8);
            }
            velocity.x = 0.0f;
            velocity.y = 0.0f;
            velocity.z = -1.0f;
            NuVecMtxRotate(&velocity, &velocity, &matrix);
            {
                f32 range;
                PART_s *created;
                part = (*(AddPartParams *)&g_unk00ed5a10);
                part.matrix = &matrix;
                part.velocity = &velocity;
                part.start_radius = 0.1f;
                part.end_radius = 0.1f;
                part.part_id = 207;
                part.special = (nuhspecial_s *)&LEVEL_OBJECTS[207];
                part.flags = 0xc11b;
                if ((OF(u8, 0x4c) & 0x1ff0) == 0) {
                    part.flags = 0xc31b;
                }
                part.owner = (GameObject_s *)object;
                part.hostility_group = OF(u8, 0x6f);
                part.kill_fn = (PART_KILL)BobaRocket_Kill;
                part.move_fn = (PART_MOVE)BobaRocket_Move;
                part.deflect_fn = (PART_ACTION)Unk_00579a00;
                part.collision_fn = FUN_008fa8f0;
                part.time_step = FRAMETIME;
                part.gravity = 0.0f;
                part.fade_time = (f32)((OF(u8, 0x4c) & 0x1ff0) != 0 ? 4.0 + 2.0 * (qrand() * (f64)(1.0f / 65535.0f)) : 10.0);
                ((MoveVehBoltSys *)(MoveBoltSys *)(*(GizForceBoltSys **)&g_unk00ecb160))
                    ->shoot_direction((GameObject_s *)object, &direction, NULL);
                range = part.fade_time * rocket_speed;
                part.recipient = ((FUN_00789ea0_fn)FUN_00789ea0)((GameObject_s *)object, (nuvec_s *)(object + 0x1ff0), &direction, range,
                                                                 range * range, 0, 1, 0, -1, 0.0f, NULL, 0);
                created = ((FUN_00a830b0_fn)FUN_00a830b0)(&part);
                if (created != NULL) {
                    *(i32 *)((char *)created + 0x228) = ObjHitObj_Flags((GameObject_s *)object);
                }
            }
        }
        if ((OF(u32, 0x1a40) & 0x20000) != 0 && (GAMECHAR->flags_144 & 2) == 0 && OF(u16, 0x15b0) != id_POLICECHOPPERBOSS) {
            FUN_0087e590((GameObject_s *)object);
        }
        if ((OF(u32, 0x1a40) & 0x20000) != 0 && (GAMECHAR->flags_144 & 2) != 0) {
            FUN_0087ea00((GameObject_s *)object, 3, 6.0f, 0xd0);
        }
        if ((OF(u32, 0x1a40) & 0x20000) != 0 && OF(u16, 0x15b0) == id_POLICECHOPPERBOSS) {
            FUN_0087ea00((GameObject_s *)object, 1, 6.0f, 0xd0);
        }
        if ((OF(u32, 0x1a3c) & 0x8000000) != 0 && OF(char *, 0x820) != NULL) {
            char *target = OF(char *, 0x820);
            nuvec_s *origin = (nuvec_s *)FUN_008db480((Unk42f3a0 *)object);
            f32 length = NuVecDist((nuvec_s *)(target + 0x1ff0), origin, &position);
            NuLgtLaser(testlaser_type, testlaser_sizew, testlaser_sizel, testlaser_sizewab, origin, &position, 0xff808040u, testlaser_endw,
                       length);
        }
        if (drawn && (OF(Unk004d6360CharData *, 0x1fd0)->model_flags & 8) != 0 && OF(f32, 0x17fc) == 1.0f) {
            i32 blade;
            for (blade = 0; blade < 4; ++blade) {
                if (GetBladeJoints((JObj *)object, joints, blade, NULL) != 0) {
                    i32 effect;
                    i32 count;
                    points[0] = LOCATOR_POS(joints[0]);
                    points[1] = LOCATOR_POS(joints[1]);
                    if (OF(i8, 0x1330 + blade) != -1 && OF(u8, 0x9db) == 5 && (OF(u8, 0x85c) & 4) == 0 && (OF(u8, 0x85c) & 8) == 0 &&
                        (OF(u8, 0x85c) & 0x10) == 0 && (OF(u8, 0x84c) == 2 || OF(u8, 0x84c) == 6)) {
                        i32 index;
                        if (OF(u8, 0x84c) == 6) {
                            index = BladeTab[OF(i8, 0x1330 + blade)].hit_effect;
                        } else {
                            index = BladeTab[OF(i8, 0x1330 + blade)].effect_6;
                        }
                        effect = DEBRIS_EFFECT(index);
                        if (effect != -1) {
                            count = ParticlesPerSecond(100.0f, FRAMETIME);
                            if (count > 0) {
                                value = qrand() * (1.0f / 65535.0f);
                                point.x = points[0].x + (points[1].x - points[0].x) * value;
                                point.y = points[0].y + (points[1].y - points[0].y) * value;
                                point.z = points[0].z + (points[1].z - points[0].z) * value;
                                AddVariableShotDebrisEffect(effect, &point, count, 0, 0);
                            }
                        }
                    }
                    if ((OF(u8, 0x4c) & 0x1ff0) != 0) {
                        i32 hit = 0;
                        i32 side;
                        for (side = 0; side < 2; ++side) {
                            i32 other = 1 - side;
                            NuVecSub(&delta, &points[other], &points[side]);
                            if (NewRayCastScaleYMask(&points[side], &delta, 0.0f, 1.0f, 0, lb1_var_009623b4 | 0x1f) != 0) {
                                f32 fraction = NewRayCastGetTOFI();
                                point.x = points[side].x + (points[other].x - points[side].x) * fraction;
                                point.y = points[side].y + (points[other].y - points[side].y) * fraction;
                                point.z = points[side].z + (points[other].z - points[side].z) * fraction;
                                effect = OF(i8, 0x1a6c) == -1 ? -1 : BladeTab[OF(i8, 0x1a6c)].effect_8;
                                if (effect != -1) {
                                    effect = DEBRIS_EFFECT(effect);
                                    if (effect != -1) {
                                        count = ParticlesPerSecond(50.0f, FRAMETIME);
                                        if (count > 0) {
                                            AddVariableShotDebrisEffect(effect, &point, count, 0, 0);
                                        }
                                    }
                                }
                                hit = 1;
                            }
                        }
                        if (hit && g_unk00f107d8 <= 0.0f && OF(u8, 0x1fbd) == 0 && OF(u8, 0x9db) != 5 && OF(u8, 0x9db) != 0x10 &&
                            OF(u8, 0x9db) != 0xd && OF(u8, 0x9db) != 0xe && !ObjBlocking((GameObject_s *)object)) {
                            FUN_00786030(GameAudio_GetSfxId(0x57), object, &point, 1);
                            g_unk00f107d8 = (qrand() * (1.0f / 65535.0f)) * 0.3f + 0.3f;
                            if (GetMenuID() == -1) {
                                NewRumble(*OF(nupad_s **, 0x1730), (qrand() * (1.0f / 65535.0f)) * 0.2f + 0.2f, 0);
                            }
                        }
                    }
                }
            }
        }
        if (VehicleArea != 0 && (OF(i8, 0x6c) == 0 || OF(i8, 0x6c) == 1)) {
            i32 index = OF(i8, 0x6c);
            if (OF(u16, 0x15b0) == id_BATCAR && (OF(u8, 0x4c) & 0x1ff0) != 0 && (OF(u8, 0x1a40) & 0x80) != 0 && POI(4) != NULL &&
                OF(f32, 0x2018) == 1.0f) {
                if (lb1_var_0093a4c4[index] == -1) {
                    AddDebrisEffect(&lb1_var_0093a4c4[index], DEBRIS_EFFECT(124), 0.0f, 0.0f, 0.0f);
                } else {
                    matrix = LOCATOR(2);
                    NuMtxPreRotateX(&matrix, 0x4000);
                    DebrisPosOrientationMtx(lb1_var_0093a4c4[index], &matrix);
                }
            } else {
                DebFreeInstantly(&lb1_var_0093a4c4[index]);
            }
        }
        if (OF(f32, 0x18d4) > 0.0f && OF(u8, 0x6e) == 0) {
            value = OF(f32, 0x212c) * (0.5 + qrand() * (1.0f / 65535.0f) * 0.5);
            u16 angle = (u16)qrand();
            position.x = OF(f32, 0x5c) + value * NuSinApprox(angle);
            position.y = (OF(f32, 0x60) + OF(f32, 0x2018) * OF(f32, 0x2018)) + 0.05f;
            position.z = OF(f32, 0x64) + value * NuCosApprox(angle);
            FUN_00870ac0((char *)WORLD, &position);
        }
        if ((OF(u8, 0x4c) & 0x1ff0) != 0) {
            i32 joint;
            for (joint = 0; joint < 20; ++joint) {
                if ((GAMECHAR->spark_joints & (1 << joint)) != 0 && POI(joint) != NULL) {
                    AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(119), &LOCATOR_POS(joint), 50, FRAMETIME, 0, 0, NULL);
                }
            }
        }
        if (g_unk0105d100 != 0 && OF(u8, 0x9db) == 0x4b && OF(u8, 0x218a) != 0 && OF(f32, 0x2160) != 2000000.0 &&
            (OF(u8, 0x1a40) & 0x80) != 0) {
            i32 count = 0;
            i32 joint = GAMECHAR->foot_joints[0];
            i32 index;
            if (joint != -1 && POI(joint) != NULL) {
                points[count++] = LOCATOR_POS(joint);
            }
            joint = GAMECHAR->foot_joints[1];
            if (joint != -1 && POI(joint) != NULL) {
                points[count++] = LOCATOR_POS(joint);
            }
            if (count == 0) {
                points[0].x = OF(f32, 0x5c) - NuSinApprox(OF(u16, 0x64)) * OF(f32, 0x212c);
                points[0].y = OF(f32, 0x2160);
                points[0].z = OF(f32, 0x64) - NuCosApprox(OF(u16, 0x64)) * OF(f32, 0x212c);
                count = 1;
            }
            rate = (f32)(OF(i8, 0x6c) != -1 ? 100 : 50);
            if (OF(u8, 0x9db) != 0x2a) {
                rate *= OF(f32, 0x18a0);
            }
            for (index = 0; index < count; ++index) {
                NUMTX orientation;
                NuMtxSetRotationX(&orientation, 0x4000);
                NuMtxRotateY(&orientation, OF(u16, 0x64));
                AddVariableShotDebrisEffectTimed5(DEBRIS_EFFECT(94), &points[index], NULL, (nuvec_s *)(object + 0x1fd8), (i32)rate,
                                                  FRAMETIME, &orientation, NULL, 20000, 0);
            }
        }
        if (OF(u8, 0x6d) != 0 && (GAMECHAR->flags_13c & 0x200000) != 0) {
            i32 count;
            i32 effect;
            i32 index;
            ((FUN_00791470_fn)FUN_00791470)((Unk631040Obj *)object, NULL, corners);
            if ((GAMECHAR->flags_14c & 0x100) != 0) {
                NuVecAdd(&points[0], &corners[2], &corners[3]);
                NuVecScale(&points[0], &points[0], 0.5f);
                count = 1;
            } else {
                points[0] = corners[2];
                points[1] = corners[3];
                count = 2;
            }
            if (OF(u8, 0x2185) == 6) {
                effect = VehicleArea != 0 ? 0x5d : 0x60;
            } else if (OF(u8, 0x2188) == 0x10 && ((DragWorld *)WORLD)->area != NULL &&
                       (*(u32 *)(((DragWorld *)WORLD)->area + 0x7c) & 0x180001) == 1) {
                effect = VehicleArea != 0 ? 0x5e : 0x61;
            } else {
                effect = VehicleArea != 0 ? 0x5c : 0x5f;
            }
            if (OF(u8, 0x9db) == 0x70) {
                rate = 50.0f;
            } else {
                rate = (f32)(abs(RotDiff(OF(u16, 0x1ec2), OF(u16, 0x64))) / (f32)(FRAMETIME * 32768.0) * 50.0);
                if (rate < 10.0f) {
                    rate = 10.0f;
                } else if (rate > 50.0f) {
                    rate = 50.0f;
                }
                rate = *(f32 *)(OF(char *, 0x1730) + 0x28) / GAMECHAR->run_speed * rate;
                if (count == 2) {
                    rate = (f32)(rate * 0.5);
                }
            }
            for (index = 0; index < count; ++index) {
                AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(effect), &points[index], (i32)rate, FRAMETIME, 0, 0, NULL);
            }
        }
    }
}

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
