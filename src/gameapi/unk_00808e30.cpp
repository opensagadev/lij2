// from lij1 legogame/unk_00500f90.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct GameObject_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct TORPEDOPACKET {
    // size 0x88
    u8 count;
    u8 pad01[0x87];
    u8 flags; // 0x88
    u8 pad89[0x3a];
    NUVEC pickup_positions[5]; // 0xc3
    u8 padff[0x11];
} TORPEDOPACKET;

void FUN_008c0d70(__int64, int, int, int, struct nuvec_s *, struct nuvec_s *, float, int, float, float, int, int, int);
typedef void (*FUN_008c0d70_fn)(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused,
                                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);

extern NUVEC v010;

void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count) {
    i32 index;
    if (packet == NULL || count == 0) {
        return;
    }
    if (count > packet->count) {
        count = packet->count;
    } else if (count < 0) {
        return;
    }
    for (index = 1; index <= count; ++index) {
        ((FUN_008c0d70_fn)FUN_008c0d70)(0, 0, 1, 0, &packet->pickup_positions[packet->count - index], &v010, 5.0f, -1, 1.0f, 2000000.0f,
                                        NULL, 1, 0);
    }
    packet->count = (u8)(packet->count - count);
}

struct nuvec_s;
