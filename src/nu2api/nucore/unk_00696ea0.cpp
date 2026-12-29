// from lb1 nu2api/nucore/implode_unk.cpp

#include <xmmintrin.h>
#include "common.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int bytes_to_copy;
extern unsigned char *implode_inbuffer;
extern unsigned char *implode_outbuffer;
extern int n;
extern unsigned int implode_compsize;
extern unsigned int implode_origsize;
extern "C" int gExplodeInitialised;
unsigned int ImplodeDecodeOffset(void);

void ImplodeHufDecodeStart(void);

static void decode_start(void) {
    ImplodeHufDecodeStart();
    bytes_to_copy = 0;
}

unsigned int ImplodeDecodeC(void);

static void decode(unsigned int size, unsigned char *buf) {
    static unsigned int i;
    unsigned int n;
    unsigned int c;

    n = 0;
    while (--bytes_to_copy >= 0) {
        buf[n] = buf[i];
        i = (i + 1) & 0x1fff;
        if (++n == size) {
            return;
        }
    }
    for (;;) {
        c = ImplodeDecodeC();
        if (c <= 0xff) {
            buf[n] = c;
            if (++n == size) {
                return;
            }
        } else {
            bytes_to_copy = c - 0xfd;
            i = (n - ImplodeDecodeOffset() - 1) & 0x1fff;
            while (--bytes_to_copy >= 0) {
                buf[n] = buf[i];
                i = (i + 1) & 0x1fff;
                if (++n == size) {
                    return;
                }
            }
        }
    }
}

extern "C" unsigned char buffer[0x2000];
extern unsigned int implode_origsize;

int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size) {
    int total_read;
    unsigned int read_size;

    if (gExplodeInitialised == 0) {
        return 0;
    }
    implode_inbuffer = (unsigned char *)in_buf;
    implode_outbuffer = (unsigned char *)out_buf;
    implode_origsize = orig_size;
    implode_compsize = compressed_size;
    decode_start();
    total_read = 0;
    while (implode_origsize != 0) {
        read_size = implode_origsize > 0x2000 ? 0x2000 : implode_origsize;
        decode(read_size, buffer);
        memcpy(implode_outbuffer, buffer, read_size);
        implode_outbuffer += read_size;
        implode_origsize -= read_size;
        total_read += read_size;
    }
    return total_read;
}
