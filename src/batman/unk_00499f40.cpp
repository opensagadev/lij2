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

static i32 GameAIActionParseSpeed(char *str, u8 *out) {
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
static i32 GameAIActionParseSpeed(char *, u8 *);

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

static char SpecialRouteCharacterTypeID(char *name) {
    i32 skipped = 0;
    if (NuStrICmp(name, "Everyone") == 0) {
        return 0x40;
    }
    if (g_itemTable->items != NULL) {
        for (i32 suit = 0; suit < g_itemTable->count; ++suit) {
            if (NuStrICmp(name, g_itemTable->items[suit].name) == 0) {
                return (char)suit;
            }
        }
    }
    if (CurrentStoryCList != NULL) {
        i32 route = 0;
        while (CurrentStoryCList[route + skipped].model_id != -1 && route + skipped < 0x40) {
            if (IsSpecialRouteCharacterSkipped(((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name)) {
                ++skipped;
            } else {
                if (NuStrICmp(name, ((CharSysNameView *)apicharsys)->chars[CurrentStoryCList[route + skipped].model_id].name) == 0) {
                    return (char)(g_itemTable->count + route);
                }
                ++route;
            }
        }
    }
    return -1;
}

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

static f32 GetCharacterGoalSpeed(GoalSpeedObj *object) {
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
