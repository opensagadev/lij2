// from lb1 batman/unk_0042f290.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct FRAME_PAD;
struct LEVEL_OBJECT_RUNTIME_s;
struct Unk4b5ed0Obj;
struct Unk_GameObject50_0c;
struct nupad_s;
struct Unk4b5ed0Obj;
struct nupad_s;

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

typedef struct GAMECAMERA_s {
    u8 pad00[0x38];
    NUMTX mtx; // 0x38
    u8 pad78[0xa4];
    NUVEC position; // 0x11c
    NUVEC target;   // 0x128
    u8 pad134[0x10c];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;
struct GAMEPAD_s;

struct Unk_GameObject50 {
    u8 pad00[0x1f90];

    union {
        Unk_GameObject50_0c *p0c; // 0x0c
        i32 *animations;          // 0x0c, indexed by animation, 0 = none
    };
};

struct Unk_GameObject54_24 {
    u8 pad00[0x13c];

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

    u8 pad140[0x4];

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

    u8 b150; // 0x150
    u8 pad151[0x9f];
    i8 weapon_shoot_joints[4]; // 0x1f0
    u8 pad1f4[0x14];
    i8 b208; // 0x208
    u8 pad209[0x22];

    union {
        u8 hover_fall_mode; // 0x22b
        i8 b22b;
    };

    u8 pad22c[0xc];
};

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

    u8 pad14[0x1f94];
    Unk_GameObject54_24 *p24; // 0x1fa8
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

    u8 pad3c[0x10];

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

    u8 pad50[0x4];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x2];
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    u8 pad68[0x6];
    char b257; // 0x6e
    u8 pad6f[0x12d];
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x50];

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

    u8 pad1fc[0x4a];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    char b24c;       // 0x24c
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

    u8 pad484[0x37c];
    f32 f988;          // 0x800
    f32 context_timer; // 0x804
    u8 pad808[0x18];
    GameObject_s *force_target; // 0x820
    u8 pad824[0x4];
    void *p9b0; // 0x828
    u8 pad82c[0x1c];
    i16 context_animation; // 0x848
    u8 pad84a[0x8];
    u8 big_jump_animation;  // 0x852
    char character_context; // 0x853
    u8 pad854[0x3];
    u8 action_movement_state; // 0x857
    u8 pad858[0x4];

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

    u8 pad860[0xec];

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

    u8 pad97c[0x94];
    numtx_s locator_matrices[20]; // 0xa10
    u8 padf10[0xc0];
    GameObject_s *p1158; // 0xfd0
    u8 padfd4[0x13c];
    i32 dynamic_light_id; // 0x1110
    u8 pad1114[0x70];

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

    u8 pad118c[0x8];
    u8 jump_variant_state; // 0x1194
    u8 weapon_scale_state; // 0x1195
    u8 pad1196[0xee];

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

    u8 pad1294[0x118];
    f32 f1534; // 0x13ac
    u8 pad13b0[0x78];
    i16 character_id; // 0x1428
    u8 pad142a[0x82];
    i16 weapon_anim; // 0x14ac
    u8 pad14ae[0x2];
    i16 shoot_anim; // 0x14b0
    u8 pad14b2[0x27e];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x898];
    Unk_GameObject50 *p50; // 0x1fcc
    u8 pad1fd0[0x20];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0xec];
    nuvec_s upper_position; // 0x20e8
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x24];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x34];
};

struct GameObject_s;

void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 priority, f32 a, f32 b, f32 c);

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void NuMtxSetIdentity(NUMTX *m);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
i32 NuAtan2D(f32 dx, f32 dy);
extern "C" i32 lb1_fn_GetSfxId(const char *name);

struct APIDEBRISSYS_s {
    u8 pad00[0xc];
};

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

extern CHEAT_s lb1_var_00936f10[71];

typedef struct LEVELDATA_s {
    u8 pad00[0x62];
    i16 index; // 0x62
    u32 flags; // 0x64
    u8 pad68[0x68];
    f32 reflect_y; // 0xd0
    u8 padd4[0x7c];
} LEVELDATA;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad00[0x12c];
    struct LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x8];
    struct APIDEBRISSYS_s *debris_sys; // 0x138
    u8 pad13c[0x29c8];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2b04
    u8 pad2b08[0x28c0];
};

extern WORLDINFO_s *g_unk00ec8438;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern i32 g_unk00ecf91c[3];
extern f32 g_unk00ecf928;

struct Unk42f3a0 {
    u8 pad00[0x25c];
};

char *FUN_008db480(Unk42f3a0 *o);

struct Unk42fe30 {
    u8 pad00[0x25c];
};

struct Unk0042f410Info {
    u8 pad00[0x8];
    u64 flags; // 0x8
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
i32 FUN_008db500(GameObject_s *o);
struct NURAND_s;
extern i32 g_unk0105c684;
extern f32 g_unk00ecac38;
extern NURAND_s GAMERAND;
extern f32 FRAMETIME;
extern nuvec_s v001;
i32 Cheat_IsOn(CHEAT_s *cheat);

f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

f32 AnimListFrame(struct CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 FUN_007aef20(i32 id, i32 anim, f32 a, f32 b, i32 c);

float FUN_007ad2f0(struct CHARACTERMODEL_s *, int);
typedef float (*FUN_007ad2f0_fn)(void *animation_data);

void NewBuzz(nupad_s *pad, f32 duration, i32 frames);

void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

void FUN_0048d620(struct GameObject_s *, float, int);
typedef i32 (*FUN_0048d620_fn)(GameObject_s *obj, f32 time, GameObject_s *by);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b, i32 c, i32 d);

void FUN_007f5260(void *);
typedef void (*FUN_007f5260_fn)(void);

i32 qrand(void);
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out);

void FUN_008da1c0(struct WORLDINFO_s *, struct Zap4e0Obj *, struct nuvec_s *, struct nuvec_s *, float);
typedef void (*FUN_008da1c0_fn)(WORLDINFO_s *world, GameObject_s *obj, nuvec_s *a, nuvec_s *b, f32 dist);

i32 FUN_00852af0(GameObject_s *obj);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);

void FUN_008cb290(struct GameObject_s *, struct nuvec_s *);
typedef i32 (*FUN_008cb290_fn)(GameObject_s *object, nuvec_s *position);

void SetWeaponOut(GameObject_s *object);
float NuFloatRand(struct NURAND *rand);

void FUN_008dbda0(GameObject_s *obj_, i32 unused, i32 pressed) {
    GameObject_s *obj = (GameObject_s *)obj_;
    f32 temp;
    i32 event = 0;
    nuvec_s end;
    nuvec_s offset;
    nuvec_s candpos;
    f32 nearest;
    f32 animation_end;
    f32 lightning_start;
    f32 lightning_end;
    f32 *frame;
    GameObject_s *target;
    if ((u8)obj->character_context == 0x16) {
        nuvec_s origin;
        frame = AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->context_animation, 1, 0);
        if (frame == 0) {
            return;
        }
        target = obj->force_target;
        nuvec_s *zap_origin = (nuvec_s *)FUN_008db480((Unk42f3a0 *)obj);
        if ((obj->context_variant_flags & 0x40) == 0) {
            f32 start = AnimListFrame((CHARACTERMODEL_s *)obj->p50, obj->context_animation, 0);
            if (start >= 1.0f && *frame >= start) {
                event = 1;
            }
            if (!(start >= 1.0f) || event != 0) {
                obj->context_variant_flags |= 0x40;
            }
            if ((obj->context_variant_flags & 0x40) != 0) {
                NewBuzz(obj->p112c->pad, 0.1f, 0);
                if (target != 0) {
                    NuAtan2D(obj->collision_position.x - target->collision_position.x,
                             obj->collision_position.z - target->collision_position.z);
                    i32 deactivated;
                    if ((obj->flags1fc & 0x100) != 0 && Cheat_IsOn(&lb1_var_00936f10[CHEAT_SUPERZAPPER]) != 0 &&
                        (target->p54->model_flags & 0x10) != 0) {
                        g_unk0105c684 = 1;
                        if (ObjHitObj((GameObject_s *)obj, (GameObject_s *)target, -1, 0x401, 0, 1) == 2) {
                            goto after_event;
                        }
                        deactivated = ((FUN_0048d620_fn)FUN_0048d620)((GameObject_s *)target, g_unk00ecac38, 0);
                    } else {
                        deactivated =
                            ((FUN_0048d620_fn)FUN_0048d620)((GameObject_s *)obj->force_target, g_unk00ecac38, (GameObject_s *)obj);
                    }
                    if (deactivated != 0 && (obj->flags1fc & 0x100) != 0) {
                        ((FUN_007f5260_fn)FUN_007f5260)();
                        if (Cheat_IsOn(&lb1_var_00936f10[CHEAT_SUPERASTROMECH]) != 0 && (target->p54->model_flags & 0x10) != 0 &&
                            (target->p54->p24->flags13c & 0x40) == 0) {
                            target->action_movement_state = 2;
                            target->f988 = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
                        }
                    }
                } else {
                    ((FUN_008eb690_fn)FUN_008eb690)(g_unk00ec8438->debris_sys, 0x34, zap_origin);
                }
            }
        }
    after_event:
        animation_end = ((FUN_007ad2f0_fn)FUN_007ad2f0)((void *)obj->p50->animations[obj->context_animation]);
        lightning_start = AnimListFrame((CHARACTERMODEL_s *)obj->p50, obj->context_animation, 1);
        if (lightning_start >= 1.0f && lightning_start < animation_end) {
            lightning_end = AnimListFrame((CHARACTERMODEL_s *)obj->p50, obj->context_animation, 2);
            if (lightning_end > lightning_start) {
                if (animation_end < lightning_end) {
                    lightning_end = animation_end;
                }
                if (*frame >= lightning_start && *frame <= lightning_end && obj->dynamic_light_id != -1) {
                    signed char loc = obj->p54->p24->weapon_shoot_joints[0];
                    if (loc != -1) {
                        nuvec_s *s = (nuvec_s *)&obj->locator_matrices[loc].m30;
                        ((i32 *)&origin)[0] = ((i32 *)&obj->locator_matrices[loc].m30)[0];
                        ((i32 *)&origin)[1] = ((i32 *)s)[1];
                        ((i32 *)&origin)[2] = ((i32 *)s)[2];
                    } else {
                        ((i32 *)&origin)[0] = ((i32 *)&obj->upper_position)[0];
                        ((i32 *)&origin)[1] = ((i32 *)&obj->upper_position)[1];
                        ((i32 *)&origin)[2] = ((i32 *)&obj->upper_position)[2];
                    }
                    if (target != 0) {
                        GetUnk4b5ed0Pos((Unk4b5ed0Obj *)target, (nuvec_s *)&end);
                    } else {
                        end.x = end.y = 0.0f;
                        end.z = 0.36f * 0.8f;
                        offset.x = (f32)((f64)0.1f - (f64)NuFloatRand((struct NURAND *)&GAMERAND) * (f64)0.2f);
                        offset.y = (f32)((f64)0.1f - (f64)NuFloatRand((struct NURAND *)&GAMERAND) * (f64)0.2f);
                        offset.z = (f32)((f64)0.1f - (f64)NuFloatRand((struct NURAND *)&GAMERAND) * (f64)0.2f);
                        NuVecRotateY(&end, &end, obj->movement_angle);
                        NuVecAdd(&end, &end, &origin);
                        NuVecAdd(&end, &end, &offset);
                    }
                    temp = NuVecDist(&origin, &end, 0);
                    ((FUN_008da1c0_fn)FUN_008da1c0)(g_unk00ec8438, obj, &origin, &end, temp);
                    if (event != 0) {
                        if (target != 0) {
                            ((FUN_008eb690_fn)FUN_008eb690)(g_unk00ec8438->debris_sys, 0x88, &end);
                        }
                        GameAudio_PlaySfx(lb1_fn_GetSfxId("Riddler_MindControl_Zap"), &obj->collision_position,
                                          GameAudio_GetPlrSfxBits(obj), 1);
                    }
                }
            }
        }
        SetObjAsHeadTarget((GameObject_s *)obj, (GameObject_s *)target, 3, 1.0f, 0.0f, 0.0f);
        temp = obj->context_timer - FRAMETIME;
        obj->context_timer = temp;
        if (temp <= 0.0f) {
            obj->character_context = 0xff;
        }
        return;
    }
    if (pressed == 0) {
        return;
    }
    if ((obj->p54->p24->flags148 & 0x2000) == 0) {
        return;
    }
    i32 anim;
    if (obj->jump_variant_state == 1) {
        if ((u8)obj->character_context != 0xff) {
            return;
        }
        if (obj->p50->animations[0x3c] == 0) {
            return;
        }
        anim = 0x3c;
    } else {
        i32 *table;
        if ((u8)obj->ground_flags == 0 || FUN_00852af0((GameObject_s *)obj) == 0) {
            return;
        }
        table = obj->p50->animations;
        if (table[0x1a2] != 0) {
            anim = 0x1a2;
        } else {
            anim = obj->shoot_anim;
            if (table[obj->shoot_anim] == 0) {
                return;
            }
            anim = obj->shoot_anim;
            if (anim == -1) {
                return;
            }
        }
    }
    nearest = 0.36f;
    obj->force_target = 0;
    NuVecRotateY(&offset, &v001, obj->movement_facing_angle);
    {
        nuvec_s origin;
        GameObject_s *cand = (GameObject_s *)Obj;
        i32 index;
        for (index = 0; index < HIGHGAMEOBJECT; index++, cand++) {
            if (cand == obj) {
                continue;
            }
            if (FUN_008db500((GameObject_s *)cand) == 0) {
                if ((obj->flags1fc & 0x100) == 0 || (cand->flags1fc & 1) == 0 || (cand->flags1fc & 0x2000) == 0 || cand->b257 != 0 ||
                    (u8)cand->character_context == 0x17) {
                    continue;
                }
                if ((obj->p54->model_flags & 0x40) == 0 || cand->p54->p24->hover_fall_mode != 1) {
                    if (Cheat_IsOn(&lb1_var_00936f10[CHEAT_SUPERZAPPER]) == 0 || cand->p50->animations[0x41] == 0) {
                        continue;
                    }
                }
            }
            {
                signed char loc = obj->p54->p24->weapon_shoot_joints[0];
                if (loc != -1) {
                    nuvec_s *s = (nuvec_s *)&obj->locator_matrices[loc].m30;
                    ((i32 *)&origin)[0] = ((i32 *)&obj->locator_matrices[loc].m30)[0];
                    ((i32 *)&origin)[1] = ((i32 *)s)[1];
                    ((i32 *)&origin)[2] = ((i32 *)s)[2];
                } else {
                    ((i32 *)&origin)[0] = ((i32 *)&obj->upper_position)[0];
                    ((i32 *)&origin)[1] = ((i32 *)&obj->upper_position)[1];
                    ((i32 *)&origin)[2] = ((i32 *)&obj->upper_position)[2];
                }
            }
            GetUnk4b5ed0Pos((Unk4b5ed0Obj *)cand, (nuvec_s *)&candpos);
            f32 dsq = NuVecDistSqr(&candpos, &origin, &end);
            if (dsq < nearest && offset.z * end.z + offset.x * end.x > 0.0) {
                nearest = dsq;
                obj->force_target = cand;
            }
        }
    }
    obj->character_context = 0x16;
    obj->context_animation = anim;
    obj->context_timer = FUN_007aef20(obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
    obj->context_variant_flags &= ~0x40;
    if (obj->force_target != 0) {
        ((FUN_008cb290_fn)FUN_008cb290)((GameObject_s *)obj, &obj->force_target->position);
    }
    SetWeaponOut((GameObject_s *)obj);
}

char *FUN_008db610(Unk42fe30 *o);

struct Unk42fec0Target {
    u8 pad00[0x64];
    u16 f246; // 0x64
    u8 pad66[0x2a];
    u16 f5a; // 0x90
    u8 pad92[0x1b6];
};

struct Unk42fec0Obj {
    u8 pad00[0x95e];
    u16 f5a; // 0x95e
    f32 f5c; // 0x960
    u8 pad964[0x4];
    f32 f64; // 0x968
    f32 f68; // 0x96c
    f32 f6c; // 0x970
    f32 f70; // 0x974
    u8 pad978[0x934];
    Unk42fec0Target *f9a8; // 0x12ac
    u8 pad12b0[0xa94];
    f32 f1440; // 0x1d44
    f32 f1444; // 0x1d48
    f32 f1448; // 0x1d4c
};

void FUN_008dc570(Unk42fec0Obj *obj) {
    Unk42fec0Target *t = obj->f9a8;
    if (t != 0) {
        i32 iv[3];
        iv[0] = g_unk00ecf91c[0];
        iv[1] = g_unk00ecf91c[1];
        iv[2] = g_unk00ecf91c[2];
        f32 *v = (f32 *)iv;
        NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, t->f246);
        NuVecAdd((nuvec_s *)v, (nuvec_s *)v, (nuvec_s *)((char *)t + 0x14));
        obj->f68 = obj->f1440 = (v[0] - obj->f5c) * 10.0;
        obj->f6c = obj->f1444 = 0.0f;
        obj->f70 = obj->f1448 = (v[2] - obj->f64) * 10.0;
        obj->f5a = t->f5a + 0x8000;
    } else {
        obj->f68 = obj->f1440 = 0.0f;
        obj->f6c = obj->f1444 = 0.0f;
        obj->f70 = obj->f1448 = 0.0f;
    }
}

extern i16 id_PENGUIN_BOMB;

void GameCam_NewShake(struct GAMECAMERA_s *, float, float, float, int);
typedef void (*GameCam_NewShake_fn)(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);

void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);
void Hint_SetComplete(i32 id);
void Player_ClearContext(GameObject_s *obj, i32 mode);
extern "C" i32 CannotKill(struct Obj005dfb50 *obj);
void SlowWeaponIn(GameObject_s *object);
void FUN_008c9910(GameObject_s *obj, i32 force_sound);

void ElectricShock_MoveCode(GameObject_s *go, int unused, int pressed) {
    GameObject_s *obj = (GameObject_s *)go;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    f32 *frame;
    f32 temp;
    f32 dist;
    GameObject_s *target;
    nuvec_s forward;
    nuvec_s delta;
    if (obj->character_context == 0x7b) {
        target = obj->force_target;
        if (target == 0 || target->character_context != 0x71) {
            obj->character_context = 0xff;
            return;
        }
        temp = obj->context_timer - FRAMETIME;
        obj->context_timer = temp;
        if (temp <= 0.0f) {
            obj->character_context = 0xff;
        }
        frame = AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->context_animation, 0, 0);
        if (frame == 0) {
            return;
        }
        target = obj->force_target;
        nuvec_s *hand = (nuvec_s *)FUN_008db610((Unk42fe30 *)obj);
        AddVariableShotDebrisEffectTimed1(*(i32 *)(*(i32 *)((char *)g_unk00ec8438->debris_sys + 8) + 0x6f4),
                                          (nuvec_s *)&obj->locator_matrices[obj->p54->p24->b208].m30, 0x1e, FRAMETIME, 0, 0, 0);
        if ((obj->context_variant_flags & 0x40) == 0) {
            f32 mtx[16];
            i32 *iv = (i32 *)&forward;
            iv[0] = g_unk00ecf91c[0];
            iv[1] = g_unk00ecf91c[1];
            iv[2] = g_unk00ecf91c[2];
            nuvec_s *v = &forward;
            NuVecRotateY(v, v, obj->movement_angle);
            NuVecAdd(v, v, &obj->collision_position);
            NuMtxSetIdentity((numtx_s *)mtx);
            NuMtxTranslate((numtx_s *)mtx, v);
            obj->carry_basis[0] = *(nuvec_s *)&mtx[0];
            obj->carry_basis[1] = *(nuvec_s *)&mtx[4];
            obj->carry_basis[2] = *(nuvec_s *)&mtx[8];
            obj->attach_offset = *(nuvec_s *)&mtx[12];
            obj->context_variant_flags |= 0x40;
        } else {
            if (target != 0 && *(u8 *)(*(i32 *)((char *)g_unk00ec8438 + 0x2b04) + 0xf3e) != 0) {
                temp = obj->f988 - FRAMETIME;
                obj->f988 = temp;
                if (temp < 0.0f) {
                    obj->f988 = 0.1f;
                    if ((f32)qrand() < g_unk00ecf928) {
                        target->context_variant_flags |= 1;
                        obj->context_variant_flags |= 1;
                        ((GameCam_NewShake_fn)GameCam_NewShake)(GameCam, 1.0f, 0.5f, 1.0f);
                    } else {
                        target->context_variant_flags &= ~1;
                        obj->context_variant_flags &= ~1;
                    }
                }
            }
            if (obj->context_timer <= 0.0f) {
                obj->character_context = 0xff;
                ((FUN_008eb690_fn)FUN_008eb690)(g_unk00ec8438->debris_sys, 2, hand);
                NewBuzz(obj->p112c->pad, 0.1f, 0);
                GameAudio_PlaySfx(lb1_fn_GetSfxId("Joker_Elec_Hand_end"), &obj->collision_position, GameAudio_GetPlrSfxBits(obj), 1);
                if (target != 0) {
                    if ((u8)target->b24c != 0xff) {
                        ObjHitObj((GameObject_s *)obj, (GameObject_s *)target, 2, 0, 0, 1);
                    } else {
                        i32 points;
                        target->context_variant_flags &= ~1;
                        KillParts((GameObject_s *)target, -1, -1, 0, 0.0f, 0, 0, 0.0f);
                        KillGameObject((GameObject_s *)target, 2, 0);
                        points = target->big_jump_animation * 100;
                        if (points > 0) {
                            AddMiscPickups(&target->collision_position, -1, points, 0, 1);
                        }
                    }
                    if ((obj->flags1fc & 0x100) != 0) {
                        ((FUN_007f5260_fn)FUN_007f5260)();
                    }
                } else {
                    ((FUN_008eb690_fn)FUN_008eb690)(g_unk00ec8438->debris_sys, 0x34, hand);
                }
            } else {
                GameAudio_PlaySfx(lb1_fn_GetSfxId("Joker_Elec_Hand_Loop"), &obj->collision_position, GameAudio_GetPlrSfxBits(obj), 1);
            }
        }
        SetObjAsHeadTarget((GameObject_s *)obj, (GameObject_s *)target, 3, 1.0f, 0.0f, 0.0f);
        return;
    }
    if (obj->character_context == 0x71) {
        target = obj->force_target;
        if (target != 0 && (target->flags1fc & 0x2000) != 0 && target->b257 == 0 && target->character_context == 0x7b &&
            target->force_target == obj) {
            return;
        }
        obj->character_context = 0xff;
        return;
    }
    if ((obj->flags1fc & 0x100) == 0) {
        return;
    }
    if (pressed == 0) {
        return;
    }
    if ((obj->p54->p24->b150 & 1) == 0) {
        return;
    }
    if (FUN_00852af0((GameObject_s *)obj) == 0) {
        return;
    }
    if (obj->p50->animations[0x117] == 0) {
        return;
    }
    if ((u8)obj->ground_flags == 0) {
        return;
    }
    if (FUN_00852af0((GameObject_s *)obj) == 0) {
        return;
    }
    temp = 0.36f;
    obj->force_target = 0;
    obj->p9b0 = 0;
    NuVecRotateY(&forward, &v001, obj->movement_facing_angle);
    obj->force_target = 0;
    {
        GameObject_s *cand = (GameObject_s *)Obj;
        i32 index;
        for (index = 0; index < HIGHGAMEOBJECT; index++, cand++) {
            if ((cand->flags1fc & 0x2000) == 0 || cand->b257 != 0 || (cand->flags140c & 0x80000000) != 0 ||
                (cand->p54->model_flags & 0x2000) != 0 || cand->character_id == id_PENGUIN_BOMB) {
                continue;
            }
            if (cand->p1158 != 0 && cand->character_context == 0x3b) {
                continue;
            }
            if (CannotKill((Obj005dfb50 *)cand) != 0) {
                continue;
            }
            if (cand->f1534 > 0.0f) {
                continue;
            }
            if ((cand->flags1410 & 0x4000000) != 0 || cand == obj) {
                continue;
            }
            i32 can = FUN_008db500((GameObject_s *)cand);
            if (can == 0 && ((obj->flags1fc & 0x100) == 0 || (cand->flags1fc & 1) == 0 || (cand->flags1fc & 0x2000) == 0 ||
                             cand->b257 != can || cand->character_context == 0x17)) {
                continue;
            }
            if (cand->lower_position.y > obj->collision_position.y) {
                continue;
            }
            dist = NuVecDistSqr(&cand->collision_position, &obj->collision_position, &delta);
            if (dist < temp && delta.x * forward.x + delta.z * forward.z > 0.0) {
                temp = dist;
                obj->force_target = cand;
            }
        }
    }
    target = obj->force_target;
    if (target == 0) {
        return;
    }
    {
        u32 level;
        if (obj->big_jump_animation < 0xff && obj->action_movement_state == 1 && (obj->flags1fc & 0x100) != 0) {
            level = obj->big_jump_animation + 1;
        } else {
            level = 1;
        }
        obj->context_variant_flags &= 0xffffffbe;
        obj->context_timer = 1.5f;
        obj->f988 = 0.0f;
        obj->character_context = 0x7b;
        obj->context_animation = 0x117;
        obj->big_jump_animation = (u8)level;
        Player_ClearContext((GameObject_s *)target, 1);
        target->character_context = 0x71;
        target->force_target = obj;
        target->context_animation = target->p50->animations[0x117] != 0 ? 0x117 : 5;
        target->context_variant_flags &= ~1;
        target->big_jump_animation = (u8)level;
        Hint_SetComplete(0x1c0);
    }
    if ((obj->flags130c & 0x80000) != 0 && obj->weapon_scale_state == 0 && obj->character_context != 6 && obj->character_context != 7) {
        if ((u8)obj->ground_flags != 0 && obj->p112c->input_magnitude == 0.0f && obj->p50->animations[obj->weapon_anim] != 0) {
            if (obj->character_context == -1 || (((Unk0042f410Info *)CInfo)[obj->character_context].flags & 4) != 0) {
                SlowWeaponIn((GameObject_s *)obj);
                return;
            }
        }
        FUN_008c9910((GameObject_s *)obj, 1);
    }
}
