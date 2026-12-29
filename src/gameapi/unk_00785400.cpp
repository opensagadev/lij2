// from lij1 legoapi/audio_00594e70.cpp

#include "../nu2api/nucore/common.h"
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

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct gameobject_s;
extern "C" i32 TerrainLastChatterSfx;
extern f32 chattersfxwait;

void GameAudio_PlaySfxById(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfxById_fn)(i32, NUVEC *);

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define CHARACTER_CONTEXT_NONE (-1)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xfd];
    i8 character_context; // 0xfd
    u8 padfe[0x90a];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x6e];
    u8 dead; // 0x6e
    u8 pad6f[0x1f81];
    NUVEC collision_position; // 0x1ff0
    u8 pad1ffc[0x653];
    PLAYERPACKET player; // 0x264f
    u8 pad3057[0x2e1];
} GAMEOBJECT;

extern "C" void ChatterSfx(GAMEOBJECT *, i32, f32);
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
i32 qrand(void);
extern f32 FRAMETIME;
i32 ParticlesPerSecond(f32, f32);
extern "C" GAMEOBJECT *player;

extern "C" void ChatterSfx(GAMEOBJECT *object, i32 sound, f32 interval) {
    if (chattersfxwait <= 0.0f && ParticlesPerSecond(2.0f, FRAMETIME) > 0 && object->dead == 0 &&
        object->player.character_context == CHARACTER_CONTEXT_NONE) {
        if (sound != TerrainLastChatterSfx || !(interval > 0.0f)) {
            ((GameAudio_PlaySfxById_fn)GameAudio_PlaySfxById)(sound, &object->collision_position);
            chattersfxwait = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 2.0 + 3.0);
            TerrainLastChatterSfx = sound;
        } else {
            chattersfxwait = interval;
            TerrainLastChatterSfx = -1;
        }
    }
}
