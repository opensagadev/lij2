// from lij1 legoapi/audio.cpp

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
struct WORLDINFO_s;

typedef struct optionssave_s {
    u8 pad00[0x3];
    u8 sound_volume; // 0x3
    u8 music_volume; // 0x4
    u8 pad05[0x8];
} OPTIONSSAVE;

extern "C" f32 GameSetMusicVolume(OPTIONSSAVE *options);
extern "C" f32 GameSetSoundVolume(OPTIONSSAVE *options);
extern "C" void SetSoundFadeDist(struct WORLDINFO_s *world, OPTIONSSAVE *options);
extern "C" i32 (*SetSoundFadeDistCallBackFn)(struct WORLDINFO_s *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 VehicleArea;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_s {
    u8 pad00[0x5330];
} WORLDINFO;

extern "C" f32 nusound_fade_start;
extern "C" f32 nusound_fade_end;
f32 GameSetMusicVolume(OPTIONSSAVE *options);
f32 GameSetSoundVolume(OPTIONSSAVE *options);
extern "C" i32 (*SetSoundFadeDistCallBackFn)(WORLDINFO *);

extern "C" void SetSoundFadeDist(WORLDINFO *world, OPTIONSSAVE *options) {
    options->sound_volume = 8;
    options->music_volume = 6;
    if (SetSoundFadeDistCallBackFn == NULL || SetSoundFadeDistCallBackFn(world) == 0) {
        if (VehicleArea != 0) {
            nusound_fade_start = 10.0f;
            nusound_fade_end = 80.0f;
        } else {
            nusound_fade_start = 2.0f;
            nusound_fade_end = 15.0f;
        }
    }
    GameSetSoundVolume(options);
    GameSetMusicVolume(options);
}
