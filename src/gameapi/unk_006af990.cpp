// from lij1 legogame/pc/d3dCore.cpp

#include "../nu2api/nucore/common.h"
#include <d3d9.h>

struct CD3DCoreGrab {
    int SaveBackBufferAsBMPInMemory(int, int, unsigned char **);
};

struct CD3DCoreGrabView {
    int SaveBackBufferAsBMPInMemory(int p0, int p1, void **p2) {
        return (int)((CD3DCoreGrab *)this)->SaveBackBufferAsBMPInMemory((int)p0, (int)p1, (unsigned char **)p2);
    }

    u8 pad00;
};

extern "C" int PcApiCallBufferCount;
extern "C" void *PcApiCallBuffer;
extern "C" void lij1_fn_NuFree(void *ptr, const char *file, int line);
extern class CD3DCore g_unk0103eb90;

void NudxFw_GrabThumbnailScreenshotAsBMP(int width, int height) {
    if (PcApiCallBuffer != 0) {
        lij1_fn_NuFree(PcApiCallBuffer, ".\\d3dApiCalls.cpp", 0x339);
    }
    PcApiCallBuffer = 0;
    PcApiCallBufferCount = 0;
    PcApiCallBufferCount = (*(CD3DCoreGrabView *)&g_unk0103eb90).SaveBackBufferAsBMPInMemory(width, height, &PcApiCallBuffer);
}
