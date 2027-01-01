// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

struct ShaderIterAdd2 {
    struct View {
        char pad0[4];
        void **begin;
        void **end;
    } *container;

    void **ptr; // 0x4
    ShaderIterAdd2 &Add(i32 n);
};

ShaderIterAdd2 &ShaderIterAdd2::Add(i32 n) {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    void **p = ptr + n;
    if (p > container->end || p < container->begin) {
        _invalid_parameter_noinfo();
    }
    ptr += n;
    return *this;
}
