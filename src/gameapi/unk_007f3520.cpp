// from lij1 legoapi/camera.cpp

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
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
void NuVecRotateZ(NUVEC *out, NUVEC *input, NUANG angle);
void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

void NuMtxPreRotateX(NUMTX *, NUANG);
void NuMtxPreRotateY(NUMTX *, NUANG);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gamecamera_s {
    u8 pad00[0xb8];
    NUMTX render_mtx; // 0xb8
    u8 padf8[0xa8];
    NUVEC shake_offset;    // 0x1a0
    NUVEC shake_direction; // 0x1ac
    NUVEC shake_target;    // 0x1b8
    u8 pad1c4[0x18];
    f32 shake_amplitude; // 0x1dc
    f32 shake_intensity; // 0x1e0
    f32 shake_decay;     // 0x1e4
    f32 shake_freq;      // 0x1e8
    u8 pad1ec[0x50];
} GAMECAMERA;

#pragma pack(push, 1)
#pragma pack(pop)
void FUN_007c4ba0(NUVEC *, NUVEC *, NUVEC *, f32);
f32 SeekLinearF(f32, f32, f32);
i32 qrand(void);
extern f32 FRAMETIME;
extern struct GAMECAMERA_s *GameCam;
extern "C" f32 GameCamShakeRadius = 0.1f;
extern "C" f32 GameCamShakeRetarget = 0.025f;
extern "C" f32 GameCamShakeDirSeek = 10.0f;
extern "C" f32 GameCamShakeOffsetSeek = 2.0f;

void GameCam_UpdateShake(GAMECAMERA *camera, f32 ambient_amount) {
    NUVEC offset;
    f32 amount;
    f32 rate;
    if (camera == NULL) {
        camera = (*(GAMECAMERA **)&GameCam);
    }
    if (camera->shake_decay > 0.0f) {
        camera->shake_decay -= FRAMETIME;
    }
    if (camera->shake_decay > 0.0f) {
        amount = camera->shake_intensity;
    } else {
        amount = ambient_amount > 0.0f ? ambient_amount : 0.0f;
    }
    camera->shake_amplitude = SeekLinearF(camera->shake_amplitude, amount, FRAMETIME * 2.0f);
    if (NuVecDistSqr(&camera->shake_direction, &camera->shake_target, NULL) < GameCamShakeRetarget * GameCamShakeRetarget) {
        camera->shake_target.x = 0.0f;
        camera->shake_target.y = qrand() * (1.0f / 65535.0f) * GameCamShakeRadius;
        camera->shake_target.z = 0.0f;
        NuVecRotateZ(&camera->shake_target, &camera->shake_target, qrand());
        camera->shake_target.x *= 4.0f / 3.0f;
    }
    rate = GameCamShakeDirSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeDirSeek * camera->shake_freq;
    }
    FUN_007c4ba0(&camera->shake_direction, &camera->shake_direction, &camera->shake_target, rate);
    rate = GameCamShakeOffsetSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeOffsetSeek * camera->shake_freq;
    }
    FUN_007c4ba0(&camera->shake_offset, &camera->shake_offset, &camera->shake_direction, rate);
    NuVecScale(&offset, &camera->shake_offset, camera->shake_amplitude);
    NuMtxPreRotateX(&camera->render_mtx, (i32)(offset.y / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
    NuMtxPreRotateY(&camera->render_mtx, (i32)(offset.x / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
}
