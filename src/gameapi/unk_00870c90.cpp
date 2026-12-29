// from lij1 legoapi/cheats.cpp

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
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x974];
    f32 powerup_time; // 0x974
    u8 pad978[0x90];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x6c];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x024c

    u8 pad6d[0xef3];
    PLAYERPACKET player; // 0xf60
    u8 pad1968[0x2e0];
} GAMEOBJECT;

extern "C" struct gameobject_s *Player[8];
extern f32 Cheat_PowerUpTime;
extern i32 ONEPLAYERPOWERUPS;

extern "C" i32 Cheat_PowerUpActive(i32 index) {
    i32 player;
    if (ONEPLAYERPOWERUPS != 0) {
        if (index != 0 && index != 1) {
            return 0;
        }
        for (player = 0; player < 2; ++player) {
            GAMEOBJECT *object = Player[player];
            if (object != NULL && object->player.powerup_time > 0.0f && (index == -1 || object->player_index == index)) {
                return 1;
            }
        }
    } else if (Cheat_PowerUpTime > 0.0f) {
        return 1;
    }
    return 0;
}
