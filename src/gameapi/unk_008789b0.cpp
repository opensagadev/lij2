// from lb1 gameapi/grabber_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <xmmintrin.h>
struct ANIMPACKET_s;
struct AddPartParams;
struct CHARACTERMODEL_s;
struct GAMEANIMSET_s;
struct GAMEPAD_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct Unk6014c0Part;
struct Unk601750Obj;
struct Unk_GameObject50_0c;
struct ANIMPACKET_s;
struct AddPartParams;
struct CHARACTERMODEL_s;
struct GAMEANIMSET_s;
struct GAMEPAD_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct GIZMO_s;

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

struct GameObjectLight_s {
    u8 pad00[0x2c];
};

struct GameObject_s {
    u8 pad00[0x12];
    nuvec_s position; // 0x12
    u8 pad1e[0x2a];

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
    u8 pad66[0x7];
    i8 ground_flags; // 0x6d
    char b257;       // 0x6e
    u8 b259;         // 0x6f
    u8 pad70[0x1e];
    u16 facing_angle; // 0x8e
    u8 pad90[0x1a4];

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

    u8 pad238[0x50c];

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

    u8 pad768[0x1c];
    f32 context_timer; // 0x784
    u8 pad788[0x8];
    f32 context_duration; // 0x790
    u8 pad794[0x34];
    i16 context_animation; // 0x7c8
    u8 pad7ca[0x7];
    u8 context_phase;       // 0x7d1
    char character_context; // 0x7d2
    u8 pad7d3[0x9];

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

    u8 pad7e0[0xed0];
    GAMEPAD_s *p112c; // 0x16b0
    u8 pad16b4[0x34];
    GameObject_s *p1158; // 0x16e8
    u8 pad16ec[0x1a0];
    GameObjectLight_s lights[2]; // 0x188c
    u8 pad18e4[0xd8];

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

    u8 pad19c4[0x2b0];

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

    u8 pad1c84[0x238];
    nuvec_s saved_position; // 0x1ebc
    u8 pad1ec8[0x7a];
    i16 animation_index;    // 0x1f42
    i16 previous_animation; // 0x1f44
    u8 pad1f46[0x6];
    Unk_GameObject50 *p50; // 0x1f4c
    Unk_GameObject54 *p54; // 0x1f50
    u8 pad1f54[0x4];
    nuvec_s velocity; // 0x1f58
    u8 pad1f64[0x18];
    nuvec_s start_position; // 0x1f7c
    u8 pad1f88[0x10];
    f32 scale; // 0x1f98
    u8 pad1f9c[0x110];
    f32 radius; // 0x20ac
    f32 height; // 0x20b0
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
    nuvec_s velocity; // 0x80
    u8 pad8c[0x50];
    f32 radius; // 0xdc
    u8 pade0[0x8];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x46];
    i16 type; // 0x142
    u8 pad144[0x4];

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte
    };

    u8 pad14c[0x4];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xf4];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct LEVELDATA_s *current_level; // 0x130
    u8 pad134[0x4];
    struct LEVELPROGRESS_s *level_progress; // 0x138
    u8 pad13c[0x40];
    struct APIDEBRISSYS_s *debris_sys; // 0x17c
    u8 pad180[0x2c];
    void *terrain; // 0x1ac
    u8 pad1b0[0x18c];
    void *rtl_set; // 0x33c
    u8 pad340[0x14];
    GIZMOSYS_s *gizmo_sys; // 0x354
    u8 pad358[0x1cec];
    struct GRABBERSYS_s *grabber_sys; // 0x2044
    u8 pad2048[0x1e08];
    struct PLUGSYS_s *plug_sys; // 0x3e50
    u8 pad3e54[0x1574];
};

extern WORLDINFO_s *WORLD;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 FUN_00878580(f32 dx, f32 dy);
typedef struct numtx_s NUMTX;

struct APIDEBRISSYS_s {
    u8 pad00[0xc];
};

struct TERRSURFACE_s {
    char name[16]; // 0x0
    u8 pad10[0x4];
    u32 flags; // 0x14
    i16 sfx;   // 0x18
    u8 pad1a[0x2];
};

#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)
struct GIZMOPICKUPSYS_s;
extern i16 lb1_var_009618d0;
extern i32 LEGOCONTEXT_TECHNO;
extern i32 Paused;
static f32 FUN_008786c0(i32 angle);

struct GRABBERSYS_s {
    u8 pad00[0x692];
    u8 active; // 0x692
};

typedef struct LEVELDATA_s {
    char dir[0x40];  // 0x0
    char name[0x20]; // 0x40
    u8 pad60[0x4];
    u32 flags; // 0x64
    u8 pad68[0x68];
    f32 reflect_y; // 0xd0
    u8 padd4[0x7c];
} LEVELDATA;

static f32 FUN_008786c0(i32 angle) {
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
    return FUN_008786c0(angle + 0x4000);
}

static void NuVec4Copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

extern "C" struct numtx_s vumtx_identity;

static void FUN_00878890(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = FUN_008786c0(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

struct ClimbTypeEnt {
    u32 flags; // 0x0
    u8 pad04[0x18];
};

struct GrabberTerrainView {
    u8 pad00[0x660];
    f32 f660; // 0x660
    u8 pad664[0x4];
    f32 f668; // 0x668
    u8 pad66c[0xc];
    u16 a678; // 0x678
    u16 a67a; // 0x67a
    u8 pad67c[0x18];
    u32 flags694; // 0x694
};

extern i32 lb1_var_00962db4;
extern i32 g_unk00ecb648;
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
extern "C" struct numtx_s vumtx_identity;

static void NuMtxSetRotationZInline(f32 *m, i32 a) {
    f32 cosz = NuCosApprox(a);
    f32 sinz = FUN_008786c0(a);
    m[0] = cosz;
    m[1] = sinz;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = -sinz;
    m[5] = cosz;
    m[6] = 0.0f;
    m[7] = 0.0f;
    // the lower rows of the second identity
    extern struct numtx_s vumtx_identity;
    m[8] = vumtx_identity.m20;
    m[9] = vumtx_identity.m21;
    m[10] = vumtx_identity.m22;
    m[11] = vumtx_identity.m23;
    m[12] = vumtx_identity.m30;
    m[13] = vumtx_identity.m31;
    m[14] = vumtx_identity.m32;
    m[15] = vumtx_identity.m33;
}

static void FUN_00878890(f32 *m, i32 a);
struct APIDEBRISSYS_s;
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

i32 Grabber_IsActiveGrabber(GameObject_s *object) {
    GRABBERSYS_s *sys = WorldInfo_CurrentlyActive()->grabber_sys;
    if (sys == 0) {
        return -1;
    }
    if ((object->p54->p24->flags148 & 0x8000000) == 0) {
        return -1;
    }
    return sys->active != 0;
}

struct GameObject_s;
void Player_ClearContext(GameObject_s *object, i32 mode);
void FUN_0078ed80(f32 strength, f32 duration, i32 frames, i32 a);
void Hint_SetComplete(i32 id);
extern i32 lb1_var_0096054c;
extern i16 lb1_var_00961a4c;
extern i32 lb1_var_00960dd8;
struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern f32 lb1_var_009ca98c;
extern "C" nuvec_s ShadNorm;

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern "C" i32 ShadowInfo(void);
extern "C" void NewTerrPlatformsOff(void);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

static i32 lb1_fn_Grabber_Terrain(GrabberTerrainView *g, nuvec_s *pos, i32 off) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuVec4Copy(0, 0);
    }
    f32 p[3];
    p[0] = pos->x;
    p[1] = pos->y + 0.25;
    p[2] = pos->z;
    if (off != 0) {
        NewTerrPlatformsOff();
    }
    f32 h = GameShadow(0, (nuvec_s *)p, lb1_var_009ca98c, -1);
    if (h != 2000000.0) {
        u32 idx = ShadowInfo();
        if (idx <= 0x1f) {
            ClimbTypeEnt *c = &((ClimbTypeEnt *)ClimbTypes)[idx];
            if ((c->flags & 0x200) || (g->flags694 & 0x200)) {
                g->f660 = h;
                FindAnglesZX((nuvec_s *)((f32 *)&ShadNorm), &g->a678, &g->a67a);
                if (c->flags & 2) {
                    g->f668 = h;
                } else {
                    g->f668 = 2000000.0f;
                }
                return 1;
            }
        }
    }
    return 0;
}

static void Grabber_GrabVictim(GameObject_s *victim) {
    Player_ClearContext((GameObject_s *)victim, 0);
    victim->character_context = lb1_var_0096054c;
    victim->context_animation = lb1_var_00961a4c;
    if (victim->p50->animations[victim->context_animation] == 0) {
        victim->context_animation = lb1_var_009618d0;
    }
    FUN_0078ed80(0.0f, 0.1f, 0, 0);
    victim->context_timer = 0.0f;
    victim->context_duration = 0.75f;
    victim->external_force = victim->start_position;
    victim->context_phase = 0;
    Hint_SetComplete(lb1_var_00960dd8);
}

struct Unk601a40Obj {
    u8 pad00[0x1fc];
    u32 flags1fc; // 0x1fc
    u8 pad200[0xa08];
    f32 xc08, yc08, zc08; // 0xc08
    u8 padc14[0xa34];
};

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a, GameObject_s *b, i32 c);

void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
void PartStop_Grabber(Unk6014c0Part *part);
void lb1_fn_PlaySfx(char *name, nuvec_s *pos);
void PartKill_Grabber(PART_s *part_in, i32 unused);
void PartMove_Grabber(Unk601750Obj *obj, f32 dt);
struct PART_s;
void PartImpact_Grabber(PART_s *part);
Unk601a40Obj *Grabber_FindControllerObj(void);
i32 IsGrabbable(GameObject_s *object);

struct GRVAnimSet {
    u8 pad00[0xa];
    u8 playing : 1; // 0xa
    u8 pad0b[0x9];
    i32 state; // 0x14
};

struct GRVObstacle {
    char pad0[0x34];
    GRVAnimSet *anim_set; // 0x34
    char pad38[0xc8 - 0x38];
    u32 : 1; // 0xc8
    u32 visible : 1;
};

struct GRVGizmo {
    GRVObstacle *obstacle;
};

struct GRVHierarchy {
    u8 pad00[0x19c];
    i32 shadow_groups;         // 0x19c
    u8 suppress_shadow_points; // 0x1a0
    u8 pad1a1[0x3];
};

struct GRVModel {
    i16 id; // 0x0
    u8 pad02[0x2];
    GRVHierarchy *hierarchy; // 0x4
    u8 pad08[0x4];
    void **anims; // 0xc
    u8 pad10[0x4];
    void *poi; // 0x14
};

struct GRVBlowupType {
    u8 pad00[0x30];
    nuhspecial_s animated_special; // 0x30
};

struct GRVBlowup {
    numtx_s matrix; // 0x0
    u8 pad40[0x18];
    nuvec_s mid_position; // 0x58
    u8 pad64[0x4c];
    GRVBlowupType *type; // 0xb0
};

struct GRVLights {
    f32 data[0x2ec / 4];
};

struct GRVCData {
    u8 pad0[0x48];
};

struct GRVGCData {
    i32 make_layer_list; // 0x0
    u8 pad04[0x23c];
};

struct GRVLevelProg {
    u8 pad00[0x2810];
    f32 x;    // 0x2810
    f32 y;    // 0x2814
    f32 z;    // 0x2818
    u8 b281c; // 0x281c
    u8 b281d; // 0x281d
    u8 pad281e[0x2];
};

struct GRVLevelEnt {
    u8 pad00[0x2800];
    u32 flags; // 0x2800
    u8 pad2804[0x68c];
};

struct GRVV3 {
    u32 a, b, c;
};

struct GRVObj {
    u8 pad00[0xd8];
    i8 b; // 0xd8
};

struct GRVWorldPtr {
    u8 pad00[0x12c];
    GRVObj *obj; // 0x12c
};

struct GRVDebrisEffect {
    i32 id; // 0x0
    u8 pad04[0x10];
};

struct GRVDebris {
    u8 pad00[0x1f8c];
    GRVDebrisEffect *effects; // 0x1f8c
};

struct GRD;

struct GRV {
    numtx_s matrix; // 0x0
    u8 pad40[0x500];
    numtx_s carried_matrix; // 0x540
    f32 ix, iy, iz;         // 0x580
    u8 pad58c[0xc];
    f32 vx, vy, vz; // 0x598
    u8 pad5a4[0x10];

    union {
        char anim[0x5fc - 0x5b4]; // 0x5b4

        struct {
            char pad5b4[0x5ea - 0x5b4];
            i16 animation_index;     // 0x5ea
            i16 previous_animation;  // 0x5ec
            i16 requested_animation; // 0x5ee
        };
    };

    u8 pad5fc[0xc];
    nuhspecial_s shadow_special;           // 0x608
    char grab_sound_effect[0x634 - 0x614]; // 0x614
    u8 pad634[0x68c];
    numtx_s grab_matrix; // 0xcc0
    u8 padd00[0xc8c];
    f32 gx, gy, gz; // 0x198c
    u8 pad1998[0xc];
    f32 tx, ty, tz; // 0x19a4
    u8 pad19b0[0x10];
    GRVModel *model; // 0x19c0
    u8 pad19c4[0x60];
    nuhspecial_s special; // 0x1a24
    u8 pad1a30[0x2c];
    GameObject_s *victim;      // 0x1a5c
    GRVObstacle *act;          // 0x1a60
    GRVObstacle *dir[4];       // 0x1a64
    GRVBlowup *blowup;         // 0x1a74
    f32 scale;                 // 0x1a78
    f32 speed;                 // 0x1a7c
    f32 radius;                // 0x1a80
    f32 stuck_timer;           // 0x1a84
    f32 floor_h;               // 0x1a88
    f32 carried_height_offset; // 0x1a8c
    f32 shadow_h;              // 0x1a90
    f32 animation_timer;       // 0x1a94
    f32 timer;                 // 0x1a98
    i32 grab_effect;           // 0x1a9c
    u16 shadow_z_angle;        // 0x1aa0
    u16 shadow_x_angle;        // 0x1aa2
    u8 pad1aa4[0x2];
    i16 plat; // 0x1aa6
    u8 pad1aa8[0x8];
    u16 yaw;        // 0x1ab0
    u16 target_yaw; // 0x1ab2
    u16 start_ang;  // 0x1ab4
    u8 state;       // 0x1ab6
    u8 move;        // 0x1ab7
    u8 invert_x;    // 0x1ab8
    u8 pad1ab9;
    u8 b692; // 0x1aba
    u8 b693; // 0x1abb
    u8 pad1abc[0x8];

    union {
        u32 flags; // 0x694

        struct {
            u32 : 1;
            u32 lifted : 1;  // 0x2
            u32 latched : 1; // 0x4
            u32 held : 1;    // 0x8
            u32 rotate : 1;  // 0x10
            u32 : 1;
            u32 bit6 : 1; // 0x40
            u32 : 1;
            u32 bit8 : 1;   // 0x100
            u32 driven : 1; // 0x200
            u32 : 1;
            u32 magnet : 1; // 0x800
            u32 bit12 : 1;  // 0x1000
        } bits;
    };

    u8 pad1ac8[0x1428];
    i16 sfx[7]; // 0x2ef0
    u8 pad2efe[0x2];
};

struct GRVWorld {
    u8 pad00[0x12c];
    GRVObj *obj; // 0x12c
    u8 pad130[0x4];
    GRVLevelProg *level_progress; // 0x134
    GRVDebris *debris;            // 0x138
    u8 pad13c[0x218];
    GIZMOSYS_s *gizmo_sys; // 0x354
    u8 pad358[0x260c];
    void *terrain; // 0x2964
    u8 pad2968[0x1e98];
    GRV *grabber; // 0x4800
};

extern i32 obstacle_gizmotype_id;
struct WORLDINFO_s;
extern GRVLevelEnt *LevelProgressData;

void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET_s *packet, i32 animation);

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);
void PlaySfxById(i32 sfx_id, nuvec_s *position);

#define GRABBERGRABPOS005FE000(g)                                                                                                          \
    ((g)->model != NULL && ((g)->flags & 1) != 0 && (g)->model->poi != NULL ? (nuvec_s *)&(g)->grab_matrix.m30 : (nuvec_s *)&(g)->gx)

void rtlResetEx(char *o, i32 flag);
void FUN_009b4380(char *obj);

void rtlApplySetScale(void *a, struct RtlSrchView *p, void *c, i32 d, void *e, f32 f, i32 g);

void FUN_0083bf80(i32 enable);
void FUN_0083bf90(void);

i32 FUN_007aa200(void *model, void *character_data, void *animation, void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints, i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);

i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane, numtx_s *result);

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef int (*NuSpecialDrawAt_fn)(nuhspecial_s *sp, numtx_s *mtx);

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void FUN_006725a0(float *, float, unsigned short, unsigned short, unsigned short, unsigned short, int);
typedef void (*FUN_006725a0_fn)(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);

extern i32 MakeLayerList;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern f32 FRAMETIME;

void Grabber_Draw(WORLDINFO_s *world) {
    GRV *g = (GRV *)world->grabber_sys;
    nuvec_s *grab_position = 0;
    numtx_s matrix;
    numtx_s reflection;
    nuvec_s position;
    GRVLights lights;
    numtx_s joints[64];

    if (g == 0 || g->b693 == 0) {
        return;
    }
    if (g->model != 0) {
        grab_position = GRABBERGRABPOS005FE000(g);
        rtlResetEx((char *)&lights, 1);
        ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(WORLD->rtl_set, &lights, grab_position, 0, -1, 1.0f, 0);
        FUN_009b4380((char *)&lights);
    } else if (!NuSpecialGetVisibilityFn(&g->special)) {
        return;
    }
    matrix = *NuSpecialGetDrawMtx(&g->special);
    if (g->floor_h != 2000000.0f) {
        if ((g->flags & 0x20) && (g->model == 0 || g->model->hierarchy->shadow_groups == 0)) {
            Unk601a40Obj *grabbed;
            if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
                position.x = grabbed->xc08;
                position.y = g->floor_h + 0.005f;
                position.z = grabbed->zc08;
            } else {
                position.x = g->gx;
                position.y = g->floor_h + 0.005f;
                position.z = g->gz;
            }
            if (NuSpecialExistsFn(&g->shadow_special)) {
                NuMtxSetRotationZInline(&reflection.m00, g->shadow_x_angle);
                FUN_00878890(&reflection.m00, g->shadow_z_angle);
                NuMtxTranslate(&reflection, &position);
                ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&g->shadow_special, &reflection);
            } else {
                ((FUN_006725a0_fn)FUN_006725a0)((nuvec_s *)&position.x, g->radius, 0x80, g->shadow_z_angle, 0, g->shadow_x_angle);
            }
        }
        if (g->shadow_h != 2000000.0f) {
            MatrixReflectionVU0_AXISY(&matrix, g->shadow_h, WORLD->current_level->reflect_y, &reflection);
        }
    }
    if (g->model != 0) {
        g->flags &= ~1;
        MakeLayerList = ((GRVGCData *)GCDataList)[g->model->id].make_layer_list;
        if (g->flags & 0x20) {
            g->model->hierarchy->suppress_shadow_points = 0;
            FUN_0083bf80(0);
        } else {
            g->model->hierarchy->suppress_shadow_points = 1;
            FUN_0083bf90();
        }
        Unk601a40Obj *grabbed;
        if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
            matrix.m30 = grabbed->xc08;
            matrix.m31 = grabbed->yc08;
            matrix.m32 = grabbed->zc08;
        }
        if (FUN_007aa200(g->model, &((GRVCData *)CDataList)[g->model->id], g->anim, &matrix, 0, g->shadow_h != 2000000.0f ? &reflection : 0,
                         0, &g->grab_matrix, 0, 0xffff, 0, 0, Paused, FRAMETIME, joints, 0, WORLD->debris_sys)) {
            g->flags |= 1;
        }
        if (g->flags & 0x20) {
            FUN_0083bf90();
        }
        g->model->hierarchy->suppress_shadow_points = 0;
    } else if (g->shadow_h != 2000000.0f) {
        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&g->special, &reflection);
    }
    if (g->blowup != 0 && grab_position != 0) {
        matrix = g->carried_matrix;
        *(nuvec_s *)&matrix.m30 = *grab_position;
        matrix.m31 += g->carried_height_offset;
        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&((GRVBlowup *)g->blowup)->type->animated_special, &matrix);
        if (g->shadow_h != 2000000.0f && MatrixReflection(&matrix, 2, g->shadow_h, WORLD->current_level->reflect_y, &reflection)) {
            ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&((GRVBlowup *)g->blowup)->type->animated_special, &reflection);
        }
    }
}

static void Grabber_SetVictimPos(GRV *g) {
    GameObject_s *victim;
    nuvec_s position;
    nuvec_s start;
    f32 fraction;

    victim = g->victim;
    if (victim == NULL) {
        return;
    }
    position = *GRABBERGRABPOS005FE000(g);
    if ((g->flags & 0x800) != 0) {
        fraction = victim->context_timer / victim->context_duration;
        start = victim->external_force;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        g->victim->position.x = start.x + (position.x - start.x) * fraction;
        g->victim->position.y = start.y + (position.y - start.y) * fraction;
        g->victim->position.z = start.z + (position.z - start.z) * fraction;
        g->victim->position.x -= FUN_008786c0(g->victim->movement_angle) * g->victim->height * fraction;
        g->victim->position.z -= NuCosApprox(g->victim->movement_angle) * g->victim->height * fraction;
        if (g->victim->context_phase == 0 && fraction == 1.0f) {
            PlaySfxById(g->sfx[6], (nuvec_s *)&position);
            g->victim->context_phase = 1;
        }
    } else if (victim->context_animation == lb1_var_009618d0) {
        g->victim->position.x = position.x - FUN_008786c0(victim->movement_angle) * g->victim->height;
        g->victim->position.y = position.y;
        victim = g->victim;
        g->victim->position.z = position.z - NuCosApprox(victim->movement_angle) * g->victim->height;
    } else {
        *(nuvec_s *)&victim->position.x = position;
    }
    g->victim->flags1410 &= ~0x20000000;
    g->victim->saved_position = *(nuvec_s *)&g->victim->position.x;
}

#define GRV_PAD(slot, name)                                                                                                                \
    gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, name);                                                                \
    if (gizmo != NULL) {                                                                                                                   \
        grabber->slot = ((GRVGizmo *)gizmo)->obstacle;                                                                                     \
        if (grabber->slot != NULL && grabber->slot->anim_set == NULL) {                                                                    \
            grabber->slot = NULL;                                                                                                          \
        }                                                                                                                                  \
    } else {                                                                                                                               \
        grabber->slot = NULL;                                                                                                              \
    }

void Grabber_Reset(GRVWorld *world) {
    GRV *grabber;
    GIZMO_s *gizmo;

    grabber = world->grabber;
    if (grabber == NULL) {
        return;
    }
    GRV_PAD(act, "pad_drop")
    GRV_PAD(dir[0], "pad_n")
    GRV_PAD(dir[1], "pad_s")
    GRV_PAD(dir[2], "pad_e")
    GRV_PAD(dir[3], "pad_w")
    grabber->gy = grabber->iy;
    if (world->level_progress != NULL && world->level_progress->y != 2000000.0f) {
        grabber->gx = world->level_progress->x;
        grabber->gz = world->level_progress->z;
    } else {
        grabber->gx = grabber->ix;
        grabber->gz = grabber->iz;
    }
    grabber->shadow_h = grabber->floor_h = 2000000.0f;
    ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)&grabber->anim, -1);
    grabber->state = 0;
    if (grabber->victim != NULL) {
        Grabber_SetVictimPos(grabber);
        grabber->victim->character_context = 0xff;
    }
    grabber->victim = NULL;
    grabber->blowup = NULL;
    lb1_fn_Grabber_Terrain((GrabberTerrainView *)grabber, (nuvec_s *)&grabber->gx, 1);
    grabber->flags &= 0xfffffffa;
    grabber->timer = grabber->tx = grabber->ty = grabber->tz = 0.0f;
    grabber->target_yaw = 0;
    grabber->yaw = 0;

    *(GRVV3 *)&grabber->vx = *(GRVV3 *)&grabber->tx;
    if (LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b].flags & 2) {
        grabber->b692 = ((GRVLevelProg *)&LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b])->b281c;
        grabber->b693 = ((GRVLevelProg *)&LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b])->b281d;
    }
    if (world->terrain != NULL) {
        grabber->plat = (i16)FindPlatInst(NuSpecialGetInstanceix(&grabber->special));
    }
}

struct GRDMtx {
    u8 pad00[0x2c];
    f32 m11; // 0x2c
    f32 m12; // 0x30
    f32 m13; // 0x34
    u8 pad38[0x8];
};

struct GRDVictim {
    u8 pad00[0x851];
    u8 b9d9; // 0x851
    u8 b9db; // 0x852
    u8 pad853[0x1785];
    f32 vx, vy, vz; // 0x1fd8
};

struct GRDBlowupType {
    u8 pad00[0xb0];
    char *special; // 0xb0
};

struct GRDCarried {
    u8 pad00[0x14];
    u32 f14; // 0x14
};

struct GRD {
    u8 pad00[0x5b0];
    GRDCarried *carried; // 0x5b0
    u8 pad5b4[0x13d8];
    f32 gx, gy, gz; // 0x198c
    u8 pad1998[0xc4];
    GRDVictim *victim; // 0x1a5c
    u8 pad1a60[0x14];
    GRDBlowupType *blowup; // 0x1a74
    u8 pad1a78[0x4c];
    u32 flags; // 0x1ac4
};

struct GRDPart {
    u8 pad00[0x220];
    void *blowup; // 0x220
};

struct GRDAddPart {
    GRDMtx *matrix; // 0x0
    u8 pad04[0x4];
    nuvec_s *velocity; // 0x8
    u8 pad0c[0x8];
    f32 start_radius; // 0x14
    f32 end_radius;   // 0x18
    f32 gravity;      // 0x1c
    u8 pad20[0x4];
    void *special; // 0x24
    u8 pad28[0x4];
    u32 flags; // 0x2c
    u8 pad30[0x4];
    void *fn34; // 0x34
    u8 pad38[0x4];
    void *fn3c; // 0x3c
    u8 pad40[0x4];
    void *fn44; // 0x44
    u8 pad48[0x8];
    void *fn50; // 0x50
    u8 pad54[0x48];
    f32 time_step; // 0x9c
    u8 pada0[0x14];
    f32 fade_time; // 0xb4
    u8 padb8[0x1c];
    u8 bd4; // 0xd4
    u8 padd5[0x3];
};

extern struct MagicPartIndy g_unk00ed5a10;

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *params);

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

void Grabber_Drop(GRD *grabber, nuvec_s *previous) {
    nuvec_s centre;
    GRDAddPart params;
    GRDMtx matrix;
    nuvec_s velocity;
    GRDPart *part;
    nuvec_s *pos;

    grabber->flags |= 2;
    if (grabber->victim != NULL) {
        if ((grabber->flags & 0x800) && grabber->victim->b9d9 != 0) {
            lb1_fn_PlaySfx("imp_C3PO_magnet_drop", (grabber->carried != NULL && (grabber->flags & 1) && grabber->carried->f14 != 0)
                                                       ? (nuvec_s *)((char *)grabber + 0xcf0)
                                                       : (nuvec_s *)&grabber->gx);
        }
        Grabber_SetVictimPos((GRV *)grabber);
        grabber->victim->vx = (grabber->gx - previous->x) / FRAMETIME * 0.5;
        if (grabber->flags & 0x800) {
            grabber->victim->vy = -1.0f;
        }
        grabber->victim->vz = (grabber->gz - previous->z) / FRAMETIME * 0.5;
        grabber->victim->b9db = 0xff;
        grabber->victim = NULL;
    } else if (grabber->blowup != NULL) {
        params = (*(GRDAddPart *)&(*(AddPartParams *)&g_unk00ed5a10));
        matrix = *(GRDMtx *)((char *)grabber + 0x540);
        pos = (grabber->carried != NULL && (grabber->flags & 1) && grabber->carried->f14 != 0) ? (nuvec_s *)((char *)grabber + 0xcf0)
                                                                                               : (nuvec_s *)&grabber->gx;
        *(nuvec_s *)&matrix.m12 = *pos;
        matrix.m13 += *(f32 *)((char *)grabber + 0x664);
        params.matrix = &matrix;
        velocity.x = (grabber->gx - previous->x) / FRAMETIME * 0.5;
        velocity.y = -0.1f;
        velocity.z = (grabber->gz - previous->z) / FRAMETIME * 0.5;
        params.velocity = &velocity;
        NuSpecialGetRadius((nuhspecial_s *)(grabber->blowup->special + 0x30), &centre, &params.start_radius);
        params.end_radius = params.start_radius;
        params.gravity = -6.0f;
        params.special = grabber->blowup->special + 0x30;
        if (grabber->flags & 0x400) {
            params.bd4 |= 1;
        }
        if (grabber->flags & 0x40) {
            params.flags = 0x291;
            params.fade_time = 10.0f;
            params.fn50 = (void *)PartStop_Grabber;
        } else {
            params.flags = 0x311;
            if (grabber->flags & 0x100) {
                params.fade_time = 10.0f;
                params.fn50 = (void *)PartStop_Grabber;
            } else {
                params.fade_time = 3.0f;
                params.fn44 = (void *)PartKill_Grabber;
            }
        }
        if ((grabber->flags & 0x80)) {
            params.fn34 = (void *)PartMove_Grabber;
            params.fn3c = (void *)PartImpact_Grabber;
        }
        params.time_step = FRAMETIME;
        part = (GRDPart *)((FUN_00a830b0_fn)FUN_00a830b0)((AddPartParams *)&params);
        if (part != NULL) {
            part->blowup = grabber->blowup;
            if (grabber->flags & 0x40) {
                *(f32 *)((char *)part + 0xec) = 0.35f;
            }
        }
        grabber->blowup = NULL;
    }
}

struct GRVPad {
    u8 pad00[0x4];
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x1c];
    f32 input_magnitude; // 0x28
    f32 input_x;         // 0x2c
    f32 input_z;         // 0x30
};

struct GRVPickup {
    u8 pad00[0x18];
    u16 flags; // 0x18
};

struct GRVPickupType {
    u8 pad00[0x1fac];
    void (*collect)(GRVWorld *world, GRVPickup *pickup, i32 a, GameObject_s *object, i32 b);
};

struct GRVPickupSys {
    GRVPickupType *types; // 0x0
    u8 pad04[0x7];
    i8 type;           // 0xb
    i8 alternate_type; // 0xc
    u8 pad0d[0x3];
};

struct GRVAntinode {
    nuvec_s position; // 0x0
    f32 radius;       // 0xc
    f32 min_y;        // 0x10
    u8 pad14[0x3c];
    i64 object_mask; // 0x50
};

u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);

int FUN_007901c0(struct GameObject_s *, int);
typedef u16 (*FUN_007901c0_fn)(GameObject_s *object, struct GAMEPAD_s *pad);

i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_, GameObject_s **operator_object);

extern "C" i32 Cheat_PowerUpActive(i32 index);
int qrand(void);
void ConstantRumble(GameObject_s *object, float strength, float phase);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void FUN_0066fa00(nuhspecial_s *special_, numtx_s *mtx);
void NuSpecialUpdate(nuhspecial_s *special);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

int FUN_007adb60(struct CHARACTERMODEL_s *, int);
typedef f32 (*FUN_007adb60_fn)(CHARACTERMODEL_s *model, i32 animation, i32 frame);

bool FUN_007ad700(struct CHARACTERMODEL_s *, int);
typedef f32 (*FUN_007ad700_fn)(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);

struct GIZMOPICKUPSYS_s *lb1_fn_GetGizmoPickupSys(void);

struct GRVPickup *GizmoPickup_InBox(struct Pk635180Area *area, i32 player, f32 *centre, f32 *half);

extern "C" GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                               i32 animation, i32 character_id, i32 player_index, f32 *distance_squared,
                                               i32 horizontal_only, i32 (*filter)(GameObject_s *));

void *FUN_007ddc00(void *, int);
typedef char *(*FUN_007ddc00_fn)(WORLDINFO_s *world, nuvec_s *position, f32 range, i32 require);

i32 GameAnimSet_IsAnimationReset(GAMEANIMSET_s *set);

void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);

struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);
extern i16 lb1_var_00961a50;
extern i16 lb1_var_00961a54;
extern i16 lb1_var_00961a58;
extern i16 g_unk00ec7f20;
extern u32 g_unk00ec63c4;
extern u32 g_unk00ec63c8;
extern nuvec_s g_unk010598c0;

#define GRABBERSWITCHON00602830(obstacle) ((obstacle) != NULL ? (obstacle)->visible && (obstacle)->anim_set->state == 2 : 0)

void Grabber_Update(GRVWorld *world) {
    GRV *grabber;
    GameObject_s *control;
    GameObject_s *object;
    GRVPad *pad;
    GRVPickup *pickup;
    GRVAntinode *node;
    nuvec_s *position;
    nuvec_s next;
    nuvec_s scale;
    nuvec_s previous;
    nuvec_s high;
    nuvec_s low;
    numtx_s matrix;
    f32 *frame;
    f32 value;
    i32 moved;
    i32 minus;
    i32 plus;
    i32 found;
    i32 release;
    i32 activate;
    i32 held;
    i32 mask;
    i32 type;
    i32 i;
    u16 angle;

    pad = NULL;
    control = NULL;
    grabber = world->grabber;
    if (grabber == NULL) {
        return;
    }
    if (grabber->victim != NULL &&
        ((grabber->victim->flags1fc & 1) == 0 || (grabber->victim->flags1fc & 0x1000) == 0 || grabber->victim->b257 != 0)) {
        grabber->victim = NULL;
    }
    if (grabber->timer > 0.0f) {
        grabber->timer -= FRAMETIME;
    }
    next = *(nuvec_s *)&grabber->gx;
    grabber->tx = grabber->ty = grabber->tz = 0.0f;
    previous = *(nuvec_s *)&grabber->gx;
    moved = 0;
    control = (GameObject_s *)Grabber_FindControllerObj();
    if (control != NULL) {
        pad = (GRVPad *)control->p112c;
        if (grabber->bits.driven && grabber->b692 == 0) {
            control->facing_angle = SeekRot(control->facing_angle, grabber->start_ang, 1.0f);
        }
    } else {
        Techno_FindOperator(&grabber->special, (GAMEPAD_s **)&pad, &control);
        if (pad == NULL) {
            grabber->bits.held = 0;
        }
    }
    if (control != NULL && (control->p1158 != NULL || (LEGOCONTEXT_TECHNO != -1 && control->character_context == LEGOCONTEXT_TECHNO)) &&
        (control->flags1fc & 0x80) != 0) {
        if (pad->input_magnitude > 0.0f) {
            if (grabber->move == 1) {
                grabber->tx = 0.0f;
                grabber->ty = pad->input_z * grabber->speed;
                if (grabber->invert_x != 0) {
                    grabber->tz = pad->input_x * grabber->speed * -1.0f;
                } else {
                    grabber->tz = pad->input_x * grabber->speed;
                }
            } else if (grabber->move == 2) {
                if (grabber->invert_x != 0) {
                    grabber->tx = -1.0f * (grabber->speed * pad->input_x);
                } else {
                    grabber->tx = grabber->speed * pad->input_x;
                }
                grabber->tz = grabber->ty = 0.0f;
            } else {
                angle = ((FUN_007901c0_fn)FUN_007901c0)(control, (GAMEPAD_s *)pad);
                if (grabber->invert_x != 0) {
                    grabber->tx = FUN_008786c0(angle) * grabber->speed * -1.0f;
                } else {
                    grabber->tx = FUN_008786c0(angle) * grabber->speed;
                }
                grabber->tz = FUN_008786c0(angle + 0x4000) * grabber->speed;
            }
        }
    } else {
        minus = GRABBERSWITCHON00602830(grabber->dir[0]);
        plus = GRABBERSWITCHON00602830(grabber->dir[1]);
        if (minus != 0) {
            if (plus == 0) {
                grabber->tx = -grabber->speed;
            }
        } else if (plus != 0) {
            grabber->tx = grabber->speed;
        }
        plus = GRABBERSWITCHON00602830(grabber->dir[2]);
        minus = GRABBERSWITCHON00602830(grabber->dir[3]);
        if (plus != 0) {
            if (minus == 0) {
                grabber->tz = grabber->speed;
            }
        } else if (minus != 0) {
            grabber->tz = -grabber->speed;
        }
        if (NuSpecialGetVisibilityFn(&grabber->special) == 0) {
            grabber->tx = grabber->tz = 0.0f;
        }
    }
    grabber->vx = SeekValF(grabber->vx, grabber->tx, 5.0f);
    grabber->vy = SeekValF(grabber->vy, grabber->ty, 5.0f);
    grabber->vz = SeekValF(grabber->vz, grabber->tz, 5.0f);
    if (grabber->bits.rotate && (grabber->tx != 0.0f || grabber->tz != 0.0f)) {
        grabber->target_yaw = FUN_00878580(grabber->tx, grabber->tz);
    }
    next.x += grabber->vx * FRAMETIME;
    next.y += grabber->vy * FRAMETIME;
    next.z += FRAMETIME * grabber->vz;
    if (next.x != grabber->gx || next.y != grabber->gy || next.z != grabber->gz) {
        if (grabber->sfx[1] != -1 && (grabber->tx != 0.0f || grabber->ty != 0.0f || grabber->tz != 0.0f)) {
            PlaySfxById(grabber->sfx[1], (nuvec_s *)&grabber->gx);
        } else if (grabber->sfx[0] != -1) {
            PlaySfxById(grabber->sfx[0], (nuvec_s *)&grabber->gx);
        }
        if (lb1_fn_Grabber_Terrain((GrabberTerrainView *)grabber, &next, 1) != 0) {
            moved = 1;
            grabber->gx = next.x;
            grabber->gy = next.y;
            grabber->gz = next.z;
            if ((grabber->tx != 0.0f || grabber->ty != 0.0f || grabber->tz != 0.0f) && Cheat_PowerUpActive(-1) == 0) {
                value = (f32)qrand() * (1.0f / 65535.0f) * 0.3f * (NuVecMag((nuvec_s *)&grabber->vx) / grabber->speed);
                if (value > 1.0f) {
                    value = 1.0f;
                }
                ConstantRumble(NULL, value, 0.15f);
            }
        } else {
            *(nuvec_s *)&grabber->tx = g_unk010598c0;
            *(nuvec_s *)&grabber->vx = *(nuvec_s *)&grabber->tx;
        }
    }
    if (grabber->bits.driven) {
        Unk601a40Obj *grabbed = Grabber_FindControllerObj();
        if (grabbed != NULL) {
            lb1_fn_Grabber_Terrain((GrabberTerrainView *)grabber, (nuvec_s *)&grabbed->xc08, 1);
        }
    }
    if (grabber->bits.rotate) {
        grabber->yaw = SeekRot(grabber->yaw, grabber->target_yaw, 3.0f);
    }
    matrix = grabber->matrix;
    if (grabber->bits.rotate) {
        NuMtxPreRotateY(&matrix, grabber->yaw);
    }
    if (grabber->bits.driven && control != NULL) {
        grabber->yaw = control->movement_angle;
        NuMtxPreRotateY(&matrix, grabber->yaw);
    }
    if (grabber->scale != 1.0f) {
        scale.x = scale.y = scale.z = grabber->scale;
        NuMtxPreScale(&matrix, &scale);
    }
    *(nuvec_s *)&matrix.m30 = *(nuvec_s *)&grabber->gx;
    FUN_0066fa00(&grabber->special, &matrix);
    NuSpecialUpdate(&grabber->special);
    switch (grabber->state) {
        case 1:
            frame = AnimPlaying((ANIMPACKET_s *)grabber->anim, g_unk00ec7f20, 1, 0);
            if (frame == NULL) {
                break;
            }
            value = grabber->animation_timer - FRAMETIME;
            grabber->animation_timer = value;
            if (value <= 0.0f) {
                if (grabber->victim != NULL || grabber->blowup != NULL) {
                    grabber->stuck_timer = 0.0f;
                    grabber->state = 2;
                } else {
                    grabber->state = 0;
                }
                break;
            }
            if (grabber->bits.lifted) {
                break;
            }
            value = ((FUN_007adb60_fn)FUN_007adb60)((CHARACTERMODEL_s *)grabber->model, g_unk00ec7f20, 0);
            if (!(value > 0.0f) || !(*frame >= value)) {
                break;
            }
            grabber->bits.lifted = 1;
            position = GRABBERGRABPOS005FE000(grabber);
            low.x = position->x - 0.5f;
            high.x = position->x + 0.5f;
            low.y = position->y - 0.5f;
            high.y = position->y + 0.5f;
            low.z = position->z - 0.5f;
            high.z = position->z + 0.5f;
            pickup =
                GizmoPickup_InBox((struct Pk635180Area *)world, ((GRVPickupSys * (*)()) lb1_fn_GetGizmoPickupSys)()->type, &low.x, &high.x);
            if (pickup != NULL) {
                pickup->flags = (pickup->flags & 0xfff9) | 8;
                if ((pickup->flags & 0x40) != 0) {
                    type = ((GRVPickupSys * (*)()) lb1_fn_GetGizmoPickupSys)()->alternate_type;
                } else {
                    type = ((GRVPickupSys * (*)()) lb1_fn_GetGizmoPickupSys)()->type;
                }
                if (type != -1) {
                    ((GRVPickupSys * (*)()) lb1_fn_GetGizmoPickupSys)()->types[type].collect(world, pickup, -1, control, 1);
                }
                FUN_0078ed80(0.0f, 0.1f, 0, 0);
                Hint_SetComplete(lb1_var_00960dd8);
            } else {
                grabber->victim = (GameObject_s *)FindNearestGameObject(position, NULL, 0, 0.5f, 0.0f, -1, -1, -1, NULL, 0, IsGrabbable);
                if (grabber->victim != NULL) {
                    Grabber_GrabVictim(grabber->victim);
                } else {
                    grabber->blowup = (GRVBlowup *)((FUN_007ddc00_fn)FUN_007ddc00)((WORLDINFO_s *)world, position, 0.25f, 0);
                    if (grabber->blowup != NULL) {
                        grabber->carried_matrix = grabber->blowup->matrix;
                        if (!grabber->bits.bit6 && !grabber->bits.bit8) {
                            GizmoBlowupBlowup((GIZMOBLOWUP_s *)grabber->blowup, 0, -1, -1, NULL, 1);
                        } else {
                            GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)grabber->blowup, 0);
                        }
                        grabber->carried_height_offset = grabber->blowup->matrix.m31 - grabber->blowup->mid_position.y;
                        FUN_0078ed80(0.0f, 0.1f, 0, 0);
                        Hint_SetComplete(lb1_var_00960dd8);
                    } else if (moved == 0) {
                        goto lifted;
                    }
                }
            }
            PlaySfxById(grabber->sfx[3], position);
        lifted:
            PlaySfxById(grabber->sfx[5], position);
            break;
        case 3:
            frame = AnimPlaying((ANIMPACKET_s *)grabber->anim, lb1_var_00961a50, 1, 0);
            if (frame == NULL) {
                break;
            }
            value = grabber->animation_timer - FRAMETIME;
            grabber->animation_timer = value;
            if (value <= 0.0f) {
                grabber->state = 0;
                if (grabber->bits.lifted) {
                    break;
                }
            } else {
                if (grabber->bits.lifted) {
                    break;
                }
                value = ((FUN_007adb60_fn)FUN_007adb60)((CHARACTERMODEL_s *)grabber->model, lb1_var_00961a50, 0);
                if (!(value > 0.0f) || !(*frame >= value)) {
                    break;
                }
            }
            Grabber_Drop((GRD *)grabber, &previous);
            break;
        case 2:
            release = 0;
            if (grabber->b692 == 0 && grabber->bits.bit12) {
                release = 1;
            }
            if (moved == 0 && grabber->victim != NULL && (grabber->victim->flags1fc & 0x80) != 0) {
                grabber->stuck_timer += FRAMETIME;
                if (grabber->stuck_timer >= 3.0f) {
                    release = 1;
                }
            } else {
                grabber->stuck_timer = 0.0f;
            }
            if (release == 0) {
                if (control != NULL) {
                    if (grabber->victim == NULL && grabber->blowup == NULL) {
                        grabber->state = 0;
                        break;
                    }
                    if ((pad->buttons_pressed & (g_unk00ec63c4 | g_unk00ec63c8)) == 0) {
                        break;
                    }
                } else {
                    if (grabber->bits.latched && grabber->act != NULL && grabber->act->visible &&
                        GameAnimSet_IsAnimationReset((GAMEANIMSET_s *)grabber->act->anim_set) != 0) {
                        grabber->bits.latched = 0;
                    }
                    if (grabber->victim == NULL && grabber->blowup == NULL) {
                        grabber->state = 0;
                        break;
                    }
                    if (grabber->bits.latched || grabber->act == NULL || !grabber->act->visible || grabber->act->anim_set->playing) {
                        break;
                    }
                }
            }
            if (grabber->model != NULL && grabber->model->anims[lb1_var_00961a50] != NULL) {
                grabber->state = 3;
                grabber->animation_timer = ((FUN_007ad700_fn)FUN_007ad700)(grabber->model->id, lb1_var_00961a50, 0.0f, 0.0f, 1);
                grabber->bits.lifted = 0;
                if (control == NULL) {
                    grabber->bits.latched = 1;
                }
                FUN_0078ed80(0.0f, 0.0f, 2, 0);
            } else {
                Grabber_Drop((GRD *)grabber, &previous);
                if (control == NULL) {
                    grabber->bits.latched = 1;
                }
            }
            PlaySfxById(grabber->sfx[4], GRABBERGRABPOS005FE000(grabber));
            break;
        case 0:
            activate = 0;
            held = 0;
            if (pad != NULL) {
                if ((pad->buttons_pressed & (g_unk00ec63c4 | g_unk00ec63c8)) != 0) {
                    grabber->bits.held = 1;
                    activate = 1;
                }
                if ((pad->buttons_held & (g_unk00ec63c4 | g_unk00ec63c8)) != 0) {
                    held = 1;
                }
            } else {
                if (grabber->bits.latched && grabber->act != NULL && grabber->act->visible &&
                    GameAnimSet_IsAnimationReset((GAMEANIMSET_s *)grabber->act->anim_set) != 0) {
                    grabber->bits.latched = 0;
                }
                if (!grabber->bits.latched && grabber->act != NULL && grabber->act->visible && !grabber->act->anim_set->playing) {
                    activate = 1;
                }
            }
            if (activate != 0) {
                if (grabber->model != NULL && grabber->model->anims[g_unk00ec7f20] != NULL) {
                    grabber->state = 1;
                    grabber->animation_timer = ((FUN_007ad700_fn)FUN_007ad700)(grabber->model->id, g_unk00ec7f20, 0.0f, 0.0f, 1);
                    grabber->bits.lifted = 0;
                    if (control == NULL) {
                        grabber->bits.latched = 1;
                    }
                    FUN_0078ed80(0.0f, 0.0f, 2, 0);
                } else if (grabber->bits.magnet) {
                    grabber->victim = (GameObject_s *)FindNearestGameObject(GRABBERGRABPOS005FE000(grabber), NULL, 0x10, 0.5f, 0.0f, -1, -1,
                                                                            -1, NULL, 1, IsGrabbable);
                    if (grabber->victim != NULL) {
                        Grabber_GrabVictim(grabber->victim);
                        grabber->stuck_timer = 0.0f;
                        grabber->state = 2;
                        if (control == NULL) {
                            grabber->bits.latched = 1;
                        }
                    }
                }
                PlaySfxById(grabber->sfx[2], GRABBERGRABPOS005FE000(grabber));
                if (grabber->grab_effect != -1) {
                    AddVariableShotDebrisEffectTimed1(world->debris->effects[grabber->grab_effect].id, GRABBERGRABPOS005FE000(grabber),
                                                      lb1_var_00962db4, FRAMETIME, 0, 0, NULL);
                }
            } else if (grabber->bits.held && held != 0 && grabber->grab_effect != -1 &&
                       (grabber->model == NULL || grabber->model->anims[g_unk00ec7f20] == NULL)) {
                AddVariableShotDebrisEffectTimed1(world->debris->effects[grabber->grab_effect].id, GRABBERGRABPOS005FE000(grabber),
                                                  g_unk00ecb648, FRAMETIME, 0, 0, NULL);
                if (grabber->grab_sound_effect != NULL) {
                    lb1_fn_PlaySfx(grabber->grab_sound_effect, (nuvec_s *)&grabber->gx);
                }
            }
            break;
    }
    if (grabber->model != NULL) {
        grabber->previous_animation = grabber->animation_index;
        switch (grabber->state) {
            case 1:
                grabber->requested_animation = g_unk00ec7f20;
                break;
            case 2:
                grabber->requested_animation = lb1_var_00961a58;
                break;
            case 3:
                grabber->requested_animation = lb1_var_00961a50;
                break;
            default:
                grabber->requested_animation = lb1_var_00961a54;
                break;
        }
        UpdateAnimPacket((struct CHARACTER_MODEL_LAYERS *)grabber->model, (ANIMPACKET_s *)grabber->anim, FRAMETIME * 30.0f, grabber->speed,
                         FRAMETIME, 0.0f);
    }
    if (grabber->victim != NULL) {
        grabber->victim->context_timer += FRAMETIME;
        Grabber_SetVictimPos(grabber);
        grabber->victim->velocity.z = 0.0f;
        grabber->victim->velocity.x = 0.0f;
        grabber->victim->velocity.y = -0.1f;
        grabber->victim->ground_flags = 0;
    }
    mask = 0;
    found = 0;
    object = (GameObject_s *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0) {
            continue;
        }
        if ((object->p54->p24->flags13c & 0x8000) == 0) {
            mask |= (i32)((i64)1 << object->b259);
        } else {
            found = 1;
        }
    }
    if (found != 0) {
        node = (GRVAntinode *)AIAntinodeCreateSingleFrame((nuvec_s *)&grabber->gx, 0.25f);
        if (node != NULL) {
            node->min_y = node->position.y - 4.0f;
            node->object_mask = mask;
        }
    }
}
