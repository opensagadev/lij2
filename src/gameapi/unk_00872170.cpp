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

struct nuvec_s;
typedef struct nuvec_s NUVEC;

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
struct GameObject_s;
extern i32 g_unk00ec6ec4;
extern u32 lb1_var_00aca1f0;

struct SPECIALMOVE_s {
    u8 pad00[0x74];
    u16 flags; // 0x74
    u8 pad76[0x26];
};

extern struct SpecialMoveIndy g_unk0105d2d4[];
extern i32 SpecialMoveCount;
extern i32 g_unk00ec6ec0;
i32 FUN_00872000(i32 idx, char *obj, char *player, u32 flags);
extern u32 lb1_var_009623b4;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *, nuvec_s *, f32, f32, i32, u32);

static i32 FUN_008720d0(char *obj, char *other) {
    f32 a[3];
    f32 d[3];
    a[0] = *(f32 *)(obj + 0x5c);
    a[1] = *(f32 *)(obj + 0x1528) * *(f32 *)(obj + 0xa8) + *(f32 *)(obj + 0x60);
    a[2] = *(f32 *)(obj + 0x64);
    if (NuVecDist((nuvec_s *)(other + 0x5c), (nuvec_s *)(obj + 0x5c), (nuvec_s *)d) != 0.0f) {
        if (NewRayCastScaleYMask((nuvec_s *)a, (nuvec_s *)d, 0.0f, 1.0f, 0, lb1_var_009623b4 | lb1_var_00aca1f0 | 0x5f)) {
            return 1;
        }
    }
    return 0;
}

extern i32 g_unk00ec6f38;
int qrand(void);

i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type) {
    i32 i = 0;
    u64 mask = 0;
    i32 count = 0;
    if ((*(SPECIALMOVE_s **)&g_unk0105d2d4) == 0) {
        return -1;
    }
    if ((*(u8 *)(player + 0x1fc) & 0x1ff0) && *(f32 *)(player + 0x187c) > 0.0f) {
        return -1;
    }
    if (g_unk00ec6ec0 == -1 || g_unk00ec6ec4 == -1) {
        return -1;
    }
    if (g_unk00ec6f38 != -1 && *(char *)(target + 0x9db) == g_unk00ec6f38) {
        return -1;
    }
    if (*(f32 *)(target + 0x1e38) > 0.0f || (*(u32 *)(target + 0x1cf8) & 0x10000000) || *(char *)(target + 0x9db) == g_unk00ec6ec0 ||
        FUN_008720d0(player, target) != 0) {
        return -1;
    }
    {
        {
            i32 r = qrand() % 100;
            if (SpecialMoveCount > 0) {
                char *p = (char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + 0xe4;
                do {
                    if ((((i8)*p == -1 && type == 0) || (i8)*p == type) && FUN_00872000(i, player, target, flags)) {
                        i32 b = *(i16 *)(player + 0x1ec8);
                        if ((*(u32 *)(p + (b / 32) * 4 - 0x90) & (1 << (b % 32))) &&
                            *(i32 *)(*(char **)(*(char **)(player + 0x1fcc) + 0xc) + *(i16 *)(p - 0xe4) * 4) != 0) {
                            b = *(i16 *)(target + 0x1ec8);
                            if ((*(u32 *)(p + (b / 32) * 4 - 0x64) & (1 << (b % 32))) &&
                                *(i32 *)(*(char **)(*(char **)(target + 0x1fcc) + 0xc) + *(i16 *)(p - 0xe2) * 4) != 0 &&
                                (r < *(u8 *)(p - 0x22) || (flags & 0x100))) {
                                mask |= (u64)1 << i;
                                count++;
                            }
                        }
                    }
                    i++;
                    p += 0xf8;
                } while (i < SpecialMoveCount);
                if (count > 0) {
                    i = qrand() % count;
                    r = 0;
                    do {
                        if (mask & ((u64)1 << r)) {
                            if (i == 0) {
                                return r;
                            }
                            i--;
                        }
                        r++;
                    } while (r < 0x40);
                }
            }
        }
    }
    return -1;
}

extern i32 g_unk00ecf588;
extern f32 g_unk00ecf58c;
extern i32 lb1_var_00ac745c;

void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount, i32 max, f32 time);

void ScoreMultiplier_DrawGameMessage(GameObject_s *a, GameObject_s *b);
extern "C" i32 Player_HasInvincibility(void *object);

i32 ObjHitObj(GameObject_s *a, GameObject_s *target, i32 damage, i32 b, i32 c, i32 context);

void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);

#define SPECIALMOVEFLAG0062FB60(r, obj, bit)                                                                                               \
    {                                                                                                                                      \
        i32 m = *(char *)((obj) + 0x9de);                                                                                                  \
        if (m != -1)                                                                                                                       \
            r = *(u8 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + m * 0x9c + 0x74) & (bit);                                            \
        else                                                                                                                               \
            r = 0;                                                                                                                         \
    }

void FUN_00872560(char *obj) {
    u32 flag;
    SPECIALMOVEFLAG0062FB60(flag, obj, 0x10);
    if (flag) {
        lb1_var_00ac745c = 1;
    }
    char *p = *(char **)(obj + 0x820);
    u8 t = *(u8 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + *(char *)(obj + 0x857) * 0xf8 + 0xe4);
    i32 score = (t != 0xff ? 0x5a : 0) + 10;
    if (p != 0 && *(u8 *)(*(char **)(p + 0xb88) + 0xa) > 1) {
        ScoreMultiplier_IncrementMultiplier((GameObject_s *)p, 1, g_unk00ecf588, g_unk00ecf58c);
        ScoreMultiplier_DrawGameMessage((GameObject_s *)p, (GameObject_s *)obj);
    }
    i32 dmg;
    if ((*(u8 *)(*(char **)(obj + 0x820) + 0x1fc) & 0x1ff0) && Player_HasInvincibility(*(char **)(obj + 0x820))) {
        dmg = 1;
    } else {
        dmg = -1;
    }
    ObjHitObj((GameObject_s *)(*(char **)(obj + 0x820)), (GameObject_s *)obj, dmg, 0x1000, 0, 1);
    if (score > 0) {
        AddMiscPickups((nuvec_s *)(obj + 0x1ff0), -1, score, 0, 1);
    }
}
