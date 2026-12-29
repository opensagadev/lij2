// from lij1 nu2api/nucore/unk_006b5540.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct NuFileUnkafaff0 {
    u8 pad00[0x4];
    int end; // 0x4
    int i8;  // 0x8
    u8 pad0c[0x8];
};

extern struct numemfile_s memfiles[];
int NuDatFileRead(int file, void *buf, int size);

int NuMemFileRead(int file, void *buf, int size) {
    if (file >= 0x800) {
        return NuDatFileRead(file, buf, size);
    }
    file -= 0x400;
    size = ((NuFileUnkafaff0 *)&memfiles)[file].end - ((NuFileUnkafaff0 *)&memfiles)[file].i8 + 1 < size
               ? ((NuFileUnkafaff0 *)&memfiles)[file].end - ((NuFileUnkafaff0 *)&memfiles)[file].i8 + 1
               : size;
    if (size != 0) {
        memcpy(buf, (void *)((NuFileUnkafaff0 *)&memfiles)[file].i8, size);
        ((NuFileUnkafaff0 *)&memfiles)[file].i8 = ((NuFileUnkafaff0 *)&memfiles)[file].i8 + size;
    }
    return size;
}
