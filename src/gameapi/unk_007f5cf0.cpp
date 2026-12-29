// from lij1 gameapi/unk_005b3720.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;

typedef struct WORLDINFO_s {
    u8 pad00[0x184];
    struct WorldScene_s *current_gscn; // 0x184
    u8 pad188[0x20];
    void *terrain; // 0x1a8
    u8 pad1ac[0x70];
    u8 room_visibility_flag; // 0x21c
    u8 rooms_visible[0x100]; // 0x21d
    u8 pad31d[0x3];
    u8 *rooms_visible_ptr; // 0x320
    u8 pad324[0x2854];
} WORLDINFO;

struct WorldScene_s {
    u8 pad00[0x80];
    i32 num_rooms; // 0x80
    u8 *rooms;     // 0x84
};

extern "C" void FUN_009a38b0(void *value);
void Unk_009a2230(void);
extern "C" void FUN_009a38d0(void *value);

void WorldInfo_Register(WORLDINFO *world) {
    FUN_009a38b0(world->current_gscn);
    ((void (*)(void *))Unk_009a2230)(world->current_gscn);
    FUN_009a38d0(world->terrain);
}

void WorldInfo_UpdateRoomVisibility(WORLDINFO *world, i32 param) {
    u8 *vis = world->rooms_visible;
    world->room_visibility_flag = 1;
    world->rooms_visible_ptr = vis;
    memset(vis, 0, 0x100);
    WorldScene_s *gscn;
    i32 count;
    if (param == 0 && (gscn = world->current_gscn) != 0 && (count = gscn->num_rooms) > 0) {
        u8 *room = gscn->rooms;
        u8 *out = world->rooms_visible_ptr;
        for (i32 i = 0; i < count; i++) {
            *out = (room[0x1] >> 2) & 1;
            room += 0x18;
            out++;
        }
    }
}
