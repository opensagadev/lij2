// from lij1 gameapi/unk_005a7ef0.cpp

#include "../nu2api/nucore/common.h"
struct GAMEANIMSET_s;

typedef struct GAMEANIMSET_s {
    u8 pad00[0x14];
    i32 state; // 0x14
    u8 pad18[0x10];
} GAMEANIMSET;

typedef struct GIZOBSTACLE_s {
    u8 pad00[0xa0];
    GAMEANIMSET *parts; // 0xa0
    u8 pada4[0x74];
    u32 flags90; // 0x118
    u8 pad11c[0x44];

    union {
        u32 flags; // 0xc4

        struct {
            u32 active : 1;            // bit 0
            u32 visible : 1;           // bit 1
            u32 techno_controlled : 1; // bit 2
            u32 push_controlled : 1;   // bit 3
            u32 b4 : 7;
            u32 b11 : 1; // bit 11
            u32 b12 : 1;
            u32 stay_open : 1; // bit 13
            u32 stay_shut : 1; // bit 14
            u32 b15 : 1;       // bit 15
            u32 b16 : 1;       // bit 16
            u32 b17 : 1;       // bit 17
            u32 b18 : 1;       // bit 18
            u32 b19 : 1;       // bit 19
            u32 b20 : 1;       // bit 20
            u32 b21 : 1;
            u32 b22 : 1; // bit 22
        };
    };
} GIZOBSTACLE;

void GizObstacleUpdate_Proximity(struct gizobstacle_s *);
typedef void (*GizObstacleUpdate_Proximity_fn)(GIZOBSTACLE *obstacle);

void GizObstacleUpdate_NoTrigger(GIZOBSTACLE *obstacle) {
    if ((obstacle->flags90 & 0x800) || obstacle->stay_open || obstacle->parts->state != 0) {
        obstacle->stay_shut = 1;
        ((GizObstacleUpdate_Proximity_fn)GizObstacleUpdate_Proximity)(obstacle);
    }
}
