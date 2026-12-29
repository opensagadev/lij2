// from lij1 legogame/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(char *name, nuvec_s *pos);

struct TIMER_s {
    // size 0x10

    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
extern TIMER_s GameTimer;
float NuFmod(float a, float b);
struct nuvec_s;
struct numtx_s;
typedef struct numtx_s NUMTX;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

int qrand(void);
typedef WORLDINFO_s *(*qrand_fn)(void);

void AddVariableShotDebrisEffectTimed1(int, struct nuvec_s *, int, float, short, short, struct numtx_s *);
typedef void (*AddVariableShotDebrisEffectTimed1_fn)(char *world, nuvec_s *pos);

void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

struct Unk0048b790Obj {
    u8 pad00[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0x116];
    u16 f13e; // 0x152
};

void FUN_00870d10(Unk0048b790Obj *o) {
    nuvec_s pos = o->pos;
    o->f13e = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
    NuMtxSetRotationY((numtx_s *)o, o->f13e);
    NuMtxTranslate((numtx_s *)o, &pos);
    ((AddVariableShotDebrisEffectTimed1_fn)AddVariableShotDebrisEffectTimed1)((char *)((qrand_fn)qrand)(), &pos);
    ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)("Grv_GuardWeaponLp", &pos);
}
