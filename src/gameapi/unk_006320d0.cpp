// from lb1 gameapi/unk_006320d0.cpp

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"

struct ListEntry008925e0 {
    char pad0[0xa80];
    u32 bit0 : 1;
    u32 bit1 : 1;
    char pad1[0xa84 - 0xa84 + 0];
};

struct List008925e0 {
    char *entries;
    char pad0[2];
    i16 count;
};

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *special);

struct V3_00892570 {
    u32 x, y, z;
};

struct EntryPos00892570 {
    V3_00892570 cur;
    V3_00892570 prev;
    char pad[0xa84 - 0x18];
    u8 pad_end[0xf00];
};

struct EntryList00892570 {
    EntryPos00892570 *entries;
    char pad0[2];
    i16 count;
};

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct FUN_00632110_sys {
    char *forces;
    short count;
    short pad6;
    i32 unk8;
};

struct FUN_00632110_ctx {
    u8 pad00[0x104 - 0x0];
    char buf104[4];
    char buf108[4];
    u8 pad10c[0x130 - 0x10c];
    char *info;
    u8 pad134[0x3de4 - 0x134];
    FUN_00632110_sys *sys;
    u8 pad3de8[0x5290 - 0x3de8];
};

void FUN_008921e0(FUN_00632110_ctx *w, i32 unk) {
    w->sys = 0;
    if ((u8)w->info[0x17a] > 0) {
        w->sys = (FUN_00632110_sys *)GameBufferAlloc((variptr_u *)w->buf104, (variptr_u *)w->buf108, 12);
        w->sys->pad6 = 0;
        w->sys->count = (u8)w->info[0x17a];
        w->sys->unk8 = unk;
        w->sys->forces = (char *)GameBufferAlloc((variptr_u *)w->buf104, (variptr_u *)w->buf108, w->sys->count * 0x1984);
        for (i32 i = 0; i < w->sys->count; i++) {
            *(i32 *)(w->sys->forces + i * 0x1984 + 0x1964) = -1;
            *(i32 *)(w->sys->forces + i * 0x1984 + 0x1968) = -1;
            *(i32 *)(w->sys->forces + i * 0x1984 + 0x196c) = -1;
            *(i32 *)(w->sys->forces + i * 0x1984 + 0x1964) = -1;
            *(i32 *)(w->sys->forces + i * 0x1984 + 0x1968) = -1;
            *(i32 *)(w->sys->forces + i * 0x1984 + 0x196c) = -1;
        }
    }
}

struct Entry00892300 {
    char pad0[0x1960];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    char pad70[0x10];
    u32 flag : 1;
};

struct List00892300 {
    Entry00892300 *entries;
    char pad4[2];
    i16 count;
};

struct Big00892620;
struct GameObject_s;
extern GameObject_s *Obj;
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct WORLDINFO_s;

void Rail_Reset(List00892300 *list) {
    i32 i;
    if (list == 0) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        u32 cd[2];
        u32 a;
        u32 b;
        u8 flag;
        cd[0] = list->entries[i].c;
        cd[1] = list->entries[i].d;
        b = list->entries[i].b;
        a = list->entries[i].a;
        flag = (u8)list->entries[i].flag;
        memset(&list->entries[i], 0, sizeof(Entry00892300));
        list->entries[i].c = cd[0];
        list->entries[i].d = cd[1];
        list->entries[i].b = b;
        list->entries[i].a = a;
        list->entries[i].flag = flag;
    }
}

extern f32 FRAMETIME;
struct GameObject_s;

void Rail_ClearRailSpecials(EntryList00892570 *list, i32 index) {
    if (list && index > 0 && index < list->count) {
        memset(&list->entries[index].prev, 0, sizeof(V3_00892570));
        memset(&list->entries[index].cur, 0, sizeof(V3_00892570));
    }
}

void Rail_SetRailSpecial(EntryList00892570 *list, i32 index, u32 *pos) {
    if (list && index >= 0 && index <= list->count) {
        if (NuSpecialExistsFn((nuhspecial_s *)pos)) {
            list->entries[index].prev = list->entries[index].cur;
            list->entries[index].cur = *(V3_00892570 *)pos;
        }
    }
}

void Rail_SetJump(List008925e0 *list, i32 index, i32 on) {
    if (list && index >= 0 && index <= list->count) {
        ((ListEntry008925e0 *)(list->entries + index * 0xa84))->bit1 = (on != 0);
    }
}

struct Entry00892620 {
    u8 pad00[0x1964 - 0x0];
    i32 key;
    u8 pad_end[0x1c];
};

struct Big00892620 {
    char pad0[0x22d0];
};

i32 Rail_GetRailId(List008925e0 *list, Big00892620 *e) {
    if (list != 0 && e != 0) {
        i32 key = e - ((Big00892620 *)Obj);
        i32 i = 0;
        i32 count = list->count;
        if (count > 0) {
            Entry00892620 *p = (Entry00892620 *)list->entries;
            do {
                if (p->key == key) {
                    return i;
                }
                i++;
                p++;
            } while (i < count);
        }
    }
    return -1;
}

struct Entry00892680 {
    u8 pad00[0x18 - 0x0];
    char anim[2][0x24];
    char poi[2][0x500];
    u8 pada60[0x1968 - 0xa60];
    i32 object[2];
    u8 pad_end[0x14];
};

struct List00892680 {
    Entry00892680 *entries;
    char pad4[2];
    i16 count;
};

i32 Rail_GetObjectId(List00892680 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].object[side != 0];
    }
    return -1;
}

char *Rail_GetMiniAnim(List00892680 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].anim[side != 0];
    }
    return 0;
}

extern i32 g_unk00966644;

struct Rail00632800Ent {
    char pad[0x197c];
    f32 f7c;
};

struct DrawRailSparksWorld {
    char pad0[0x138];
    char *p138;
};

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

struct GameObject_s;
void ConstantRumble(GameObject_s *obj, f32 a, f32 b);

void PlaySfxById(i32 sfx_id, nuvec_s *position);

void DrawRailSparks(List008925e0 *list, i32 index, char *obj) {
    u32 mask = 0;
    DrawRailSparksWorld *world = (DrawRailSparksWorld *)WorldInfo_CurrentlyActive();
    if (!(list != 0 && index >= 0 && index <= list->count && obj != 0)) {
        return;
    }
    char *e;
    if (*(f32 *)(list->entries + index * 0x1984 + 0x1970) > 0.4000000059604645) {
        mask = 0xc;
    } else {
        e = list->entries + index * 0x1984;
        if (*(f32 *)(e + 0x1970) < (-0.4000000059604645)) {
            mask = 3;
        }
    }
    e = list->entries + index * 0x1984;
    if (((Rail00632800Ent *)e)->f7c > 4.0f) {
        mask |= 6;
    }
    if ((mask & 1) && *(i32 *)(*(char **)(obj + 0x1fcc) + 0x1c) != 0) {
        AddVariableShotDebrisEffectTimed1(*(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14), (nuvec_s *)(obj + 0xac4), 0x28,
                                          FRAMETIME, 0, 0, 0);
    }
    if ((mask & 2) && *(i32 *)(*(char **)(obj + 0x1fcc) + 0x20) != 0) {
        AddVariableShotDebrisEffectTimed1(*(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14), (nuvec_s *)(obj + 0xb04), 0x28,
                                          FRAMETIME, 0, 0, 0);
    }
    if ((mask & 4) && *(i32 *)(*(char **)(obj + 0x1fcc) + 0x24) != 0) {
        AddVariableShotDebrisEffectTimed1(*(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14), (nuvec_s *)(obj + 0xb44), 0x28,
                                          FRAMETIME, 0, 0, 0);
    }
    if ((mask & 8) && *(i32 *)(*(char **)(obj + 0x1fcc) + 0x28) != 0) {
        AddVariableShotDebrisEffectTimed1(*(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14), (nuvec_s *)(obj + 0xb84), 0x28,
                                          FRAMETIME, 0, 0, 0);
    }
    if (mask != 0) {
        ConstantRumble((GameObject_s *)obj, 0.25f, 0.0f);
        PlaySfxById(g_unk01096610->GetSfxId("sparks"), (nuvec_s *)(obj + 0x14));
        PlaySfxById(g_unk01096610->GetSfxId("minecart_wheels_squeal"), (nuvec_s *)(obj + 0x14));
    }
}

struct GameObject_s;
int NuSpecialExistsFn(nuhspecial_s *sp);
