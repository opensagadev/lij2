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
#define CHARACTER_CONTEXT_NONE (-1)
#define CHARACTER_CONTEXT_COMBO_ROTATE 9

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
    u8 pad00[0x64 - 0x0];
    u16 movement_angle;
    u8 pad66[0x90 - 0x66];
    u16 facing_angle;
    u8 pad92[0x74c - 0x92];
    PLAYERPACKET player;
    u8 pad1154[0x1fd4 - 0x1154];
    u16 movement_facing_angle;
    u8 pad1fd6[0x1fd8 - 0x1fd6];
} GAMEOBJECT;

void FUN_008ca350(char *);
typedef void (*FUN_008ca350_fn)(GAMEOBJECT *);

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
