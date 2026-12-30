// from lb1 gameapi/unk_005fa140.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern struct CHARACTERDATA CDataList[];
extern i32 CHARCOUNT;

i32 FUN_008b5570(i32 minikitId) {
    i32 i;

    for (i = 0; i < CHARCOUNT; i++) {
        if (*(i8 *)(*(u8 **)((u8 *)CDataList + i * 0x48 + 0x2c) + 0x36b) == minikitId) {
            return i;
        }
    }

    return -1;
}
