// from lij1 legoapi/edbobs.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuinstanim_s {
    u8 pad00[0x40];
    f32 tfactor; // 0x40
    u8 pad44[0x1c];
} NUINSTANIM;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

extern "C" i32 FUN_009582f0(NUINSTANIM *animation) {
    f32 tfactor;
    if (animation == NULL) {
        return -1;
    }
    tfactor = animation->tfactor;
    if (tfactor < 0.0f) {
        return 1;
    }
    if (tfactor > 0.0f) {
        return 0;
    }
    return -1;
}
