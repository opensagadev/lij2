// from lb1 gameapi/techno_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct FRAME_PAD;
struct HeadObj;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct HeadObj;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GAMEPAD_s;
struct nupad_s;

struct Unk_GameObject54_24 {
    u8 pad00[0xb0];
    f32 run_speed; // 0xb0
    u8 padb4[0x88];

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
    u8 pad00[0x4c];
    f32 f4c; // 0x4c
    u8 pad50[0x4];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x4];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0xc];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x104];
    nuvec_s upper_position; // 0x190
    u8 pad19c[0x5c];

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

    u8 pad200[0x4d];
    i8 ground_flags; // 0x24d
    u8 pad24e[0x9];
    char b257; // 0x257
    u8 pad258[0x228];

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
    u8 pad990[0x4b];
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

    u8 pad9e8[0x744];
    GAMEPAD_s *p112c; // 0x112c
    u8 pad1130[0x1dc];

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

    u8 pad1314[0xf8];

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

    u8 pad141c[0x194];
    i16 character_id; // 0x15b0
    u8 pad15b2[0x96];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct nuvec_s;
typedef struct nuvec_s NUVEC;
struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad00[0x51f4];
    struct GRAPPLE_s *grapples; // 0x51f4
    i32 grapple_count;          // 0x51f8
    u8 pad51fc[0x1cc];
};

extern WORLDINFO_s *WORLD;
extern GAMECAMERA_s *GameCam;

extern "C" f32 NuFsqrt(f32 f);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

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

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
i32 FUN_007bb4f0(f32 dx, f32 dy);
extern i32 g_unk00ec6e10;
extern i32 g_unk0096049c;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    NUVEC target;   // 0x128
    u8 pad134[0xc4];
    i32 pitch; // 0x1f8

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    u8 pad200[0x40];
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

typedef struct GRAPPLE_s {
    u8 pad00[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[0x2];
    u16 active : 1;     // 0x1e
    u16 visible : 1;    // 0x1e
    u16 disabled : 1;   // 0x1e
    u16 reversed : 1;   // 0x1e
    u16 b4 : 1;         // 0x1e
    u16 no_special : 1; // 0x1e
    u16 b6 : 2;         // 0x1e
    u16 b8 : 8;         // 0x1e
    u8 pad20[0x2c];
    f32 f4c;         // 0x4c
    f32 rope_length; // 0x50
    u8 pad54[0x148];
} GRAPPLE;

extern nuvec_s GrapplePointOffset;
extern i32 g_unk00ec721c;
extern i32 g_unk01059bc0;
extern u16 g_unk00ec7224;
extern i32 lb1_var_95fc34;
extern i32 g_unk00ec72fc;
struct GameObject_s;
void Hint_SetComplete(i32 id);
struct WORLDINFO_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
extern f32 FRAMETIME;
extern u32 lb1_var_0095f730;
static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
extern i32 g_unk00ec6e80;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;
char *FindGameObjectByOwner(i32 a, char *skip, i32 c);

static i32 FindTwoGameObjects(char **out, i32 a, char *skip, i32 c) {
    if (g_unk00ec6e80 == -1 || g_unk00ec6e84 == -1 || g_unk00ec6e88 == -1) {
        return 0;
    }
    if (out != 0) {
        out[1] = 0;
        out[0] = 0;
    }
    i32 n = 0;
    char *obj = (char *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
        u32 fl = *(u32 *)(obj + 0x1fc);
        if ((fl & 1) && (fl & 0x1000) && skip != obj) {
            i8 id = *(i8 *)(obj + 0x9db);
            if (id != -1 && (id == g_unk00ec6e80 || id == g_unk00ec6e84 || id == g_unk00ec6e88) && *(i32 *)(obj + 0x9bc) == a) {
                if (out != 0) {
                    out[n] = obj;
                }
                n++;
            }
            if (n < 2) {
                if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unk0096049c != -1 && *(i8 *)(obj + 0x9db) == g_unk0096049c) {
                    if (out != 0) {
                        out[n] = obj;
                    }
                    n++;
                }
            }
            if (n == 2) {
                if (c == 0 && out != 0) {
                    char *p = out[1];
                    char *q = out[0];
                    if (*(f32 *)(p + 0x988) < *(f32 *)(q + 0x988)) {
                        out[0] = p;
                        out[1] = q;
                    }
                }
                return 2;
            }
        }
    }
    return n;
}

struct Unk5a9b80Obj {
    u8 pad00[0x51f8];
    i32 count; // 0x51f8
};

struct Unk5a9ab0Tech {
    u8 pad00[0x250];
};

void *FUN_007bf2b0(Unk5a9b80Obj *obj, void *pos, Unk5a9ab0Tech *t, f32 *out_dist, i32 one);

extern i16 g_unk00ec7bd8;

struct GrappleAngleObj {
    u8 pad[0x20]; // 0x0
    u16 angle;    // 0x20
};

i32 RotDiff(u16 current, u16 target);

struct Unk5aba20Inner {
    u8 pad00[0x1e];
    u8 flags1e; // 0x1e
    u8 pad1f[0x9];
    f32 f28; // 0x28
    u8 pad2c[0x14];
    f32 f40; // 0x40
    u8 pad44[0xc];
    f32 f50; // 0x50
};

struct Unk5aba20 {
    u8 pad00[0x1a0];
    f32 f1a0; // 0x1a0
    u8 pad1a4[0x818];
    Unk5aba20Inner *p9bc; // 0x9bc
    f32 Calc();
};

static u16 Grapple_QuantizeAngle(GrappleAngleObj *obj, u16 angle) {
    if (abs(RotDiff(angle, (u16)(obj->angle + 0x4000))) <= 0x4000) {
        return obj->angle + 0x4000;
    }
    return obj->angle - 0x4000;
}

struct GrappleSelView {
    u8 pad00[0x9bc];
    struct GrappleSelA *a; // 0x9bc
    u8 pad9c0[0x76c];
    struct GrappleSelB *b; // 0x112c
};

struct GrappleSelA {
    u8 pad00[0x1e];
    u8 flags; // 0x1e
    u8 pad1f;
    u16 target; // 0x20
};

struct GrappleSelB {
    u8 pad00[0x26];
    u16 base; // 0x26
};

struct Unk5abb10Inner {
    u8 pad00[0x28];
    f32 f28; // 0x28
};

struct Unk5abb10 {
    u8 pad00[0x5a];
    u16 s5a; // 0x5a
    u8 pad5c[0xc];
    f32 f68; // 0x68
    u8 pad6c[0x4];
    f32 f70; // 0x70
    u8 pad74[0x948];
    GrappleAngleObj *p9bc; // 0x9bc
    u8 pad9c0[0xa];
    u16 s9ca; // 0x9ca
    u8 pad9cc[0x760];
    Unk5abb10Inner *p112c; // 0x112c
};

static void FUN_007be240(Unk5abb10 *obj) {
    if (obj->p112c->f28 > 0.0f || (obj->f68 == 0.0f && obj->f70 == 0.0f)) {
        obj->s9ca = obj->s5a;
    } else {
        obj->s9ca = FUN_007bb4f0(obj->f68, obj->f70);
    }
    if (g_unk00ec721c == 1) {
        obj->s9ca = Grapple_QuantizeAngle(obj->p9bc, obj->s9ca);
    }
}

struct Unk5abbd0Inner2 {
    u8 pad00[0xb0];
    f32 fb0; // 0xb0
    u8 padb4[0x4];
    f32 fb8; // 0xb8
};

struct Unk5abbd0Inner1 {
    u8 pad00[0x24];
    Unk5abbd0Inner2 *p24; // 0x24
};

struct Unk5abbd0Target {
    u8 pad00[0x14];
    f32 f14; // 0x14
    u8 pad18[0x4];
    u8 c1c; // 0x1c
    u8 pad1d;
    u8 c1e; // 0x1e
    u8 pad1f[0x2d];
    f32 f4c; // 0x4c
};

struct Unk5abbd0Pad {
    u8 pad00[0x28];
    f32 f28; // 0x28
};

struct Unk5abbd0Obj {
    u8 pad00[0x54];
    Unk5abbd0Inner1 *p54; // 0x54
    u8 pad58[0x4];
    f32 f5c; // 0x5c
    u8 pad60[0x4];
    f32 f64; // 0x64
    f32 f68; // 0x68
    f32 f6c; // 0x6c
    f32 f70; // 0x70
    u8 pad74[0xc];
    nuvec_s pos80; // 0x80
    f32 f8c;       // 0x8c
    u8 pad90[0x4];
    f32 f94; // 0x94
    u8 pad98[0x108];
    f32 f1a0; // 0x1a0
    u8 pad1a4[0x818];
    Unk5abbd0Target *p9bc; // 0x9bc
    u8 pad9c0[0x19];
    u8 c9d9; // 0x9d9
    u8 pad9da[0x752];
    Unk5abbd0Pad *p112c; // 0x112c
    u8 pad1130[0x1e0];
    u32 f1310; // 0x1310
    u8 pad1314[0x28];
    f32 f133c; // 0x133c
};

void lb1_fn_005cf760(char *obj, i32 type, i32 sfx);
extern i32 lb1_var_00960da8;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

static void FUN_007be330(Unk5abbd0Obj *o) {
    Unk5abbd0Target *a;
    lb1_fn_005cf760((char *)o, 0, -1);
    o->f1310 |= 0x8000;
    GameAudio_PlaySfx(0x60, &o->pos80, 0, 0);
    if (*(u8 *)((char *)o + 0x1fc) & 0x80) {
        Hint_SetComplete(lb1_var_00960da8);
    }
    a = o->p9bc;
    if (a->c1c == 0 && o->c9d9 == 1) {
        f32 d = a->f14 + 0.10000000149011612 - o->f1a0;
        if (d > 0.0f) {
            f32 s = NuFsqrt(o->p54->p24->fb8 * -2.0 * d);
            if (s > o->f6c) {
                o->f6c = s;
            }
        }
    } else if ((a->c1e & 4) && (*(u8 *)((char *)o + 0x1fc) & 0x80) && a->f4c > 0.0f) {
        nuvec_s v;
        v.x = (o->f5c - o->f8c) / FRAMETIME;
        v.z = (o->f64 - o->f94) / FRAMETIME;
        f32 m2 = v.x * v.x + v.z * v.z;
        Unk5abbd0Inner1 *in = o->p54;
        if (m2 > in->p24->fb0 * in->p24->fb0) {
            f32 sc = in->p24->fb0 / NuFsqrt(m2);
            v.x *= sc;
            v.z *= sc;
        }
        if (o->p112c->f28 > 0.0f) {
            u16 ang = GamePad_InputAngle((GameObject_s *)o, (GAMEPAD_s *)o->p112c);
            f32 s = NuSinApprox(ang) * o->p112c->f28;
            v.x = (s + v.x) * 0.5;
            s = NuCosApprox(ang) * o->p112c->f28;
            v.z = (s + v.z) * 0.5;
        }
        o->f68 = v.x;
        o->f70 = v.z;
        o->f133c = 1.0f - o->p9bc->f4c;
    }
}

struct Unk5abdf0Obj {
    u8 pad00[0x50];
    void *model; // 0x50
    u8 pad54[0x1a8];
    u32 flags; // 0x1fc
    u8 pad200[0x7d0];
    u16 anim; // 0x9d0
    u8 pad9d2[0x2];
};

extern i16 g_unk00ec7bc4, lb1_var_00961964;
extern f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern u64 Cheats_CheckFlags(u64 flags);

static void FUN_007baec0(Unk5abdf0Obj *o, f32 *out1, f32 *out2) {
    f32 s;
    if (out1 != 0) {
        if (g_unk00ec7bc4 != -1 && o->anim == (u16)g_unk00ec7bc4) {
            s = AnimSpeedZ((CHARACTERMODEL_s *)o->model, (i16)o->anim);
            if (s <= 0.0f) {
                s = 1.0f;
            } else if (s < 0.5f) {
                s = 0.5f;
            }
        } else {
            s = 1.0f;
        }
        if ((o->flags & 0x80) && Cheats_CheckFlags((u64)2 << 32) != 0) {
            s = s + s;
        }
        *out1 = s;
    }
    if (out2 != 0) {
        if (lb1_var_00961964 != -1 && o->anim == (u16)lb1_var_00961964) {
            s = AnimSpeedZ((CHARACTERMODEL_s *)o->model, (i16)o->anim);
            if (s <= 0.0f) {
                s = 0.75f;
            } else if (s < 0.5f) {
                s = 0.5f;
            }
        } else {
            s = 0.75f;
        }
        if ((o->flags & 0x80) && Cheats_CheckFlags((u64)2 << 32) != 0) {
            s = s + s;
        }
        *out2 = s;
    }
}

static u16 Grapple_SelectAngle(GrappleSelView *obj, u16 angle) {
    u32 base = obj->b->base;
    GrappleSelA *a = obj->a;
    if (a->flags & 8) {
        if (RotDiff(angle, a->target) < 0) {
            base += 0xc000;
        } else {
            base += 0x4000;
        }
    }
    return (u16)base;
}

struct TechnoView_005ac110 {
    u8 pad00[0x9bc];

    struct {
        char pad[0x20];
        u16 target;
    } *p9bc;

    u8 pad9c0[0xc];
    u16 f9cc; // 0x9cc
    u8 pad9ce[0x16];
    u32 flags; // 0x9e4
};

struct TechnoView_005abf70 {
    u8 pad00[0x5a];
    u16 f5a; // 0x5a
    u8 pad5c[0x960];

    struct {
        char pad[0x1e];

        union {
            u8 flags1e;

            struct {
                u16 : 2;
                u16 b16 : 1;
            };
        };

        u16 target;
        char pad2[0x4c - 0x22];
        f32 f4c;
    } *p9bc;

    u8 pad9c0[0x24];
    u32 flags; // 0x9e4
    u8 pad9e8[0x744];

    struct {
        char pad[0x28];
        f32 f28;
    } *p112c;

    u8 pad1130[0x48e];
    u8 f15be; // 0x15be
    u8 pad15bf;
};

static void FUN_007be5f0(TechnoView_005abf70 *t, u16 target, u16 angle, i32 *o1, i32 *o2, i32 *o3, i32 *o4) {
    i32 r1 = 0;
    i32 a = 0;
    i32 b = 0;
    i32 r2 = 0;
    i32 d = RotDiff(0, target);
    u8 f = t->f15be;
    if (f & 1) {
        r1 = 1;
    } else if (f & 2) {
        r2 = 1;
    } else {
        i32 ad = abs(d);
        if (ad <= 0x2000) {
            r1 = 1;
        } else if (ad >= 0x6000) {
            r2 = 1;
        } else {
            if (!(t->p9bc->b16 && t->p9bc->f4c == 0.0f) && !(!t->p9bc->b16 && lb1_var_95fc34 != 0)) {
                if (d > 0) {
                    b = 1;
                    if (t->p112c->f28 > 0.0f) {
                        t->f5a = t->p9bc->target - 0x4000;
                        t->flags &= 0xffdfffff;
                        if (RotDiff(angle, t->f5a) < 0) {
                            t->f5a += 0x8000;
                            t->flags |= 0x200000;
                        }
                        t->flags |= 0x40;
                    }
                } else {
                    a = 1;
                    if (t->p112c->f28 > 0.0f) {
                        t->f5a = t->p9bc->target + 0x4000;
                        t->flags |= 0x200000;
                        if (RotDiff(angle, t->f5a) > 0) {
                            t->f5a += 0x8000;
                            t->flags &= 0xffdfffff;
                        }
                        t->flags |= 0x40;
                    }
                }
            }
        }
    }
    if (t->p9bc->flags1e & 8) {
        r2 = 0;
        r1 = 0;
    }
    *o1 = r1;
    *o2 = r2;
    *o3 = a;
    *o4 = b;
}

static void FUN_007be7d0(TechnoView_005ac110 *t, u16 angle, i32 flag) {
    if (flag) {
        t->flags |= 0x800000;
        t->f9cc = 0xa000;
    } else {
        t->flags &= 0xff7fffff;
        t->f9cc = 0xe000;
    }
    if (abs(RotDiff(angle, t->p9bc->target)) >= 0x4000) {
        t->flags |= 0x10000000;
    } else {
        t->flags &= 0xefffffff;
    }
}

struct GrappleMoveTarget {
    u8 pad00[0x10];
    nuvec_s position; // 0x10
    u8 unk1c;         // 0x1c
    u8 pad1d[0x2d];
    u16 angle; // 0x4a
    u8 pad4c[0x3e];
    u16 active : 1; // 0x8a
    u16 flag2 : 1;  // 0x8a
    u16 swings : 1; // 0x8a
    u16 paired : 1; // 0x8a
    u8 pad8c[0x2];
    u16 pitch; // 0x8e
    u8 pad90[0x4];
    f32 ground; // 0x94
    u8 pad98[0x4];
    nuvec_s look_at; // 0x9c
    u8 pada8[0x4];
    f32 top; // 0xac
    u8 padb0[0x8];
    f32 unk4c; // 0xb8
    u8 padbc[0x4];
    i32 unk54;    // 0xc0
    f32 cooldown; // 0xc4
};

struct GrappleMovePad {
    u8 pad00[0x8];
    u32 pressed; // 0x8
    u8 pad0c[0x1a];
    u16 stick_angle; // 0x26
    f32 stick;       // 0x28
};

struct GrappleMoveInfo {
    u8 pad00[0xb0];
    f32 run_speed; // 0xb0
};

struct GrappleMoveCharacter {
    u8 pad00[0x24];
    GrappleMoveInfo *info; // 0x24
};

struct GrappleMoveModel {
    u8 pad00[0xc];
    void **animations; // 0xc
};

struct GrappleMoveObj {
    u8 pad00[0x24];
    f32 unk17c; // 0x24
    u8 pad28[0x8];
    f32 unk188; // 0x30
    u8 pad34[0x20];
    GrappleMoveCharacter *character; // 0x54
    u16 angle58;                     // 0x58
    u8 pad5a[0xe];
    f32 velocity_x; // 0x68
    u8 pad6c[0x4];
    f32 velocity_z; // 0x70
    u8 pad74[0xc];
    nuvec_s position80; // 0x80
    u8 pad8c[0x4];
    u16 angle5a; // 0x90
    u8 pad92[0xfe];
    nuvec_s position190; // 0x190
    u8 pad19c[0x40];
    f32 unk1dc; // 0x1dc
    u8 pad1e0[0x1c];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x49];
    u16 angle246; // 0x246
    u8 pad248[0x5];
    u8 in_air24d; // 0x24d
    u8 pad24e[0x596];
    f32 grunt_timer; // 0x7e4
    u8 pad7e8[0x8];
    f32 turn_delay; // 0x7f0
    u8 pad7f4[0xc];
    f32 rope_length; // 0x800
    f32 throw_timer; // 0x804
    u8 pad808[0x8];
    f32 timer998; // 0x810
    u8 pad814[0x1c];
    GrappleMoveTarget *target; // 0x830
    u8 pad834[0x4];
    i32 unk9c0;      // 0x838
    i32 unk9c4;      // 0x83c
    u16 unk9c8;      // 0x840
    u16 facing;      // 0x842
    u16 swing_phase; // 0x844
    u8 pad846[0x2];
    i16 animation; // 0x848
    u8 pad84a[0x7];
    u8 state;   // 0x851
    u8 swing;   // 0x852
    i8 context; // 0x853
    u8 pad854[0x8];

    union {
        u32 flags9e4;

        struct {
            u32 pad_bits : 23;
            u32 swing_forward : 1;
        };
    };

    u8 pad860[0xec];
    nuvec_s rope_end; // 0x94c
    u8 pad958[0xdd8];
    GrappleMovePad *pad; // 0x1730
    u8 pad1734[0x140];
    f32 unk1270; // 0x1874
    u8 pad1878[0x1c8];
    u32 flags1310; // 0x1a40
    u8 pad1a44[0x8];
    u8 unk131c; // 0x1a4c
    u8 pad1a4d[0xff];
    GrappleMoveTarget *ai_target; // 0x1b4c
    u8 ai_action;                 // 0x1b50
    u8 pad1b51[0x18f];
    i16 character_id; // 0x1ce0
    u8 pad1ce2[0xc];

    union {
        u8 unk15be;

        struct {
            u8 unk15be_bit0 : 1;
            u8 unk15be_bit1 : 1;
        };
    };

    u8 pad1cf0[0x2dc];
    GrappleMoveModel *model; // 0x1fcc
};

extern u32 g_unk00ec63c0;
extern i16 g_unk00ec7b58;
extern u16 g_unk00ec7bc0;
extern i16 g_unk00ec7bcc;
extern i16 lb1_var_0096196c;
extern i16 lb1_var_00961970;
extern i16 g_unk00ec7be4;
extern i32 (*g_unk01059be4)(char *);
extern i32 (*g_unk01059be8)(char *);

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 action2, f32 parameter);

void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET_s *packet, i32 animation);

i32 AnimBlendingFromTo(CHARACTERMODEL_s *model, ANIMPACKET_s *packet, i32 source_animation, i32 target_animation);

bool FUN_007ad700(struct CHARACTERMODEL_s *, int);
typedef f32 (*FUN_007ad700_fn)(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

void PlayGruntSfx(GameObject_s *object);

float FUN_007ad2f0(struct CHARACTERMODEL_s *, int);
typedef float (*FUN_007ad2f0_fn)(void *animation_data);

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
i32 FUN_00852af0(GameObject_s *obj);
void SetWeaponIn(GameObject_s *object);

void SetHeadTarget(HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5, f32 a6);

#define GRAPPLE_PACKET(obj) ((ANIMPACKET_s *)((char *)(obj) + 8))
#define GRAPPLE_CAMERA GameCam

void Grapple_MoveObject(GrappleMoveObj *obj) {
    i32 difference;
    i32 left;
    i32 right;
    i32 down;
    i32 up;
    i32 busy;
    f32 limit;
    f32 speed;
    u16 camera_angle;
    u16 angle;
    f32 stick;
    GrappleMoveObj *both[2];
    nuvec_s offset;

    u32 pressed = obj->pad->pressed & lb1_var_0095f730;
    obj->flags1310 &= ~0x400;
    if (g_unk00ec6e80 == -1 || g_unk00ec6e84 == -1 || g_unk00ec6e88 == -1) {
        return;
    }
    if (obj->context == g_unk00ec6e80 || obj->context == g_unk00ec6e84 || obj->context == g_unk00ec6e88) {
        if (obj->target == 0 || !obj->target->active) {
            obj->target->cooldown = 0.0f;
            obj->context = -1;
            return;
        }
    }
    if (obj->context == g_unk00ec6e80) {
        if (obj->flags1fc & 0x80) {
            GameObjectSetCanUse((GameObject_s *)obj, 0, 1, 2, 0.0f);
        } else {
            i32 wants_target = 0;
            if (obj->ai_action == 1 && (obj->ai_target == 0 || obj->ai_target == obj->target)) {
                wants_target = 1;
            }
            if (!wants_target) {
                obj->target->cooldown = 0.0f;
                obj->context = -1;
                return;
            }
        }
        if (obj->flags9e4 & 0x2000000) {
            obj->grunt_timer = obj->grunt_timer - FRAMETIME;
            if (obj->grunt_timer <= 0.0f && obj->pad->stick == 0.0f) {
                obj->flags9e4 &= ~0x2000000;
            }
        }
        camera_angle =
            FUN_007bb4f0(obj->target->position.x - GRAPPLE_CAMERA->position.x, obj->target->position.z - GRAPPLE_CAMERA->position.z);
        NuVecRotateY(&offset, &GrapplePointOffset, obj->target->pitch);
        offset.z += obj->unk1dc;
        NuVecRotateY(&offset, &offset, obj->target->angle);
        NuVecAdd(&obj->rope_end, &obj->target->position, &offset);
        if (obj->state == 1) {
            if (obj->pad->pressed & g_unk00ec63c0) {
                FUN_007be330((Unk5abbd0Obj *)obj);
                return;
            }
            if (obj->target->swings) {
                return;
            }
            if ((obj->pad->stick != 0.0f && obj->pad->stick_angle > 0x6000 && obj->pad->stick_angle < 0xa000) || pressed ||
                obj->unk15be_bit1) {
                obj->state = 0;
                obj->animation = (i16)g_unk00ec7bc0;
                obj->swing_phase = 0x2000;
                obj->timer998 = 0.0f;
                obj->swing = 0;
                obj->flags9e4 &= ~0x240;
                obj->rope_length = 0.1f;
                ((FUN_007a9e50_fn)FUN_007a9e50)(GRAPPLE_PACKET(obj), -1);
                obj->turn_delay = 0.3f;
            }
            return;
        }
        if (obj->state == 2) {
            obj->timer998 -= FRAMETIME;
            obj->angle58 = obj->angle246 = obj->angle5a = obj->target->angle + 0x8000;
            if (obj->timer998 <= 0.0f) {
                i32 animation;
                if (g_unk00ec7bcc != -1 && obj->model->animations[g_unk00ec7bcc] != 0) {
                    animation = g_unk00ec7bcc;
                } else if (g_unk00ec7b58 != -1 && obj->model->animations[g_unk00ec7b58] != 0) {
                    animation = g_unk00ec7b58;
                } else {
                    animation = -1;
                }
                if (animation != -1) {
                    obj->animation = animation;
                    obj->state = 1;
                    obj->angle5a = obj->target->angle + 0x8000;
                    obj->turn_delay = 0.0f;
                    ((FUN_007a9e50_fn)FUN_007a9e50)(GRAPPLE_PACKET(obj), -1);
                }
            }
            return;
        }
        if (obj->context != -1 && (obj->context == g_unk00ec6e84 || obj->context == g_unk00ec6e88)) {
            return;
        }
        f32 old_length = obj->rope_length;
        if (obj->turn_delay > 0.0f) {
            obj->turn_delay -= FRAMETIME;
        }
        if (obj->animation != g_unk00ec7bd8) {
            obj->throw_timer += FRAMETIME;
        }
        if (obj->pad->pressed & g_unk00ec63c0) {
            if (obj->target->swings) {
                obj->target->cooldown = 1.0f;
            }
            FUN_007be330((Unk5abbd0Obj *)obj);
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        } else if (obj->target->swings && pressed) {
            obj->flags1310 |= 0x800000;
            obj->context = -1;
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        } else if (obj->target->active && obj->target->flag2 &&
                   (obj->target->unk1c == 0 || (obj->target->unk54 != 0 && obj->target->ground != 2000000.0))) {
            busy = 0;
            down = 0;
            up = 0;
            right = 0;
            left = 0;
            if (g_unk00ec7bd8 == -1 || obj->animation != g_unk00ec7bd8) {
                if (obj->pad->stick == 0.0f && !obj->target->swings) {
                    if (pressed) {
                        if (obj->flags9e4 & 0x200) {
                            obj->flags9e4 &= ~0x200;
                        } else {
                            obj->flags9e4 |= 0x200;
                            obj->angle5a = obj->target->angle + 0x8000;
                        }
                    }
                } else {
                    obj->flags9e4 &= ~0x200;
                }
            }
            if (obj->context == g_unk00ec6e80 && obj->unk1270 >= 0.25f && g_unk01059be4 != 0) {
                if (g_unk01059be4((char *)obj) && g_unk01059be8 != 0) {
                    g_unk01059be8((char *)obj);
                }
            }
            stick = obj->pad->stick;
            if (obj->pad->stick > 0.0f) {
                angle = Grapple_SelectAngle((GrappleSelView *)obj, camera_angle);
            } else {
                FindTwoGameObjects((char **)both, (i32)obj->target, 0, 0);
                GrappleMoveObj *other = 0;
                if (both[1] != 0) {
                    if (obj == both[0]) {
                        other = both[1];
                    } else if (obj == both[1]) {
                        other = both[0];
                    }
                }
                if (other != 0) {
                    stick = other->pad->stick;
                    if (stick > 0.0f) {
                        angle = Grapple_SelectAngle((GrappleSelView *)other, camera_angle);
                    }
                }
            }
            if ((stick > 0.0f || obj->unk15be != 0) && obj->context == g_unk00ec6e80 &&
                (g_unk00ec7bd8 == -1 || obj->animation != g_unk00ec7bd8)) {
                FUN_007be5f0((TechnoView_005abf70 *)obj, angle, camera_angle, &up, &down, &left, &right);
                if (up) {
                    if ((g_unk00ec7224 == 0 || !obj->target->swings) && obj->turn_delay <= 0.0f) {
                        obj->angle5a = obj->target->angle + 0x8000;
                    }
                } else if (down) {
                    if ((g_unk00ec7224 == 0 || !obj->target->swings) && obj->turn_delay <= 0.0f) {
                        obj->angle5a = obj->target->angle;
                    }
                }
                if (!left && !right) {
                    busy = 1;
                }
                if ((up || down) && (obj->flags1fc & 0x80) && obj->pad->stick == 0.0f) {
                    down = 0;
                    up = 0;
                }
            } else {
                busy = 1;
            }
            if (AnimBlendingFromTo((CHARACTERMODEL_s *)obj->model, GRAPPLE_PACKET(obj), g_unk00ec7bcc, (i16)g_unk00ec7bc0) ||
                AnimBlendingFromTo((CHARACTERMODEL_s *)obj->model, GRAPPLE_PACKET(obj), g_unk00ec7b58, (i16)g_unk00ec7bc0)) {
                obj->angle5a = obj->target->angle + 0x8000;
            }
            if (obj->context != g_unk00ec6e84 && obj->animation != g_unk00ec7bd8) {
                obj->animation = (i16)g_unk00ec7bc0;
            }
            i32 lower = 0;
            i32 raise = 0;
            if (obj->target->swings) {
                FindTwoGameObjects((char **)both, (i32)obj->target, 0, 0);
                if (both[0] != 0 && both[1] != 0 &&
                    (obj->target->paired || both[0]->unk188 - both[0]->unk17c + both[0]->rope_length > both[1]->rope_length)) {
                    if (obj->target->paired) {
                        limit = ((Unk5aba20 *)obj)->Calc();
                        if (obj == both[0]) {
                            limit =
                                limit - (0.05000000074505806 + (both[1]->unk188 - both[1]->unk17c) + (both[0]->unk188 - both[0]->unk17c));
                        } else if (obj == both[1]) {
                            limit = limit - (both[1]->unk188 - both[1]->unk17c);
                        } else {
                            goto limits_done;
                        }
                        if (limit != 0.0f) {
                            if (obj->rope_length < limit - 0.05000000074505806) {
                                lower = 1;
                            } else if (obj->rope_length > limit + 0.05000000074505806) {
                                raise = 1;
                            }
                        }
                    } else if (obj == both[0]) {
                        raise = 1;
                    } else if (obj == both[1]) {
                        lower = 1;
                    }
                } else if (obj->target->paired) {
                    limit = ((Unk5aba20 *)obj)->Calc() - (obj->unk188 - obj->unk17c);
                    if (obj->rope_length < limit - 0.05000000074505806) {
                        lower = 1;
                    } else if (obj->rope_length > limit + 0.05000000074505806) {
                        raise = 1;
                    }
                }
            } else {
                both[1] = 0;
                both[0] = 0;
            }
        limits_done:
            if (!(obj->flags9e4 & 0x200) && (obj->swing > 0x5a || !up || lower) && obj->animation != g_unk00ec7bd8 && !raise) {
                if (obj->swing <= 0x5a || lower) {
                    if (obj->pad->stick == 0.0f && !down && !lower) {
                        if (!obj->target->swings && obj->rope_length < 0.10000000149011612) {
                            obj->rope_length += FRAMETIME * 0.75;
                            if (obj->rope_length > 0.10000000149011612) {
                                obj->rope_length = 0.1f;
                            }
                        }
                    } else if (down || lower) {
                        if (lb1_var_00961964 != -1 && obj->model->animations[lb1_var_00961964] != 0) {
                            obj->animation = lb1_var_00961964;
                        }
                        FUN_007baec0((Unk5abdf0Obj *)obj, 0, &speed);
                        limit = ((Unk5aba20 *)obj)->Calc();
                        if (obj->rope_length < limit) {
                            if (obj->flags1fc & 0x80) {
                                GameAudio_PlaySfx(0x98, &obj->position80, 0, 0);
                            }
                            obj->rope_length += FRAMETIME * speed;
                            if (obj->rope_length > limit) {
                                obj->flags1310 |= 0x400;
                                obj->rope_length = limit;
                            }
                            obj->timer998 = 0.0f;
                            if (obj->target->swings) {
                                if (g_unk00ec7224 != 0) {
                                    obj->angle5a += (u16)(g_unk00ec7224 * FRAMETIME);
                                }
                                busy = 1;
                            } else if (lb1_var_95fc34 != 0) {
                                obj->angle5a = obj->target->angle;
                            }
                        } else {
                            obj->flags1310 |= 0x400;
                            obj->animation = (i16)g_unk00ec7bc0;
                            obj->timer998 += FRAMETIME;
                            if (obj->timer998 >= 0.5f && (obj->flags1fc & 0x80)) {
                                obj->timer998 = 0.0f;
                                obj->context = -1;
                                obj->flags1310 |= 0x800000;
                            }
                        }
                    }
                }
            } else {
                if (obj->rope_length > 0.0f) {
                    if (obj->animation == g_unk00ec7bd8) {
                        speed = 0.0f;
                        obj->throw_timer -= FRAMETIME;
                        if (obj->throw_timer <= 0.0f) {
                            obj->angle5a = obj->target->angle + 0x8000;
                            obj->animation = g_unk00ec7bc4;
                            FUN_007baec0((Unk5abdf0Obj *)obj, &speed, 0);
                        }
                    } else {
                        if (g_unk00ec7bc4 != -1 && obj->model->animations[g_unk00ec7bc4] != 0) {
                            obj->animation = g_unk00ec7bc4;
                        }
                        FUN_007baec0((Unk5abdf0Obj *)obj, &speed, 0);
                        if (!obj->target->swings && lb1_var_95fc34 != 0) {
                            obj->angle5a = obj->target->angle + 0x8000;
                        }
                    }
                    obj->rope_length -= FRAMETIME * speed;
                    if (obj->rope_length < 0.0f) {
                        obj->rope_length = 0.0f;
                    }
                    if (obj->target->swings) {
                        if (g_unk00ec7224 != 0) {
                            obj->angle5a += (u16)(g_unk00ec7224 * FRAMETIME);
                        }
                        busy = 1;
                    }
                    if ((obj->flags1fc & 0x80) && !(obj->flags9e4 & 0x2000000) && obj->grunt_timer <= 0.0f && g_unk00ec7bc4 != -1) {
                        if (AnimPlaying(GRAPPLE_PACKET(obj), g_unk00ec7bc4, 0, 0) != 0) {
                            PlayGruntSfx((GameObject_s *)obj);
                            obj->grunt_timer = 1.0f;
                            obj->flags9e4 |= 0x2000000;
                        }
                    }
                }
                if (obj->rope_length <= 0.0f && obj->target->unk1c == 0 && !obj->target->swings) {
                    f32 above = obj->rope_end.y - obj->unk188;
                    if (above > 0.0f && above < 0.125f) {
                        if (lb1_var_00961970 != -1 && obj->model->animations[lb1_var_00961970] != 0) {
                            obj->animation = lb1_var_00961970;
                            obj->state = 2;
                            obj->timer998 = ((FUN_007ad700_fn)FUN_007ad700)(obj->character_id, lb1_var_00961970, 0.0f, 0.0f, 1);
                        } else {
                            i32 animation;
                            if (g_unk00ec7bcc != -1 && obj->model->animations[g_unk00ec7bcc] != 0) {
                                animation = g_unk00ec7bcc;
                            } else if (g_unk00ec7b58 != -1 && obj->model->animations[g_unk00ec7b58] != 0) {
                                animation = g_unk00ec7b58;
                            } else {
                                animation = -1;
                            }
                            if (animation != -1) {
                                obj->animation = animation;
                                obj->state = 1;
                                obj->angle5a = obj->target->angle + 0x8000;
                                obj->turn_delay = 0.0f;
                                ((FUN_007a9e50_fn)FUN_007a9e50)(GRAPPLE_PACKET(obj), -1);
                                obj->angle58 = obj->angle246 = obj->angle5a;
                            }
                        }
                    } else {
                        obj->timer998 = 0.0f;
                    }
                } else {
                    obj->timer998 = 0.0f;
                }
            }
            if (g_unk00ec721c == 0) {
                u16 old_facing = obj->facing;
                u16 wanted = obj->angle5a;
                if (wanted >= 0x8000) {
                    wanted += 0x8000;
                }
                obj->facing = TurnRot(obj->facing * 2, wanted * 2, 0x2000, &difference) >> 1;
                if ((difference > 0 && obj->facing < old_facing) || (difference < 0 && obj->facing > old_facing)) {
                    obj->swing_phase += 0x8000;
                }
            }
            obj->unk9c8 = 0;
            u16 old_phase = obj->swing_phase;
            f32 length;
            if (FindTwoGameObjects((char **)both, (i32)obj->target, 0, 0) && both[1] != 0 && obj == both[0]) {
                length = both[1]->rope_length;
            } else {
                length = obj->rope_length;
            }
            length += 1.0f;
            if (obj->swing_forward) {
                obj->swing_phase = (u16)(obj->swing_phase + FRAMETIME * 65536.0 * (1.0f / length));
            } else {
                obj->swing_phase = (u16)(obj->swing_phase - FRAMETIME * 65536.0 * (1.0f / length));
            }
            if (stick > 0.0f && obj->swing == 0 && (g_unk00ec721c == 0 || (g_unk00ec721c == 1 && (left || right)))) {
                FUN_007be240((Unk5abb10 *)obj);
                GameAudio_PlaySfx(0x5f, &obj->position80, 0, 0);
                obj->flags9e4 &= ~0x40;
                obj->swing = 10;
                obj->swing_phase = 0x2000;
                FUN_007be7d0((TechnoView_005ac110 *)obj, camera_angle, left);
            } else if ((obj->swing_forward && ((old_phase < 0x8000 && obj->swing_phase >= 0x8000) || obj->swing_phase < old_phase)) ||
                       (!obj->swing_forward && ((old_phase > 0x8000 && obj->swing_phase <= 0x8000) || obj->swing_phase > old_phase))) {
                if (stick == 0.0f) {
                    difference = -10;
                } else {
                    u16 heading;
                    if (obj->swing != 0 && (obj->velocity_x != 0.0f || obj->velocity_z != 0.0f)) {
                        heading = FUN_007bb4f0(obj->velocity_x, obj->velocity_z);
                    } else {
                        heading = obj->angle5a;
                    }
                    if (g_unk00ec721c == 1) {
                        heading = Grapple_QuantizeAngle((GrappleAngleObj *)obj->target, heading);
                    }
                    if (g_unk00ec721c == 0) {
                        difference = abs(RotDiff(heading, angle)) < 0x4000 ? 10 : -20;
                    } else if (g_unk00ec721c == 1) {
                        if (!left && !right) {
                            difference = -20;
                        } else {
                            difference = 10;
                        }
                    }
                }
                if (g_unk00ec721c != 2) {
                    if (difference > 0) {
                        obj->swing += difference;
                        if (obj->swing > 0x3c) {
                            obj->swing = 0x3c;
                        }
                    } else if (difference < 0) {
                        if (obj->swing + difference < 0) {
                            obj->swing = 0;
                        } else {
                            obj->swing += difference;
                        }
                    }
                    if (obj->swing > 0) {
                        GameAudio_PlaySfx(0x5f, &obj->position80, 0, 0);
                    }
                }
            }
            if (obj->target->swings && obj->target->unk4c >= 0.25f && obj->swing > 0 && obj->rope_length > 0.4000000059604645 && !busy &&
                obj->pad->stick > 0.0f && lb1_var_0096196c != -1 && obj->model->animations[lb1_var_0096196c] != 0) {
                obj->animation = lb1_var_0096196c;
                f32 *frame = AnimPlaying(GRAPPLE_PACKET(obj), obj->animation, 1, 1);
                if (frame != 0) {
                    u16 phase = obj->swing_phase + 0x8000;
                    if ((obj->flags9e4 & 0x40) && (obj->flags9e4 & 0x200000)) {
                        phase += 0x8000;
                    }
                    if (obj->flags9e4 & 0x10000000) {
                        phase += 0x8000;
                    }
                    if (obj->swing_forward) {
                        phase += g_unk00ec72fc * 0x10000 / 360;
                    } else {
                        phase += -g_unk00ec72fc * 0x10000 / 360;
                    }
                    f32 fraction = phase * 1.52587890625e-05;
                    if (!obj->swing_forward) {
                        fraction = 1.0f - fraction;
                    }
                    f32 range = ((FUN_007ad2f0_fn)FUN_007ad2f0)(obj->model->animations[obj->animation]) - 1.0f;
                    *frame = range * fraction + 1.0f;
                }
            }
        } else {
            obj->target->cooldown = 0.0f;
            obj->context = -1;
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        }
        if (obj->context == g_unk00ec6e80 && obj->state == 0) {
            if (obj->rope_length < old_length) {
                GameAudio_PlaySfx(0x5d, &obj->position190, 0, 0);
            } else if (obj->rope_length > old_length) {
                GameAudio_PlaySfx(0x5e, &obj->position190, 0, 0);
            }
        }
        if (obj->flags9e4 & 0x400000) {
            if (AnimPlaying(GRAPPLE_PACKET(obj), obj->animation, 0, 0) != 0) {
                obj->flags9e4 &= ~0x400000;
            }
        }
        return;
    }
    if (g_unk01059bc0 == 0) {
        return;
    }
    if (!(obj->flags1fc & 0x80) && obj->ai_action != 1) {
        return;
    }
    if (FUN_00852af0((GameObject_s *)obj) || (obj->flags1310 & 0x800000) || (g_unk0096049c != -1 && obj->context == g_unk0096049c) ||
        (g_unk00ec6e10 != -1 && obj->context == g_unk00ec6e10 && g_unk00ec7be4 != -1 && obj->animation == g_unk00ec7be4 &&
         obj->target == 0)) {
        GrappleMoveTarget *found = (GrappleMoveTarget *)FUN_007bf2b0((Unk5a9b80Obj *)WORLD, &obj->position80, (Unk5a9ab0Tech *)obj, 0, 0);
        if (found != 0) {
            if (!(obj->flags1fc & 0x80) && obj->ai_target != 0 && obj->ai_target != found) {
                found = 0;
            }
            if ((i32)FindGameObjectByOwner((i32)((i32)found), (char *)obj, 0) != 0) {
                found = 0;
            }
        }
        if (found != 0) {
            if (obj->flags1310 & 0x800000) {
                return;
            }
            if ((found->swings && found->cooldown <= 0.0f && (obj->pad->stick > 0.0f || obj->in_air24d == 0)) ||
                (!found->swings && (pressed || (obj->unk9c0 == 4 && obj->unk9c4 != 0)))) {
                if (obj->context != g_unk00ec6e84) {
                    obj->context = g_unk00ec6e80;
                }
                obj->target = found;
                if (obj->in_air24d != 0 && g_unk00ec7bd8 != -1 && obj->model->animations[g_unk00ec7bd8] != 0) {
                    obj->animation = g_unk00ec7bd8;
                    obj->throw_timer = ((FUN_007ad700_fn)FUN_007ad700)(obj->character_id, obj->animation, 0.0f, 0.0f, 1);
                } else {
                    obj->animation = (i16)g_unk00ec7bc0;
                    obj->throw_timer = 0.3f;
                }
                obj->timer998 = 0.0f;
                obj->rope_length = NuFabs(obj->target->top - obj->position190.y);
                obj->flags9e4 |= 0x400000;
                obj->state = 0;
                if (found->swings) {
                    obj->flags9e4 &= ~0x200;
                    SetWeaponIn((GameObject_s *)obj);
                } else {
                    obj->flags9e4 |= 0x200;
                    if (g_unk00ec7bd8 == -1 || obj->animation != g_unk00ec7bd8) {
                        obj->angle5a = obj->target->angle + 0x8000;
                    }
                }
                GameCam_Blend(0, 0.5f, 0.0f, 1);
                FUN_007be240((Unk5abb10 *)obj);
                camera_angle = FUN_007bb4f0(obj->target->position.x - GRAPPLE_CAMERA->position.x,
                                            obj->target->position.z - GRAPPLE_CAMERA->position.z);
                limit = ((Unk5aba20 *)obj)->Calc();
                obj->rope_length += FRAMETIME * 0.75;
                if (obj->rope_length > limit) {
                    obj->rope_length = limit;
                }
                obj->flags9e4 &= ~0x40;
                obj->swing_phase = 0x2000;
                obj->swing = 0;
                if (obj->pad->stick > 0.0f && (obj->flags1fc & 0x80)) {
                    right = 0;
                    left = 0;
                    angle = Grapple_SelectAngle((GrappleSelView *)obj, camera_angle);
                    FUN_007be5f0((TechnoView_005abf70 *)obj, angle, camera_angle, &up, &down, &left, &right);
                    if (!left && !right) {
                        obj->swing = 0;
                    } else {
                        obj->swing = (u8)(obj->pad->stick / obj->character->info->run_speed * 30.0);
                    }
                    if (obj->swing > 0) {
                        GameAudio_PlaySfx(0x5f, &obj->position80, 0, 0);
                        if (obj->swing > 0x3c) {
                            obj->swing = 0x3c;
                        }
                        FUN_007be7d0((TechnoView_005ac110 *)obj, camera_angle, left);
                    }
                }
                GameAudio_PlaySfx(0x5c, &obj->position190, 0, 0);
                PlayGruntSfx((GameObject_s *)obj);
                obj->grunt_timer = 1.0f;
                obj->flags9e4 |= 0x2000000;
                obj->turn_delay = 0.0f;
                obj->unk131c = 0;
            } else {
                SetHeadTarget((HeadObj *)obj, &found->look_at, 5, 2.0f, 1.0f, 2.0f);
            }
        } else {
            obj->flags1310 &= ~0x800000;
        }
    }
}
