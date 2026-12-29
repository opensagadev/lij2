// from lij1 legoapi/minicamcut.cpp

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

struct nugspline_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
void Hint_CancelCurrent(void);
extern i32 VehicleArea;

typedef struct nugspline_s {
    u8 pad00[0xc];
} NUGSPLINE;

extern "C" u8 ObstacleCamAlwaysSnapAngles;
extern "C" void GameCameraMakeMiniCut(NUGSPLINE *, f32, f32, f32, f32, i32, i32);
extern "C" i32 ObstacleCamHoldUntilPlayersMove;
extern "C" f32 ObstacleCamStart;
extern f32 ObstacleCamEnd;
extern f32 ObstacleCamTime;
extern "C" u16 ObstacleCamRotZ;
extern "C" f32 ObstacleCamBlendInTime;
extern f32 ObstacleCamBlendOutTime;
extern "C" NUVEC *ObstacleCamCutTgtPtr;
extern "C" NUVEC *ObstacleCamCutCamPtr;
extern i32 g_unk00acb110;
extern f32 g_unk00a97d4c;
extern struct Unk41a080Spline *ObstacleCamSpl;
#define GAMECAM_MODE_NONE (-1) /* none chosen yet: the next update picks one */

typedef struct gamecamera_s {
    u8 pad00[0x1c8];
    f32 blend_time;     // 0x1c8
    f32 blend_duration; // 0x1cc
    u8 pad1d0[0x50];
    i8 mode; // 0x220
    u8 pad221[0x3];
} GAMECAMERA;

#pragma pack(push, 1)
#pragma pack(pop)
extern struct GAMECAMERA_s *GameCam;
extern u16 ObstacleCamRotZ;
extern f32 ObstacleCamBlendInTime;
extern u8 ObstacleCamAlwaysSnapAngles;
extern f32 ObstacleCamEnd;
extern f32 ObstacleCamBlendOutTime;
extern f32 ObstacleCamStart;
extern i32 ObstacleCamHoldUntilPlayersMove;
extern f32 ObstacleCamTime;
extern NUVEC *ObstacleCamCutTgtPtr;
extern NUVEC *ObstacleCamCutCamPtr;

void GameCameraMakeMiniCut(NUGSPLINE *spline, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 borders, i32 hold_until_players_move) {
    if (spline == NULL) {
        return;
    }
    (*(struct nugspline_s **)&ObstacleCamSpl) = spline;
    ObstacleCamStart = start;
    ObstacleCamEnd = end;
    ObstacleCamTime = 0.0f;
    ObstacleCamRotZ = 0;
    ObstacleCamBlendInTime = blend_in;
    ObstacleCamBlendOutTime = blend_out;
    ObstacleCamCutTgtPtr = NULL;
    ObstacleCamCutCamPtr = NULL;
    g_unk00acb110 = borders;
    ObstacleCamHoldUntilPlayersMove = VehicleArea == 0 ? hold_until_players_move : 0;
    if (borders != 0) {
        if (start == 0.0f && blend_in <= 0.0f) {
            g_unk00a97d4c = 1.0f;
        }
    }
    if (start <= 0.0f && blend_in <= 0.0f) {
        (*(GAMECAMERA **)&GameCam)->mode = GAMECAM_MODE_NONE;
        (*(GAMECAMERA **)&GameCam)->blend_time = (*(GAMECAMERA **)&GameCam)->blend_duration;
    }
    Hint_CancelCurrent();
    ObstacleCamAlwaysSnapAngles = 0;
}
