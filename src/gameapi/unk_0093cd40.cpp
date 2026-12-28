// from lb1 gameapi/gizflock_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "sfx_unk.h"
#include <math.h>
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct Unk006667f0Hdr {
    i16 count;
    i16 stride;
    char pad4[4];
    char *data;
};

struct Unk006667f0Spline {
    Unk006667f0Hdr *hdr;
    f32 *lens;
};

// The caller passes a fourth argument that is never read.
void FUN_0093cd40(Unk006667f0Spline *s, f32 *out, i32 i, i32 unused) {
    f32 zero = 0.0f;
    i32 n = i + 1;
    Unk006667f0Hdr *h = s->hdr;
    if (n == h->count) {
        n = 0;
    }
    f32 *len = &s->lens[n];
    if (*len > zero) {
        f32 *p0 = (f32 *)(h->data + h->stride * i);
        f32 *p1 = (f32 *)(h->data + h->stride * n);
        out[0] = p1[0] - p0[0];
        out[1] = p1[1] - p0[1];
        out[2] = p1[2] - p0[2];
        f32 inv = 1.0f / *len;
        out[0] *= inv;
        out[1] *= inv;
        out[2] *= inv;
    } else {
        out[2] = zero;
        out[1] = zero;
        out[0] = zero;
    }
}
