// from lb1 gameapi/lighting_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

    u8 pad150[0xe8];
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
    u8 pad00[0x54];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x1a0];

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

    u8 pad200[0x4c];
    char b24c; // 0x24c
    u8 pad24d[0xa];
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

    u8 pad484[0x15c];
    nuvec_s light_intensity[3]; // 0x5e0
    nuvec_s light_direction[3]; // 0x604
    nuvec_s light_ambient;      // 0x628
    u8 pad634[0x1e8];
    nuvec_s old_light_ambient;      // 0x81c
    nuvec_s old_light_intensity[3]; // 0x828
    nuvec_s old_light_direction[3]; // 0x84c
    u8 pad870[0x174];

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

    u8 pad9e8[0x824];
    f32 f120c; // 0x120c
    u8 pad1210[0x50];
    f32 f1260; // 0x1260
    u8 pad1264[0xa8];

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

    u8 pad141c[0x118];
    f32 f1534; // 0x1534
    u8 pad1538[0x920];
    f32 flicker_time; // 0x1e58
    u8 pad1e5c[0x76];
    u8 hitpoints;  // 0x1ed2
    i8 current_hp; // 0x1ed3
    u8 pad1ed4[0x80];
    u8 pad_1f54[0x37c];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct nulight_s;

struct PcGlobalLightingState {
    // size 0x54
    NUVEC ambient;
    NUVEC direction[3]; // 0xc
    NUVEC intensity[3]; // 0x30
};

typedef struct nuvec4_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} NUVEC4;

float NuFmod(float a, float b);

static f32 FUN_0083c190(i32 angle) {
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
    return FUN_0083c190(angle + 0x4000);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

static void NuVec4NormInline(f32 *out, f32 *v) {
    NuVecNorm((struct nuvec_s *)out, (struct nuvec_s *)v);
    out[3] = 1.0f;
}

struct nuvec4_s;

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);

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
extern nulight_s *PCShadowCurrentLight;
extern f32 FRAMETIME;
static f32 FUN_0083c190(i32 angle);
static f32 NuCosApprox(i32 angle);
extern f32 g_unk00eca720;
extern i32 g_unk00eca77c;
extern i32 g_unk00eca780;
extern f32 g_unk00eca784;
extern f32 g_unk00eca788;
extern f32 g_unk00eca78c;
extern f32 g_unk00eca7a8;
extern f32 g_unk00eca7ac;
extern f32 g_unk00eca7b0;
extern f32 g_unk0105be64;
extern f32 g_unk0105be68;
extern f32 g_unk0105be6c;
extern i32 (*g_unk0105be70)(GameObject_s *);

void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);

void NuRndrSetAmbientLightPS(NUVEC *colour);
extern PcGlobalLightingState PCGlobalLightingState;

static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0, NUVEC *direction1, NUVEC *colour1, NUVEC *direction2, NUVEC *colour2) {
    PCGlobalLightingState.direction[0] = *direction0;
    PCGlobalLightingState.direction[1] = *direction1;
    PCGlobalLightingState.direction[2] = *direction2;
    PCGlobalLightingState.intensity[0] = *colour0;
    PCGlobalLightingState.intensity[1] = *colour1;
    PCGlobalLightingState.intensity[2] = *colour2;
    NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1, direction2, colour2);
}

static i32 LightingSetAmbientLight(NUVEC *ambient);

static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity);

static i32 LightingSetAmbientLight(NUVEC *ambient) {
    PCGlobalLightingState.ambient = *ambient;
    return ((i32(*)(const NUVEC *))NuRndrSetAmbientLightPS)(ambient);
}

extern i32 lb1_var_029f1bfc;
extern NUVEC lb1_var_029f1bdc;
extern i32 lb1_var_029f1be8;
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);
extern NUVEC4 lb1_var_029f1bec;

static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != NULL) {
        lb1_var_029f1bdc = *direction;
        lb1_var_029f1be8 = 0;
    } else {
        lb1_var_029f1be8 = 1;
    }
    if (intensity != NULL) {
        lb1_var_029f1bec = *intensity;
        lb1_var_029f1bfc = 1;
    } else {
        lb1_var_029f1bfc = 0;
    }
    return NuRndrSetSpecularLightPS(direction, intensity);
}

static void FUN_0063dad0(NUVEC *direction, NUVEC4 *intensity) {
    LightingSetSpecularLight(direction, intensity);
}

static void NuVec4NormInline(f32 *out, f32 *v);

void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1, NUVEC *direction1, NUVEC *colour2, NUVEC *direction2, NUVEC *ambient);

static void FUN_0063dad0(NUVEC *direction, NUVEC4 *intensity);
void SetZeroLights(void);

struct ShadowLightView {
    u8 pad00[0x20];
    char flag; // 0x4
};

struct ShadowModeView {
    u8 pad00[0x130];
    int mode; // 0x130
};

struct ShadowObjView {
    u8 pad00[0x130];
    ShadowModeView *info; // 0x130
};

struct GameObject_s;

struct LgoObj {
    u8 pad00[0x1410];
    u32 flags; // 0x1410
};

struct WORLDINFO_s;
void LightGameObject(LgoObj *object, void *set);

struct Unk63e9b0Owner {
    GameObject_s *owner;
};

i32 qrand(void);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

extern "C" void FUN_0083c9b0(Unk63e9b0Owner *object) {
    GameObject_s *owner = object->owner;
    nuvec_s ambient;
    nuvec_s intensity[3];
    nuvec_s direction[3];
    f32 red;
    f32 green;
    f32 blue;
    i32 index;
    if (Cheats_CheckFlags(1) != 0) {
        SetZeroLights();
        return;
    }
    if (owner->b257 != 0) {
        SetLights(&owner->light_intensity[0], &owner->light_direction[0], &owner->light_intensity[1], &owner->light_direction[1],
                  &owner->light_intensity[2], &owner->light_direction[2], &owner->light_ambient);
        return;
    }
    red = green = blue = 1.0f;
    ambient = owner->old_light_ambient;
    intensity[0] = owner->old_light_intensity[0];
    direction[0] = owner->old_light_direction[0];
    intensity[1] = owner->old_light_intensity[1];
    direction[1] = owner->old_light_direction[1];
    intensity[2] = owner->old_light_intensity[2];
    direction[2] = owner->old_light_direction[2];
    if (g_unk00eca7a8 == 1.0f && g_unk00eca7ac == 1.0f && g_unk00eca7b0 == 1.0f) {
        if (owner->flicker_time > 0.0f) {
            f32 flash = (f32)(owner->flicker_time / (f64)0.4f);
            if (owner->p54->p24->flags144 & 0x10000000) {
                flash = (f32)(flash + 1.0);
                red = flash;
                green = flash;
                blue = flash;
            } else {
                red = (f32)(((f64)g_unk00eca784 - 1.0) * flash + 1.0);
                green = (f32)(((f64)g_unk0105be64 - 1.0) * flash + 1.0);
                blue = (f32)(((f64)g_unk0105be68 - 1.0) * flash + 1.0);
            }
        } else if (g_unk00eca780 != 0 && (owner->b1fc & 0x80) && owner->f120c > 0.0f &&
                   (owner->f120c >= 2.0f || (f64)NuFmod(owner->f120c, 0.4f) >= (f64)0.2f)) {
            if (owner->b24c == 1) {
                red = 1.7f;
                green = 2.0f;
                blue = 1.4f;
            } else {
                red = 1.4f;
                green = 1.85f;
                blue = 2.0f;
            }
        } else if ((owner->p54->p24->flags13c & 0x8000) && !(owner->b1fc & 0x80)) {
            red = 1.4f;
            green = 1.85f;
            blue = 2.0f;
        } else if (g_unk0105be70 != NULL && g_unk0105be70(owner) != 0) {
            f32 flicker = qrand() < 0x8000 ? 1.0f : 0.25f;
            if (owner->p54->p24->flags144 & 0x10000000) {
                blue = flicker + flicker;
                red = green = blue;
            } else {
                red = g_unk0105be6c * flicker;
                green = g_unk00eca788 * flicker;
                blue = g_unk00eca78c * flicker;
            }
        } else if (owner->f1260 > 0.0f) {
            i32 angle = (i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0);
            red = green = blue = (f32)(FUN_0083c190(angle) * (owner->f1260 * 0.5) + 1.0);
        } else if (g_unk00eca77c != 0 && (owner->b1fc & 0x80) && owner->current_hp == 1 && owner->hitpoints > 1 &&
                   owner->flicker_time < -0.5f) {
            f32 flash = (f32)((1.0 - NuCosApprox(-(i32)(((1.0f - -owner->flicker_time) + (1.0f - -owner->flicker_time)) * -65536.0))) *
                              0.5 * (f64)0.333f);
            red = (f32)(((f64)g_unk00eca784 - 1.0) * flash + 1.0);
            green = (f32)(((f64)g_unk0105be64 - 1.0) * flash + 1.0);
            blue = (f32)(((f64)g_unk0105be68 - 1.0) * flash + 1.0);
        } else if (owner->f1534 > 0.0f && owner->b24c != -1) {
            u16 angle = (u16)(NuFmod((f32)(2.5 - owner->f1534), 0.5f) * 2.0f * 65536.0);
            red = green = blue = (f32)(FUN_0083c190(angle) + 1.0);
        }
    } else {
        red = g_unk00eca7a8;
        green = g_unk00eca7ac;
        blue = g_unk00eca7b0;
        g_unk00eca7a8 = g_unk00eca7ac = g_unk00eca7b0 = 1.0f;
    }
    if (owner->p54->p24->flags13c & 0x8000) {
        red *= g_unk00eca720;
        if (red > 2.0f) {
            red = 2.0f;
        }
        green *= g_unk00eca720;
        if (green > 2.0f) {
            green = 2.0f;
        }
        blue *= g_unk00eca720;
        if (blue > 2.0f) {
            blue = 2.0f;
        }
    }
    if (red != 1.0f) {
        ambient.x *= red;
        for (index = 0; index < 3; ++index) {
            intensity[index].x *= red;
        }
    }
    if (green != 1.0f) {
        ambient.y *= green;
        for (index = 0; index < 3; ++index) {
            intensity[index].y *= green;
        }
    }
    if (blue != 1.0f) {
        ambient.z *= blue;
        for (index = 0; index < 3; ++index) {
            intensity[index].z *= blue;
        }
    }
    ZeroLightSetupPrivate(&direction[0], &intensity[0], &direction[1], &intensity[1], &direction[2], &intensity[2]);
    LightingSetAmbientLight(&ambient);
}

void ShadowLightSetFlag(ShadowObjView *obj) {
    switch (obj->info->mode) {
        case 0: {
            ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
            if (l != NULL) {
                l->flag = 1;
            }
            break;
        }
        case 2: {
            ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
            if (l != NULL) {
                l->flag = 0;
            }
            break;
        }
    }
}

struct RtlWorldView {
    u8 pad00[0x33c];
    char *entries; // 0x33c
    u8 pad340[0x27b8];
};

extern "C" i32 rtlFindByUserId(char *entries, u32 user_id);

char *RtlFindEntryByUserId(u32 user_id) {
    char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
    i32 idx = rtlFindByUserId(((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, user_id);
    if (idx == -1) {
        return 0;
    }
    return entries + idx * 0xd0 + 16;
}

struct Unk63fd30Data {
    u8 pad00[0x68];
    i32 count; // 0x68
};

struct Unk63fd30Owner {
    u8 pad00[0x348];
    char *data; // 0x348
    u8 pad34c[0x27b8];
};

void FUN_0083d5e0(Unk63fd30Owner *owner) {
    if (owner->data != 0) {
        i32 i;
        for (i = 0; i < ((Unk63fd30Data *)owner->data)->count; i++) {
            char *light = 0;
            if (owner->data[i + 0x64] != 0) {
                i32 id = owner->data[i + 0x64];
                char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
                i32 idx = rtlFindByUserId(((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, id);
                if (idx != -1) {
                    light = entries + idx * 0xd0 + 4;
                    if (light != 0) {
                        *(nuvec_s *)(light + 0x24) = *(nuvec_s *)(owner->data + i * 12 + 0x30);
                        *(nuvec_s *)(light + 0x18) = *(nuvec_s *)(owner->data + i * 12);
                        if (owner->data[i + 0x60] != 0) {
                            light[0x59] |= 1;
                        } else {
                            light[0x59] &= ~1;
                        }
                    }
                }
            }
        }
        memset(owner->data, 0, 0x6c);
    }
}

void FUN_009b6390(struct RtlUpdView *view, f32 v);

void FUN_0083e150(void *set) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        FUN_0063dad0(0, 0);
        NuVec4NormInline(0, 0);
    }
    FUN_009b6390((struct RtlUpdView *)set, FRAMETIME);
    GameObject_s *object = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x2000)) {
            ((LgoObj *)object)->flags |= 0x800;
            LightGameObject((LgoObj *)object, set);
        }
    }
}
