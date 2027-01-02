// from saga-pc legogame/batman_gameai.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct gameobject_s;

typedef struct AIPATHINFO {
    // size 0x18
    struct AIPATH *path;
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0xf];
} AIPATHINFO;

struct AIPATH;
struct AIPACKET;
struct APIOBJECT;
typedef struct AIPATHNODE AIPATHNODE;

typedef struct AIPATHCNX {
    u8 pad00[0x10];
    u8 node_indices[2]; // 0x10
    u8 pad12[0x12];
} AIPATHCNX;

struct AIPATHNODE {
    u8 pad00[0x4];
    NUVEC position; // 0x4
    u8 pad10[0x4c];
};

typedef struct AIPATH {
    u8 pad00[0x7c];
    AIPATHNODE *nodes; // 0x7c
    u8 pad80[0x28];
} AIPATH;

extern "C" void SetSpecialMove(struct gameobject_s *, AIPATHNODE *, AIPATHNODE *, i8);

int FUN_007e9200(struct GameObject_s *, struct TeleportNodeView *, int, int(__cdecl *)(struct GameObject_s *));
typedef i32 (*FUN_007e9200_fn)(struct gameobject_s *, AIPATHNODE *, i32);

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct AIPATHCNX;
struct AIPATHNODE;
struct GAMEPAD;
typedef struct AIPACKET AIPACKET;
#define CHARACTER_CONTEXT_TELEPORT 15

struct AIPACKET {
    u8 pad00[0xd0];
    struct gameobject_s *owner; // 0xd0
    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x44];
    AIPATHINFO path_info; // 0x158
    u8 pad170[0x9c];
};

typedef struct APIOBJECT {
    // size 0x2b8
    struct gameobject_s *owner;
    u8 pad04[0x58];
    NUVEC position; // 0x5c
    u8 pad68[0x22a];
    u16 ai_collision_priority; // 0x292
    u8 pad294[0x24];
} APIOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf1];
    i8 character_context; // 0xf1
    u8 padf2[0x4ee];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x1a4];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x226];

    union { // size 0xa
        u8 unknown_028e[0xa];

        struct {                                // size 0xa
            u16 surface_effect_count;           // 0x028e
            u16 surface_effect_id;              // 0x0290
            u16 ai_collision_priority;          // 0x0292
            u16 ai_resolved_collision_priority; // 0x0294
            u8 ai_priority_reserved_296[0x2];   // 0x0296
        };
    }; // 0x028e

    u8 pad298[0x42c];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0x244];

    union { // size 0x4

        struct {                // size 0x4
            u8 unknown_1090[2]; // 0x1090
            u8 unknown_1092;    // 0x1092
            u8 unknown_1093;    // 0x1093
        };

        f32 special_move_timer;
    }; // 0x1090

    u8 pad1094[0x44];
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct GAMEPAD {
    u8 pad00[0x4];
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x54];
} GAMEPAD;

extern u32 g_unk00ec63c8;
extern "C" i32 Batman_PrepareSpecialUse(AIPACKET *packet, APIOBJECT *object, i32 checks_unused);

void GameObjectSetCanUse(struct GameObject_s *, void *, unsigned char, unsigned char, float);
typedef void (*GameObjectSetCanUse_fn)(GAMEOBJECT *, void *, u8, u8, f32);

extern "C" GAMEOBJECT *player;

extern "C" i32 Batman_PrepareSpecialUse(AIPACKET *packet, APIOBJECT *object, i32 checks_unused) {
    GAMEOBJECT *owner;
    AIPATHNODE *destination;
    AIPATHCNX *connection;
    AIPATHNODE *source;

    owner = object->owner;
    if (owner->special_move_timer <= 0.0f) {
        destination = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if (owner->player.character_context == CHARACTER_CONTEXT_TELEPORT) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove(owner, destination, NULL, 2);
            ((GAMEOBJECT *)object)->ai_collision_priority |= 0x2000;
            return 1;
        }
        if (((FUN_007e9200_fn)FUN_007e9200)(owner, destination, 0) != 0) {
            return 1;
        }
        connection = packet->path_info.connection;
        source = &packet->path_info.path->nodes[connection->node_indices[packet->path_info.direction]];
        packet->movement_destination = source->position;
        packet->movement_stopping_distance = 0.0f;
        owner->player.pad->buttons_held |= g_unk00ec63c8;
        owner->player.pad->buttons_pressed |= g_unk00ec63c8;
        ((GameObjectSetCanUse_fn)GameObjectSetCanUse)(owner, NULL, 3, 1, 0.0f);
        ((GAMEOBJECT *)object)->ai_collision_priority |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = object->position;
        packet->movement_stopping_distance = 0.0f;
        ((GAMEOBJECT *)object)->ai_collision_priority |= 0x2000;
        return 1;
    }
}
