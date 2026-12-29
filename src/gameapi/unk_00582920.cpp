// from lij1 legogame/move_004bf220.cpp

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
#include <stdio.h>
#include <float.h>
#include <stdlib.h>
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define CHARACTER_CONTEXT_NONE (-1)
#define CHARACTER_CONTEXT_COMBO_ROTATE 9
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xb8];
    f32 context_timer; // 0xb8
    u8 padbc[0x4];
    f32 context_duration; // 0xc0
    u8 padc4[0x2a];
    u16 takeover_start_angle; // 0xee
    u8 padf0[0x7];
    u8 takeover_turn_direction; // 0xf7
    u8 padf8[0x5];
    i8 character_context; // 0xfd
    u8 padfe[0x90a];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x90];
    u16 facing_angle; // 0x90
    u8 pad92[0x1b4];
    u16 movement_angle; // 0x246
    u8 pad248[0x504];
    PLAYERPACKET player; // 0x74c
    u8 pad1154[0xe80];
    u16 movement_facing_angle; // 0x1fd4
    u8 pad1fd6[0x2];
} GAMEOBJECT;

void FUN_008ca350(char *);
typedef void (*FUN_008ca350_fn)(GAMEOBJECT *);

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
extern f32 FRAMETIME;
extern "C" GAMEOBJECT *player;

extern "C" void ComboRotateCode(GAMEOBJECT *object, i32 action_held) {
    f32 fraction;

    if (object->player.character_context != CHARACTER_CONTEXT_COMBO_ROTATE) {
        return;
    }
    object->player.context_timer += FRAMETIME;
    if (object->player.context_timer >= object->player.context_timer) {
        if (action_held != 0) {
            ((FUN_008ca350_fn)FUN_008ca350)(object);
        } else {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        fraction = 1.0f;
    } else {
        fraction = object->player.context_timer / object->player.context_duration;
    }
    if (object->player.takeover_turn_direction == 1) {
        object->movement_angle = object->player.takeover_start_angle - (i16)(fraction * -32768.0);
    } else {
        object->movement_angle = object->player.takeover_start_angle - (i16)(fraction * 32768.0);
    }
    object->facing_angle = object->movement_facing_angle = object->movement_angle;
}
