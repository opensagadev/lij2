// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

void FUN_0068a7a0(u32 *first, u32 *last, const u32 *value) {
    while (first != last) {
        *first = *value;
        ++first;
    }
}

int *FUN_0068a7c0(int *first, int *last, int *dest_end) {
    int count = last - first;
    int *dest = dest_end - count;
    if (count > 0) {
        memmove_s(dest, count * 4, first, count * 4);
    }
    return dest;
}

int *FUN_0068a770(int *first, int *last, int *dest_end) {
    int count = last - first;
    int *dest = dest_end - count;
    if (count > 0) {
        memmove_s(dest, count * 4, first, count * 4);
    }
    return dest;
}

void FUN_0068a750(u32 *first, u32 *last, const u32 *value) {
    while (first != last) {
        *first = *value;
        ++first;
    }
}
