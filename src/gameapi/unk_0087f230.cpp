// from lb1 gameapi/gizdig_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct APIDEBRISSYS_s;
struct Unk63ca10Info;
struct Unk63ca10Model;
struct Unk63ca10Pad;
struct Unk63ca10Target;
struct partdebrissys_s;
struct APIDEBRISSYS_s;
struct partdebrissys_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s {
    u8 pad00[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x174];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0x14];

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

    u8 pad484[0x538];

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

    u8 pad9c0[0x1b];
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

    u8 pad141c[0xb34];
    struct GIZDIG_s *dig; // 0x1f50
    u8 pad1f54[0x28];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern WORLDINFO_s *WORLD;

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

struct GIZDIG_s {
    u8 pad00[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[0x2c];
    f32 f48; // 0x48
    u8 pad4c[0x50];

    union {
        u32 flags; // 0x9c

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
        };
    };
};

extern nuvec_s g_unk00ecb66c;
extern f32 g_unk0105d2f0;
extern i32 g_unk00ec6e6c;
struct GameObject_s;
extern GameObject_s *player;

i32 GizDig_GameObjUsingdig(GameObject_s *obj, GIZDIG_s *dig) {
    if (dig != NULL && obj != NULL && *(i16 *)((u8 *)obj + 0x854) == g_unk00ec6e6c && obj->dig == dig) {
        return 1;
    }
    return 0;
}

struct DigPlayerData {
    u8 pad00[0x104];
    i16 mode; // 0x104
    u8 pad106[0x2];
};

struct DigObjView {
    u8 pad00[0x4c];
    u8 flags; // 0x4c
    u8 pad4d[0x7e3];
    DigPlayerData *player; // 0x830
    u8 pad834[0x18c];
};

i32 Player_HasFastDig(GameObject_s *object);
i32 Player_HasFastMech(GameObject_s *object);

f32 GizDig_GetSpeed(DigObjView *obj) {
    if ((obj->flags & 0x80) && Player_HasFastDig((GameObject_s *)obj) && obj->player->mode == 0) {
        return 3.0f;
    }
    if ((obj->flags & 0x80) && Player_HasFastMech((GameObject_s *)obj) && obj->player->mode == 1) {
        return 3.0f;
    }
    return g_unk0105d2f0 + 1.0;
}

struct Unk63c990World {
    u8 pad00[0x138];
    void *debris;      // 0x138
    void *part_debris; // 0x13c
};

struct Unk63ca10Obj {
    u8 pad00[0x1a];
    u8 f1fc; // 0x1a
    u8 pad1b[0x49];
    u16 angle; // 0x64
    u8 pad66[0x7];
    u8 b24d; // 0x6d
    u8 pad6e[0x796];
    f32 f98c; // 0x804
    u8 pad808[0x28];
    Unk63ca10Target *target; // 0x830
    u8 pad834[0x8];
    i32 d9c4; // 0x83c
    u8 pad840[0x8];
    i16 s9d0; // 0x848
    u8 pad84a[0x7];
    u8 b9d9; // 0x851
    u8 b9da; // 0x852
    i8 b9db; // 0x853
    u8 pad854[0x8];
    u32 d9e4; // 0x85c
    u8 pad860[0x174];
    i32 db64; // 0x9d4
    u8 pad9d8[0x1a];
    u8 bb82; // 0x9f2
    u8 pad9f3[0xd3d];
    Unk63ca10Pad *pad; // 0x1730
    u8 pad1734[0x1dc];
    u32 d130c; // 0x1910
    u8 pad1914[0x2a0];
    i16 s15b0; // 0x1bb4
    u8 pad1bb6[0x14a];
    u32 d1418; // 0x1d00
    u8 pad1d04[0x258];
    u8 packet[0x40 - 8]; // 0x1f5c
    u8 pad1f94[0x34];
    u8 f48; // 0x1fc8
    u8 pad1fc9[0x7];
    Unk63ca10Model *model; // 0x1fd0
    Unk63ca10Info *info;   // 0x1fd4
    u8 pad1fd8[0x28];
    nuvec_s pos80; // 0x2000
    u8 pad200c[0xe4];
    nuvec_s pos19c; // 0x20f0
};

void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);

void FUN_0087fa20(Unk63ca10Obj *o, i32 debris, i32 part) {
    nuvec_s v;
    NuVecRotateY(&v, &g_unk00ecb66c, o->angle);
    NuVecAdd(&v, &v, &o->pos19c);
    if (debris != -1) {
        ((FUN_008eb690_fn)FUN_008eb690)((APIDEBRISSYS_s *)(((Unk63c990World *)WORLD)->debris), debris, &v);
    }
    if (part != -1) {
        AddPartDebris((partdebrissys_s *)(((Unk63c990World *)WORLD)->part_debris), part, &v);
    }
}
