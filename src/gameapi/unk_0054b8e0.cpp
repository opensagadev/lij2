// from saga-pc gameapi/gameliball.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" void PlaySfxByIdAndSetVolumeAndPitch(i32, NUVEC *, f32, f32);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct nuvec_s;
extern "C" void FUN_0053ef90(i32, NUVEC *, f32, f32);
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, NUVEC *position, f32 volume, f32 pitch) {
    FUN_0053ef90(sfx_id, position, volume, pitch);
}
