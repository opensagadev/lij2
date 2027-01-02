// from lb1 gameapi/unk_005c1280.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
struct nupad_s;
struct nupad_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct CHEAT_s {
    u8 pad00[0x8];
    u64 flags; // 0x8
} CHEAT_s;

struct nuvec_s;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    u64 flags; // 0x8
} CHARCONTEXTINFO;

extern CHEAT_s g_unk00dfb180[71];

typedef struct SOCKPOSITION_s {
    u8 pad00;
    i8 sock_index; // 0x1
    u8 pad02[0x29];
    u8 flags;     // 0x2b
    f32 distance; // 0x2c
    u8 pad30[0x8];
} SOCKPOSITION;

struct Unk_GameObject54_24 {
    u8 pad00[0x16c];
    f32 run_speed; // 0x16c
    u8 pad170[0x94];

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

    u8 pad208[0x8];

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

    u8 b150; // 0x21c
    u8 pad21d[0x1b];
};

struct Unk_GameObject54 {
    u8 pad00[0x10];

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

    u8 pad14[0x18];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

struct GameObject_s {
    u8 pad00[0x20];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;
    nuvec_s collision_max; // 0x2c
    u8 pad38[0x10];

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

    u8 pad50[0x1c];
    char b24c;       // 0x6c
    i8 ground_flags; // 0x6d
    char b257;       // 0x6e
    u8 pad6f[0x23];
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

    u8 pad860[0xeec];
    struct Unk_GameObject1144 *p1144;
    u8 pad1750[0x14];
    GameObject_s *p1158; // 0x1768
    u8 pad176c[0x168];
    f32 powerup_time; // 0x18d4
    u8 pad18d8[0x164];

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
    u8 pad1ee8[0xe8];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad_velocity[0x4];
    nuvec_s velocity; // 0x1fd4
    u8 pad1fe0[0x8];
    nuvec_s collision_position; // 0x1fec
    u8 pad1ff8[0x134];
    f32 radius;
    u8 pad_2130[0x1a0]; // 0x2128
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
typedef struct nuvec_s NUVEC;

struct WORLDINFO_s {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0xdc];
    struct SOCKSYS_s *sock_sys; // 0x214
    u8 pad218[0x51b0];
};

extern WORLDINFO_s *WORLD;

typedef struct SOCKSYS_s {
    u8 pad00[0x4];
    i32 count; // 0x4
} SOCKSYS;

void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);

static f32 FUN_0078c650(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x8000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x8000;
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
    return FUN_0078c650(angle + 0x8000);
}

i32 FUN_0078c510(f32 dx, f32 dy);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);

typedef struct AREADATA_s {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
} AREADATA;

struct GAMEMESSAGE_s;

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

    u8 pad1c[0x2c];
    u32 character_flags; // 0x48
    u8 pad4c[0x4];
};

struct HINT_s {
    u8 pad00[0x1e];
    u8 b16; // 0x1e
    u8 pad1f;
};

extern i32 g_unk00ec6364;
extern i32 g_unk00ec6368;
extern GameObject_s *Player[8];
extern GameObject_s *player;
extern GameObject_s *player2;
i32 qrand(void);
static f32 FUN_0078c650(i32 angle);
static f32 NuCosApprox(i32 angle);
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
u64 Cheats_CheckFlags(u64 flags);
extern i32 FreePlay;

// from lsw2 legogame/panel.cpp
#include <string.h>
#include <math.h>

typedef struct HINT {
    u8 pad00[0x2];
    unsigned char flags; /* 0x2, 1: the hint is shown one time only */ // 0x2
    u8 pad03[0x11];
} HINT;

extern HINT HintData[64];
extern "C" void ClearHintsAndDoneFlags(void);
extern "C" int Done_AnyToggle;
extern "C" int Done_AnyBuildIt;
extern "C" int Done_AnyForce;
extern "C" int Done_AnyVehicleTakeOver;
extern "C" int Done_AnyBeastTakeOver;
extern "C" int Done_ATATTakeOver;
extern "C" int Done_AnyGrabberTakeOver;
extern "C" int Done_AnyGetOut;
extern "C" int Done_AnyGrab;
extern "C" int Done_AnyDroidPanel;
extern "C" int Done_AnyBHDroidPanel;
extern "C" int Done_AnyStormTrooperPanel;
extern "C" int Done_AnyBountyHunterPanel;
extern "C" int Done_AnyZipUp;
extern "C" int Done_AnyTag;
extern "C" int Done_FirstTag;
extern "C" int Done_AnyPush;
extern "C" int Done_YodaTakeOver;
extern "C" int Done_AnyTowCable;
extern "C" int Done_AnyTeleport;
extern "C" int Done_AnyLever;
extern "C" int Done_AnyTorpedo;
extern "C" int Done_AnyBHHatThrow;

extern "C" void ClearHintsAndDoneFlags(void) {
    int i;

    Done_AnyToggle = 0;
    Done_AnyBuildIt = 0;
    Done_AnyForce = 0;
    Done_AnyVehicleTakeOver = 0;
    Done_AnyBeastTakeOver = 0;
    Done_ATATTakeOver = 0;
    Done_AnyGrabberTakeOver = 0;
    Done_AnyGetOut = 0;
    Done_AnyGrab = 0;
    Done_AnyDroidPanel = 0;
    Done_AnyBHDroidPanel = 0;
    Done_AnyStormTrooperPanel = 0;
    Done_AnyBountyHunterPanel = 0;
    Done_AnyZipUp = 0;
    Done_AnyTag = 0;
    Done_FirstTag = 0;
    Done_AnyPush = 0;
    Done_YodaTakeOver = 0;
    Done_AnyTowCable = 0;
    Done_AnyTeleport = 0;
    Done_AnyLever = 0;
    Done_AnyTorpedo = 0;
    Done_AnyBHHatThrow = 0;
    for (i = 0; i < 64; i++) {
        HintData[i].flags &= ~2;
    }
}

i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position) {
    nuvec_s total = {0.0f, 0.0f, 0.0f};
    f32 player_count = 0.0f;

    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != 0 && (Player[i]->flags1fc & 0x100)) {
            NuVecAdd(&total, &total, &Player[i]->position);
            player_count += 1.0f;
        }
    }

    if (player_count > 0.0f) {
        NuVecScale(position, &total, 1.0f / player_count);
        if (socket_position != 0) {
            ComplexSockPosition(WORLD->sock_sys, position, -1, -1, socket_position);
        }
        return 1;
    }

    if (socket_position != 0) {
        socket_position->sock_index = -1;
    }
    return 0;
}

struct CHARACTERDATA_s {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x40];
};

struct Unk00a94740 {
    i32 count; // 0x0
    u8 pad04[0x18];
    i16 *character_entry; // 0x1c
};

i32 CanPullLevers(i32 character_id);
extern CHARCONTEXTINFO *CInfo;
f32 SeekValF(f32 current, f32 target, f32 rate);

extern "C" void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum, i32 object_, i32 excluded, i32 excluded_count,
                         f32 speed_multiplier, i32 flags) {
    GameObject_s *object = (GameObject_s *)object_;
    i32 count;
    nuvec_s bounds_min;
    nuvec_s bounds_max;
    nuvec_s target;
    if (object == NULL) {
        object = Obj;
        count = HIGHGAMEOBJECT;
    } else {
        count = 1;
    }
    if (minimum == 0 || maximum == 0) {
        bounds_min.x = position->x - radius;
        bounds_min.y = position->y - radius;
        bounds_min.z = position->z - radius;
        bounds_max.x = position->x + radius;
        bounds_max.y = position->y + radius;
        bounds_max.z = position->z + radius;
        minimum = (i32)&bounds_min;
        maximum = (i32)&bounds_max;
    }
    for (i32 i = 0; i < count; ++i, ++object) {
        i32 found = 0;
        if (excluded != 0) {
            for (i32 j = 0; j < excluded_count; ++j) {
                if (object == ((GameObject_s **)excluded)[j]) {
                    found = 1;
                }
            }
        }
        if (found) {
            continue;
        }
        u32 state = object->flags1fc;
        if (!(state & 1) || !(state & 0x2000) || object->b257 != 0 || (object->flags130c & 0x20) != 0) {
            continue;
        }
        if ((state & 2) && !(flags & 0x40)) {
            continue;
        }
        if (flags & 4) {
            if (!(state & 0x80)) {
                continue;
            }
        } else if (flags & 8) {
            if (state & 0x80) {
                continue;
            }
        }
        if (flags & 0x10) {
            if (object->b24c == -1) {
                continue;
            }
        } else if (flags & 0x20) {
            if (object->b24c != -1) {
                continue;
            }
        }
        if ((flags & 2) && object->ground_flags == 0) {
            continue;
        }
        if (CInfo[object->character_context].flags & 0x40000000) {
            continue;
        }
        if (object->p54->p24->flags13c & 0x8000) {
            continue;
        }
        nuvec_s *low = (nuvec_s *)minimum;
        nuvec_s *high = (nuvec_s *)maximum;
        if (low->x > object->collision_max.x || high->x < object->collision_min.x || low->z > object->collision_max.z ||
            high->z < object->collision_min.z) {
            continue;
        }
        if ((flags & 1) && (low->y > object->collision_max.y || high->y < object->collision_min.y)) {
            continue;
        }
        f32 combined_radius = object->radius + radius;
        f32 dx = object->position.x - position->x;
        f32 dz = object->position.z - position->z;
        combined_radius *= combined_radius;
        if (dx * dx + dz * dz < combined_radius) {
            u16 angle;
            if (dx == 0.0f && dz == 0.0f) {
                angle = qrand();
            } else {
                angle = FUN_0078c510(dx, dz);
            }
            f32 speed = object->p54->p24->run_speed * speed_multiplier;
            if (speed < 1.0f) {
                speed = 1.0f;
            } else if (speed > 5.0f) {
                speed = 5.0f;
            }
            target.x = speed * FUN_0078c650(angle);
            target.z = speed * NuCosApprox(angle);
            object->velocity.x = SeekValF(object->velocity.x, target.x, 10.0f);
            object->velocity.z = SeekValF(object->velocity.z, target.z, 10.0f);
        }
    }
}

extern struct GAMECHARACTERDATA_s *GCDataList;

i32 PlayerToggle_UpdateHint(HINT_s *hint) {
    if ((WORLD->area != NULL && (WORLD->area->flags & 0x40)) || hint->b16 != 0 || FreePlay == 0 ||
        (player != NULL && (player->b1fc & 0x80) && player->p1158 != NULL) ||
        (player2 != NULL && (player2->b1fc & 0x80) && player2->p1158 != NULL)) {
        return 0;
    }
    return 1;
}

extern i32 g_unk00ecb454;
i32 Cheat_IsOn(CHEAT_s *cheat);
u64 Cheats_CheckFlags(u64 flags);

i32 Player_HasFastBuild(GameObject_s *player) {
    if (Cheats_CheckFlags(0x8000) != 0) {
        return 1;
    }
    if (player != 0 && player->powerup_time > 0.0f) {
        return 1;
    }
    return (player->p54->p24->b150 >> 1) & 1;
}

typedef struct GAMECHARACTERDATA_s {
    u8 pad00[0x203];
    u32 flags13c; // 0x203
    u8 pad207[0xeb];
    i8 weapon22b; // 0x2f2
    u8 pad2f3;
    u8 pad_2f8[0xa0];
} GCDATA;

extern GCDATA *GCDataList;
i32 FUN_007ee800(void);
char *Suits_CollectedFlags(u32 flags);

i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144, i32 weapon, i32 (*fn)(GAMECHARACTERDATA_s *),
                      i32 require_all) {
    i32 i;
    for (i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        Unk_GameObject54 *cd;
        if (obj == NULL || (cd = obj->p54) == NULL) {
            continue;
        }
        if (flags1144 != 0) {
            if (obj->p1144 != NULL && (*(u32 *)&obj->p1144->flags14 & flags1144) == flags1144) {
                if (!require_all) {
                    return 1;
                }
            } else if (require_all) {
                continue;
            }
        }
        if (character_flags != 0) {
            if ((cd->model_flags & character_flags) == character_flags) {
                if (!require_all) {
                    return 1;
                }
            } else if (require_all) {
                continue;
            }
        }
        if (ability_flags != 0) {
            if ((cd->p24->flags13c & ability_flags) == ability_flags) {
                if (!require_all) {
                    return 1;
                }
            } else if (require_all) {
                continue;
            }
        }
        if (weapon != -1) {
            if (((GCDATA *)cd->p24)->weapon22b == weapon) {
                if (!require_all) {
                    return 1;
                }
            } else if (require_all) {
                continue;
            }
        }
        if (fn != NULL) {
            if (fn((GCDATA *)cd->p24)) {
                return 1;
            }
        } else if (require_all) {
            return 1;
        }
    }
    if (!FUN_007ee800()) {
        for (i = 0; i < ((Unk00a94740 *)WORLD)->count; i++) {
            if (((Unk00a94740 *)WORLD)->character_entry[i] == -1) {
                continue;
            }
            if ((GCDataList[i].flags13c & 0x80000000) && !Cheats_CheckFlags(0x200)) {
                continue;
            }
            if (flags1144 != 0) {
                if (Suits_CollectedFlags(flags1144)) {
                    if (!require_all) {
                        return 1;
                    }
                } else if (require_all) {
                    continue;
                }
            }
            if (character_flags != 0) {
                if ((((CHARACTERDATA_s *)CDataList)[i].model_flags & character_flags) == character_flags) {
                    if (!require_all) {
                        return 1;
                    }
                } else if (require_all) {
                    continue;
                }
            }
            if (ability_flags != 0) {
                if ((GCDataList[i].flags13c & ability_flags) == ability_flags) {
                    if (!require_all) {
                        return 1;
                    }
                } else if (require_all) {
                    continue;
                }
            }
            if (weapon != -1) {
                if (GCDataList[i].weapon22b == weapon) {
                    if (!require_all) {
                        return 1;
                    }
                } else if (require_all) {
                    continue;
                }
            }
            if (fn != NULL) {
                if (fn(&GCDataList[i])) {
                    return 1;
                }
            } else if (require_all) {
                return 1;
            }
        }
    }
    return 0;
}

i32 GetMaxHitPoints(GameObject_s *obj) {
    if (obj->b24c != -1 && g_unk00ecb454 != -1 && Cheat_IsOn(&g_unk00dfb180[g_unk00ecb454])) {
        return g_unk00ec6368;
    }
    return g_unk00ec6364;
}

void SetHitPoints(GameObject_s *obj, i32 hp) {
    obj->current_hp = (u8)hp;
    if ((i8)hp > (i32)(u32)obj->hitpoints) {
        obj->current_hp = obj->hitpoints;
    }
}

void Players_UpdateHitPoints(void) {
    i32 maxhp;
    i32 i;
    if (g_unk00ecb454 != -1 && Cheat_IsOn(&g_unk00dfb180[g_unk00ecb454])) {
        maxhp = g_unk00ec6368;
    } else {
        maxhp = g_unk00ec6364;
    }
    for (i = 0; i < 32; i++) {
        if (Player[i] != 0) {
            if (maxhp > Player[i]->hitpoints) {
                Player[i]->current_hp = Player[i]->current_hp * maxhp / Player[i]->hitpoints;
            }
            Player[i]->hitpoints = (u8)maxhp;
            if (Player[i]->current_hp > Player[i]->hitpoints) {
                Player[i]->current_hp = Player[i]->hitpoints;
            }
        }
    }
}

struct GAMEMESSAGE_s {
    u8 pad00[0x10d];
    i8 player; // 0x10d
    u8 pad10e[0x2];
};

void FUN_0078ed80(f32 strength, f32 duration, i32 frames, i32 flags);

void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32 flags);

extern u32 *g_unk01056bb0;

void LoseHP_EndDelay(GAMEMESSAGE_s *message) {
    i8 player = message->player;
    if (player != 0 && player != 1) {
        FUN_0078ed80(0.0f, 0.0f, 1, 0);
    } else {
        ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)g_unk01056bb0[player * 24], 1, 0);
    }
}

i32 FUN_0078d2b0(i32 character_id) {
    if (GCDataList[character_id].flags13c & 0x10) {
        return 0;
    }
    return CanPullLevers(character_id) != 0;
}
