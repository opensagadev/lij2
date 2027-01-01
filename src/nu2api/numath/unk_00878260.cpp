// from lij1 nu2api/numath/nuvec_unk.cpp

#include "../../nu2api/nucore/common.h"

f32 FUN_00878260(f32 a, f32 b, f32 c) {
    if (a >= 0.0f) {
        a = b;
    } else {
        a = c;
    }
    return a;
}
