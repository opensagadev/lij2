// from lij1 legogame/starwars_gameai.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
struct gameobject_s;
typedef i32 NUANG;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

f32 NuVecXZDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

typedef struct AIPATHINFO {
    // size 0x18
    struct AIPATH *path;
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0x7];
    f32 distance; // 0x10
    f32 width;    // 0x14
} AIPATHINFO;

struct AIPACKET;
struct APIOBJECT;
#pragma pack(push, 1)
#pragma pack(pop)
struct AIPATHCNX;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct AIPATHNODE;
typedef struct AIPACKET AIPACKET;

struct AIPACKET {
    u8 pad00[0xd0];
    struct gameobject_s *owner; // 0xd0
    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0xc];
    f32 mover_height; // 0x120
    u8 pad124[0x15];

    union { // size 0x1
        u8 path_update_flag;
        u8 path_connection_state;
    }; // 0x139

    u8 pad13a[0x1e];
    AIPATHINFO path_info; // 0x158
    u8 pad170[0x70];
    AIPATHINFO fallback_path_info; // 0x1e0
    u8 pad1f8[0x2c];
};

typedef struct APIOBJECT {
    // size 0x280
    struct gameobject_s *owner;
    u8 pad04[0x10];
    NUVEC position; // 0x14
    u8 pad20[0x1f2];
    u16 ai_collision_priority; // 0x212
    u8 pad214[0x24];
} APIOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x4];

    union { // size 0xa
        u8 unknown_028e[0xa];

        struct {                                // size 0xa
            u16 surface_effect_count;           // 0x025a
            u16 surface_effect_id;              // 0x025c
            u16 ai_collision_priority;          // 0x025e
            u16 ai_resolved_collision_priority; // 0x0260
            u8 ai_priority_reserved_296[0x2];   // 0x0262
        };
    }; // 0x025a

    u8 pad76[0x134e];
} GAMEOBJECT;

struct AIPATH;
typedef struct APIOBJECT *(*AI_GET_NAMED_OBJECT)(void *, char *);
typedef struct AIPATHNODE AIPATHNODE;

typedef struct AIPATHCNX {
    u8 pad00[0x10];
    u8 node_indices[2]; // 0x10
    i16 rotation;       // 0x12
    u8 pad14[0x2];
    u8 open; // 0x16
    u8 pad17;
    f32 distance;            // 0x18
    f32 horizontal_distance; // 0x1c
    u8 pad20[0xc];
} AIPATHCNX;

extern "C" f32 ai_moveradius;

struct AIPATHNODE {
    u8 pad00[0x4];
    NUVEC position; // 0x4
    f32 radius;     // 0x10
    u8 pad14[0x48];
};

typedef struct AIPATH {
    u8 pad00[0x7c];
    AIPATHNODE *nodes; // 0x7c
    u8 pad80[0x28];
} AIPATH;

typedef struct APIOBJECT *(*APIOBJECT_FROM_ID)(u8);
typedef struct APIOBJECT *(*GAMEOBJECT_LOOKUP_CALLBACK)(void *, char *);
extern "C" void SetSpecialMove(struct gameobject_s *, AIPATHNODE *, AIPATHNODE *, i8);

i32 StarWars_PrepareObstacle(AIPACKET *packet, APIOBJECT *object, i32 checks_unused) {
    i32 far_index;
    AIPATHNODE *near_node;
    AIPATHNODE *far_node;
    NUVEC offset;
    f32 radius;
    f32 distance;
    AIPATHCNX *destination;
    AIPATHCNX *current;
    f32 edge;
    i32 reset;

    if (packet->path_info.distance > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];

    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
    ((NuVecAdd_fn)NuVecAdd)(&packet->movement_destination, &near_node->position, &offset);
    offset.x = packet->path_info.width;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
    ((NuVecAdd_fn)NuVecAdd)(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        destination = packet->fallback_path_info.connection;
        current = packet->path_info.connection;
        reset = 0;
        if (destination == current) {
            edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.distance < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.distance > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_connection_state = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_connection_state) {
                case 0:
                    if (current->open == 0) {
                        packet->path_connection_state = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove(object->owner, far_node, NULL, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_connection_state = 0;
    }
    ((GAMEOBJECT *)object)->ai_collision_priority |= 0x2000;
    return 1;
}
