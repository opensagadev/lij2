// from lij1 nu2api/nu3d/nurndrstat_android_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>

struct DEBRIS_PARTICLE_CHUNK {
    u8 command; // 0x0
    u8 pad01[0x3];
    DEBRIS_PARTICLE_CHUNK *next; // 0x4
};

void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count) {
    DEBRIS_PARTICLE_CHUNK *chunk = chunks[count - 1];
    i32 i;
    chunk->command = 0x52;
    chunk->next = NULL;
    for (i = count - 2; i >= 0; --i) {
        chunk = chunks[i];
        chunk->command = 0x4e;
        chunk->next = chunks[i + 1];
    }
}
