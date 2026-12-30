// from lb1 batman/gameai_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct AICREATURE_s;
struct AIPACKET_s;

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

    u8 pad200[0x57];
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

    u8 pad141c[0x128];
    f32 f1544; // 0x1544
    u8 pad1548[0x100];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct AISYS_s;
struct AISCRIPT_s;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AISCRIPTPROCESS_s;
struct AIAREA_s;

struct AIAREA_s {
    // size 0x40
    char name[0x10];
    u8 pad10[0x28];
    AISYS_s *system; // 0x38
    u8 pad3c[0x4];
};

struct Unk_AIPacketObj {
    u8 pad00[0x1fc];

    union {
        u32 flags; // 0x1fc, bit 0: in use

        struct {
            u32 : 7;
            u32 player_controlled : 1; // 0x80
        };
    };

    u8 pad200[0x70];
};

struct AIGROUP_s {
    u8 pad00[0x50];

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    };

    u8 pad54[0xf0];
};

struct AISYS_s {
    u8 pad00[0x244];
    AIAREA_s *areas;      // 0x244
    AIGROUP_s groups[16]; // 0x248
    u8 pad1688[0x1c];
};

typedef struct AISTATE_s {
    u8 pad00[0x18];
    char *name; // 0x18
    u8 pad1c[0x8];
} AISTATE;

typedef struct AISCRIPT_s {
    u8 pad00[0x8];
    char *name; // 0x8
    u8 pad0c[0x50];
} AISCRIPT;

typedef struct AISCRIPTPROCESS_s {
    u8 pad00[0xcc];
} AISCRIPTPROCESS;

typedef APIOBJECT_s *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);
struct nuvec_s;
typedef struct nuvec_s NUVEC;

struct LEVELSCRIPTPROCESS_s {
    char name[0x10]; // 0x0

    union {
        AISCRIPTPROCESS_s processor; // 0x10
        u8 pad10[0xcc];
    };
};

typedef struct AREADATA_s {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x3c];
} AREADATA;

struct GIZMOSYS_s;

typedef struct GIZMOSYS_s {
    u8 pad00[0x8];
    u16 flags; // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

struct GameObject_s;
i32 NuStrCpy(char *dst, const char *src);

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

struct WORLDINFO_s {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0x21c];
    GIZMOSYS_s *gizmo_sys; // 0x354
    void *p2b10;           // 0x358
    u8 pad35c[0xe4];
    AISYS_s *aisys;                 // 0x440
    i32 processor_count;            // 0x444
    u8 processors[0x4780 - 0x2c00]; // 0x448
    void *ai_path_cnx_control_sys;  // 0x1fc8
    void *ai_path_cnx_helper_sys;   // 0x1fcc
    u8 pad1fd0[0x33f8];
};

extern WORLDINFO_s *WORLD;

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);

struct AiMaskEntry {
    u32 cur0; // 0x0
    u32 cur1; // 0x4
    u32 src0; // 0x8
    u32 src1; // 0xc
    u8 pad10[0x18];
};

struct AiMaskGroup {
    u8 pad00[0x12];
    u16 count; // 0x12
    u8 pad14[0x6c];
    AiMaskEntry *entries; // 0x80
};

struct AiMaskList {
    u8 count; // 0x0
    u8 pad01[0x3];
    AiMaskGroup **groups; // 0x4
};

struct AiMaskOwner {
    u8 pad00[0x21c];
    AiMaskList *list; // 0x21c
};

void AiApplyMask(struct AiMaskOwner *sys_);

struct Unk4467c0Obj {
    u8 pad00[0x48];
    u32 f1f8; // 0x48
    u32 f1fc; // 0x4c
    u8 pad50[0x1e];
    u8 b257; // 0x6e
    u8 pad6f[0x23];
    NUVEC pos; // 0x92
    u8 pad9e[0x1db2];
    f32 f1544; // 0x1e50
    u8 pad1e54[0x3e4];
    u64 mask;
    u8 pad_2248[0x88]; // 0x2238
};

struct Unk4467c0Area {
    u8 pad00[0x10];
    NUVEC pos; // 0x10
    f32 w;     // 0x1c
    f32 h;     // 0x20
    f32 d;     // 0x24
    i16 rot;   // 0x28
    u8 flags;  // 0x2a
    u8 pad2b[0x15];
};

struct Unk4467c0Sub {
    u8 pad00[0x244];
    Unk4467c0Area *areas; // 0x244
};

struct Unk4467c0World {
    u8 pad00[0x440];
    Unk4467c0Sub *sub; // 0x440
};

struct Unk449f70Obj;
struct WORLDINFO_s;

void GameAIUpdateArea(Unk4467c0Area *area) {
    i32 idx = area - ((Unk4467c0World *)WORLD)->sub->areas;
    area->flags &= 0xf8;
    Unk4467c0Obj *o = (Unk4467c0Obj *)(struct Unk449f70Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->f1fc & 1) && (o->f1fc & 0x2000)) {
            if (o->b257 != 0 && !(o->f1544 > 0.0f) && !(o->f1fc & 0x80)) {
                continue;
            }
            NUVEC d;
            NuVecSub(&d, &o->pos, &area->pos);
            NuVecRotateY(&d, &d, -area->rot);
            if (d.x >= -area->w && (f64)d.y >= (f64)-0.1f && d.z >= -area->d && d.x <= area->w && d.y <= area->h && d.z <= area->d) {
                o->mask |= (u64)1 << idx;
                if (o->f1fc & 0x80) {
                    area->flags |= 1;
                }
                if (o->f1f8 & 1) {
                    area->flags |= 4;
                } else if (!(o->f1f8 & 4)) {
                    area->flags |= 2;
                }
            } else {
                o->mask &= ~((u64)1 << idx);
            }
        }
    }
}

void AIPathCnxControlSysReset(struct ai_control_system_s *sys);

typedef struct ai_control_system_s {
    u8 pad00[0x18];
} AI_CONTROL_SYSTEM;

struct Unk449f70Obj {
    u8 pad00[0x1f8];
    u32 f1f8; // 0x1f8
    u8 f1fc;  // 0x1fc
    u8 pad1fd[0x144b];
};

i32 AISysSetLevelPath(AISYS_s *sys, const char *name);

AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);

void AIScriptProcessorInit(AISYS_s *sys, AIPACKET_s *ai, AISCRIPTPROCESS_s *process, AICREATURE_s *a, char *name, char *c, i32 d,
                           AISCRIPT_s *script, AISTATE_s *state);

void LevelScriptReStoreProgress(struct WORLDINFO_sLij1_80ed00 *, struct LEVELSCRIPTPROCESS_s *);
typedef void (*LevelScriptReStoreProgress_fn)(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *process);

void AiApplyMask(struct AiMaskOwner *);
typedef void (*AiApplyMask_fn)(AISYS_s *sys);

void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, struct Unk5e2130Buf *b);
void InitAICreatures(AISYS_s *sys);
void ResetAICreatures(AISYS_s *sys);

void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, struct GIZFLOW_s *giz_flow, WORLDINFO_s *world);

extern i32 g_unk00e01470;
extern i32 g_unk00e01474;

void GameAISysReset(AISYS_s *system) {
    if (system == NULL) {
        return;
    }

    AISysSetLevelPath(system, NULL);

    WORLD->processor_count = 0;
    for (i32 script_index = 0; script_index < 32; ++script_index) {
        char script_name[32];
        if (script_index != 0) {
            sprintf(script_name, "Level%d", script_index);
        } else {
            sprintf(script_name, "Level");
        }

        if (AIScriptFind(WORLD->aisys, script_name, 0, 1, 0) == NULL) {
            continue;
        }

        AIScriptProcessorInit(system, NULL, &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count].processor, NULL,
                              script_name, NULL, 0, NULL, NULL);
        NuStrCpy(((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count].name, script_name);
        ((LevelScriptReStoreProgress_fn)LevelScriptReStoreProgress)(WORLD,
                                                                    &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]);
        ++WORLD->processor_count;
    }

    ((AiApplyMask_fn)AiApplyMask)(system);
    AIPathCnxControlSysReset((ai_control_system_s *)WORLD->ai_path_cnx_control_sys);
    AIPathCnxHelperSysReset(WORLD, (struct Unk5e2130Buf *)WORLD->ai_path_cnx_helper_sys);
    InitAICreatures(system);
    ResetAICreatures(system);
    if (WORLD->processor_count != 0) {
        GizmoSysAddGizmos(WORLD->gizmo_sys, (struct GIZFLOW_s *)WORLD->p2b10, WORLD);
    }
    g_unk00e01474 = g_unk00e01470 = -1;
}
