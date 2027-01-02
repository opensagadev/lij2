// from lb1 batman/aiactions_unk.cpp

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct UnkAIArea {
    u8 pad[0x10];
    NUVEC position;
    f32 half_width;
    f32 height;
    f32 half_depth;
    i16 rotation;
};

i32 CheckPosAIArea(UnkAIArea *area, NUVEC *position, float tolerance) {
    NUVEC local_position;
    if (area == NULL || position == NULL) {
        return 0;
    }

    NuVecSub(&local_position, position, &area->position);
    NuVecRotateY(&local_position, &local_position, -area->rotation);

    return local_position.x + tolerance >= -area->half_width && local_position.y + tolerance >= -0.1f &&
           local_position.z + tolerance >= -area->half_depth && local_position.x - tolerance <= area->half_width &&
           local_position.y - tolerance <= area->height && local_position.z - tolerance <= area->half_depth;
}

extern char *g_unk00e0144c[];

// from saga-pc legogame/gameai.cpp
static i32 IsSpecialRouteCharacterSkipped(char *name) {
    for (i32 i = 0; g_unk00e0144c[i] != NULL; ++i) {
        if (NuStrICmp(name, g_unk00e0144c[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// from lij1 legogame/unk_004415f0.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>

struct CharNameViewLb1 {
    u8 pad00[0xc];
    char *name; // 0xc
    u8 pad10[0x38];
};

struct CharSysNameViewLb1 {
    i32 count; // 0x0
    u8 pad04[0x1c];
    CharNameViewLb1 *chars; // 0x20
};

extern struct APICHARSYS_s *apicharsys;

// from saga-pc legogame/gameai.cpp
#include <new>
#include <float.h>
#include <stdio.h>
struct PLAYERCHARACTERCONFIG;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct apicharacterdata_s {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x10];
    char *name; // 0x18
    u8 pad1c[0x8];
    struct PLAYERCHARACTERCONFIG *game_character; // 0x24
    u8 pad28[0x20];
} APICHARACTERDATA;

typedef struct apicharsys_s {
    // size 0x38
    i32 character_count;
    u8 pad04[0x1c];
    APICHARACTERDATA *char_data; // 0x20
    u8 pad24[0x14];
} APICHARSYS;

#pragma pack(push, 1)
#pragma pack(pop)
extern struct APICHARSYS_s *apicharsys;
#pragma pack(push, 1)
#pragma pack(pop)
struct apicharacterdata_s;
i32 NuStrICmp(const char *a, const char *b);

extern "C" i32 GlobalCharacterTypeID(char *name) {
    i32 index;
    for (index = 0; index < (*(APICHARSYS **)&apicharsys)->character_count; ++index) {
        if (NuStrICmp(name, (*(APICHARSYS **)&apicharsys)->char_data[index].name) == 0) {
            return index;
        }
    }
    return -1;
}

char *FUN_0049a4c0(i32 id) {
    if (id != -1 && id < (*(CharSysNameViewLb1 **)&apicharsys)->count) {
        return (*(CharSysNameViewLb1 **)&apicharsys)->chars[id].name;
    }
    return NULL;
}

i32 GameAIActionParseSpeed(char *str, u8 *out) {
    if (!NuStrICmp(str, "RUN")) {
        *out = 0;
        return 1;
    }
    if (!NuStrICmp(str, "WALK")) {
        *out = 1;
        return 1;
    }
    if (!NuStrICmp(str, "TIPTOE")) {
        *out = 2;
        return 1;
    }
    return 0;
}

struct nuvec_s;
i32 GameAIActionParseSpeed(char *, u8 *);

extern char *g_unk00e0144c[4];
typedef i16 (*GlobalTypeFn_0045c1d0)(i16 id);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
#undef packet

#undef processor

extern char *g_unk00e0144c[4];
extern char *g_unk00e0144c[4];

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
    i16 model_id;                        // 0x0
    i16 count;                           // 0x2
} APICHARACTERMODELLIST;

extern struct apicharactermodellist_s *CurrentStoryCList;

extern "C++" i32 Unk_00920730(char *obj);

static i32 FUN_00497a80(char *obj) {
    if (obj != NULL && *(f32 *)(obj + 0x127c) > 0.0f && Unk_00920730(obj) != 0) {
        return 1;
    }
    return 0;
}

struct AiMaskEntry {
    u32 cur0;
    u32 cur1;
    u32 src0;
    u32 src1;
    char pad10[0x28 - 0x10];
};

struct AiMaskGroup {
    char pad0[0x12];
    u16 count;
    char pad14[0x80 - 0x14];
    AiMaskEntry *entries;
};

struct AiMaskList {
    u8 count;
    AiMaskGroup **groups;
};

struct AiMaskOwner {
    char pad0[0x21c];
    AiMaskList *list;
};

extern u32 LEGO_AIPATHCNX_BLOCKAGE;

struct Unk443cf0Obj {
    struct Inner {
        char pad0[0x140c];
        u32 f140c;
        char pad1410[0x1464 - 0x1410];
        f32 f1464;
        char pad1468[4];
        f32 f146c;
    };

    struct Mid {
        char pad0[0x24];

        struct {
            char pad0[0x14c];
            u32 f14c;
        } *p24;
    };

    Inner *p0;
    char pad4[0x54 - 4];
    Mid *p54;
    char pad58[0x1f8 - 0x58];
    u32 f1f8;
    u32 f1fc;
    char pad200[0x234 - 0x200];
    f32 f234;
    char pad238[0x259 - 0x238];
    u8 f259;
};

struct Unk443cf0World {
    char pad0[0x29d0];

    struct {
        u32 a;
        u32 b;
        u64 mask;
    } *f29d0;
};

extern i32 party_under_cover;

// The name the helpers below are recorded with; elsewhere it is WORLD.
extern WORLDINFO_s *WORLD;

static i32 FUN_00497ac0(Unk443cf0Obj *a, Unk443cf0Obj *b, f32 dist, u64 mask, f32 dx, f32 dz) {
    if (party_under_cover != 0 && !(a->p54->p24->f14c & 0x400) && !(b->p54->p24->f14c & 0x400) && !(a->p0->f140c & 0x80000000) &&
        !(b->p0->f140c & 0x80000000) && (!(a->f1f8 & 0x400) || !(b->f1f8 & 0x400))) {
        return 0;
    }
    if (((1ULL << b->f259) & mask) != 0) {
        return 1;
    }
    if ((((u64 *)((Unk443cf0World *)WORLD)->f29d0)[a->f259 + 1] & (1ULL << b->f259)) == 0) {
        return 0;
    }
    if (a->f1fc & 0x800) {
        return 1;
    }
    f32 dot = a->p0->f1464 * dx + a->p0->f146c * dz;
    if (dot >= 0.0f) {
        return 1;
    }
    if (dist < a->f234 && (b->p0->f140c & 0x8000)) {
        return 1;
    }
    return 0;
}

extern f32 FRAMETIME;

extern GameObject_s *Obj;

extern i32 HIGHGAMEOBJECT;

struct Ai445Entry {
    char pad0[0xe];
    u8 b0e;
};

struct Ai445Obj {
    char pad0[0x190];
    f32 x190;
    f32 y194;
    f32 z198;
    char pad19c[0x246 - 0x19c];
    u16 u246;
    char pad248[0x3a4 - 0x248];
    f32 x3a4;
    f32 y3a8;
    f32 z3ac;
    char pad3b0[0x3ec - 0x3b0];
    i32 f3ec;
    u8 f3f0;
    char pad3f1[0x15d0 - 0x3f1];
    Ai445Entry *p15d0;
};

struct Ai445World {
    char pad0[0x4784];
    void *tbl;
};

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 action2, f32 parameter);

struct Unk5e2220Table;

struct Unk5e2220Entry;

struct Unk5e22c0;

extern "C++" Ai445Entry *FUN_0092c9a0(Unk5e2220Table *t, Ai445Obj *p, i32 id, u8 a, u8 b,
                                      i32 (*cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8));

extern "C++" i32 FUN_0092ca50(Ai445Obj *p, u8 v);

static inline i32 EntryReverse(Ai445Entry *e) {
    if (e != NULL) {
        return e->b0e;
    }
    return 0;
}

static i32 FUN_00499410(Ai445Obj *o) {
    GameObjectSetCanUse((GameObject_s *)o, 0, 6, 0, 1.0f);
    NUVEC d;
    d.x = o->x3a4 - o->x190;
    d.y = 0.0f;
    d.z = o->z3ac - o->z198;
    f32 mag = NuVecMag(&d);
    if (o->p15d0 != 0) {
        i32 r = FUN_0092ca50(o, 2);
        if (r == 0) {
            o->p15d0 = 0;
        }
    }
    if (o->p15d0 == 0) {
        o->p15d0 = FUN_0092c9a0((Unk5e2220Table *)((Ai445World *)WORLD)->tbl, o, o->f3ec, o->f3f0, 2, 0);
    }
    i32 c;
    if (EntryReverse(o->p15d0)) {
        c = o->f3f0;
    } else {
        c = o->f3f0 == 0;
    }
    NUVEC v;
    v.x = c ? mag : -mag;
    v.y = 0.0f;
    v.z = 0.0f;
    NuVecRotateY(&d, &v, o->u246);
    o->x3a4 = d.x + o->x190;
    o->y3a8 = o->y194;
    o->z3ac = d.z + o->z198;
    return 1;
}

struct WallShuffleConn {
    u8 pad0[0x10];
    u8 node_indices[2]; // 0x10
};

typedef struct climb_slot_s { // size 0x20
    nuvec_s normal;           // 0x00
    f32 impact_x;             // 0x0c
    f32 impact_z;             // 0x10
    AIPATHCNX_s *connection;  // 0x14
    AIPATH_s *path;           // 0x18
    u32 flags;                // 0x1c
} CLIMB_SLOT;

typedef struct climb_system_s {   // size 0x8
    struct climb_slot_s *objects; // 0x0
    u16 count;                    // 0x4
    u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX_s *connection);

f32 FUN_008eec60(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c, f32 *d, f32 *e);

extern i32 g_unk00960494;

struct Ai446470Node {
    char pad0[4];
    nuvec_s pos; // 0x4
    char pad10[0x5c - 0x10];
};

struct Ai446470Conn {
    char pad0[0x7c];
    Ai446470Node *nodes; // 0x7c
};

struct Ai446470Surf {
    i16 count; // 0x0
    char pad2[6];
    nuvec_s *verts; // 0x8
};

struct Ai446470Obj {
    char pad0[0x60];
    f32 f60; // 0x60
    char pad64[0x80 - 0x64];
    nuvec_s pos; // 0x80
    char pad8c[0x394 - 0x8c];
    f32 f394, f398, f39c, f3a0;
    nuvec_s pos3a4; // 0x3a4
    char pad3b0[0x3e8 - 0x3b0];
    Ai446470Conn *conn; // 0x3e8
    AIPATHCNX_s *f3ec;
    u8 f3f0;
    char pad3f1[0x958 - 0x3f1];
    nuvec_s pos958; // 0x958
    char pad964[0x9db - 0x964];
    i8 b9db;
    char pad9dc[0x1578 - 0x9dc];
    Ai446470Surf **surf; // 0x1578
    char pad157c[0x15f8 - 0x157c];
    CLIMB_SLOT *climb; // 0x15f8
};

struct Ai446470World {
    char pad0[0x478c];
    CLIMB_SYSTEM *climb; // 0x478c
};

// Object arrives in esi (register convention). Steers a climber along the
// surface: refreshes the cached climb slot, else sets the movement position
// (+0x3a4) to the neighbouring vertex in the direction of the connection.
static void FUN_00499590(Ai446470Obj *o) {
    nuvec_s *from;
    i32 near_a;
    i32 near_b;
    i32 near_from;
    nuvec_s *a;
    nuvec_s *p;
    if (o->climb == NULL || o->climb->connection != o->f3ec) {
        o->climb = FindClimbObject(((Ai446470World *)WORLD)->climb, o->f3ec);
        return;
    }
    if (g_unk00960494 != -1 && o->b9db == g_unk00960494) {
        from = &o->pos958;
        GameObjectSetCanUse((GameObject_s *)o, NULL, 0xb, 0, 5.0f);
    } else {
        from = &o->pos;
    }
    if (o->surf != NULL) {
        u8 *an = (u8 *)o->conn->nodes + ((WallShuffleConn *)o->f3ec)->node_indices[o->f3f0 == 0] * 0x5c;
        u8 *bn = (u8 *)o->conn->nodes + ((WallShuffleConn *)o->f3ec)->node_indices[o->f3f0] * 0x5c;
        a = (nuvec_s *)(an + 4);
        FUN_008eec60(*o->surf, (nuvec_s *)(an + 4), NULL, &near_a, NULL, NULL, NULL, NULL);
        FUN_008eec60(*o->surf, (nuvec_s *)(bn + 4), NULL, &near_b, NULL, NULL, NULL, NULL);
        FUN_008eec60(*o->surf, from, NULL, &near_from, NULL, NULL, NULL, NULL);
        p = NULL;
        if (near_a > near_b) {
            if (near_from < (*o->surf)->count - 1) {
                p = &(*o->surf)->verts[near_from + 1];
            }
        } else if (near_a < near_b) {
            if (near_from > 0) {
                p = &(*o->surf)->verts[near_from - 1];
            }
        }
        if (p != NULL) {
            nuvec_s *d = &o->pos3a4;
            d->x = p->x;
            d->y = p->y;
            d->z = p->z;
            o->f3a0 = 0.0f;
        } else {
            nuvec_s *d = &o->pos3a4;
            *d = *a;
            o->f3a0 = 0.0f;
        }
    } else {
        nuvec_s *d = (nuvec_s *)&o->f394;
        d->x = o->climb->impact_x + o->climb->normal.x;
        d->y = o->f60;
        d->z = o->climb->impact_z + o->climb->normal.z;
        o->f3a0 = 0.0f;
    }
}

static void AiApplyMask(AISYS_s *sys) {
    AiMaskOwner *owner = (AiMaskOwner *)sys;
    AiMaskList *list = owner->list;
    if (list == 0) {
        return;
    }
    for (i32 i = 0; i < list->count; i++) {
        AiMaskGroup *g = list->groups[i];
        for (i32 j = 0; j < g->count; j++) {
            AiMaskEntry *e = &g->entries[j];
            e->cur0 = e->src0;
            if (LEGO_AIPATHCNX_BLOCKAGE != 0) {
                e->cur0 = ~LEGO_AIPATHCNX_BLOCKAGE & e->src0;
            }
            u32 v = e->src1;
            e->cur1 = v;
            if (LEGO_AIPATHCNX_BLOCKAGE != 0) {
                e->cur1 = ~LEGO_AIPATHCNX_BLOCKAGE & v;
            }
        }
        list = owner->list;
    }
}

struct Unk4467c0Obj {
    char pad0[0x5c];
    NUVEC pos;
    char pad68[0x1f8 - 0x68];
    u32 f1f8;
    u32 f1fc;
    char pad200[0x257 - 0x200];
    u8 b257;
    char pad258[0x278 - 0x258];
    u64 mask;
    char pad280[0x1544 - 0x280];
    f32 f1544;
    char pad1548[0x1648 - 0x1548];
};

struct Unk4467c0Area {
    char pad0[0x10];
    NUVEC pos;
    f32 w;
    f32 h;
    f32 d;
    i16 rot;
    u8 flags;
    char pad2b[0x40 - 0x2b];
};

struct Unk4467c0Sub {
    char pad0[0x244];
    Unk4467c0Area *areas;
};

struct Unk4467c0World {
    char pad0[0x2bf8];
    Unk4467c0Sub *sub;
};

struct Unk449f70Obj;

struct WORLDINFO_s;

static void GameAIUpdateArea(Unk4467c0Area *area) {
    i32 idx = area - ((Unk4467c0World *)WORLD)->sub->areas;
    area->flags &= 0xf8;
    Unk4467c0Obj *o = (Unk4467c0Obj *)(struct Unk449f70Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->f1fc & 1) && (o->f1fc & 0x1000)) {
            if (o->b257 != 0 && !(o->f1544 > 0.0f) && !(o->f1fc & 0x80)) {
                continue;
            }
            NUVEC d;
            NuVecSub(&d, &o->pos, &area->pos);
            NuVecRotateY(&d, &d, -area->rot);
            if (d.x >= -area->w && (f64)d.y >= (f64)-0.1f && d.z >= -area->d && d.x <= area->w && d.y <= area->h && d.z <= area->d) {
                o->mask |= (u64)1 << idx;
                if (o->f1fc & 0x80) {
                    area->flags |= 1;
                }
                if (o->f1f8 & 1) {
                    area->flags |= 4;
                } else if (!(o->f1f8 & 4)) {
                    area->flags |= 2;
                }
            } else {
                o->mask &= ~((u64)1 << idx);
            }
        }
    }
}

extern f32 FRAMETIME;

struct CharRangeView {
    char pad0[0xf8];
    f32 view_range;      // 0xf8
    f32 hear_distance;   // 0xfc
    f32 max_view_height; // 0x100
    f32 min_view_height; // 0x104
};

struct CharNameView {
    char pad0[0xc];
    char *name;
    char pad10[0x24 - 0x10];
    CharRangeView *range; // 0x24
    char pad28[0x48 - 0x28];
};

struct CharModelView {
    char pad0[4];
    void *hierarchy;
    char pad8[0x6c - 8];
};

struct CharSysNameView {
    i32 count;
    char pad4[0x18 - 4];
    CharModelView *models; // 0x18
    i16 *model_index;      // 0x1c
    CharNameView *chars;   // 0x20
};

struct APICHARSYS_s;

extern APICHARSYS_s *apicharsys;

static char FindStoryCharByName(char *name) {
    if (NuStrICmp(name, "Everyone") == 0) {
        return 0x40;
    }
    if (CurrentStoryCList != NULL) {
        i32 i = 0;
        while (CurrentStoryCList[i].model_id != -1 && i < 0x40) {
            if (NuStrICmp(name, ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[i].model_id].name) == 0) {
                return (char)i;
            }
            i++;
        }
    }
    return -1;
}

struct SuitRouteRecord {
    u8 pad0[8];
    char *name; // 0x8
    u8 padc[0x50 - 0xc];
};

struct SuitRouteList {
    SuitRouteRecord *items;
    i32 count;
};

extern SuitRouteList *g_itemTable;

// from saga-pc legogame/gameai.cpp (LevelCharacterName)
static char *FUN_0049a2d0(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL && CurrentStoryCList[index].model_id != -1) {
        return ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[index].model_id].name;
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp (SpecialRouteCharacterName)
static char *FUN_0049a310(u8 id) {
    i32 skipped = 0;
    if (id != 0xff) {
        if (g_itemTable->items != NULL && id < g_itemTable->count) {
            return g_itemTable->items[id].name;
        }
        i32 route = 0;
        while (CurrentStoryCList[route + skipped].model_id != -1 && route + skipped < 0x40) {
            if (IsSpecialRouteCharacterSkipped(((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name)) {
                ++skipped;
            } else {
                if (g_itemTable->count + route == id) {
                    return ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name;
                }
                ++route;
            }
        }
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp
extern "C" i32 LevelCharacterGlobalID(u8 index) {
    if (index != 0xff && CurrentStoryCList != NULL) {
        return CurrentStoryCList[index].model_id;
    }
    return -1;
}

struct GameObject_s;

// from saga-pc legogame/gameai.cpp (GlobalCharacterTypeID)
static i32 FUN_0049a460(char *name) {
    for (i32 i = 0; i < ((CharSysNameView *)apicharsys)->count; ++i) {
        if (NuStrICmp(name, ((CharSysNameView *)apicharsys)->chars[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

struct GoalSpeedGameChar {
    u8 pad0[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
};

struct GoalSpeedCharData {
    u8 pad0[0x24];
    GoalSpeedGameChar *game_character; // 0x24
};

struct GoalSpeedAI {
    u8 pad0[0x13f];
    u8 goal_speed_mode; // 0x13f
};

struct GoalSpeedObj {
    u8 pad0[4];
    GoalSpeedAI *ai; // 0x4
    u8 pad8[0x54 - 8];
    GoalSpeedCharData *character_data; // 0x54
};

static f32 GetCharacterGoalSpeed(GoalSpeedObj *object);

struct GameObject_s;

struct AISYS_s;

struct Unk447c70Obj {
    u8 pad00[0x4c - 0x0];
    u32 flags;
    u8 pad50[0x6e - 0x50];
    u8 dead;
    u8 pad6f[0x1ee - 0x6f];
    u8 reset_mode;
    u8 pad1ef[0x1e50 - 0x1ef];
    f32 invulnerable_timer;
    u8 pad_end[0x47c];
};

// from lij1 legogame/gameai.cpp
#include <float.h>
#include <stdio.h>
struct PLAYERCHARACTERCONFIG;
struct nuhspecial_s;
struct gameobject_s;

typedef struct animpacket_s {
    u8 pad00[0x44];
} ANIMPACKET;

struct characterdata_s;
typedef struct AIPACKET AIPACKET;
#define APIOBJECT_FLAG_IN_USE 0x1 /* the object slot is live */
#define AIPACKET_NO_CREATURE 0xff

struct AIPACKET {
    u8 pad00[0x138];

    union { // size 0x1
        u8 unknown_138;
        u8 creature_index;
    }; // 0x138

    u8 pad139[0x6];
    u8 goal_speed_mode; // 0x13f
    u8 pad140[0xb0];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u8 flags_low;       // 0x1f0
            u8 selection_flags; // 0x1f1
            u8 route_flags;     // 0x1f2
            u8 priority_flags;  // 0x1f3
        };

        struct {                        // size 0x4
            u32 : 9;                    // 0x1f0:0
            u32 circle_clockwise : 1;   // 0x1f0:9
            u32 : 5;                    // 0x1f0:10
            u32 antinode_clockwise : 1; // 0x1f0:15
            u32 : 16;                   // 0x1f0:16
        };
    }; // 0x1f0

    u8 pad1f4[0x20];
};

typedef struct APIOBJECT {
    u8 pad00[0xc];
    AIPACKET *ai; // 0xc
    u8 pad10[0x1fc0];
    struct characterdata_s *character_data; // 0x1fd0
    u8 pad1fd4[0x1a4];

    union { // size 0x4
        u32 flags_low;

        struct {                       // size 0x4
            u32 : 7;                   // 0x1fc:0
            u32 player_controlled : 1; // 0x1fc:7
            u32 : 9;                   // 0x1fc:8
            u32 ignore_antinodes : 1;  // 0x1fc:17
            u32 : 14;                  // 0x1fc:18
        };
    }; // 0x1fc

    u8 pad217c[0x80];
} APIOBJECT;

typedef struct PLAYERPACKET {
    u8 pad00[0x104];

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x104
            i8 context_variant_bits; // 0x105
            u8 jump_flags;           // 0x106
            u8 unknown_7bf[0x1];     // 0x107
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x104:0
            u32 r2q5_zapped : 1;          // 0x104:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x104:9
            u32 teleport_reverse : 1;     // 0x104:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x104:11
            u32 context_invulnerable : 1; // 0x104:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x104:18
        };
    }; // 0x104

    u8 pad108[0x8b8];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x9c0
            u8 unknown_e21;    // 0x9c1
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x9c2
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x9c3
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x9c0:0
            u32 update_skipped : 1;   // 0x9c0:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x9c0:6
            u32 weapon_animation : 1; // 0x9c0:16
            u32 : 3;                  // 0x9c0:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x9c0:20
            u32 : 6;                        // 0x9c0:21
            u32 origin_joint_was_ready : 1; // 0x9c0:27
        };
    }; // 0x9c0

    union { // size 0x4
        u32 flags_e24;

        struct {                                                                            // size 0x4
            u32 : 3;                                                                        // 0x9c4:0
            u32 origin_hold : 1; /* tightrope: hold position taken from the model origin */ // 0x9c4:3
            u32 : 12;                                                                       // 0x9c4:4
            u32 hit_side : 3; /* 3 = hit from behind, 4 = from the front */                 // 0x9c4:16
            u32 : 13;                                                                       // 0x9c4:19
        };

        struct {                      // size 0x4
            u32 : 3;                  // 0x9c4:0
            u32 locators_updated : 1; // 0x9c4:3 (DrawGameObjects: the drawn model's locators are current)
        };
    }; // 0x9c4

    u8 pad9c8[0x40];
} PLAYERPACKET;

typedef struct gameobject_s {
    // size 0x15b0

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad50[0x4];
    struct characterdata_s *character_data; // 0x54
    u8 pad58[0x1a0];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    u8 pad1fc[0x94];

    union { // size 0x20c
        AIPACKET ai_packet;

        struct {                     // size 0x158
            u8 unknown_02c8[0x14c];  // 0x0290
            NUVEC ai_terrain_origin; // 0x03dc
        };
    }; // 0x0290

    u8 pad4a4[0x424];
    PLAYERPACKET player; // 0x8c8
    u8 pad12d0[0xa0];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x1370:0
            u32 can_hit_force_objects : 1; // 0x1370:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x1370:7
            u32 respawnable : 1;           // 0x1370:20
            u32 respawn_at_origin : 1;     // 0x1370:21
            u32 portal : 1;                // 0x1370:22
            u32 portal_update_room : 1;    // 0x1370:23
            u32 targets_players_only : 1;  // 0x1370:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x1370
            u8 combat_flags2; // 0x1371
            u8 combat_flags3; // 0x1372
            u8 combat_flags4; // 0x1373
        };
    }; // 0x1370

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x1374
            u8 unknown_ef1;   // 0x1375
            u8 turning_flags; // 0x1376
            u8 flags_ef3;     // 0x1377
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x1374:0
            u32 alternate_variant : 1;         // 0x1374:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x1374:10
            u32 doomed_escape_take_damage : 1; // 0x1374:11
            u32 still_take_hit : 1;            // 0x1374:12
            u32 : 8;                           // 0x1374:13
            u32 character_toggled : 1;         // 0x1374:21
            u32 invulnerable : 1;              // 0x1374:22
            u32 : 5;                           // 0x1374:23
            u32 cannot_be_forced_back : 1;     // 0x1374:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x1374

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x1378:0
            u32 previous_model_draw_result : 1; // 0x1378:8
            u32 : 7;                            // 0x1378:9
            u32 ignore_wall_impacts : 1;        // 0x1378:16 (set by GameAIWallShuffle)
        };
    }; // 0x1378

    u8 pad137c[0xf54];
} GAMEOBJECT;

struct AIPACKET;
struct AISYS;
struct APIOBJECT;
typedef struct APIOBJECT *(*AI_GET_NAMED_OBJECT)(void *, char *);
extern "C" struct APIOBJECT *GetNamedAPIObject(void *, char *);
typedef struct AISYS AISYS;

typedef struct AICREATURE {
    // size 0xa8
    char name[16];
    u8 pad10[0x98];
} AICREATURE;

typedef struct APIOBJECT *(*APIOBJECT_FROM_ID)(u8);

struct AISYS {
    u8 pad00[0x224];
    AICREATURE *creatures; // 0x224
    u8 pad228[0x147c];
};

typedef struct APIOBJECT *(*GAMEOBJECT_LOOKUP_CALLBACK)(void *, char *);
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
extern struct GameObject_s *Player[];
struct PLAYERPACKET;
struct animpacket_s;

typedef struct characterdata_s {
    u8 pad00[0xc];
    char *name; // 0xc
    u8 pad10[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0xdc];
} CHARACTERDATA;

extern struct GameObject_s *player;

// from saga-pc legogame/gameai.cpp
struct SUIT_INITIALIZER_RECORD;
struct AIPACKETTcs_49a5c0;
struct APIOBJECTTcs_49a5c0;
struct gameobject_sTcs_49a5c0;
extern "C" f32 FUN_0049a5c0(struct APIOBJECTTcs_49a5c0 *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_sTcs_49a5c0;
typedef struct AIPACKETTcs_49a5c0 AIPACKETTcs_49a5c0;

struct AIPACKETTcs_49a5c0 {
    u8 pad00[0xd0];
    struct gameobject_sTcs_49a5c0 *owner; // 0xd0
    u8 padd4[0x24];
    NUVEC creature_origin; // 0xf8
    u8 pad104[0x34];

    union { // size 0x1
        u8 unknown_138;
        u8 creature_index;
    }; // 0x138

    u8 pad139[0x6];
    u8 goal_speed_mode; // 0x13f
    u8 pad140[0x9];
    u8 group_column; // 0x149
    u8 group_row;    // 0x14a
    u8 pad14b[0xa1];
    u32 navigation_flags; // 0x1ec
    u8 pad1f0[0x1c];
};

typedef struct APIOBJECTTcs_49a5c0 {
    u8 pad00[0xc];
    AIPACKETTcs_49a5c0 *ai; // 0xc
    u8 pad10[0x4];
    NUVEC position; // 0x14
    NUVEC velocity; // 0x20
    u8 pad2c[0x18];
    f32 respawn_timer; // 0x44
    u8 pad48[0x26];
    u8 dead; // 0x6e
    u8 pad6f[0x1f0d];
    // size 0x2b8
    struct gameobject_sTcs_49a5c0 *owner;
    u8 pad1f80[0x50];
    struct characterdata_sTcs_49a5c0 *character_data; // 0x1fd0
    u8 pad1fd4[0x28];
    NUVEC start_position; // 0x1ffc
} APIOBJECTTcs_49a5c0;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKETTcs_49a5c0 {
    u8 pad00[0xf1];
    i8 character_context; // 0xf1
    u8 padf2[0x506];
    struct SUIT_INITIALIZER_RECORD *suit; // 0x5f8
    u8 pad5fc[0x10];

    union { // size 0x4
        struct gameobject_sTcs_49a5c0 *takeover_source;
        struct gameobject_sTcs_49a5c0 *rider;
    }; // 0x60c

    u8 pad610[0x178];
} PLAYERPACKETTcs_49a5c0;

typedef struct gameobject_sTcs_49a5c0 {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    NUVEC velocity; // 0x20
    u8 pad2c[0x18];
    f32 respawn_timer; // 0x44

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    u8 pad4c[0x22];
    u8 dead; // 0x6e
    u8 pad6f[0x6c5];
    PLAYERPACKETTcs_49a5c0 player; // 0x734
    u8 padebc[0x10c0];

    // size 0x10d8

    union { // size 0x4c

        struct {                                   // size 0x4c
            struct gameobject_sTcs_49a5c0 *objptr; // 0x0000
            AIPACKETTcs_49a5c0 *ai;                // 0x0004
            ANIMPACKET anim_packet;                // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad1fc8[0x8];
    struct characterdata_sTcs_49a5c0 *character_data; // 0x1fd0
    u8 pad1fd4[0x28];
    NUVEC start_position; // 0x1ffc
} GAMEOBJECTTcs_49a5c0;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKETTcs_49a5c0;

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x164];
    f32 tiptoe_speed; // 0x164
    f32 walk_speed;   // 0x168
    f32 run_speed;    // 0x16c
    u8 pad170[0x100];
} PLAYERCHARACTERCONFIG;

struct animpacket_s;

typedef struct characterdata_sTcs_49a5c0 {
    u8 pad00[0xc];
    u32 model_flags; // 0xc
    u8 pad10[0x4];
    char *name; // 0x14
    u8 pad18[0x14];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0x1c];
} CHARACTERDATATcs_49a5c0;

extern f32 FRAMETIME;

f32 FUN_0049a5c0(APIOBJECTTcs_49a5c0 *object) {
    if (object == NULL || object->ai == NULL) {
        return 0.0f;
    }
    switch (object->ai->goal_speed_mode) {
        case 0:
            return object->character_data->game_character->run_speed * FRAMETIME;
        case 1:
            return object->character_data->game_character->walk_speed * FRAMETIME;
        case 2:
            return object->character_data->game_character->tiptoe_speed * FRAMETIME;
        default:
            return 0.0f;
    }
}

APIOBJECT *GetNamedAPIObject(void *system_pointer, char *name) {
    AISYS *system;
    GAMEOBJECT *object;
    AICREATURE *creature;
    i32 index;
    char player_name[68];
    system = (AISYS *)system_pointer;
    object = NULL;
    if (system != NULL) {
        for (index = 0; index < HIGHGAMEOBJECT; index++) {
            if (((*(GAMEOBJECT **)&Obj)[index].flags_1fc & APIOBJECT_FLAG_IN_USE) == 0) {
                continue;
            }
            if ((*(GAMEOBJECT **)&Obj)[index].creature && (*(GAMEOBJECT **)&Obj)[index].ai_packet.creature_index != AIPACKET_NO_CREATURE) {
                creature = &system->creatures[(*(GAMEOBJECT **)&Obj)[index].ai_packet.creature_index];
                if (creature != NULL && NuStrICmp(creature->name, name) == 0) {
                    object = &(*(GAMEOBJECT **)&Obj)[index];
                    break;
                }
            }
            if (NuStrICmp((*(GAMEOBJECT **)&Obj)[index].character_data->name, name) == 0) {
                object = &(*(GAMEOBJECT **)&Obj)[index];
                break;
            }
        }
    }
    if (object != NULL) {
        return (APIOBJECT *)object;
    }
    if (NuStrICmp(name, "player") == 0) {
        object = (*(GAMEOBJECT **)&player);
    } else if (NuStrICmp(name, "player_2") == 0) {
        object = (*(GAMEOBJECT **)&player) != ((struct gameobject_s **)&Player)[0] ? ((struct gameobject_s **)&Player)[0]
                                                                                   : ((struct gameobject_s **)&Player)[1];
    } else {
        for (index = 0; index < 32; index++) {
            if (((struct gameobject_s **)&Player)[index] == NULL) {
                continue;
            }
            sprintf(player_name, "Player%d", index);
            if (NuStrICmp(player_name, name) == 0) {
                object = ((struct gameobject_s **)&Player)[index];
                break;
            }
        }
    }
    if (object != NULL) {
        return (APIOBJECT *)object;
    }
    return NULL;
}

// from saga-pc legogame/gameai.cpp
struct PLAYERCHARACTERCONFIG;
struct SUIT_INITIALIZER_RECORD;
struct nuhspecial_s;
struct AIPACKETTcs;
struct AISYSTcs;
struct gameobject_sTcs;
struct nuvec_s *FUN_0049a8e0(char *, char *);
typedef struct AISYSTcs AISYSTcs;

typedef struct AICREATURETcs {
    // size 0xa4
    char name[16];
    u8 pad10[0x10];
    NUVEC position; // 0x20
    i32 y_rotation; // 0x2c
    u8 pad30[0x2c];
    f32 x_spacing; // 0x5c
    f32 z_spacing; // 0x60
    u8 pad64[0x40];
} AICREATURETcs;

struct AISYSTcs {
    u8 pad00[0x18];
    AICREATURETcs *creatures; // 0x18
    u8 pad1c[0x137c];
};

typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs(AISYSTcs *systemTcs, struct nuhspecial_s *special);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct characterdata_sTcs;
typedef struct AIPACKETTcs AIPACKETTcs;
#define AIPACKET_NAV_ORIGIN_SET 0x8

struct AIPACKETTcs {
    u8 pad00[0xd0];
    struct gameobject_sTcs *owner; // 0xd0
    u8 padd4[0x24];
    NUVEC creature_origin; // 0xf8
    u8 pad104[0x34];

    union { // size 0x1
        u8 unknown_138;
        u8 creature_index;
    }; // 0x138

    u8 pad139[0x6];
    u8 goal_speed_mode; // 0x13f
    u8 pad140[0x9];
    u8 group_column; // 0x149
    u8 group_row;    // 0x14a
    u8 pad14b[0xa1];
    u32 navigation_flags; // 0x1ec
    u8 pad1f0[0x1c];
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKETTcs {
    u8 pad00[0xf1];
    i8 character_context; // 0xf1
    u8 padf2[0x506];
    struct SUIT_INITIALIZER_RECORD *suit; // 0x5f8
    u8 pad5fc[0x10];

    union { // size 0x4
        struct gameobject_sTcs *takeover_source;
        struct gameobject_sTcs *rider;
    }; // 0x60c

    u8 pad610[0x178];
} PLAYERPACKETTcs;

typedef struct gameobject_sTcs {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    NUVEC velocity; // 0x20
    u8 pad2c[0x18];
    f32 respawn_timer; // 0x44

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    u8 pad4c[0x22];
    u8 dead; // 0x6e
    u8 pad6f[0x6c5];
    PLAYERPACKETTcs player; // 0x734
    u8 padebc[0x10c0];

    // size 0x10d8

    union { // size 0x4c

        struct {                            // size 0x4c
            struct gameobject_sTcs *objptr; // 0x0000
            AIPACKETTcs *ai;                // 0x0004
            ANIMPACKET anim_packet;         // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad1fc8[0x8];
    struct characterdata_sTcs *character_data; // 0x1fd0
    u8 pad1fd4[0x28];
    NUVEC start_position; // 0x1ffc
} GAMEOBJECTTcs;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKETTcs;
struct animpacket_s;

typedef struct characterdata_sTcs {
    u8 pad00[0xc];
    u32 model_flags; // 0xc
    u8 pad10[0x4];
    char *name; // 0x14
    u8 pad18[0x14];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0x1c];
} CHARACTERDATATcs;

struct nuvec_s *FUN_0049a8e0(char *systemTcs_, char *packet_) {
    AISYSTcs *systemTcs = (AISYSTcs *)systemTcs_;
    AIPACKETTcs *packet = (AIPACKETTcs *)packet_;
    AICREATURETcs *creature;
    NUVEC offset;
    i32 across;
    if (systemTcs == NULL || packet == NULL || packet->creature_index == AIPACKET_NO_CREATURE) {
        return (struct nuvec_s *)(NULL);
    }
    if ((packet->navigation_flags & AIPACKET_NAV_ORIGIN_SET) == 0) {
        creature = &systemTcs->creatures[packet->creature_index];
        across = (packet->group_column + 1) / 2;
        offset.x = across * creature->x_spacing;
        if ((packet->group_column & 1) != 0) {
            offset.x = -offset.x;
        }
        offset.y = 0.0f;
        offset.z = -creature->z_spacing * packet->group_row;
        NuVecRotateY(&offset, &offset, creature->y_rotation);
        NuVecAdd(&packet->creature_origin, &offset, &creature->position);
        packet->navigation_flags |= AIPACKET_NAV_ORIGIN_SET;
    }
    return (struct nuvec_s *)(&packet->creature_origin);
}

// from lsw2 legogame/gameai.cpp
typedef struct AIPATHINFO_sLsw2 AIPATHINFOLsw2;

typedef struct nuvec_sLsw2 {
    float x;
    float y;
    float z;
} NUVECLsw2;

typedef struct APIOBJECT_sLsw2 APIOBJECTLsw2;

struct APIOBJECT_sLsw2 {
    void *objptr; // 0x0
    u8 pad04[0x60];
    struct characterdata_sLsw2 *character_data; // 0x64
    u8 pad68[0x233];
    signed char dead; // 0x29b
    u8 pad29c[0x1c];
};

typedef void GLOBALCHARACTERRENDER(NUVECLsw2 *position, i16 angle, int character, int unused, struct EDCREATURE_s *creature);
struct GameObject_sLsw2;

typedef struct characterdata_sLsw2 {
    u8 pad00[0xc];
    char *name;      // 0xc
    u32 model_flags; // 0x10
    u8 pad14[0x34];
} CHARACTERDATALsw2;

typedef struct PLAYERPACKETLsw2 {
    u8 pad00[0x508];

    union { /* 0x508 */
        struct GameObject_sLsw2 *takeover_source;
        struct GameObject_sLsw2 *rider;
    };

    u8 pad50c[0x195];
    signed char character_context; /* 0x6a1 */ // 0x6a1
    u8 pad6a2[0xa];
} PLAYERPACKETLsw2;

typedef struct GameObject_sLsw2 {
    struct GameObject_sLsw2 *objptr; /* 0x000 */ // 0x0
    u8 pad04[0x40];
    float respawn_timer; /* 0x1e8 */ // 0x44
    u8 pad48[0x26];
    unsigned char dead; /* 0x29b */ // 0x6e
    u8 pad6f[0x1f61];
    CHARACTERDATALsw2 *character_data; /* 0x064 */ // 0x1fd0
    u8 pad1fd4[0x4];
    NUVECLsw2 position; /* 0x06c */ // 0x1fd8
    NUVECLsw2 velocity; /* 0x078 */ // 0x1fe4
    u8 pad1ff0[0x18];
    NUVECLsw2 start_position; /* 0x09c */ // 0x2008
    u8 pad2014[0x634];
    PLAYERPACKETLsw2 player; /* 0x6dc */ // 0x2648
    u8 pad2cf4[0x1e0];
} GAMEOBJECTLsw2;

struct PLAYERPACKETLsw2;
extern struct nuvec_s v000;
void SnapCreaturePos(struct GameObject_s *, struct nuvec_s *, int, struct AIPATHINFO_s *, int);
typedef void (*SnapCreaturePos_fn)(GAMEOBJECTLsw2 *obj, NUVECLsw2 *position, int yrot, AIPATHINFOLsw2 *pathinfo, int on_surface);
void ResetPlayerMoves(struct GameObject_s *);
typedef void (*ResetPlayerMoves_fn)(GAMEOBJECTLsw2 *obj);
extern "C" int AIBigJumpToDestination(APIOBJECTLsw2 *apiobject, NUVECLsw2 *destination);
int StartBigJump(struct GameObject_s *, struct nuvec_s *, int, float, float, int, int);
typedef void (*StartBigJump_fn)(GAMEOBJECTLsw2 *, NUVECLsw2 *, int, float, float, int);

int AIBigJumpToDestination(APIOBJECTLsw2 *apiobject, NUVECLsw2 *destination) {
    GAMEOBJECTLsw2 *object = (GAMEOBJECTLsw2 *)apiobject;
    GAMEOBJECTLsw2 *owner;
    if (destination != NULL && object != NULL && object->objptr != NULL && object->dead == 0 &&
        object->objptr->player.character_context != 0x2c) {
        owner = object->objptr;
        if (owner->player.takeover_source != NULL) {
            ((SnapCreaturePos_fn)SnapCreaturePos)(owner, destination, 0, NULL, 0);
        } else if ((object->character_data->model_flags & 0x200000) == 0) {
            ((StartBigJump_fn)StartBigJump)(owner, destination, 0, 0.5f, 1.0f, 0);
        } else {
            object->start_position = *destination;
            object->position = *destination;
            object->velocity = (*(NUVECLsw2 *)&v000);
            ((ResetPlayerMoves_fn)ResetPlayerMoves)(owner);
            object->respawn_timer = 0.0f;
        }
    }
    return 1;
}

// from saga-pc legogame/gameai.cpp (GameAPIOBJECTFromObjID)
void *FUN_0049afb0(u8 id) {
    if (id < HIGHGAMEOBJECT) {
        Unk447c70Obj *object = &((Unk447c70Obj *)(struct Unk449f70Obj *)Obj)[id];
        u32 flags = object->flags;
        if ((flags & 1) == 0) {
            return NULL;
        }
        if ((flags & 0x2000) == 0 && object->reset_mode != 3) {
            return NULL;
        }
        if (object->dead != 0 && !(object->invulnerable_timer > 0.0f)) {
            return NULL;
        }
        return object;
    }
    return NULL;
}

struct GoalSpeedObj;

static f32 GetCharacterGoalSpeed(GoalSpeedObj *object);

void *FUN_0049afb0(u8 id);

struct GameObject_s;

struct AISYS_s;

struct GIZMO_s;

struct Unk449f70Inner {
    char pad0[0x13c];
    u8 f13c;
    char pad13d[0x1d8 - 0x13d];
    u16 f1d8;
};

struct Unk449f70Mid {
    char pad0[0x24];
    Unk449f70Inner *inner;
};

struct Unk449f70Obj {
    char pad0[0x54];
    Unk449f70Mid *mid;
    char pad58[0x1f8 - 0x58];
    u32 f1f8;
    u8 f1fc;
    char pad1fd[0x3c8 - 0x1fd];
    u8 f3c8;
    char pad3c9[0x1648 - 0x3c9];
};

static void AiApplyMask(AISYS_s *sys);

typedef struct AIPROCESSORGIZMO_s {
    u8 pad0[0x60];
    u32 b0 : 1;
    u32 disabled : 1; // 0x60 bit 1
} AIPROCESSORGIZMO;

static i32 AIProcessor_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return !((AIPROCESSORGIZMO *)gizmo->object)->disabled;
    }
    return 0;
}

extern i32 party_under_cover;

struct APICHARDATA_s {
    u8 pad0[4];
    u32 model_flags; // 0x04, 0x200 = goody, 4 = baddy
    u8 pad8[0x24 - 8];
    Unk_GameObject54_24 *character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 collision_radius; // 0x30
    u8 pad34[0x48 - 0x34];
};

struct APICHARSYS_s {
    u8 pad0[0x1c];
    i16 *playermodelids;      // 0x1c
    APICHARDATA_s *char_data; // 0x20
};

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);

extern i32 party_under_cover;

extern i32 party_under_cover;
