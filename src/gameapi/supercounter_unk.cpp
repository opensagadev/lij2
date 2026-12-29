// from lb1 gameapi/supercounter_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <string.h>

typedef struct SUPERCOUNTER_PICKUP {
    u8 pad0[0x14];
    char name[8];   // 0x14
    char gizmo[16]; // 0x1c
    i16 level;      // 0x2c
    i16 character;  // 0x2e
    u8 at_object;   // 0x30
    i8 area;        // 0x31
    u8 pad32[2];
} SUPERCOUNTER_PICKUP;

typedef struct SUPERCOUNTER {
    SUPERCOUNTER_PICKUP pickups[25];
    u8 pad514[0x518 - 0x514];
    // 0x516
    u8 field_518;
    // 0x518
    u8 field_519;
    // 0x519
    u8 field_51a;
    u8 pad51b[0x8fc - 0x51b];
    u16 count;
    // 0x514
    u16 collected;
    u8 pad_end[0x8];
} SUPERCOUNTER;

struct AREADATA_s;
struct WORLDINFO_s;

struct SC_PICKUP {
    u8 pad00[0x14 - 0x0];
    char name[0x18];
    u8 pad2c[0x54 - 0x2c];
    i16 level_index;
    u8 pad_end[0x6];
};

struct SC_COUNTER {
    u8 pad00[0x8fc - 0x0];
    u16 pickup_count;
};

struct SC_WORLD {
    u8 pad00[0x128 - 0x0];
    i32 area_index;
};

struct SC_MINI {
    char name[8];
    u8 pad08[0x20 - 0x8];
    i16 level;
    u8 pad22[0x24 - 0x22];
};

struct SC_LEVELSAVE {
    char minikit_names[10][0x20];
    u8 minikit_count;
    u8 pad_end[0xb];
};

SC_MINI g_unk00ad10e0[10];

extern SC_LEVELSAVE *g_unk00aca8fc;

struct SC_AREA {
    u8 pad00[0xcb - 0x0];
    u8 super_counter_count;
    SC_COUNTER *super_counters;
};

struct SC_WORLD2 {
    u8 pad00[0x124 - 0x0];
    i32 level_idx;
    u8 pad128[0x134 - 0x128];
    SC_AREA *area;
};

struct SCElem51c {
    char pad0[0x516];
    u16 f516;
    char pad518[0x51c - 0x518];
};

struct SCArea {
    char pad0[0x87];
    u8 count;
    SCElem51c *elems;
    char pad8c[0xbc - 0x8c];
};

extern AREADATA_s *ADataList;
struct Unk652680Gizmo;
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);

struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flag);

struct SCInitItem {
    Unk652680Gizmo *gizmo;
    Unk652680Gizmo *other;
    i32 special[3];
    char name[8];
    u8 pad1c[0x34 - 0x1c];
    char other_name[0x14];
    u8 pad48[0x58 - 0x48];
    u8 is_special;
};

struct SCInitCounter {
    SCInitItem items[25];
    u16 count;
    u8 pad900[0x8];
};

struct SCInitArea {
    u8 pad00[0xcb - 0x0];
    u8 count;
    SCInitCounter *counters;
};

struct SCInitWorld {
    u8 pad00[0x134 - 0x0];
    SCInitArea *area;
    u8 pad138[0x184 - 0x138];
    void *scene;
    u8 pad188[0x354 - 0x188];
    void *gizmo_sys;
    u8 pad358[0x2b10 - 0x358];
};

void SuperCounters_FixUpGizmos(u8 *wp) {
    SCInitWorld *world = (SCInitWorld *)wp;
    if (world->area == NULL || world->area->counters == NULL) {
        return;
    }
    for (i32 counter_index = 0; counter_index < world->area->count; ++counter_index) {
        SCInitItem *pickup = world->area->counters[counter_index].items;
        for (i32 index = 0; index < world->area->counters[counter_index].count; ++index, ++pickup) {
            pickup->gizmo = (Unk652680Gizmo *)GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys, -1, pickup->name);
            pickup->other = NULL;
            memset(&pickup->special, 0, sizeof(pickup->special));
            if (pickup->other_name[0] != '\0') {
                if (pickup->is_special == 0) {
                    pickup->other = (Unk652680Gizmo *)GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys, -1, pickup->other_name);
                } else {
                    NuSpecialFind((nugscn_s *)world->scene, (nuhspecial_s *)&pickup->special, pickup->other_name, 1);
                }
            }
        }
    }
}

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "gamecamera_unk.h"
struct nuvec_s;
struct GIZMOSYS_s;
struct GIZMO_s;
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, u8 red, u8 green, u8 blue, f32 scale);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// from lij1 legoapi/areas.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
struct bolt_s;

typedef struct nuvec_sLij1 {
    u8 pad00[0xc];
} NUVECLij1;

float NuVecDistSqr(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef f32 (*NuVecDistSqr_fn)(NUVECLij1 *v0, NUVECLij1 *v1, NUVECLij1 *delta);
struct WORLDINFO_s;
struct gameobject_s;
typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVECLij1 *points, i32 mode, f32 radius,
                                 NUVECLij1 *minimum, NUVECLij1 *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

typedef struct gizmosys_s {
    u8 pad00[0xc];
} GIZMOSYS;

extern "C" struct nuvec_sLij1 *GizmoGetPos(struct gizmosys_s *gizmo_sys, void *gizmo);
struct area_data_s;
struct gizmosys_s;

typedef struct WORLDINFO_s {
    u8 pad00[0x120];
    i32 level_idx; // 0x120
    u8 pad124[0xc];
    struct area_data_s *area; // 0x130
    u8 pad134[0x29a4];
    struct gizmosys_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x2854];
} WORLDINFO;

struct nuvec_sLij1;
typedef struct area_supercounter_s AREA_SUPERCOUNTER;

typedef struct area_supercounter_pickup_s {
    // size 0x34
    void *gizmo;
    void *position_gizmo; // 0x4
    u8 pad08[0x24];
    i16 level_index; // 0x2c
    u8 pad2e[0x6];
} AREA_SUPERCOUNTER_PICKUP;

struct area_supercounter_s {
    // size 0x210
    AREA_SUPERCOUNTER_PICKUP pickups[10];
    u8 pad208[0x6f4];
    u16 pickup_count; // 0x8fc
    u8 pad8fe[0xa];
};

extern "C" struct area_supercounter_s *SuperCounters_FindPickup(struct WORLDINFO_s *arg0, void *arg1, struct nuvec_sLij1 *arg2, void *arg3);

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVECLij1 position; // 0x5c
    u8 pad68[0x1548];
} GAMEOBJECT;

struct area_supercounter_s;

typedef struct area_data_s {
    u8 pad00[0x80];
    u8 index; // 0x80
    u8 pad81[0x2];
    u8 super_counter_count; // 0x83
    u8 pad84[0x48];
    struct area_supercounter_s *super_counters; // 0xcc
    u8 padd0[0x24];
} AREA_DATA;

extern "C" AREA_SUPERCOUNTER *SuperCounters_FindPickup(WORLDINFO *world, void *gizmo, NUVECLij1 *position, void *output_pointer) {
    AREA_SUPERCOUNTER_PICKUP **output = (AREA_SUPERCOUNTER_PICKUP **)output_pointer;
    if (world->area != NULL && world->area->super_counters != NULL) {
        AREA_SUPERCOUNTER *counter = world->area->super_counters;
        f32 closest = 1000000000.0f;
        AREA_SUPERCOUNTER *found_counter = NULL;
        AREA_SUPERCOUNTER_PICKUP *found_pickup = NULL;
        for (i32 counter_index = 0; counter_index < world->area->super_counter_count; ++counter_index, ++counter) {
            AREA_SUPERCOUNTER_PICKUP *pickup = counter->pickups;
            for (i32 index = 0; index < counter->pickup_count; ++index, ++pickup) {
                if (pickup->level_index == world->level_idx && pickup->gizmo == gizmo) {
                    if (pickup->position_gizmo == NULL) {
                        if (output != NULL) {
                            *output = pickup;
                        }
                        return counter;
                    }
                    NUVECLij1 *draw_position = GizmoGetPos(world->gizmo_sys, pickup->position_gizmo);
                    if (draw_position != NULL) {
                        f32 distance = ((NuVecDistSqr_fn)NuVecDistSqr)(position, draw_position, NULL);
                        if (distance < closest) {
                            closest = distance;
                            found_counter = counter;
                            found_pickup = pickup;
                        }
                    }
                }
            }
        }
        if (output != NULL) {
            *output = found_pickup;
        }
        return found_counter;
    }
    if (output != NULL) {
        *output = NULL;
    }
    return NULL;
}

SC_COUNTER *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world_, SC_PICKUP **pickup_out) {
    SC_WORLD2 *world = (SC_WORLD2 *)world_;
    if (world != NULL && world->area != NULL && world->area->super_counters != NULL) {
        SC_COUNTER *counter = world->area->super_counters;
        for (i32 counter_index = 0; counter_index < world->area->super_counter_count;
             ++counter_index, counter = (SC_COUNTER *)((u8 *)counter + 0x908)) {
            SC_PICKUP *pickup = (SC_PICKUP *)counter;
            for (i32 pickup_index = 0; pickup_index < counter->pickup_count; ++pickup_index, ++pickup) {
                if (pickup->level_index == world->level_idx && NuStrICmp(pickup->name, name) == 0) {
                    if (pickup_out != NULL) {
                        *pickup_out = pickup;
                    }
                    return counter;
                }
            }
        }
    }

    if (pickup_out != NULL) {
        *pickup_out = NULL;
    }
    return NULL;
}

i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter_, WORLDINFO_s *world_) {
    SC_COUNTER *counter = (SC_COUNTER *)counter_;
    SC_WORLD *world = (SC_WORLD *)world_;
    SC_PICKUP *pickup = (SC_PICKUP *)counter;
    i32 index;
    i32 saved;
    SC_LEVELSAVE *save;
    for (index = 0; index < counter->pickup_count; ++index, ++pickup) {
        if (world->area_index != -1) {
            for (saved = 0; saved < g_unk00aca428; ++saved) {
                if (g_unk00ad10e0[saved].level == pickup->level_index && NuStrICmp(g_unk00ad10e0[saved].name, pickup->name) == 0) {
                    return 1;
                }
            }
        }
        if (g_unk00aca8fc != NULL) {
            save = &g_unk00aca8fc[pickup->level_index];
            for (saved = 0; saved < save->minikit_count; ++saved) {
                if (NuStrICmp(save->minikit_names[saved], pickup->name) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct Item0090cdc0 {
    u8 pad00[0x903 - 0x0];
    u8 flags;
    u8 pad_end[0x4];
};

struct Counter0090cdc0 {
    u8 pad00[0xcb - 0x0];
    u8 count;
    Item0090cdc0 *items;
};

struct Owner0090cdc0 {
    u8 pad00[0x134 - 0x0];
    Counter0090cdc0 *counter;
};

void SuperCounters_ResetProcessed(Owner0090cdc0 *o) {
    int i;
    if (o->counter && o->counter->items) {
        for (i = 0; i < o->counter->count; i++) {
            o->counter->items[i].flags &= 0xfd;
        }
    }
}

struct Unk00653000Entry {
    u8 pad00[0x59 - 0x0];
    signed char id;
    u8 pad_end[0x2];
};

void SuperCounters_SetFromSave(char *obj, u16 *mask, i32 n) {
    if (obj != NULL && mask != NULL && n >= 1 && n > 0) {
        u16 *p = (u16 *)(obj + 0x8fe);
        i32 r = n;
        do {
            if (mask[2] & 1) {
                p[0] = p[-1];
            } else {
                p[0] = 0;
                for (u32 k = 0; (i32)k < 25; k += 5) {
                    if (mask[k >> 4] & (1 << (k & 15))) {
                        p[0]++;
                    }
                    if (mask[(k + 1) >> 4] & (1 << ((k + 1) & 15))) {
                        p[0]++;
                    }
                    if (mask[(k + 2) >> 4] & (1 << ((k + 2) & 15))) {
                        p[0]++;
                    }
                    if (mask[(k + 3) >> 4] & (1 << ((k + 3) & 15))) {
                        p[0]++;
                    }
                    if (mask[(k + 4) >> 4] & (1 << ((k + 4) & 15))) {
                        p[0]++;
                    }
                }
                if (p[0] > p[-1]) {
                    p[0] = p[-1];
                }
            }
            p = (u16 *)((char *)p + 0x908);
            mask += 4;
        } while (--r != 0);
    }
}

i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, char *base, char *mask, i32 count) {
    if (pos == NULL || id1 == -1 || id3 == -1 || base == NULL || mask == NULL || count < 1) {
        return 0;
    }
    for (i32 k = 0; k < count; k++, base += 0x908, mask += 8) {
        if (*(u16 *)(base + 0x8fe) < *(u16 *)(base + 0x8fc)) {
            for (i32 i = 0; i < *(u16 *)(base + 0x8fc); i++) {
                if (*(i16 *)(base + 0x56 + i * 0x5c) == id1 && *(i16 *)(base + 0x54 + i * 0x5c) == id3) {
                    u16 *m = (u16 *)mask;
                    if (m == NULL || !(m[i / 16] & (1 << (i % 16)))) {
                        *(u16 *)(base + 0x8fe) = *(u16 *)(base + 0x8fe) + 1;
                        m[i / 16] |= (u16)(1 << (i % 16));
                        if (*(u16 *)(base + 0x8fe) >= *(u16 *)(base + 0x8fc)) {
                            *(u16 *)(base + 0x8fe) = *(u16 *)(base + 0x8fc);
                            mask[4] |= 1;
                        }
                        AddGameMsgCount(pos, *(u16 *)(base + 0x8fe), *(u16 *)(base + 0x8fc), *(u8 *)(base + 0x900), *(u8 *)(base + 0x901),
                                        *(u8 *)(base + 0x902), 0.75f);
                        GameAudio_PlaySfx(0x7e, NULL, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

i32 SuperCounter_AreaStatus(i32 id, SUPERCOUNTER *obj, u16 *mask) {
    if (id != -1 && obj != NULL) {
        Unk00653000Entry *e = (Unk00653000Entry *)obj;
        for (i32 i = 0; i < (i32)obj->count; i++, e++) {
            if (e->id == id) {
                if (mask != NULL && (mask[i / 16] & (1 << (i % 16)))) {
                    return 3;
                }
                return 1;
            }
        }
    }
    return 0;
}

i32 SuperCounter_AreaCheck(nuvec_s *pos, i32 id, char *base, char *mask, i32 count) {
    if (pos == NULL || id == -1 || base == NULL || mask == NULL || count < 1) {
        return 0;
    }
    {
        for (i32 k = 0; k < count; k++, base += 0x908, mask += 8) {
            for (i32 i = 0; i < *(u16 *)(base + 0x8fc); i++) {
                if (*(i8 *)(base + 0x59 + i * 0x5c) == id) {
                    u16 *m = (u16 *)mask;
                    if (m != NULL && (m[i / 16] & (1 << (i % 16)))) {
                        return 1;
                    }
                    if (*(u16 *)(base + 0x8fe) < *(u16 *)(base + 0x8fc)) {
                        *(u16 *)(base + 0x8fe) = *(u16 *)(base + 0x8fe) + 1;
                        m[i / 16] |= (u16)(1 << (i % 16));
                        if (*(u16 *)(base + 0x8fe) >= *(u16 *)(base + 0x8fc)) {
                            *(u16 *)(base + 0x8fe) = *(u16 *)(base + 0x8fc);
                            mask[4] |= 1;
                        }
                        AddGameMsgCount(pos, *(u16 *)(base + 0x8fe), *(u16 *)(base + 0x8fc), *(u8 *)(base + 0x900), *(u8 *)(base + 0x901),
                                        *(u8 *)(base + 0x902), 0.75f);
                        GameAudio_PlaySfx(0x7e, NULL, 0, 0);
                        return 2;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct SUPERCOUNTERSAVE {
    u16 data[4];
};

void SuperCounters_CompleteAll(SUPERCOUNTER *counters, SUPERCOUNTERSAVE *save, i32 count) {
    if (counters == NULL || save == NULL || count < 1) {
        return;
    }
    for (i32 i = 0; i < count; i++, counters++, save++) {
        counters->collected = counters->count;
        *(u8 *)&save->data[2] |= 1;
        *(i32 *)save->data = -1;
    }
}

struct SCMsg {
    u8 pad00[0x28 - 0x0];
    f32 f28;
    u8 pad2c[0x34 - 0x2c];
    u8 b2c;
    u8 b2d;
    u8 pad36[0x3c - 0x36];
    u8 b34;
    u8 pad3d[0x3e - 0x3d];
    u16 f36;
};

struct GIZAIMESSAGE_s *CheckGizAIMessage(struct GIZAIMESSAGESYS_s *sys, char const *name, struct GIZAIMESSAGE_s *message);

struct GIZAIMESSAGESYS_s;
extern GIZAIMESSAGESYS_s *gizaimessagesys;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

void SuperCounter_CreateAIMessages(i32 area, i32 level, u8 *counter, u16 *save, i32 n) {
    char buf[0x40];
    if (level != -1 && counter != 0 && save != 0 && n >= 1) {
        for (i32 k = 0; k < n; k++) {
            u8 *c = counter + k * 0x908;
            i32 found = 0;
            i32 i = 0;
            if (*(u16 *)(c + 0x8fc) > 0) {
                u8 *p = c + 0x2e;
                do {
                    if (area != -1) {
                        for (i32 j = 0; j < *((u8 *)((SCArea *)ADataList) + area * 0x828 + 0xc9) && found == 0; j++) {
                            if (((i16 *)((u8 *)((SCArea *)ADataList) + 0x60))[area * 0x414 + j] == *(i16 *)(p - 2)) {
                                found = 1;
                            }
                        }
                    }
                    i16 id = *(i16 *)p;
                    if (id != -1 && (found != 0 || *(i16 *)(p - 2) == level)) {
                        f32 f = 0.0f;
                        if (save != 0) {
                            if ((1 << (i % 16)) & save[i / 16]) {
                                f = 1.0f;
                            }
                        }
                        NuSPrintf(buf, "supercount_%s", *(char **)((char *)CDataList + (i16)id * 0x48 + 0x18));
                        if (NuStrLen(buf) + 5 >= 0x20) {
                            buf[26] = 0;
                        }
                        SCMsg *m = (SCMsg *)CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys, buf, 0);
                        if (m != 0) {
                            m->f36 |= 1;
                            m->f28 = f;
                            m->b2c = 0;
                            m->b2d = 1;
                            m->b34 = 2;
                        }
                    }
                    i++;
                    p += 0x5c;
                } while (i < *(u16 *)(c + 0x8fc));
            }
            save += 3;
        }
    }
}
