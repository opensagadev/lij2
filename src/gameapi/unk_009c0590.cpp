// from lij1 legoapi/utilities.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdlib.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" f32 FUN_009c0590(f32 current, f32 target, f32 step) {
    if (current > target) {
        current -= step;
        if (current < target) {
            current = target;
        }
    } else if (current < target) {
        current += step;
        if (current > target) {
            current = target;
        }
    }
    return current;
}
