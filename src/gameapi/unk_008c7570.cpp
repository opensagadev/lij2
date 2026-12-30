// from lb1 gameapi/unk_006410f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
struct SuitRouteRecord;

struct SuitRouteList {
    SuitRouteRecord *items; // 0x0
    i32 count;              // 0x4
};

typedef struct nulisthdr_s {
    u8 pad00[0x8];
} NULISTHDR;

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

    u8 pad50[0x1e];
    char b257; // 0x6e
    u8 pad6f[0x245];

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

    u8 pad2b8[0x5a4];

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
    u8 pad98c[0xdc0];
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

    u8 pad1d04[0x1c4];
    i16 character_id; // 0x1ec8
    u8 pad1eca[0x2];
};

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
    u8 b4c; // 0x50
    u8 pad51[0x3];
};

extern SuitRouteList *g_itemTable;
extern i32 g_unk00ecf544;
extern i32 g_unk00ecf548;
extern i32 g_unk0105ff24;

struct ItemTable {
    char *items; // 0x0
    i32 count;   // 0x4
};

struct Item {
    u8 pad00[0x18];
    u32 flags; // 0x18
    u8 pad1c[0x30];
    i16 id0; // 0x4c
    u8 pad4e[0x1f78];
    i16 id1; // 0x1fc6
};

extern u32 g_itemMask;
extern i32 CharIDFromName(char *name);

void Unk_InitItemTable(char *items, i32 count) {
    if (items != 0 && count >= 1) {
        ((ItemTable *)g_itemTable)->items = items;
        ((ItemTable *)g_itemTable)->count = count;
        if (((ItemTable *)g_itemTable)->count > 0x20) {
            ((ItemTable *)g_itemTable)->count = 0x20;
        }
        for (i32 i = 0; i < ((ItemTable *)g_itemTable)->count; i++) {
            char *it = ((ItemTable *)g_itemTable)->items + i * 0x54;
            *(u8 *)(((ItemTable *)g_itemTable)->items + i * 0x54 + 0x50) = (u8)i;
            *(i16 *)(((ItemTable *)g_itemTable)->items + i * 0x54 + 0x4c) =
                (i16)CharIDFromName(*(char **)(((ItemTable *)g_itemTable)->items + i * 0x54));
            *(i16 *)(((ItemTable *)g_itemTable)->items + i * 0x54 + 0x4e) =
                (i16)CharIDFromName(*(char **)(((ItemTable *)g_itemTable)->items + i * 0x54 + 4));
        }
    }
}

i32 Unk_FindItemIndex(char *item) {
    ItemTable *t = (ItemTable *)g_itemTable;
    i32 count = t->count;
    i32 i = 0;
    char *p;
    if (count > 0) {
        p = t->items;
        do {
            if (p == item) {
                return i;
            }
            i++;
            p += 0x54;
        } while (i < count);
    }
    return -1;
}

char *Unk_FindItemByByte19(char key) {
    ItemTable *t = (ItemTable *)g_itemTable;
    i32 count = t->count;
    i32 i = 0;
    char *p;
    if (count > 0) {
        char *items = t->items;
        p = items + 0x1d;
        do {
            if (*p == key) {
                return items + i * 0x54;
            }
            i++;
            p += 0x54;
        } while (i < count);
    }
    return 0;
}

char *Unk_FindItemByIdsMask(i32 id, u32 mask) {
    ItemTable *t = (ItemTable *)g_itemTable;
    for (i32 i = 0; i < t->count; i++) {
        Item *p;
        if (id == -1 || (p = &((Item *)t->items)[i])->id0 == id || p->id1 == id) {
            if ((((Item *)((ItemTable *)g_itemTable)->items)[i].flags & mask) == mask) {
                return (char *)&((Item *)t->items)[i];
            }
        }
    }
    return 0;
}

char *Unk_FindItemByIds(i32 id) {
    ItemTable *t = (ItemTable *)g_itemTable;
    i32 i;
    i32 count = t->count;
    char *items;
    char *p;
    i = 0;
    if (count > 0) {
        items = t->items;
        p = items + 0x4e;
        do {
            if (*(i16 *)(p - 2) == id || *(i16 *)p == id) {
                return items + i * 0x54;
            }
            i++;
            p += 0x54;
        } while (i < count);
    }
    return 0;
}

i32 Unk_ItemMaskTest(char *item) {
    i32 i = Unk_FindItemIndex(item);
    if (i < 0) {
        return 0;
    }
    return (g_itemMask & (1u << i)) != 0;
}

void Hint_SetComplete(i32 id);
extern i32 g_unk00ec67c4;
extern i32 g_unk00ec67c8;

void FUN_008c78f0(GameObject_s *o) {
    if (o->flags1fc & 0x100) {
        if (g_unk0105ff24 == 0) {
            g_unk0105ff24 = 1;
            g_unk00ecf544 = o->p1144->b4c;
            g_unk00ecf548 = o->character_id;
        } else if (o->p1144 && g_unk0105ff24 == 1 && o->p1144->b4c != g_unk00ecf544) {
            g_unk0105ff24 = 2;
        }
        if (g_unk0105ff24 == 1) {
            Hint_SetComplete(g_unk00ec67c4);
        } else if (g_unk0105ff24 == 2) {
            Hint_SetComplete(g_unk00ec67c8);
        }
    }
}

struct GameObject_s;
extern GameObject_s *Player[8];

i32 FindPlayerWithMask(u32 mask) {
    for (i32 i = 0; i < 32; i++) {
        GameObject_s *p = (GameObject_s *)Player[i];
        u32 flags;
        if (p != 0 && ((flags = p->flags1fc) & 0x2000) != 0 && (u8)p->b257 == 0 && (flags & 0x80) != 0 && p->p1144 != 0 &&
            ((u32)p->p1144->flags14 & mask) == mask) {
            FUN_008c78f0((GameObject_s *)Player[i]);
            return 1;
        }
    }
    return 0;
}
