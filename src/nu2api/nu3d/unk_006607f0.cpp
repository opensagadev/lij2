// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

struct ShaderIterDiff {
    void *container; // 0x0
    void **ptr;      // 0x4
    i32 Diff(const ShaderIterDiff &other) const;
};

i32 ShaderIterDiff::Diff(const ShaderIterDiff &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr - other.ptr;
}
