// from lij1 legoapi/worldinfo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
typedef struct nuvec_s NUVEC;
struct bolt_s;
struct WORLDINFO_s;
struct gameobject_s;
typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x15b0];
} GAMEOBJECT;

typedef struct WORLDINFO_s {
    u8 pad00[0x3d84];
    struct PORTALDOOR_s *portal_doors; // 0x3d84
    i32 portal_door_count;             // 0x3d88
    u8 pad3d8c[0x15a4];
} WORLDINFO;

typedef struct PORTALDOOR_s PORTALDOOR_s;

struct PORTALDOOR_s {
    u8 pad00[0xc];
    u16 flags; // 0xc
    u8 pad0e[0x2];
};

extern "C" void PortalDoors_Reset(WORLDINFO *world);
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void PortalDoors_Reset(WORLDINFO *world) {
    i32 index;
    PORTALDOOR_s *door = world->portal_doors;
    if (door != NULL) {
        for (index = 0; index < world->portal_door_count; ++index, ++door) {
            door->flags &= ~6;
        }
    }
}
