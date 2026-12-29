// from lij1 legoapi/unk_00595e70.cpp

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
struct SoundTable;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct WORLDINFO_s;
struct level_data_s;
extern "C" void UpdateLevelSfx(struct WORLDINFO_s *, i32);
extern i32 CUTSTOPGAME;
extern "C" NUVEC nusound_special_positions[5];
extern "C" void PlaySfxById(i32, NUVEC *);
extern "C" void SfxBitsRestore(struct SoundTable *table);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_s {
    u8 pad00[0x12c];
    struct level_data_s *current_level; // 0x12c
    u8 pad130[0x5200];
} WORLDINFO;

extern "C" i32 NuSound3SetReverb(i32 enable);
struct GAMEAUDIO_595e70;
extern struct SfxTableIndy *g_unk00ec5980;

struct GAMEAUDIO_595e70 {
    u8 pad00[0x4];
    i32 (*check_reverb_fn)(void); // 0x4
    u8 pad08[0x194];
};

static void GameAudio_PlaySfxById_595e70(i32 sfx_id, nuvec_s *position, i32 flags, i32) {
    if (flags != 0) {
        if (flags == 1 || flags == 3) {
            ((nuvec_s *)nusound_special_positions)[1] = *position;
            PlaySfxById(sfx_id, &((nuvec_s *)nusound_special_positions)[1]);
        }
        if (flags == 2 || flags == 3) {
            ((nuvec_s *)nusound_special_positions)[2] = *position;
            PlaySfxById(sfx_id, &((nuvec_s *)nusound_special_positions)[2]);
        }
    } else {
        PlaySfxById(sfx_id, position);
    }
}

typedef struct LEVELDATA_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0x42];
    i16 sfx_ambient; // 0xaa
    u8 padac[0xb0];
} LEVELDATA;

typedef struct WORLDINFO_s_595e70 {
    u8 pad00[0x130];
    LEVELDATA_s *current_level; // 0x130
    u8 pad134[0x50c4];
} WORLDINFO_595e70;

void SfxBitsRestore(void *tab);
extern u8 CurrentSFXTAB[];

void UpdateLevelSfx(WORLDINFO_s_595e70 *world, i32 paused) {
    i32 (*check_reverb)(void);
    SfxBitsRestore(CurrentSFXTAB);
    if (paused == 0 && (check_reverb = (*(GAMEAUDIO_595e70 **)&g_unk00ec5980)->check_reverb_fn) != 0 && check_reverb() != 0) {
        NuSound3SetReverb(1);
    } else {
        NuSound3SetReverb(0);
        if (paused != 0) {
            return;
        }
    }
    if (CUTSTOPGAME == 0 && world->current_level->sfx_ambient != -1) {
        GameAudio_PlaySfxById_595e70(world->current_level->sfx_ambient, 0, 0, 0);
    }
}
