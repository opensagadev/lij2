// from lij1 nu2api/nu3d/unk_006d2240.cpp

#include "../../nu2api/nucore/common.h"
#include <stdexcept>
#include <xutility>
#include <stdarg.h>
#include <vector>
void FUN_006cebf0(void);

struct Unk006f33b0Entry {
    u8 pad00[0x4];
};

struct Vec006fba10 {
    u8 pad00[0x4];
    Unk006f33b0Entry *first; // 0x4
    Unk006f33b0Entry *last;  // 0x8
    Unk006f33b0Entry *end;   // 0xc
    bool Buy(u32 n);
};

bool Vec006fba10::Buy(u32 n) {
    first = 0;
    last = 0;
    end = 0;
    if (n == 0) {
        return false;
    }
    if (n > 0x3fffffff) {
        FUN_006cebf0();
    }
    first = std::_Allocate(n, (Unk006f33b0Entry *)0);
    last = first;
    end = first + n;
    return true;
}
