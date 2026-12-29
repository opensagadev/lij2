// from lij1 nu2api/nu3d/unk_0058acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
extern i32 g_unk00f7cddc;
extern f32 g_unk00f51c7c;
extern f32 *lij1_var_00a8f118;
extern f32 *g_unk00fc8374;
extern i32 lij1_var_00a8f120;
extern f32 g_unk01049800;
void lij1_fn_006e8a90(i32 a);

void FUN_00626a50(f32 dt) {
    if (g_unk00f7cddc == 0) {
        return;
    }
    lij1_fn_006e8a90(lij1_var_00a8f120);
    if (dt <= 0.0f) {
        switch ((i32)g_unk01049800) {
            case 25:
            case 50:
                g_unk00f51c7c = (f32)(g_unk00f51c7c + (f64)0.04f);
                break;
            case 29:
            case 30:
            case 60:
                g_unk00f51c7c = (1.0f / 30.0f);
                break;
        }
    } else {
        g_unk00f51c7c += dt;
    }
    f32 *p = g_unk00fc8374;
    if (*p < g_unk00f51c7c) {
        f32 v = *p;
        i32 cnt = g_unk00f7cddc;
        f32 *base = lij1_var_00a8f118;
        i32 n = 0;
        while (*p == v) {
            p += 2;
            n++;
            if (p >= base + cnt * 2) {
                break;
            }
        }
        if (p < base + cnt * 2 && *p <= g_unk00f51c7c) {
            // Both arms are p: the dead count of skipped entries stays only this way.
            g_unk00fc8374 = n > 0 ? p : p;
        }
    }
}
