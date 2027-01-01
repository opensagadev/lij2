// from lb1 gameapi/unk_006334f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);

struct nuvec_s;
extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
int qrand(void);

typedef struct AREADATA_s {
    u8 pad00[0x4];
    char dir[0x40]; // 0x4
    u8 pad44[0x7c];
    u32 flags; // 0xc0
    u8 padc4[0x4];
    u8 index; // 0xc8
    u8 padc9[0x75f];
} AREADATA;

typedef struct COINPACKET_s {
    u8 pad00[0x4];
    f32 scale; // 0x4
    u8 pad08[0x6];
    u8 active; // 0xe
    u8 pad0f;
    f32 double_score_timer; // 0x10
} COINPACKET;

struct GIZMOPICKUPTYPE_s {
    u8 pad00[0x15];
    u8 variants; // 0x15
    u8 pad16[0x1f7a];
    char code; // 0x1f90
    u8 pad1f91;
    u8 flags; // 0x1f92
    u8 pad1f93;
};

struct GIZMOPICKUPSYS_s;
extern GIZMOPICKUPSYS_s *GizmoPickupSys;
extern i32 BonusArea;

struct GameObject_s {
    u8 pad00[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x40];
    f32 scale; // 0xa8
    u8 padac[0x14c];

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

    u8 pad9e8[0x14];
    struct COINPACKET_s *coin_packet; // 0x9fc
    u8 pada00[0x780];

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

    u8 pad1188[0xf8];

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

    u8 pad1290[0xd60];
    nuvec_s collision_position; // 0x1ff0
};

typedef struct nuvec_s NUVEC;
struct nugscn_s;

struct Unk_WorldInfo5220Entry {
    u8 pad00[0x14];
    char type_code; // 0x14
    u8 pad15[0xd];
    u16 rot_z; // 0x22
    u8 b24;    // 0x24
    u8 pad25[0x17];
    nuvec_s position; // 0x3c
    u8 pad48[0x42];
    u8 b16; // 0x8a
    u8 pad8b;

    union {
        struct {
            u16 state_bit0 : 1;  // 0x18
            u16 enabled : 1;     // bit 1
            u16 visible : 1;     // bit 2
            u16 collected : 1;   // bit 3
            u16 state_bits4 : 3; //
            u16 activated : 1;   // bit 7
            u16 state_hi : 8;    //
        };

        u16 state; // 0x18
    };

    u8 pad8e[0xa];
    f32 shadow_y; // 0x98
    u8 pad9c[0x2];
    u16 rot_x; // 0x9e
    u8 pada0;
    u8 type_index; // 0xa1
    u16 s26;       // 0xa2
    f32 f28;       // 0xa4
};

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct AREADATA_s *area; // 0x130
    u8 pad134[0xc];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x5284];
};

typedef struct nugscn_s {
    u8 pad00[0x20c];
} NUGSCN;

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    char *text;               // 0x0
    nuvec_s *position;        // 0x4
    nuvec_s *target_position; // 0x8
    f32 scale;                // 0xc
    u8 pad10[0x8];
    u32 flags;    // 0x18
    f32 duration; // 0x1c
    u8 pad20[0x30];
} ADDGAMEMSG;

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x0
    u8 pad04[0x4];
    u16 count; // 0x8
    u8 pad0a[0x6];
};

struct GameObject_s;
i32 qrand(void);
struct WORLDINFO_s;

static i32 FindPickupTypeIndex(u8 type_code) {
    i32 index;
    for (index = 0; index < GizmoPickupSys->count; ++index) {
        if ((*(u8 **)GizmoPickupSys)[index * 0x4c + 0x14] == type_code) {
            return index;
        }
    }
    return 0;
}

struct Unk_WorldInfo5220Entry;
extern AREADATA *ADataList;
extern i32 AREACOUNT;

f32 FUN_008ba470(i32 area) {
    if (area >= 0 && area < AREACOUNT) {
        u32 flags = ADataList[area].flags;
        if (flags & 0x200) {
            return 6.0f;
        }
        if (flags & 1) {
            if (BonusArea != 0) {
                return 3.0f;
            }
            return 5.0f;
        }
    }
    return 1.0f;
}

extern f32 g_unk009ca98c;
extern nuvec_s g_unk01084150;
extern "C" void FUN_00616e30(void);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

i16 NuPortalWhichRoom(struct NUGSCN_s *, struct nuvec_s *);
typedef i16 (*NuPortalWhichRoom_fn)(nugscn_s *scene, nuvec_s *pos);

// from lij1 legoapi/gizmopickups.cpp
#include <new>
struct area_data_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

enum AREA_FLAGS {
    AREAFLAG_VEHICLE_AREA = 0x1,                                            /* vehicle_area */
    AREAFLAG_ENDING_AREA = 0x2,                                             /* ending_area */
    AREAFLAG_BONUS_AREA = 0x4,                                              /* bonus_area */
    AREAFLAG_SINGLE_BUFFER = 0x8,                                           /* single_buffer */
    AREAFLAG_MINIKIT = 0x10,                                                /* minikit */
    AREAFLAG_TEST_AREA = 0x20,                                              /* test_area */
    AREAFLAG_HUB_AREA = 0x40,                                               /* hub_area */
    AREAFLAG_NO_CHARACTER_COLLISION = 0x80,                                 /* nocharactercollision(s), no_character_collision(s) */
    AREAFLAG_SUPER_BONUS = 0x100,                                           /* the bit super_bonus_area adds to AREAFLAG_BONUS_AREA */
    AREAFLAG_SUPER_BONUS_AREA = AREAFLAG_SUPER_BONUS | AREAFLAG_BONUS_AREA, /* super_bonus_area */
    AREAFLAG_NOPICKUPGRAVITY = 0x200,                                       /* nopickupgravity */
    AREAFLAG_OVERRIDE_THINGS_SCENE = 0x400,                                 /* override_things_scene */
    AREAFLAG_NO_GOLD_BRICK = 0x800,                                         /* no_gold_brick */
    AREAFLAG_NO_FREEPLAY = 0x1000,                                          /* no_freeplay */
    AREAFLAG_NO_COMPLETION_POINTS = 0x2000                                  /* no_completion_points */
};

typedef struct area_data_s {
    u8 pad00[0x7c];
    u16 flags; // 0x7c
    u8 pad7e[0x2e];
} AREA_DATA;

void AdjustPickupDrawDistance(i32 version, i32 area, f32 *distance) {
    if (version > 6) {
        return;
    }
    if (version <= 5 && *distance < 10.0f) {
        *distance = 10.0f;
    }
    if (area >= 0 && area < AREACOUNT && (ADataList[area].flags & AREAFLAG_VEHICLE_AREA) != 0 && (f64)*distance < 100.0) {
        *distance = 100.0f;
    }
}

void GizmoPickup_Init(WORLDINFO_s *world, Unk_WorldInfo5220Entry *pickup) {
    pickup->type_index = FindPickupTypeIndex(pickup->type_code);
    FUN_00616e30();
    f32 y = GameShadow(NULL, &pickup->position, g_unk009ca98c, -1);
    pickup->shadow_y = y;
    if (y != 2000000.0) {
        if (pickup->position.y <= y) {
            pickup->shadow_y = 2000000.0f;
        } else {
            FindAnglesZX(&g_unk01084150, &pickup->rot_x, &pickup->rot_z);
        }
    }
    pickup->state = (pickup->state & ~0x18) | 7;
    if (GizmoPickupSys->types[pickup->type_index].variants > 0) {
        pickup->b16 = qrand() / (0xffff / GizmoPickupSys->types[pickup->type_index].variants + 1);
    } else {
        pickup->b16 = 0;
    }
    pickup->b24 =
        world->current_gscn != NULL ? ((NuPortalWhichRoom_fn)NuPortalWhichRoom)((nugscn_s *)world->current_gscn, &pickup->position) : -1;
    pickup->s26 = qrand();
    pickup->f28 = 0.0f;
    pickup->state = (pickup->state & ~0x40) | 0x1;
}

struct GAMEMESSAGE_s {
    char *text; // 0x0
    u8 pad04[0x84];
    NUVEC target_position; // 0x88
    NUVEC position;        // 0x94
    u8 pada0[0x20];
    f32 duration; // 0xc0
    u8 padc4[0x14];
    u32 flags; // 0xd8
    u8 paddc[0x1c];
    u8 active; // 0xf8
    u8 padf9[0x1b];
};

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG_s *message);

extern struct AimMessageIndy g_unk00ecf930;

void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount, i32 max, f32 time) {
    if (object != 0 && object->coin_packet != 0) {
        if (object->coin_packet->active <= max) {
            if (object->coin_packet->active + amount < max) {
                object->coin_packet->active += amount;
            } else {
                object->coin_packet->active = max;
            }
        }
        object->coin_packet->double_score_timer = time;
    }
}

void ScoreMultiplier_DrawGameMessage(GameObject_s *object, GameObject_s *other) {
    char text[8];
    nuvec_s dir;
    ADDGAMEMSG msg;

    if (object != 0 && object->coin_packet != 0 && object->coin_packet->active > 1) {
        NuSPrintf(text, "x%i", object->coin_packet->active);
        msg = (*(ADDGAMEMSG *)&g_unk00ecf930);
        msg.scale = 1.5f;
        msg.position = &other->collision_position;
        msg.text = text;
        NuVecSub(&dir, &other->collision_position, &object->collision_position);
        NuVecNorm(&dir, &dir);
        NuVecScale(&dir, &dir, 0.2f);
        NuVecAdd(&dir, &dir, msg.position);
        msg.target_position = &dir;
        msg.flags = 0x8017;
        msg.duration = 0.1875f;
        ((FUN_008dd1d0_fn)FUN_008dd1d0)(&msg);
    }
}
