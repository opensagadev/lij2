// from saga-pc legogame/indy_gameai.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AISYS;
struct DETONATOR_s;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct nuhspecial_s;
struct techno_s;
struct zipup_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecXZDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
struct AIPATHCNX;
struct AIPATH;
struct WORLDINFO_s;
struct gameobject_s;

typedef struct AIPATHINFO {
    // size 0x18
    struct AIPATH *path;
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0x7];
    f32 distance; // 0x10
    u8 pad14[0x4];
} AIPATHINFO;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct AIPATHNODE;
struct ai_helper_slot_s;
typedef struct AIPACKET AIPACKET;

struct AIPACKET {
    u8 pad00[0xd0];
    struct gameobject_s *owner; // 0xd0
    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x44];
    AIPATHINFO path_info; // 0x158
    u8 pad170[0x74];
    NUVEC *movement_look_target; // 0x1e4
    u8 pad1e8[0x24];
};

typedef struct APIOBJECT {
    // size 0x2b8
    struct gameobject_s *owner;
    u8 pad04[0x58];
    NUVEC position; // 0x5c
    u8 pad68[0x18];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x22c];
} APIOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xd4];

    union { // size 0x4
        void *grapple;
        struct GRAPPLE_MOTION *grapple_motion;
        struct GIZBUILDIT *buildit;
        struct GIZMOBLOWUP *carried_blowup;
        struct GIZSPINNER_s *pushed_spinner;
        struct PART *force_throw_part;
        struct techno_s *techno;
        struct gizobstacle_s *push_obstacle;
        struct zipup_s *attached_zipup;
        struct TUBE *attached_tube;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct security_door_record_s *security_door;
        struct attracto_s *attracto;
        struct SIGNAL_s *signal;
        struct TELEPORT_CONFIG *teleport;
        struct TIGHTROPE_s *tightrope;
        struct HATMACHINE *hat_machine;
        struct DETONATOR_s *detonator;
    }; // 0x0d4

    u8 padd8[0x19];
    i8 character_context; // 0xf1
    u8 padf2[0x696];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x90];

    union { // size 0x20c
        AIPACKET ai_packet;

        struct {                     // size 0x158
            u8 unknown_02c8[0x14c];  // 0x02c8
            NUVEC ai_terrain_origin; // 0x0414
        };
    }; // 0x02c8

    u8 pad2bc[0x478];
    PLAYERPACKET player; // 0x734
    u8 padebc[0x102f];
    u8 helper_wait;        // 0x1eeb
    u8 helper_retry_delay; // 0x1eec
    u8 pad1eed[0x7];

    union { // size 0x4

        struct {                // size 0x4
            u8 unknown_108c[4]; // 0x108c
        };

        u32 creature_flags;
        struct ai_helper_slot_s *indy_connection_helper;
    }; // 0x108c

    u8 pad1ef8[0xf8];
    NUVEC collision_position; // 0x1ff0
} GAMEOBJECT;

struct gizobstacle_s;

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0x84];
} GIZOBSTACLE;

typedef struct ai_helper_slot_s {
    // size 0x10
    struct AIPATHCNX *connection;
    /* the grapple (type 1, the only kind) */
    struct GRAPPLE_MOTION *target;
    u8 direction; // 0x8
    u8 type;      // 0x9
    u8 pad0a[0x6];
} AI_HELPER_SLOT;

typedef struct ai_helper_system_s {
    u8 pad00[0x8];
} AI_HELPER_SYSTEM;

typedef i32 (*AI_HELPER_FILTER)(AI_HELPER_SLOT *, struct gameobject_s *, struct AIPATHCNX *, u8, u8);

struct Ai445Entry *FUN_0092c9a0(struct Unk5e2220Table *, struct Ai445Obj *, int, unsigned char, i16,
                                int(__cdecl *)(struct Unk5e2220Entry *, struct Unk5e22c0 *, int, unsigned char, unsigned char));
typedef AI_HELPER_SLOT *(*FUN_0092c9a0_fn)(AI_HELPER_SYSTEM *system, struct gameobject_s *object, struct AIPATHCNX *connection,
                                           u8 direction, u8 type, AI_HELPER_FILTER filter);

struct AIPACKET;
struct APIOBJECT;
typedef struct AIPATHNODE AIPATHNODE;

typedef struct AIPATHCNX {
    u8 pad00[0x10];
    u8 node_indices[2]; // 0x10
    u8 pad12[0x6];
    f32 distance;            // 0x18
    f32 horizontal_distance; // 0x1c
    u8 pad20[0x4];
} AIPATHCNX;

extern f32 ai_moveradius;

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

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
extern "C" void SetSpecialMove(struct gameobject_s *, AIPATHNODE *, AIPATHNODE *, i8);

int FUN_0092ca50(struct Ai445Obj *, i16);
typedef i32 (*FUN_0092ca50_fn)(struct gameobject_s *, AIPATHNODE *, i32);

struct ai_helper_system_s;

typedef struct WORLDINFO_s {
    u8 pad00[0x4674];
    struct ai_helper_system_s *ai_connection_helpers; // 0x4674
    u8 pad4678[0xb34];
} WORLDINFO;

extern "C" WORLDINFO *WORLD;
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 Indy_PrepareGrapple(struct AIPACKET *packet, struct APIOBJECT *object, i32 checks);

extern "C" i32 IndyGrappleHelperOccupied(struct ai_helper_slot_s *helper, struct gameobject_s *owner, struct AIPATHCNX *connection,
                                         u8 direction, u8 type);

struct PLAYERPACKET;

void SetObjAsHeadTarget(struct GameObject_s *, struct GameObject_s *, int, float, float, float);
typedef void (*SetObjAsHeadTarget_fn)(struct gameobject_s *, struct gameobject_s *, i8, f32, f32, f32);

extern "C" i32 LEGOCONTEXT_GRAPPLE;

typedef struct GRAPPLE_MOTION {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0xdc];
} GRAPPLE_MOTION;

char *FindGameObjectByOwner(int, char *, int);
typedef GAMEOBJECT *(*FindGameObjectByOwner_fn)(void *, GAMEOBJECT *, AIPATHCNX *);

int FUN_007e9200(struct GameObject_s *, struct TeleportNodeView *, int, int(__cdecl *)(struct GameObject_s *));
typedef void (*FUN_007e9200_fn)(GAMEOBJECT *, void *, u8, u8, f32);

extern "C" GAMEOBJECT *player;
extern "C" i32 IndyGrappleHelperOccupied(AI_HELPER_SLOT *helper, GAMEOBJECT *owner, AIPATHCNX *connection, u8 direction, u8 type);

extern "C" i32 Indy_PrepareGrapple(AIPACKET *packet, APIOBJECT *object, i32 checks) {
    GAMEOBJECT *owner = object->owner;
    AIPATHNODE *source = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]];
    AIPATHNODE *destination = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    GRAPPLE_MOTION *grapple;
    GAMEOBJECT *occupant;
    NUVEC offset;
    f32 radius;
    f32 distance;
    if (((FUN_0092ca50_fn)FUN_0092ca50)(owner, destination, 0)) {
        return 1;
    }
    if (owner->indy_connection_helper != NULL) {
        if (owner->ai_packet.path_info.connection != owner->indy_connection_helper->connection ||
            (owner->indy_connection_helper->direction != 0xff &&
             owner->ai_packet.path_info.direction != owner->indy_connection_helper->direction) ||
            owner->indy_connection_helper->type != 1) {
            owner->indy_connection_helper = NULL;
        } else {
            grapple = owner->indy_connection_helper->target;
            if (!(owner->player.character_context == LEGOCONTEXT_GRAPPLE && owner->player.grapple == grapple) &&
                ((FindGameObjectByOwner_fn)FindGameObjectByOwner)(grapple, owner, packet->path_info.connection) != NULL) {
                owner->indy_connection_helper = NULL;
            }
        }
    }
    if (owner->indy_connection_helper == NULL) {
        owner->indy_connection_helper =
            ((FUN_0092c9a0_fn)FUN_0092c9a0)(WORLD->ai_connection_helpers, owner, NULL, 0, 1, IndyGrappleHelperOccupied);
    }
    if (owner->indy_connection_helper != NULL) {
        grapple = owner->indy_connection_helper->target;
        ((FUN_007e9200_fn)FUN_007e9200)(owner, grapple, 1, 0x32, 0.0f);
        if (owner->player.character_context == LEGOCONTEXT_GRAPPLE && owner->player.grapple == grapple) {
            owner->ai_packet.movement_destination = owner->position;
            owner->ai_packet.movement_stopping_distance = 0;
            SetSpecialMove(owner, destination, source, 7);
            if (owner->helper_retry_delay) {
                owner->helper_wait = 50;
                owner->helper_retry_delay = 0;
            }
            return 1;
        }
        offset.x = destination->position.x - source->position.x;
        offset.y = 0;
        offset.z = destination->position.z - source->position.z;
        radius = source->radius;
        if (radius < 0) {
            radius = 0;
        }
        NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
        ((NuVecAdd_fn)NuVecAdd)(&packet->movement_destination, &source->position, &offset);
        owner->ai_packet.movement_stopping_distance = 0;
        occupant = ((FindGameObjectByOwner_fn)FindGameObjectByOwner)(grapple, owner, packet->path_info.connection);
        if (occupant) {
            owner->ai_packet.movement_destination = owner->position;
            owner->ai_packet.movement_look_target = &occupant->collision_position;
            ((SetObjAsHeadTarget_fn)SetObjAsHeadTarget)(owner, occupant, 5, 1.0f, 0.0f, 0.0f);
            return 1;
        }
        distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
        if (checks && distance < ai_moveradius * ai_moveradius) {
            SetSpecialMove(owner, destination, source, 6);
        }
    } else {
        owner->ai_packet.movement_destination = owner->position;
        owner->ai_packet.movement_stopping_distance = 0;
    }
    return 1;
}
