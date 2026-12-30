// from lb1 batman/unk_004395a0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s {
    u8 pad00[0x1534];
    f32 f1534; // 0x1534
    u8 pad1538[0x110];
};

struct nuvec_s;
struct GameObject_s;

typedef struct GAMECAMERA_s {
    u8 pad00[0x240];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;

struct Fun4396c0Inner {
    u8 pad00[0x24];

    struct {
        char pad[0x13c];
        u32 f13c;
    } *c;
};

struct Fun4396c0Obj {
    u8 pad00[0x10];
    f32 f0ac; // 0x10
    u8 pad14[0x38];
    u32 f1fc; // 0x4c
    u8 pad50[0x1e];
    u8 f257; // 0x6e
    u8 pad6f[0x1c89];
    u32 f1410; // 0x1cf8
    u8 pad1cfc[0x13c];
    f32 f1534; // 0x1e38
    u8 pad1e3c[0x8];
    f32 f1538; // 0x1e44
    u8 pad1e48[0x10];
    f32 f154c; // 0x1e58
    u8 pad1e5c[0x168];
    Fun4396c0Inner *a; // 0x1fc4
    u8 pad1fc8[0x28];
    nuvec_s pos; // 0x1ff0
};

extern GameObject_s *Player[8];
i32 DebrisPreCheckCollisions(void *position, f32 radius);
i32 DebrisCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 DebrisTorusCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
extern "C" i32 CannotKill(struct Obj005dfb50 *obj);
extern "C" i32 Player_HasInvincibility(void *object);

i32 ObjHitObj(GameObject_s *a, GameObject_s *target, i32 damage, i32 b, i32 c, i32 context);

void FUN_00484380(void) {
    DebrisPreCheckCollisions((char *)GameCam + 0x11c, 50.0f);
    f32 z = 0.0f;
    for (Fun4396c0Obj **pp = (Fun4396c0Obj **)Player; (i32)pp < (i32)(((Fun4396c0Obj **)Player) + 8); pp++) {
        Fun4396c0Obj *p = *pp;
        if (p && (p->f1fc & 0x2000) && p->f257 == 0 && p->f154c <= z && !(p->f1534 > z) && !(p->f1410 & 0x10000000) &&
            CannotKill((struct Obj005dfb50 *)p) == 0 && Player_HasInvincibility(p) == 0 && !(p->a->c->f13c & 0x4008000)) {
            if (DebrisCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
                ObjHitObj(0, (GameObject_s *)p, 1, 0, 0, 1);
            }
            if (DebrisTorusCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
                ObjHitObj(0, (GameObject_s *)p, 1, 0, 0, 1);
            }
        }
    }
}
