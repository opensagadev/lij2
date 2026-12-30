// from lb1 gameapi/unk_005e5e90.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
typedef struct nuvec_s NUVEC;

int qrand(void);

struct HeadObj {
    u8 pad00[0x1e10];
    nuvec_s *target; // 0x1e10
    nuvec_s pos;     // 0x1e14
    f32 f151c;       // 0x1e20
    f32 f1520;       // 0x1e24
    u8 pad1e28[0x7d];
    i8 prio; // 0x1ea5
    u8 pad1ea6[0x2];
};

void SetHeadTarget(HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5, f32 a6) {
    if (target != 0) {
        if (o->target == 0 || (target != o->target && prio >= o->prio)) {
            i32 q = qrand();
            o->target = target;
            o->prio = prio;
            f32 r = (f32)((f64)q * (f64)(1.0f / 65535.0f));
            f32 v = (1.0f - r) * a5 + r * a6;
            o->f151c = v + a4;
            o->f1520 = v;
        }
        o->pos = *o->target;
    } else {
        o->f151c = 0.0f;
        o->target = 0;
        o->f1520 = 0.0f;
        o->prio = 0;
    }
}
