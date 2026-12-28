// from lb1 nu2api/nu3d/unk_00699f00.cpp

#include "../numath/nuinline_unk.h"
#include "shader_builder_unk.h"
#include <string.h>
extern "C" int sprintf(char *, const char *, ...);

void ShaderCompilerBufferAllocator::AppendInt(i32 v) {
    char buf[64];
    sprintf(buf, "%d", v);
    AppendBytes(buf, strlen(buf));
}
