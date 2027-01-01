// from lij1 nu2api/nu3d/unk_006d2240.cpp

#include "../../nu2api/nucore/common.h"
#include <stdexcept>
#include <xutility>
#include <stdarg.h>
#include <vector>

struct VecDtor006d3090 {
    u32 pad0;
    void *first;
    void *last;
    void *end;
    ~VecDtor006d3090();
};

VecDtor006d3090::~VecDtor006d3090() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}
