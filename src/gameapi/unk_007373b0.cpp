// from lij1 legogame/unk_00530950.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

i32 FUN_007373b0(void *f, __int64 offset, i32 whence) {
    if (f == 0) {
        return -1;
    }
    return fseek((FILE *)f, (i32)offset, whence);
}
