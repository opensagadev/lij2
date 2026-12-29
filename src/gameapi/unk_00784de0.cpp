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
extern "C" i32 PlayersUnderAttack;
extern "C" void MusicClearAll(void);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 MusicPlrsUnderAttack;
extern "C" f32 MusicSwapDelay;
extern "C" i32 MusicPlrsHoldAttack;
extern "C" i32 MusicRestoreTrack;
extern "C" i32 MusicFindCut;
extern "C" i32 MusicSeekIndex;
extern "C" i32 MusicActiveReset;
extern "C" f32 sticky_attack_time;
extern "C" i32 MusicInside;
extern "C" i32 CurrentMusicPair_Quiet;
extern "C" i32 MusicActive;
extern "C" i32 MusicOnFlag;

extern "C" void MusicClearAll() {
    MusicPlrsUnderAttack = 0;
    MusicActiveReset = 0;
    MusicActive = -1;
    sticky_attack_time = 0.0f;
    MusicSwapDelay = 0.0f;
    MusicSeekIndex = 0;
    PlayersUnderAttack = 0;
    MusicInside = 0;
    MusicFindCut = 0;
    MusicRestoreTrack = 0;
    MusicOnFlag = 1;
    MusicPlrsHoldAttack = 0;
    CurrentMusicPair_Quiet = -1;
}
