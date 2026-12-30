// from lb1 gameapi/specialmove_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s {
    u8 pad00[0x1f8];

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

    u8 pad484[0x560];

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

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

struct WORLDINFO_s {
    u8 pad00[0x108];
    variptr_u buffer_end; // 0x108
    u8 pad10c[0x52bc];
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

static f32 FUN_00872f70(i32 angle) {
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
    return FUN_00872f70(angle + 0x4000);
}

i32 FUN_00872e30(f32 dx, f32 dy);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

struct ANIMPACKET_s {
    u8 pad00[0x30];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 pad31[0x11];

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    u8 pad44[0x4];
};

struct CHARACTERMODEL_s {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03[0x69];
};

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
struct GameObject_s;

typedef struct CONTEXTOPPONENT_s {
    u8 pad00[0x1f84];
    GameObject_s *object; // 0x1f84
} CONTEXTOPPONENT;

extern i32 lb1_var_0096052c;

struct SPECIALMOVE_s {
    i16 attacker_action;       // 0x0
    i16 victim_action;         // 0x2
    i16 attacker_move_action;  // 0x4
    i16 victim_move_action;    // 0x6
    u32 attacker_bits[11];     // 0x8
    u32 victim_bits[11];       // 0x34
    f32 attacker_speed_x;      // 0x60
    f32 attacker_speed_z;      // 0x64
    f32 victim_speed_x;        // 0x68
    f32 victim_speed_z;        // 0x6c
    f32 distance_apart;        // 0x70
    u16 flags;                 // 0x74
    u8 percent_chance;         // 0x76
    u8 layer_bits;             // 0x77
    u8 start_attacker_trans_x; // 0x78
    u8 end_attacker_trans_x;   // 0x79
    u8 start_attacker_trans_z; // 0x7a
    u8 end_attacker_trans_z;   // 0x7b
    u8 start_victim_trans_x;   // 0x7c
    u8 end_victim_trans_x;     // 0x7d
    u8 start_victim_trans_z;   // 0x7e
    u8 end_victim_trans_z;     // 0x7f
    u8 b80;                    // 0x80
    u8 b81;                    // 0x81
    u8 start_attacker_rot_y;   // 0x82
    u8 end_attacker_rot_y;     // 0x83
    i32 d84;                   // 0x84
    i32 attacker_rot_dist_y;   // 0x88
    i16 sfx;                   // 0x8c
    i16 sfx_delay;             // 0x8e
    f32 min_duration;          // 0x90
    f32 max_duration;          // 0x94
    i8 next_phase;             // 0x98
    u8 fps;                    // 0x99
    u8 kill_victim_frame;      // 0x9a
    u8 doomed_sfx;             // 0x9b
    u8 pad9c[0x5c];
};

extern f32 g_unk00ecb4f4;
extern struct SpecialMoveIndy g_unk0105d2d4[];
extern i32 SpecialMoveCount;
static f32 FUN_00872f70(i32 angle);
static f32 NuCosApprox(i32 angle);
extern i32 g_unk00ec6ec8;

struct SMAnimView_s {
    u8 pad00[0x4];
    u32 flags4; // 0x4
};

struct SMAnimList_s {
    u8 pad00[0x8];
    SMAnimView_s **anims; // 0x8
};

struct SMObjView_s {
    u8 pad00[0x50];
    SMAnimList_s *list50; // 0x50
    u8 pad54[0x987];
    i8 b9db; // 0x9db
    u8 pad9dc[0x2];
    i8 move9de; // 0x9de
    u8 pad9df;
};

struct SMMoveView_s {
    i16 anim; // 0x0
    u8 pad02[0x9a];
};

struct SMObjView2_s {
    u8 pad00[0x50];
    struct SMList2_s *list50; // 0x50
    u8 pad54[0x987];
    i8 b9db; // 0x9db
    u8 pad9dc[0x2];
    i8 move9de; // 0x9de
    u8 pad9df;
};

struct SMList2_s {
    u8 pad00[0x8];
    SMAnimView_s **anims; // 0x8
    i32 *c;               // 0xc
};

u32 FUN_008719d0(SMObjView2_s *obj);

static i32 SpecialMove_AnimFlag2(SMObjView_s *obj) {
    if (g_unk00ec6ec8 != -1 && obj != 0 && obj->b9db == g_unk00ec6ec8) {
        i32 a = ((SMMoveView_s *)(*(SPECIALMOVE_s **)&g_unk0105d2d4))[obj->move9de].anim;
        return obj->list50->anims[a]->flags4 & 2;
    }
    return 0;
}

struct SMObj0062ef90 {
    u8 pad00[0x9db];
    i8 b9db; // 0x9db
    u8 pad9dc[0xc];
};

f32 *__fastcall FUN_00871ab0(SMObj0062ef90 *obj);
i32 lb1_fn_0062f130(i32 idx);
f32 FUN_00871d90(char *obj);

void GameCam_Blend(struct GAMECAMERA_s *, float, float, int);
typedef void (*GameCam_Blend_fn)(i32 idx, char *obj, f32 *out);

i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type);
extern i16 id_BATMAN;
extern i16 id_ROBIN;
extern i32 lb1_var_00960ea4;
extern i32 g_unk00ec6794;

extern f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

void Player_ClearContext(GameObject_s *object, i32 mode);
void SetWeaponIn(GameObject_s *object);

void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET_s *packet, i32 animation);

void Hint_SetComplete(i32 id);

struct SMBit0View {
    u32 bit0 : 1;
};

void SpecialMove_Start(char *a, char *b, i32 idx, i32 flag) {
    i32 i;
    char *o;
    char *move;
    i32 phase;
    i32 has2;
    f32 dur;
    i32 ph;

    if (a == 0 || b == 0 || idx < 0 || idx >= SpecialMoveCount) {
        return;
    }
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
        o = ((char *)Obj) + i * 0x1648;
        if ((*(u32 *)(o + 0x1fc) & 0x1000) && *(u8 *)(o + 0x6e) == 0 && *(i8 *)(o + 0x9db) == lb1_var_0096052c && o != b &&
            *(char **)(o + 0x820) == a) {
            return;
        }
    }
    move = (char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + idx * 0xf8;
    phase = idx != -1 ? *(i16 *)move : -1;
    has2 = *(u32 *)((*(char ***)(*(char **)(a + 0x1fcc) + 8))[phase] + 4) & 2;
    if (has2) {
        if (*(u8 *)(a + 0x1fc) & 0x1ff0) {
            dur = g_unk00ecb4f4;
        } else {
            dur = *(f32 *)(move + 0x94);
        }
    } else {
        if (flag) {
            dur = FUN_007aef20(*(i16 *)(a + 0x1ec8), phase, 0.0f, 0.0f, 0);
        } else {
            dur = FUN_007aef20(*(i16 *)(a + 0x1ec8), phase, 0.0f, 0.0f, 1);
        }
    }
    if (dur == 0.0f) {
        return;
    }
    {
        u8 c = *(u8 *)(a + 0x852);
        if (c < 0xff && *(u8 *)(a + 0x9df) == 1 && (*(u8 *)(a + 0x1fc) & 0x1ff0)) {
            ph = c + 1;
        } else {
            ph = 1;
        }
    }
    *(u8 *)(a + 0x9db) = (u8)g_unk00ec6ec8;
    *(u8 *)(a + 0x857) = (u8)idx;
    *(char **)(a + 0x820) = b;
    *(i16 *)(a + 0x848) = phase;
    *(nuvec_s *)(a + 0x97c) = *(nuvec_s *)(a + 0x1ff0);
    *(u8 *)(a + 0x9d8) = *(u8 *)(move + 0x98);
    *(u8 *)(a + 0x84e) = 0;
    *(u8 *)(a + 0x852) = (u8)ph;
    *(f32 *)(a + 0x80c) = 0.0f;
    *(u32 *)(a + 0x85c) &= 0xbfbff93f;
    *(f32 *)(a + 0x810) = 0.0f;
    *(f32 *)(a + 0x804) = (f64)dur / FUN_00871d90(a);
    ((SMBit0View *)(a + 0x1a40))->bit0 = (*(u32 *)(a + 0x1a3c) & 0x80000) || *(u8 *)(a + 0x1a51) == 1 ? 1 : 0;
    SetWeaponIn((GameObject_s *)a);
    if (flag) {
        ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(a + 8), -1);
    }
    if (*(u32 *)(*(char **)(*(char **)(a + 0x1fd0) + 0x2c) + 0x13c) & 0x800000) {
        Hint_SetComplete(lb1_var_00960ea4);
    } else {
        i16 id = *(i16 *)(a + 0x1ec8);
        if (id == id_BATMAN || id == id_ROBIN) {
            Hint_SetComplete(g_unk00ec6794);
        }
    }
    phase = -1;
    if (idx != -1) {
        phase = *(i16 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + idx * 0xf8 + 2);
    }
    if (has2) {
        if (*(u8 *)(a + 0x1fc) & 0x1ff0) {
            dur = g_unk00ecb4f4;
        } else {
            dur = *(f32 *)(move + 0x94);
        }
    } else {
        u8 c = *(u8 *)(move + 0x9a);
        if (c != 0xff) {
            dur = FUN_007aef20(*(i16 *)(b + 0x1ec8), phase, 0.0f, (f32)c, 0);
        } else if (flag) {
            dur = FUN_007aef20(*(i16 *)(b + 0x1ec8), phase, 0.0f, 0.0f, 0);
        } else {
            dur = FUN_007aef20(*(i16 *)(b + 0x1ec8), phase, 0.0f, 0.0f, 1);
        }
    }
    Player_ClearContext((GameObject_s *)b, 0);
    *(u8 *)(b + 0x9db) = (u8)lb1_var_0096052c;
    *(u8 *)(b + 0x857) = (u8)idx;
    *(char **)(b + 0x820) = a;
    *(i16 *)(b + 0x848) = phase;
    *(u8 *)(b + 0x852) = (u8)ph;
    *(u32 *)(b + 0x85c) &= 0xffbffdff;
    *(f32 *)(b + 0x804) = (f64)dur / FUN_00871d90(b);
    if (flag) {
        i32 ang;
        ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(b + 8), -1);
        ang = FUN_00872e30(*(f32 *)(b + 0x14) - *(f32 *)(a + 0x14), *(f32 *)(b + 0x64) - *(f32 *)(a + 0x64));
        *(i16 *)(a + 0x90) = ang;
        *(u16 *)(b + 0x90) = (u16)ang + 0x8000;
    }
    ((GameCam_Blend_fn)GameCam_Blend)(*(i8 *)(b + 0x857), a, (f32 *)(b + 0x97c));
}

#define SPECIALMOVEFLAG0062FB60(r, obj, bit)                                                                                               \
    {                                                                                                                                      \
        i32 m = *(char *)((obj) + 0x9de);                                                                                                  \
        if (m != -1)                                                                                                                       \
            r = *(u8 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + m * 0x9c + 0x74) & (bit);                                            \
        else                                                                                                                               \
            r = 0;                                                                                                                         \
    }

i32 lb1_fn_0062fc50(GameObject_s *object);
extern f32 FRAMETIME;
void FUN_00784a00(char *obj);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

void FUN_00874b10(char *obj) {
    nuvec_s v = *(nuvec_s *)(obj + 0x1ff0);
    SPECIALMOVE_s *move = &(*(SPECIALMOVE_s **)&g_unk0105d2d4)[*(i8 *)(obj + 0x857)];
    f32 *anim = FUN_00871ab0((SMObj0062ef90 *)obj);
    f32 a;
    f32 b;
    i32 c1 = 0;
    i32 c2 = 0;
    if (anim != 0) {
        f32 t = *anim;
        if ((i16)move->sfx != -1) {
            if ((i16)move->sfx_delay < FRAMETIME + t && (i16)move->sfx_delay > t && move->next_phase == -1) {
                FUN_00784a00(obj);
            }
        }
        i32 m = *(char *)(obj + 0x857);
        if (m >= 0 && m < SpecialMoveCount) {
            a = (*(SPECIALMOVE_s **)&g_unk0105d2d4)[m].attacker_speed_x;
            b = (*(SPECIALMOVE_s **)&g_unk0105d2d4)[m].attacker_speed_z;
        }
        c1 = a != 0.0f && t > (f32)move->start_attacker_trans_x && t < (f32)move->end_attacker_trans_x;
        c2 = b != 0.0f && t > (f32)move->start_attacker_trans_z && t < (f32)move->end_attacker_trans_z;
    }
    if (c1 || c2) {
        if (c1) {
            v.x = a * *(f32 *)(obj + 0x1568);
        } else {
            v.x = 0.0f;
        }
        v.y = *(f32 *)(obj + 0x1d48);
        if (c2) {
            v.z = b * *(f32 *)(obj + 0x1568);
        } else {
            v.z = 0.0f;
        }
        NuVecRotateY((nuvec_s *)(obj + 0x1d44), &v, *(u16 *)(obj + 0x90));
        if (*(f32 *)(*(char **)(obj + 0x1730) + 0x28) > 0.0f && FUN_008719d0((SMObjView2_s *)obj) != 0) {
            f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x1fcc),
                                   (*(SPECIALMOVE_s **)&g_unk0105d2d4)[*(i8 *)(obj + 0x857)].attacker_move_action);
            if (speed <= 0.0f) {
                speed = *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0xac);
            }
            *(f32 *)(obj + 0x1d44) = FUN_00872f70(*(u16 *)(obj + 0x64)) * speed;
            *(f32 *)(obj + 0x1d4c) = NuCosApprox(*(u16 *)(obj + 0x64)) * speed;
        }
        return;
    }
    if (*(f32 *)(*(char **)(obj + 0x1730) + 0x28) > 0.0f && FUN_008719d0((SMObjView2_s *)obj) != 0) {
        f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x1fcc),
                               (*(SPECIALMOVE_s **)&g_unk0105d2d4)[*(i8 *)(obj + 0x857)].attacker_move_action);
        if (speed <= 0.0f) {
            speed = *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0xac);
        }
        *(f32 *)(obj + 0x1d44) = FUN_00872f70(*(u16 *)(obj + 0x64)) * speed;
        *(f32 *)(obj + 0x1d4c) = NuCosApprox(*(u16 *)(obj + 0x64)) * speed;
    } else {
        *(f32 *)(obj + 0x1d44) = 0.0f;
        *(f32 *)(obj + 0x1fd8) = 0.0f;
        *(f32 *)(obj + 0x1d4c) = 0.0f;
        *(f32 *)(obj + 0x1fe0) = 0.0f;
    }
}

void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode, i32 gizmo_first, CONTEXTOPPONENT *ctx, u32 flags);

void FastWeaponOut(GameObject_s *obj, i32 force_sound);
void HitRumble(GameObject_s *object);

void TakeHitRumble(struct GameObject_sLb1 *);
typedef void (*TakeHitRumble_fn)(GameObject_s *object);

extern u32 lb1_var_0095f728;
extern u32 lb1_var_0095f72c;
extern u32 lb1_var_0095f730;
extern nuvec_s v001;
extern i32 lb1_var_00960578;
extern f32 lb1_var_00965608;
extern f32 g_unk00ecf580;
extern f32 PUNCHGAP;

static __declspec(noinline) void FUN_006308f0(f32 *gap, f32 *a, f32 *b, i32 flag) {
    *gap = PUNCHGAP;
    if (flag) {
        *a = lb1_var_00965608;
        *b = g_unk00ecf580;
    } else {
        *a = lb1_var_00965608;
        *b = g_unk00ecf580;
    }
}

void FUN_00876b30(char *obj, u32 mask, i32 a3, i32 a4, f32 dt) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        FUN_006308f0(0, 0, 0, 0);
    }
    i32 has_flag = 0;
    f32 *fp;
    f32 step;
    char *move;
    u32 m1;
    u32 m2;
    u32 m3;
    WorldInfo_CurrentlyActive();
    CONTEXTOPPONENT ctx = {0};
    m1 = mask & lb1_var_0095f72c;
    m3 = mask & lb1_var_0095f730;
    m2 = mask & lb1_var_0095f728;
    if (obj == 0) {
        return;
    }
    if (g_unk00ec6ec8 != -1 && *(i8 *)(obj + 0x9db) == g_unk00ec6ec8 && *(i8 *)(obj + 0x857) != -1) {
        move = (char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + *(i8 *)(obj + 0x857) * 0xf8;
        if (!(*(u32 *)(obj + 0x85c) & 0x200) && *(i32 *)(obj + 0x820) == 0) {
            if (*(u8 *)(obj + 0x1a40) & 1) {
                FastWeaponOut((GameObject_s *)obj, 1);
            }
            *(i8 *)(obj + 0x9db) = -1;
            if (dt != 0.0f) {
                *(f32 *)(obj + 0x1838) = dt;
            }
            return;
        }
        fp = FUN_00871ab0((SMObj0062ef90 *)obj);
        if (fp == 0) {
            return;
        }
        if (SpecialMove_AnimFlag2((SMObjView_s *)obj)) {
            has_flag = 1;
        }
        {
            f32 d = FUN_00871d90(obj);
            step = FRAMETIME * 30.0 * *fp * d;
        }
        if (*(u8 *)(obj + 0x84e) == 0 && step >= *(f32 *)(move + 0x90)) {
            if (m1) {
                *(u8 *)(obj + 0x84e) = 1;
            } else if (m3) {
                *(u8 *)(obj + 0x84e) = 2;
            } else if (m2) {
                *(u8 *)(obj + 0x84e) = 3;
            }
        }
        if (!(*(u32 *)(obj + 0x85c) & 0x40000000)) {
            f32 frame = AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x1fcc), *(i16 *)(obj + 0x848), 3);
            if (frame >= 1.0f && frame <= *fp) {
                *(u32 *)(obj + 0x85c) |= 0x40000000;
            }
        }
        if (!(*(u8 *)(obj + 0x85c) & 0x40)) {
            f32 frame = AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x1fcc), *(i16 *)(obj + 0x848), 0);
            if (frame > 0.0f && frame <= step) {
                void *anim = ((void **)*(char **)(*(char **)(obj + 0x1fcc) + 8))[*(i16 *)(obj + 0x848)];
                if (anim != 0) {
                    *(u32 *)(obj + 0x85c) |= 0x40;
                    *(u8 *)(obj + 0x1327) = *((u8 *)(((void **)*(char **)(*(char **)(obj + 0x1fcc) + 8))[*(i16 *)(obj + 0x848)]) + 0xa);
                    *(u32 *)(obj + 0x1a40) |= 0x800;
                }
            }
        }
        *(f32 *)(obj + 0x804) -= FRAMETIME;
        {
            i32 span = *(i32 *)(move + 0x1ff8);
            u16 angle;
            if (span != 0) {
                i32 lo = *(u8 *)(move + 0x82);
                if (*fp >= (f64)lo) {
                    f32 slope = (f32)(span / (*(u8 *)(move + 0x83) - lo));
                    f32 x = (f32) * (u8 *)(move + 0x83) < *fp ? (f32) * (u8 *)(move + 0x83) : *fp;
                    f32 t = (f64)lo - x;
                    u16 old = *(u16 *)(obj + 0x9ce);
                    *(u16 *)(obj + 0x90) = (u16)(t * slope + (f32)old);
                    angle = old;
                }
            } else {
                angle = *(u16 *)(obj + 0x90);
            }
            *(nuvec_s *)(obj + 0x97c) = *(nuvec_s *)(obj + 0x1ff0);
            *(u16 *)(obj + 0x9ce) = (u16)angle;
        }
        if (FUN_008719d0((SMObjView2_s *)obj) && *(f32 *)(*(char **)(obj + 0x1730) + 0x28) > 0.0f) {
            *(u32 *)(obj + 0x85c) |= 0x400;
        } else {
            *(u32 *)(obj + 0x85c) &= ~0x400u;
        }
        if (!(*(f32 *)(obj + 0x804) <= 0.0f) && (has_flag == 0 || *(u8 *)(obj + 0x84e) == 0)) {
            return;
        }
        if (*(i8 *)(move + 0x98) != -1 && *(i32 *)(obj + 0x820) != 0) {
            u8 phase = *(u8 *)(obj + 0x84e);
            i32 type = phase == 1 ? 0 : ((phase != 2 ? 0x200 : 0) + 0x200);
            i32 next = SpecialMove_Check(obj, *(char **)(obj + 0x820), type, *(i8 *)(move + 0x98) + 1);
            if (next != -1 && ((void **)*(char **)(*(char **)(obj + 0x1fcc) +
                                                   0xc))[*(i16 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + next * 0xf8)] != 0) {
                SpecialMove_Start(obj, *(char **)(obj + 0x820), next, 0);
            } else {
                if (has_flag) {
                    lb1_fn_0062fc50((GameObject_s *)obj);
                }
                *(i8 *)(obj + 0x9db) = -1;
                u32 flag;
                SPECIALMOVEFLAG0062FB60(flag, obj, 8);
                if (flag) {
                    char *other = *(char **)(obj + 0x820);
                    if (other != 0 && (*(u8 *)(other + 0x1fc) & 0x1ff0)) {
                        ((TakeHitRumble_fn)TakeHitRumble)((GameObject_s *)obj);
                    }
                    HitRumble((GameObject_s *)obj);
                }
            }
        } else {
            *(i8 *)(obj + 0x9db) = -1;
            u32 flag;
            SPECIALMOVEFLAG0062FB60(flag, obj, 8);
            if (flag) {
                char *other = *(char **)(obj + 0x820);
                if (other != 0 && (*(u8 *)(other + 0x1fc) & 0x1ff0)) {
                    ((TakeHitRumble_fn)TakeHitRumble)((GameObject_s *)obj);
                }
                HitRumble((GameObject_s *)obj);
            }
        }
        if (*(i8 *)(obj + 0x9db) == -1) {
            if (*(u8 *)(obj + 0x1a40) & 1) {
                FastWeaponOut((GameObject_s *)obj, 1);
            }
            if (dt != 0.0f) {
                *(f32 *)(obj + 0x1838) = dt;
            }
        }
        return;
    }
    if (!(*(u8 *)(obj + 0x1fc) & 0x1ff0)) {
        return;
    }
    if (dt != 0.0f && *(f32 *)(obj + 0x1838) > 0.0f) {
        *(f32 *)(obj + 0x1838) -= FRAMETIME;
        return;
    }
    if (*(u8 *)(obj + 0x24d) == 0 || *(i8 *)(obj + 0x9db) != -1) {
        return;
    }
    {
        i32 idx;
        i32 anim;

        if (m3) {
            nuvec_s rot;
            NuVecRotateY(&rot, &v001, *(u16 *)(obj + 0x64));
            SelectOpponent((GameObject_s *)obj, g_unk00ecf580, lb1_var_00965608, 1, *(u8 *)(obj + 0x1420) == 5, &ctx, 3);
        } else {
            SelectOpponent((GameObject_s *)obj, g_unk00ecf580, lb1_var_00965608, 1, *(u8 *)(obj + 0x1420) == 5, &ctx, 3);
        }
        if (ctx.object == 0) {
            return;
        }
        idx = -1;
        if (*(i8 *)((char *)ctx.object + 0x9db) == lb1_var_0096052c) {
            return;
        }
        if (lb1_var_00960578 != -1) {
            if (*(i8 *)((char *)ctx.object + 0x9db) == lb1_var_00960578) {
                return;
            }
            if (*(u32 *)((char *)ctx.object + 0x1418) & 0x4000) {
                return;
            }
        }
        if (m1 && (idx = SpecialMove_Check(obj, (char *)ctx.object, 0, 0)) != -1) {
            anim = lb1_fn_0062f130(idx);
        } else if (m3) {
            idx = SpecialMove_Check(obj, (char *)ctx.object, 0x200, 0);
            if (idx == -1) {
                return;
            }
            anim = lb1_fn_0062f130(idx);
        }
        if (idx == -1) {
            return;
        }
        if (((void **)*(char **)(*(char **)(obj + 0x1fcc) + 0xc))[anim] == 0) {
            return;
        }
        {
            f32 dur = FUN_007aef20(*(i16 *)(obj + 0x1ec8), anim, 0.0f, 0.0f, 0);
            f32 r = (f64)dur / FUN_00871d90(obj);
            if (!(r > 0.0f)) {
                return;
            }
        }
        if (!(*(u8 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x14c) & 0x1ff0)) {
            ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(obj + 8), -1);
        }
        if (!(*(u32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x148) & 0x20000)) {
            FUN_00784a00(obj);
        }
        SpecialMove_Start(obj, (char *)ctx.object, idx, 1);
    }
}
