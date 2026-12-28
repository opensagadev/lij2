// from lb1 batman/unk_004117f0.cpp

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

struct PathNode00411d90 { // 0x5c
    char pad0[4];
    nuvec_s position;
    f32 radius;
    f32 radius_squared;
    f32 min_height;
    char pad1c[0x2a - 0x1c];
    u8 has_special;
    u8 runtime_flags;
    char pad2c[0x40 - 0x2c];
    char special_handle[0x5c - 0x40];
};

struct Path00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connection00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Packet00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Path00411d90 *path;
    Connection00411d90 *connection;
    u8 direction;
    char pad161[0x166 - 0x161];
    u8 path_flags;
    char pad167;
    f32 path_distance;
    char pad16c[0x1ec - 0x16c];
    nuvec_s *movement_look_target;
    u32 flags;
    char pad1f4[0x1fc - 0x1f4];
    u32 capabilities;
};

struct Owner00412f80 {
    char pad0[0x418];
    char *node; // 0x418
    char pad41c[0x958 - 0x41c];
    nuvec_s launch_origin; // 0x958
    char pad964[0x9db - 0x964];
    u8 context; // 0x9db
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

typedef i32 (*PrepareSpecialMoveFn00414670)(Packet00411d90 *, Object00412f80 *, i32);

typedef i32 (*MidSpecialMoveFn00414850)(void *, void *, Object00412f80 *);

static i32 FUN_007eb030(Packet00411d90 *packet, Object00412f80 *object);

static i32 FUN_007eb6d0(Packet00411d90 *packet, Object00412f80 *object);

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

struct GameObject_s;
struct UnkAIResetView;
struct Unk5e2220Entry;
struct Unk5e22c0;
typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8);

i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c);

extern f32 ai_moveradius;

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareObstacle)
static i32 FUN_007eb030(Packet00411d90 *packet, Object00412f80 *object) {
    i32 far_index;
    if (packet->path_distance > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    PathNode00411d90 *near_node = &packet->path->nodes[packet->connection->node_indices[far_index == 0]];
    PathNode00411d90 *far_node = &packet->path->nodes[packet->connection->node_indices[far_index]];
    nuvec_s offset;
    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    f32 radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
    offset.x = UAT(packet, 0x16c, f32);
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, UAT(packet->connection, 0x12, i16));
    NuVecAdd(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    f32 distance = NuVecXZDistSqr((nuvec_s *)((char *)object + 0x5c), &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        Connection00411d90 *current = packet->connection;
        i32 reset = 0;
        if (UAT(packet, 0x1d4, Connection00411d90 *) == current) {
            f32 edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (UAT(packet, 0x1e0, f32) < 1.0f - edge) {
                    reset = 1;
                }
            } else if (UAT(packet, 0x1e0, f32) > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_connection_state = 0;
        } else {
            if (packet->direction == far_index) {
                return 0;
            }
            switch (packet->path_connection_state) {
                case 0:
                    if (UAT(current, 0x16, u8) == 0) {
                        packet->path_connection_state = 1;
                    }
                    break;
                case 1:
                    if (UAT(current, 0x16, u8) != 0) {
                        UnkAISet((UnkAIResetView *)object->owner, (u32)far_node, 0, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_connection_state = 0;
    }
    object->flags |= 0x2000;
    return 1;
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareTakeOverJump)
static i32 FUN_007eb6d0(Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    if (UAT(UAT(UAT(owner, 0x54, char *), 0x24, char *), 0x13c, u8) & 0x40) {
        GameObject_s *participant = UAT(owner, 0x1158, GameObject_s *);
        if (participant != 0) {
            PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
            ReleaseTakeOver(participant, 1);
            StartBigJump(participant, &destination->position, 0, 0.5f, 1.0f, 0, 0);
            UnkAISet((UnkAIResetView *)participant, (u32)destination, 0, 3);
        }
        return 1;
    }
    return 0;
}
