// from lij1 nu2api/nu3d/unk_00671490.cpp

#include "../../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <string.h>

void FormatFloat4(char *buf, f32 x, f32 y, f32 z, f32 w) {
    sprintf(buf, "float4(%f, %f, %f, %f)", x, y, z, w);
}

void FormatColour4(u32 colour, char *buf) {
    sprintf(buf, "float4(%f, %f, %f, %f)", (f32)(colour & 0xff) / 255.0f, (f32)((colour >> 8) & 0xff) / 255.0f,
            (f32)((colour >> 16) & 0xff) / 255.0f, (f32)((colour >> 24) & 0xff) / 255.0f);
}
