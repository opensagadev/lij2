// from saga-pc legogame/indy_gameai.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct AIPATHCNX;
struct gameobject_s;

typedef struct AIPATHINFO {
    u8 pad00[0x4];
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0xf];
} AIPATHINFO;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct ai_helper_slot_s;
typedef struct AIPACKET AIPACKET;

struct AIPACKET {
    u8 pad00[0xd0];
    struct gameobject_s *owner; // 0xd0
    u8 padd4[0x84];
    AIPATHINFO path_info; // 0x158
    u8 pad170[0x9c];
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0xb0];

    union { // size 0x20c
        AIPACKET ai_packet;

        struct {                     // size 0x158
            u8 unknown_02c8[0x14c];  // 0x02c8
            NUVEC ai_terrain_origin; // 0x0414
        };
    }; // 0x02c8

    u8 pad2bc[0xe1c];
} GAMEOBJECT;

typedef struct ai_helper_slot_s {
    // size 0x10
    struct AIPATHCNX *connection;
    /* the grapple (type 1, the only kind) */
    struct GRAPPLE_MOTION *target;
    u8 direction; // 0x8
    u8 type;      // 0x9
    u8 pad0a[0x6];
} AI_HELPER_SLOT;

struct AIPACKET;

typedef struct AIPATHCNX {
    u8 pad00[0x24];
} AIPATHCNX;

#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 IndyGrappleHelperOccupied(struct ai_helper_slot_s *helper, struct gameobject_s *owner, struct AIPATHCNX *connection,
                                         u8 direction, u8 type);

typedef struct GRAPPLE_MOTION {
    u8 pad00[0xf8];
} GRAPPLE_MOTION;

char *FindGameObjectByOwner(int, char *, int);
typedef GAMEOBJECT *(*FindGameObjectByOwner_fn)(void *, GAMEOBJECT *, AIPATHCNX *);

extern "C" i32 IndyGrappleHelperOccupied(AI_HELPER_SLOT *helper, GAMEOBJECT *owner, AIPATHCNX *connection, u8 direction, u8 type) {
    GRAPPLE_MOTION *grapple = helper->target;
    return ((FindGameObjectByOwner_fn)FindGameObjectByOwner)(grapple, owner, owner->ai_packet.path_info.connection) != NULL;
}
