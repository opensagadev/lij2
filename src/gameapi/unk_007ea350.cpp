// from lb1 batman/unk_004117f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct BugPitCyl;
struct GameObject_s;
struct TeleportNodeView;
struct UnkAIResetView;
struct nuhspecial_s;
struct BugPitCyl;
struct GameObject_s;
struct TeleportNodeView;
struct UnkAIResetView;
struct nuhspecial_s;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
float NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
i32 FUN_007ea350(void *self, void *p2, void *p3);

struct PathNode00411d90 {
    u8 pad00[0x4];
    nuvec_s position;   // 0x4
    f32 radius;         // 0x10
    f32 radius_squared; // 0x14
    u8 pad18[0xc];
    f32 min_height; // 0x24
    u8 pad28[0x3];
    u8 runtime_flags; // 0x2b
    u8 pad2c[0xa];
    u8 has_special; // 0x36
    u8 pad37[0xd];
    char special_handle[0x5c - 0x40]; // 0x44
};

struct Path00411d90 {
    u8 pad00[0x18];
    u8 updated_node_bits[0x38 - 0x18]; // 0x18
    u8 inside_node_bits[0x7c - 0x38];  // 0x38
    PathNode00411d90 *nodes;           // 0x7c
};

struct Connection00411d90 {
    u8 pad00[0x1f84];
    u32 traversal_flags[4]; // 0x1f84
    u8 node_indices[4];     // 0x1f94
    u8 pad1f98[0x8];
    f32 horizontal_distance; // 0x1fa0
};

struct Packet00411d90 {
    u8 pad00[0x104];
    nuvec_s movement_destination;   // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0xc];
    f32 mover_height;     // 0x120
    i16 inside_path_node; // 0x124
    u8 pad126[0x13];
    u8 path_connection_state; // 0x139
    u8 pad13a[0x1e];
    Path00411d90 *path;             // 0x158
    Connection00411d90 *connection; // 0x15c
    u8 direction;                   // 0x160
    u8 pad161[0x5];
    u8 path_flags; // 0x166
    u8 pad167;
    f32 path_distance; // 0x168
    u8 pad16c[0x80];
    nuvec_s *movement_look_target; // 0x1ec
    u8 pad1f0[0x14];
    u32 flags; // 0x204
    u8 pad208[0x8];
    u32 capabilities; // 0x210
};

extern f32 BatmanJumpDistance[3];
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

i32 FUN_007e9200(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
extern i32 g_unk0096048c;
extern u32 lb1_var_0095f728;

struct Flags00411d90 {
    // GameObject +0x140c
    u32 low : 16;
    u32 jump_pending : 1; // 0x0
    u32 high : 15;        // 0x0
};

int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern f32 ai_moveradius;
extern f32 jump_stuck_time;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern GameObject_s *player;

enum { AIJUMP_NONE, AIJUMP_APPROACH, AIJUMP_BACK_UP, AIJUMP_RUN_UP, AIJUMP_TAKE_OFF, AIJUMP_JUMP };

i32 FUN_007ea350(void *self, void *p2, void *p3) {
    Packet00411d90 *packet = (Packet00411d90 *)self;
    i32 index;
    char *owner;
    u32 flags;
    i32 destination_index = 0;
    PathNode00411d90 *source = 0;
    PathNode00411d90 *destination = 0;
    nuvec_s offset;
    Connection00411d90 *connection;
    f32 distance;
    f32 radius;
    i32 ready = 0;
    f32 jump_distance;
    char *other;

    owner = UAT(p2, 0, char *);
    flags = packet->connection->traversal_flags[packet->direction] & packet->capabilities;
    if (packet->path_flags & 1) {
        source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
        destination_index = packet->connection->node_indices[packet->direction == 0];
        destination = &packet->path->nodes[destination_index];
        if ((flags & 0x1000000) == 0 && UAT(owner, 0x9db, i8) != g_unk0096048c) {
            distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x14), &destination->position, &offset);
            if (!(distance < destination->radius_squared)) {
                if ((packet->connection->traversal_flags[packet->direction] & 0x200) == 0 &&
                    packet->inside_path_node != destination_index &&
                    (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                    if (FUN_007e9200((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                        return 1;
                    }
                    packet->path_connection_state = AIJUMP_APPROACH;
                } else if (packet->path_connection_state == AIJUMP_NONE) {
                    distance = packet->path_distance * packet->connection->horizontal_distance;
                    packet->path_connection_state = AIJUMP_APPROACH;
                    if (packet->direction != 0) {
                        if (distance < source->radius) {
                            packet->path_connection_state = AIJUMP_NONE;
                        }
                    } else if (distance > packet->connection->horizontal_distance - destination->radius) {
                        packet->path_connection_state = AIJUMP_NONE;
                    }
                }
            } else {
                packet->path_connection_state = AIJUMP_NONE;
            }
        } else {
            if (UAT(owner, 0x9db, i8) == g_unk0096048c) {
                nuvec_s pos;
                pos.x = UAT(owner, 0x14, f32);
                pos.y = UAT(owner, 0x7c8, f32);
                pos.z = UAT(owner, 0x1c, f32);
                if (BugPitPosInCylinder(&pos, (BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            if (packet->path_connection_state == AIJUMP_NONE) {
                packet->path_connection_state = AIJUMP_APPROACH;
            }
        }
    } else {
        packet->path_connection_state = AIJUMP_NONE;
    }
    if (packet->path_connection_state != AIJUMP_NONE) {
        offset.x = destination->position.x - source->position.x;
        offset.y = 0.0f;
        offset.z = destination->position.z - source->position.z;
        radius = source->radius;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &source->position, &offset);
        distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x14), &packet->movement_destination, &offset);
        if (p3 != 0 && (distance < ai_moveradius * ai_moveradius || UAT(owner, 0x1d8, f32) > jump_stuck_time || (flags & 0x1000000) != 0 ||
                        UAT(owner, 0x9db, i8) == g_unk0096048c || UAT(owner, 0x9db, i8) == 0x44)) {
            ready = 1;
            packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x14);
        }
        packet->movement_stopping_distance = 0.0f;
        if (flags & 4) {
            jump_distance = BatmanJumpDistance[2];
        } else if (flags & 2) {
            jump_distance = BatmanJumpDistance[1];
        } else if (flags & 0x20) {
            jump_distance = BatmanJumpDistance[1];
        } else {
            jump_distance = BatmanJumpDistance[0];
        }
        if (packet->connection->traversal_flags[packet->direction] & 0x800) {
            packet->flags |= 0x800000;
            packet->path_connection_state = AIJUMP_APPROACH;
        }
        switch (packet->path_connection_state) {
            case AIJUMP_APPROACH:
                if (ready != 0) {
                    u32 traversal = packet->connection->traversal_flags[packet->direction];
                    if ((traversal & 0x200) == 0 && packet->inside_path_node != destination_index &&
                        (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                        if (FUN_007e9200((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                            return 1;
                        }
                    } else if ((traversal & 0x800) == 0) {
                        if ((traversal & 0x400) != 0 || ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
                            NuSpecialCompare((nuhspecial_s *)source->special_handle, (nuhspecial_s *)destination->special_handle) != 0) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                        } else {
                            packet->path_connection_state = AIJUMP_BACK_UP;
                        }
                    }
                }
                break;
            case AIJUMP_BACK_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x400) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist((nuvec_s *)((char *)p2 + 0x14), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius > jump_distance) {
                        packet->path_connection_state = AIJUMP_RUN_UP;
                        if ((destination->runtime_flags & 2) == 0) {
                            UAT(owner, 0x13e8, f32) = distance;
                        } else {
                            UAT(owner, 0x13e8, f32) = 0.0f;
                        }
                    }
                }
                break;
            case AIJUMP_RUN_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x400) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist((nuvec_s *)((char *)p2 + 0x14), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius < jump_distance) {
                        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0) {
                            UAT(owner, 0x13e8, f32) = 0.0f;
                        }
                        if (distance > UAT(owner, 0x13e8, f32)) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                            UAT(owner, 0x13e8, f32) = 0.0f;
                        } else {
                            UAT(owner, 0x13e8, f32) = distance;
                        }
                    }
                }
                break;
            case AIJUMP_TAKE_OFF:
                if (packet->connection->traversal_flags[packet->direction] & 0x26) {
                    if (UAT(owner, 0x11c4, f32) <= 0.0f) {
                        packet->path_connection_state = AIJUMP_JUMP;
                        UAT(owner, 0x140c, Flags00411d90).jump_pending = 1;
                    }
                    break;
                }
                packet->path_connection_state = AIJUMP_JUMP;
                UAT(owner, 0x140c, Flags00411d90).jump_pending = 0;
            case AIJUMP_JUMP:
                if (FUN_007e9200((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                    return 1;
                }
                connection = packet->connection;
                if ((connection->traversal_flags[packet->direction] & 0x200) == 0) {
                    other = (char *)Obj;
                    for (index = 0; index < HIGHGAMEOBJECT; ++index, other += 0x22d0) {
                        if ((UAT(other, 0x4c, u32) & 1) == 0 || other == owner || (UAT(other, 0x4c, u32) & 0x2000) == 0 ||
                            UAT(other, 0x6e, u8) != 0) {
                            continue;
                        }
                        if (other != (char *)player && UAT(other, 0x3ec, Connection00411d90 *) == connection &&
                            UAT(other, 0x244, void *) == 0 && UAT(other, 0x1e9, u8) < packet->path_connection_state) {
                            continue;
                        }
                        if (UAT(owner, 0x24, f32) > destination->position.y + 0.5 * ai_moveradius) {
                            if (UAT(other, 0x24, f32) > destination->position.y + 0.5 * ai_moveradius) {
                                continue;
                            }
                        } else if (destination->position.y - 0.5 * ai_moveradius > UAT(owner, 0x24, f32) &&
                                   destination->position.y - 0.5 * ai_moveradius > UAT(other, 0x24, f32)) {
                            continue;
                        }
                        radius = UAT(other, 0x1d0, f32) + UAT(other, 0x1d0, f32) + packet->mover_height;
                        offset.x = UAT(other, 0x14, f32) - destination->position.x;
                        if (!(offset.x < radius && offset.x > -radius)) {
                            continue;
                        }
                        offset.z = UAT(other, 0x1c, f32) - destination->position.z;
                        if (!(offset.z < radius && offset.x > -radius) || !(UAT(other, 0x30, f32) >= destination->position.y) ||
                            !(UAT(other, 0x24, f32) <= destination->position.y + UAT(owner, 0x2020, f32))) {
                            continue;
                        }
                        distance = offset.x * offset.x + offset.z * offset.z;
                        if (!(distance < radius * radius)) {
                            continue;
                        }
                        packet->path_connection_state = AIJUMP_APPROACH;
                        UAT(p2, 0x25e, u16) |= 0x2000;
                        return 1;
                    }
                }
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, 0, 1);
                UAT(UAT(owner, 0x1730, char *), 8, u32) |= lb1_var_0095f728;
                break;
        }
        UAT(p2, 0x25e, u16) |= 0x2000;
        return 1;
    }
    return 0;
}
