// from lij1 gameapi/playeritems_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

f32 NuVecXZDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
struct nuvec_s;

i32 FUN_009623a0(nuvec_s *a, nuvec_s *b, nuvec_s *out) {
    if (a == NULL || b == NULL || out == NULL) {
        return 0;
    }
    nuvec_s d;
    f32 dist = NuVecXZDist(b, a, &d);
    if (dist > 0.01f) {
        d.y = b->y - a->y;
        out->x = d.x * 1.5 / dist;
        out->z = d.z * 1.5 / dist;
        f32 t = dist / 1.5;
        out->y = (d.y * 2.0 + 5.0 * t * t) / (t * 2.0);
        return 1;
    }
    return 0;
}
