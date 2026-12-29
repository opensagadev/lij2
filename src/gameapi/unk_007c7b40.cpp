// from lij1 legogame/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

f32 NuVecMag(NUVEC *v);

struct nuvec_s;
f32 NuVecXZDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAddScale(nuvec_s *v, nuvec_s *v0, nuvec_s *v1, f32 k);
extern "C" i32 FUN_007c4700(f32 dx, f32 dy);

static f32 FUN_007c4840(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

extern f32 FRAMETIME;

void FUN_007c7b40(struct nuvec_s *out_, struct nuvec_s *p_, struct nuvec_s *q_, struct nuvec_s *r_, f32 spd, f32 grav) {
    f32 *out = (f32 *)out_;
    f32 *p = (f32 *)p_;
    f32 *q = (f32 *)q_;
    f32 *r = (f32 *)r_;
    nuvec_s cur;
    f32 horizontal[3];
    f32 d[3];
    f32 time;
    f32 vertical_delta;
    f32 vertical_speed;
    u16 angle;
    f32 xz;
    i32 i;
    cur = *(nuvec_s *)q;
    for (i = 3; i != 0; i--) {
        horizontal[0] = p[0];
        horizontal[1] = 0.0f;
        horizontal[2] = p[2];
        NuVecSub((nuvec_s *)d, &cur, (nuvec_s *)horizontal);
        time = NuVecMag((nuvec_s *)d) / spd;
        NuVecAddScale(&cur, (nuvec_s *)q, (nuvec_s *)r, time);
    }
    xz = NuVecXZDist(&cur, (nuvec_s *)p, 0);
    time = xz / spd;
    vertical_delta = cur.y - p[1];
    vertical_speed = vertical_delta / (FRAMETIME + time) - grav * 0.5 * time;
    angle = FUN_007c4700(cur.x - p[0], cur.z - p[2]);
    out[0] = spd * FUN_007c4840(angle);
    out[1] = vertical_speed;
    out[2] = spd * FUN_007c4840(angle + 0x4000);
}
