// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

struct ShaderIterPostInc {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr; // 0x4
    ShaderIterPostInc PostInc(int);
};

ShaderIterPostInc ShaderIterPostInc::PostInc(int) {
    ShaderIterPostInc tmp = *this;
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    ++ptr;
    return tmp;
}
