// from lb1 gameapi/unk_00605640.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include <stddef.h>
i32 g_unk00962ec8 = 1;

i32 g_unk00962ecc = 1;

i32 g_unk0105b430 = 0;

i32 g_unk0105b434 = 0;

i32 (*g_unk0105b448)(i32, i32) = 0;

extern i32 g_unk00960534; // the whip special move
extern i32 g_unk00ec66dc;
void Hint_SetComplete(i32 id);

void __fastcall FUN_007fdc40(i32 a, i32 b) {
    if (g_unk0105b448 == NULL || g_unk0105b448(b, a) != 0) {
        Hint_SetComplete(g_unk00ec66dc);
    }
}

struct CamPosView {
    u8 pad00[0x14 - 0x0];
    f32 f5c, f60, f64;
    u8 pad20[0x7c4 - 0x20];
    f32 f94c[3];
    f32 f958, f95c, f960, f964[3];
    u8 pad7e8[0x804 - 0x7e8];
    f32 f98c;
    u8 pad808[0x810 - 0x808];
    f32 f998;
    u8 pad814[0x851 - 0x814];
    u8 f9d9;
    u8 pad852[0x85a - 0x852];
    u8 f9e1;
    u8 pad85b[0x85c - 0x85b];
    u8 f9e4;
    u8 pad860[0x9e8 - 0x860];
};

void FUN_007fdec0(CamPosView *p, nuvec_s *out_) {
    f32 *out = (f32 *)out_;
    if (p->f9d9 == 6 && !(p->f9e4 & 8)) {
        out[0] = p->f958;
        out[2] = p->f960;
        out[1] = p->f60;
        return;
    }
    if (p->f9e1 == 8) {
        f32 t;
        f32 *from;
        f32 *to;
        if (p->f9d9 == 0) {
            t = p->f98c / p->f998;
            from = p->f94c;
            to = &p->f958;
        } else if (p->f9e4 & 8) {
            t = p->f98c / p->f998;
            from = &p->f958;
            to = p->f964;
        } else {
            t = 1.0f;
            to = &p->f958;
            from = to;
        }
        out[0] = (to[0] - from[0]) * t + from[0];
        out[1] = (to[1] - from[1]) * t + from[1];
        out[2] = (to[2] - from[2]) * t + from[2];
        return;
    }
    ((u32 *)out)[0] = ((u32 *)&p->f5c)[0];
    ((u32 *)out)[1] = ((u32 *)&p->f5c)[1];
    ((u32 *)out)[2] = ((u32 *)&p->f5c)[2];
}

struct WhipObjView {
    u8 pad00[0x820 - 0x0];
    i32 f9a8;
    u8 pad824[0x830 - 0x824];
    i32 f9bc;
    u8 pad834[0x854 - 0x834];
    i16 f9db;
    u8 pad856[0x85a - 0x856];
    u8 f9e1;
    u8 pad85b[0x9e4 - 0x85b];
};

i32 WhipObjCheck(WhipObjView *o) {
    if (g_unk00960534 != -1 && o->f9db == g_unk00960534 && o->f9e1 == 2 && o->f9a8 == 0 && o->f9bc == 0) {
        return 1;
    }
    return 0;
}

struct Unk00606ea0Inner {
    u8 pad00[0x2c - 0x0];
    i32 v[3];
};

struct Unk00606ea0Obj {
    u8 pad00[0x830 - 0x0];
    Unk00606ea0Inner *inner9bc;
    u8 pad834[0x854 - 0x834];
    i16 b9db;
    u8 pad856[0x85a - 0x856];
    u8 b9e1;
    u8 pad85b[0x85c - 0x85b];
    u8 b9e4;
    u8 pad85d[0x9e8 - 0x85d];
};

Unk00606ea0Inner *Unk_007fe000(Unk00606ea0Obj *obj, i32 *out) {
    Unk00606ea0Inner *in;
    if (g_unk00960534 != -1 && obj->b9db == g_unk00960534 && (obj->b9e1 == 6 || obj->b9e1 == 7) && (in = obj->inner9bc) != NULL &&
        (obj->b9e4 & 8) == 0) {
        if (out != NULL && obj->b9e1 == 7) {
            out[0] = in->v[0];
            out[1] = in->v[1];
            out[2] = in->v[2];
        }
        return obj->inner9bc;
    }
    return NULL;
}

i32 FUN_007fe070(void) {
    return g_unk0105b430 != 0 && (g_unk0105b448 == NULL || g_unk0105b448(g_unk0105b430, g_unk0105b434) != 0);
}

struct Unk00607140Obj {
    u8 pad00[0x851 - 0x0];
    u8 b9d9;
    u8 pad852[0x85a - 0x852];
    i8 b9e1;
    u8 pad85b[0x85c - 0x85b];
    u8 b9e4;
    u8 pad85d[0x9e5 - 0x85d];
};

i32 Unk_007fe0a0(Unk00607140Obj *obj, i32 flag) {
    if (flag) {
        if (g_unk00962ec8 == 0) {
            return 0;
        }
    } else if (g_unk00962ecc == 0) {
        return 0;
    }
    i8 k = obj->b9e1;
    if (k == 1 || k == 2 || k == 3 || k == 10) {
        return 1;
    }
    if (k == 4 || k == 5 || k == 6) {
        u8 b = obj->b9d9;
        if (b == 0) {
            return 1;
        }
        if (b != k || (obj->b9e4 & 0x40)) {
            return 0;
        }
        return 1;
    }
    return 0;
}
