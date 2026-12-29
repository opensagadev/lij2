// from lij1 legoapi/players.cpp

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

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x84c];
    struct GAMEPAD *pad; // 0x84c
    u8 pad850[0x1b8];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x64];
    u16 movement_angle; // 0x64
    u8 pad66[0xe7e];
    PLAYERPACKET player; // 0xee4
    u8 pad18ec[0x2e0];
} GAMEOBJECT;

typedef struct gamecamera_s {
    u8 pad00[0x1fc];

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    u8 pad200[0x30];
} GAMECAMERA;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct GAMEPAD {
    u8 pad00[0x26];
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x28];
    NUVEC *operator_data; // 0x54
    u8 pad58[0x8];
} GAMEPAD;

i32 RotDiff(u16 current, u16 target);
extern "C" GAMEOBJECT *player;
extern "C" GAMECAMERA *GameCam;
extern GAMEOBJECT *player;

i32 MovingBackwards(GAMEOBJECT *object) {
    GAMEPAD *pad = object->player.pad;
    i32 difference;
    if (pad->operator_data != NULL && pad->input_magnitude != 0.0f) {
        difference = RotDiff(object->player.pad->input_angle + GameCam->input_yaw, object->movement_angle);
        if (difference < -0x4000 || difference > 0x4000) {
            return 1;
        }
    }
    return 0;
}
