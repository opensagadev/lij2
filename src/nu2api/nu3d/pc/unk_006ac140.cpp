// from lij1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp

#include "../../../nu2api/nucore/common.h"
#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <stdio.h>

class CD3DCoreGrab {
  public:
    u8 pad_0x0[0x1];
    void FUN_00523480();
    void FUN_00523b40(const void *vp);
    void FUN_00526530();
    i32 SaveBackBufferAsBMPInMemory(i32 width, i32 height, u8 **bitmap);
    void FUN_005235b0();
    void FUN_lb1x0052b0e0(char flag);
    void FUN_00523ee0(char a, char b, i32 mode);
};

#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\NuMovieGrab_PC.cpp"
extern "C" void *NuAllocUntracked(int size, const char *file, int line);
extern "C" void NuFree(void *ptr, const char *file, int line);

typedef struct numoviegrabinfo_s {
    i32 width;    // 0x0
    i32 height;   // 0x4
    i32 bpp;      // 0x8
    void *buffer; // 0xc
} NUMOVIEGRABINFO;

typedef struct nudisplaymode_s {
    i32 width;  // 0x0
    i32 height; // 0x4
    u8 pad08[0x8];
} NUDISPLAYMODE;

extern NUDISPLAYMODE *g_unk0103f1b4;
extern i32 g_unk0103f1b8;

i32 NuMovieGrabAttachFrameBuffer(NUMOVIEGRABINFO *info) {
    NUDISPLAYMODE mode = g_unk0103f1b4[g_unk0103f1b8];
    info->width = mode.width;
    info->height = mode.height;
    info->buffer = NuAllocUntracked(info->bpp * mode.height * mode.width + 0x3c, ORIGINAL_FILE, 0x2e);
    return info->buffer != 0;
}

extern class CD3DCore g_unk0103eb90;

i32 NuMovieGrabGetFrame(NUMOVIEGRABINFO *info) {
    if (info->buffer == 0) {
        return 0;
    }
    i32 width = info->width;
    i32 height = info->height;
    u8 *bitmap = 0;
    i32 size = (*(CD3DCoreGrab *)&g_unk0103eb90).SaveBackBufferAsBMPInMemory(width, height, &bitmap);
    if (size == *(i32 *)(bitmap + 2)) {
        u8 *pixels = bitmap + 0x36;
        if (info->bpp == 4) {
            memcpy(info->buffer, pixels, width * height * 4);
        } else if (info->bpp == 3) {
            for (i32 y = 0; y < info->height; y++) {
                for (i32 x = 0; x < info->width; x++) {
                    ((u8 *)info->buffer)[(info->width * y + x) * 3] = pixels[(info->width * y + x) * 4];
                    ((u8 *)info->buffer)[(info->width * y + x) * 3 + 1] = pixels[(info->width * y + x) * 4 + 1];
                    ((u8 *)info->buffer)[(info->width * y + x) * 3 + 2] = pixels[(info->width * y + x) * 4 + 2];
                }
            }
        }
        NuFree(bitmap, ORIGINAL_FILE, 0x87);
        return 1;
    }
    NuFree(bitmap, ORIGINAL_FILE, 0x8c);
    return 0;
}
