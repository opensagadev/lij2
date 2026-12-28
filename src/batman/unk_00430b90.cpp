// from lb1 batman/unk_00430b90.cpp

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "batman_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nurand.h"

struct Item008df200 {
    u8 pad0[0x44];
    u8 flags;
    u8 pad45[0x48 - 0x45];
};

struct List008df200 {
    i32 count;
    Item008df200 *items;
};

void List00430f30ClearFlag(List008df200 *l) {
    if (l) {
        Item008df200 *p = l->items;
        for (i32 i = 0; i < l->count; i++) {
            p->flags &= 0xfe;
            p++;
        }
    }
}

#include "../gameapi/gameobject_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
union variptr_u;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct Sys008df400 {
    i32 count;
    void *items;
};

struct Owner008df400 {
    u8 pad00[0x3dfc - 0x0];
    Sys008df400 *sys;
    u8 pad3e00[0x5304 - 0x3e00];
};

struct Slot008df230 {
    u8 pad0[0x40];
    f32 f40;
    char active : 1;
    char sfx_played : 1;
    u8 pad45[0x48 - 0x45];
};

struct List008df230 {
    i32 count;
    Slot008df230 *items;
};

struct Src008df230 {
    f32 m[12];
    f32 pos[3];
    f32 pad3c;
};

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

i32 List00430f60Add(List008df230 *l, Src008df230 *src) {
    if (l && src) {
        Slot008df230 *p = l->items;
        for (i32 i = 0; i < l->count; i++, p++) {
            if (!p->active) {
                p->active = 1;
                p->sfx_played = 0;
                *(Src008df230 *)p = *src;
                p->f40 = 0.0f;
                GameAudio_PlaySfx(0xc3, (nuvec_s *)src->pos, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}

#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"

struct World008df2a0 {
    char pad0[0x13c];
    void *debris;
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxPreRotateZ(numtx_s *m, i32 angle);

void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);

void FUN_008df2a0(List008df230 *l, f32 dt) {
    nuvec_s v;
    numtx_s m;
    if (l) {
        Slot008df230 *p = l->items;
        for (i32 i = 0; i < l->count; i++, p++) {
            if (p->active) {
                f32 t = dt + p->f40;
                p->f40 = t;
                if (t > 2.0f) {
                    p->active = 0;
                    v.x = -1.0f;
                    v.y = 0.175f;
                    v.z = 0.0f;
                    NuVecMtxRotate(&v, &v, (numtx_s *)p);
                    m = *(numtx_s *)p;
                    NuMtxPreRotateZ(&m, 0x4000);
                    NuMtxTranslate(&m, &v);
                    AddPartDebris((partdebrissys_s *)((World008df2a0 *)WORLD)->debris, 3, (nuvec_s *)&m.m30);
                    v.x = 1.0f;
                    v.y = 0.175f;
                    v.z = 0.0f;
                    NuVecMtxRotate(&v, &v, (numtx_s *)p);
                    m = *(numtx_s *)p;
                    NuMtxPreRotateZ(&m, -0x4000);
                    NuMtxTranslate(&m, &v);
                    AddPartDebris((partdebrissys_s *)((World008df2a0 *)WORLD)->debris, 3, (nuvec_s *)&m.m30);
                }
            }
        }
    }
}

Sys008df400 *Unk008df400(Owner008df400 *o, variptr_u *buf, variptr_u *buf_end, u32 count) {
    if (o && buf && buf_end && count > 0) {
        o->sys = (Sys008df400 *)GameBufferAlloc(buf, buf_end, 8);
        o->sys->items = GameBufferAlloc(buf, buf_end, count * 0x48);
        o->sys->count = count;
    }
    return o->sys;
}

i32 List00430f60Add(List008df230 *l, Src008df230 *src);
