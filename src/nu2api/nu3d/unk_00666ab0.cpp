// from lij1 nu2api/nu3d/unk_00671490.cpp

#include "../../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <string.h>

struct ShaderCompilerBufferAllocator {
    void AppendBytes(char const *, int);
};

struct Unk_00671490 {
    void AppendBytes(const char *p0, i32 p1) {
        ((ShaderCompilerBufferAllocator *)this)->AppendBytes((char const *)p0, (int)p1);
    }

    Unk_00671490 &FUN_00666ab0(i32 v);
};

Unk_00671490 &Unk_00671490::FUN_00666ab0(i32 v) {
    char buf[64];
    sprintf(buf, "%d", v);
    AppendBytes(buf, strlen(buf));
    return *this;
}
