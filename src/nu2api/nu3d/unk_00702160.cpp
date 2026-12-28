// from lb1 nu2api/nu3d/unk_00702160.cpp

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/nustring.h"
#include "../numath/numtx_api.h"
#include "../numath/nuvec.h"
#include "nulightstate_unk.h"

static i32 FUN_005daa20(i32 n, const i16 *p) {
    i32 hash = n;
    if (n <= 0 || p == 0) {
        return 0;
    }
    i32 rem = n & 3;
    n >>= 2;
    for (; n > 0; n--) {
        hash += p[0];
        hash ^= (p[1] ^ (hash << 5)) << 11;
        p += 2;
        hash += hash >> 11;
    }
    switch (rem) {
        case 3:
            hash += p[0];
            hash ^= hash << 16;
            hash ^= ((i8) * (const char *)(p + 1)) << 18;
            hash += hash >> 11;
            break;
        case 2:
            hash += p[0];
            hash ^= hash << 11;
            hash += hash >> 17;
            break;
        case 1:
            hash += *(const i8 *)p;
            hash ^= hash << 10;
            hash += hash >> 1;
            break;
    }
    hash ^= hash << 3;
    hash += hash >> 5;
    hash ^= hash << 4;
    hash += hash >> 17;
    hash ^= hash << 25;
    hash += hash >> 6;
    return hash;
}
