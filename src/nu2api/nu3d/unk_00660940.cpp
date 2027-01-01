// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>
extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct PairIterAdd {
    struct Elem8 {
        u32 a, b;
    };

    struct View {
        char pad0[4];
        Elem8 *begin;
        Elem8 *end;
    } *container;

    Elem8 *ptr;
    PairIterAdd &Add(i32 n);
};

PairIterAdd &PairIterAdd::Add(i32 n) {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    Elem8 *p = ptr + n;
    if (p > container->end || p < container->begin) {
        _invalid_parameter_noinfo();
    }
    ptr += n;
    return *this;
}
