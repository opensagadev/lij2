// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

void FUN_006a0da0(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}

void FUN_006a0d70(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}
