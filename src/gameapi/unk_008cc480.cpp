// from lij1 legoapi/climbing.cpp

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
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct GAMEPAD {
    u8 pad00[0x28];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x34];
} GAMEPAD;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf2];
    i16 context_animation; // 0xf2
    u8 padf4[0x758];
    struct GAMEPAD *pad; // 0x84c
    u8 pad850[0x1b8];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0xee4];
    PLAYERPACKET player; // 0xee4
    u8 pad18ec[0x2e0];
} GAMEOBJECT;

extern "C" i16 LEGOACT_IDLE;
extern "C" i16 LEGOACT_WALK;
extern "C" i16 LEGOACT_MAGNET_WALK_METAL;

extern "C" void Climb_SetMagnetAction(GAMEOBJECT *object) {
    object->player.context_animation = LEGOACT_IDLE;
    if (object->player.pad->input_magnitude > 0.0f) {
        if (LEGOACT_MAGNET_WALK_METAL != -1) {
            object->player.context_animation = LEGOACT_MAGNET_WALK_METAL;
        } else if (LEGOACT_WALK != -1) {
            object->player.context_animation = LEGOACT_WALK;
        }
    }
}
