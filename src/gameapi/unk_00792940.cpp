// from lij1 gameapi/unk_0060d480.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
int qrand(void);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct nuvec_s;
extern i32 lij1_var_009c307c;
extern i32 g_unk01056e70;
extern unsigned char g_unk01056e5c;

void Tag_SetDone(char *obj) {
    if (*(u32 *)(obj + 0x4c) & 0x100) {
        if (g_unk01056e70 == 0) {
            g_unk01056e70 = 1;
        } else if (g_unk01056e70 == 1) {
            g_unk01056e70 = 2;
        }
    }
}

struct Unk006380a0Entry {
    void *src;      // 0x0
    nuvec_s pts[3]; // 0x4
    f32 r[3];       // 0x28
    f32 f34;        // 0x34
};

extern struct PolyjuiceIndy g_unk01056c70[];

struct Unk0060de50Src {
    u8 pad00[0x24 - 0x0];
    f32 f17c;
    u8 pad28[0x30 - 0x28];
    f32 f188;
    u8 pad34[0x80 - 0x34];
    f32 f80;
    u8 pad84[0x1ff8 - 0x84];
    f32 f88;
    u8 pad1ffc[0x20fc - 0x1ffc]; // 0x20f8
};

struct Unk0060de50Player {
    u8 pad00[0x6c];
    i8 b24c; // 0x6c
};

// from lb1 gameapi/unk_00637650.cpp
int NuStrNCpy(char *dst, const char *src, int n);

struct nuvec_s;

float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

extern i32 netclient;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    u64 flags; // 0x8
} CHARCONTEXTINFO;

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

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x6];
    char b24c; // 0x6c
    u8 pad6d[0x25];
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

    u8 pad2b8[0x59c];
    i16 character_context; // 0x854
    u8 pad856[0x6];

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

    u8 pad860[0xf04];
    GameObject_s *p1158; // 0x1768
    u8 pad176c[0x2d0];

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

    u8 pad1d04[0x1c4];
    i16 character_id; // 0x1ec8
    u8 pad1eca[0x1c];
    u8 hitpoints;  // 0x1ee6
    i8 current_hp; // 0x1ee7
    u8 pad1ee8[0x220];
    nuvec_s last_safe_position; // 0x2104
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

struct TagEntry00637c00 {
    char *obj; // 0x0
    u8 pad04[0x10];
    char name[0x10]; // 0x14
    u16 w24;         // 0x24
    u8 b26;          // 0x26
    i8 b27;          // 0x27
    i8 b28;          // 0x28
    u8 pad29[0x3];
};

extern i32 g_unk00ec64d0;
extern f32 lb1_var_00965488;
extern TagEntry00637c00 g_unk01056cf8[8];
extern i32 g_unk01056cf0;
extern unsigned char g_unk01056e5c;
extern char *g_unk01056e6c;

struct TagWorldInner00637c00 {
    u8 pad00[0xd4];
    u32 f64; // 0xd4
    u8 padd8[0x70];
    i8 b_d8; // 0x148
    u8 pad149[0x3];
};

struct TagWorld00637c00 {
    u8 pad00[0x130];
    TagWorldInner00637c00 *p12c; // 0x130
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
int Collection_Got(int, int);
typedef i32 (*Collection_Got_fn)(i32 id);

struct Unk637a70Info {
    u8 pad00[0x8];
    u64 f8; // 0x8
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk00ec6f30;
extern i32 g_unk00ec6f34;
extern GameObject_s *Player[8];

// from lij1 gameapi/unk_0060d480.cpp
struct nuvec_s;

struct GameObject_sLb1 {
    u8 pad00[0x1fc];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1; // 0x480 bit 18
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1; // Action_SetSide clears it on a side change
        };
    };

    u8 pad484[0x548];

    union {
        u32 flags9e4; // 0x9cc

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9cc bit 7, ObjOpponentStillThere
        };
    };

    u8 pad9d0[0x9a0];

    union {
        u32 flags140c; // 0x1370

        struct {
            u32 : 6;
            u32 keep_weapon_out : 1; // 0x1370 bit 6
            u32 : 4;
            u32 can_attack : 1; // 0x1370 bit 11
            u32 : 7;
            u32 predictive_aim : 1; // 0x1370 bit 19, EngageBlowup "predictive"
            u32 : 2;
            u32 respawnable : 1;        // 0x1370 bit 22
            u32 respawn_at_origin : 1;  // 0x1370 bit 23
            u32 portal_enabled : 1;     // 0x1370 bit 24, PortalGameObject
            u32 portal_update_room : 1; // 0x1370 bit 25, PortalGameObject
            u32 : 1;
            u32 catch_up_forbidden : 1; // 0x1370 bit 27
            u32 cannot_drop_in : 1;     // 0x1370 bit 28
        };
    };

    union {
        u32 flags1410; // 0x1374

        struct {
            u32 : 6;
            u32 dont_move : 1;        // 0x1374 bit 6
            u32 dont_set_stopped : 1; // 0x1374 bit 7
            u32 : 5;
            u32 doomed_take_damage : 1;     // 0x1374 bit 13
            u32 still_do_take_hit_anim : 1; // 0x1374 bit 14
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1374 bit 23, ResetPlayerAI clears it
            u32 invulnerable : 1; // 0x1374 bit 24
            u32 : 1;
            u32 not_with_party : 1; // 0x1374 bit 26
        };
    };

    union {
        u32 flags1414; // 0x1378

        struct {
            u32 : 2;
            u32 can_be_carried : 1; // 0x1378 bit 2
            u32 : 3;
            u32 no_time_based_update : 1; // 0x1378 bit 6
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1378 bit 8
            u32 : 2;
            u32 ignore_slide_terrain : 1; // 0x1378 bit 11
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1378 bit 13
            u32 use_one_at_once : 1;       // 0x1378 bit 14
            u32 : 8;
            u32 item_ignore_los : 1;           // 0x1378 bit 23
            u32 ignore_last_safe_path_pos : 1; // 0x1378 bit 24
            u32 no_idle_speed : 1;             // 0x1378 bit 25
        };
    };

    union {
        u32 flags1418; // 0x137c

        struct {
            u32 : 1;
            u32 process_when_deactivated : 1; // 0x137c bit 1
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x137c bit 5
            u32 ignore_phobia : 1;               // 0x137c bit 6
            u32 can_be_targetted_by_cable : 1;   // 0x137c bit 7
            u32 deflect_bolts : 1;               // 0x137c bit 8
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x137c bit 11
            u32 : 3;
            u32 woozy : 1; // 0x137c bit 15
            u32 : 4;
            u32 whip_disabled : 1; // 0x137c bit 20
        };
    };

    u8 pad1380[0x230];
};

extern i32 lij1_var_00ad1090;
extern f32 g_unk01056e58;
extern i32 g_unk00ec6ee4;

i32 Tag_FindGameObject_TOGGLE(char *obj) {
    i32 n = HIGHGAMEOBJECT - 1;
    i32 idx = *(u8 *)(obj + 0x6f);
    if (*(i8 *)(obj + 0x871) != -1) {
        u16 r = *(i8 *)(obj + 0x871);
        *(i8 *)(obj + 0x871) = -1;
        return (i16)r;
    }
    if (n > 0) {
        do {
            idx++;
            if (idx == HIGHGAMEOBJECT) {
                idx = 0;
            }
            n--;
            char *o = ((char *)(*(GameObject_sLb1 **)&Obj)) + idx * 0x22d0;
            if (o == 0 || o == obj) {
                continue;
            }
            u32 flags = *(u32 *)(o + 0x4c);
            if (!(flags & 1) || !(flags & 0x2000)) {
                continue;
            }
            if (*(u8 *)(o + 0x6e) != 0 || *(u8 *)(o + 0x6c) == 0xff || (flags & 0x80)) {
                continue;
            }
            if ((lij1_var_00ad1090 & 1) && *(u8 *)(o + 0x218b) == 0) {
                continue;
            }
            if ((*(u8 *)(o + 0x9d5) & 2) || (*(u8 *)(o + 0x1cfc) & 0x4)) {
                continue;
            }
            if (((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9c5)].f8 & 0x8800ULL) {
                continue;
            }
            if (g_unk01056e58 > 0.0f) {
                f64 range = g_unk01056e58;
                if (NuVecDistSqr((NUVEC *)(o + 0x14), (NUVEC *)(obj + 0x14), 0) > range * range) {
                    continue;
                }
            }
            if (g_unk00ec6ee4 == -1 || *(i8 *)(o + 0x9c5) != g_unk00ec6ee4) {
                return *(i8 *)(o + 0x6c);
            }
        } while (n > 0);
    }
    return -1;
}

struct GameObject_sLb1;

char *Tag_FindGameObject_TRANSFER(char *me) {
    f32 dist2;
    if (g_unk00ec6f30 != -1 && *(i16 *)(me + 0x854) == g_unk00ec6f30) {
        dist2 = 1.44f;
    } else {
        dist2 = lb1_var_00965488 * lb1_var_00965488;
    }
    f32 dist1 = dist2;
    char *best1 = 0;
    char *best2 = 0;
    i32 n;
    if (g_unk00ec64d0 == 3) {
        n = HIGHGAMEOBJECT;
    } else {
        n = 32;
    }
    for (i32 i = 0; i < n; i++) {
        char *o;
        if (g_unk00ec64d0 == 3) {
            o = ((char *)Obj) + i * 0x22d0;
        } else {
            o = (char *)Player[i];
        }
        if (o != 0 && (*(u32 *)(o + 0x4c) & 1) && (*(u32 *)(o + 0x4c) & 0x2000) && o != me && *(u8 *)(o + 0x6e) == 0 &&
            !(*(u8 *)(o + 0x86c) & 1) && (g_unk00ec6f30 == -1 || *(i16 *)(o + 0x854) != g_unk00ec6f30) &&
            (g_unk00ec6f34 == -1 || *(i16 *)(o + 0x854) != g_unk00ec6f34) &&
            !(((Unk637a70Info *)CInfo)[*(i16 *)(o + 0x854)].f8 & 0x8800ULL) && !(*(u8 *)(o + 0x1cfc) & 0x80)) {
            NUVEC d;
            f32 dist = NuVecDistSqr((NUVEC *)(me + 0x14), (NUVEC *)(o + 0x14), &d);
            if (dist < dist1) {
                NuVecRotateY(&d, &d, -*(u16 *)(me + 0x64));
                if (d.z < 0.0f) {
                    dist1 = dist;
                    best1 = o;
                }
            }
            if ((*(i32 *)&g_unk01056e5c) & 0x80) {
                if (dist < dist2) {
                    dist2 = dist;
                    best2 = o;
                }
            }
        }
    }
    if (best1) {
        return best1;
    }
    return best2;
}

char *Tag_FindGameObject_HUBTOGGLE(char *src) {
    char *best = 0;
    i32 n = HIGHGAMEOBJECT;
    for (i32 i = 0; i < n; i++) {
        char *o = (char *)Obj + i * 0x22d0;
        if (o != 0 && (*(u32 *)(o + 0x4c) & 1) && (*(u32 *)(o + 0x4c) & 0x2000) && o != src && *(u8 *)(o + 0x6e) == 0 &&
            !(*(u8 *)(o + 0x86c) & 1) && (g_unk00ec6f30 == -1 || *(i16 *)(o + 0x854) != g_unk00ec6f30) &&
            (g_unk00ec6f34 == -1 || *(i16 *)(o + 0x854) != g_unk00ec6f34) &&
            !(((Unk637a70Info *)CInfo)[*(i16 *)(o + 0x854)].f8 & 0x8800ULL) && !(*(u8 *)(o + 0x1cfc) & 0x80) &&
            ((Collection_Got_fn)Collection_Got)(*(i16 *)(o + 0x1ec8))) {
            NUVEC d;
            if (NuVecDistSqr((NUVEC *)(src + 0x14), (NUVEC *)(o + 0x14), &d) < 1.2f) {
                best = o;
                if (g_unk01056e6c == 0 || *(i16 *)(o + 0x1ec8) != *(i16 *)(g_unk01056e6c + 0x1ec8)) {
                    g_unk01056e6c = src;
                    return o;
                }
            }
        }
    }
    g_unk01056e6c = src;
    return best;
}

void RegisterTakeOverObject(GameObject_s *obj_) {
    char *obj = (char *)obj_;
    if (!(*(u8 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x204) & 0x80) && (*(u32 *)(obj + 0x1f8) & 0x4000) &&
        !(((TagWorld00637c00 *)WORLD)->p12c->f64 & 0x100000)) {
        i32 v = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
        if (g_unk01056cf0 < 8 && (*(u32 *)(obj + 0x1f8) & 0x400)) {
            i32 i;
            for (i = 0; i < g_unk01056cf0; i++) {
                if (g_unk01056cf8[i].obj == obj) {
                    return;
                }
            }
            g_unk01056cf8[i].obj = obj;
            char *p = *(char **)(obj + 0xb4);
            if (p != 0 && *(char **)(p + 8) != 0) {
                NuStrNCpy(g_unk01056cf8[i].name, *(char **)(p + 8), 16);
            }
            g_unk01056cf8[i].w24 = *(u16 *)(obj + 0x1ec8);
            g_unk01056cf8[i].b26 = *(u8 *)(obj + 0x1e8);
            g_unk01056cf8[i].b27 = v;
            g_unk01056cf8[i].b28 = v;
            g_unk01056cf0++;
        }
    }
}

extern u64 CharacterMaskAll;
extern i32 g_unk00ec6e5c;

struct Unk00637cf0Area {
    u8 pad00[0x398];
    u64 mask; // 0x398
};

struct DOOR_s;
extern DOOR_s *g_unk00ecbf04;
extern "C" i8 Area_CharIDInCurrentList(i32 character_id);

struct TakeOver00637e50 {
    GameObject_s *object; // 0x0
    NUVEC position;       // 0x4
    i32 heading;          // 0x10
    u8 pad14[0x10];
    i16 character_id; // 0x24
    u8 pad26[0x2];
    u8 current_level; // 0x28
    u8 hitpoints;     // 0x29
    u8 contact_index; // 0x2a
    u8 pad2b;
};

#define takeoverobjects ((TakeOver00637e50 *)g_unk01056cf8)

void FUN_00793000(void) {
    i32 index;
    i32 level;
    u8 character_index;
    GameObject_s *object;
    if (netclient != 0) {
        return;
    }
    level = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
    for (index = 0; index < g_unk01056cf0; ++index) {
        object = takeoverobjects[index].object;
        if (object == NULL) {
            continue;
        }
        takeoverobjects[index].position = object->last_safe_position;
        takeoverobjects[index].heading = object->movement_angle;
        if (object->p1158 != NULL && g_unk00ec6e5c != -1 && object->p1158->character_context == g_unk00ec6e5c && object->b24c != -1 &&
            (Unk00637cf0Area *)g_unk00ecbf04 != NULL && ((Unk00637cf0Area *)g_unk00ecbf04)->mask != 0 &&
            (((Unk00637cf0Area *)g_unk00ecbf04)->mask == CharacterMaskAll ||
             ((character_index = (u8)Area_CharIDInCurrentList((i16)object->character_id)) < 63 &&
              (((Unk00637cf0Area *)g_unk00ecbf04)->mask & ((u64)1 << character_index)) != 0))) {
            takeoverobjects[index].contact_index = takeoverobjects[index].object->b24c;
        } else {
            takeoverobjects[index].contact_index = 0xff;
        }
        takeoverobjects[index].hitpoints = takeoverobjects[index].object->current_hp;
        if (takeoverobjects[index].hitpoints == 0 && takeoverobjects[index].object->hitpoints != 0) {
            takeoverobjects[index].hitpoints = takeoverobjects[index].object->hitpoints;
        }
        takeoverobjects[index].current_level = (u8)level;
    }
}

struct GameObject_s;

void FUN_00793190(Unk0060de50Src *s, Unk0060de50Player *p) {
    if ((*(i32 *)&g_unk01056e5c) & 2) {
        if (p->b24c == 0 || p->b24c == 1) {
            ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].src = s;
            ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].f34 = 0.0f;
            for (i32 i = 0; i < 3; i++) {
                ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].r[i] = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
                f32 r = ((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].r[i];
                nuvec_s *pt = &((Unk006380a0Entry *)&g_unk01056c70)[p->b24c].pts[i];
                pt->x = s->f80;
                pt->z = s->f88;
                f32 a = s->f17c;
                pt->y = a + (s->f188 - a) * r;
            }
        }
    }
}
