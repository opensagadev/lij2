// from lij1 nu2api/nu3d/unk_006d2240.cpp

#include "../../nu2api/nucore/common.h"
#include <stdexcept>
#include <xutility>
#include <stdarg.h>
#include <vector>
void FUN_006cec60(void);

struct POST_VERTEX_SHADER_CACHE_ENTRY {
    u8 pad00[0x4];
};

struct Vec006fb9c0 {
    u8 pad00[0x4];
    POST_VERTEX_SHADER_CACHE_ENTRY *first; // 0x4
    POST_VERTEX_SHADER_CACHE_ENTRY *last;  // 0x8
    POST_VERTEX_SHADER_CACHE_ENTRY *end;   // 0xc
    bool Buy(u32 n);
};

bool Vec006fb9c0::Buy(u32 n) {
    first = 0;
    last = 0;
    end = 0;
    if (n == 0) {
        return false;
    }
    if (n > 0x3fffffff) {
        FUN_006cec60();
    }
    first = std::_Allocate(n, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
    last = first;
    end = first + n;
    return true;
}
