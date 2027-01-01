// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;

struct Unk_GameObject54_24 {
    u8 pad00[0x184];
    f32 jump_duration; // 0x184
    u8 pad188[0x54];
    f32 f11c; // 0x1dc
    u8 pad1e0[0x24];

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
    u8 pad00[0x58];
    u16 facing_angle; // 0x58
    u8 pad5a[0x2];
    nuvec_s position; // 0x5c
    u8 pad68[0x190];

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

    u8 pad484[0x380];
    f32 context_timer; // 0x804
    u8 pad808[0x8];
    f32 context_duration; // 0x810
    u8 pad814[0x3f];
    char character_context; // 0x853
    u8 pad854[0x8];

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

    u8 pad860[0x924];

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

    u8 pad1294[0xd3c];
    Unk_GameObject54 *p54; // 0x1fd0
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;
extern "C" f32 NuFsqrt(f32 f);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 NuFsign(f32 f) {
    if (f > 0.0f) {
        return 1.0f;
    }
    if (f < 0.0f) {
        return -1.0f;
    }
    return 0.0f;
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

static i16 FUN_005754f0(f32 sin) {
    f32 abs = NuFabs(sin);
    f32 sqrt = NuFsqrt(1.0f - sin * sin);
    f32 a = sqrt < abs ? sqrt : abs;
    f32 b = NuFsign(abs - 0.70710677f);
    f32 c = NuFsign(sin);
    f32 d = b * c + c;
    return (i16)((d * 0.785398f + (-1.0f * (b * c * a)) + (-0.166667f * (b * c * a) * POW2(b * c * a)) +
                  (-0.075f * POW2(b * c * a) * POW3(b * c * a)) + (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
                  (-0.0303819f * POW4(b * c * a) * POW5(b * c * a))) *
                 10430.4f);
}

static i16 NuACos(f32 cos) {
    return 0x4000 - FUN_005754f0(cos);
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

static i16 FUN_005754f0(f32 sin);
static f32 NuFabs(f32 f);
static f32 NuFsign(f32 f);
static i16 NuACos(f32 cos);
static f32 NuSinApprox(i32 angle);

// from lij1 legogame/unk_004b7b30.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
typedef i32 NUANG;
extern NUVEC v001;
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
typedef i32 NUANG;
struct nuvec_s;
struct JPad;
struct JGameChar;
struct JCharData;

struct JPad {
    u8 pad00[0x28];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2c];
};

struct JGameChar {
    u8 pad00[0x184];
    f32 jump_duration; // 0x184
    u8 pad188[0x170];
};

struct JCharData {
    u8 pad00[0x2c];
    JGameChar *game_character; // 0x2c
    u8 pad30[0x18];
};

extern i32 VehicleArea;

struct JObj_4b8080 {
    u8 pad00[0x12];
    u16 facing_angle; // 0x12
    nuvec_s position; // 0x14
    u8 pad20[0x4d];
    u8 b24d; // 0x6d
    u8 pad6e[0x1f62];
    JCharData *character_data; // 0x1fd0
    u8 pad1fd4[0x4];
    f32 velocity_x; // 0x1fd8
    u8 pad1fdc[0x28];
    u32 flags_1fc; // 0x2004
    u8 pad2008[0x154];
    f32 unknown_21c; // 0x215c
    u8 pad2160[0x17a];
    f32 unknown_17c; // 0x22da
    u8 pad22de[0x542];
    f32 unknown_8a8; // 0x2820
    u8 pad2824[0x4];
    f32 unknown_8b0; // 0x2828
    u8 pad282c[0x4];
    f32 unknown_8b8; // 0x2830
    u8 pad2834[0xc4];
    f32 context_timer; // 0x28f8
    u8 pad28fc[0x47];
    u8 character_context; // 0x2943
    u8 pad2944[0x10];
    u8 unknown_15c0; // 0x2954
    u8 pad2955[0x1003];
    JPad *pad; // 0x3958
    u8 pad395c[0x480];
    f32 unknown_1e0; // 0x3ddc
    u8 pad3de0[0x2f0];
    f32 velocity_z; // 0x40d0
};

i32 FUN_0057d010(JObj_4b8080 *object) {
    nuvec_s direction;
    f32 delta;
    f32 threshold;
    f32 delta_x;
    f32 delta_z;
    if (VehicleArea != 0 || (object->flags_1fc & 0x80) == 0) {
        return 0;
    }
    if (object->character_context == 0 && object->context_timer < object->character_data->game_character->jump_duration * 0.5) {
        return 0;
    }
    if (!(object->pad->input_magnitude > 0.0f) && object->velocity_x == 0.0f && object->velocity_z == 0.0f) {
        return 0;
    }
    if ((object->b24d & 2) != 0 || object->unknown_15c0 == 0) {
        return 0;
    }
    if (!(object->unknown_8b8 > NuSinApprox(0x8000)) || !(object->unknown_8b8 < NuSinApprox(0x6000))) {
        return 0;
    }
    delta = object->unknown_17c - object->unknown_21c;
    threshold = object->unknown_1e0 / (f64)0.21f;
    if (!(delta > threshold * (f64)0.035f)) {
        return 0;
    }
    if (object->pad->input_magnitude > 0.0f) {
        NuVecRotateY(&direction, &v001, object->facing_angle);
    } else {
        direction.x = object->velocity_x;
        direction.y = 0.0f;
        direction.z = object->velocity_z;
        NuVecNorm(&direction, &direction);
    }
    delta_x = object->unknown_8b0 - object->position.z;
    delta_z = object->unknown_8a8 - object->position.x;
    return delta_x * direction.z + delta_z * direction.x > 0.0;
}

extern "C" f32 VehicleTurnOrLoopOffset(GameObject_s *o) {
    if (o->character_context == 0x2a) {
        f32 v;
        Unk_GameObject54_24 *in = o->p54->p24;
        if (*(u32 *)((char *)in + 0x14c) & 0x8000) {
            v = NuSinApprox(0x4000 - (i32)((1.0f - o->context_timer / o->context_duration) * -16384.0));
        } else {
            f32 t = 1.0f - o->context_timer / o->context_duration;
            f32 s = NuSinApprox(0x4000 - (i32)(t * -65536.0));
            f32 w = 1.0f - s;
            v = w * 0.5;
        }
        return in->f11c * v * 0.5;
    }
    if (o->character_context == 0x36) {
        f32 t = 1.0f - o->context_timer / o->context_duration;
        f32 s = NuSinApprox(0x4000 - (i32)(t * -65536.0));
        f32 w = 1.0f - s;
        f32 w2 = w * 0.5;
        return w2 * o->p54->p24->f11c;
    }
    return 0.0f;
}

extern "C" f32 VehicleTurnOrLoopOffset(GameObject_s *o);

struct Unk4c5300Fx {
    u8 pad00[0x38];
    f32 f38; // 0x38
    u8 pad3c[0x4];
    f32 f40; // 0x40
    u8 pad44[0x1c];
};

void FUN_0057c3d0(Unk4c5300Fx *fx, f32 sin) {
    fx->f38 = NuACos(sin) * 0.0054931640625;
    fx->f40 = 1.0f;
}

extern "C" int abs(int);
f32 NuSinApprox(i32 angle);
