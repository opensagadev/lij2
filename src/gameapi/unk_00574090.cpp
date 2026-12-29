// from lij1 legogame/unk_004b7b30.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

f32 InverseLerpFactor(f32 a, f32 b, f32 c) {
    if (b != c) {
        return (a - b) / (c - b);
    }
    if (c > 0.0f) {
        return a / c;
    }
    return 1.0f;
}
