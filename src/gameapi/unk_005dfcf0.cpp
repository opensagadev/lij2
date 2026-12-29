// from lb1 gameapi/unk_005dfcf0.cpp

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "gamecamera_unk.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
extern i32 g_unk00961664;
i32 RotDiff(u16 current, u16 target);

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);

#undef OB

struct Unk5e1f10Node {
    u32 f0;
    f32 f4, f8, fc;
    u32 f10;
    u32 f14;
    f32 f18;
    u32 f1c;
    f32 f20;
    u8 pad24[0x5c - 0x24];
};

struct Unk5e1f10Tbl {
    u8 pad0[0x7c];
    Unk5e1f10Node *nodes;
};

struct Unk5e1f10Mid {
    u8 pad0[8];
    Unk5e1f10Tbl *tbl;
};

struct Unk5e1f10Ai {
    u8 pad00[0x224 - 0x0];
    Unk5e1f10Mid *mid;
};

struct Unk5e1f10World {
    u8 pad00[0x440 - 0x0];
    Unk5e1f10Ai *ai;
    u8 pad444[0x1fcc - 0x444];
    struct Unk5e2220Table *tbl4784;
    u8 pad1fd0[0x4788 - 0x1fd0];
};

struct Unk5e1f10Link {
    u8 pad0[0x10];
    u8 a10;
    u8 a11;
    u16 angle12;
};

struct Unk5e2220Entry {
    i32 id;
    i32 f4;
    i32 f8;
    u8 b0c;
    u8 b0e;
    u8 b0d;
    u8 pad0f[0x10 - 0xf];
};

struct Unk5e2220Table;
struct Unk5e22c0;
typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8);

struct Ai445Entry *FUN_0092c9a0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, i16 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));

struct AIPATHCNXHELPER_s *AIPathCnxHelperSys_AddHelper(Unk5e2220Table *t, i32 id, u8 b, i32 c, u16 d);

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);

void AddLedgeHelper(WORLDINFO_s *world_, Unk5e1f10Link *link, i32 id, i32 a, i32 b, i32 mode) {
    Unk5e1f10World *world = (Unk5e1f10World *)world_;
    f32 pos[3];
    f32 dir[3];
    f32 c[3];
    i32 angle;
    Unk5e1f10Node *nodes;
    Unk5e1f10Node *n1;
    Unk5e1f10Node *n0;
    Unk5e2220Entry *e;
    if (link != 0) {
        nodes = world->ai->mid->tbl->nodes;
        n0 = &nodes[link->a10];
        n1 = &nodes[link->a11];
        pos[0] = (n1->f4 + n0->f4) * 0.5;
        pos[1] = (n1->f8 + n0->f8) * 0.5;
        pos[2] = (n1->fc + n0->fc) * 0.5;
        dir[0] = -1e9f;
        dir[1] = (n1->f18 + n0->f18) * 0.5;
        dir[2] = -1e9f;
        c[0] = 1e9f;
        c[1] = (n1->f20 + n0->f20) * 0.5;
        c[2] = 1e9f;
        if (mode < 0 || mode > 1) {
            mode = 0;
            i32 hit;
            if (a != 0) {
                hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, a);
            } else if (b != 0) {
                hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, b);
            } else {
                hit = Ledge_AttachPoint(0, world, pos, dir, c, &angle, 0, 0, 0);
            }
            if (hit != 0 && RotDiff(link->angle12, (u16)angle) < 0) {
                mode = 1;
            }
        }
        e = (Unk5e2220Entry *)FUN_0092c9a0(world->tbl4784, 0, (i32)link, id, g_unk00961664, 0);
        if (e != 0 || (e = (Unk5e2220Entry *)AIPathCnxHelperSys_AddHelper(world->tbl4784, (i32)link, id, a, g_unk00961664)) != 0) {
            e->b0e = (u8)mode;
            e->f4 = a;
            e->f8 = b;
        }
    }
}
