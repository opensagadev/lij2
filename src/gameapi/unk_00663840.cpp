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
    i16 pad0;
    u16 val;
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
    u16 id;
};

struct RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj_, int flag) {
    Unk663e30Obj *obj = (Unk663e30Obj *)obj_;
    int i;
    for (i = 0; i < 4; i++) {
#define E ((Unk663e30Ent *)lbl_01061c28)[i]
        if (E.ref && E.f24 == 1 && E.f8 == 0) {
            Unk663e30Node *n = E.ref->mid->list;
            if (n) {
                u16 id = obj->id;
                do {
                    if ((i16)id != -1 && id == n->id->val) {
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

// from lij1 gameapi/unk_0063c4b0.cpp
struct numtx_sLb1;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_sLb1 { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXLb1;

struct Unk663db0EntryLb1 {
    void *key; // 0x0
    u8 pad04[0x34];
};

extern struct Unk663db0Entry lbl_01061c28[];
struct nuspecial_sLb1;

struct nuhspecial_sLb1 {
    u8 pad00[0x4];
    nuspecial_sLb1 *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_sLb1 NUHSPECIALLb1;

struct nuspecial_sLb1 {
    u8 pad00[0x50];
};

struct nuhspecial_sLb1;

struct Ent0063ca60 {
    void *key; // 0x0
    u8 pad04[0x4];
    void *owner; // 0x8
    u8 pad0c[0x8];
    void *special; // 0x14
    u8 pad18[0x14];
    nuvec_s off; // 0x2c
};

struct Obj0063ca60 {
    u8 pad00[0x14];
    nuvec_s p5c; // 0x14
    u8 pad20[0x7e4];
    f32 f980; // 0x804
    u8 pad808[0x2e];
    void *f9a8; // 0x836
    u8 pad83a[0x17];
    u8 b9c3; // 0x851
    u8 pad852;
    char b9c5; // 0x853
    u8 pad854[0x16e4];
    nuvec_s p1560; // 0x1f38
    u8 pad1f44[0xa8];
    nuvec_s p80; // 0x1fec
};

struct Unk664920MtxLb1 {
    u8 pad00[0x30];
    f32 x, y, z; // 0x30
};

extern i32 lij1_var_00933d0c;
struct numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *);
typedef numtx_sLb1 *(*NuSpecialGetDrawMtx_fn)(nuhspecial_sLb1 *sp);

Ent0063ca60 *FUN_00938320(Obj0063ca60 *obj, void *key) {
    i32 i = 0;
    Ent0063ca60 *e = (Ent0063ca60 *)((Unk663db0EntryLb1 *)&lbl_01061c28);
#define A ((Ent0063ca60 *)((Unk663db0EntryLb1 *)&lbl_01061c28))
    for (; (i32)e < (i32)(A + 4); e++, i++) {
        if (e->key != 0 && e->owner == 0 && key == e->key) {
            Unk664920MtxLb1 *m;
            obj->b9c5 = lij1_var_00933d0c;
            obj->f9a8 = A[i].key;
            obj->f980 = 0.0f;
            obj->b9c3 = 2;
            m = (Unk664920MtxLb1 *)((NuSpecialGetDrawMtx_fn)NuSpecialGetDrawMtx)((nuhspecial_sLb1 *)A[i].special);
            obj->p1560.x = obj->p5c.x = obj->p80.x = A[i].off.x + m->x;
            obj->p1560.y = obj->p5c.y = obj->p80.y = A[i].off.y + m->y;
            obj->p1560.z = obj->p5c.z = obj->p80.z = A[i].off.z + m->z;
            A[i].owner = obj;
            return &A[i];
        }
    }
    return 0;
}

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
