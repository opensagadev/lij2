// from lij1 legogame/shop_unk.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(char *name, nuvec_s *pos);

void FUN_007f5260(void *);
typedef void (*FUN_007f5260_fn)(void);

void FUN_0078ed80(f32 strength, f32 duration, i32 frames, i32 flag);

void Shop_BuyCheatFx() {
    ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)("Shop_BuyCheat", 0);
    ((FUN_007f5260_fn)FUN_007f5260)();
    FUN_0078ed80(0.0f, 0.0f, 2, 1);
}

struct nuvec_s;
