// from lb1 gameapi/unk_005a63c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct FRAME_PAD;
struct Unk_GameObject50;
struct nupad_s;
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

struct GAMEPAD_s;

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

    u8 pad50[0x42];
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

    u8 pad2b8[0x578];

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

    u8 pad834[0xe];
    u16 start_angle; // 0x842
    u8 pad844[0x4];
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

    u8 pad860[0xed0];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x308];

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

    u8 pad1a44[0x2b0];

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

    u8 pad1d28[0x128];
    f32 f1544; // 0x1e50
    u8 pad1e54[0x138];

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
    u8 pad1fd0[0x15c];
    f32 radius; // 0x212c
};

struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct GIZMO_s;
struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad00[0x51ec];
    struct TECHNO_s *technos; // 0x51ec
    u8 pad51f0[0x1d8];
};

extern GAMECAMERA_s *GameCam;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

i32 NuStrICmp(const char *a, const char *b);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_007b5fe0(i32 angle) {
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

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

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

    u8 pad31[0x17];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
typedef struct numtx_s NUMTX;
extern i32 LEGOCONTEXT_TECHNO;

typedef struct GAMECAMERA_s {
    u8 pad00[0x38];
    NUMTX mtx; // 0x38
    u8 pad78[0xa4];
    NUVEC position; // 0x11c
    NUVEC target;   // 0x128
    u8 pad134[0x10c];
} GAMECAMERA;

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

typedef struct GIZMO_s {
    void *object; // 0x0
    u8 pad04[0x2];
    u8 type_id; // 0x6
    u8 pad07;
} GIZMO;

typedef struct GIZMOTYPE_s {
    char name[0x20]; // 0x0
    u8 pad20[0x80];
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
    i32 count; // 0x0
    u8 pad04[0x4];
    GIZMOTYPE *types; // 0x8
} GIZMOTYPES;

typedef struct TECHNO_s {
    u8 pad00[0x40];
    char name[0x10];         // 0x40
    nuvec_s position;        // 0x50
    nuvec_s ground_position; // 0x5c
    f32 f68;                 // 0x68
    u8 pad6c[0x8];
    f32 f74;                 // 0x74
    struct TECHNOTYPE *type; // 0x78
    i16 s7c;                 // 0x7c
    u16 s7e;                 // 0x7e
    u16 s80;                 // 0x80
    u8 b82;                  // 0x82
    u8 pad83;
    i32 i84; // 0x84
    u16 s88; // 0x88
    u8 pad8a;
    u8 active : 1;     // 0x8b
    u8 visible : 1;    // 0x8b
    u8 b2 : 1;         // 0x8b
    u8 complete : 1;   // 0x8b
    u8 done : 1;       // 0x8b
    u8 b5 : 1;         // 0x8b
    char name8c[0x10]; // 0x8c
    char name9c[0x1c]; // 0x9c
    u8 padb8[0x4];
    f32 fbc; // 0xbc
    f32 fc0; // 0xc0
    u8 padc4[0x8];
} TECHNO;

struct TECHNOTYPE;
static f32 NuFabs(f32 f);
static f32 FUN_007b5fe0(i32 angle);
struct WORLDINFO_s;
extern f32 FRAMETIME;
struct GameObject_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);
extern f32 lb1_var_00a97dbc[];
extern u32 g_unk00ec63c8;
extern i32 obstacle_gizmotype_id;
void Hint_SetComplete(i32 id);
void FUN_007b51a0(char *t, char *o);

typedef struct TECHNOTYPE {
    char *name; // 0x0
    u8 pad04[0x18];

    struct {
        i16 id;
        i16 s02;
        i32 pad[4];
    } slots[6]; // 0x1c

    u8 pad94[0xc];
} TECHNOTYPE;

struct TechnoViewWorld {
    u8 pad00[0x1148];
};

struct Unk5a7140Ent {
    u8 pad00[0x50];
    f32 p50[3]; // 0x50
    u8 pad5c[0xc];
    f32 f68; // 0x68
    u8 pad6c[0x1f];
    u8 flags8b; // 0x8b
    u8 pad8c[0x40];
};

struct Unk5a7140World {
    u8 pad00[0x51f0];
    i32 count; // 0x51f0
};

struct TechnoType_005a7e40 {
    u8 pad00[0x12];
    u16 flags12; // 0x12
    u8 pad14[0x6];
    i16 angle1a; // 0x1a
    u8 pad1c[0x3c];
    i16 s58; // 0x58
};

struct TechnoView_005a7bd0 {
    u8 pad00[0x68];
    f32 f68; // 0x68
    u8 pad6c[0x8];
    f32 f74;                   // 0x74
    TechnoType_005a7e40 *type; // 0x78
    u8 pad7c[0x8];
    u8 flags84; // 0x84
    u8 pad85[0x3];
    u16 angle88; // 0x88
    u8 pad8a;
    u8 flags8b; // 0x8b
    u8 pad8c[0x79];
    u8 target_mode; // 0x105
    u8 pad106[0x56];
    void *controlled_object; // 0x15c
    f32 fbc;                 // 0x160
    f32 fc0;                 // 0x164
    u8 pad168[0x8];
};

i32 Techno_GetOutput(GIZMO *gizmo, i32 output, i32 b);

i32 StartBigJump(GameObject_s *obj, nuvec_s *dest, i32 mode, f32 height_scale, f32 b, i32 c, i32 d);

struct Unk5a78f0Inner {
    u8 pad00[0x12];
    u8 flags; // 0x12
};

struct Unk5a78f0Target {
    u8 pad00[0x5c];
    char pos[12]; // 0x5c
    u8 pad68[0x10];
    Unk5a78f0Inner *inner; // 0x78
};

struct Unk5a78f0Obj {
    u8 pad00[0x5a];
    u16 f5a; // 0x5a
    u8 pad5c[0x960];
    Unk5a78f0Target *target; // 0x9bc
    u8 pad9c0[0x1b];
    i8 b9db; // 0x9db
    u8 pad9dc[0x11];
    u8 b9ed; // 0x9ed
    u8 pad9ee[0x2];
};

struct Unk5a7b30Obj {
    u8 pad00[0x83];
    u8 kind; // 0x83
    u8 pad84[0x34];
    void *target; // 0xb8
};

struct Unk5a7970Vt {
    u8 pad00[0x34];
    char *f34; // 0x34
};

struct Unk5a7970Gz {
    Unk5a7970Vt *vt; // 0x0
    u8 pad04[0x2];
    u8 type; // 0x6
    u8 pad07;
};

struct Unk5a7970Anim {
    u8 pad00[0x12];
    u8 flags12; // 0x12
    u8 pad13[0x8b];
    i16 sfx; // 0x9e
};

struct Unk5a7970Ent {
    u8 pad00[0x50];
    nuvec_s pos; // 0x50
    u8 pad5c[0x18];
    f32 f74;             // 0x74
    Unk5a7970Anim *anim; // 0x78
    u8 pad7c[0x7];
    u8 f83; // 0x83
    u8 f84; // 0x84
    u8 pad85[0x6];
    u8 f8b; // 0x8b
    u8 pad8c[0xd0];
    Unk5a7970Gz *gz; // 0x15c
};

struct Unk5a7970Obj {
    u8 pad00[0x830];
    Unk5a7970Ent *ent; // 0x830
    u8 pad834[0x14];
    i16 f9d0; // 0x848
    u8 pad84a[0x8];
    i8 f9db; // 0x852
    u8 pad853[0xedd];
    void **pad; // 0x1730
    u8 pad1734[0x858];
    char packet[0x9bc - 8]; // 0x1f8c
};

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32);

extern u32 lb1_var_0095f734;
extern i32 lb1_var_00960550;
extern i32 lb1_var_00960dfc;
extern i16 lb1_var_00961acc;
extern i32 lb1_var_00966624;
f32 FUN_007aef20(i32 id, i32 anim, f32 a, f32 b, i32 c);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void *lb1_fn_FUN_005a7dd0(char *obj);

struct EXPLOSION *Detonate(struct nuvec_s *, int, float);
typedef i32 (*Detonate_fn)(GameObject_s *obj, i32 a, i32 b);

nuvec_s *FUN_0049a8e0(char *ctx, char *obj);
struct EXPLOSION *lb1_fn_Detonate(nuvec_s *position, i32 flags, f32 radius);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

struct ItemLinkIndy *FUN_007a3500(struct GameObject_s *, unsigned __int64, unsigned __int64, int, int);
typedef u8 *(*FUN_007a3500_fn)(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

void FUN_008b1680(char *obj, i32 item, i32 flag);
struct Unk0062c4c0Target *FUN_008b0e60(struct Unk0062c4c0Obj *o);
i32 FUN_00852af0(GameObject_s *obj);

int FUN_008b0470(struct GameObject_s *, int);
typedef bool (*FUN_008b0470_fn)(struct Unk0062bf50 *p, i32 item);

struct TechnoHoldPlayer;

struct TechnoHoldType {
    u8 pad00[0x10];
    i16 action; // 0x10
    u8 flags;   // 0x12
    u8 pad13;
};

extern GameObject_s *player;

struct TechnoHoldTarget {
    u8 pad00[0x50];
    nuvec_s pos;       // 0x50
    nuvec_s stand_pos; // 0x5c
    u8 pad68[0x4];
    f32 camera_time;          // 0x6c
    TechnoHoldPlayer *player; // 0x70
    u8 pad74[0x4];
    TechnoHoldType *type; // 0x78
    u16 angle;            // 0x7c
    u8 pad7e[0x4];
    u8 kind; // 0x82
    u8 pad83;
    u8 flags84; // 0x84
    u8 pad85[0x8a];
    u8 in_use : 1;      // 0x10f
    u8 unk1 : 1;        // 0x10f
    u8 near_player : 1; // 0x10f
    u8 unk3 : 1;        // 0x10f
    u8 built : 1;       // 0x10f
    u8 pad110[0x4c];
    TechnoHoldPlayer *partner; // 0x15c
    u8 pad160[0x8];
    f32 range; // 0x168
};

struct TechnoHoldAnims {
    u8 pad00[0xc];
    i32 *anims; // 0xc
};

struct TechnoHoldPad {
    u8 pad00[0x8];
    u32 pressed; // 0x8
};

struct TechnoHoldPlayer {
    u8 pad00[0x8];
    u8 anim_packet[0x50 - 8]; // 0x8
    TechnoHoldAnims *model;   // 0x50
    u8 pad54[0x6];
    u16 angle;    // 0x5a
    nuvec_s feet; // 0x5c
    u8 pad68[0x18];
    nuvec_s pos; // 0x80
    u8 pad8c[0x110];
    nuvec_s reach_pos; // 0x19c
    u8 pad1a8[0xc];
    nuvec_s kill_pos; // 0x1b4
    u8 pad1c0[0x3c];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x4f];
    i8 player; // 0x24c
    u8 b24d;   // 0x24d
    u8 pad24e[0x9];
    u8 dead; // 0x257
    u8 pad258[0x38];
    char name[0x94c - 0x290]; // 0x290
    nuvec_s start_pos;        // 0x94c
    u8 pad958[0x34];
    f32 timer; // 0x98c
    u8 pad990[0x8];
    f32 duration; // 0x998
    u8 pad99c[0x1c];
    TechnoHoldTarget *build;  // 0x9b8
    TechnoHoldTarget *techno; // 0x9bc
    u8 pad9c0[0xa];
    u16 start_angle; // 0x9ca
    u8 pad9cc[0x4];
    i16 action; // 0x9d0
    u8 pad9d2[0x7];
    u8 step; // 0x9d9
    u8 pad9da;
    i8 context; // 0x9db
    u8 pad9dc[0x8];
    u32 flags9e4; // 0x9e4
    u8 pad9e8[0x17c];
    void *fb64; // 0xb64
    u8 padb68[0x1a];
    u8 b82; // 0xb82
    u8 padb83[0x5a9];
    TechnoHoldPad *pad; // 0x112c
    u8 pad1130[0x2dc];
    u32 flags140c; // 0x140c
    u8 pad1410[0x4];
    u32 flags1414; // 0x1414
    u8 pad1418[0x8e8];
    u32 bits1418 : 21;   // 0x1d00
    u32 near_techno : 1; // 0x1d00
    u32 bits1418b : 10;  // 0x1d00
    u8 pad1d04[0x4];
    u8 b1420; // 0x1d08
    u8 pad1d09[0x123];
    f32 f1544; // 0x1e2c
    u8 pad1e30[0x68];
    i16 character; // 0x1e98
    u8 pad1e9a[0x8e];
    i16 hold_action; // 0x1f28
    u8 pad1f2a[0x202];
    f32 radius; // 0x212c
};

struct TechnoHoldEffect {
    u8 pad00[0x1f84];
    i32 id; // 0x1f84
};

struct TechnoHoldEffects {
    u8 pad00[0x8];
    TechnoHoldEffect *list; // 0x8
};

struct TechnoHoldWorld {
    u8 pad00[0x138];
    TechnoHoldEffects *effects; // 0x138
};

i32 GizTechno_CanUseTechno(GameObject_s *obj, TECHNO_s *techno_);

Unk5a7140Ent *FindNearestTechno(Unk5a7140World *world, f32 *pos, TechnoViewWorld *tw, f32 *out);

static void FUN_007b6870(Unk5a78f0Obj *obj) {
    if (obj && obj->b9db == LEGOCONTEXT_TECHNO) {
        Unk5a78f0Target *t = obj->target;
        if (t->inner->flags & 0x80) {
            StartBigJump((GameObject_s *)obj, (nuvec_s *)t->pos, 0, 0.5f, 1.0f, 0, 0);
            return;
        }
        obj->b9ed |= 1;
        obj->b9db = -1;
        if (t->inner->flags & 1) {
            obj->f5a += 0x8000;
        }
        char *none = 0;
        FUN_007b51a0((char *)t, none);
    }
}

struct ANIMPACKET_s;
void FUN_00784600(i32 sfx_id, nuvec_s *position);

i32 FUN_007b7e10(Unk5a7970Obj *obj, i32 anim, f32 *out) {
    if (LEGOCONTEXT_TECHNO != -1 && obj->f9db == LEGOCONTEXT_TECHNO && obj->ent != 0 && anim != -1 && obj->f9d0 == anim &&
        AnimPlaying((ANIMPACKET_s *)obj->packet, anim, 0, 0) != 0) {
        i32 kind = -1;
        Unk5a7970Gz *gz = obj->ent->gz;
        if (gz != 0 && obj->ent->f83 == 3 && gz->type == obstacle_gizmotype_id) {
            kind = *(i32 *)(gz->vt->f34 + 0x18);
        }
        f32 val = obj->ent->f74;
        *out = val;
        if (!(obj->ent->f8b & 0x20)) {
            if (val < 0.0f ? (kind == 0 || (obj->ent->f84 & 1)) : (val > 0.0f && kind == 2)) {
                FUN_00784600(obj->ent->anim->sfx, &obj->ent->pos);
                if (ParticlesPerSecond(NuFabs(*out) * 2.5, FRAMETIME) > 0) {
                    ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(*obj->pad), 1, 0);
                } else {
                    *out = 0.0f;
                }
            }
        }
        if (obj->ent->anim->flags12 & 4) {
            *out = -*out;
        }
        if (*out < -1.0f) {
            *out = -1.0f;
        } else if (*out > 1.0f) {
            *out = 1.0f;
        }
        return 1;
    }
    return 0;
}

void FUN_007afbd0(void *, int);
typedef i32 (*FUN_007afbd0_fn)(Unk5a7b30Obj *obj);

unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
extern GIZMOTYPES_s *gizmotypes;
char *FUN_007b5df0(char *obj);

i32 Techno_GetOutput(GIZMO_s *gizmo, i32 output, i32 unused) {
    if (gizmo && gizmo->object) {
        TechnoView_005a7bd0 *techno = (TechnoView_005a7bd0 *)gizmo->object;
        if (!(techno->flags8b & 2) || !(techno->flags8b & 1) || !techno->controlled_object) {
            return 0;
        }
        switch (output) {
            case 0:
                switch (techno->target_mode) {
                    case 0:
                    case 2:
                        return 0;
                    case 1:
                        if (techno->flags8b & 8) {
                            return 1;
                        }
                        return 0;
                    case 3:
                        if (NuStrICmp(gizmotypes->types[((GIZMO *)techno->controlled_object)->type_id].name, "GIZOBSTACLE") == 0) {
                            return *(i32 *)(*(char **)((char *)((GIZMO *)techno->controlled_object)->object + 0x34) + 0x18) == 2;
                        }
                        break;
                }
                break;
            case 1: {
                GameObject_s *o = (GameObject_s *)FUN_007b5df0((char *)techno);
                if (o) {
                    if (!(o->b1fc & 0x80)) {
                        if (o->use_action == 2) {
                            return 1;
                        }
                    } else {
                        if (((u32 *)o->p112c)[1] & g_unk00ec63c8) {
                            return 1;
                        }
                        if (o->techno->f74 > 0.0f) {
                            return 1;
                        }
                    }
                }
                break;
            }
            case 2:
                if (techno->flags8b & 0x10) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

void FUN_007b7400(TechnoHoldWorld *world, TechnoHoldPlayer *player) {
    TechnoHoldTarget *techno;
    nuvec_s delta;
    f32 dist;
    f32 radius;
    f32 near_radius;
    if (LEGOCONTEXT_TECHNO == -1) {
        return;
    }
    u32 was_near = player->near_techno;
    player->near_techno = 0;
    if (player->context == LEGOCONTEXT_TECHNO) {
        if (!(player->flags1fc & 0x80)) {
            FUN_007b6870((Unk5a78f0Obj *)player);
            return;
        }
        if (player->techno != NULL) {
            player->timer += FRAMETIME;
            dist = NuVecDistSqr((nuvec_s *)(char *)&player->reach_pos, (nuvec_s *)(char *)&player->techno->stand_pos, 0);
            radius = (f32)(player->radius + 0.25);
            if ((player->techno != NULL && (player->techno->type->flags & 0x80)) || !(dist > radius * radius)) {
                if (player->techno->type->flags & 0x80) {
                    nuvec_s v;
                    v.x = 0.0f;
                    v.y = -0.15f;
                    v.z = 0.0f;
                    NuVecRotateY(&v, &v, player->techno->angle);
                    NuVecAdd(&v, &v, &player->techno->pos);
                    player->angle = player->techno->angle;
                    switch (player->step) {
                        case 0:
                            if (player->timer < player->duration) {
                                f32 ratio = player->timer / player->duration;
                                player->feet.x = (v.x - player->start_pos.x) * ratio + player->start_pos.x;
                                player->feet.z = (v.z - player->start_pos.z) * ratio + player->start_pos.z;
                                player->feet.y = (f32)(FUN_007b5fe0((i32)(ratio * 32768.0)) * 0.5 +
                                                       (f32)((v.y - player->start_pos.y) * ratio + player->start_pos.y));
                                break;
                            }
                            player->feet = v;
                            player->action = player->techno->type->action;
                            if (!(player->timer > player->duration + 0.5)) {
                                break;
                            }
                            player->step = 1;
                        case 1:
                            player->feet = v;
                            break;
                    }
                }
                if (player->techno->partner != NULL && player->techno->partner->dead == 0) {
                    if (NuVecDist(&player->techno->pos, (nuvec_s *)lb1_fn_FUN_005a7dd0((char *)player->techno), &delta) >
                        player->techno->range) {
                        techno = player->techno;
                        nuvec_s *pos = FUN_0049a8e0(*(char **)((char *)WorldInfo_CurrentlyActive() + 0x2bf8), techno->partner->name);
                        techno->partner->flags140c |= 0x1000000;
                        AddVariableShotDebrisEffect(world->effects->list[lb1_var_00966624].id, (nuvec_s *)&techno->partner->pos.x, 1, 0, 0);
                        lb1_fn_Detonate((nuvec_s *)&techno->partner->pos.x, 7, 1.0f);
                        ((Detonate_fn)Detonate)((GameObject_s *)techno->partner, 4, 0);
                        techno->partner->kill_pos = *pos;
                        techno->partner->f1544 = 1.0f;
                        techno->partner->flags1414 |= 0x4000000;
                        return;
                    }
                }
                player->techno->player = player;
                player->techno->near_player = 1;
                if (player->model->anims[player->action] != 0 &&
                    AnimPlaying((ANIMPACKET_s *)player->anim_packet, player->action, 1, 0) == 0) {
                    return;
                }
                GameAudio_PlaySfx(0xb3, &player->pos, 0, 0);
                if (!(player->pad->pressed & lb1_var_0095f734)) {
                    techno = player->techno;
                    if (GizTechno_CanUseTechno((GameObject_s *)player, (TECHNO_s *)techno) && techno->in_use) {
                        FUN_007b51a0((char *)techno, (char *)((i32)player));
                        return;
                    }
                }
                if (player->techno->camera_time > 0.0f) {
                    GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
                }
                FUN_007b6870((Unk5a78f0Obj *)player);
                return;
            }
        }
        player->context = -1;
        return;
    }
    radius = (f32)(player->radius + 0.25);
    near_radius = (f32)(radius * 2.5);
    if (((i32(*)(void *, i32))((FUN_008b0470_fn)FUN_008b0470))(player, 0x20)) {
        techno = (TechnoHoldTarget *)FindNearestTechno((Unk5a7140World *)world, &player->reach_pos.x, (TechnoViewWorld *)player, &dist);
        if (techno != NULL && dist < near_radius * near_radius) {
            techno->near_player = 1;
            player->near_techno = 1;
            if (!techno->built && techno->near_player && (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)player) & 0x400) &&
                !was_near) {
                ((FUN_007a3500_fn)FUN_007a3500)((u8 *)player, 0x400, 0, 1, 0);
            }
            if (dist < radius * radius) {
                if (techno->built) {
                    if (((FUN_007afbd0_fn)FUN_007afbd0)((Unk5a7b30Obj *)techno)) {
                        FUN_008b1680((char *)player, (i32)techno, 0x20);
                    }
                } else if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)player) & 0x400) {
                    FUN_008b1680((char *)player, (i32)techno, 0x20);
                }
            }
        }
    }
    if (player->fb64 != NULL && player->b82 == 0x20) {
        techno = (TechnoHoldTarget *)FUN_008b0e60((struct Unk0062c4c0Obj *)player);
        if (techno != NULL && player->b24d != 0 && FUN_00852af0((GameObject_s *)player)) {
            dist = NuVecDistSqr((nuvec_s *)(char *)&player->reach_pos, (nuvec_s *)(char *)&techno->stand_pos, 0);
            if (techno->built && dist < radius * radius && ((player->pad->pressed & g_unk00ec63c8) || player->b1420 == 2)) {
                if (((FUN_007afbd0_fn)FUN_007afbd0)((Unk5a7b30Obj *)techno)) {
                    player->context = (i8)LEGOCONTEXT_TECHNO;
                    player->techno = techno;
                    player->action = techno->type->action;
                    if (techno->type->flags & 0x80) {
                        player->action = player->hold_action;
                        player->step = 0;
                        player->duration = FUN_007aef20(player->character, player->action, 0.0f, 0.0f, 1);
                        player->start_pos = player->feet;
                        player->start_angle = player->techno->angle;
                    } else {
                        player->step = 1;
                    }
                    player->timer = 0.0f;
                    player->techno->player = player;
                    player->angle = player->techno->angle;
                    if (player->techno->camera_time > 0.0f) {
                        GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
                    }
                    if (player->player == 0 || player->player == 1) {
                        lb1_var_00a97dbc[player->player] = 0.0f;
                    }
                    player->timer = 0.0f;
                    player->flags9e4 &= ~0x200000;
                    if (player->techno->kind == 2) {
                        if (player->flags1fc & 0x80) {
                            Hint_SetComplete(lb1_var_00960dfc);
                        }
                        if (!(techno->type->flags & 0x40) && (player->techno->flags84 & 4)) {
                            player->flags9e4 |= 0x200000;
                        }
                    }
                } else {
                    GameAudio_PlaySfx(0x45, &techno->pos, 0, 0);
                }
            } else if ((player->pad->pressed & g_unk00ec63c8) && !techno->built && techno->near_player &&
                       (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)player) & 0x400)) {
                u8 *item = ((FUN_007a3500_fn)FUN_007a3500)((u8 *)player, 0x400, 0, 1, 1);
                if (item != NULL) {
                    player->context = (i8)lb1_var_00960550;
                    player->step = 7;
                    player->techno = (TechnoHoldTarget *)item;
                    player->build = techno;
                    player->action = lb1_var_00961acc;
                    player->start_pos = techno->stand_pos;
                    player->angle = techno->angle;
                    f32 duration = FUN_007aef20(player->character, player->action, 0.0f, 0.0f, 1);
                    player->timer = duration;
                    if (duration <= 0.0f) {
                        player->timer = 0.5f;
                    }
                }
            }
        }
    }
}
