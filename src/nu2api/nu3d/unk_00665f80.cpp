// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

int *FUN_00665fb0(int *first, int *last, int *dest_end) {
    int count = last - first;
    int *dest = dest_end - count;
    if (count > 0) {
        memmove_s(dest, count * 4, first, count * 4);
    }
    return dest;
}

int *FUN_00665f80(int *first, int *last, int *dest_end) {
    int count = last - first;
    int *dest = dest_end - count;
    if (count > 0) {
        memmove_s(dest, count * 4, first, count * 4);
    }
    return dest;
}
