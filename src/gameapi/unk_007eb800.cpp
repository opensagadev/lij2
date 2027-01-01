// from lij1 legogame/unk_004114b0.cpp

#include "../nu2api/nucore/common.h"
struct GameObject_s;
struct TeleportNodeView;
struct UnkAIResetView;
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct GameObject_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct TeleportNodeView;
struct UnkAIResetView;
i32 FUN_007e9200(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

void UnkAIReset(struct UnkAIResetView *);
typedef void (*UnkAIReset_fn)(UnkAIResetView *o, u32 a, u32 b, u8 c);

struct PathNode00411d90 {
    u8 pad00[0x4];
    nuvec_s position; // 0x4
    u8 pad10[0x4c];
};

struct Path00411d90 {
    u8 pad00[0x7c];
    PathNode00411d90 *nodes; // 0x7c
};

struct Connection00411d90 {
    u8 pad00[0x10];
    u8 node_indices[4]; // 0x10
    u8 pad14[0xc];
};

struct Packet00411d90 {
    u8 pad00[0x104];
    nuvec_s movement_destination;   // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x44];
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

i32 FUN_007eb800(Packet00411d90 *packet, Object00412f80 *object) {
    PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
    char *owner = (char *)object->owner;
    if (FUN_007e9200((GameObject_s *)owner, (TeleportNodeView *)destination, 1, 0) != 0) {
        return 1;
    }
    if (UAT(owner, 0x9c5, i8) != 0x44 && UAT(owner, 0x1ef8, f32) <= 0.0f) {
        ((UnkAIReset_fn)UnkAIReset)((UnkAIResetView *)owner, (u32)destination, 0, 4);
        object->flags |= 0x2000;
        return 1;
    }
    return 0;
}

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
extern u32 g_unk00ec63c8;

i32 FUN_007ebed0(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    PathNode00411d90 *source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
    PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
    if (FUN_007e9200((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) == 0) {
        object->flags |= 0x2000;
        if (UAT(owner, 0x9c5, u8) != 0x46 && UAT(owner, 0x9c5, u8) != 0x6b && UAT(owner, 0x9c5, u8) != 0x6c) {
            packet->movement_destination = source->position;
            packet->movement_stopping_distance = 0.0f;
            if (UAT(owner, 0x1ef8, f32) <= 0.0f) {
                GameObjectSetCanUse((GameObject_s *)owner, 0, 1, 0x0, 0.0f);
                UAT(UAT(owner, 0x1730, char *), 4, u32) |= g_unk00ec63c8;
                UAT(UAT(owner, 0x1730, char *), 8, u32) |= g_unk00ec63c8;
            }
            return 0;
        }
        GameObjectSetCanUse((GameObject_s *)owner, UAT(owner, 0x830, void *), 1, 0x0, 0.0f);
        ((UnkAIReset_fn)UnkAIReset)((UnkAIResetView *)owner, (u32)destination, (u32)source, 8);
        UAT(owner, 0x1ef8, f32) = 1.0f;
        return 1;
    } else {
        return 1;
    }
}
