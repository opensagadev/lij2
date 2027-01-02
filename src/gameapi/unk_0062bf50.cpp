// from lb1 gameapi/unk_0062bf50.cpp

#include "../batman/pcsettings_unk.h"
#include <xmmintrin.h>
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "timer_unk.h"
typedef struct MISSIONDATA_s MISSIONDATA;

typedef struct MISSIONSYS_s {
    int unk0;
    // 0x00
    MISSIONDATA *mission;
    // 0x04
    unsigned char timer[0x1d - 8];
    u8 pad1d[0x21 - 0x1d];
    // 0x08 TIMER_s
    unsigned char active;
    // 0x1d
    unsigned char flags;
    // 0x1e (bit 0 = pickups, saga-pc missions.h)
    unsigned char party_count;
    // 0x1f
    i16 party[1]; // 0x20 characters required
} MISSIONSYS;

struct Unk0062c340Entry {
    i32 a;
    i32 b;
    char *name;
};

struct MISSIONDATA_s { // saga-pc legoapi/world/mission.h
    i16 find_character;
};

extern Unk0062c340Entry g_unk0062c340Table[39];

MISSIONSYS *MissionSys = 0;

struct Unk008b0440 {
    char pad0[0xc];
    i32 c;
    i32 d;
    f32 f14;
    f32 f18;
    f32 f1c;
    char pad20[4];
    f32 f24;
};

void Unk0062bf20_Init(Unk008b0440 *p) {
    p->f14 = 0.0f;
    p->f18 = 0.0f;
    p->c = 0;
    p->f24 = 0.0f;
    p->d = 0;
    p->f1c = 0.2f;
}

struct TIMER_s;
void ResetTimer(TIMER_s *timer, float time);

struct Unk_0062c5b0Entry {
    i32 v[3];
};

struct Unk0062c340Entry;

struct Unk0062c0f0Target {
    u8 pad00[0x15c - 0x0];
    u32 flags;
};

struct Unk0062c0f0Obj {
    u8 pad00[0x9d4 - 0x0];
    Unk0062c0f0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 pad9e8[0x9ec - 0x9e8];
    f32 fb7c;
    u8 pad9f0[0x9f2 - 0x9f0];
    u8 index;
    u8 pad9f4[0xb84 - 0x9f4];
};

struct Unk0062bf60Target {
    u8 pad00[0x4c - 0x0];
    u32 flags;
    u8 pad50[0x6e - 0x50];
    u8 b257;
    u8 pad6f[0x1e50 - 0x6f];
    f32 f1544;
};

struct Unk0062bf60Obj {
    u8 pad00[0x9d4 - 0x0];
    Unk0062bf60Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 pad9e8[0x9ec - 0x9e8];
    f32 fb7c;
    u8 pad9f0[0x9f2 - 0x9f0];
    u8 index;
    u8 pad9f4[0xb84 - 0x9f4];
};

struct MoveGlowTarget *FUN_008b0480(struct MoveObj *object) {
    Unk0062bf60Obj *o = (Unk0062bf60Obj *)object;
    Unk0062bf60Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 1) {
        if ((t->flags & 1) && (t->flags & 0x2000) && t->b257 == 0 && !(t->f1544 > 0.0f)) {
            return (struct MoveGlowTarget *)t;
        }
        o->fb6c = 0.0f;
        o->target = 0;
        o->fb70 = 0.0f;
        o->fb68 = 0;
        o->fb7c = 0.0f;
        o->fb74 = 0.2f;
    }
    return 0;
}

Unk0062c0f0Target *FUN_008b0500(Unk0062c0f0Obj *o) {
    Unk0062c0f0Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 4) {
        u32 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk0062c540Target {
    char pad0[0x4e];
    u8 f4e;
    char pad4f[0x89 - 0x4f];
    u8 f89;
    char pad8a[0xb0 - 0x8a];
    u8 flags;
};

struct Unk0062c540Obj {
    u8 pad00[0x9d4 - 0x0];
    Unk0062c540Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 pad9e8[0x9ec - 0x9e8];
    f32 fb7c;
    u8 pad9f0[0x9f2 - 0x9f0];
    u8 index;
    u8 pad9f4[0xb84 - 0x9f4];
};

struct Unk0062c1d0Target {
    u8 pad00[0x7f - 0x0];
    u8 flags;
};

struct Unk0062c1d0Obj {
    u8 pad00[0x9d4 - 0x0];
    Unk0062c1d0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 pad9e8[0x9ec - 0x9e8];
    f32 fb7c;
    u8 pad9f0[0x9f2 - 0x9f0];
    u8 index;
    u8 pad9f4[0xb84 - 0x9f4];
};

Unk0062c1d0Target *FUN_008b0650(Unk0062c1d0Obj *o) {
    Unk0062c1d0Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 10) {
        u8 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0 || (f & 0xc) != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk0062c450Target {
    u8 pad00[0x64 - 0x0];
    u16 flags;
};

struct Unk0062c450Obj {
    u8 pad00[0x9d4 - 0x0];
    Unk0062c450Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 pad9e8[0x9ec - 0x9e8];
    f32 fb7c;
    u8 pad9f0[0x9f2 - 0x9f0];
    u8 index;
    u8 pad9f4[0xb84 - 0x9f4];
};

struct GameObject_s;

Unk0062c450Target *FUN_008b0730(Unk0062c450Obj *o) {
    Unk0062c450Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0xf) {
        u16 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0 || (f & 4) != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

struct Unk0062c4c0Target;

struct GizmoSpellIt;

struct GizmoSpellItManager {
    i32 FUN_00884b90(GizmoSpellIt *gizmo);
};

struct SpellTargetIndy {
    u8 pad00[0x4e];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0xe0 - 0x50];
    i32 state; // 0xe0
};

struct SpellObjIndy {
    u8 pad00[0x4c];
    u32 flags; // 0x4c
    u8 pad50[0x6e - 0x50];
    u8 dead; // 0x6e
    u8 pad6f[0x830 - 0x6f];
    void *context_object; // 0x830
    u8 pad834[0x854 - 0x834];
    i16 context; // 0x854
    u8 pad856[0x9d4 - 0x856];
    SpellTargetIndy *target; // 0x9d4
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 pad9e8[0x9ec - 0x9e8];
    f32 fb7c;
    u8 pad9f0[0x9f2 - 0x9f0];
    u8 index; // 0x9f2
    u8 pad9f3[0x1e50 - 0x9f3];
    f32 health; // 0x1e50
};

struct SpellWorldIndy {
    u8 pad000[0x354];
    void *gizmos; // 0x354
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i32 g_unk00ecb6c0;
extern i32 g_unk00ec6e64;
extern i32 g_unk00ec6e68; // the context SpellIt
extern i32 g_unk01056ac0;
extern GameObject_s *Player[];
void *FUN_007ddc00(void *gizmos, i32 type);

extern i32 g_unk01056ac0;

extern struct Unk0062c340Entry g_unk0062c340Table[];

struct Unk0062c240Target {
    u8 pad00[0x4e];
    u16 flags; // 0x4e
    u8 pad50[0xb0];
    u8 f71; // 0x100
    u8 pad101[0x3];
};

struct Unk0062c240Obj {
    u8 pad00[0x9d4];
    Unk0062c240Target *target; // 0x9d4
    i32 fb68;                  // 0x9d8
    f32 fb6c;                  // 0x9dc
    f32 fb70;                  // 0x9e0
    f32 fb74;                  // 0x9e4
    u8 pad9e8[0x4];
    f32 fb7c; // 0x9ec
    u8 pad9f0[0x2];
    u8 index; // 0x9f2
    u8 pad9f3;
};

struct Unk0062c240Player {
    u8 pad00[0x4c];
    u32 flags; // 0x4c
    u8 pad50[0x1e];
    u8 b257; // 0x6e
    u8 pad6f[0x7c1];
    Unk0062c240Target *p9bc; // 0x830
    u8 pad834[0x1b];
    i8 b9db; // 0x84f
    u8 pad850[0x1600];
    f32 f1544; // 0x1e50
    u8 pad1e54[0x18c];
};

extern i32 g_unk00ec6e64;
extern struct GameObject_s *Player[];

struct GIZBUILDIT_s *FUN_008b09b0(Unk0062c240Obj *o) {
    if (o->target && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 11) {
        Unk0062c240Target *r = o->target;
        if ((r->flags & 1) && (r->flags & 2) && r->f71 == 0) {
            i32 b = g_unk00ec6e64;
            if (b != -1) {
                i32 n = g_unk01056ac0;
                for (i32 i = 0; i < n; i++) {
                    Unk0062c240Player *p = (Unk0062c240Player *)Player[i];
                    if (p != 0 && (p->flags & 1) && (p->flags & 0x2000) && p->b257 == 0 && !(p->f1544 > 0.0f) && p->b9db == b &&
                        p->p9bc == r) {
                        r = 0;
                        break;
                    }
                }
            }
            return (struct GIZBUILDIT_s *)r;
        }
        o->target = 0;
        o->fb6c = 0.0f;
        o->fb68 = 0;
        o->fb70 = 0.0f;
        o->fb7c = 0.0f;
        o->fb74 = 0.2f;
    }
    return 0;
}

// The spell a character can cast, unless somebody casts it already.
SpellTargetIndy *FUN_008b0ab0(SpellObjIndy *o) {
    if (o->target != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0xc) {
        SpellTargetIndy *t = o->target;
        if (WORLD != 0) {
            GizmoSpellItManager *manager = (GizmoSpellItManager *)FUN_007ddc00(((SpellWorldIndy *)WORLD)->gizmos, g_unk00ecb6c0);
            if (manager != 0 && manager->FUN_00884b90((GizmoSpellIt *)t)) {
                if (!t->visible || !t->active || t->state == 3) {
                    o->fb68 = 0;
                    o->fb6c = 0.0f;
                    o->fb70 = 0.0f;
                    o->fb7c = 0.0f;
                    o->fb74 = 0.2f;
                } else {
                    if (g_unk00ec6e64 != -1) {
                        for (i32 i = 0; i < g_unk01056ac0; i++) {
                            SpellObjIndy *other = (SpellObjIndy *)Player[i];
                            if (other != 0 && (other->flags & 1) != 0 && (other->flags & 0x2000) != 0 && other->dead == 0 &&
                                !(other->health > 0.0f) && other->context == g_unk00ec6e68 && other->context_object == t) {
                                t = 0;
                                break;
                            }
                        }
                    }
                    return t;
                }
            }
        }
        o->target = 0;
    }
    return 0;
}

struct Unk0062c4c0Target {
    char pad0[0x8b];
    u8 flags;
};

struct Unk0062c4c0Obj {
    u8 pad00[0x9d4 - 0x0];
    Unk0062c4c0Target *target;
    i32 fb68;
    f32 fb6c;
    f32 fb70;
    f32 fb74;
    u8 pad9e8[0x9ec - 0x9e8];
    f32 fb7c;
    u8 pad9f0[0x9f2 - 0x9f0];
    u8 index;
    u8 pad9f4[0xb84 - 0x9f4];
};

i32 Unk5a7b30(struct Unk5a7b30Obj *obj);

struct EatTargetIndy {
    i32 FUN_007b5c90();
};

Unk0062c4c0Target *FUN_008b0e60(Unk0062c4c0Obj *o) {
    Unk0062c4c0Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0x10) {
        u16 f = *(u16 *)((u8 *)t + 0x4e);
        if ((f & 2) == 0 || (f & 1) == 0 || ((EatTargetIndy *)t)->FUN_007b5c90() == 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

// from lij1 gameapi/unk_00609630.cpp

struct Unk0062c340EntryLb1 {
    u8 pad00[0xc];
};

extern struct Unk0062c340Entry g_unk0062c340Table[];

struct Unk00609780Target {
    u8 pad00[0x148];
    u32 flags; // 0x148
};

struct Unk00609780Obj {
    u8 pad00[0x9d4];
    Unk00609780Target *target; // 0x9d4
    i32 fb68;                  // 0x9d8
    f32 fb6c;                  // 0x9dc
    f32 fb70;                  // 0x9e0
    f32 fb74;                  // 0x9e4
    u8 pad9e8[0x4];
    f32 fb7c; // 0x9ec
    u8 pad9f0[0x2];
    u8 index; // 0x9f2
    u8 pad9f3[0x179];
};

struct GizmoMagic *FUN_008b0ee0(struct GameObject_s *o_) {
    Unk00609780Obj *o = (Unk00609780Obj *)o_;
    Unk00609780Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 4) {
        u32 f = t->flags;
        if ((f & 1) == 0 || (f & 2) == 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return (struct GizmoMagic *)(0);
        }
        return (struct GizmoMagic *)(t);
    }
    return (struct GizmoMagic *)(0);
}

Unk0062c540Target *FUN_008b0f50(Unk0062c540Obj *o) {
    Unk0062c540Target *t = o->target;
    if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0x11) {
        if ((t->f4e & 2) == 0 || (t->f89 & 1) != 0) {
            o->target = 0;
            o->fb6c = 0.0f;
            o->fb68 = 0;
            o->fb70 = 0.0f;
            o->fb7c = 0.0f;
            o->fb74 = 0.2f;
            return 0;
        }
        return t;
    }
    return 0;
}

PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);

extern "C" i32 TerrainPlatId(void);

static int FUN_0062c690(int target, int idx, char *obj) {
    f32 scale = 1.0f;
    i32 plat = -1;
    char *t = (char *)target;
    nuvec_s *p = 0;
    switch (((Unk_0062c5b0Entry *)g_unk0062c340Table)[idx].v[0]) {
        case 1:
            if (t == 0) {
                return 1;
            }
            p = (nuvec_s *)(t + 0x80);
            break;
        case 2:
            if (t == 0) {
                return 1;
            }
            if (*(u8 *)(t + 0x123) & 1) {
                return 1;
            }
            plat = *(i16 *)(t + 0x10e);
            p = (nuvec_s *)(t + 0x58);
            {
                char *item = *(char **)(t + 0xb0);
                if (item != 0) {
                    u8 ix = *(u8 *)(item + 0x106);
                    if (ix != 0xff) {
                        char *type = (char *)PlayerItemType_FindFromIx((i8)ix);
                        if (type != 0 && (*(u64 *)(type + 0x30) & 0x80)) {
                            scale = 0.8f;
                        }
                    }
                }
            }
            break;
        case 3:
            if (t == 0) {
                return 1;
            }
            p = (nuvec_s *)(t + 0x10);
            break;
        case 4:
            if (t == 0) {
                return 1;
            }
            p = (nuvec_s *)(t + 0x30);
            break;
        default:
            return 1;
    }
    if (p == 0) {
        return 1;
    }
    nuvec_s a;
    nuvec_s d;
    a.x = *(f32 *)(obj + 0x80);
    a.y = (*(f32 *)(obj + 0x194) + *(f32 *)(obj + 0x84)) * 0.5;
    a.z = *(f32 *)(obj + 0x88);
    NuVecSub(&d, p, &a);
    if (scale < 1.0f) {
        NuVecScale(&d, &d, scale);
    }
    if (NewRayCastScaleYMask(&a, &d, 0.0f, 1.0f, 0, 0x1f) == 0) {
        return 1;
    }
    if (plat == -1 || TerrainPlatId() != plat) {
        return 0;
    }
    return 1;
}

void FUN_008b1680(char *obj, int a, int b) {
    if (a != 0 && *(int *)(obj + 0x9d8) == 0) {
        if ((((Unk_0062c5b0Entry *)g_unk0062c340Table)[b].v[1] & 16) && *(unsigned char *)(obj + 0x6c) != 0xff) {
            if (FUN_0062c690(a, b, obj) == 0) {
                return;
            }
        }
        *(int *)(obj + 0x9d8) = a;
        *(char *)(obj + 0x9f3) = (char)b;
    }
}

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
    NUVEC position;                          // 0x00
    u16 x_rotation;                          // 0x0c
    u16 z_rotation;                          // 0x0e
    f32 opacity;                             // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

// from saga-pc legoapi/charshadows.cpp
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet) {
    packet->shadows[0].position.y = 2000000.0f;
    packet->shadows[1].position.y = 2000000.0f;
    packet->shadows[2].position.y = 2000000.0f;
    packet->shadows[3].position.y = 2000000.0f;
    packet->shadows[4].position.y = 2000000.0f;
}

struct GameObject_s;

// from saga-pc legoapi/charshadows.cpp
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
struct numtx_sTcs;
struct gameobject_s;
struct CHARACTER_MODEL_LAYERS;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_sTcs { // size 0x40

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
} NUMTXTcs;

struct NUVEC4;

typedef struct terrain_layer_s {
    u8 pad00[0x4];
    u32 flags; // 0x4
    u8 pad08[0x4];
} TERRAIN_LAYER;

extern "C" f32 EShadY;
extern "C" TERRAIN_LAYER TerLayer[17];
extern "C" void CharShadows_Update(void);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define APIOBJECT_FLAG_IN_USE 0x1
#define APIOBJECT_FLAG_CHARACTER 0x1000

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0x14];
    void *points_of_interest[16]; // 0x14
} CHARACTER_MODEL_LAYERS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    // size 0x788
    CHARACTER_SHADOW_PACKET shadows;
    u8 pad64[0x8d];
    i8 character_context; // 0xf1
    u8 padf2[0x6];

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x0f8
            i8 context_variant_bits; // 0x0f9
            u8 jump_flags;           // 0x0fa
            u8 unknown_7bf[0x1];     // 0x0fb
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x0f8:0
            u32 r2q5_zapped : 1;          // 0x0f8:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x0f8:9
            u32 teleport_reverse : 1;     // 0x0f8:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x0f8:11
            u32 context_invulnerable : 1; // 0x0f8:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x0f8:18
        };
    }; // 0x0f8

    u8 padfc[0x44];
    NUMTXTcs locator_matrices[16]; // 0x140
    u8 pad540[0x21c];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    union { // size 0x4
        u32 flags_e24;

        struct {                                                                            // size 0x4
            u32 : 3;                                                                        // 0x760:0
            u32 origin_hold : 1; /* tightrope: hold position taken from the model origin */ // 0x760:3
            u32 : 12;                                                                       // 0x760:4
            u32 hit_side : 3; /* 3 = hit from behind, 4 = from the front */                 // 0x760:16
            u32 : 13;                                                                       // 0x760:19
        };

        struct {                      // size 0x4
            u32 : 3;                  // 0x760:0
            u32 locators_updated : 1; // 0x760:3 (DrawGameObjects: the drawn model's locators are current)
        };
    }; // 0x760

    u8 pad764[0x24];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x50];
    CHARACTER_MODEL_LAYERS *character_model; // 0x50
    struct characterdata_s *character_data;  // 0x54
    u8 pad58[0x4];
    NUVEC position; // 0x5c
    u8 pad68[0x44];
    f32 collision_radius; // 0xac
    u8 padb0[0x148];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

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

    u8 pad200[0x1c];
    f32 floor_height; // 0x21c
    u8 pad220[0x68];
    u8 model_draw_result; // 0x288
    u8 pad289[0x2];
    u8 dead; // 0x28b
    u8 pad28c[0x438];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0xa0];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 padef8[0x128];
    f32 shadow_opacity; // 0x1020
    f32 shadow_radius;  // 0x1024
    u8 pad1028[0x32];
    u16 shadow_joint_mask; // 0x105a
    u8 pad105c[0x1d];
    u8 use_model_origin; // 0x1079
    u8 pad107a[0x5e];
} GAMEOBJECT;

typedef struct CHARACTER_CONTEXT_INFO_s {
    u8 pad00[0x8];

    union { // size 0x8
        u64 flags;

        struct {                          // size 0x8
            u64 : 15;                     // 0x8:0
            u64 cannot_be_targeted : 1;   // 0x8:15
            u64 : 10;                     // 0x8:16
            u64 always_invulnerable : 1;  // 0x8:26
            u64 variant_invulnerable : 1; // 0x8:27
            u64 : 36;                     // 0x8:28
        };
    }; // 0x8
} CHARACTER_CONTEXT_INFO;

extern struct CHARCONTEXTINFO_s *CInfo;
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x8c];
    f32 shadow_radius; // 0x8c
    u8 pad90[0x60];
    u16 shadow_locators; // 0xf0
    u8 padf2[0x2e];
} PLAYERCHARACTERCONFIG;

#define CHARACTER_MODEL_COMPLEX_SHADOW 0x10000

typedef struct characterdata_s {
    u8 pad00[0x10];
    u32 model_flags; // 0x10
    u8 pad14[0x18];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0x4];
    f32 collision_radius; // 0x34
    u8 pad38[0xc];
    u8 flags; // 0x44
    u8 pad45[0x7];
} CHARACTERDATA;

float GameShadow(struct GameObject_s *, struct nuvec_s *, float, int);
typedef f32 (*GameShadow_fn)(GAMEOBJECT *object, NUVEC *position, f32 probe, i32 mask);
void FindAnglesZX(NUVEC *, u16 *, u16 *);
extern "C" i32 EShadowInfo(void);
extern "C" GAMEOBJECT *player;
extern u16 temp_xrot;
extern i16 temp_zrot;
extern NUVEC g_unk01084150;

void CharShadows_Update(void) {
    GAMEOBJECT *object = (*(GAMEOBJECT **)&Obj);
    CHARACTER_SHADOW_PACKET *packet;
    CHARACTER_SHADOW_RESET_SLOT *slot;
    NUVEC position;
    NUVEC *locator_position;
    f32 height;
    f32 extended_height;
    i32 index;
    i32 locator;
    i32 count;
    i32 layer;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
            object->dead != 0 || (object->character_data->model_flags & CHARACTER_MODEL_COMPLEX_SHADOW) != 0 ||
            object->use_model_origin == 0 || object->character_data->game_character->shadow_locators == 0 ||
            object->model_draw_result == 0 ||
            ((*(CHARACTER_CONTEXT_INFO **)&CInfo)[object->player.character_context].flags & 0x20000) != 0 ||
            object->shadow_opacity <= 0.0f) {
            continue;
        }
        object->shadow_joint_mask = object->character_data->game_character->shadow_locators;
        if (object->character_data->game_character->shadow_radius < 99.0f) {
            object->shadow_radius = object->character_data->game_character->shadow_radius;
        } else {
            object->shadow_radius = object->character_data->collision_radius;
        }
        packet = &object->player.shadows;
        count = 0;
        for (locator = 0; locator < 16; ++locator) {
            if (count >= 5) {
                break;
            }
            if ((object->shadow_joint_mask & (1u << locator)) == 0 || object->character_model->points_of_interest[locator] == NULL) {
                continue;
            }
            slot = &object->player.shadows.shadows[count];
            locator_position = &object->player.locator_matrices[locator].translation;
            slot->position.x = locator_position->x;
            slot->position.z = locator_position->z;
            if ((object->flags_1fc_word & 0x10) != 0) {
                slot->position.y = object->floor_height;
                slot->x_rotation = 0;
                slot->z_rotation = 0;
                slot->opacity = 1.0f;
            } else {
                position = *locator_position;
                height = ((GameShadow_fn)GameShadow)(object, &position, 5.0f, -1);
                slot->position.y = height;
                if ((f64)height != 2000000.0) {
                    layer = EShadowInfo();
                    extended_height = EShadY;
                    if ((f64)extended_height != 2000000.0 && (u32)layer <= 16 && (TerLayer[layer].flags & 1) != 0) {
                        if (height < extended_height || (f64)locator_position->y + (f64)0.075f < (f64)height) {
                            slot->position.y = 2000000.0f;
                            height = 2000000.0f;
                        }
                    }
                    if ((f64)height != 2000000.0) {
                        slot->opacity = g_unk01084150.y;
                        FindAnglesZX(&g_unk01084150, NULL, NULL);
                        slot->x_rotation = (*(u16 *)&temp_zrot);
                        slot->z_rotation = temp_xrot;
                    }
                }
            }
            ++count;
        }
        for (; count < 5; ++count) {
            packet->shadows[count].position.y = 2000000.0f;
        }
    }
}

void Mission_Clear(MISSIONSYS *ms) {
    if (ms == 0) {
        ms = MissionSys;
        if (ms == 0) {
            return;
        }
    }
    ms->mission = 0;
    ms->active = 0;
    ResetTimer((TIMER_s *)ms->timer, 0.0f);
}

MISSIONDATA *Mission_Active(MISSIONSYS *ms) {
    if (ms == 0) {
        ms = MissionSys;
        if (ms == 0) {
            return 0;
        }
    }
    if (ms->active != 0 && ms->mission != 0) {
        return ms->mission;
    }
    return 0;
}

// from saga legoapi/world/missions.cpp
i32 Mission_CurrentState(MISSIONSYS *ms) {
    if (ms == 0) {
        ms = MissionSys;
        if (ms == 0) {
            return 0;
        }
    }
    if (ms->active != 0 && ms->mission != 0) {
        return (i32)ms->active;
    }
    return 0;
}

i32 Collection_Got(i32 id, i32 unk);

i32 Missions_PartyAvailable(MISSIONSYS *ms) {
    i32 i;
    if (ms == 0) {
        ms = MissionSys;
    }
    if (ms != 0) {
        for (i = 0; i < ms->party_count; i++) {
            if (!Collection_Got(ms->party[i], -1)) {
                return 0;
            }
        }
    }
    return 1;
}

GameObject_s *FindGameObject(i32 character_id, u32 required_flags, i32 alive_only, i32 vehicle_only, i32 non_level_only);

struct UnkMissionEntry {
    char pad[0x18];
    u16 time;
    char pad2[2];
};

struct UnkMissionSysView {
    UnkMissionEntry *missions;
    u8 pad04[0x20 - 0x4];
    u8 count;
};

struct UnkMissionSave {
    f32 best_times[20];
    u8 completed[1];
};

i32 Missions_NumCompleted(UnkMissionSysView *system, UnkMissionSave *save, i32 complete) {
    i32 total = 0;
    i32 index;
    if (system == 0) {
        system = (UnkMissionSysView *)MissionSys;
    }
    if (system != 0) {
        for (index = 0; index < system->count; ++index) {
            if (complete != 0) {
                save->completed[index] = 1;
                if (save->best_times[index] == 0.0f) {
                    save->best_times[index] = (f32)system->missions[index].time - 1.0f;
                }
            }
            if (save->completed[index] != 0) {
                ++total;
            }
        }
    }
    return total;
}

GameObject_s *Mission_FindTarget(MISSIONSYS *ms, u64 *mask) {
    if (ms == 0) {
        ms = MissionSys;
    }
    if (ms != 0) {
        GameObject_s *target = FindGameObject(ms->mission->find_character, 0, 0, 1, 0);
        if (mask != 0) {
            u64 value;
            if (target != 0) {
                value = target->collide_mask;
            } else {
                value = 0;
            }
            *mask = value;
        }
        return target;
    }
    if (mask != 0) {
        *mask = 0;
    }
    return 0;
}

// from saga-pc legoapi/missions.cpp
i32 Missions_PickupsOff(MISSIONSYS *ms) {
    if (ms == 0) {
        ms = MissionSys;
        if (ms == 0) {
            return 0;
        }
    }
    if (ms->active == 0 || ms->mission == 0 || (ms->flags & 1) != 0) {
        return 0;
    }
    return 1;
}
