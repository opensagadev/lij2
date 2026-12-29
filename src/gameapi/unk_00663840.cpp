// from lb1 gameapi/unk_00663840.cpp

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <string.h>

struct Unk663db0Entry { // size 0x38
    void *key;
    u8 pad04[8 - 0x4];
    void *object; // 0x08
    u8 pad0c[0x38 - 0xc];
};

Unk663db0Entry lbl_01061c28[4] = {0};

void FUN_009381a0(void) {
    memset(lbl_01061c28, 0, 0xe0);
}

struct nuhspecial_s;

Unk663db0Entry *FUN_00938210(void *key) {
    i32 i;
    if (key != 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_01061c28[i].key == key) {
                return &lbl_01061c28[i];
            }
        }
    }
    return 0;
}

struct Unk663df0Entry {
    char pad0[8];
    void *key;
    char pad[0x2c];
};

struct GameObject_s;

Unk663db0Entry *RideObject_FindByObj(GameObject_s *key) {
    i32 i;
    if (key != 0) {
        for (i = 0; i < 4; i++) {
            if (((Unk663df0Entry *)lbl_01061c28)[i].key == key) {
                return &lbl_01061c28[i];
            }
        }
    }
    return 0;
}

struct Unk663e30Id {
    short pad0;
    unsigned short val;
};

struct Unk663e30Node {
    Unk663e30Node *next;
    u8 pad04[0x18 - 0x4];
    Unk663e30Id *id;
    u8 pad1c[0x28 - 0x1c];
};

struct Unk663e30Mid {
    u8 pad00[0x1c - 0x0];
    Unk663e30Node *list;
    u8 pad20[0x28 - 0x20];
};

struct Unk663e30Ref {
    u8 pad00[0xa0 - 0x0];
    Unk663e30Mid *mid;
};

struct Unk663e30Ent {
    Unk663e30Ref *ref;
    char pad4[4];
    int f8;
    char padc[0x18];
    char f24;
    char f25;
    char pad26[0x12];
};

struct Unk663e30Obj {
    char pad0[0x24a];
    unsigned short id;
};

struct RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj_, int flag) {
    Unk663e30Obj *obj = (Unk663e30Obj *)obj_;
    int i;
    for (i = 0; i < 4; i++) {
#define E ((Unk663e30Ent *)lbl_01061c28)[i]
        if (E.ref && E.f24 == 1 && E.f8 == 0) {
            Unk663e30Node *n = E.ref->mid->list;
            if (n) {
                unsigned short id = obj->id;
                do {
                    if ((short)id != -1 && id == n->id->val) {
                        if (flag == 0 || E.f25 != 0) {
                            return (struct RIDEOBJECT_s *)&lbl_01061c28[i];
                        }
                    }
                    n = n->next;
                } while (n);
            }
        }
    }
    return 0;
}

struct Unk664920Mtx {
    char pad0[0x30];
    f32 x, y, z;
};

struct Unk664920Ent {
    char pad0[0x10];
    f32 radius;
    void *special;
    char pad18[0x2c - 0x18];
    nuvec_s off;
};

struct Unk664920Obj {
    u8 pad00[0x4c - 0x0];
    unsigned int flags;
    u8 pad50[0x1ff0 - 0x50];
    nuvec_s pos;
};

extern i32 MiniCutCam;
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct numtx_s;
struct nuhspecial_s;
struct GameObject_s;

int FUN_00938420(void *unused, Unk663e30Obj *o) {
    Unk664920Obj *obj = (Unk664920Obj *)o;
    f32 d;
    Unk664920Ent *e = (Unk664920Ent *)RideObject_FindAvailable((GameObject_s *)o, 1);
    if ((obj->flags & 0x100) && e && MiniCutCam == 0) {
        Unk664920Mtx *m = (Unk664920Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
        nuvec_s v;
        nuvec_s dd;
        v.x = m->x + e->off.x;
        v.y = m->y + e->off.y;
        v.z = m->z + e->off.z;
        d = NuVecDistSqr(&v, &obj->pos, &dd);
        if (d < e->radius) {
            return 1;
        }
    }
    return 0;
}

Unk663db0Entry *FUN_00938250(void *key) {
    i32 i;
    if (key != 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_01061c28[i].object == key) {
                return &lbl_01061c28[i];
            }
        }
    }
    return 0;
}
