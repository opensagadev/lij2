// from saga-pc gameapi/edtoolsall.cpp

#include "../nu2api/nucore/common.h"
struct numtl_s;

typedef struct numtl_s {
    u8 pad00[0x2c4];
} NUMTL;

extern "C" void NuMtlSetRenderPlaneUi(NUMTL *, i32);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" NUMTL *uimtls[5];
extern "C" NUMTL *uimtls[5];

extern "C" void eduiSetRenderPlane(i32 plane) {
    i32 i;
    for (i = 0; i < 4; i++) {
        NuMtlSetRenderPlaneUi(uimtls[i], plane);
    }
}
