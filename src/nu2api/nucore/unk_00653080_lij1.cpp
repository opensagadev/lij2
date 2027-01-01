// from lij1 nu2api/nucore/unk_006b4ab0.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern unsigned char *implode_inbuffer;

static unsigned char ImplodeGetByteFromMem(void) {
    return *implode_inbuffer++;
}

extern unsigned int implode_bitbuf;
extern "C" unsigned int subbitbuf;
extern "C" unsigned int bitcount;
extern unsigned int implode_compsize;

inline void ImplodeFillBuf(int count) {
    implode_bitbuf <<= count;

    while (count > bitcount) {
        implode_bitbuf |= subbitbuf << (count -= bitcount);

        if (implode_compsize != 0) {
            implode_compsize--;

            subbitbuf = ImplodeGetByteFromMem() & 0xff;
        } else {
            subbitbuf = 0;
        }

        bitcount = 8;
    }

    implode_bitbuf |= subbitbuf >> (bitcount -= count);
}

static void ImplodeInitGetBits(void) {
    implode_bitbuf = 0;
    subbitbuf = 0;
    bitcount = 0;

    ImplodeFillBuf(0x20);
}

extern "C" unsigned int blocksize;

static void ImplodeHufDecodeStart(void) {
    ImplodeInitGetBits();

    blocksize = 0;
}

extern int bytes_to_copy;

void decode_start(void) {
    ImplodeHufDecodeStart();
    bytes_to_copy = 0;
}
