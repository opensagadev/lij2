// from lij1 legogame/unk_004e1d70.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
extern i32 g_unk00eb5230;
extern i32 g_unk0103f1c4;
extern f32 lij1_var_009189d4;
extern f32 lij1_var_009189d8;
extern f32 g_unk00d14114;
extern f32 g_unk00d14118;
extern "C" f32 PANEL3DMULX;
extern "C" f32 PANEL3DMULY;

void InitPanel(i32 flag) {
    f32 w;
    f32 h;
    if (flag) {
        i32 mode = g_unk00eb5230;
        if (mode == 3) {
            mode = g_unk0103f1c4;
        }
        if (mode == 2) {
            w = 700.0f;
            h = 407.0f;
        } else {
            w = g_unk00d14114;
            h = g_unk00d14118;
        }
    } else {
        w = 640.0f;
        h = 448.0f;
    }
    PANEL3DMULX = (f32)(640.0 / (640.0 / w * lij1_var_009189d4));
    PANEL3DMULY = (f32)(224.0 / (224.0 / h * lij1_var_009189d8));
}
