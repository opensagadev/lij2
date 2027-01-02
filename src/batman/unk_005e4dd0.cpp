// from lb1 batman/unk_005e4dd0.cpp

#include "../gameapi/anim_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/headtarget.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct Unk005e7ab0Entry {
    i16 a;
    u16 b;
};

Unk005e7ab0Entry *g_unk01059d0c = 0;

int g_unk01059d10 = 0;

i32 PickRandomExcluding_007f0c70(i16 *list, i32 count, i32 exclude) {
    i32 v;
    if (list == 0 || count < 1) {
        return -1;
    }
    if (count == 1) {
        return list[0];
    }
    do {
        v = list[qrand() / (0xffff / count + 1)];
    } while (exclude != -1 && v == exclude);
    return v;
}

struct Unk5e7980Fpar {
    char pad0[0x910];
    char *word;
};

struct nufpar_s *NuFParCreate(char *filename);
int NuFParGetLine(struct nufpar_s *parser);

int NuFParGetWord(struct nufpar_s *parser);

void NuFParDestroy(struct nufpar_s *p_);

extern i32 ActionFromName(const char *name);

void Unk_LoadActionIndex(char *filename, char **arena) {
    *arena = (char *)(((u32)*arena + 3) & ~3);
    g_unk01059d0c = (Unk005e7ab0Entry *)*arena;
    g_unk01059d10 = 0;
    if (filename) {
        Unk5e7980Fpar *parser = (Unk5e7980Fpar *)NuFParCreate(filename);
        if (parser) {
            while (NuFParGetLine((struct nufpar_s *)parser)) {
                if (NuFParGetWord((struct nufpar_s *)parser) && NuStrICmp(parser->word, "index") == 0 &&
                    NuFParGetWord((struct nufpar_s *)parser)) {
                    int index = NuAToI(parser->word);
                    if (index > 0) {
                        g_unk01059d0c[g_unk01059d10].b = (u16)index;
                        if (NuFParGetWord((struct nufpar_s *)parser)) {
                            int action = ActionFromName(parser->word);
                            g_unk01059d0c[g_unk01059d10].a = action;
                            if ((i16)action != -1) {
                                g_unk01059d10++;
                            }
                        }
                    }
                }
            }
            NuFParDestroy((struct nufpar_s *)parser);
            if (g_unk01059d10 > 0) {
                *arena = (char *)(g_unk01059d0c + g_unk01059d10);
                return;
            }
            g_unk01059d0c = 0;
        }
    }
}

int FUN_007f0e70(int key) {
    int i;
    if (g_unk01059d0c) {
        for (i = 0; i < g_unk01059d10; i++) {
            if (g_unk01059d0c[i].b == key) {
                return g_unk01059d0c[i].a;
            }
        }
    }
    return -1;
}

struct GameObject_s;

struct HeadAnimCfg {
    u32 pad0;
    u32 flags; // 0x04
    u32 pad8[7];
    u8 event[4]; // 0x24
};

struct HeadModel {
    u32 pad0[2];
    HeadAnimCfg **configs; // 0x08
    void **anims;          // 0x0c
};

struct HeadGameChar {
    u32 pad0[0x39];
    f32 head_yaw_limit;   // 0xe4
    f32 head_pitch_limit; // 0xe8
    f32 head_turn_rate;   // 0xec
    f32 lean_max;         // 0xf0
    f32 lean_min;         // 0xf4
    u32 padf8[20];
    u32 flags148; // 0x148
    u32 pad14c[50];
    i8 head_locator; // 0x214
    i8 pad215[8];
    i8 head_joint;    // 0x21d
    i8 cloak_joint;   // 0x21e
    i8 cloak_joint_2; // 0x21f
};

struct HeadCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad8[7];
    HeadGameChar *gc; // 0x24
};

struct HeadJoint {
    f32 rx, ry, rz;
    u32 pad0c[6];
    i16 rot_max[3]; // 0x24
    i16 rot_min[3]; // 0x2a
    u8 joint;       // 0x30
    u8 flags;       // 0x31
    u16 pad32;
};

struct HeadObj {
    u32 pad0[2];
    f32 time_a; // 0x08
    f32 time_b; // 0x0c
    u32 pad10[10];
    u8 pflags;     // 0x38
    u8 blending;   // 0x39
    i16 blend_src; // 0x3a
    i16 blend_tgt; // 0x3c
    i16 anim;      // 0x3e
    u32 pad40[4];
    HeadModel *model;    // 0x50
    HeadCharData *cdata; // 0x54
    u32 pad58[0x260];
    u8 pad9d8[3];
    i8 context; // 0x9db
    u32 pad9dc[0x6f];
    numtx_s loc[32]; // 0xb98
    u32 pad1398[30];
    u32 flags1410; // 0x1410
    u32 pad1414[23];
    HeadJoint ovr[3]; // 0x1470
    nuvec_s *target;  // 0x150c
    nuvec_s pos;      // 0x1510
    f32 f151c;
    f32 f1520;
    u32 pad1524[27];
    i8 pad1590;
    i8 prio; // 0x1591
    u8 pad1592[0x15c5 - 0x1592];
    u8 count; // 0x15c5
};

void SetHeadTarget(HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5, f32 a6);

struct Unk5e6220Inner {
    u8 pad00[0x2c - 0x0];
    char *p24;
};

struct Unk5e6220B {
    u8 pad00[0x1fd0 - 0x0];
    Unk5e6220Inner *p54;
};

void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 priority, f32, f32, f32) {
    HeadObj *a = (HeadObj *)object;
    Unk5e6220B *b = (Unk5e6220B *)target;
    if (a != 0 && b != 0 && b->p54 != 0) {
        i32 idx = (i8)b->p54->p24[0x318];
        if (idx != -1) {
            SetHeadTarget(a, (nuvec_s *)((char *)b + idx * 64 + 0xa44), 4, 1.0f, 0.0f, 0.0f);
        } else {
            SetHeadTarget(a, (nuvec_s *)((char *)b + 0x1ff0), 4, 1.0f, 0.0f, 0.0f);
        }
    }
}

struct Unk5e7900Obj {
    u8 pad00[0x848 - 0x0];
    i16 anim;
    u8 pad84a[0x1fa8 - 0x84a];
    char packet[0x1fcc - 0x1fa8];
    void *model; // 0x1fcc
};

i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out) {
    f32 frame = AnimListFrame((CHARACTERMODEL_s *)c->model, c->anim, 2);
    f32 *p;
    if (out != NULL) {
        *out = frame;
    }
    if (frame > 0.0f) {
        p = AnimPlaying((ANIMPACKET_s *)c->packet, c->anim, 1, 0);
        if (p != NULL && *p >= frame) {
            return 2;
        }
        return 0;
    }
    return 1;
}

extern i32 g_unk00ec6fc8;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;
extern i32 g_unk00ec703c;
extern i32 g_unk00ec7040;
extern i32 g_unk00ec6fb8;
extern i32 g_unk00ec6f7c; // ShootTargetting
extern i32 g_unk00ec6fe8;
extern i32 g_unk00ec6ed4; // Whip_Target
extern i32 g_unk00ec7020; // Throw_Targeting
extern i32 g_unk00ec6ec8; // SpecialMoveTargeting

struct AimObjIndy {
    u8 pad00[0x851];
    u8 phase; // 0x851
    u8 pad852[2];
    i16 context; // 0x854
};

// from lb1 gameapi/unk_005e5e90.cpp
#include <xmmintrin.h>
#include <stdlib.h>
struct AILOCATOR_s;
struct AIPATHCNX_s;
struct AIPATH_s;
struct BlowupTarget_s;
struct CABLE_s;
struct GAMEPAD_s;
struct HeadModel;
struct PART_s;
struct Unk_GameObject50;
struct Unk_GameObject54;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct SOCKPOSITION_sLb1 {
    u8 pad00[0x2b];
    u8 flags; // 0x2b
    u8 pad2c[0xc];
} SOCKPOSITIONLb1;

typedef struct nulisthdr_sLb1 {
    u8 pad00[0x8];
} NULISTHDRLb1;

typedef struct AIPATHINFO_s {
    u8 pad00[0x8];
    u8 direction; // 0x8
    u8 pad09[0x5];

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        u8 flags;
    };

    u8 pad10[0xc];
} AIPATHINFO;

typedef struct CHARACTER_SHADOW_RESET_SLOT {
    u8 pad00[0x14];
} CHARACTER_SHADOW_RESET_SLOT;

typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

struct SPLINEPOS_s {
    u8 pad00[0x20];
};

struct GameObjectLight_sLb1 {
    u8 pad00[0x2c];
};

struct PLAYERSUSPENSION {
    u8 pad00[0x8];
};

struct GameObject_sLb1 {
    GameObject_sLb1 *objptr;    // 0x00, AddGameObject: itself
    struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290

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

    i16 blend_target_animation; // 0x3c
    i16 animation_index;        // 0x3e
    i16 previous_animation;     // 0x40
    i16 requested_anim;         // 0x42, anim packet: animation to play
    u8 blend_source_reversed;   // 0x44
    u8 blend_target_reversed;   // 0x45
    u8 current_reversed;        // 0x46
    u8 pad47[0x48 - 0x47];
    u8 b48; // 0x48
    u8 pad49[0x4a - 0x49];
    i16 overlay_animation;         // 0x4a, -1 = none
    f32 f4c;                       // 0x4c
    Unk_GameObject50 *p50;         // 0x50
    Unk_GameObject54 *p54;         // 0x54
    u16 facing_angle;              // 0x58, Action_SetCurrentSpeed rotates velocity by it
    u16 movement_facing_angle;     // 0x5a
    nuvec_sLb1 position;           // 0x5c
    nuvec_sLb1 velocity;           // 0x68
    nuvec_sLb1 previous_velocity;  // 0x74, GameObjectOrigin: times FRAMETIME
    nuvec_sLb1 collision_position; // 0x80
    nuvec_sLb1 start_position;     // 0x8c, SnapToOrigin: copy of collision_position
    nuvec_sLb1 v98;                // 0x98, SnapToOrigin: copy of position
    f32 scaled_radius;             // 0xa4, ScaleGameObject
    f32 scale;                     // 0xa8
    f32 collision_radius;          // 0xac, ScaleGameObject
    f32 collision_height;          // 0xb0, ScaleGameObject
    f32 scaled_height;             // 0xb4, ScaleGameObject
    u8 pad2[0x178 - 0xb8];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_sLb1 collision_min;      // 0x178
    nuvec_sLb1 collision_max;      // 0x184
    nuvec_sLb1 upper_position;     // 0x190
    nuvec_sLb1 lower_position;     // 0x19c
    nuvec_sLb1 collision_origin;   // 0x1a8
    nuvec_sLb1 last_safe_position; // 0x1b4, SetToLastSafePos
    nuvec_sLb1 v1c0;               // 0x1c0, UpdateLastSafePosition: copy of position
    nuvec_sLb1 respawn_position;   // 0x1cc, SnapCreaturePos (saga respawn_position)
    f32 respawn_timer;             // 0x1d8
    f32 radius;                    // 0x1dc, PartyMemberInWay: sphere radius - 0.125
    f32 height;                    // 0x1e0, GameObjectDimensions
    u8 pad1e4[0x1e8 - 0x1e4];
    u64 collide_mask; // 0x1e8, CollidingWithObject: what I am
    u64 collide_with; // 0x1f0, CollidingWithObject: what I touch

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

    nuvec_sLb1 v200; // 0x200, Doors_Check: movement
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height;         // 0x218
    f32 f21c;                          // 0x21c, AddGameObject: 2000000
    f32 water_height;                  // 0x220, AddGameObject: 2000000
    f32 f224;                          // 0x224, AddGameObject: 2000000
    f32 velocity_magnitude;            // 0x228, APIObjectVelocities
    f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
    f32 view_distance;                 // 0x230
    f32 hear_distance;                 // 0x234
    f32 max_view_height;               // 0x238
    f32 min_view_height;               // 0x23c
    f32 ai_visibility_extension;       // 0x240
    u16 pitch_angle;                   // 0x244
    u16 movement_angle;                // 0x246, MovingBackwards: facing compared with pad input
    u16 roll_angle;                    // 0x248
    i16 supporting_platform_id;        // 0x24a, UpdateLastSafePosition (saga name)
    char b24c;                         // 0x24c
    i8 ground_flags;                   // 0x24d, AISysGetCharacterPathPos last argument
    u8 previous_ground_flags;          // 0x24e
    i8 ground_layer;                   // 0x24f, 9 = in swamp (Condition_InSwamp)
    i8 b250;                           // 0x250, AddGameObject: -1
    i8 surface;                        // 0x251, SurfaceTypes index (Hub_CanStartMenu)
    u8 is_underwater;                  // 0x252
    u8 intersects_water;               // 0x253
    u8 b254;                           // 0x254, Action_FollowDirection: drawn (fire only if set)
    u8 effect_flags;                   // 0x255
    u8 pad256[0x257 - 0x256];
    char b257; // 0x257
    u8 b258;   // 0x258, GameObjectDimensions
    u8 b259;   // 0x259, object index (bit in collide_mask)
    u8 pad25a[0x25e - 0x25a];
    i16 collision_priority;          // 0x25e
    i16 resolved_collision_priority; // 0x260
    u8 pad262[0x268 - 0x262];
    u64 collision_exclusion_bits; // 0x268

    union {
        u64 mask270; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness;      // 0x270
            i32 seen_opponents; // 0x274
        };
    };

    u64 area_mask; // 0x278, bit per AI trigger area
    u8 pad280[0x290 - 0x280];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u32 u290;          // 0x290
            u8 *script294;     // 0x294
            void *ai_state;    // 0x298
            void *action_node; // 0x29c
            void *next_state;  // 0x2a0
            f32 f2a4;          // 0x2a4
            u8 pad2a8[0x2b4 - 0x2a8];
            f32 script_timer; // 0x2b4
            u8 pad2b8[0x2e4 - 0x2b8];
            u32 active_refs[4];                      // 0x2e4
            u32 u2f4;                                // 0x2f4
            u8 action_data_1;                        // 0x2f8
            u8 action_data_2;                        // 0x2f9
            u16 action_data_6;                       // 0x2fa
            void *action_data_3;                     // 0x2fc
            f32 action_data_4;                       // 0x300
            f32 action_data_5;                       // 0x304
            nuvec_sLb1 script_action_position;       // 0x308
            AIPATHINFO script_destination_path_info; // 0x314
            f32 action_timer;                        // 0x330
            i32 ai_area;                             // 0x334
            void *ai_locator;                        // 0x338
            void *locator_set;                       // 0x33c
            u8 pad340[0x344 - 0x340];
            u8 creature_set; // 0x344
            u8 pad345[0x358 - 0x345];
            void *takeover_script_link;            // 0x358
            void *alternate_processor;             // 0x35c
            GameObject_sLb1 *ai_owner;             // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;                // 0x364
            f32 nearest_opponent_metric;           // 0x368
            void *pending_nearest_opponent;        // 0x36c
            f32 pending_nearest_metric;            // 0x370
            void *ai_opponent;                     // 0x374
            f32 ai_opponent_metric;                // 0x378
            void *pending_opponent;                // 0x37c
            f32 pending_opponent_metric;           // 0x380
            GameObject_sLb1 *dont_avoid_character; // 0x384
            nuvec_sLb1 creature_origin;            // 0x388
            nuvec_sLb1 movement_destination;       // 0x394
            f32 movement_stopping_distance;        // 0x3a0
            nuvec_sLb1 movement_position;          // 0x3a4
            f32 mover_height;                      // 0x3b0
            i16 s3b4;                              // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                              // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                              // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            u64 route_mask; // 0x3c0
        };
    };

    u8 b3c8; // 0x3c8
    u8 pad6[0x3cc - 0x3c9];
    u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
    u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
    u8 b3ce;               // 0x3ce
    u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
    u8 control_rotational; // 0x3d0, Action_SetControlSystem
    u8 pad3d1[0x3d4 - 0x3d1];
    struct AIGROUP_s *group; // 0x3d4
    u8 group_member_index;   // 0x3d8
    u8 group_column;         // 0x3d9
    u8 group_row;            // 0x3da
    u8 pad3db[0x3dc - 0x3db];
    nuvec_sLb1 v3dc; // 0x3dc

    union {
        struct {
            struct AIPATH_s *path;               // 0x3e8
            struct AIPATHCNX_s *path_connection; // 0x3ec
            u8 path_direction;                   // 0x3f0
            u8 pad3f1[0x3f6 - 0x3f1];
            u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        };

        AIPATHINFO path_info; // 0x3e8
    };

    nuvec_sLb1 last_path_position;      // 0x404
    void *current_path_node;            // 0x410
    f32 movement_instruction_parameter; // 0x414
    u32 path_target;                    // 0x418, ResetPlayerAI: 0
    void *movement_target;              // 0x41c
    f32 antinode_timer;                 // 0x420
    void *p424;                         // 0x424, ResetPlayerAI: NULL
    void *p428;                         // 0x428, ResetPlayerAI: NULL
    nuvec_sLb1 right_diversion;         // 0x42c
    nuvec_sLb1 left_diversion;          // 0x438
    void *respawn_locator;              // 0x444
    nuvec_sLb1 fallback_destination;    // 0x448
    f32 fallback_stopping_distance;     // 0x454
    f32 movement_parameter;             // 0x458
    u8 pad45c[0x460 - 0x45c];
    AIPATHINFO fallback_path_info; // 0x460
    nuvec_sLb1 *look_target;       // 0x47c, AI look target (process290 + 0x1ec)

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

    u8 pad7a[0x488 - 0x484];
    f32 move_range;    // 0x488
    u32 capabilities;  // 0x48c, Action_SetCapability
    u32 u490;          // 0x490, ResetPlayerAI: 0
    i32 respawn_count; // 0x494
    f32 spawn_delay;   // 0x498
    u8 pad49c[0x4a0 - 0x49c];
    f32 time_off_path; // 0x4a0
    f32 turn_x;        // 0x4a4
    f32 turn_z;        // 0x4a8
    i32 route_count;   // 0x4ac
    u8 pad4b0[0x530 - 0x4b0];
    u8 lighting_packet; // 0x530
    u8 pad531[0x5e0 - 0x531];
    nuvec_sLb1 light_intensity[3]; // 0x5e0
    nuvec_sLb1 light_direction[3]; // 0x604
    nuvec_sLb1 light_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_sLb1 old_light_ambient;      // 0x81c
    nuvec_sLb1 old_light_intensity[3]; // 0x828
    nuvec_sLb1 old_light_direction[3]; // 0x84c
    SOCKPOSITION_sLb1 sock_position;   // 0x870, ComplexSockPosition out
    nuvec_sLb1 contact_position;       // 0x8a8
    nuvec_sLb1 contact_normal;         // 0x8b4
    i8 contact_material[4];            // 0x8c0
    i32 contact_platform;              // 0x8c4, TerrainPlatId
    CHARACTER_SHADOW_PACKET shadows;   // 0x8c8
    PLAYERSUSPENSION suspension[4];    // 0x92c

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1 launch_origin;
            nuvec_sLb1 v964; // 0x964
        };

        nuvec_sLb1 carry_basis[3]; // 0x94c, the held character's axes
    };

    union {
        nuvec_sLb1 attach_offset; // 0x970, on a ledge or a zip line

        struct {
            u8 pad970[8];
            f32 jump_press_timer; // 0x978
        };
    };

    u8 pad97c[0x988 - 0x97c];
    f32 f988;             // 0x988
    f32 context_timer;    // 0x98c
    f32 f990;             // 0x990
    f32 f994;             // 0x994
    f32 context_duration; // 0x998
    u8 pad99c[0x9a0 - 0x99c];
    f32 airborne_action_timer;     // 0x9a0
    f32 jump_start_height;         // 0x9a4
    GameObject_sLb1 *force_target; // 0x9a8
    BlowupTarget_s *blowup_target; // 0x9ac
    void *p9b0;                    // 0x9b0, Action_ThrowDetonator clears
    void *p9b4;                    // 0x9b4
    void *p9b8;                    // 0x9b8

    union {
        void *context_object;             // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;      // 0x9bc
        struct GIZPANEL_s *gizpanel;      // 0x9bc
        struct GRAPPLE_s *grapple;        // 0x9bc
        struct LEDGE_s *ledge;            // 0x9bc
        struct LEVER_s *lever;            // 0x9bc
        struct SIGNAL_s *signal;          // 0x9bc
        struct TECHNO_s *techno;          // 0x9bc
        struct TIGHTROPE_s *tightrope;    // 0x9bc
        struct TUBE_s *tube;              // 0x9bc
        struct ZIPUP_s *zipup;            // 0x9bc
        nuvec_sLb1 *big_jump_destination; // 0x9bc, StartBigJump
    };

    i32 i9c0;        // 0x9c0
    void *p9c4;      // 0x9c4
    u16 saved_pitch; // 0x9c8
    u16 start_angle; // 0x9ca
    u16 saved_roll;  // 0x9cc
    u8 pad9ce[0x9d0 - 0x9ce];
    i16 context_animation; // 0x9d0
    i16 s9d2;              // 0x9d2
    u8 b9d4;               // 0x9d4
    u8 turn_direction;     // 0x9d5
    u8 pad9d6[0x9d7 - 0x9d6];
    u8 landing_followup;      // 0x9d7
    u8 b9d8;                  // 0x9d8
    u8 context_phase;         // 0x9d9
    u8 big_jump_animation;    // 0x9da
    char character_context;   // 0x9db
    u8 b9dc;                  // 0x9dc
    u8 b9dd;                  // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use
                              // launch_origin
    char special_move;        // 0x9de, -1 = none
    u8 action_movement_state; // 0x9df
    u8 jump_sequence;         // 0x9e0
    u8 b9e1;                  // 0x9e1
    u8 hit_variant;           // 0x9e2
    u8 b9e3;                  // 0x9e3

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

    f32 f9e8;  // 0x9e8
    char b9ec; // 0x9ec

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    };

    u8 pad9ee[0x9ef - 0x9ee];
    u8 b9ef;                              // 0x9ef
    GameObject_sLb1 *pending_tag_target;  // 0x9f0
    SOCKROT_s sock_angles;                // 0x9f4, ComplexSockAngles out
    char mini_anim_packet[0xb18 - 0x9f8]; // 0x9f8
    nulisthdr_sLb1 items;                 // 0xb18
    void *current_item;                   // 0xb20
    void *item_aim_target;                // 0xb24
    u8 item_aim_type;                     // 0xb28
    u8 padb29[0xb2c - 0xb29];
    nuvec_sLb1 hand_position; // 0xb2c
    u64 carried_item_flags;   // 0xb38, PlayerItems_GetAllCarriedItemFlags
    u8 pad12b[0xb48 - 0xb40];

    union {
        u64 ub48; // 0xb48, Condition_GotGun

        struct {
            u32 ub48_lo; // 0xb48
            u32 ub48_hi; // 0xb4c
        };
    };

    u8 padb50[0xb54 - 0xb50];
    i16 sb54;          // 0xb54
    u8 bb56;           // 0xb56
    u8 bb57;           // 0xb57
    nuvec_sLb1 vb58;   // 0xb58
    void *queued_glow; // 0xb64
    i32 ib68;          // 0xb68
    f32 target_timer;  // 0xb6c
    u8 padb70[0xb78 - 0xb70];
    f32 fb78; // 0xb78
    u8 padb7c[0xb82 - 0xb7c];
    u8 queued_type;                      // 0xb82
    u8 glow_pending_kind;                // 0xb83
    f32 fb84;                            // 0xb84
    struct COINPACKET_sLb1 *coin_packet; // 0xb88
    void *los_info;                      // 0xb8c
    u8 padb90[0xb94 - 0xb90];
    void *pb94;                   // 0xb94
    numtx_s locator_matrices[20]; // 0xb98
    numtx_s vehicle_orientation;  // 0x1098
    f32 f10d8;                    // 0x10d8
    f32 f10dc;                    // 0x10dc
    f32 f10e0;                    // 0x10e0
    u8 pad10e4[0x10f0 - 0x10e4];
    nuvec_sLb1 camera_screen_position;    // 0x10f0
    nuvec_sLb1 last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
    nuvec_sLb1 attack_target_position;    // 0x1108
    nuvec_sLb1 attack_target_velocity;    // 0x1114
    nuvec_sLb1 suspension_normal;         // 0x1120
    GAMEPAD_s *p112c;                     // 0x112c
    void *p1130;                          // 0x1130
    u8 pad1134[0x1138 - 0x1134];
    void *incoming_part;              // 0x1138
    void *blocked_part;               // 0x113c
    struct PART_s *force_throw_part;  // 0x1140
    struct Unk_GameObject1144 *p1144; // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
    void *p1148;                      // 0x1148
    struct TORPEDOPACKET_s *torpedo;  // 0x114c
    GameObject_sLb1 *target1150;      // 0x1150, TargetGameObject: kept only as fallback
    u8 pad1154[0x1158 - 0x1154];
    GameObject_sLb1 *p1158;           // 0x1158
    GameObject_sLb1 *last_takeover;   // 0x115c, Action_TakeOver "last"
    GameObject_sLb1 *coupled_trailer; // 0x1160, Action_UncoupleVehicles
    i32 i1164;                        // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
    u8 pad1168[0x117c - 0x1168];
    void *streaks[4][2];                 // 0x117c, a sabre's start and end
    GameObject_sLb1 *block_attacker;     // 0x119c
    GameObject_sLb1 *incoming_melee;     // 0x11a0
    GameObject_sLb1 *incoming_special;   // 0x11a4
    void *incoming_bolt;                 // 0x11a8
    void *blocked_bolt;                  // 0x11ac
    i32 i11b0;                           // 0x11b0
    GameObject_sLb1 *force_throw_target; // 0x11b4
    void *airborne_collision_target;     // 0x11b8
    i32 i11bc;                           // 0x11bc
    f32 ground_contact_grace_timer;      // 0x11c0
    f32 jump_reentry_timer;              // 0x11c4
    f32 airborne_input_timer;            // 0x11c8
    f32 f11cc;                           // 0x11cc
    f32 f11d0;                           // 0x11d0
    f32 communicate_blend;               // 0x11d4
    f32 weapon_scale;                    // 0x11d8
    f32 weapon_scale_rate;               // 0x11dc
    f32 sabre_collision_radius;          // 0x11e0
    f32 delayed_turn_timer;              // 0x11e4
    f32 combo_input_timer;               // 0x11e8
    u8 pad11ec[0x11f0 - 0x11ec];
    f32 f11f0; // 0x11f0

    union {
        f32 hit_cooldown[5]; // 0x11f4

        struct {
            f32 f11f4;             // 0x11f4
            f32 f11f8;             // 0x11f8
            f32 f11fc;             // 0x11fc
            f32 f1200;             // 0x1200
            f32 quick_shoot_timer; // 0x1204
        };
    };

    f32 f1208;              // 0x1208
    f32 f120c;              // 0x120c, PauseGame clears
    f32 jump_variant_timer; // 0x1210
    f32 jump_chain_timer;   // 0x1214
    u8 pad1218[0x1220 - 0x1218];
    f32 directional_seek_multiplier; // 0x1220
    f32 terrain_origin_floor_offset; // 0x1224, GameObjectOrigin (saga name)
    f32 f1228;                       // 0x1228
    f32 fall_recovery_timer;         // 0x122c, UpdateLastSafePosition (saga name)
    f32 nearby_floor_distance;       // 0x1230
    f32 f1234;                       // 0x1234, PauseGame sets the toggle hold time
    f32 f1238;                       // 0x1238, UpdateLastSafePosition: camera copy needs <= 0
    f32 fall_animation_timer;        // 0x123c
    f32 panel_delay;                 // 0x1240
    f32 fall_hover_height;           // 0x1244, UpdateLastSafePosition (saga name)
    u8 pad1248[0x1250 - 0x1248];
    f32 f1250;                      // 0x1250
    f32 f1254;                      // 0x1254, Action_SetCurrentSpeed sets 1 for RUN
    f32 thrust_effect_scale;        // 0x1258
    f32 takeover_timer;             // 0x125c
    f32 f1260;                      // 0x1260
    f32 f1264;                      // 0x1264
    f32 boundary_turn_timer;        // 0x1268
    f32 f126c;                      // 0x126c
    f32 f1270;                      // 0x1270
    f32 f1274;                      // 0x1274
    f32 powerup_time;               // 0x1278, > 0 grants every Player_Has* power
    f32 f127c;                      // 0x127c
    f32 f1280;                      // 0x1280
    f32 f1284;                      // 0x1284
    f32 f1288;                      // 0x1288
    nuvec_sLb1 reset_velocity;      // 0x128c, SnapCreaturePos: v000, then velocity
    i32 dynamic_light_id;           // 0x1298
    GameObjectLight_sLb1 lights[2]; // 0x129c
    u16 delayed_turn_target_angle;  // 0x12f4
    u16 force_heading;              // 0x12f6
    u16 current_input_angle;        // 0x12f8
    u16 previous_boundary_angle;    // 0x12fa
    i16 s12fc;                      // 0x12fc
    i16 alternate_animation;        // 0x12fe
    i16 s1300;                      // 0x1300
    i16 s1302;                      // 0x1302
    u16 movement_lean_angle;        // 0x1304
    u16 secondary_lean_angle;       // 0x1306
    u16 tertiary_lean_angle;        // 0x1308
    u16 looping_sfx;                // 0x130a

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

    u8 pad1314[0x1318 - 0x1314];
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 shot_flags;           // 0x131b
    u8 jump_variant_state;   // 0x131c
    u8 weapon_scale_state;   // 0x131d
    u8 sabre_flags;          // 0x131e
    u8 sabre_damage;         // 0x131f
    u8 pad1320[0x1321 - 0x1320];
    u8 shield_hitpoints; // 0x1321
    u8 shield_state;     // 0x1322, ResetAIOverrideCharacter: 4
    u8 pad1323;
    u8 action_suppressed; // 0x1324
    u8 in_narrow_socket;  // 0x1325
    u8 pad1326[0x1327 - 0x1326];
    u8 attack_locator; // 0x1327
    u8 b1328;          // 0x1328
    u8 b1329;          // 0x1329
    u8 slam_effect;    // 0x132a
    u8 b132b;          // 0x132b
    u8 pad132c[0x132e - 0x132c];
    u16 lean_angle_132e; // 0x132e
    u8 pad1330[0x1334 - 0x1330];
    i8 blade; // 0x1334
    u8 pad1335[0x133c - 0x1335];
    f32 seek_scale133c; // 0x133c
    f32 turn_seek;      // 0x1340
    u8 pad1344[0x134c - 0x1344];
    char *p134c; // 0x134c
    void *p1350; // 0x1350
    u8 pad1354[0x135c - 0x1354];
    f32 f135c; // 0x135c
    u8 pad1360[0x1364 - 0x1360];
    nuvec_sLb1 aim_target;                      // 0x1364, EngageBlowup
    nuvec_sLb1 previous_script_target_position; // 0x1370

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    };

    nuvec_sLb1 movement_spline_offset; // 0x139c
    f32 movement_spline_lateral_speed; // 0x13a8
    u8 pad13ac[0x13b8 - 0x13ac];
    GameObject_sLb1 *fire_target13b8;    // 0x13b8, Action_FollowDirection
    GameObject_sLb1 *takeover_target;    // 0x13bc
    void *tag_callback;                  // 0x13c0
    nuvec_sLb1 *context_target_position; // 0x13c4

    union {
        u64 mask13c8; // 0x13c8, bit per object (RemoveGameObject)

        struct {
            u32 mask13c8_lo; // 0x13c8
            u32 mask13c8_hi; // 0x13cc
        };
    };

    union {
        u64 mask13d0; // 0x13d0, bit per object (RemoveGameObject)

        struct {
            u32 mask13d0_lo; // 0x13d0
            u32 mask13d0_hi; // 0x13d4
        };
    };

    GameObject_sLb1 *alert_target; // 0x13d8, Action_SetSide clears
    f32 alert_target_timer;        // 0x13dc
    f32 current_speed_mul;         // 0x13e0
    f32 f13e4;                     // 0x13e4
    u8 pad13e8[0x13ec - 0x13e8];
    f32 run_speed_override;  // 0x13ec, Action_SetRunSpeed (1e9 = none)
    f32 walk_speed_override; // 0x13f0
    u8 pad13f4[0x13fc - 0x13f4];
    f32 f13fc;               // 0x13fc
    f32 f1400;               // 0x1400, PauseGame clears
    f32 max_y_rot_seek;      // 0x1404
    u32 ignore_trigger_sets; // 0x1408, bit per trigger set 1..31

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

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    };

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    union {
        u32 u1424;                // 0x1424, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
    };

    u32 u1428;                                 // 0x1428
    u32 invulnerable_except;                   // 0x142c, Action_SetInvulnerable hit-type mask
    u32 flags1430;                             // 0x1430
    f32 big_jump_height;                       // 0x1434
    f32 offscreen_time;                        // 0x1438
    struct AILOCATOR_s *doomed_escape_locator; // 0x143c
    nuvec_sLb1 target_velocity;                // 0x1440
    nuvec_sLb1 surface_normal;                 // 0x144c
    u8 pad1458[0x1464 - 0x1458];
    nuvec_sLb1 facing_direction; // 0x1464
    u8 pad1470[0x150c - 0x1470];
    nuvec_sLb1 *p150c;         // 0x150c
    nuvec_sLb1 v1510;          // 0x1510
    f32 f151c;                 // 0x151c
    f32 f1520;                 // 0x1520
    f32 bottom1524;            // 0x1524, GetTopBot
    f32 top1528;               // 0x1528, GetTopBot
    f32 f152c;                 // 0x152c, AddGameObject: 1
    f32 f1530;                 // 0x1530
    f32 f1534;                 // 0x1534
    f32 collision_y_scale;     // 0x1538, GetTopBot
    f32 f153c;                 // 0x153c, ResetAIOverrideCharacter: 0
    f32 death_delay;           // 0x1540
    f32 f1544;                 // 0x1544, ResetAIOverrideCharacter: 0
    f32 f1548;                 // 0x1548, AddGameObject: 2000000
    f32 flicker_time;          // 0x154c
    f32 camera_distance;       // 0x1550, GameObjectToCameraDistances
    f32 shadow_opacity;        // 0x1554
    f32 shadow_radius;         // 0x1558
    f32 hover_height_override; // 0x155c
    f32 scale_override;        // 0x1560
    f32 terrain_impact_speed;  // 0x1564
    f32 anim_speed_mul;        // 0x1568
    u8 pad156c[0x1570 - 0x156c];
    f32 fall_acceleration_timer; // 0x1570
    void *hat;                   // 0x1574, LoseHat clears it
    void *p1578;                 // 0x1578
    CABLE_s *cable157c;          // 0x157c

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    };

    u32 u1584; // 0x1584, AddGameObject: 1
    u8 pad1588[0x1590 - 0x1588];
    u8 b1590;              // 0x1590
    u8 b1591;              // 0x1591
    u8 route_start_index;  // 0x1592
    u8 b1593;              // 0x1593, counts up to g_unk0093ae6c
    i32 shadow_joint_mask; // 0x1594
    u8 pad1598[0x159c - 0x1598];

    union {
        i16 terrain_contact_mask; // 0x159c
        u8 terrain_contact[2];    // 0x159c, NewTerrainScaleYMask's hit flags
    };

    u16 shadow_pitch;            // 0x159e
    u16 shadow_roll;             // 0x15a0
    u16 surface_pitch;           // 0x15a2
    u16 surface_roll;            // 0x15a4
    u16 tilt_target_pitch;       // 0x15a6
    u16 tilt_target_roll;        // 0x15a8
    u16 previous_movement_angle; // 0x15aa
    i16 s15ac;                   // 0x15ac
    u8 b15ae;                    // 0x15ae
    u8 b15af;                    // 0x15af
    i16 character_id;            // 0x15b0
    i16 route_character_id;      // 0x15b2
    i16 route_item_index;        // 0x15b4
    i16 room;                    // 0x15b6, PortalGameObject
    i16 s15b8;                   // 0x15b8, platform id compared with LevSafePlatID
    i16 excluded_platform_id;    // 0x15ba
    i16 platform_id;             // 0x15bc, -1 = none (PlatOnOff index)

    union {
        u8 ai_frame_event; // 0x15be

        struct {
            u8 b15be_0 : 1; // 0x15be bit 0
            u8 b15be_1 : 1; // 0x15be bit 1
        };
    };

    u8 dont_draw_frames;   // 0x15bf
    u8 contact_count;      // 0x15c0
    u8 b15c1;              // 0x15c1, GameObjectDimensions
    u8 b15c2;              // 0x15c2, AddGameObject: 2
    u8 reflection_enabled; // 0x15c3
    u8 reflection_active;  // 0x15c4
    u8 b15c5;              // 0x15c5
    u8 hitpoints;          // 0x15c6, max
    i8 current_hp;         // 0x15c7
    u8 b15c8;              // 0x15c8
    u8 attack_override;    // 0x15c9, Action_AttackOpponent
    u8 b15ca;              // 0x15ca, ResetPlayerAI: 0
    u8 b15cb;              // 0x15cb
    u8 b15cc;              // 0x15cc
    u8 route_search_index; // 0x15cd
    i16 safe_platform_id;  // 0x15ce, SetToLastSafePos: -1 = none
    u32 u15d0;             // 0x15d0
    f32 f15d4;             // 0x15d4
    u8 pad15d8[0x15e8 - 0x15d8];
    GameObject_sLb1 *opponent;      // 0x15e8, Action_SetOpponent
    GameObject_sLb1 *last_attacker; // 0x15ec, Condition_BeenHitBy
    u8 pad15f0[0x15f4 - 0x15f0];
    void *p15f4; // 0x15f4
    u8 pad15f8[0x15fc - 0x15f8];
    void *p15fc;   // 0x15fc
    i16 bolt_type; // 0x1600
    u8 pad1602[0x1604 - 0x1602];
    f32 ai_elapsed_time;                // 0x1604
    nuvec_sLb1 saved_position;          // 0x1608
    f32 f1614;                          // 0x1614
    struct GIZFORCE_s *gizforce_target; // 0x1618
    struct GIZDIG_s *dig;               // 0x161c
    u8 pad1620[0x1624 - 0x1620];
    void *gizforce_target_object;              // 0x1624
    struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
    i16 s162c;                                 // 0x162c
    u8 pad162e[0x1634 - 0x162e];
    i16 weapon_anim; // 0x1634
    u8 pad1636[0x1638 - 0x1636];
    i16 shoot_anim; // 0x1638
    u8 pad163a[0x1640 - 0x163a];
    i16 jump_animation; // 0x1640
    i16 land_animation; // 0x1642
    u8 pad1644[0x1648 - 0x1644];
};

struct numtx_s;
struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

extern "C" f32 NuFsqrtLb1(f32 f);

typedef struct COINPACKET_sLb1 {
    u8 pad00[0x10];
} COINPACKETLb1;

extern i16 lb1_var_009618d0;
struct GameObject_sLb1;
extern f32 CloakMovementRecoverRate;
extern f32 CloakMovementFallRate;

struct HeadGameCharLb1 {
    u8 pad00[0x1a4];
    f32 head_yaw_limit;   // 0x1a4
    f32 head_pitch_limit; // 0x1a8
    f32 head_turn_rate;   // 0x1ac
    f32 lean_max;         // 0x1b0
    f32 lean_min;         // 0x1b4
    u8 pad1b8[0x5c];
    u32 flags148; // 0x214
    u8 pad218[0x101];
    i8 head_locator; // 0x319
    u8 pad31a[0x8];
    i8 head_joint;  // 0x322
    i8 cloak_joint; // 0x323
};

struct HeadCharDataLb1 {
    u8 pad00[0x10];
    u32 model_flags; // 0x10
    u8 pad14[0x18];
    HeadGameCharLb1 *gc; // 0x2c
};

struct HeadJointLb1 {
    f32 rx, ry, rz; // 0x0
    u8 pad0c[0x18];
    i16 rot_max[3]; // 0x24
    i16 rot_min[3]; // 0x2a
    u8 joint;       // 0x30
    u8 flags;       // 0x31
    u8 pad32[0x2];
};

struct HeadObjLb1 {
    u8 pad00[0x149c];
    numtx_s loc[32]; // 0x149c
    u8 pad1c9c[0x78];
    u32 flags1410; // 0x1d14
    u8 pad1d18[0x5c];
    HeadJointLb1 ovr[3]; // 0x1d74
    nuvec_sLb1 *target;  // 0x1e10
    nuvec_sLb1 pos;      // 0x1e14
    f32 f151c;           // 0x1e20
    f32 f1520;           // 0x1e24
    u8 pad1e28[0x7d];
    i8 prio; // 0x1ea5
    u8 pad1ea6[0x3f];
    u8 count; // 0x1ee5
    u8 pad1ee6[0xcf];
    u8 blending;   // 0x1fb5
    i16 blend_src; // 0x1fb6
    i16 blend_tgt; // 0x1fb8
    i16 anim;      // 0x1fba
    u8 pad1fbc[0x10];
    HeadModel *model;       // 0x1fcc
    HeadCharDataLb1 *cdata; // 0x1fd0
    u8 pad1fd4[0x983];
    i8 context; // 0x2957
};

extern f32 FRAMETIME;

// from saga-pc legoapi/animation.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct AIPACKET;
struct CHARACTER_ANIMATION_LOCATOR;
struct numtx_sTcs;
typedef void (*NuVecInvMtxTransform_fn_7f1cd0)(struct nuvec_s *, struct nuvec_s *, struct numtx_s *);
typedef void (*NuVecInvMtxTransform_fn)(NUVEC *dst, NUVEC *src, struct numtx_sTcs *matrix);
struct gameobject_s;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_sTcs { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXTcs;

struct CHARACTER_MODEL_LAYERS;

typedef struct animpacket_s {
    u8 pad00[0x30];
    u8 flags;                   // 0x30
    u8 blending;                // 0x31
    i16 blend_source_animation; // 0x32
    i16 blend_target_animation; // 0x34
    i16 animation_index;        // 0x36
    u8 pad38[0xc];
} ANIMPACKET;

struct NUVEC4;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct NUHGOBJ_JOINT_OVERRIDETcs {
    // size 0x34
    NUVEC rotation;
    u8 pad0c[0x18];
    i16 rotation_max[3]; // 0x24
    i16 rotation_min[3]; // 0x2a
    u8 joint_index;      // 0x30
    u8 flags;            // 0x31
    u8 pad32[0x2];
} NUHGOBJ_JOINT_OVERRIDETcs;

#define NUJOINT_OVERRIDE_ROTATE 0x1
#define NUJOINT_OVERRIDE_LIMIT_X 0x8
#define NUJOINT_OVERRIDE_LIMIT_Y 0x10
#define NUJOINT_OVERRIDE_LIMIT_Z 0x20
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define CHARANIM_NO_HEADTURN 0x40

typedef struct CHARACTERANIM_CONFIG {
    u8 pad00[0x8];
    u32 flags; // 0x8
    u8 pad0c[0x44];
} CHARACTERANIM_CONFIG;

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0x8];

    union { // size 0x4
        struct CHARACTER_ANIMATION_LOCATOR **animations;
        CHARACTERANIM_CONFIG **animation_configs;
    }; // 0x08

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c

    u8 pad10[0x44];
} CHARACTER_MODEL_LAYERS;

typedef struct apicharsys_s {
    u8 pad00[0x8];
    i32 model_id_capacity; // 0x8
    u8 pad0c[0x2c];
} APICHARSYS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf1];
    i8 character_context; // 0xf1
    u8 padf2[0x4e];
    NUMTXTcs locator_matrices[16]; // 0x140
    u8 pad540[0x248];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x734];
    PLAYERPACKET player; // 0x734
    u8 padebc[0xe3c];

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    u8 pad1cfc[0x78];
    NUHGOBJ_JOINT_OVERRIDETcs joint_overrides[3]; // 0x1d74
    NUVEC *head_target;                           // 0x1e10
    NUVEC head_target_position;                   // 0x1e14
    f32 head_target_timer;                        // 0x1e20
    f32 head_target_delay;                        // 0x1e24
    u8 pad1e28[0x7d];
    i8 head_target_priority; // 0x1ea5
    u8 pad1ea6[0x3f];
    u8 joint_override_count; // 0x1ee5
    u8 pad1ee6[0x96];

    // size 0x10d8

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad1fc8[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x1fcc
    struct characterdata_s *character_data;  // 0x1fd0
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void HeadMovement(struct gameobject_s *);
extern struct APICHARSYS_s *apicharsys;

typedef struct CHARACTER_CONTEXT_INFO_s {
    u8 pad00[0x8];

    union { // size 0x8
        u64 flags;

        struct {                          // size 0x8
            u64 : 15;                     // 0x8:0
            u64 cannot_be_targeted : 1;   // 0x8:15
            u64 : 10;                     // 0x8:16
            u64 always_invulnerable : 1;  // 0x8:26
            u64 variant_invulnerable : 1; // 0x8:27
            u64 : 36;                     // 0x8:28
        };
    }; // 0x8
} CHARACTER_CONTEXT_INFO;

extern struct CHARCONTEXTINFO_s *CInfo;
struct PLAYERPACKET;
#define CHARACTER_OPTION_ATATHEADMOVEMENT 0x40000000

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x1a4];
    f32 head_yaw_limit;   // 0x1a4
    f32 head_pitch_limit; // 0x1a8
    f32 head_turn_rate;   // 0x1ac
    u8 pad1b0[0x38];

    union { // size 0x4
        u32 flags_094;

        struct {                                    // size 0x4
            u32 minikit_with_scene : 1;             // 0x094:0
            u32 dont_turn : 1;                      // 0x094:1
            u32 no_jump : 1;                        // 0x094:2
            u32 no_shoot : 1;                       // 0x094:3
            u32 fixed_layers : 1;                   // 0x094:4
            u32 lift_hover : 1;                     // 0x094:5
            u32 glide_anytime : 1;                  // 0x094:6
            u32 can_communicate : 1;                // 0x094:7
            u32 immune_to_magnets : 1;              // 0x094:8
            u32 immune_to_forcepush : 1;            // 0x094:9
            u32 minikit_noscenewhenplayable : 1;    // 0x094:10
            u32 cannot_kill : 1;                    // 0x094:11
            u32 wait_for_weapon_in_out : 1;         // 0x094:12
            u32 double_jump_hover : 1;              // 0x094:13
            u32 no_category : 1;                    // 0x094:14
            u32 no_force : 1;                       // 0x094:15
            u32 white_lightning : 1;                // 0x094:16
            u32 buck_rider : 1;                     // 0x094:17
            u32 die_usecurrentlayers : 1;           // 0x094:18
            u32 combat_roll_can_get_up : 1;         // 0x094:19
            u32 combat_roll_can_direct_land : 1;    // 0x094:20
            u32 no_weapon_draw : 1;                 // 0x094:21
            u32 no_jump_fire : 1;                   // 0x094:22
            u32 hover_over_mud : 1;                 // 0x094:23
            u32 toggle_if_not_in_collection : 1;    // 0x094:24
            u32 toggle_if_in_minikit_bonus : 1;     // 0x094:25
            u32 deflect_bolts_in_minikit_bonus : 1; // 0x094:26
            u32 has_grapple : 1;                    // 0x094:27
            u32 hover_wings : 1;                    // 0x094:28
            u32 has_whip : 1;                       // 0x094:29
            u32 atatheadmovement : 1;               // 0x094:30
            u32 can_poo : 1;                        // 0x094:31
        };
    }; // 0x094

    u8 pad1ec[0x76];

    union { // size 0x1
        i8 head_locator;
        u8 unknown_010e;
    }; // 0x10e

    u8 pad263[0x9];
    i8 head_joint; // 0x26c
    u8 pad26d[0x7];
} PLAYERCHARACTERCONFIG;

struct NUHGOBJ_JOINT_OVERRIDETcs;
struct animpacket_s;
#define CHARACTER_MODEL_OLD_HEAD_MOVEMENT 0x20000

typedef struct characterdata_s {
    u8 pad00[0xc];
    u32 model_flags; // 0xc
    u8 pad10[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0x14];
    u8 flags; // 0x44
    u8 pad45[0x7];
} CHARACTERDATA;

extern f32 FRAMETIME;
typedef f32 (*NuFsqrt_fn_7f1cd0)(f32 f);
extern "C" f32 FUN_007f1b90(f32, f32);
extern f32 HeadMovementThreshold;

static void HeadMovementLegacy(GAMEOBJECT *object) {
    f32 first;
    f32 second;
    f32 blend;
    f32 angle;
    i32 allowed;
    i16 animation;

    NUVEC direction;

    allowed = 1;

    if (object->joint_override_count >= 3 || object->character_data->game_character->head_joint == -1) {
        return;
    }

    first = 0.0f;
    second = 0.0f;
    if (object->anim_packet.blending) {
        animation = object->anim_packet.blend_target_animation;
        if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
            object->character_model->model_data_b[animation] != NULL &&
            (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
            allowed = 0;
        } else {
            animation = object->anim_packet.blend_source_animation;
            if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
                object->character_model->model_data_b[animation] != NULL &&
                (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
                allowed = 0;
            }
        }
    } else {
        animation = object->anim_packet.animation_index;
        if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
            object->character_model->model_data_b[animation] != NULL &&
            (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
            allowed = 0;
        }
    }
    if (object->head_target != NULL && object->head_target_timer >= object->head_target_delay &&
        object->character_data->game_character->head_locator != -1 && allowed) {
        ((NuVecInvMtxTransform_fn)((NuVecInvMtxTransform_fn_7f1cd0)NuVecInvMtxTransform))(
            &direction, &object->head_target_position,
            &object->player.locator_matrices[object->character_data->game_character->head_locator]);
        if (direction.z < 0.0f) {
            f32 yaw = FUN_007f1b90(-direction.x, -direction.z);
            first = object->joint_overrides[object->joint_override_count].rotation.x - yaw;
            if (first >= object->character_data->game_character->head_yaw_limit) {
                first = object->character_data->game_character->head_yaw_limit;
            } else if (first <= -object->character_data->game_character->head_yaw_limit) {
                first = -object->character_data->game_character->head_yaw_limit;
            }
            angle = FUN_007f1b90(-direction.y, -direction.z);
            second = object->joint_overrides[object->joint_override_count].rotation.y - angle;
            if (second >= object->character_data->game_character->head_pitch_limit) {
                second = object->character_data->game_character->head_pitch_limit;
            } else if (second <= -object->character_data->game_character->head_pitch_limit) {
                second = -object->character_data->game_character->head_pitch_limit;
            }
        }
    }
    object->joint_overrides[object->joint_override_count].joint_index = object->character_data->game_character->head_joint;
    object->joint_overrides[object->joint_override_count].flags = 0;
    blend = object->character_data->game_character->head_turn_rate * FRAMETIME;
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    object->joint_overrides[object->joint_override_count].rotation.x =
        first * blend + object->joint_overrides[object->joint_override_count].rotation.x * (1.0f - blend);
    object->joint_overrides[object->joint_override_count].rotation_max[0] =
        (i32)(object->character_data->game_character->head_yaw_limit * 10430.3779296875);
    object->joint_overrides[object->joint_override_count].rotation_min[0] =
        (i32)(object->character_data->game_character->head_yaw_limit * -10430.3779296875);
    object->joint_overrides[object->joint_override_count].rotation.y =
        second * blend + object->joint_overrides[object->joint_override_count].rotation.y * (1.0f - blend);
    object->joint_overrides[object->joint_override_count].rotation_max[1] =
        (i32)(object->character_data->game_character->head_pitch_limit * 10430.3779296875);
    object->joint_overrides[object->joint_override_count].rotation_min[1] =
        (i32)(object->character_data->game_character->head_pitch_limit * -10430.3779296875);
    object->joint_overrides[object->joint_override_count].rotation.z = 0.0f;
    if (object->joint_overrides[object->joint_override_count].rotation.x > HeadMovementThreshold ||
        object->joint_overrides[object->joint_override_count].rotation.x < -HeadMovementThreshold ||
        object->joint_overrides[object->joint_override_count].rotation.y > HeadMovementThreshold ||
        object->joint_overrides[object->joint_override_count].rotation.y < -HeadMovementThreshold) {
        object->joint_overrides[object->joint_override_count].flags = NUJOINT_OVERRIDE_ROTATE;
        if (allowed) {
            if (object->joint_overrides[object->joint_override_count].rotation.x != 0.0f) {
                object->joint_overrides[object->joint_override_count].flags |= NUJOINT_OVERRIDE_LIMIT_X;
            }
            if (object->joint_overrides[object->joint_override_count].rotation.y != 0.0f) {
                object->joint_overrides[object->joint_override_count].flags |= NUJOINT_OVERRIDE_LIMIT_Y;
            }
        }
    }
    if (object->head_target != NULL) {
        object->head_target_timer -= FRAMETIME;
        if (object->head_target_timer < 0.0f) {
            object->head_target_timer = 0.0f;
            object->head_target_delay = 0.0f;
            object->head_target = NULL;
            object->head_target_priority = 0;
        }
    }
    object->joint_override_count = object->joint_override_count + 1;
}

static void HeadMovementAlternate(GAMEOBJECT *object) {
    f32 first;
    f32 second;
    f32 blend;
    f32 angle;
    i32 allowed;
    i16 animation;

    NUVEC direction;

    allowed = 1;
    if (object->joint_override_count < 3 && object->character_data->game_character->head_joint != -1) {
        object->flags_ef0 &= ~0x10000u;

        first = 0.0f;
        second = 0.0f;
        if (object->anim_packet.blending) {
            animation = object->anim_packet.blend_target_animation;
            if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
                object->character_model->model_data_b[animation] != NULL &&
                (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
                allowed = 0;
            } else {
                animation = object->anim_packet.blend_source_animation;
                if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
                    object->character_model->model_data_b[animation] != NULL &&
                    (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
                    allowed = 0;
                }
            }
        } else {
            animation = object->anim_packet.animation_index;
            if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
                object->character_model->model_data_b[animation] != NULL &&
                (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
                allowed = 0;
            }
        }

        if (object->head_target != NULL && object->head_target_timer >= object->head_target_delay &&
            object->character_data->game_character->head_locator != -1 && allowed) {
            object->flags_ef0 |= 0x10000u;

            ((NuVecInvMtxTransform_fn)((NuVecInvMtxTransform_fn_7f1cd0)NuVecInvMtxTransform))(
                &direction, &object->head_target_position,
                &object->player.locator_matrices[object->character_data->game_character->head_locator]);
            if (direction.z < 0.0f) {
                f32 pitch = FUN_007f1b90(-direction.y, ((NuFsqrt_fn_7f1cd0)NuFsqrt)(direction.x * direction.x + direction.z * direction.z));
                first = pitch - object->joint_overrides[object->joint_override_count].rotation.y;
                if (first >= object->character_data->game_character->head_pitch_limit) {
                    first = object->character_data->game_character->head_pitch_limit;
                } else if (first <= -object->character_data->game_character->head_pitch_limit) {
                    first = -object->character_data->game_character->head_pitch_limit;
                }
                angle = -FUN_007f1b90(-direction.x, -direction.z);
                second = angle - object->joint_overrides[object->joint_override_count].rotation.z;
                if (second >= object->character_data->game_character->head_yaw_limit) {
                    second = object->character_data->game_character->head_yaw_limit;
                } else if (second <= -object->character_data->game_character->head_yaw_limit) {
                    second = -object->character_data->game_character->head_yaw_limit;
                } else {
                    object->flags_ef0 &= ~0x10000u;
                }
            }
        }
        object->joint_overrides[object->joint_override_count].joint_index = object->character_data->game_character->head_joint;
        object->joint_overrides[object->joint_override_count].flags = 0;
        blend = object->character_data->game_character->head_turn_rate * FRAMETIME;
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        object->joint_overrides[object->joint_override_count].rotation.x = 0.0f;
        object->joint_overrides[object->joint_override_count].rotation.y =
            first * blend + object->joint_overrides[object->joint_override_count].rotation.y * (1.0f - blend);
        object->joint_overrides[object->joint_override_count].rotation_max[1] =
            (i32)(object->character_data->game_character->head_pitch_limit * 10430.3779296875);
        object->joint_overrides[object->joint_override_count].rotation_min[1] =
            (i32)(object->character_data->game_character->head_pitch_limit * -10430.3779296875);
        object->joint_overrides[object->joint_override_count].rotation.z =
            second * blend + object->joint_overrides[object->joint_override_count].rotation.z * (1.0f - blend);
        object->joint_overrides[object->joint_override_count].rotation_max[2] =
            (i32)(object->character_data->game_character->head_yaw_limit * 10430.3779296875);
        object->joint_overrides[object->joint_override_count].rotation_min[2] =
            (i32)(object->character_data->game_character->head_yaw_limit * -10430.3779296875);
        if (object->joint_overrides[object->joint_override_count].rotation.y > HeadMovementThreshold ||
            object->joint_overrides[object->joint_override_count].rotation.y < -HeadMovementThreshold ||
            object->joint_overrides[object->joint_override_count].rotation.z > HeadMovementThreshold ||
            object->joint_overrides[object->joint_override_count].rotation.z < -HeadMovementThreshold) {
            object->joint_overrides[object->joint_override_count].flags = NUJOINT_OVERRIDE_ROTATE;
            if (allowed) {
                if (object->joint_overrides[object->joint_override_count].rotation.y != 0.0f) {
                    object->joint_overrides[object->joint_override_count].flags |= NUJOINT_OVERRIDE_LIMIT_Y;
                }
                if (object->joint_overrides[object->joint_override_count].rotation.z != 0.0f) {
                    object->joint_overrides[object->joint_override_count].flags |= NUJOINT_OVERRIDE_LIMIT_Z;
                }
            }
        }
        if (object->head_target != NULL) {
            object->head_target_timer -= FRAMETIME;
            if (object->head_target_timer < 0.0f) {
                object->head_target_timer = 0.0f;
                object->head_target_delay = 0.0f;
                object->head_target = NULL;
                object->head_target_priority = 0;
            }
        }
        object->joint_override_count = object->joint_override_count + 1;
    }
}

static void HeadMovementOrdinary(GAMEOBJECT *object) {
    f32 first;
    f32 second;
    f32 blend;
    f32 angle;
    i32 allowed;
    i16 animation;

    NUVEC direction;

    allowed = 1;
    if (object->joint_override_count < 3 && object->character_data->game_character->head_joint != -1) {
        object->flags_ef0 &= ~0x10000u;

        first = 0.0f;
        second = 0.0f;
        if (object->anim_packet.blending) {
            animation = object->anim_packet.blend_target_animation;
            if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
                object->character_model->model_data_b[animation] != NULL &&
                (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
                allowed = 0;
            } else {
                animation = object->anim_packet.blend_source_animation;
                if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
                    object->character_model->model_data_b[animation] != NULL &&
                    (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
                    allowed = 0;
                }
            }
        } else {
            animation = object->anim_packet.animation_index;
            if (animation >= 0 && animation < (*(APICHARSYS **)&apicharsys)->model_id_capacity &&
                object->character_model->model_data_b[animation] != NULL &&
                (object->character_model->animation_configs[animation]->flags & CHARANIM_NO_HEADTURN) != 0) {
                allowed = 0;
            }
        }

        if (object->head_target != NULL && object->head_target_timer >= object->head_target_delay &&
            object->character_data->game_character->head_locator != -1 && allowed) {
            object->flags_ef0 |= 0x10000u;

            ((NuVecInvMtxTransform_fn)((NuVecInvMtxTransform_fn_7f1cd0)NuVecInvMtxTransform))(
                &direction, &object->head_target_position,
                &object->player.locator_matrices[object->character_data->game_character->head_locator]);
            if (direction.z < 0.0f) {
                f32 pitch = FUN_007f1b90(-direction.y, ((NuFsqrt_fn_7f1cd0)NuFsqrt)(direction.x * direction.x + direction.z * direction.z));
                first = object->joint_overrides[object->joint_override_count].rotation.y - pitch;
                if (first >= object->character_data->game_character->head_pitch_limit) {
                    first = object->character_data->game_character->head_pitch_limit;
                } else if (first <= -object->character_data->game_character->head_pitch_limit) {
                    first = -object->character_data->game_character->head_pitch_limit;
                }
                angle = -FUN_007f1b90(-direction.x, -direction.z);
                second = object->joint_overrides[object->joint_override_count].rotation.z - angle;
                if (second >= object->character_data->game_character->head_yaw_limit) {
                    second = object->character_data->game_character->head_yaw_limit;
                } else if (second <= -object->character_data->game_character->head_yaw_limit) {
                    second = -object->character_data->game_character->head_yaw_limit;
                } else {
                    object->flags_ef0 &= ~0x10000u;
                }
            }
        }
        object->joint_overrides[object->joint_override_count].joint_index = object->character_data->game_character->head_joint;
        object->joint_overrides[object->joint_override_count].flags = 0;
        blend = object->character_data->game_character->head_turn_rate * FRAMETIME;
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        object->joint_overrides[object->joint_override_count].rotation.x = 0.0f;
        object->joint_overrides[object->joint_override_count].rotation.y =
            first * blend + object->joint_overrides[object->joint_override_count].rotation.y * (1.0f - blend);
        object->joint_overrides[object->joint_override_count].rotation_max[1] =
            (i32)(object->character_data->game_character->head_pitch_limit * 10430.3779296875);
        object->joint_overrides[object->joint_override_count].rotation_min[1] =
            (i32)(object->character_data->game_character->head_pitch_limit * -10430.3779296875);
        object->joint_overrides[object->joint_override_count].rotation.z =
            second * blend + object->joint_overrides[object->joint_override_count].rotation.z * (1.0f - blend);
        object->joint_overrides[object->joint_override_count].rotation_max[2] =
            (i32)(object->character_data->game_character->head_yaw_limit * 10430.3779296875);
        object->joint_overrides[object->joint_override_count].rotation_min[2] =
            (i32)(object->character_data->game_character->head_yaw_limit * -10430.3779296875);
        if (object->joint_overrides[object->joint_override_count].rotation.y > HeadMovementThreshold ||
            object->joint_overrides[object->joint_override_count].rotation.y < -HeadMovementThreshold ||
            object->joint_overrides[object->joint_override_count].rotation.z > HeadMovementThreshold ||
            object->joint_overrides[object->joint_override_count].rotation.z < -HeadMovementThreshold) {
            object->joint_overrides[object->joint_override_count].flags = NUJOINT_OVERRIDE_ROTATE;
            if (allowed) {
                if (object->joint_overrides[object->joint_override_count].rotation.y != 0.0f) {
                    object->joint_overrides[object->joint_override_count].flags |= NUJOINT_OVERRIDE_LIMIT_Y;
                }
                if (object->joint_overrides[object->joint_override_count].rotation.z != 0.0f) {
                    object->joint_overrides[object->joint_override_count].flags |= NUJOINT_OVERRIDE_LIMIT_Z;
                }
            }
        }
        if (object->head_target != NULL) {
            object->head_target_timer -= FRAMETIME;
            if (object->head_target_timer < 0.0f) {
                object->head_target_timer = 0.0f;
                object->head_target_delay = 0.0f;
                object->head_target = NULL;
                object->head_target_priority = 0;
            }
        }
        object->joint_override_count = object->joint_override_count + 1;
    }
}

void HeadMovement(GAMEOBJECT *object) {
    if (((*(CHARACTER_CONTEXT_INFO **)&CInfo)[object->player.character_context].flags & 0x200000) != 0) {
        return;
    }
    if ((object->character_data->game_character->flags_094 & CHARACTER_OPTION_ATATHEADMOVEMENT) != 0) {
        HeadMovementAlternate(object);
    } else if ((object->character_data->model_flags & CHARACTER_MODEL_OLD_HEAD_MOVEMENT) != 0) {
        HeadMovementLegacy(object);
    } else {
        HeadMovementOrdinary(object);
    }
}

void CloakMovement(GameObject_sLb1 *object_) {
    HeadObjLb1 *object = (HeadObjLb1 *)object_;
    f32 phase;

    if (object->count >= 3 || object->cdata->gc->cloak_joint == -1) {
        return;
    }
    phase = NuFsqrtLb1((object->ovr[object->count].rz - object->cdata->gc->lean_min) /
                       (object->cdata->gc->lean_max - object->cdata->gc->lean_min));
    if (lb1_var_009618d0 != -1 &&
        ((object->blending && object->blend_tgt == lb1_var_009618d0) || (!object->blending && object->anim == lb1_var_009618d0))) {
        phase += FRAMETIME * CloakMovementFallRate;
        if (phase > 1.0f) {
            phase = 1.0f;
        }
    } else {
        phase -= CloakMovementRecoverRate * FRAMETIME;
        if (phase < 0.0f) {
            phase = 0.0f;
        }
    }
    phase *= phase;
    object->ovr[object->count].joint = object->cdata->gc->cloak_joint;
    phase = (1.0f - phase) * object->cdata->gc->lean_min + phase * object->cdata->gc->lean_max;
    object->ovr[object->count].rz = phase;
    if (object->ovr[object->count].rz != 0.0f) {
        object->ovr[object->count].flags = 0x21;
        if (object->cdata->gc->lean_min > object->cdata->gc->lean_max) {
            object->ovr[object->count].rot_max[2] = (i32)((f64)object->cdata->gc->lean_min * 10430.3779296875);
            object->ovr[object->count].rot_min[2] = (i32)((f64)object->cdata->gc->lean_max * 10430.3779296875);
        } else {
            object->ovr[object->count].rot_max[2] = (i32)((f64)object->cdata->gc->lean_max * 10430.3779296875);
            object->ovr[object->count].rot_min[2] = (i32)((f64)object->cdata->gc->lean_min * 10430.3779296875);
        }
    } else {
        object->ovr[object->count].flags = 0;
    }
    object->count++;
}

// 2 while the character cannot turn by itself, for example when it aims.
i32 FUN_007f3190(GameObject_s *object_) {
    AimObjIndy *object = (AimObjIndy *)object_;
    if (object->context != -1) {
        if (object->context == g_unk00ec6fc8 && object->phase == 0) {
            return 2;
        }
        if (object->context == g_unk00ec6e84 || object->context == g_unk00ec6e88 || object->context == g_unk00ec703c ||
            object->context == g_unk00ec7040 || object->context == g_unk00ec6fb8 || object->context == g_unk00ec6f7c ||
            object->context == g_unk00ec6fe8 || object->context == g_unk00ec6ed4 || object->context == g_unk00ec7020 ||
            object->context == g_unk00ec6ec8) {
            return 2;
        }
    }
    return 1;
}
