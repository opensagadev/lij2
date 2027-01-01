// from lb1 gameapi/unk_005a63c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct GIZOBSTACLE_s;
struct GIZOBSTACLE_s;
struct Unk5a64b0Entry;

struct Unk5a64b0Block {
    Unk5a64b0Entry *entries;
};

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s {
    u8 pad00[0x8];

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    };

    u8 pad3c[0x1a0];
    f32 radius; // 0x1dc
    u8 pad1e0[0x18];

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

    u8 pad9c0[0xa];
    u16 start_angle; // 0x9ca
    u8 pad9cc[0x18];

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

    u8 pad141c[0x128];
    f32 f1544; // 0x1544
    u8 pad1548[0x100];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;

struct nuhspecial_s {
    u8 pad00[0xc];
};

struct GIZMOSYS_s;
struct GIZMO_s;
struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad00[0x2b0c];
    GIZMOSYS_s *gizmo_sys; // 0x2b0c
    u8 pad2b10[0x28b8];
};

extern WORLDINFO_s *WORLD;
extern GAMECAMERA_s *GameCam;

i32 NuStrICmp(const char *a, const char *b);

extern "C" i32 lb1_fn_GetSfxId(const char *name);
extern i32 LEGOCONTEXT_TECHNO;

typedef struct GAMECAMERA_s {
    u8 pad00[0x128];
    NUVEC target; // 0x128
    u8 pad134[0x10c];
} GAMECAMERA;

typedef struct GIZMO_s {
    u8 pad00[0x8];
} GIZMO;

typedef struct GIZMOSYS_s {
    u8 pad00[0x8];
    u16 flags; // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

typedef struct TECHNO_s {
    u8 pad00[0x40];
    char name[0x10]; // 0x40
    u8 pad50[0x28];
    struct TECHNOTYPE *type; // 0x78
    u8 pad7c[0x6];
    u8 b82; // 0x82
    u8 pad83[0x49];
} TECHNO;

struct TECHNOTYPE;
extern TECHNOTYPE **g_unk00ec71b4;

struct Unk5a6520Inner {
    u8 pad00[0x16];
    u16 f12; // 0x16
};

struct Unk5a6520Obj {
    u8 pad00[0xe4];
    Unk5a6520Inner *inner; // 0xe4
};

struct Unk5a64b0Entry {
    i32 f0; // 0x0
    u8 pad_pad04[0x4];
    u8 pad04[0x90];
    i32 name1; // 0x94
    i32 name2; // 0x98
    i16 sfx1;  // 0x9c
    i16 sfx2;  // 0x9e
};

void FUN_007b4f70(Unk5a64b0Block *b) {
    if (b != 0 && b->entries != 0 && b->entries->f0 != 0) {
        (*(i32 *)&g_unk00ec71b4) = (i32)b;
        Unk5a64b0Entry *e = b->entries;
        while (e != 0 && e->f0 != 0) {
            e->sfx1 = e->name1 ? lb1_fn_GetSfxId((char *)e->name1) : -1;
            e->sfx2 = e->name2 ? lb1_fn_GetSfxId((char *)e->name2) : -1;
            e++;
        }
    }
}

u8 FUN_007b4ff0(Unk5a6520Obj *obj, u8 mask) {
    if ((*(i32 *)&g_unk00ec71b4) != 0 && obj != 0) {
        return obj->inner->f12 & mask;
    }
    return 0;
}

struct WORLDINFO_s;
extern f32 FRAMETIME;

struct TechnoTarget_s {
    u8 pad00[0xbc];
};

struct GameObject_s;
struct nuhspecial_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);
extern u32 g_unk00ec63c4;
extern i32 g_unk00ec66fc;
extern f32 g_unk01059890[];
extern u32 g_unk00ec63c8;
void *Technos_FindTgt(TechnoTarget_s *techno);
extern i32 obstacle_gizmotype_id;
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 control);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void Hint_SetComplete(i32 id);

void FUN_007b51a0(char *t, char *o) {
    *(f32 *)(t + 0xe0) = 0.0f;
    i32 linked = 0;
    i32 hold = 0;
    if (o != 0) {
        if ((o[0x1fc] & 0x1ff0) == 0 && o[0x1d24] == 2) {
            *(f32 *)(t + 0xe0) = 1.0f;
        } else {
            i32 **gizmo = *(i32 ***)(t + 0x15c);
            if (gizmo != 0 && t[0x105] == 3 && ((u8 *)gizmo)[6] == obstacle_gizmotype_id) {
                char *g = *(char **)gizmo;
                linked = *(i32 *)(*(char **)(g + 0xa0) + 0x14);
                if ((t[0x108] & 1) == 0 && g[0x15c] == 4) {
                    hold = 1;
                }
            }
            switch (*(u8 *)(t + 0x104)) {
                case 0: {
                    u32 b = g_unk00ec63c8;
                    u32 m = *(u32 *)(*(char **)(o + 0x1730) + 4) & (g_unk00ec63c4 | b);
                    if (m == b) {
                        *(f32 *)(t + 0xe0) = 1.0f;
                    } else if (m == g_unk00ec63c4) {
                        *(f32 *)(t + 0xe0) = -1.0f;
                        if ((t[0x108] & 1) == 0) {
                            Hint_SetComplete(g_unk00ec66fc);
                        }
                    } else if (hold && linked != 0) {
                        *(f32 *)(t + 0xe0) = -1.0f;
                        t[0x8b] |= 0x20;
                    }
                    break;
                }
                case 1:
                    *(f32 *)(t + 0xe0) = (*(char **)(o + 0x1730))[0x90] & 8 ? 1.0f : 0.0f;
                    break;
                case 2:
                    if ((*(u8 *)(*(char **)(t + 0xe4) + 0x16) & 0x10) != 0) {
                        u32 m = *(u32 *)(*(char **)(o + 0x1730) + 4) & (g_unk00ec63c4 | g_unk00ec63c8);
                        if (m == g_unk00ec63c8) {
                            *(f32 *)(t + 0xe0) = 1.0f;
                        } else if (m == g_unk00ec63c4) {
                            *(f32 *)(t + 0xe0) = -1.0f;
                            if ((t[0x108] & 1) == 0) {
                                Hint_SetComplete(g_unk00ec66fc);
                            }
                        }
                    }
                    if (*(f32 *)(t + 0xe0) == 0.0f) {
                        f32 a = *(f32 *)(*(char **)(o + 0x1730) + 0x3c);
                        *(f32 *)(t + 0xe0) = a;
                        if (a == 0.0f && hold && linked != 0) {
                            t[0x8b] |= 0x20;
                            *(f32 *)(t + 0xe0) = -1.0f;
                        }
                        if ((*(u32 *)(o + 0x85c) & 0x200000) != 0) {
                            *(f32 *)(t + 0xe0) = -*(f32 *)(t + 0xe0);
                        }
                    }
                    break;
                case 3:
                    *(f32 *)(t + 0xe0) = *(f32 *)(*(char **)(o + 0x1730) + 0x30);
                    break;
                case 4:
                    *(f32 *)(t + 0xe0) = *(f32 *)(*(char **)(o + 0x1730) + 0x2c);
                    break;
            }
        }
    }
    if ((t[0x108] & 1) != 0 && *(f32 *)(t + 0xe0) < 0.0f) {
        *(f32 *)(t + 0xe0) = 0.0f;
    }
    if (*(char **)(t + 0x15c) == 0) {
        Technos_FindTgt((TechnoTarget_s *)t);
    }
    if (t[0x105] == 3 && (*(u8 *)(*(char **)(t + 0x15c) + 6)) == obstacle_gizmotype_id) {
        char *g = **(char ***)(t + 0x15c);
        if (t[0x104] == 2 && o != 0 && (o[0x6c] == 0 || o[0x6c] == 1)) {
            f32 step;
            if (((*(u8 *)(*(char **)(t + 0xe4) + 0x16) & 0x10) != 0 &&
                 (*(u32 *)(*(char **)(o + 0x1730) + 4) & (g_unk00ec63c4 | g_unk00ec63c8)) != 0) ||
                *(f32 *)(*(char **)(o + 0x1730) + 0x3c) != 0.0f) {
                step = FRAMETIME * 3.0;
            } else {
                step = FRAMETIME + FRAMETIME;
            }
            g_unk01059890[o[0x6c]] = SeekLinearF(g_unk01059890[o[0x6c]], *(f32 *)(t + 0xe0), step);
            GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)g, g_unk01059890[o[0x6c]]);
        } else {
            GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)g, *(f32 *)(t + 0xe0));
        }
        if (g[0x15c] != 4 && o != 0 && *(i32 *)(*(char **)(g + 0xa0) + 0x14) == 2) {
            o[0x9db] = -1;
            if (*(f32 *)(t + 0x6c) > 0.0f) {
                GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
            }
            if ((t[0x108] & 8) != 0) {
                t[0x8b] &= 0xfe;
            }
        }
    }
}

typedef struct TECHNOTYPE {
    char *name; // 0x0
    u8 pad04[0x18];

    struct {
        i16 id;
        i16 s02;
        i32 pad[4];
    } slots[6]; // 0x1c

    u8 pad94[0x10];
} TECHNOTYPE;

struct TechnoViewFlags {
    u8 pad00[0x16];
    u16 flags; // 0x12
};

struct TechnoViewTech {
    u8 pad00[0xe4];
    TechnoViewFlags *type; // 0x78
};

struct TechnoViewInfo {
    u8 pad00[0x204];
    u8 f13c; // 0x204
    u8 pad205[0xf];
    u32 f148; // 0x214
};

struct TechnoViewOwner {
    u8 pad00[0x2c];
    TechnoViewInfo *info; // 0x2c
};

struct TechnoViewExtra {
    u8 pad00[0x18];
    u8 f14; // 0x18
};

struct TechnoViewWorld {
    u8 pad00[0x174c - 0x0];
    TechnoViewExtra *extra;
    u8 pad1750[0x1fd0 - 0x1750];
    TechnoViewOwner *owner;
    u8 pad1fd4[0x30c4 - 0x1fd4]; // 0x30c0
};

void FUN_007b51a0(char *t, char *o);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void *FUN_007b6320(char *obj);

TECHNOTYPE *FUN_007b5600(char *name) {
    if (name != NULL && *g_unk00ec71b4 != NULL) {
        for (TECHNOTYPE *type = *g_unk00ec71b4; type != NULL && type->name != NULL; type++) {
            if (!NuStrICmp(name, type->name)) {
                return type;
            }
        }
    }
    return NULL;
}

i32 GizTechno_CanUseTechno(GameObject_s *obj, TECHNO_s *techno_) {
    TechnoViewWorld *world = (TechnoViewWorld *)obj;
    TechnoViewTech *techno = (TechnoViewTech *)techno_;
    if (world && techno) {
        u16 flags = techno->type->flags;
        if (flags & 2) {
            if (world->extra && (world->extra->f14 & 0x20)) {
                return 1;
            }
            return world->owner->info->f13c & 1;
        }
        if (!(flags & 0x80)) {
            return 1;
        }
        return (world->owner->info->f148 >> 26) & 1;
    }
    return 0;
}

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo);
void *Technos_FindTgt(struct TechnoTarget_s *techno);

struct TechnoWorldView {
    u8 pad00[0x2b0c];
    GIZMOSYS_s *gizmo_sys; // 0x2b0c
};

char *FUN_007b5780(char *obj) {
    if (LEGOCONTEXT_TECHNO != -1 && obj) {
        char *o = *(char **)(obj + 0xdc);
        if (o && *(i16 *)(o + 0x854) == LEGOCONTEXT_TECHNO && *(char **)(o + 0x830) == obj) {
            return o;
        }
    }
    return 0;
}

struct TechnoSteerView {
    u8 pad00[0xc8];
    f32 x5c; // 0xc8
    u8 padcc[0x4];
    f32 x64; // 0xd0
    u8 padd4[0x1c70];
    f32 out0, out1, out2; // 0x1d44
    u8 pad1d50[0x288];
    f32 x68, x6c, x70; // 0x1fd8
    u8 pad1fe4[0x948];
    TechnoSteerView *target; // 0x292c
};

i32 FUN_007b57c0(TechnoSteerView *obj) {
    TechnoSteerView *t = obj->target;
    if (t != 0 && (*(u8 *)(*(char **)((char *)t + 0xe4) + 0x12) & 0x1ff0)) {
        obj->x70 = 0.0f;
        obj->x6c = 0.0f;
        obj->x68 = 0.0f;
        obj->out2 = 0.0f;
        obj->out1 = 0.0f;
        obj->out0 = 0.0f;
        return 0;
    }
    obj->out0 = (t->x5c - obj->x5c) * 5.0;
    obj->out2 = (t->x64 - obj->x64) * 5.0;
    return 0;
}

// from lb1 gameapi/unk_005a63c0.cpp
struct FRAME_PAD;
struct TECHNOTYPE;
struct TechnoType_005a7e40;
struct nuspecial_s;
struct nupad_s;
struct nugscn_s;

typedef struct nuvec_sLb1_7b5d40 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_7b5d40;

struct GAMEPAD_s;

struct GameObject_sLb1_7b5d40 {
    u8 pad00[0x5c];
    nuvec_sLb1_7b5d40 position; // 0x5c
    u8 pad68[0x194];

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

    u8 pad200[0x630];

    union {
        void *context_object;                    // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;             // 0x9bc
        struct GIZPANEL_s *gizpanel;             // 0x9bc
        struct GRAPPLE_s *grapple;               // 0x9bc
        struct LEDGE_s *ledge;                   // 0x9bc
        struct LEVER_s *lever;                   // 0x9bc
        struct SIGNAL_s *signal;                 // 0x9bc
        struct TECHNO_sLb1_7b5d40 *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope;           // 0x9bc
        struct TUBE_s *tube;                     // 0x9bc
        struct ZIPUP_s *zipup;                   // 0x9bc
        nuvec_sLb1_7b5d40 *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad834[0x1b];
    char character_context; // 0x84f
    u8 pad850[0xee0];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x518];
};

struct nuvec_sLb1_7b5d40;
typedef struct nuvec_sLb1_7b5d40 NUVECLb1_7b5d40;

struct nuhspecial_sLb1_7b5d40 {
    struct nugscn_s *scene;      // 0x0
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nugscn_s {
    u8 pad00[0x20c];
} NUGSCN;

extern i32 LEGOCONTEXT_TECHNO;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x5c];
};

typedef struct TECHNO_sLb1_7b5d40 {
    u8 pad00[0x40];
    char name[0x10];            // 0x40
    nuvec_sLb1_7b5d40 position; // 0x50
    u8 pad5c[0x10];
    f32 f6c; // 0x6c
    u8 pad70[0x8];
    struct TECHNOTYPE *type; // 0x78
    i16 s7c;                 // 0x7c
    u8 pad7e[0x4];
    u8 b82;  // 0x82
    u8 b83;  // 0x83
    i32 i84; // 0x84
    u8 pad88[0x4];
    char name8c[0x10]; // 0x8c
    char name9c[0x1c]; // 0x9c
    u8 padb8[0xa4];
    struct GameObject_sLb1_7b5d40 *pb8; // 0x15c
    u8 pad160[0x8];
    f32 fc4; // 0x168
    u8 pad16c[0x4];
} TECHNOLb1_7b5d40;

struct GameObject_sLb1_7b5d40;
struct nuhspecial_sLb1_7b5d40;
extern struct GameObject_s *Player[];

struct TechnoView_005a7bd0 {
    u8 pad00[0x78];
    TechnoType_005a7e40 *type; // 0x78
    u8 pad7c[0x89];
    u8 target_mode; // 0x105
    u8 pad106[0x56];
    void *controlled_object; // 0x15c
    u8 pad160[0x10];
};

int NuSpecialCompare(struct nuhspecial_s *, struct nuhspecial_s *);
typedef i32 (*NuSpecialCompare_fn)(nuhspecial_sLb1_7b5d40 *a, nuhspecial_sLb1_7b5d40 *b);

i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_, struct GameObject_s **operator_object_) {
    GameObject_sLb1_7b5d40 **operator_object = (GameObject_sLb1_7b5d40 **)operator_object_;
    GAMEPAD_s **pad = (GAMEPAD_s **)pad_;
    if (LEGOCONTEXT_TECHNO == -1) {
        return 0;
    }
    for (i32 index = 0; index < 32; ++index) {
        if (((GameObject_sLb1_7b5d40 **)&Player)[index] != 0 &&
            ((GameObject_sLb1_7b5d40 **)&Player)[index]->character_context == LEGOCONTEXT_TECHNO &&
            ((GameObject_sLb1_7b5d40 **)&Player)[index]->techno != 0) {
            TechnoView_005a7bd0 *techno = (TechnoView_005a7bd0 *)((GameObject_sLb1_7b5d40 **)&Player)[index]->techno;
            if ((techno->target_mode == 2 &&
                 ((NuSpecialCompare_fn)NuSpecialCompare)((nuhspecial_sLb1_7b5d40 *)target,
                                                         (nuhspecial_sLb1_7b5d40 *)techno->controlled_object) != 0) ||
                ((GameObject_sLb1_7b5d40 **)&Player)[index]->techno->pb8 == target) {
                if (pad != 0) {
                    *pad = ((GameObject_sLb1_7b5d40 **)&Player)[index]->p112c;
                }
                if (operator_object != 0) {
                    *operator_object = ((GameObject_sLb1_7b5d40 **)&Player)[index];
                }
                return 1;
            }
        }
    }
    return 0;
}

// from lb1 gameapi/unk_005a63c0.cpp
extern i32 LEGOCONTEXT_TECHNO;

char *FUN_007b5df0(char *obj) {
    if (LEGOCONTEXT_TECHNO != -1 && obj) {
        char *o = *(char **)(obj + 0xdc);
        if (o && *(signed char *)(o + 0x9db) == LEGOCONTEXT_TECHNO && *(char **)(o + 0x830) == obj) {
            return o;
        }
    }
    return 0;
}

// from lb1 gameapi/unk_005a63c0.cpp
struct FRAME_PAD;
struct TECHNOTYPE;
struct nupad_s;
struct nupad_s;

typedef struct nuvec_sLb1_7b5ea0 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_7b5ea0;

struct GAMEPAD_s;

struct GameObject_sLb1_7b5ea0 {
    u8 pad00[0x5c];
    nuvec_sLb1_7b5ea0 position; // 0x5c
    u8 pad68[0x194];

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

    u8 pad200[0x630];

    union {
        void *context_object;                    // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;             // 0x9bc
        struct GIZPANEL_s *gizpanel;             // 0x9bc
        struct GRAPPLE_s *grapple;               // 0x9bc
        struct LEDGE_s *ledge;                   // 0x9bc
        struct LEVER_s *lever;                   // 0x9bc
        struct SIGNAL_s *signal;                 // 0x9bc
        struct TECHNO_sLb1_7b5ea0 *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope;           // 0x9bc
        struct TUBE_s *tube;                     // 0x9bc
        struct ZIPUP_s *zipup;                   // 0x9bc
        nuvec_sLb1_7b5ea0 *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad834[0x1b];
    char character_context; // 0x84f
    u8 pad850[0xee0];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x518];
};

struct nuvec_sLb1_7b5ea0;
typedef struct nuvec_sLb1_7b5ea0 NUVECLb1_7b5ea0;

typedef struct TECHNO_sLb1_7b5ea0 {
    u8 pad00[0x40];
    char name[0x10];            // 0x40
    nuvec_sLb1_7b5ea0 position; // 0x50
    u8 pad5c[0x10];
    f32 f6c; // 0x6c
    u8 pad70[0x8];
    struct TECHNOTYPE *type; // 0x78
    i16 s7c;                 // 0x7c
    u8 pad7e[0x4];
    u8 b82;  // 0x82
    u8 b83;  // 0x83
    i32 i84; // 0x84
    u8 pad88[0x4];
    char name8c[0x10]; // 0x8c
    char name9c[0x1c]; // 0x9c
    u8 padb8[0xa4];
    struct GameObject_sLb1_7b5ea0 *pb8; // 0x15c
    u8 pad160[0x8];
    f32 fc4; // 0x168
    u8 pad16c[0x4];
} TECHNOLb1_7b5ea0;

struct GameObject_sLb1_7b5ea0;
void Hint_SetComplete(i32 id);
void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32);
void PlaySfxById(int, struct nuvec_s *);
typedef void (*PlaySfxById_fn)(i32 sfx_id, nuvec_sLb1_7b5ea0 *position);
extern i32 g_unk00ec66f4;

struct ViewA_005a7d20 {
    u8 pad00[0xe4];
    char *p78; // 0xe4
    u8 pade8[0xf];
    u8 f8b; // 0xf7
};

void FUN_007b5ea0(ViewA_005a7d20 *a, GameObject_sLb1_7b5ea0 *b) {
    a->f8b |= 0x10;
    ((FUN_0078ed40_fn)FUN_0078ed40)(b->p112c->pad, 2, 0);
    ((PlaySfxById_fn)PlaySfxById)(*(i16 *)(a->p78 + 0xa0), (nuvec_sLb1_7b5ea0 *)((char *)b + 0x1ff0));
    if (b->flags1fc & 0x1ff0) {
        Hint_SetComplete(g_unk00ec66f4);
    }
}

void *FUN_007b6320(char *obj) {
    if (obj == 0) {
        return 0;
    }
    if (*(void **)(obj + 0x15c) == 0) {
        Technos_FindTgt((struct TechnoTarget_s *)obj);
    }
    switch (*(u8 *)(obj + 0x105)) {
        case 1:
            return *(char **)(obj + 0x15c) + 0x1ff0;
        case 2:
            return NuSpecialGetPos(*(nuhspecial_s **)(obj + 0x15c));
        case 3:
            return GizmoGetPos(((TechnoWorldView *)WORLD)->gizmo_sys, *(GIZMO **)(obj + 0x15c));
    }
    return 0;
}
