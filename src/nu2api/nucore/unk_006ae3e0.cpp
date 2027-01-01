#include "../../nu2api/nucore/common.h"

// from lij1 nu2api/nucore/unk_006b54e0.cpp
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" unsigned int getmasktbl[5];

static int ImplodeGetI(void *buf, int size) {
    unsigned char *char_ptr;
    unsigned int buf_reversed;

    char_ptr = (unsigned char *)buf;
    buf_reversed = *char_ptr | *(char_ptr + 1) << 0x8 | *(char_ptr + 2) << 0x10 | *(char_ptr + 3) << 0x18;

    return buf_reversed & getmasktbl[size];
}

extern int gExplodeInitialised;
int ExplodeBufferSize(char *buf);
int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size);

extern "C" int ExplodeBuffer(char *in_buf, char *out_buf) {
    if (gExplodeInitialised == 0) {
        return 0;
    }

    int orig_size = ExplodeBufferSize(in_buf);
    if (orig_size != 0) {
        int compressed_size = ImplodeGetI(in_buf + 8, sizeof(int));
        return ExplodeBufferNoHeader(in_buf + 12, out_buf, compressed_size, orig_size);
    }
    return 0;
}
