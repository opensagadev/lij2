// from lij1 legogame/unk_004f69d0.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
typedef struct GIZMO_s GIZMO;
struct nuvec_s;
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct Unk004f6b10View {
    u8 pad00[0x3c];
    nuvec_s pos2; // 0x3c
    u8 pad48[0x70];
    nuvec_s pos; // 0xb8
};

void FUN_009225a0(Unk004f6b10View *view, const nuvec_s *pos) {
    if (view != NULL && pos != NULL) {
        view->pos2 = *pos;
        view->pos = *pos;
    }
}

struct Unk004f8470Target {
    u8 pad00[0xfc];
    f32 x; // 0xfc
    f32 y; // 0x100
    f32 z; // 0x104
};

struct Unk004f8470 {
    u8 pad00[0x830];
    Unk004f8470Target *target; // 0x830
    u8 pad834[0x1510];
    f32 vx; // 0x1d44
    f32 vy; // 0x1d48
    f32 vz; // 0x1d4c
    u8 pad1d50[0x2a0];
    f32 px; // 0x1ff0
    f32 py; // 0x1ff4
    f32 pz; // 0x1ff8
};

i32 FUN_00922aa0(Unk004f8470 *p) {
    Unk004f8470Target *t = p->target;
    p->vx = (t->x - p->px) * 5.0;
    p->vy = (t->y - p->py) * 5.0;
    p->vz = (t->z - p->pz) * 5.0;
    return 1;
}
