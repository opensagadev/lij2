// from lb1 gameapi/unk_005912b0.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nuthread.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/vuvec_unk.h"
#include "basething_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "rtlhelper_unk.h"
#include <new>
#include <string.h>
// ATL's template. Its i32 body is written out below, because the compiler takes
// the optimize pragma for a template instance from the end of the file.
template <typename N> N AtlAlignUp(N n, u32 nAlign);

template <> i32 AtlAlignUp<i32>(i32 n, u32 nAlign);

template <> i32 AtlAlignUp<i32>(i32 n, u32 nAlign) {
    return (i32)((n + (nAlign - 1)) & ~(i32)(nAlign - 1));
}

struct vufnt_s;
typedef struct vufnt_s VUFNT;

void NuQFntPushPrintMode(u32 mode);

void NuQFntPopPrintMode(void);

void NuQFntPushCoordinateSystem(i32 mode);

void NuQFntPopCoordinateSystem(void);

void NuQFntSet(vufnt_s *font);

void NuQFntSetScale(vufnt_s *font, f32 x_scale, f32 y_scale);

void NuQFntSetPointSize(vufnt_s *fontp, f32 width, f32 height);

struct QFntFile_s;
void NuQFntMove2d(QFntFile_s *font, f32 x, f32 y, f32 z);

void NuQFntSetColour2d(vufnt_s *font, u32 colour);

void NuQFntPrint2dU(vufnt_s *font, char *text);

float NuQFntGetLengthScale(void);

float NuQFntGetHeightScale(void);

struct MemTypeEntry {
    i32 size;
    char *name;
    MemTypeEntry *next;
};

struct MemFreeNode {
    MemFreeNode *next;
    i32 size;
};

struct MemoryManager {
    char pad0[8];
    MemFreeNode *freeList;
    i32 pools[0x90];
    i32 initialSize;
    i32 remaining;
    char showTypes;
    char pad1[0x484 - 0x255];
    MemTypeEntry *head;
    void RenderTypes();
    void RenderMemory();
    void DrawText(f32 x, f32 y, char *text, f32 scale, u32 colour);
};

void MemoryManager::DrawText(f32 x, f32 y, char *text, f32 scale, u32 colour) {
    if (text) {
        x = x * 640.0 * 16.0 / 640.0;
        y = y * 224.0 * 16.0 * 0.001953125;
        NuQFntPushPrintMode(2);
        NuQFntPushCoordinateSystem(1);
        NuQFntSet(0);
        NuQFntSetScale(0, scale, scale);
        NuQFntSetPointSize(0, scale, scale);
        NuQFntMove2d(0, x, y, 0.0f);
        NuQFntSetColour2d(0, 0x80000000);
        NuQFntPrint2dU(0, text);
        x += NuQFntGetLengthScale() * 2;
        y = y - NuQFntGetHeightScale();
        NuQFntMove2d(0, x, y, 0.0f);
        NuQFntSetColour2d(0, colour);
        NuQFntPrint2dU(0, text);
        NuQFntPopCoordinateSystem();
        NuQFntPopPrintMode();
    }
}

struct Unk00591990Image {
    i32 offset; // 0x0
    u32 width;  // 0x4
    i32 height; // 0x8
};

// Mirrors each 8-bit image left to right, in place.
void Unk_009bdb80(u8 *base, Unk00591990Image *images, i32 count) {
    for (i32 i = 0; i < count; i++) {
        u32 width = images[i].width;
        for (i32 y = 0; y < images[i].height; y++) {
            u8 *row = base + images[i].offset + y * width;
            for (u32 x = 0; x < width / 2; x++) {
                u8 t = row[x];
                row[x] = row[width - 1 - x];
                row[width - 1 - x] = t;
            }
        }
    }
}
