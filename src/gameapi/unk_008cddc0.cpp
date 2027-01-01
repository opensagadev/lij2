// from lb1 gameapi/unk_005e23d0.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdio.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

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

struct nuvec_s;
struct numtx_s;

float NuRandFloat(void);

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct climb_slot_s {
    u8 pad00[0x1c];
    u32 flags; // 0x1c
} CLIMB_SLOT;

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

typedef struct numtx_s NUMTX;

typedef struct nulisthdr_s {
    u8 pad00[0x8];
} NULISTHDR;

typedef struct CHEAT_s {
    u8 pad00[0x8];
    u64 flags; // 0x8
} CHEAT_s;

extern i32 CUTSTOPGAME;
extern i32 g_unk0096049c;

struct Unk_GameObject1144 {
    u8 pad00[0x18];

    union {
        i32 flags14; // 0x14
        u8 b14;      // 0x14 low byte

        struct {
            u32 : 7;
            u32 b14_7 : 1; // 0x14 bit 7
        };
    };

    u8 pad1c[0x34];
};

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

    u8 pad50[0x1d];
    i8 ground_flags; // 0x6d
    u8 pad6e[0x246];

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

    u8 pad2b8[0x46c];
    nuvec_s contact_normal; // 0x724
    i8 contact_material[4]; // 0x730
    u8 pad734[0x90];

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

    u8 pad7e8[0x1c];
    f32 context_timer; // 0x804
    u8 pad808[0x8];
    f32 context_duration; // 0x810
    u8 pad814[0x2c];
    u16 saved_pitch; // 0x840
    u8 pad842[0x6];
    i16 context_animation; // 0x848
    u8 pad84a[0xa];
    i16 character_context; // 0x854
    u8 b9dd;               // 0x856
    u8 pad857[0x5];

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

    u8 pad860[0x124];
    nulisthdr_s items; // 0x984
    u8 pad98c[0xda4];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x18];
    struct Unk_GameObject1144 *p1144;
    u8 pad1750[0x2ec];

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

    u8 pad1d04[0x184];
    void *p1578; // 0x1e88
    u8 pad1e8c[0x54];
    u8 contact_count; // 0x1ee0
    u8 pad1ee1[0xf7];
    nuvec_s velocity; // 0x1fd8
    u8 pad1fe4[0xc];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x18b];
    i8 b250; // 0x2187
};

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

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
extern f32 g_unk00ecf594;
extern f32 g_unk00ecf5a4;
extern f32 g_unk00ecf5a8;
extern f32 g_unk00ecf5ac;
extern i32 (*ClimbCheckFn)(char *);

struct ClimbInfo_s {
    u8 pad00[0x28];
    f32 f28; // 0x28
};

struct ClimbObj_s {
    u8 pad00[0x112c];
    ClimbInfo_s *info; // 0x112c
};

extern "C" i16 LEGOACT_MAGNET_WALK_METAL;
extern i32 g_unk00ec6e30;
extern u32 g_unk00ec63c0;
extern f32 FRAMETIME;
f32 AnimSpeedZ(struct CHARACTERMODEL_s *model, i32 animation);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 ClimbType_Allowed(void *obj, u32 type);
extern "C" void Climb_SetMagnetAction(ClimbObj_s *obj);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

struct Unk5e2de0P138 {
    u8 pad00[0x8];
    i32 *effects; // 0x8
};

struct Unk5e2de0A {
    u8 pad00[0x138];
    Unk5e2de0P138 *p138; // 0x138
};

struct Unk5e2de0B {
    u8 pad00[0x50];
    i32 *flags; // 0x50
    u8 pad54[0xb74];
    f32 pos[20][16]; // 0xbc8
};

void FUN_008cc530(Unk5e2de0A *a, Unk5e2de0B *b, f32 rate);

struct Unk5e2e90World {
    u8 pad00[0x138];
    Unk5e2de0P138 *p138; // 0x138
    u8 pad13c[0x46e4];
    i32 count; // 0x4820
};

extern i32 lb1_var_0096664c;
extern i32 g_unk01060610;
void FUN_008cd830(Unk5e2e90World *w);

struct Unk5e3410Ent {
    u8 pad00[0x4c];
    nuvec_s *pts; // 0x4c
    i32 n;        // 0x50
};

struct Unk5e30f0World {
    u8 pad00[0x3320];
    i32 count; // 0x3320
    u8 pad3324[0xb80];
    Unk5e3410Ent *tbl; // 0x3ea4
    i32 tblcount;      // 0x3ea8
    u8 pad3eac[0x1500];
};

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *tmp);
f32 NuFmax(f32 a, f32 b);
f32 NuFmin(f32 a, f32 b);
void ConstantRumble(GameObject_s *obj, f32 a, f32 b);
extern GameObject_s *Player[8];

void FUN_008cddc0(Unk5e30f0World *w) {
    f32 rate = FRAMETIME / (1.0f / 60.0f);
    nuvec_s tmp;
    if (CUTSTOPGAME != 0) {
        return;
    }
    FUN_008cd830((Unk5e2e90World *)w);
    if (w->tblcount == 0) {
        return;
    }
    for (i32 i = 0; i < w->tblcount; i++) {
        if (NuRandFloat() < w->tbl[i].n * (1.0f / 128.0f) * 0.8f * rate) {
            i32 k = (i32)(NuRandFloat() * w->tbl[i].n);
            AddVariableShotDebrisEffectTimed1(((Unk5e2e90World *)w)->p138->effects[lb1_var_0096664c * 5], (nuvec_s *)&w->tbl[i].pts[k],
                                              0x35, FRAMETIME, 0, 0, 0);
        }
    }
    for (i32 j = 0; j < 8; j++) {
        if (((char *)Player[j]) != 0 && (*(u8 *)(((char *)Player[j]) + 0x1fc) & 0x1ff0) != 0 &&
            *(i8 *)(((char *)Player[j]) + 0x9db) != g_unk00ec6e30 && (*(i32(*(*))(char *)) & ClimbCheckFn) != 0 &&
            (*(i32(*(*))(char *)) & ClimbCheckFn)((char *)Player[j]) != 0) {
            f32 best = 1000000000.0f;
            for (i32 i = 0; i < w->tblcount; i++) {
                f32 d = NuVecDist(w->tbl[i].pts, (nuvec_s *)(((char *)Player[j]) + 0x1ff0), &tmp);
                if (d < best) {
                    best = d;
                }
                if (w->tbl[i].n != 1) {
                    d = NuVecDist(&w->tbl[i].pts[w->tbl[i].n - 1], (nuvec_s *)(((char *)Player[j]) + 0x1ff0), &tmp);
                    if (d < best) {
                        best = d;
                    }
                }
            }
            if (best < g_unk00ecf5a4) {
                if (best <= 0.0f) {
                    best = 0.0001f;
                }
                FUN_008cc530((Unk5e2de0A *)w, (Unk5e2de0B *)Player[j], NuFmin(0.2f, NuFmax(0.05f / best, 0.001f)));
                if (best < g_unk00ecf5a8) {
                    ConstantRumble((GameObject_s *)Player[j], (1.0f - best / g_unk00ecf5a8) * g_unk00ecf5ac, 0.0f);
                }
            }
        }
    }
}

void FUN_008cc640(char *obj, nuvec_s *vec);
extern i16 g_unk00ec7b70;
extern i16 g_unk00ec7b74;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GameObject_s;

void *FUN_008eef10(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt, i32 mode, void **outEntry);

struct Unk5e4790Hit {
    u8 pad00[0x8];
    nuvec_s *verts; // 0x8
};

struct Unk5e4790Obj {
    u8 pad00[0x90];
    u16 angle; // 0x90
    u8 pad92[0x7b6];
    i16 anim; // 0x848
    u8 pad84a[0xc];
    u8 b9dd; // 0x856
    u8 pad857[0xed9];
    ClimbInfo_s *info; // 0x1730
    u8 pad1734[0x610];
    nuvec_s vel; // 0x1d44
    u8 pad1d50[0x13c];
    Unk5e4790Hit **surf; // 0x1e8c
    u8 pad1e90[0x13c];
    void *model; // 0x1fcc
    u8 pad1fd0[0x20];
    nuvec_s pos; // 0x2000
};

struct Unk5e4790Anims {
    u8 pad00[0xc];
    i32 *slots; // 0xc
};

f32 FUN_008eec60(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c, f32 *d, f32 *e);

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s lb1_var_00936f10[71];
extern i32 lb1_var_00960b04;
extern i16 g_unk00ec7b68;
extern i16 g_unk00ec7b78;
extern i16 g_unk00ec7b7c;
extern i32 g_unk00ec6e34;
extern i16 g_unk00ec7b64;

// from lij1 gameapi/unk_005c6510.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
typedef i32 NUANG;
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
typedef i32 NUANG;
struct nuvec_s;
extern u32 g_unk0105d350;
extern u32 g_unk00ecb728;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);
extern "C" i32 NewRayCastGetImpactTerrainType(void);

i32 FUN_008ce070(char *obj, i32 type) {
    nuvec_s a;
    nuvec_s b;
    a.x = *(f32 *)(obj + 0x5c);
    a.y = *(f32 *)(obj + 0x60) + *(f32 *)(obj + 0x148c) * *(f32 *)(obj + 0xa8);
    a.z = *(f32 *)(obj + 0x64);
    b.y = b.x = 0.0f;
    b.z = (f32)((f64)0.05f + *(f32 *)(obj + 0x1dc));
    NuVecRotateY(&b, &b, *(u16 *)(obj + 0x5a));
    if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0, 0x5f | (g_unk00ecb728 | g_unk0105d350)) && NewRayCastGetImpactTerrainType() == type) {
        return 1;
    }
    return 0;
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void FUN_008ceeb0(GameObject_s *o) {
    if (g_unk00ec6e34 == -1) {
        return;
    }
    if (o->character_context == g_unk00ec6e34) {
        if ((o->p112c->buttons_pressed & g_unk00ec63c0) != 0) {
            o->velocity.y = 0.0f;
            o->character_context = -1;
            return;
        }
        if ((u8)o->ground_flags != 0) {
            o->character_context = -1;
            return;
        }
        if ((u8)o->b250 != o->b9dd) {
            o->velocity.y = 0.0f;
            o->character_context = -1;
            return;
        }
        if (o->b9dd == 5 && o->p1144 != 0 && (o->p1144->b14 & 0x40) != 0) {
            o->saved_pitch = 0;
            Climb_SetMagnetAction((ClimbObj_s *)o);
            FUN_008cc640((char *)o, &o->v964);
            return;
        }
        if (((ClimbInfo_s *)o->p112c)->f28 > 0.0f && g_unk00ec7b68 != -1) {
            o->context_animation = g_unk00ec7b68;
        } else {
            o->context_animation = g_unk00ec7b64;
        }
        if (o->contact_count != 0 && (u8)o->contact_material[0] == o->b9dd) {
            o->context_duration = 0.25f;
            o->external_force = o->contact_normal;
            return;
        }
        o->context_duration -= FRAMETIME;
        if (o->context_duration <= 0.0f) {
            o->character_context = -1;
        }
        return;
    }
    if ((u8)o->ground_flags != 0 || o->contact_count == 0 || !ClimbType_Allowed(o, (i8)o->contact_material[0]) ||
        !(o->contact_normal.y < -NuSinApprox(0x6000))) {
        return;
    }
    if (o->character_context != -1 && !(g_unk00ec6e30 != -1 && o->character_context == g_unk00ec6e30) &&
        !(g_unk0096049c != -1 && o->character_context == g_unk0096049c && o->context_timer >= 0.1f)) {
        return;
    }
    o->character_context = g_unk00ec6e34;
    o->context_duration = 0.25f;
    o->context_animation = g_unk00ec7b64;
    o->b9dd = o->contact_material[0];
    o->external_force = o->contact_normal;
    f32 dist;
    void *entry;
    if (FUN_008eef10((char *)WORLD, &o->collision_position, &dist, 0, g_unk01060610, &entry) != 0 && dist < 0.2f) {
        o->p1578 = entry;
    }
}

i32 FUN_008cf160(Unk5e4790Obj *o) {
    f32 speed;
    nuvec_s hit;
    nuvec_s d;
    nuvec_s e;
    i32 i0;
    i32 i1;
    if (o->info->f28 > 0.0f) {
        if (g_unk00ec7b68 == -1 ||
            (o->anim != g_unk00ec7b70 && o->anim != g_unk00ec7b74 && o->anim != g_unk00ec7b78 && o->anim != g_unk00ec7b7c &&
             o->anim != LEGOACT_MAGNET_WALK_METAL) ||
            ((Unk5e4790Anims *)o->model)->slots[o->anim] == 0) {
            speed = 0.3f;
        } else {
            speed = AnimSpeedZ((struct CHARACTERMODEL_s *)o->model, o->anim);
            if (speed < 0.25f) {
                speed = 0.25f;
            }
        }
        if (Cheat_IsOn(&lb1_var_00936f10[lb1_var_00960b04]) && o->b9dd == 5) {
            speed = g_unk00ecf594 * speed;
        }
        o->vel.x = NuSinApprox(o->angle) * speed;
        o->vel.z = NuCosApprox(o->angle) * speed;
        if (o->surf != 0) {
            FUN_008eec60(*o->surf, &o->pos, &hit, &i0, &i1, 0, 0, 0);
            NuVecSub(&d, &hit, &o->pos);
            NuVecScale(&d, &d, 3.0f);
            NuVecAdd(&o->vel, &o->vel, &d);
            nuvec_s *v = (nuvec_s *)(*o->surf)->verts;
            NuVecSub(&e, v + i0, v + i1);
            o->vel.x = NuSinApprox(o->angle) * speed + o->vel.x;
            o->vel.z = NuCosApprox(o->angle) * speed + o->vel.z;
        }
    } else {
        o->vel.z = 0.0f;
        o->vel.x = 0.0f;
    }
    o->vel.y = 0.5f;
    return 1;
}

void ClimbObject_FindNormal(climb_slot_s *object);

struct Unk5e4b30Buf {
    char *data; // 0x0
    u16 count;  // 0x4
    u16 cap;    // 0x6
};

struct Unk5e4b30Item {
    u8 pad00[0x12];
    u16 count; // 0x12
    u8 pad14[0x6c];
    u32 *entries; // 0x80
};

struct Unk5e4b30List {
    u8 n; // 0x0
    u8 pad01[0x3];
    Unk5e4b30Item **items; // 0x4
};

struct Unk5e4b30Sys {
    u8 pad00[0x224];
    Unk5e4b30List *list; // 0x224
};

struct Unk5e4b30World {
    u8 pad00[0x440];
    Unk5e4b30Sys *sys; // 0x440
    u8 pad444[0x1b90];
    Unk5e4b30Buf *buf; // 0x1fd4
    u8 pad1fd8[0x27b8];
};

extern u32 g_unk01059abc;
extern u32 g_unk01059ac0;

void FUN_008cf440(Unk5e4b30World *w) {
    if (w && w->sys && w->sys->list && w->buf) {
        w->buf->count = 0;
        memset(w->buf->data, 0, w->buf->cap << 5);
        for (i32 i = 0; i < w->sys->list->n; i++) {
            Unk5e4b30Item *it = w->sys->list->items[i];
            if (it) {
                u32 *e = it->entries;
                for (i32 j = 0; j < it->count; j++, e += 10) {
                    if (w->buf->count < w->buf->cap && ((g_unk01059abc | g_unk01059ac0) & (e[1] | e[0]))) {
                        char *slot = w->buf->data + (w->buf->count << 5);
                        w->buf->count++;
                        *(u32 **)(slot + 0x14) = e;
                        *(Unk5e4b30Item **)(slot + 0x18) = it;
                        ClimbObject_FindNormal((climb_slot_s *)slot);
                    }
                }
            }
        }
    }
}
