// from lb1 gameapi/gamemessages_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct nuvec_s NUVEC;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0x118];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;

void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                     unsigned char green, unsigned char blue, u32 flags, float duration);

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, i32 arg5, u8 arg6, u8 arg7, u8 arg8);

struct GAMECAMERA_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void FUN_0078ed80(f32 a, f32 b, i32 c, i32 d);

void GameCam_NewShake(struct GAMECAMERA_s *, float, float, float, int);
typedef void (*GameCam_NewShake_fn)(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);

void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration, i32 message_id, u8 red, u8 green, u8 blue) {
    nuvec_s position;
    f32 doubled_scale;
    f64 half_scale;
    if (message_id != 0) {
        GameAudio_PlaySfx(0x41, 0, 0, 0);
        GameAudio_PlaySfx(0x3b, 0, 0, 0);
        FUN_0078ed80(0.7f, 0.0f, 0, 0);
        ((GameCam_NewShake_fn)GameCam_NewShake)(GameCam, 1.0f, 1.0f, 1.0f);
    }
    doubled_scale = (f64)scale + (f64)scale;
    position.x = x;
    position.y = y;
    position.z = 1.0f;
    half_scale = (f64)doubled_scale * 0.5;
    AddGameMessage(text, &position, doubled_scale, &position, doubled_scale + half_scale, red, green, blue, 0x4020, duration);
    AddGameMessage(text, &position, doubled_scale, &position, doubled_scale - half_scale, red, green, blue, 0x4020, duration);
}
