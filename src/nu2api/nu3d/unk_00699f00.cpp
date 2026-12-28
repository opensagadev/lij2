// from lb1 nu2api/nu3d/unk_00699f00.cpp

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "shader_builder_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
extern "C" int sprintf(char *, const char *, ...);

static void FUN_006292a0(char *buf, f32 v) {
    sprintf(buf, "%f", v);
}

static void FormatFloat4(char *buf, f32 x, f32 y, f32 z, f32 w) {
    sprintf(buf, "float4(%f, %f, %f, %f)", x, y, z, w);
}

static void FormatColour4(u32 colour, char *buf) {
    sprintf(buf, "float4(%f, %f, %f, %f)", (f32)(colour & 0xff) / 255.0f, (f32)((colour >> 8) & 0xff) / 255.0f,
            (f32)((colour >> 16) & 0xff) / 255.0f, (f32)((colour >> 24) & 0xff) / 255.0f);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_compiler.cpp
bool ShaderNextDirectory(const char *list, i32 *position, char *entry) {
    if (*position >= (i32)strlen(list)) {
        return false;
    }
    list += *position;
    while (*list != 0 && *list != ';') {
        *entry++ = *list++;
        ++*position;
    }
    *entry = 0;
    if (*list == ';') {
        ++*position;
    }
    return true;
}
