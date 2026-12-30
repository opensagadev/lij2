// from lb1 gameapi/losehat_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct AddPartParams;
struct HatPartDraw;
struct KpObj;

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

struct Unk_GameObject54_24 {
    u8 pad00[0xb8];
    f32 gravity; // 0xb8
    u8 padbc[0x80];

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

    u8 pad150[0xe8];
};

struct Unk_GameObject54 {
    u8 pad00[0x4];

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

    u8 pad08[0x1c];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x18];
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
    char b24c;       // 0x6c
    i8 ground_flags; // 0x6d
    char b257;       // 0x6e
    u8 pad6f[0x21];
    u16 movement_facing_angle; // 0x90
    nuvec_s position;          // 0x92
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

    u8 pad2b8[0x54c];
    f32 context_timer; // 0x804
    u8 pad808[0x28];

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

    u8 pad834[0x14];
    i16 context_animation; // 0x848
    u8 pad84a[0x6];
    u8 b9d8; // 0x850
    u8 pad851;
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

    u8 pad1d04[0x180];
    void *hat; // 0x1e84
    u8 pad1e88[0x40];
    i16 character_id; // 0x1ec8
    u8 pad1eca[0x106];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x4];
    nuvec_s velocity; // 0x1fd8
    u8 pad1fe4[0x8];
    nuvec_s collision_position; // 0x1fec
    u8 pad1ff8[0x1c];
    f32 scale; // 0x2014
    u8 pad2018[0x110];
    f32 radius; // 0x2128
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
    u8 padfc[0x54];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xf4];
};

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

float NuFmod(float a, float b);

static f32 FUN_0091e780(i32 angle) {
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

void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 angle);
float NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
typedef struct numtx_s NUMTX;

struct nuspecial_s {
    u8 pad00[0x30];
    struct nuvec_s pos; // 0x30
    u8 pad3c[0xc];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    char *text;        // 0x0
    nuvec_s *position; // 0x4
    u8 pad08[0x4];
    f32 scale; // 0xc
    u8 pad10[0x4];
    u8 red;    // 0x14
    u8 green;  // 0x15
    u8 blue;   // 0x16
    u8 alpha;  // 0x17
    u32 flags; // 0x18
    u8 pad1c[0xc];
    nuhspecial_s *special; // 0x28
    u8 pad2c[0x23];
    u8 b4f; // 0x4f
} ADDGAMEMSG;

struct GAMEPAD_s {
    u8 pad00[0x8];
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x4e];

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
static f32 FUN_0091e780(i32 angle);
void FUN_0091ec50(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b);

struct HatObjView {
    u8 pad00[0x1e88];
    u32 f1574; // 0x1e88
};

extern i32 g_unk009605a0;
extern f32 FRAMETIME;

struct HatAddPart {
    void *matrix; // 0x0
    u8 pad04[0x4];
    nuvec_s *velocity; // 0x8
    u8 pad0c[0x8];
    f32 f14;     // 0x14
    f32 f18;     // 0x18
    f32 gravity; // 0x1c
    u8 pad20[0x8];
    char *special; // 0x28
    u8 pad2c[0x4];
    u32 flags; // 0x30
    u8 pad34[0xc];
    void (*f3c)(void *); // 0x40
    void (*f40)(void *); // 0x44
    u8 pad48[0x4];
    void (*f48)(void *); // 0x4c
    u8 pad50[0x4];
    void (*f50)(void *); // 0x54
    u8 pad58[0x4];
    void (*f58)(void *); // 0x5c
    u8 pad60[0x40];
    f32 time_step;  // 0xa0
    u32 owner_byte; // 0xa4
    u8 pada8[0x30];
    u8 fd4; // 0xd8
    u8 padd9[0x3];
};

struct AddPartParams;
extern struct MagicPartIndy g_unk00ed5a10;
struct PART_s;

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *p);

void NuVecRotateZ(nuvec_s *out, nuvec_s *v, i32 a);
void FUN_0091e8b0(void *);
void PartStop_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
void FUN_008fa8f0(PART_s *part);

struct HatPartHit {
    u8 pad00[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0xa8];
    f32 radius; // 0xe4
    u8 pade8[0x74];
    u32 flags; // 0x15c
};

extern struct AimMessageIndy g_unk00ecf930;
extern GameObject_s *g_unk01056a98[8];
extern struct WORLDINFO_s *WORLD;
extern nuvec_s v001;
extern u32 g_unk00ec63c8;
extern i16 lb1_var_00961a60;
extern i16 ClimbDefault;
extern char *g_unk01056bd8;
extern struct GameObject_s *Player[];
struct Unk62c8e0Rgb;
extern Unk62c8e0Rgb lb1_var_00960694[];
struct KpObj;
i32 FUN_00852af0(GameObject_s *obj);

extern f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

void LoseHat(GameObject_s *object);

void FUN_008fb2c0(KpObj *obj, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp,
                  u8 arg28);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG *message);

void FUN_0091e8b0(void *vp) {
    HatPartHit *p = (HatPartHit *)vp;
    GameObject_s *other = 0;
    i32 found = 0;
    if (p->pos.y < *(i32 *)((char *)(*(struct TERRAIN_SET **)&WORLD) + 0x1bac) - 5.0) {
        p->flags &= ~1;
    }
    if ((p->flags & 2) && g_unk009605a0 != -1) {
        for (i32 i = 0; i < 8; i++) {
            GameObject_s *obj = g_unk01056a98[i];
            if (obj != 0 && (obj->flags1fc & 1) && (obj->flags1fc & 0x2000) && obj->b257 == 0 && (obj->flags1fc & 0x80) &&
                obj->ground_flags != 0 && FUN_00852af0((GameObject_s *)obj)) {
                nuvec_s delta;
                f32 dist = NuVecXZDistSqr(&p->pos, &obj->collision_position, &delta);
                f32 range = obj->radius + p->radius + 0.2f;
                if (dist < range * range) {
                    nuvec_s forward;
                    NuVecRotateY(&forward, &v001, (u16)obj->movement_facing_angle);
                    if (delta.x * forward.x + delta.z * forward.z > 0.0 && (obj->p112c->buttons_pressed & g_unk00ec63c8)) {
                        found = 1;
                    }
                    if (found) {
                        obj->character_context = (char)g_unk009605a0;
                        obj->b9d8 = 0;
                        obj->techno = (TECHNO_s *)p;
                        obj->context_animation = lb1_var_00961a60;
                        f32 t = FUN_007aef20(obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
                        obj->context_timer = t;
                        if (t <= 0.0f) {
                            obj->context_timer = 0.5f;
                            obj->context_animation = ClimbDefault;
                        }
                        if (obj->hat != 0) {
                            LoseHat(obj);
                        } else {
                            i32 locator = ((i8 *)obj->p54->p24)[0x229];
                            if (locator != -1) {
                                FUN_008fb2c0((KpObj *)obj, locator, -1, 1, 0.0f, 0, 0, 0.0f, 0x41);
                            }
                        }
                    } else {
                        other = obj;
                    }
                }
            }
        }
        if (other != 0 && (p->flags & 1)) {
            ADDGAMEMSG msg = (*(ADDGAMEMSG *)&g_unk00ecf930);
            msg.text = g_unk01056bd8 ? g_unk01056bd8 : (*(char **)&Player);
            msg.scale = 2.0f;
            msg.position = &p->pos;
            msg.flags = 0x87;
            msg.b4f = 4;
            if (g_unk01056a98[0] != 0 && (g_unk01056a98[0]->flags1fc & 0x80) && g_unk01056a98[1] != 0 &&
                (g_unk01056a98[1]->flags1fc & 0x80)) {
                msg.b4f = (other->b24c ? 2 : 8) | 4;
            }
            msg.red = ((u8(*)[3])lb1_var_00960694)[other->b24c][0];
            msg.green = ((u8(*)[3])lb1_var_00960694)[other->b24c][1];
            msg.blue = ((u8(*)[3])lb1_var_00960694)[other->b24c][2];
            msg.alpha =
                (u8)(i32)(FUN_0091e780((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 48.0 + 80.0);
            ((FUN_008dd1d0_fn)FUN_008dd1d0)(&msg);
        }
    }
}

int FUN_0091e400(struct Unklb1x_5f0_c80Part *);
typedef i32 (*FUN_0091e400_fn)(HatPartDraw *p);

void FUN_0091ec50(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b) {
    HatObjView *o = (HatObjView *)object;
    nuvec_s dir;
    if (mtx == 0 || o == 0 || o->f1574 == 0) {
        return;
    }
    if (vel == 0) {
        dir.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 1.0f;
        NuVecRotateZ(&dir, &dir, qrand());
        NuVecRotateX(&dir, &dir, qrand());
        vel = &dir;
    }
    HatAddPart params = (*(HatAddPart *)&(*(AddPartParams *)&g_unk00ed5a10));
    params.f14 = 0.1f;
    params.f18 = 0.1f;
    params.gravity = -5.0f;
    params.matrix = mtx;
    params.velocity = vel;
    params.flags = 0x42d2;
    params.special = *(char **)(o->f1574 + 0x2c) + 0xc;
    params.time_step = FRAMETIME;
    params.f48 = (void (*)(void *))FUN_0091e8b0;
    params.owner_byte = *(u8 *)((char *)o + 0x6f);
    params.fd4 = 0x22;
    params.f50 = ((void (*)(void *))PartStop_Flickerer);
    params.f58 = (void (*)(void *))((FUN_0091e400_fn)FUN_0091e400);
    params.f3c = ((void (*)(void *))PartImpact_Brick);
    params.f40 = (void (*)(void *))FUN_008fa8f0;
    char *r = (char *)((FUN_00a830b0_fn)FUN_00a830b0)((AddPartParams *)&params);
    if (r != 0) {
        *(u32 *)(r + 0x240) = o->f1574;
    }
}
