// from lij1 nu2api/gamelib/unk_00655960.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
#include <stddef.h>

typedef struct SOCK_s {
    u8 pad00[0xb4];
    u32 overlap_exclusion_mask[1]; // 0xb4
    u8 padb8[0xa4];
} SOCK;

void FUN_00954680(SOCK *sock, i32 index) {
    sock->overlap_exclusion_mask[index / 32] |= 1 << (index & 31);
}

i32 FUN_009546b0(SOCK *sock, i32 index) {
    if (sock->overlap_exclusion_mask[index / 32] & (1 << (index & 31))) {
        return 1;
    }
    return 0;
}
