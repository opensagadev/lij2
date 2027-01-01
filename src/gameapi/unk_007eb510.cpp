// from lij1 legogame/starwars_gameai.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AIPATHNODE;
struct TeleportNodeView;
struct Unk5e5a20Obj;
struct gameobject_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x190];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad200[0x1170];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x1370:0
            u32 keep_weapon_out : 1;       // 0x1370:6
            u32 : 1;                       // 0x1370:7
            u32 can_hit_force_objects : 1; // 0x1370:8
            u32 : 2;                       // 0x1370:9
            u32 can_attack : 1;            // 0x1370:11
            u32 : 7;                       // 0x1370:12
            u32 predictive_aim : 1;        // 0x1370:19 (EngageBlowup "predictive")
            u32 : 2;                       // 0x1370:20
            u32 respawnable : 1;           // 0x1370:22
            u32 respawn_at_origin : 1;     // 0x1370:23
            u32 portal : 1;                // 0x1370:24
            u32 portal_update_room : 1;    // 0x1370:25 (PortalGameObject)
            u32 targets_players_only : 1;  // 0x1370:26
            u32 catch_up_forbidden : 1;    // 0x1370:27
            u32 cannot_drop_in : 1;        // 0x1370:28
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x1370
            u8 combat_flags2; // 0x1371
            u8 combat_flags3; // 0x1372
            u8 combat_flags4; // 0x1373
        };
    }; // 0x1370

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x1374
            u8 unknown_ef1;   // 0x1375
            u8 turning_flags; // 0x1376
            u8 flags_ef3;     // 0x1377
        };

        struct {                               // size 0x4
            u32 : 6;                           // 0x1374:0
            u32 dont_move : 1;                 // 0x1374:6
            u32 dont_set_stopped : 1;          // 0x1374:7
            u32 : 3;                           // 0x1374:8
            u32 alternate_variant : 1;         // 0x1374:11 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x1374:12
            u32 doomed_escape_take_damage : 1; // 0x1374:13
            u32 still_take_hit : 1;            // 0x1374:14
            u32 : 8;                           // 0x1374:15
            u32 character_toggled : 1;         // 0x1374:23
            u32 invulnerable : 1;              // 0x1374:24
            u32 : 1;                           // 0x1374:25
            u32 not_with_party : 1;            // 0x1374:26
            u32 : 3;                           // 0x1374:27
            u32 cannot_be_forced_back : 1;     // 0x1374:30
        };
    }; // 0x1374

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 2;                            // 0x1378:0
            u32 can_be_carried : 1;             // 0x1378:2
            u32 : 3;                            // 0x1378:3
            u32 no_time_based_update : 1;       // 0x1378:6
            u32 : 1;                            // 0x1378:7
            u32 awkward_shape_override : 1;     // 0x1378:8
            u32 : 1;                            // 0x1378:9
            u32 previous_model_draw_result : 1; // 0x1378:10
            u32 ignore_slide_terrain : 1;       // 0x1378:11
            u32 : 1;                            // 0x1378:12
            u32 spline_follow_terrain : 1;      // 0x1378:13
            u32 use_one_at_once : 1;            // 0x1378:14
            u32 : 3;                            // 0x1378:15
            u32 ignore_wall_impacts : 1;        // 0x1378:18 (set by GameAIWallShuffle)
            u32 : 4;                            // 0x1378:19
            u32 item_ignore_los : 1;            // 0x1378:23
            u32 ignore_last_safe_path_pos : 1;  // 0x1378:24
            u32 no_idle_speed : 1;              // 0x1378:25
        };
    }; // 0x1378

    union { // size 0x4
        u32 flags_ef8_word;

        struct {                                 // size 0x4
            u32 : 1;                             // 0x137c:0
            u32 process_when_deactivated : 1;    // 0x137c:1
            u32 : 3;                             // 0x137c:2
            u32 dont_target_others_opponent : 1; // 0x137c:5
            u32 ignore_phobia : 1;               // 0x137c:6
            u32 can_be_targetted_by_cable : 1;   // 0x137c:7
            u32 deflect_bolts : 1;               // 0x137c:8
            u32 : 2;                             // 0x137c:9
            u32 can_be_mind_controlled : 1;      // 0x137c:11
            u32 : 3;                             // 0x137c:12
            u32 woozy : 1;                       // 0x137c:15
            u32 : 4;                             // 0x137c:16
            u32 whip_disabled : 1;               // 0x137c:20
        };

        struct {            // size 0x4
            u8 ai_flags;    // 0x137c
            u8 unknown_ef9; // 0x137d
            u8 field_efa;   // 0x137e
            u8 field_efb;   // 0x137f
        };
    }; // 0x137c

    u8 pad1380[0x230];
} GAMEOBJECT;

extern "C" void SetSpecialMove(struct gameobject_s *, AIPATHNODE *, AIPATHNODE *, i8);

struct PathNode00411d90 {
    u8 pad00[0x4];
    nuvec_s position; // 0x4
    u8 pad10[0x4c];
};

struct Path00411d90 {
    u8 pad00[0x38];
    u8 inside_node_bits[0x7c - 0x38]; // 0x38
    PathNode00411d90 *nodes;          // 0x7c
};

struct Connection00411d90 {
    u32 traversal_flags[4]; // 0x0
    u8 node_indices[4];     // 0x10
    u8 pad14[0xc];
};

struct Packet00411d90 {
    u8 pad00[0x104];
    nuvec_s movement_destination;   // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x25];
    u8 path_connection_state; // 0x139
    u8 pad13a[0x1e];
    Path00411d90 *path;             // 0x158
    Connection00411d90 *connection; // 0x15c
    u8 direction;                   // 0x160
    u8 pad161[0x8f];
    u32 flags; // 0x1f0
    u8 pad1f4[0xc];
};

struct Owner00412f80 {
    u8 pad00[0x9c8];
};

struct Object00412f80 {
    Owner00412f80 *owner; // 0x0
    u8 pad04[0x25a];
    u16 flags; // 0x25e
};

struct GameObject_s {
    u8 pad00[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x1548];
};

struct TeleportNodeView;
i32 FUN_007e9200(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
struct Unk5e5a20Obj;
int FUN_009546e0(Unk5e5a20Obj *o);
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct UnkAIResetView;

i32 FUN_007eb510(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    Connection00411d90 *connection = packet->connection;
    i32 from = connection->node_indices[packet->direction];
    i32 to = connection->node_indices[packet->direction == 0];
    PathNode00411d90 *target = &packet->path->nodes[to];
    packet->movement_destination = packet->path->nodes[from].position;
    packet->movement_stopping_distance = 0.0f;
    if ((connection->traversal_flags[packet->direction] & 0x200) == 0 && (packet->path->inside_node_bits[to / 8] & (1 << (to % 8))) != 0) {
        if (FUN_007e9200((GameObject_s *)owner, (TeleportNodeView *)target, 0, 0) != 0) {
            return 1;
        }
        packet->path_connection_state = 0;
    } else {
        if (packet->path_connection_state != 0 && FUN_007e9200((GameObject_s *)owner, (TeleportNodeView *)target, 0, 0) != 0) {
            return 1;
        }
        switch (packet->path_connection_state) {
            case 0:
                if (FUN_009546e0((Unk5e5a20Obj *)owner) == 0) {
                    break;
                }
                packet->path_connection_state = 1;
            case 1:
                if (FUN_009546e0((Unk5e5a20Obj *)owner) != 0 &&
                    !(UAT(owner, 0x17c, f32) > UAT(UAT(owner, 0x9a8, char *), 0x34, f32) && UAT(owner, 0x6c, f32) > 0.0f)) {
                    break;
                }
                packet->path_connection_state = 2;
            case 2:
                packet->path_connection_state = 0;
                ((void (*)(UnkAIResetView *o, u32 a, u32 b, u8 c))SetSpecialMove)((UnkAIResetView *)owner, (u32)target, 0, 0);
                packet->movement_destination = target->position;
                packet->movement_stopping_distance = 0.0f;
                break;
        }
    }
    object->flags |= 0x2000;
    return 1;
}

void ReleaseTakeOver(struct GameObject_s *, int, int);
typedef void (*ReleaseTakeOver_fn)(GameObject_s *obj, i32 a);

i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

i32 FUN_007eb6d0(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    if (UAT(UAT(UAT(owner, 0x54, char *), 0x24, char *), 0xf0, u8) & 0x40) {
        GameObject_s *participant = UAT(owner, 0x1140, GameObject_s *);
        if (participant != 0) {
            PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
            ((ReleaseTakeOver_fn)ReleaseTakeOver)(participant, 1);
            StartBigJump(participant, &destination->position, 0, 0.5f, 1.0f, 0, 0);
            ((void (*)(UnkAIResetView *o, u32 a, u32 b, u8 c))SetSpecialMove)((UnkAIResetView *)participant, (u32)destination, 0, 3);
        }
        return 1;
    }
    return 0;
}

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
