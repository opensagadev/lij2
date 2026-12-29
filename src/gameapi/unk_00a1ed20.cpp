// from lij1 gameapi/unk_005871d0.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <new>
#include <string.h>

struct MemFreeNode {
    MemFreeNode *next; // 0x0
    i32 size;          // 0x4
};

struct MemoryManager {
    u8 pad00[0x8];
    MemFreeNode *freeList; // 0x8
    i32 pools[0x90];       // 0xc
    i32 initialSize;       // 0x24c
    i32 remaining;         // 0x250
    void RenderTypes();
    void RenderMemory();
    void DrawText(f32 x, f32 y, char *text, f32 scale, u32 colour);
    u8 pad254[0x234];
};

void MemoryManager::RenderMemory() {
    char text[100];
    i32 initSize = initialSize + remaining;
    sprintf(text, "InitSize = %i = %iK", initSize, initSize / 1024);
    DrawText(25.0f, 120.0f, text, 1.0f, 0xff00ff00);
    sprintf(text, "Remaining = %i = %iK", remaining, remaining / 1024);
    DrawText(25.0f, 135.0f, text, 1.0f, 0xff00ff00);
    f32 y = 165.0f;
    i32 total = 0;
    for (i32 index = 0; index < 0x8b; index++) {
        if (pools[index] != 0) {
            i32 size = (index + 1) * 0x2;
            i32 bytes = pools[index] * size;
            sprintf(text, "Pool(%i) = %ib * %i = %i = %iK", index, size, pools[index], bytes, bytes / 1024);
            DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
            y = y + 15.0;
            total += bytes;
        }
    }
    f32 fInit = (f32)initSize;
    sprintf(text, "Total In Pools = %i = %iK = %i%%", total, total / 1024, (i32)(total / fInit * 100.0));
    DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
    y = y + 15.0;
    MemFreeNode *node = freeList;
    total = 0;
    i32 freeCount = 0;
    i32 largest = 0;
    i32 smallest = 0;
    if (node != 0) {
        largest = node->size;
        smallest = largest;
        do {
            i32 s = node->size;
            if (s > largest) {
                largest = s;
            }
            if (s < smallest) {
                smallest = s;
            }
            node = node->next;
            total += s;
            freeCount++;
        } while (node != 0);
    }
    y = y + 15.0;
    sprintf(text, "Total In Free Memory = %i = %iK = %i%% ( %i )", total, total / 1024, (i32)(total / fInit * 100.0), freeCount);
    DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
    sprintf(text, "Largest = %ib = %iK -- Smallest = %ib = %iK", largest, largest / 1024, smallest, smallest / 1024);
    y = y + 15.0;
    DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
    RenderTypes();
}
