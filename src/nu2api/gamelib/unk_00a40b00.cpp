// from lij1 nu2api/gamelib/crc_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct numtx_s;
#define CRC32_POLY 0x04c11db7
extern "C" i32 g_crc_initialised;
extern "C" u32 *g_crc_table;

extern "C" void CRC_Init(VARIPTR *buffer_start, VARIPTR buffer_end) {
    u32 i;
    u32 crc;
    u32 top;
    i32 j;

    if (g_crc_initialised != 0) {
        return;
    }
    g_crc_table = (u32 *)((buffer_start->addr + 3) & ~3);
    buffer_start->addr = ((buffer_start->addr + 3) & ~3) + 0x400;
    for (i = 0; i < 0x100; i++) {
        crc = i << 24;
        for (j = 0; j < 8; j++) {
            top = crc >> 31;
            crc <<= 1;
            if (top != 0) {
                crc ^= CRC32_POLY;
            }
        }
        g_crc_table[i] = crc;
    }
    g_crc_initialised = 1;
}
