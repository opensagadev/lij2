// from lb1 gameapi/edtools/unk_007994c0.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "baseeditor_unk.h"
#include "edref_unk.h"
#include <string.h>
#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../gameapi_types.h"
#include "edtools_types.h"
#include <stddef.h>

static inline void EdRow(f32 *r, f32 a, f32 b, f32 c, f32 d) {
    r[0] = a;
    r[1] = b;
    r[2] = c;
    r[3] = d;
}

struct Unk_0079cba0_Mtx {
    f32 m[16]; // 0x0
    void SetTranslation(nuvec_s *position);
};

void Unk_0079cba0_Mtx::SetTranslation(nuvec_s *position) {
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
