// from lij1 gameapi/edtools/unk_0076ee00.cpp

#include "../../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuvec_s;

static inline void EdRow(f32 *r, f32 a, f32 b, f32 c, f32 d) {
    r[0] = a;
    r[1] = b;
    r[2] = c;
    r[3] = d;
}

void EdTranslationMatrix(f32 *m, nuvec_s *position) {
    EdRow(m, 1.0f, 0.0f, 0.0f, 0.0f);
    EdRow(m + 4, 0.0f, 1.0f, 0.0f, 0.0f);
    EdRow(m + 8, 0.0f, 0.0f, 1.0f, 0.0f);
    f32 y = position->y;
    f32 z = position->z;
    m[12] = position->x;
    m[13] = y;
    m[14] = z;
    m[15] = 1.0f;
}
