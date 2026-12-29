// from lij1 gameapi/unk_00640d70.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct Unk640ff0Obj {
    u8 pad00[0xe2];
    signed char b62[9]; // 0xe2
    u8 padeb[0x1f];
    signed char f8a; // 0x10a
    i32 Check();
};

i32 Unk640ff0Obj::Check() {
    if (this == 0) {
        return 0;
    }
    for (i32 i = 0; i < 9; i++) {
        if (i != f8a && b62[i] != i) {
            return 0;
        }
    }
    return 1;
}
