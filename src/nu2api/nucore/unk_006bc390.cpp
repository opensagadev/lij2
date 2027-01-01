// from lij1 nu2api/nucore/unk_006a9af0.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>
extern "C" i32 NuPSFileRead(i32 fh, void *buf, i32 size);
int NuFileRead(int file, void *data, int size);
int NuMemFileRead(int file, void *data, int size);

int NuFileRead(int file, void *data, int size) {
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileRead(file, data, size);
    }
    file -= 1;
    return NuPSFileRead(file, data, size);
}
