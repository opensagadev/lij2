// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

struct ShaderIterNe {
    void *container; // 0x0
    void **ptr;      // 0x4
    bool NotEqual(const ShaderIterNe &other) const;
};

bool ShaderIterNe::NotEqual(const ShaderIterNe &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr != other.ptr;
}
