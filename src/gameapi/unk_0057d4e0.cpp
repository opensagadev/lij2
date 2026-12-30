// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct Unk426f80Obj;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;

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

    u8 pad9e8[0x924];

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

    u8 pad141c[0x22c];
};

typedef struct CHEAT_s {
    u8 pad00[0x10];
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
typedef struct nuvec_s NUVEC;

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

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
extern CHEAT_s g_unk00dfb180[71];
struct JPad;
struct JGameChar;
struct JCharData;
struct JObj;

struct JPad {
    u8 pad00[0x28];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2c];
};

struct JGameChar {
    u8 pad00[0xc4];
    f32 jump_duration; // 0xc4
    u8 padc8[0x170];
};

struct JCharData {
    u8 pad00[0x24];
    JGameChar *game_character; // 0x24
    u8 pad28[0x18];
};

struct JObj {
    u8 pad00[0x54];
    JCharData *character_data; // 0x54
    u8 pad58[0x2];
    u16 facing_angle; // 0x5a
    nuvec_s position; // 0x5c
    f32 velocity_x;   // 0x68
    u8 pad6c[0x4];
    f32 velocity_z; // 0x70
    u8 pad74[0x108];
    f32 unknown_17c; // 0x17c
    u8 pad180[0x60];
    f32 unknown_1e0; // 0x1e0
    u8 pad1e4[0x18];
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x1c];
    f32 unknown_21c; // 0x21c
    u8 pad220[0x2d];
    u8 b24d; // 0x24d
    u8 pad24e[0x65a];
    f32 unknown_8a8; // 0x8a8
    u8 pad8ac[0x4];
    f32 unknown_8b0; // 0x8b0
    u8 pad8b4[0x4];
    f32 unknown_8b8; // 0x8b8
    u8 pad8bc[0xd0];
    f32 context_timer; // 0x98c
    u8 pad990[0x4b];
    u8 character_context; // 0x9db
    u8 pad9dc[0x750];
    JPad *pad; // 0x112c
    u8 pad1130[0x490];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1[0x87];
};

static f32 NuSinApprox(i32 angle);
extern i32 VehicleArea;
extern nuvec_s v001;

static i32 FUN_0057d010(JObj *object) {
    nuvec_s direction;
    f32 delta;
    f32 threshold;
    f32 delta_x;
    f32 delta_z;
    if (VehicleArea != 0 || (object->flags_1fc & 0x80) == 0 || object->character_context == 0x33) {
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

extern "C" f32 GetHoverPosY(GameObject_s *object);
extern f32 FRAMETIME;
void FUN_005745a0(GameObject_s *go, i32 reset);
struct Unk426f80Obj;
i32 qrand(void);
i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C" i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00465310(Unk426f80Obj *obj);
static i32 FUN_0057d010(JObj *object);
extern struct FadeSystemIndy *g_unk0105b7ec;

struct Unk4b8eb0Bits {
    u32 low : 25;     // 0x0
    u32 airborne : 1; // 0x0
    u32 high : 6;     // 0x0
};

void FUN_0057d4e0(GameObject_s *go) {
    char *o = (char *)go;
    *(u32 *)(o + 0x1a40) &= 0xe0ffffef;
    *(u32 *)(o + 0x1a40) &= 0xfbfd7e3f;
    *(u32 *)(o + 0x1414) &= 0x7fffffff;
    *(u8 *)(o + 0x1a5d) = 0xff;
    *(u8 *)(o + 0x1a5e) = 0xff;
    *(u8 *)(o + 0x1a5f) = 0xff;
    *(u8 *)(o + 0x1a5a) = 0;
    *(u8 *)(o + 0x1a5c) = 0xff;
    FUN_005745a0(go, 0);
    if ((*(u8 *)(o + 0x1414) & 0x40) == 0) {
        return;
    }
    *(u32 *)(o + 0x1a40) &= 0xffdfffff;
    *(f32 *)(o + 0x16e4) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    *(f32 *)(o + 0x16e8) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    *(f32 *)(o + 0x16ec) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    *(u32 *)(o + 0x1a40) &= 0xfffffffb;
    *(void **)(o + 0x11a8) = NULL;
    *(void **)(o + 0x11a0) = NULL;
    *(void **)(o + 0x11a4) = NULL;
    *(void **)(o + 0x1138) = NULL;
    if (*(u8 *)(o + 0x9db) != 0xa) {
        *(u32 *)(o + 0x1a40) &= 0xffffefff;
    }
    *(u32 *)(o + 0x1a40) &= 0xffefbfff;
    *(f32 *)(o + 0x1868) = 0.0f;
    *(u8 *)(o + 0x1a52) = 1;
    *(void **)(o + 0xb68) = NULL;
    *(u16 *)(o + 0x4a) = 0xffff;
    if ((*(u32 *)(*(char **)(o + 0x1fd0) + 4) & 0x8040) == 0) {
        *(u8 *)(o + 0x131c) = 0;
    }
    *(u32 *)(o + 0x1a40) &= 0xfffffffd;
    if (*(i32 *)(o + 0x1908) != -1) {
        rtlDynamicEnable(*(i32 *)(o + 0x1908), 0);
    }
    *(u32 *)(o + 0x1a40) &= 0xfff757ff;
    *(u8 *)(o + 0x15c5) = 0;
    ((Unk4b8eb0Bits *)(o + 0x1a40))->airborne = *(f32 *)(o + 0x18d8) > 0.0f;
    if (*(u8 *)(o + 0x9db) == 0x33) {
        *(f32 *)(o + 0x17e4) = 0.0f;
    } else if (*(u8 *)(o + 0x24d) != 0) {
        *(f32 *)(o + 0x17e4) = 0.2f;
    } else if (*(f32 *)(o + 0x17e4) > 0.0f) {
        *(f32 *)(o + 0x17e4) -= FRAMETIME;
    }
    if ((*(u8 *)(o + 0x1fc) & 0x80) != 0 && FUN_0057d010((JObj *)o) != 0) {
        *(f32 *)(o + 0x1e80) = 0.1f;
    } else if (*(f32 *)(o + 0x1e80) > 0.0f) {
        *(f32 *)(o + 0x1e80) -= FRAMETIME;
    }
    GameObjectNearFloor(go, 1.0f, (f32 *)(o + 0x1874));
    *(f32 *)(o + 0x188c) = GetHoverPosY((GameObject_s *)o);
    for (i32 i = 0; i < 4; i++) {
        *(u8 *)(o + 0x1330 + i) = 0xff;
        if (*(u8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + i + 0x2f8) != 0xff) {
            if (*(u8 *)(o + 0x6c) != 0xff && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
                *(u8 *)(o + 0x1a6c + i) = 0;
            } else if (*(u8 *)(o + 0x6c) != 0xff && FUN_00465310((Unk426f80Obj *)go)) {
                *(u8 *)(o + 0x1a6c + i) = 3;
            } else {
                *(u8 *)(o + 0x1a6c + i) = *(u8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + i + 0x2f8);
            }
        } else {
            *(u8 *)(o + 0x1a6c + i) = 0xff;
        }
    }
    if ((*(u32 *)(*(char **)(o + 0x1730) + 4) & (*(u32 *)&g_unk0105b7ec)) != 0) {
        *(f32 *)(o + 0x18c4) += FRAMETIME;
        *(u32 *)(o + 0x1a40) &= 0xfd7fffff;
    } else {
        if (*(f32 *)(o + 0x18c4) > 0.0f && *(f32 *)(o + 0x18c4) < 0.25f) {
            *(u32 *)(o + 0x1a40) |= 0x8000;
        }
        *(u32 *)(o + 0x1a40) &= 0xfd7fffff;
        *(f32 *)(o + 0x18c4) = 0.0f;
    }
}

extern i32 Cheat_IsOn(CHEAT_s *cheat);
f32 NuSinApprox(i32 angle);
