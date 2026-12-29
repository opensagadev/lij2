// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>

struct POST_SHADER_PROGRAM {
    char pad[0xb0];
};

struct POST_SHADER_PROGRAM_POOL {
    POST_SHADER_PROGRAM programs[16]; // 0x0
    u8 occupied[4];                   // 0xb00
    i32 cursor;                       // 0xb08
    POST_SHADER_PROGRAM *Allocate(void);
};

POST_SHADER_PROGRAM *POST_SHADER_PROGRAM_POOL::Allocate(void) {
    i32 index = cursor;
    for (; index < 16; ++index) {
        if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
            goto found;
        }
    }
    for (index = 0; index < cursor; ++index) {
        if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
            goto found;
        }
    }
    return NULL;
found:
    occupied[index >> 3] |= (u8)(1 << (index & 7));
    cursor = (index + 1) % 16;
    return &programs[index];
}
