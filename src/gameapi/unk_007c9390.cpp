// gameapi/, file unknown: objects moved by magic (GizmoMagic), left over from
// Harry Potter. It is the Force of LEGO Star Wars: the functions with known
// names are still called GizForce.

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmobase_unk.h"
#include "itemobj_unk.h"

#include <string.h>

struct nuhspecial_s;

#define OBJ(o) ((ItemObjIndy *)(o))

struct GameAnimSetIndy;
void FUN_009125e0(GameAnimSetIndy *set, i32 unk);
i32 FUN_00913010(GameAnimSetIndy *set, nuvec_s *out, i32 a, i32 b, i32 c, i32 d);
void FUN_009139b0(GameAnimSetIndy *set, i32 on);
void FUN_00913c40(GameAnimSetIndy *set, i32 unk);
void FUN_00913c80(GameAnimSetIndy *set, i32 unk, i32 unk2);
void AddLevelSfxFromId(i32 id, i32 *ids, i32 *count, i32 max);
void *FUN_007ddc00(void *gizmo_sys, i32 type);
extern i32 blowup_gizmotype_id;

struct MagicBlowupIndy {
    void *blowup;
    char name[0x20]; // 0x04

    MagicBlowupIndy *FUN_007e1f90(void *blowup, char *name);
};

struct GizmoFinderIndy {
    void *FUN_007dff30(char *name);
};

struct GizmoMagic;

// Things stacked on each other.
struct MagicStackIndy {
    GizmoMagic *things[8];
    f32 height;      // 0x20
    u8 moving : 1;   // 0x24:0
    u8 complete : 1; // 0x24:1
    u8 in_order : 1; // 0x24:2
    u8 unk24 : 5;
    u8 pad25;
    u8 count;    // 0x26
    i8 how_many; // 0x27
};

struct GizmoMagic : GizmoIndy { // size 0x11c
    u8 pad70[0x88 - 0x70];
    nuvec_s place;             // 0x88
    GameAnimSetIndy *anim_set; // 0x94
    i32 broken[3];             // 0x98, the special of the broken version
    GameObject_s *user;        // 0xa4, who uses it
    i32 unka8;                 // 0xa8
    MagicStackIndy *stack;     // 0xac
    f32 unkb0;                 // 0xb0, how long it stays
    f32 hold_timer;            // 0xb4
    f32 unkb8;                 // 0xb8
    f32 shake_timer;           // 0xbc
    f32 unkc0;                 // 0xc0
    f32 speed;                 // 0xc4
    f32 forward_speed;         // 0xc8
    f32 back_speed;            // 0xcc
    f32 unkd0;                 // 0xd0
    nuvec_s delta;             // 0xd4, its middle also is a size
    u32 flagse0;               // 0xe0
    u8 pade4[0xe8 - 0xe4];
    u8 unke8; // 0xe8
    u8 order; // 0xe9
    u8 padea[2];
    MagicBlowupIndy *blowup; // 0xec
    u8 unkf0;                // 0xf0
    u8 padf1;
    i16 room;         // 0xf2
    i16 sfx[3];       // 0xf4
    i16 unkfa;        // 0xfa
    u16 studs;        // 0xfc
    u16 stud_angle_x; // 0xfe
    u16 stud_angle_y; // 0x100
    u8 pad102[2];
    nuvec_s stud_place; // 0x104
    f32 reach;          // 0x110

    union {
        u32 flags; // 0x114

        struct {
            u32 flags_low : 2;
            u32 moved : 1;         // 0x114:2
            u32 stacked : 1;       // 0x114:3
            u32 reversed : 1;      // 0x114:4
            u32 on_screen : 1;     // 0x114:5
            u32 on_platform : 1;   // 0x114:6
            u32 rewarded : 1;      // 0x114:7
            u32 find_blowup : 1;   // 0x114:8
            u32 socket_hidden : 1; // 0x114:9
            u32 shaken : 1;        // 0x114:10
            u32 shake_done : 1;    // 0x114:11
            u32 released : 1;      // 0x114:12
            u32 pending : 1;       // 0x114:13
            u32 destroyed : 1;     // 0x114:14
            u32 flags_high : 17;
        };
    };

    f32 unk118; // 0x118

    void FUN_007c9220(WORLDINFO_s *world);
    i32 FUN_007c9390(i32 a, i32 b, i32 c, i32 d, f32 e, i32 f, i32 g, f32 h, i32 colour);
    i32 FUN_007c9750(i32 output, i32 always);
    i32 FUN_007cc040(WORLDINFO_s *world, i32 version);
    i32 FUN_007cc3f0(i32 unk);
    void FUN_007cfd40(i32 on);
    void FUN_007cfe30(WORLDINFO_s *world);
    void FUN_007cca50();
    void FUN_007ccae0();
    void FUN_007ccc60();
    void FUN_007cccc0();
    void FUN_007ccd60(i32 unk);
    i32 FUN_007cbfa0(i32 forward, i32 ask);

    void FUN_007c91f0(i32 on);
    char *FUN_007c9870(i32 output);
    i32 FUN_007c98f0();
    i32 FUN_007ccb70(nuvec_s *out);
    void FUN_007ce0a0(i32 unk);
    void FUN_007ce0c0(i32 unk);
    void FUN_007ce0e0(i32 unk, i32 unk2);
};

extern MemoryManager *g_unk00f16c68;

struct MagicNodeIndy { // size 0xc
    MagicNodeIndy *next;
    MagicNodeIndy *previous;
    GizmoMagic *gizmo; // 0x08

    MagicNodeIndy(GizmoMagic *value) : next(NULL), previous(NULL), gizmo(value) {
    }

    void *operator new(size_t size) {
        return g_unk00f16c68->FUN_00a32530(size, 4, 0);
    }

    void operator delete(void *memory) {
        g_unk00f16c68->Free(memory, sizeof(MagicNodeIndy), 0);
    }
};

struct MagicListIndy {
    MagicNodeIndy *first;
    MagicNodeIndy *last;
    i32 count;

    void FUN_007d0970(GizmoMagic **gizmo, MagicNodeIndy *before);
    MagicNodeIndy *FUN_007d09d0(MagicNodeIndy *node);
    void FUN_009c0200(MagicNodeIndy *node);
    void FUN_007d0a00();
    void FUN_009c01a0(MagicNodeIndy *node, MagicNodeIndy *before);
    MagicNodeIndy *FUN_007d3690(GizmoMagic **gizmo);
};

struct GizmoMagicManager : GizmoManagerIndy {
    MagicListIndy unk40; // 0x40

    MagicStackIndy stacks[8]; // 0x4c

    void FUN_007d3860(WORLDINFO_s *world, f32 time);
    void FUN_007e4f70();
    GizmoMagic *FUN_007d36f0(WORLDINFO_s *world, GizmoMagic *from, char *name, i32 a, i32 index, i32 b, i32 unk);
    GizmoSaveIndy *FUN_007cc6f0(i32 unk);
    void FUN_007cc7f0(i32 unk, GizmoSaveIndy *save);
    void FUN_007cc8f0(WORLDINFO_s *world, GizmoSaveIndy *save);
    void FUN_007cce80(WORLDINFO_s *world, i32 unk);
    i32 FUN_007d01b0(WORLDINFO_s *world, struct MagicBoltIndy *bolt, i32 unk);
    GizmoMagic *FUN_007d02a0(f32 *out_distance, nuvec_s *out_place, nuvec_s *out_speed, GameObject_s *object, nuvec_s *from, nuvec_s *ahead,
                             f32 radius, f32 reach, i32 aimed, i32 level, i32 bolt);
    i32 FUN_007d0660(WORLDINFO_s *world, GameObject_s *object, nuvec_s *points, i32 count, f32 radius, nuvec_s *low, nuvec_s *high,
                     struct MagicBoltIndy *bolt, i32 how, u8 *hits);
    void FUN_007cbe90(WORLDINFO_s *world);
    void FUN_007cbf10(WORLDINFO_s *world, i32 *ids, i32 *count, i32 max);
    void FUN_007d3830(GizmoMagic *gizmo);
    i32 FUN_007d4710();
};

i32 GameAnimSet_Play(struct GAMEANIMSET_s *set, f32 speed, i32 unk);
void FUN_009135b0(GameAnimSetIndy *set, i32 unk);

static __declspec(noinline) void FUN_007c94b0(GizmoMagic *gizmo) {
    if (gizmo != NULL) {
        FUN_009135b0(gizmo->anim_set, 0);
        if (gizmo->speed < 0.0f) {
            GameAnimSet_Play((GAMEANIMSET_s *)gizmo->anim_set, gizmo->speed * gizmo->back_speed, 0);
        } else {
            GameAnimSet_Play((GAMEANIMSET_s *)gizmo->anim_set, gizmo->speed * gizmo->forward_speed, 0);
        }
    }
}

static __declspec(noinline) void FUN_007c9530(GizmoMagic *gizmo) {
    if (gizmo != NULL) {
        FUN_009135b0(gizmo->anim_set, 0);
        if (gizmo->speed < 0.0f) {
            GameAnimSet_Play((GAMEANIMSET_s *)gizmo->anim_set, -gizmo->speed * gizmo->forward_speed, 0);
        } else {
            GameAnimSet_Play((GAMEANIMSET_s *)gizmo->anim_set, -gizmo->speed * gizmo->back_speed, 0);
        }
    }
}

// Moves it forwards or back; `ask` only looks whether it would change.
i32 GizmoMagic::FUN_007cbfa0(i32 forward, i32 ask) {
    if (ask & 1) {
        return forward != moved;
    }
    if (forward) {
        if (this != NULL) {
            if (reversed) {
                FUN_007c94b0(this);
            } else {
                FUN_007c9530(this);
            }
        }
        moved = 1;
        visible = 0;
        return 1;
    }
    if (this != NULL) {
        if (reversed) {
            FUN_007c9530(this);
        } else {
            FUN_007c94b0(this);
        }
    }
    moved = 0;
    visible = 1;
    return 1;
}

void GizmoMagic::FUN_007c91f0(i32 on) {
    FUN_009139b0(anim_set, on);
    active = on != 0;
}

char *GizmoMagic::FUN_007c9870(i32 output) {
    switch (output) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
        case 2:
            return "AtStart";
        case 3:
            return "StackComplete";
        case 4:
            return "StackCompleteInOrder";
        case 5:
            return "Destroyed/Thrown";
        case 6:
            return "Complete";
        case 7:
            return "BeingUsed";
    }
    return NULL;
}

i32 GizmoMagic::FUN_007c98f0() {
    return 8;
}

void GizmoMagicManager::FUN_007cbe90(WORLDINFO_s *world) {
    GizmoFinderIndy *blowups = (GizmoFinderIndy *)FUN_007ddc00(*(void **)((u8 *)world + 0x354), blowup_gizmotype_id);
    for (GizmoMagic *gizmo = (GizmoMagic *)First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
        if (blowups != NULL && (gizmo->flags & 0x100) != 0 && gizmo->blowup != NULL) {
            void *blowup = blowups->FUN_007dff30(gizmo->blowup->name);
            gizmo->blowup->blowup = blowup;
            if (blowup != NULL) {
                gizmo->flags &= ~0x100;
            }
        }
    }
}

void GizmoMagicManager::FUN_007cbf10(WORLDINFO_s *world, i32 *ids, i32 *count, i32 max) {
    for (GizmoMagic *gizmo = (GizmoMagic *)First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
        if (gizmo->sfx[0] != -1) {
            AddLevelSfxFromId(gizmo->sfx[0], ids, count, max);
        }
        if (gizmo->sfx[1] != -1) {
            AddLevelSfxFromId(gizmo->sfx[1], ids, count, max);
        }
        if (gizmo->sfx[2] != -1) {
            AddLevelSfxFromId(gizmo->sfx[2], ids, count, max);
        }
    }
}

i32 GizmoMagic::FUN_007ccb70(nuvec_s *out) {
    if (FUN_00913010(anim_set, out, 1, 1, 1, 0x10) == 0) {
        *out = position;
    }
    return 1;
}

void GizmoMagic::FUN_007ce0a0(i32 unk) {
    if (anim_set != NULL) {
        FUN_009125e0(anim_set, unk);
    }
}

void GizmoMagic::FUN_007ce0c0(i32 unk) {
    if (anim_set != NULL) {
        FUN_00913c40(anim_set, unk);
    }
}

void GizmoMagic::FUN_007ce0e0(i32 unk, i32 unk2) {
    if (anim_set != NULL) {
        FUN_00913c80(anim_set, unk, unk2);
    }
}

void GizmoMagicManager::FUN_007d3830(GizmoMagic *gizmo) {
    if (gizmo != NULL && (gizmo->flags & 0x100000) != 0) {
        unk40.FUN_007d3690(&gizmo);
    }
}

i32 GizmoMagicManager::FUN_007d4710() {
    return 20;
}

struct nufpar_s {
    u8 pad000[0x910];
    char *word; // 0x910
};

struct GIZFORCE_s;
struct GIZMO_s;
struct GIZMOSYS_s;
struct GAMECAMERA_s;
struct PART_s;
union variptr_u;
struct nugscn_s;

class SfxTable {
  public:
    i32 GetSfxId(char *name);
};

#define MAGIC(p) ((GizmoMagic *)(p))
#define GIZMOS(world) (*(void **)((u8 *)(world) + 0x354))

extern WORLDINFO_s *WORLD;
extern i32 force_gizmotype_id;
extern GizmoMagic *g_unk010599c8; // the one the settings are read for
extern WORLDINFO_s *g_unk010599cc;
extern SfxTable *g_unk01096610;
extern GameObject_s *Player[32];
extern i32 g_unk01056b88;
extern GAMECAMERA_s *GameCam;
extern f32 g_unk00ec7588;
extern nuvec_s v000;
i32 NuFParGetWord(nufpar_s *file);
i32 NuStrICmp(const char *a, const char *b);
char *NuSpecialGetName(nuhspecial_s *special);
void GameCam_Blend(GAMECAMERA_s *camera, f32 time, f32 blend, i32 unk);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 unk, nuvec_s *position);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 a, f32 b, f32 c, i32 unk);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void FUN_007c9010(nufpar_s *file) {
    if (g_unk010599c8 != NULL) {
        if (NuFParGetWord(file) && g_unk010599c8->sfx[2] == -1) {
            g_unk010599c8->sfx[2] = g_unk01096610->GetSfxId(file->word);
        }
    }
}

// Copies a name up to its first _.
static __declspec(noinline) char *FUN_007c9180(char *in, char *out, i32 size) {
    i32 count = 0;
    char *start = out;
    if (out == NULL || in == NULL) {
        return NULL;
    }
    size--;
    char letter;
    do {
        if (count++ >= size) {
            break;
        }
        letter = *in;
        *out = letter;
        out++;
        in++;
    } while (letter != '_' && *in != 0);
    return start;
}

extern "C" i16 EdFileReadShort(void);
void FUN_007dd640(u16 value);

struct MagicEditIndy {
    u8 pad00[0x18];
    i16 *value; // 0x18
};

void FUN_007c91c0(MagicEditIndy *edit, i32 version) {
    if (version > 8) {
        i16 unused[4];
        i16 *value = edit != NULL ? edit->value : NULL;
        if (value == NULL) {
            value = unused;
        }
        *value = EdFileReadShort();
    }
}

// The settings a new one starts with.
void GizmoMagic::FUN_007c9220(WORLDINFO_s *world) {
    if (blowup != NULL) {
        memset(&blowup, 0, 0x24);
    } else {
        blowup = NULL;
    }
    forward_speed = 1.0f;
    back_speed = 1.0f;
    speed = 1.0f;
    unke8 = 0xff;
    delta.z = 1.0f;
    unkfa = -1;
    unkc0 = 3.0f;
    if (world != NULL && *(u8 **)((u8 *)world + 0x134) != NULL && ((*(u8 **)((u8 *)world + 0x134))[0xc0] & 1) != 0) {
        reach = 12.0f;
    } else {
        reach = 1.75f;
    }
    flagse0 |= 0x800;
    unk118 = 0.5f;
    sfx[0] = -1;
    sfx[1] = -1;
    sfx[2] = -1;
}

void FUN_007c9300(MagicEditIndy *edit, i32 version) {
    if (version > 8) {
        FUN_007dd640(*edit->value);
    }
}

void FUN_007c9320(i32 unk, GizmoSaveIndy *save) {
    if (save != NULL) {
        save->lists[0]->FUN_007de0f0(1);
        save->lists[1]->FUN_007de0f0(1);
        save->lists[2]->FUN_007de0f0(0);
        save->lists[3]->FUN_007de0f0(0);
        save->lists[4]->FUN_007de0f0(0);
        save->lists[5]->FUN_007de0f0(0);
        save->lists[6]->FUN_007de0f0(0);
    }
}

i32 FUN_00913f00(GameAnimSetIndy *set, nuvec_s *position, i32 a, i32 b, i32 c, i32 d, f32 e, i32 f, f32 g);

i32 FUN_00597250(GameObject_s *object, i32 context);
u64 Cheats_CheckFlags(u64 flags);
f32 SeekValF(f32 value, f32 target, f32 rate);

// Speeds up for a player with the cheat or a held button.
static __declspec(noinline) f32 FUN_007c9440(GizmoMagic *gizmo, GameObject_s *object) {
    f32 target = 1.0f;
    if (gizmo != NULL) {
        if (object != NULL && (Cheats_CheckFlags(0x800000) != 0 || *(f32 *)((u8 *)object + 0x18d4) > 0.0f)) {
            target = 3.0f;
        }
    }
    return SeekValF(gizmo->speed, target, g_unk00ec7588);
}

void FUN_007c95b0(GizmoMagic *gizmo) {
    if (gizmo != NULL) {
        if (gizmo->reversed) {
            FUN_007c9530(gizmo);
        } else {
            FUN_007c94b0(gizmo);
        }
    }
}

void FUN_007c95d0(GizmoMagic *gizmo) {
    if (gizmo != NULL) {
        if (gizmo->reversed) {
            FUN_007c94b0(gizmo);
        } else {
            FUN_007c9530(gizmo);
        }
    }
}

extern void *g_unk010599c4;
void *GameBufferAlloc(variptr_u *buffer, variptr_u *end, i32 size);

void FUN_007c95f0(variptr_u *buffer, variptr_u end) {
    g_unk010599c4 = GameBufferAlloc(buffer, &end, 0xc60);
}

struct MagicSpecialKindIndy {
    virtual void GetMatrix(numtx_s *out);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void GetPlace(struct MagicVecIndy *out); // 0x50

    i32 id; // 0x04
    u8 pad08[0x24 - 0x8];
    i32 special[5]; // 0x24
};

struct MagicSpecialIndy {
    u8 pad00[0x18];
    MagicSpecialKindIndy *kind; // 0x18
};

struct MagicPieceIndy {
    u8 pad00[4];
    MagicPieceIndy *next;      // 0x04
    MagicSpecialIndy *special; // 0x08
    u8 pad0c[0x14 - 0xc];
    u8 unk14 : 1; // 0x14:0
    u8 pad15[3];
    struct MagicPieceDataIndy *data; // 0x18
};

struct MagicPieceDataIndy {
    u16 flags;
    i32 id; // 0x04, what a ray that hits it says
};

struct MagicSetIndy {
    u8 pad00[4];
    u8 count; // 0x04
    u8 pad05;
    u16 flags; // 0x06
    u8 pad08[0x14 - 0x8];
    i32 state; // 0x14: 0 at the start, 2 at the end
    u8 pad18[4];
    MagicPieceIndy *first; // 0x1c
};

#define PIECES(gizmo) ((MagicSetIndy *)(gizmo)->anim_set)

// Whether a character stands on it.
i32 FUN_007c9610(GizmoMagic *gizmo, GameObject_s *object) {
    if ((gizmo->flags & 0x40) != 0) {
        i32 id = *(i32 *)((u8 *)object + 0x1ed0);
        if (id != -1) {
            for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                if (piece->data->id == id) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

i32 GizForce_AnimComplete(GIZFORCE_s *force) {
    GizmoMagic *gizmo = MAGIC(force);
    if (gizmo != NULL && gizmo->anim_set != NULL) {
        if (gizmo->reversed) {
            if (PIECES(gizmo)->state != 0) {
                return 0;
            }
        } else if (PIECES(gizmo)->state != 2) {
            return 0;
        }
    }
    return 1;
}

i32 GizForce_Complete(GIZFORCE_s *force) {
    GizmoMagic *gizmo = MAGIC(force);
    if ((gizmo->flagse0 & 2) != 0 || (gizmo->unkb8 > 0.0f && (gizmo->flags & 0x800) == 0) ||
        ((gizmo->flagse0 & 0x40) != 0 && (gizmo->flags & 0x200) == 0)) {
        return 0;
    }
    if (gizmo->anim_set != NULL) {
        if (gizmo->reversed) {
            if (PIECES(gizmo)->state != 0) {
                return 0;
            }
        } else if (PIECES(gizmo)->state != 2) {
            return 0;
        }
    }
    return 1;
}

extern i32 g_unk00ec6f88; // a context

i32 GizForce_GameObjUsingForce(GameObject_s *object, GIZFORCE_s *force) {
    if (force != NULL && object != NULL && g_unk00ec6f88 != -1 && OBJ(object)->context == g_unk00ec6f88 &&
        *(GIZFORCE_s **)((u8 *)object + 0x1f4c) == force) {
        return 1;
    }
    return 0;
}

GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type, char *name);

void *FUN_007c9c40(WORLDINFO_s *world, char *name) {
    GIZMO_s *gizmo = GizmoFindByName((GIZMOSYS_s *)GIZMOS(world), force_gizmotype_id, name);
    if (gizmo != NULL) {
        return ((void **)gizmo)[1];
    }
    return NULL;
}

struct MagicBlowupRefIndy { // size 0x24
    void *blowup;
    char name[0x20]; // 0x04

    static void *FUN_007ca900();
    void FUN_007ca940(void *blowup);
    void *FUN_007ca950();
    void FUN_007ca960(char *text);
    char *FUN_007ca980();
};

void *MagicBlowupRefIndy::FUN_007ca900() {
    return g_unk00f125e4->FUN_00a32530(0x24, 4, 0);
}

void FUN_007ca920(void *memory) {
    g_unk00f125e4->Free(memory, 0x24, 0);
}

void MagicBlowupRefIndy::FUN_007ca940(void *value) {
    blowup = value;
}

void *MagicBlowupRefIndy::FUN_007ca950() {
    return blowup;
}

i32 NuStrNCpy(char *out, const char *in, i32 size);

void MagicBlowupRefIndy::FUN_007ca960(char *text) {
    NuStrNCpy(name, text, 0x20);
}

char *MagicBlowupRefIndy::FUN_007ca980() {
    return name;
}

// Stops using it; the camera goes back.
void FUN_007cad50(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (object != NULL && (object->flags48 & 0x40000) == 0) {
        object->target = NULL;
        object->old_target = NULL;
        FUN_007afbd0(&object->cursor, -1);
    }
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
}

// The one that a named object belongs to.
static __declspec(noinline) GizmoMagic *FUN_007cbd10(WORLDINFO_s *world, char *name) {
    GizmoMagicManager *manager = (GizmoMagicManager *)FUN_007ddc00(GIZMOS(world), force_gizmotype_id);
    if (manager != NULL) {
        for (GizmoMagic *gizmo = (GizmoMagic *)manager->First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
            if (gizmo->anim_set != NULL) {
                for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                    char *special = NuSpecialGetName((nuhspecial_s *)&piece->special->kind->special);
                    if (special != NULL && NuStrICmp(name, special) == 0) {
                        return gizmo;
                    }
                }
            }
        }
    }
    return NULL;
}

void FUN_007cbda0(nufpar_s *file) {
    g_unk010599c8 = NULL;
    if (NuFParGetWord(file)) {
        g_unk010599c8 = FUN_007cbd10(g_unk010599cc, file->word);
    }
}

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *special, char *name, i32 unk);
void NuStrCat(char *text, const char *more);

// Finds the broken version, called _b.
static __declspec(noinline) void FUN_007cbde0(GizmoMagic *gizmo) {
    if (gizmo == NULL) {
        return;
    }
    i32 *broken = (i32 *)((u8 *)gizmo + 0x98);
    broken[0] = 0;
    broken[1] = 0;
    broken[2] = 0;
    if ((gizmo->flagse0 & 0x40) == 0) {
        return;
    }
    for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
        char *special = NuSpecialGetName((nuhspecial_s *)&piece->special->kind->special);
        if (special != NULL) {
            char name[0x40];
            memset(name, 0, sizeof(name));
            if (FUN_007c9180(special, name, 0x40) != NULL) {
                NuStrCat(name, "b");
                if (NuSpecialFind((nugscn_s *)piece->special->kind->special[0], (nuhspecial_s *)broken, name, 1)) {
                    break;
                }
            }
        }
    }
}

void FUN_00913150(GameAnimSetIndy *set, nuvec_s *centre, f32 *radius, i32 a, i32 b, i32 c, i32 d, i32 e);

static __declspec(noinline) void FUN_007cc6b0(GizmoMagic *gizmo, i32 unk) {
    gizmo->place = gizmo->position;
    gizmo->delta.x = 1.0f;
    FUN_00913150(gizmo->anim_set, &gizmo->place, &gizmo->delta.x, 0, unk, 1, 1, 1);
}

struct MagicParentIndy {
    GizmoMagic *FUN_007ddc30();
    i32 FUN_007e1bd0();
    void FUN_007e1cd0(numtx_s *matrix, nuvec_s *position, i32 unk);
};

#define PARENT(gizmo) ((MagicParentIndy *)(gizmo))
void NuMtxSetRotationY(numtx_s *m, i32 a);
void FUN_00912ab0(GameAnimSetIndy *set, nuvec_s *from, numtx_s *to);
void FUN_009129b0(GameAnimSetIndy *set, nuvec_s *from, nuvec_s *to, u16 yaw);

// Moves its pieces to where it is now.
void GizmoMagic::FUN_007cca50() {
    GizmoMagic *original = PARENT(this)->FUN_007ddc30();
    if (original != NULL) {
        nuvec_s from;
        numtx_s matrix;
        original->FUN_007ccb70(&from);
        NuMtxSetRotationY(&matrix, yaw);
        PARENT(this)->FUN_007e1cd0(&matrix, &position, 0);
        FUN_00912ab0(anim_set, &from, &matrix);
    }
}

void GizmoMagic::FUN_007ccae0() {
    if (managed != NULL && managed->unk1f && PARENT(this)->FUN_007e1bd0()) {
        FUN_007cca50();
        return;
    }
    GizmoMagic *original = PARENT(this)->FUN_007ddc30();
    if (original != NULL) {
        nuvec_s from;
        original->FUN_007ccb70(&from);
        FUN_009129b0(anim_set, &from, &position, yaw);
    }
}

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *low, nuvec_s *high);

static __declspec(noinline) f32 FUN_007ccbb0(GizmoMagic *gizmo) {
    if (gizmo == NULL || gizmo->anim_set == NULL) {
        return 0.0f;
    }
    f32 low = 1000000000.0f;
    f32 high = -1000000000.0f;
    for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
        nuvec_s from;
        nuvec_s to;
        NuSpecialGetBounds((nuhspecial_s *)&piece->special->kind->special, &from, &to);
        if (from.y < low) {
            low = from.y;
        }
        if (to.y > high) {
            high = to.y;
        }
    }
    return high - low;
}

// Puts it on the stack.
void GizmoMagic::FUN_007ccc60() {
    if (stacked || stack == NULL || stack->count >= 8) {
        return;
    }
    if (stack->count != 0) {
        stack->height += FUN_007ccbb0(stack->things[stack->count - 1]);
    }
    stack->things[stack->count] = this;
    stack->count++;
    stacked = 1;
}

void FUN_00913790(GameAnimSetIndy *set, nuvec_s *offset);

// Takes it off again, when it is on top.
void GizmoMagic::FUN_007cccc0() {
    if (stacked && stack != NULL && stack->count != 0 && stack->things[stack->count - 1] == this) {
        stack->things[stack->count] = NULL;
        stack->count--;
        if (stack->count != 0) {
            stack->height -= FUN_007ccbb0(stack->things[stack->count - 1]);
        }
        stacked = 0;
        FUN_00913790(anim_set, &v000);
    }
}

i32 FUN_007cce00(void) {
    u8 *level = *(u8 **)((u8 *)WORLD + 0x134);
    if (level != NULL && (level[0xc0] & 0x40) != 0) {
        return 0;
    }
    for (i32 i = 0; i < g_unk01056b88; i++) {
        GameObject_s *object = Player[i];
        if (object != NULL && (OBJ(object)->flags4c & 0x100) != 0 && *(f32 *)((u8 *)object + 0x9dc) > 0.0f && OBJ(object)->target != NULL &&
            OBJ(object)->target_kind == 0) {
            return 1;
        }
    }
    return 0;
}

static __declspec(noinline) f32 FUN_007c9950(f32 a, f32 b) {
    const f32 zero = 0.0f;
    f32 product = a * b;
    return (f32)(product == zero ? zero : a / b);
}

// The arc tangent.
static __declspec(noinline) f32 FUN_007c99b0(f32 x) {
    f32 size = x >= 0.0f ? x : -x;
    f32 inverse = size == 0.0f ? 0.0f : 1.0f / size;
    f32 small = size - 1.0f >= 0.0f ? inverse : size;
    f32 past = small - 0.2679491937160492;
    f32 over = small + 1.7320507764816284;
    f32 turned = small * 0.7320507764816284 - 1.0 + small;
    f32 turned2 = turned * over == 0.0f ? 0.0f : turned / over;
    f32 value = past >= 0.0f ? turned2 : small;
    f32 square = value * value;
    f32 top = ((square * -0.8375830054283142 - 8.494624137878418) * square - 20.505855560302734) * square - 13.688769340515137;
    f32 bottom = (((square + 15.024001121520996) * square + 59.57843780517578) * square + 86.1573486328125) * square + 41.066307067871094;
    f32 ratio = top * bottom == 0.0f ? 0.0f : top / bottom;
    f32 result = value + value * (square * ratio);
    f32 add = 0.0f;
    if (size - 1.0f >= 0.0f) {
        result = -result;
        add = past >= 0.0f ? 1.0471976f : 1.5707964f;
    } else if (past >= 0.0f) {
        add = 0.5235988f;
    }
    result = add + result;
    return x < 0.0f ? -result : result;
}

// The angle of a direction, zero straight ahead.
f32 FUN_007c9c70(f32 x, f32 z) {
    if (x == 0.0f) {
        return z >= 0.0f ? 0.0f : 3.1415927f;
    }
    f32 size = z >= 0.0f ? z : -z;
    f32 least = size - 1.1754943508222875e-38;
    f32 side = x >= 0.0f ? 1.5707964f : -1.5707964f;
    f32 ratio = x * z == 0.0f ? 0.0f : x / z;
    f32 angle = least >= 0.0f ? FUN_007c99b0(ratio) : side;
    f32 other = x >= 0.0f ? angle + 3.1415927410125732 : angle - 3.1415927410125732;
    f32 result = z < 0.0f ? other : angle;
    return least >= 0.0f ? result : side;
}

static __declspec(noinline) f32 FUN_007c9930(f32 value) {
    return value >= 0.0f ? value : -value;
}

static __declspec(noinline) f32 FUN_007c9990(f32 value) {
    return 0.0f < value ? (f32)sqrt(value) : 0.0f;
}

i32 FUN_007cd830(nuvec_s *from, GizmoMagic *gizmo) {
    return (i32)(FUN_007c9c70(gizmo->place.x - from->x, gizmo->place.z - from->z) * 10430.378f);
}

i32 qrand(void);
void FUN_0078ed80(f32 a, f32 b, i32 unk, i32 unk2);

struct ThrownPartIndy {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
};

void PartKill_ForceThrow(PART_s *part, i32 unk) {
    FUN_0078ed80(0.7f, 0.0f, 0, 0);
    f32 judder = qrand() < 0x8000 ? 0.4f : -0.4f;
    GameCam_Judder(GameCam, judder, 2, NULL);
    GameCam_NewShake(GameCam, 0.6f, 0.6f, 1.0f, 0);
    GameAudio_PlaySfx(0x8b, &((ThrownPartIndy *)part)->position, 0, 0);
}

i32 FUN_007cdbd0(WORLDINFO_s *world) {
    i32 studs = 0;
    if (world != NULL) {
        GizmoMagicManager *manager = (GizmoMagicManager *)FUN_007ddc00(GIZMOS(world), force_gizmotype_id);
        if (manager != NULL) {
            for (GizmoMagic *gizmo = (GizmoMagic *)manager->First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
                studs += gizmo->studs;
            }
        }
    }
    return studs;
}

struct MagicHitIndy { // size 0x24, 4 of them
    i16 unk00;
    u8 pad02[2];
    i32 unk04[5];
    f32 unk18;
    f32 unk1c_;
    u32 flags; // 0x20
};

extern MagicHitIndy g_unk01059920[4];

i32 FUN_007c9df0(void) {
    i32 i;
    for (i = 0; i < 4; i++) {
        if (g_unk01059920[i].unk00 != 0) {
            return 0;
        }
    }
    return i == 4;
}

struct GizmoTypeIndy { // size 0x8c
    char *name;
    char *short_name; // 0x04
    u16 unk08;
    void *add; // 0x0c
    void *unk10;
    void *unk14;
    void *unk18;
    void *unk1c;
    void *unk20;
    void *unk24;
    void *unk28;
    void *unk2c;
    void *unk30;
    void *unk34;
    void *unk38;
    void *unk3c;
    void *unk40;
    void *unk44;
    void *unk48;
    void *unk4c;
    void *unk50;
    void *unk54;
    void *unk58;
    void *unk5c;
    void *unk60;
    void *clear_save; // 0x64
    void *unk68;
    void *unk6c;
    void *unk70;
    void *unk74;
    void *unk78;
    void *unk7c;
    void *unk80;
    void *unk84;
    i32 flags; // 0x88
};

extern GizmoTypeIndy g_unk00ec77f0; // the defaults
extern char *g_unk00ec7650;
void FUN_007d47c0(void);

void FUN_007d4840(i32 type, GizmoTypeIndy *info) {
    *info = g_unk00ec77f0;
    info->name = g_unk00ec7650;
    info->short_name = "";
    info->unk08 = 0;
    info->add = (void *)FUN_007d47c0;
    info->unk10 = NULL;
    info->unk14 = NULL;
    info->unk18 = NULL;
    info->unk1c = NULL;
    info->unk20 = NULL;
    info->unk24 = NULL;
    info->unk28 = NULL;
    info->unk2c = NULL;
    info->unk30 = NULL;
    info->unk34 = NULL;
    info->unk38 = NULL;
    info->unk3c = NULL;
    info->unk40 = NULL;
    info->unk44 = NULL;
    info->unk4c = NULL;
    info->unk50 = NULL;
    info->unk54 = NULL;
    info->unk58 = NULL;
    info->unk5c = NULL;
    info->unk60 = NULL;
    info->clear_save = (void *)FUN_007c9320;
    info->unk68 = NULL;
    info->unk6c = NULL;
    info->unk70 = NULL;
    info->unk74 = NULL;
    info->unk78 = NULL;
    info->unk7c = NULL;
    info->unk80 = NULL;
    info->flags = 0x4380;
    force_gizmotype_id = type;
}

nufpar_s *NuFParCreateMem(char *name, char *text, i32 size);
i32 NuFParPushCom(nufpar_s *file, void *commands);
void NuFParPopCom(nufpar_s *file);
void NuFParDestroy(nufpar_s *file);
i32 NuFParGetLine(nufpar_s *file);
i32 NuFParInterpretWord(nufpar_s *file);
extern i32 g_unk00ec7548;  // the version of the file
extern u8 g_unk00ec754c[]; // what each word does

// Reads which sounds the objects make.
void FUN_007c9060(WORLDINFO_s *world, char *text) {
    if (g_unk00ec7548 >= 16) {
        return;
    }
    g_unk010599c8 = NULL;
    g_unk010599cc = world;
    nufpar_s *file = NuFParCreateMem("MagicSFX", text, 0xffff);
    if (file == NULL) {
        return;
    }
    NuFParPushCom(file, g_unk00ec754c);
    i32 inside = 0;
    while (NuFParGetLine(file)) {
        while (NuFParGetWord(file)) {
            if (inside) {
                if (NuStrICmp(file->word, "magicsfx_end") == 0 || NuStrICmp(file->word, "forcesfx_end") == 0) {
                    inside = 0;
                } else {
                    NuFParInterpretWord(file);
                }
            } else if (NuStrICmp(file->word, "magicsfx_start") == 0 || NuStrICmp(file->word, "forcesfx_start") == 0) {
                inside = 1;
            }
        }
    }
    NuFParPopCom(file);
    NuFParDestroy(file);
}

i32 GizmoMagic::FUN_007c9390(i32 a, i32 b, i32 c, i32 d, f32 e, i32 f, i32 g, f32 h, i32 colour) {
    f32 alpha = ((colour >> 24) & 0xff) / 255.0;
    if (this != NULL) {
        nuvec_s place;
        nuvec_s *at = FUN_00913010(anim_set, &place, 1, 1, 1, 0x10) ? &place : &position;
        if (FUN_00913f00(anim_set, at, a, b, c, d, e, 1, h)) {
            return 1;
        }
    }
    return 0;
}

i32 GizmoMagic::FUN_007c9750(i32 output, i32 always) {
    if (((active || unkfa != -1) && visible) || always) {
        switch (output) {
            case 0:
                if (anim_set != NULL && PIECES(this)->state == 2) {
                    return 1;
                }
                break;
            case 1:
                if (anim_set != NULL && PIECES(this)->state != 0) {
                    return 1;
                }
                break;
            case 2:
                if (anim_set != NULL && PIECES(this)->state == 0) {
                    return 1;
                }
                break;
            case 3:
                if (stack != NULL && stack->complete) {
                    return 1;
                }
                break;
            case 4:
                if (stack != NULL && stack->in_order) {
                    return 1;
                }
                break;
            case 5:
                if (flags & 0x4000) {
                    return 1;
                }
                break;
            case 6:
                return GizForce_Complete((GIZFORCE_s *)this);
            case 7:
                if (flags & 0x80000) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

// Where a big spell hits: a ring that grows and pushes everybody away.
struct MagicRingIndy { // size 0x24, 4 of them
    i16 active;
    u8 pad02[2];
    GameObject_s *object; // 0x04
    nuvec_s *place;       // 0x08
    i32 kind;             // 0x0c
    void *target;         // 0x10
    f32 size;             // 0x14
    f32 size2;            // 0x18
    i32 users;            // 0x1c
    u32 flags;            // 0x20
};

#define RINGS ((MagicRingIndy *)g_unk01059920)
extern i16 g_unk010599d0; // the next one

void FUN_007c9db0(void) {
    for (i32 i = 0; i < 4; i++) {
        RINGS[i].active = 0;
        RINGS[i].object = NULL;
        RINGS[i].place = NULL;
        RINGS[i].kind = 0;
        RINGS[i].target = NULL;
        RINGS[i].size = 0.0f;
        RINGS[i].size2 = 0.0f;
        RINGS[i].flags &= ~3;
    }
}

void FUN_007c9e40(GameObject_s *object, nuvec_s *place, f32 size, i32 kind, void *target) {
    for (i32 i = 0; i < 4; i++) {
        if (RINGS[i].active != 0) {
            if (RINGS[i].object != NULL && object != NULL && ((u8 *)RINGS[i].object)[0x6f] == ((u8 *)object)[0x6f]) {
                g_unk010599d0 = i;
                break;
            }
            if (g_unk010599d0 < 3) {
                g_unk010599d0++;
            } else {
                g_unk010599d0 = 0;
            }
        }
    }
    MagicRingIndy *ring = &RINGS[g_unk010599d0];
    ring->object = object;
    if (object != NULL) {
        ring->place = &OBJ(object)->centre;
    } else {
        ring->place = place;
    }
    ring->kind = kind;
    size = size * 0.5 + size;
    ring->size = size;
    ring->size2 = size * size;
    ring->target = target;
    ring->active = 1;
    if (ring->users != 0) {
        ring->users = 0;
    }
    if ((ring->flags & 1) == 0) {
        ring->flags &= ~1;
    }
    ring->flags = (ring->flags & ~2) | ((kind & 1) << 1);
    if (g_unk010599d0 < 3) {
        g_unk010599d0++;
    } else {
        g_unk010599d0 = 0;
    }
}

i32 NuSpecialExistsFn(nuhspecial_s *special);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, i32 on, i32 unk);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
void NuSpecialUpdate(nuhspecial_s *special);
void FUN_0066fa00(nuhspecial_s *special, numtx_s *matrix);

// Shows the rings on the ground.
void FUN_007c9ff0(nuhspecial_s *special) {
    if (special == NULL || NuSpecialExistsFn(special) == 0) {
        return;
    }
    for (i32 i = 0; i < 4; i++) {
        if (RINGS[i].object != NULL && RINGS[i].kind != 3 && RINGS[i].active != 0) {
            NuSpecialSetVisibility(special, 1, 0);
            numtx_s matrix = *NuSpecialGetDrawMtx(special);
            u8 *object = (u8 *)RINGS[i].object;
            nuvec_s place;
            place.x = *(f32 *)(object + 0x20f0);
            place.y = *(f32 *)(object + 0x215c) + 0.004999999888241291;
            place.z = *(f32 *)(object + 0x20f8);
            f32 size = RINGS[i].size;
            nuvec_s scale;
            scale.z = size;
            scale.y = size;
            scale.x = size;
            NuMtxSetTranslation(&matrix, &place);
            NuMtxPreScale(&matrix, &scale);
            FUN_0066fa00(special, &matrix);
            NuSpecialUpdate(special);
        } else {
            NuSpecialSetVisibility(special, 0, 0);
        }
    }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
f32 NuVecDist(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *in, f32 scale);
struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 unk);
void NewBuzz(nupad_s *pad, f32 strength, i32 unk);
i32 FUN_00959560(GameObject_s *object);
void FUN_009594f0(GameObject_s *object);
void FUN_00959470(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 unk);
void FUN_0078af90(GameObject_s *object);
i32 FUN_008b07d0(GameObject_s *object);
extern f32 FRAMETIME;
extern u32 g_unk00ec63c8;
extern i32 g_unk00ec6fa0; // the context when a ring caught somebody
extern i32 g_unk00ec7010; // the context CloakPutOn
extern i32 g_unk00ec6f90; // held in the air
extern i16 g_unk00ec7b0c;
extern i32 g_unk00ec7a24;
extern i32 (*g_unk0106017c)(GameObject_s *object, i32 unk);
#define OBJ_U32(object, offset) (*(u32 *)((u8 *)(object) + (offset)))
#define OBJ_F32(object, offset) (*(f32 *)((u8 *)(object) + (offset)))
#define OBJ_U16(object, offset) (*(u16 *)((u8 *)(object) + (offset)))
#define CONFIG(object) (*(u8 **)(*(u8 **)((u8 *)(object) + 0x1fd0) + 0x2c))
#define PAD(object) (*(nupad_s **)OBJ(object)->pad)

// Catches a character in the rings and lets it go again.
void FUN_007ca100(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    i32 pressed = OBJ_U32(object->pad, 8) & g_unk00ec63c8;
    if (g_unk00ec6fa0 == -1 || (((u8 *)object)[0x1d0c] & 0x10) != 0) {
        return;
    }
    for (i32 i = 0; i < 4; i++) {
        MagicRingIndy *ring = &RINGS[i];
        f32 distance;
        if (ring->place != NULL && (((u8 *)object)[0x1cfc] & 8) == 0) {
            distance = NuVecDistSqr(&object->centre, ring->place, NULL);
        } else {
            distance = 1000000.0f;
        }
        f32 half = ring->size * 0.5;
        if (object->context == g_unk00ec6fa0) {
            OBJ_F32(object, 0x800) += FRAMETIME;
            if (object->timer > 0.0f) {
                f32 left = object->timer - FRAMETIME;
                object->timer = left;
                if (left < 0.0f) {
                    object->timer = 0.0f;
                }
            }
            if (ring->place != NULL && half * half >= distance) {
                if (ring->kind == 4 && object->timer < 0.20000000298023224) {
                    object->timer = 0.2f;
                }
            } else if (object->timer <= 0.0f) {
                if ((ring->size2 < distance && ring->users != 0 && ring->active != 0 && ring->place != NULL) || FUN_007c9df0()) {
                    ring->users--;
                    FUN_007afbd0(&object->cursor, -1);
                    if (ring->object != NULL) {
                        FUN_007afbd0(&OBJ(ring->object)->cursor, -1);
                        OBJ(ring->object)->lock_timer = 0.5f;
                    }
                }
                OBJ_U32(object, 0x1cf8) &= 0x7fffffff;
                OBJ_U32(object, 0x1a40) |= 0x100000;
                OBJ_F32(object, 0x17e4) = 0.0f;
            }
            NewRumble(PAD(object), (f32)(qrand() * 1.52587890625e-05 * 0.6000000238418579), 0);
            continue;
        }
        if ((ring->place == NULL || object_ == ring->object) && (OBJ_U32(object, 0x1d04) & 0xc00) == 0) {
            continue;
        }
        if (ring->kind == 2 && ((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 0x10) == 0) {
            return;
        }
        if (ring->kind == 3 && ring->object != NULL && OBJ(ring->object)->move_target != object) {
            return;
        }
        if (ring->kind == 5) {
            if (ring->object != NULL && CONFIG(object)[0x364] == CONFIG(ring->object)[0x364]) {
                return;
            }
            if ((CONFIG(object)[0x21f] & 1) != 0) {
                return;
            }
        }
        if ((ring->kind == 5 || ring->kind == 7) && g_unk0106017c != NULL && g_unk0106017c(object_, g_unk00ec7a24) &&
            FUN_00959560(object_) && ring->size2 > distance) {
            if (pressed) {
                ring->flags |= 1;
                FUN_009594f0(object_);
            } else {
                ((u8 *)object)[0x1d18] = i + 1;
            }
        }
        if (half * half > distance && (ring->flags & 2) == 0) {
            if (((OBJ_U32(object, 0x1d04) & 0x800) != 0 || object->context == g_unk00ec7010) && ring->kind != 7) {
                continue;
            }
            if (object->context == g_unk00ec6fa0) {
                continue;
            }
            ring->users++;
            Player_ClearContext(object_, 1);
            FUN_0078af90(object_);
            FUN_007afbd0(&object->cursor, g_unk00ec6fa0);
            object->timer = 0.5f;
            object->animation = g_unk00ec7b0c;
            OBJ_F32(object, 0x800) = 0.0f;
            if (ring->object != NULL && OBJ(ring->object)->context == -1) {
                object->move_target = OBJ(ring->object);
                OBJ(ring->object)->move_target = object;
                FUN_007afbd0(&OBJ(ring->object)->cursor, g_unk00ec6f90);
                OBJ(ring->object)->lock_timer = 1000.0f;
            } else {
                *(nuvec_s *)((u8 *)object + 0x7f4) = *ring->place;
            }
            GameAudio_PlaySfx(0xe4, &object->centre, 0, 0);
            continue;
        }
        i32 hidden = (OBJ_U32(object, 0x1d04) >> 10) & 1;
        if (hidden) {
            if (ring->size2 < distance && (ring->flags & 1) != 0) {
                ring->flags &= ~1;
                FUN_00959470(object_);
                continue;
            }
        }
        if (FUN_007c9df0() || (pressed && hidden && FUN_008b07d0(object_))) {
            ring->flags &= ~1;
            FUN_00959470(object_);
            continue;
        }
        if ((((i8 *)object)[0x1d18] - 1 == i && ring->size2 < distance && ring->kind == 5) || ring->kind == 7 || FUN_007c9df0()) {
            ((u8 *)object)[0x1d18] = 0;
        }
    }
}

struct MagicBlowupGizmoIndy : GizmoIndy {
    u8 pad70[0x88 - 0x70];
    u8 *type;              // 0x88
    void *parts;           // 0x8c
    i32 special[3];        // 0x90
    u8 pad9c[0xd4 - 0x9c]; // 0x9c
    u8 unkd4;              // 0xd4
};

struct MagicTargetIndy {
    MagicBlowupGizmoIndy *gizmo;
    i32 special[3]; // 0x04
    i32 found;      // 0x10
    i32 unk14;
    i32 id; // 0x18
};

struct Vec4FromVec3 {
    Vec4FromVec3 *Set(f32 *from);
};

struct GreetVecIndy {
    void FUN_004189d0(); // normalizes
};

struct MagicVecIndy {
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    MagicVecIndy() {
    }

    void From(nuvec_s *from) {
        ((Vec4FromVec3 *)this)->Set(&from->x);
    }

    void Normalize() {
        ((GreetVecIndy *)this)->FUN_004189d0();
    }

    void FUN_00418b30(f32 scale);
    f32 FUN_004189f0();                             // the length
    MagicVecIndy FUN_00427a50(MagicVecIndy *other); // a right angle to both
};

struct GunBlowupPartsIndy {
    i32 FUN_008062d0();
};

i32 FUN_00462570(GameObject_s *object);
extern i32 (*g_unk01058620)(GameObject_s *object, void *blowup);
extern i32 (*g_unk0105d188)(i32 unk);
extern i32 g_unk010585f0;
extern i32 g_unk00ec7a2c;

// What a character that is thrown away flies into.
MagicBlowupGizmoIndy *FUN_007caac0(WORLDINFO_s *world, GameObject_s *object, void *bolt, MagicTargetIndy *out, nuvec_s *direction) {
    MagicBlowupGizmoIndy *best = NULL;
    if (object == NULL) {
        return NULL;
    }
    FUN_00462570(object);
    out->found = 0;
    f32 closest = NuSinApprox(0x2000);
    out->gizmo = NULL;
    GizmoManagerIndy *manager = (GizmoManagerIndy *)FUN_007ddc00(GIZMOS(world), blowup_gizmotype_id);
    if (manager != NULL) {
        for (MagicBlowupGizmoIndy *gizmo = (MagicBlowupGizmoIndy *)manager->First(); gizmo != NULL;
             gizmo = (MagicBlowupGizmoIndy *)gizmo->Next()) {
            if ((gizmo->unkd4 & 2) != 0 || !gizmo->active || !gizmo->visible) {
                continue;
            }
            if (g_unk01058620 != NULL && g_unk01058620(object, gizmo)) {
                continue;
            }
            u64 kind = *(u64 *)(gizmo->type + 0x38);
            if (kind & 0x10100) {
                u64 items = g_unk010585f0 != 0 ? FUN_0079a270(object) : PlayerItems_GetAllCarriedItemFlags(object);
                if ((items & 0x400000000) == 0) {
                    continue;
                }
                if (g_unk0105d188 != NULL && g_unk0105d188(g_unk00ec7a2c) == 0) {
                    continue;
                }
            } else if (kind & 0x100000) {
                if (bolt != NULL && (OBJ_U32(bolt, 0x5c) & 2) == 0) {
                    continue;
                }
            } else if ((kind & 0x840) == 0) {
                continue;
            }
            MagicVecIndy there;
            there.From(&gizmo->position);
            MagicVecIndy here;
            here.From(&OBJ(object)->centre);
            MagicVecIndy delta;
            delta.x = there.x - here.x;
            delta.y = there.y - here.y;
            delta.z = there.z - here.z;
            MagicVecIndy level;
            level.x = delta.x;
            level.z = delta.z;
            level.w = delta.w;
            level.y = 0.0f;
            NuVecNorm((nuvec_s *)&level, (nuvec_s *)&level);
            level.w = 1.0f;
            f32 cosine = direction->y * level.y + direction->x * level.x + direction->z * level.z;
            f32 distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (distance < 10000.0f && cosine >= closest) {
                closest = cosine;
                best = gizmo;
            }
        }
    }
    if (best != NULL) {
        out->gizmo = best;
        out->special[0] = best->special[0];
        out->special[1] = best->special[1];
        out->special[2] = best->special[2];
        out->found = 1;
        if (best->parts != NULL) {
            out->id = ((GunBlowupPartsIndy *)best->parts)->FUN_008062d0();
            return out->gizmo;
        }
        out->id = -1;
    }
    return out->gizmo;
}

struct TIMER_s {
    f32 time;
};

struct LevelObjectIndy { // size 0x14
    u8 pad00[0xc];
    u8 exists; // 0x0c
    u8 pad0d[7];
};

struct GlowIndy {
    void FUN_0090eb90();
    void FUN_0090f940();
};

#define LEVEL_OBJECTS (*(LevelObjectIndy **)((u8 *)WORLD + 0x34c))
extern TIMER_s GameTimer;
extern GameObject_s *player;
extern u8 *g_unk01059d1c; // the camera
f32 NuFmod(f32 a, f32 b);
void FUN_0083bf80(i32 unk);
void FUN_0083bf90(void);
i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix, i32 unk);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *special, numtx_s *matrix, f32 alpha, i32 unk);

static __declspec(noinline) void FUN_007ca7f0(numtx_s *matrix, i32 angle) {
    f32 cosine = NuCosApprox(angle);
    f32 sine = NuSinApprox(angle);
    f32 a = matrix->m00;
    f32 b = matrix->m10;
    f32 c = matrix->m20;
    f32 d = matrix->m30;
    matrix->m00 = a * cosine - matrix->m01 * sine;
    matrix->m01 = (f32)(matrix->m01 * cosine + a * sine);
    matrix->m10 = b * cosine - sine * matrix->m11;
    matrix->m11 = (f32)(b * sine + cosine * matrix->m11);
    matrix->m20 = c * cosine - matrix->m21 * sine;
    matrix->m21 = matrix->m21 * cosine + sine * c;
    matrix->m30 = d * cosine - matrix->m31 * sine;
    matrix->m31 = matrix->m31 * cosine + sine * d;
}

// The glow around what is lifted: two discs that turn against each other.
void FUN_007cadb0(nuvec_s *place, f32 size, i32 which, f32 forward, f32 alpha, GameObject_s *object) {
    if (which == -1 || LEVEL_OBJECTS[which].exists == 0) {
        return;
    }
    if (object == player) {
        ((GlowIndy *)((u8 *)object + 0x1ab0))->FUN_0090eb90();
        ((GlowIndy *)((u8 *)object + 0x1ba0))->FUN_0090f940();
    }
    FUN_0083bf90();
    nuvec_s delta;
    NuVecSub(&delta, place, (nuvec_s *)(g_unk01059d1c + 0x30));
    f32 distance = NuFsqrt(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
    f32 whole = distance;
    NuVecNorm(&delta, &delta);
    f32 most = distance - 0.20000000298023224;
    if (forward > most) {
        forward = most;
    } else if (forward < 0.20000000298023224) {
        forward = 0.0f;
    }
    NuVecScale(&delta, &delta, forward);
    nuvec_s at;
    NuVecSub(&at, place, &delta);
    f32 seen;
    if (whole == 0.0f) {
        seen = size;
    } else {
        seen = (whole - forward) * size / whole;
    }
    nuvec_s scale;
    scale.z = seen;
    scale.y = seen;
    scale.x = seen;
    numtx_s matrix;
    NuMtxSetScale(&matrix, &scale);
    FUN_007ca7f0(&matrix, -(u16)(NuFmod(GameTimer.time, 20.0f) / 20.0 * 65536.0));
    NuMtxMulR(&matrix, &matrix, (numtx_s *)((u8 *)GameCam + 0xb8));
    NuMtxTranslate(&matrix, &at);
    NuSpecialDrawAtAlpha((nuhspecial_s *)&LEVEL_OBJECTS[which], &matrix, alpha, 0);
    if (LEVEL_OBJECTS[which + 1].exists) {
        NuMtxSetScale(&matrix, &scale);
        FUN_007ca7f0(&matrix, (u16)(NuFmod(GameTimer.time, 16.78f) / 16.780000686645508 * 65536.0));
        NuMtxMulR(&matrix, &matrix, (numtx_s *)((u8 *)GameCam + 0xb8));
        NuMtxTranslate(&matrix, &at);
        NuSpecialDrawAtAlpha((nuhspecial_s *)&LEVEL_OBJECTS[which + 1], &matrix, alpha, 0);
    }
    FUN_0083bf80(0);
}

struct CHEAT_s { // size 0x10
    i32 unk[4];
};

extern CHEAT_s g_unk00dfb180[];
extern i32 g_unk00ecb460; // the cheat for all magic
extern i32 g_unk00ecb464; // the cheat to push instead
extern i32 g_unk01058510; // the frame
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_0078b940(GameObject_s *object);
i32 FUN_0099e7b0(void); // what the last ray hit
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 unk, i32 scan_flags, u32 mask);

// What a player could lift, and which of it is seen.
struct MagicSeenIndy {
    u32 seen[12];
    u32 asked[1]; // 0x30, when each one was looked at
};

struct MagicChoiceIndy { // size 0x10
    GizmoMagic *gizmo;
    MagicPieceIndy *piece; // 0x04
    f32 distance;          // 0x08
    i32 index;             // 0x0c
};

#define SEEN(object) (*(MagicSeenIndy **)((u8 *)(object) + 0xa00))
#define CHOSEN(object) (*(GizmoMagic **)((u8 *)(object) + 0x1f4c))
#define CHOSEN_PIECE(object) (*(MagicPieceIndy **)((u8 *)(object) + 0x1f58))

// Finds the best thing to lift: the nearest one ahead that can be seen.
i32 FUN_007cd010(WORLDINFO_s *world, GameObject_s *object) {
    MagicChoiceIndy choices[384];
    GizmoManagerIndy *manager = (GizmoManagerIndy *)FUN_007ddc00(GIZMOS(world), force_gizmotype_id);
    f32 best_distance = 1000000000.0f;
    f32 oldest_time = 1000000000.0f;
    MagicChoiceIndy *best = NULL;
    MagicChoiceIndy *oldest = NULL;
    i32 count = 0;
    if (manager == NULL || object == NULL) {
        return 0;
    }
    i32 all =
        FUN_0078b940(object) || ((OBJ(object)->flags4c & 0x100) != 0 && g_unk00ecb460 != -1 && Cheat_IsOn(&g_unk00dfb180[g_unk00ecb460]));
    CHOSEN(object) = NULL;
    CHOSEN_PIECE(object) = NULL;
    u16 angle = OBJ(object)->angle;
    nuvec_s ahead;
    ahead.x = NuSinApprox(angle);
    ahead.z = NuCosApprox(angle);
    for (GizmoMagic *gizmo = (GizmoMagic *)manager->First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
        if (gizmo->user != NULL || gizmo->unka8 != 0) {
            continue;
        }
        if ((gizmo->flagse0 & 0x10) != 0 && ((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 4) == 0 && !all) {
            continue;
        }
        if (gizmo->stack != NULL) {
            if (gizmo->stack->count != 0 && gizmo != gizmo->stack->things[gizmo->stack->count - 1]) {
                if (gizmo->stack->moving || PIECES(gizmo)->state == 2) {
                    continue;
                }
                GizmoMagic *top = gizmo->stack->things[gizmo->stack->count - 1];
                if (top != NULL && ((PIECES(top)->flags & 7) != 0 || top->user != NULL)) {
                    continue;
                }
            }
        } else if (GizForce_Complete((GIZFORCE_s *)gizmo)) {
            continue;
        }
        if (FUN_007c9610(gizmo, object)) {
            continue;
        }
        nuvec_s delta;
        f32 distance = NuVecDistSqr(&gizmo->place, &OBJ(object)->centre, &delta);
        if (distance > gizmo->unkc0 * gizmo->unkc0) {
            continue;
        }
        if (gizmo->flagse0 & 0x400) {
            i32 index = 0;
            for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next, index++) {
                if (piece->unk14) {
                    continue;
                }
                MagicVecIndy place;
                piece->special->kind->GetPlace(&place);
                distance = NuVecDistSqr((nuvec_s *)&place, &OBJ(object)->centre, &delta);
                if (delta.z * ahead.z + delta.x * ahead.x < 0.0) {
                    continue;
                }
                choices[count].distance = distance;
                choices[count].gizmo = gizmo;
                choices[count].piece = piece;
                choices[count].index = index;
                count++;
            }
        } else {
            if (delta.z * ahead.z + delta.x * ahead.x < 0.0) {
                continue;
            }
            choices[count].distance = distance;
            choices[count].gizmo = gizmo;
            choices[count].piece = NULL;
            choices[count].index = PIECES(gizmo)->first != NULL ? 0 : -1;
            count++;
        }
    }
    if (SEEN(object) != NULL) {
        for (i32 i = 0; i < count; i++) {
            f32 time = (f32)SEEN(object)->asked[choices[i].index];
            if (oldest_time > time) {
                oldest_time = time;
                oldest = &choices[i];
            }
        }
        if (oldest != NULL) {
            SEEN(object)->asked[oldest->index] = g_unk01058510;
            GizmoMagic *gizmo = oldest->gizmo;
            u32 bit = 1 << (oldest->index & 31);
            i32 word = oldest->index >> 5;
            if (gizmo->flagse0 & 0x800) {
                SEEN(object)->seen[word] &= ~bit;
                nuvec_s move;
                if (oldest->piece != NULL) {
                    MagicVecIndy place;
                    oldest->piece->special->kind->GetPlace(&place);
                    NuVecSub(&move, (nuvec_s *)&place, &OBJ(object)->centre);
                    if (NewRayCastScaleYMask(&OBJ(object)->centre, &move, 0.0f, 1.0f, 0, 0, 0xffff)) {
                        if (FUN_0099e7b0() != -1 && oldest->piece->data->id == FUN_0099e7b0()) {
                            SEEN(object)->seen[word] |= bit;
                        }
                    } else {
                        SEEN(object)->seen[word] |= bit;
                    }
                } else {
                    NuVecSub(&move, &gizmo->place, &OBJ(object)->centre);
                    if (NewRayCastScaleYMask(&OBJ(object)->centre, &move, 0.0f, 1.0f, 0, 0, 0xffff)) {
                        if ((gizmo->flags & 0x40) != 0 && FUN_0099e7b0() != -1) {
                            for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                                if (piece->data->id == FUN_0099e7b0()) {
                                    SEEN(object)->seen[word] |= bit;
                                    break;
                                }
                            }
                        }
                    } else {
                        SEEN(object)->seen[word] |= bit;
                    }
                }
            } else {
                SEEN(object)->seen[word] |= bit;
            }
        }
    }
    for (i32 i = 0; i < count; i++) {
        i32 index = choices[i].index;
        if (SEEN(object) != NULL && index != -1 && (SEEN(object)->seen[index >> 5] & (1 << (index & 31))) == 0) {
            continue;
        }
        if (best_distance > choices[i].distance) {
            best_distance = choices[i].distance;
            best = &choices[i];
        }
    }
    if (best != NULL) {
        CHOSEN(object) = best->gizmo;
        CHOSEN_PIECE(object) = best->piece;
    }
    return 0;
}

// What a part that flies needs to know.
struct MagicPartIndy { // size 0xf4
    numtx_s *matrix;
    u8 pad04[4];
    nuvec_s *velocity;   // 0x08
    GameObject_s *owner; // 0x0c
    u8 pad10[4];
    f32 radius;     // 0x14
    f32 end_radius; // 0x18
    f32 gravity;    // 0x1c
    u8 pad20[4];
    nuhspecial_s *special; // 0x24
    u8 pad28[4];
    u32 flags; // 0x2c
    u8 pad30[0x44 - 0x30];
    void (*collide)(PART_s *part);       // 0x44
    void (*kill)(PART_s *part, i32 unk); // 0x48
    u8 pad4c[0xa0 - 0x4c];
    f32 time_step; // 0xa0
    i32 group;     // 0xa4
    u8 pada8[0xf4 - 0xa8];
};

extern MagicPartIndy g_unk00ed5a10; // the defaults
PART_s *FUN_00a830b0(MagicPartIndy *part, i32 unk);
void FUN_008fa8f0(PART_s *part);
void FUN_007c7b40(nuvec_s *out, nuvec_s *from, nuvec_s *to, nuvec_s *speed, f32 how_fast, f32 gravity);
extern "C" numtx_s vumtx_identity;
numtx_s *NuSpecialGetMtx(nuhspecial_s *special);
nuvec_s *NuSpecialGetPos(nuhspecial_s *special);

#define FIRST_SPECIAL(gizmo) ((nuhspecial_s *)&PIECES(gizmo)->first->special->kind->special)
#define THROW_AT(object) (*(ItemObjIndy **)((u8 *)(object) + 0x17b0))

// Throws the lifted thing at somebody.
PART_s *FUN_007cd920(GameObject_s *object, GizmoMagic *gizmo, f32 speed, f32 gravity, i32 unk) {
    nuhspecial_s *special = FIRST_SPECIAL(gizmo);
    numtx_s *matrix = NuSpecialGetMtx(special);
    if (object == NULL || THROW_AT(object) == NULL) {
        return NULL;
    }
    nuvec_s velocity;
    FUN_007c7b40(&velocity, (nuvec_s *)&matrix->m30, &THROW_AT(object)->centre, &v000, speed, gravity);
    MagicPartIndy part = g_unk00ed5a10;
    part.matrix = matrix;
    part.velocity = &velocity;
    part.end_radius = 0.15f;
    part.radius = 0.15f;
    part.gravity = gravity;
    part.special = special;
    part.flags = 0xc39b;
    part.owner = object;
    part.group = ((u8 *)object)[0x6f];
    part.collide = FUN_008fa8f0;
    part.kill = PartKill_ForceThrow;
    part.time_step = FRAMETIME;
    PART_s *thrown = FUN_00a830b0(&part, -1);
    NewRumble(PAD(object), 0.5f, 0);
    GameAudio_PlaySfx(0xe4, &OBJ(object)->centre, 0, 0);
    FUN_009139b0(gizmo->anim_set, 0);
    gizmo->flags |= 0x4000;
    return thrown;
}

i32 GameAnimSet_JumpToEnd(struct GAMEANIMSET_s *set);

// A shot hits it.
static __declspec(noinline) i32 FUN_007cda80(GizmoMagic *gizmo, i32 who) {
    if (!gizmo->active || (gizmo->flags & 0x4000) != 0) {
        return 0;
    }
    if (gizmo->flagse0 & 0x100) {
        gizmo->flags |= 0x2000;
    } else if (gizmo->flagse0 & 0x200) {
        if (gizmo->unkfa != -1 && (gizmo->flagse0 & 0x20) != 0 && gizmo->anim_set != NULL) {
            for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                MagicVecIndy place;
                piece->special->kind->GetPlace(&place);
            }
        }
        GameAnimSet_JumpToEnd((GAMEANIMSET_s *)gizmo->anim_set);
        FUN_007cc6b0(gizmo, 3);
        FUN_009139b0(gizmo->anim_set, 0);
        gizmo->flags |= 0x4000;
    } else {
        return 0;
    }
    if (who != -1 && (OBJ(Player[who])->flags4c & 0x100) != 0) {
        NewBuzz(PAD(Player[who]), 0.1f, 0);
    }
    return 1;
}

extern nuvec_s v001;
extern "C" void NuVecRotateY(nuvec_s *out, nuvec_s *in, i32 angle);
void FUN_007c4ba0(nuvec_s *out, nuvec_s *from, nuvec_s *to, f32 rate);
extern f32 g_unk00ec7520;
extern f32 g_unk00ec7528;
extern f32 g_unk00ec7584;

struct RingTargetIndy {
    u8 pad00[0x10];
    nuvec_s place; // 0x10
    i32 angle;     // 0x1c
};

// Moves a character that a ring has caught.
i32 FUN_007cdc20(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    for (i32 i = 0; i < 4; i++) {
        MagicRingIndy *ring = &RINGS[i];
        if (ring->kind == 5 && ring->target != NULL) {
            MagicVecIndy delta;
            NuVecSub((nuvec_s *)&delta, &((RingTargetIndy *)ring->target)->place, &object->centre);
            delta.y = 0.0f;
            NuVecNorm((nuvec_s *)&delta, (nuvec_s *)&delta);
            OBJ_F32(object, 0x1d44) = SeekValF(OBJ_F32(object, 0x1fd8), delta.x, g_unk00ec7584 * 5.0);
            OBJ_F32(object, 0x1d4c) = SeekValF(OBJ_F32(object, 0x1fe0), delta.z, g_unk00ec7584 * 5.0);
        } else if (ring->kind == 6 && ring->target != NULL) {
            MagicVecIndy way;
            NuVecRotateY((nuvec_s *)&way, &v001, ((RingTargetIndy *)ring->target)->angle);
            MagicVecIndy fast;
            fast.x = way.x * 3.0;
            fast.y = way.y * 3.0;
            fast.z = way.z * 3.0;
            way = fast;
            OBJ_F32(object, 0x1d44) = SeekValF(OBJ_F32(object, 0x1fd8), way.x, g_unk00ec7584 * 5.0);
            OBJ_F32(object, 0x1d4c) = SeekValF(OBJ_F32(object, 0x1fe0), way.z, g_unk00ec7584 * 5.0);
        } else if ((((u8 *)object)[0x1d0c] & 0x10) != 0 && object->context == g_unk00ec6fa0) {
            OBJ_F32(object, 0x800) += FRAMETIME;
            MagicVecIndy delta;
            NuVecSub((nuvec_s *)&delta, (nuvec_s *)((u8 *)object + 0x2108), &object->centre);
            NuVecNorm((nuvec_s *)&delta, (nuvec_s *)&delta);
            f32 weight = *(f32 *)(CONFIG(object) + 0x194);
            delta.y += weight + weight;
            MagicVecIndy speed;
            NuVecScale((nuvec_s *)&speed, (nuvec_s *)&delta, g_unk00ec7528);
            if (object->centre.y + 0.10000000149011612 > OBJ_F32(object, 0x210c)) {
                FUN_007c4ba0((nuvec_s *)((u8 *)object + 0x1fd8), (nuvec_s *)((u8 *)object + 0x1fd8), (nuvec_s *)&speed,
                             g_unk00ec7584 * 5.0);
            } else {
                OBJ_F32(object, 0x1fdc) = SeekValF(OBJ_F32(object, 0x1fdc), speed.y, g_unk00ec7584 * 5.0);
            }
            if ((object->on_ground != 0 || ((u8 *)object)[0x2184] != 0) &&
                object->centre.y + 0.10000000149011612 > OBJ_F32(object, 0x210c)) {
                OBJ_U32(object, 0x1d0c) &= ~0x10;
                FUN_007afbd0(&object->cursor, -1);
            }
            return 1;
        } else if (ring->kind == 7 && ring->target != NULL) {
            MagicVecIndy delta;
            NuVecSub((nuvec_s *)&delta, &((RingTargetIndy *)ring->target)->place, &object->centre);
            NuVecNorm((nuvec_s *)&delta, (nuvec_s *)&delta);
            MagicVecIndy speed;
            NuVecScale((nuvec_s *)&speed, (nuvec_s *)&delta, g_unk00ec7528);
            FUN_007c4ba0((nuvec_s *)((u8 *)object + 0x1fd8), (nuvec_s *)((u8 *)object + 0x1fd8), (nuvec_s *)&speed, g_unk00ec7584 * 50.0);
            nuvec_s unused;
            if (NuVecDist(&object->centre, &((RingTargetIndy *)ring->target)->place, &unused) < 0.05000000074505806) {
                FUN_007afbd0(&object->cursor, -1);
            }
            return 1;
        } else if (ring->active != 0) {
            u16 angle = object->angle;
            OBJ_F32(object, 0x1d44) = -NuSinApprox(angle) * g_unk00ec7584;
            OBJ_F32(object, 0x1d4c) = -NuCosApprox(angle) * g_unk00ec7584;
        }
    }
    return 1;
}

void FUN_008cb290(GameObject_s *object, nuvec_s *position);

// The one in the air looks at who holds it.
i32 FUN_007cbc00(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    ItemObjIndy *other = object->move_target;
    if (other != NULL && g_unk00ec6f90 != -1 && other->context == g_unk00ec6f90 && (other->flags1a3c & 0x80) == 0 &&
        (other->flags1a3c & 0x300) == 0 && (OBJ_F32(object, 0x1fd8) != 0.0f || OBJ_F32(object, 0x1fe0) != 0.0f)) {
        if ((object->flags48 & 0x40000) == 0) {
            u16 angle = (u16)(FUN_007c9c70(OBJ_F32(object, 0x1fd8), OBJ_F32(object, 0x1fe0)) * -10430.3779296875);
            object->angle = 0x8000 - angle;
        }
        if (object->unk0858 == 4 && g_unk00ecb464 != -1 && Cheat_IsOn(&g_unk00dfb180[g_unk00ecb464]) && (object->flags48 & 0x40000) == 0) {
            object->angle += 0x8000;
        }
        return 0;
    }
    FUN_008cb290(object_, NULL);
    return 0;
}

extern i32 g_unk00ec6f94; // the context in the air
extern i32 g_unk010599b8;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern i32 *g_unk0105c694; // the angle of the hit
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
i32 FUN_007c8e00(GameObject_s *object, GameObject_s *a, GameObject_s *b);
void FUN_007f5260(void *camera);

struct ArcadeIndy {
    void FUN_0089f980(GameObject_s *who, GameObject_s *object, i32 unk);
};

extern ArcadeIndy g_unk0105d798;

#define ANGLE_TO(from, to) ((u16)(FUN_007c9c70((to)->centre.x - (from)->centre.x, (to)->centre.z - (from)->centre.z) * 10430.3779296875))
#define TEAMS(object) (*(u64 *)((u8 *)(object) + 0x2138))
#define ENEMIES(object) (*(u64 *)((u8 *)(object) + 0x2140))

// Somebody who flies through the air knocks others over.
void FUN_007cb4e0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (g_unk00ec6f94 == -1 || object->context != g_unk00ec6f94) {
        return;
    }
    ItemObjIndy *holder = object->move_target;
    if ((holder == NULL || holder->context != g_unk00ec6f90) && object->unk0858 == 5 && object->timer > 1.0f) {
        FUN_007afbd0(&object->cursor, -1);
        return;
    }
    if (holder == NULL || g_unk00ec6f90 == -1 || holder->context != g_unk00ec6f90 || (holder->flags1a3c & 0x100) != 0 ||
        (object->flags1a3c & 0x80) != 0 || (object->flags1a3c & 0x200) != 0) {
        return;
    }
    if (object->unk0858 == 4 && g_unk00ecb464 != -1 && Cheat_IsOn(&g_unk00dfb180[g_unk00ecb464])) {
        if ((TEAMS(holder) & ENEMIES(object)) == 0) {
            return;
        }
        i32 angle = ANGLE_TO(object, holder);
        g_unk0105c694 = &angle;
        if (ObjHitObj(NULL, object_, -1, 0, 0, 1) != 2) {
            return;
        }
        NewRumble(PAD(holder), 0.5f, 0);
        NewBuzz(PAD(holder), 0.1f, 0);
        if (holder->flags4c & 0x100) {
            FUN_007f5260(*(void **)((u8 *)holder + 0x1cac));
        }
        return;
    }
    if (g_unk010599b8 == 0) {
        return;
    }
    ItemObjIndy *other = OBJ(Obj);
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other = (ItemObjIndy *)((u8 *)other + 0x22d0)) {
        if (FUN_007c8e00((GameObject_s *)other, object_, (GameObject_s *)holder) == 0 || (TEAMS(other) & ENEMIES(object)) == 0) {
            continue;
        }
        i32 angle = ANGLE_TO(object, other);
        g_unk0105c694 = &angle;
        if (ObjHitObj(NULL, (GameObject_s *)other, -1, 0, 0, 1) == 2) {
            g_unk0105d798.FUN_0089f980((GameObject_s *)holder, (GameObject_s *)other, 0);
            NewRumble(PAD(holder), 0.5f, 0);
            NewBuzz(PAD(holder), 0.1f, 0);
            if (holder->flags4c & 0x100) {
                FUN_007f5260(*(void **)((u8 *)holder + 0x1cac));
            }
        }
    }
}

#define HEAD_ANGLE(object, other)                                                                                                          \
    ((u16)(FUN_007c9c70((object)->centre.x - (other)->centre.x, (object)->centre.z - (other)->centre.z) * 10430.3779296875))
#define SPEED_X(object) OBJ_F32(object, 0x1d44)
#define SPEED_Z(object) OBJ_F32(object, 0x1d4c)

// Where somebody in the air moves.
i32 FUN_007cb840(GameObject_s *object_, i32 unk, i32 unk2, i32 unk3, f32 *rate) {
    ItemObjIndy *object = OBJ(object_);
    ItemObjIndy *holder = object->move_target;
    if (holder == NULL) {
        SPEED_Z(object) = 0.0f;
        SPEED_X(object) = 0.0f;
        return 1;
    }
    if ((holder->flags1a3c & 0x80) == 0 && (holder->flags1a3c & 0x100) == 0) {
        if (holder->flags1a3c & 0x400) {
            return 1;
        }
        if (object->unk0858 == 4 && g_unk00ecb464 != -1 && Cheat_IsOn(&g_unk00dfb180[g_unk00ecb464])) {
            u16 angle = HEAD_ANGLE(object, holder);
            SPEED_X(object) = -NuSinApprox(angle) * g_unk00ec7520;
            SPEED_Z(object) = -NuCosApprox(angle) * g_unk00ec7520;
            return 1;
        }
        i32 angle;
        ItemObjIndy *near_one = NULL;
        if ((g_unk010599b8 != 0 || (((u8 *)object)[0x1d0c] & 1) != 0) && (object->flags4c & 0x100) != 0 &&
            (holder->flags1a3c & 0x300) == 0 && (holder->flags1a3c & 0x80) == 0) {
            ItemObjIndy *other = OBJ(Obj);
            for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other = (ItemObjIndy *)((u8 *)other + 0x22d0)) {
                if (FUN_007c8e00((GameObject_s *)other, object_, (GameObject_s *)holder)) {
                    near_one = other;
                }
            }
        }
        if (near_one != NULL) {
            angle = HEAD_ANGLE(near_one, object);
        } else {
            if (holder->flags1a3c & 0x400) {
                return 1;
            }
            angle = HEAD_ANGLE(object, holder);
        }
        u16 way = angle;
        SPEED_X(object) = NuSinApprox(way) * g_unk00ec7520;
        SPEED_Z(object) = NuCosApprox(way) * g_unk00ec7520;
        return 1;
    }
    SPEED_Z(object) = 0.0f;
    SPEED_X(object) = 0.0f;
    if (g_unk00ec6f90 == -1 || holder->context != g_unk00ec6f90 || holder->phase != 1) {
        return 1;
    }
    nuvec_s place;
    place.x = holder->cursor.x;
    place.z = holder->cursor.z;
    nuvec_s delta;
    f32 distance = NuVecDistSqr(&place, &object->head, &delta);
    if (distance > 0.01f) {
        if (distance < 0.04f) {
            distance = (FUN_007c9990(distance) - 0.10000000149011612) / 0.10000000149011612;
            if (distance <= 0.0f) {
                *rate = 20.0f;
                return 3;
            }
        }
        NuVecNorm(&delta, &delta);
        NuVecScale((nuvec_s *)&SPEED_X(object), &delta, 1.0f);
    }
    *rate = 20.0f;
    return 3;
}

extern "C" void EdFileRead(void *buffer, i32 size);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
extern "C" i8 EdFileReadChar(void);
i32 FUN_007dd7d0(char *name); // reads a name
void FUN_00961700(GameAnimSetIndy *set, WORLDINFO_s *world, void *read, i32 version, char *type, char *name, i32 unk);

struct MagicBlowupMakerIndy {
    MagicBlowupMakerIndy(i32 a, i32 b);

    static void *operator new(size_t size) {
        return g_unk00f125e4->FUN_00a32530(0x24, 4, 0);
    }

    static void operator delete(void *memory) {
        g_unk00f125e4->Free(memory, 0x24, 0);
    }
};

i32 GizmoMagic::FUN_007cc040(WORLDINFO_s *world, i32 version) {
    char *name = (char *)this + 0x1c;
    nuvec_s unused;
    char sound[0x40];
    char broken_name[0x40];
    char old[0x20];
    if (version < 18) {
        EdFileRead(name, 0x10);
    } else {
        FUN_007dd7d0(name);
    }
    EdFileReadNuVec(&position);
    if (version == 1) {
        EdFileReadNuVec(&unused);
    }
    unkb0 = EdFileReadFloat();
    if (version >= 8) {
        unkb8 = EdFileReadFloat();
    }
    unkc0 = EdFileReadFloat();
    if (version == 1) {
        EdFileReadNuVec(&unused);
        EdFileReadShort();
    }
    flagse0 = EdFileReadInt();
    if (version <= 12) {
        flagse0 |= 0x800;
    }
    unke8 = EdFileReadChar();
    if (version >= 11) {
        order = EdFileReadChar();
        if (version == 11 && order != 0) {
            order = 1 << (order - 1);
        }
    }
    unkf0 = EdFileReadChar();
    if (version == 1) {
        EdFileReadChar();
    }
    FUN_00961700(anim_set, world, (void *)FUN_007c91c0, version, "GizMagic", name, 1);
    forward_speed = EdFileReadFloat();
    back_speed = EdFileReadFloat();
    if (version >= 6) {
        unkd0 = EdFileReadFloat();
    }
    delta.z = version >= 7 ? EdFileReadFloat() : 1.0f;
    if (version >= 3) {
        delta.y = EdFileReadFloat();
    }
    unkfa = -1;
    if (version >= 4) {
        if (version >= 5) {
            i32 length = EdFileReadChar();
            if (length != 0) {
                EdFileRead(old, length);
                unkfa = -1;
            }
        } else {
            unkfa = EdFileReadShort();
        }
        studs = EdFileReadShort();
        stud_angle_x = EdFileReadShort();
        stud_angle_y = EdFileReadShort();
        EdFileReadNuVec(&stud_place);
    }
    if (version >= 10) {
        reach = EdFileReadFloat();
    } else if (*(u8 **)((u8 *)world + 0x134) != NULL && ((*(u8 **)((u8 *)world + 0x134))[0xc0] & 1) != 0) {
        reach = 12.0f;
    } else {
        reach = 1.75f;
    }
    sfx[0] = -1;
    sfx[1] = -1;
    sfx[2] = -1;
    if (version >= 14) {
        if (FUN_007dd7d0(sound)) {
            sfx[0] = g_unk01096610->GetSfxId(sound);
        }
        if (FUN_007dd7d0(sound)) {
            sfx[1] = g_unk01096610->GetSfxId(sound);
        }
        if (FUN_007dd7d0(sound)) {
            sfx[2] = g_unk01096610->GetSfxId(sound);
        }
    }
    if (version <= 14) {
        sfx[0] = -1;
        sfx[1] = -1;
        sfx[2] = -1;
    }
    unk118 = version >= 17 ? EdFileReadFloat() : 1.0f;
    if (flagse0 & 0x40) {
        FUN_007cbde0(this);
    }
    if (version > 19) {
        memset(broken_name, 0, sizeof(broken_name));
        if (FUN_007dd7d0(broken_name) > 0 && blowup == NULL) {
            blowup = (MagicBlowupIndy *)new MagicBlowupMakerIndy(0, 0);
            if (blowup != NULL) {
                NuStrNCpy(blowup->name, broken_name, 0x20);
                flags |= 0x100;
            }
        }
    }
    return version > 18;
}

struct MagicFileIndy {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual i32 Version(); // 0x40
};

struct SfxTableIndy {
    char *FUN_00989f90(i32 id); // the name of a sound
    i32 FUN_00989f60(i32 id);   // whether it goes on and on
};

void FUN_007dd5c0(void *data, i32 size); // these write to the file of the level editor
void FUN_007dd5e0(f32 value);
void FUN_007dd600(i32 value);
void FUN_007dd680(i8 value);
void FUN_007dd6c0(nuvec_s *value);
void FUN_007dd750(char *name);
void FUN_00961800(GameAnimSetIndy *set, i32 unk, i32 version);

#define VERSION(gizmo) ((*(MagicFileIndy **)((u8 *)(gizmo) + 0x14))->Version())
#define SFX_TABLE ((SfxTableIndy *)g_unk01096610)

i32 GizmoMagic::FUN_007cc3f0(i32 unk) {
    if (VERSION(this) < 18) {
        FUN_007dd5c0((u8 *)this + 0x1c, 0x10);
    } else {
        FUN_007dd750((char *)this + 0x1c);
    }
    FUN_007dd6c0(&position);
    FUN_007dd5e0(unkb0);
    if (VERSION(this) >= 8) {
        FUN_007dd5e0(unkb8);
    }
    FUN_007dd5e0(unkc0);
    FUN_007dd600(flagse0);
    FUN_007dd680(unke8);
    if (VERSION(this) >= 11) {
        FUN_007dd680(order);
    }
    FUN_007dd680(unkf0);
    FUN_00961800(anim_set, (i32)FUN_007c9300, VERSION(this));
    FUN_007dd5e0(forward_speed);
    FUN_007dd5e0(back_speed);
    if (VERSION(this) >= 6) {
        FUN_007dd5e0(unkd0);
    }
    if (VERSION(this) >= 7) {
        FUN_007dd5e0(delta.z);
    }
    if (VERSION(this) >= 3) {
        FUN_007dd5e0(delta.y);
    }
    if (VERSION(this) >= 4) {
        if (VERSION(this) >= 5) {
            FUN_007dd680(0);
        } else {
            FUN_007dd640(unkfa);
        }
        FUN_007dd640(studs);
        FUN_007dd640(stud_angle_x);
        FUN_007dd640(stud_angle_y);
        FUN_007dd6c0(&stud_place);
    }
    if (VERSION(this) >= 10) {
        FUN_007dd5e0(reach);
    }
    if (VERSION(this) >= 14) {
        FUN_007dd750(SFX_TABLE->FUN_00989f90(sfx[0]));
        FUN_007dd750(SFX_TABLE->FUN_00989f90(sfx[1]));
        FUN_007dd750(SFX_TABLE->FUN_00989f90(sfx[2]));
    }
    if (VERSION(this) >= 17) {
        FUN_007dd5e0(unk118);
    }
    if (VERSION(this) > 19) {
        if (blowup != NULL && blowup->blowup != NULL) {
            FUN_007dd750((char *)blowup->blowup + 0x1c);
        } else {
            FUN_007dd750("");
        }
    }
    return VERSION(this) > 18;
}

GizmoSaveIndy *GizmoMagicManager::FUN_007cc6f0(i32 unk) {
    GizmoSaveIndy *save = NULL;
    if (Links()->FUN_005f07d0()) {
        save = new GizmoSaveIndy(7);
        if (save != NULL) {
            save->lists[0]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[1]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[2]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[3]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[4]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[5]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[6]->FUN_007de0a0(Links()->FUN_005f07d0());
        }
    }
    return save;
}

void GizmoMagicManager::FUN_007cc7f0(i32 unk, GizmoSaveIndy *save) {
    FUN_007c9320(unk, save);
    if (save == NULL) {
        return;
    }
    i32 index = 0;
    for (GizmoMagic *gizmo = (GizmoMagic *)First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next(), index++) {
        save->lists[0]->FUN_007de130(index, gizmo->visible);
        save->lists[1]->FUN_007de130(index, gizmo->active);
        save->lists[2]->FUN_007de130(index, gizmo->rewarded);
        save->lists[3]->FUN_007de130(index, gizmo->socket_hidden);
        save->lists[4]->FUN_007de130(index, gizmo->released);
        save->lists[5]->FUN_007de130(index, gizmo->pending);
        save->lists[6]->FUN_007de130(index, gizmo->destroyed);
    }
}

void GizmoMagicManager::FUN_007cc8f0(WORLDINFO_s *world, GizmoSaveIndy *save) {
    i32 index = 0;
    for (GizmoMagic *gizmo = (GizmoMagic *)First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next(), index++) {
        gizmo->Reset(world);
        if (save != NULL) {
            gizmo->visible = save->lists[0]->FUN_007de170(index);
            gizmo->active = save->lists[1]->FUN_007de170(index);
            gizmo->rewarded = save->lists[2]->FUN_007de170(index);
            gizmo->socket_hidden = save->lists[3]->FUN_007de170(index);
            gizmo->released = save->lists[4]->FUN_007de170(index);
            gizmo->pending = save->lists[5]->FUN_007de170(index);
            gizmo->destroyed = save->lists[6]->FUN_007de170(index);
        }
        i32 which = gizmo->unke8;
        if (which >= 0 && which < 8) {
            gizmo->stack = &stacks[which];
            gizmo->stack->how_many++;
        } else {
            gizmo->stack = NULL;
        }
    }
}

void FUN_007fc570(WORLDINFO_s *world, MagicBlowupIndy *blowup, nuvec_s *place);

// It breaks to pieces: every object by itself or all of it at once.
void GizmoMagic::FUN_007ccd60(i32 world) {
    if (flagse0 & 0x200) {
        if (anim_set != NULL) {
            for (MagicPieceIndy *piece = PIECES(this)->first; piece != NULL; piece = piece->next) {
                MagicVecIndy at;
                piece->special->kind->GetPlace(&at);
                FUN_007fc570((WORLDINFO_s *)world, blowup, (nuvec_s *)&at);
            }
        }
    } else {
        FUN_007fc570((WORLDINFO_s *)world, blowup, &place);
    }
    FUN_009139b0(anim_set, 0);
}

void FUN_00913e20(GameAnimSetIndy *set, i32 axis, f32 height);
i32 MatrixReflection(numtx_s *in, i32 axis, f32 height, f32 water, numtx_s *out);
void FUN_00644990(i32 unk); // starts to draw what the water shows
void FUN_006449c0(void);

void GizmoMagicManager::FUN_007cce80(WORLDINFO_s *world, i32 unk) {
    for (GizmoMagic *gizmo = (GizmoMagic *)First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
        if (!gizmo->active || (gizmo->flags & 0x20) == 0) {
            continue;
        }
        if (gizmo->room >= 0 && (*(u8 **)((u8 *)world + 0x320))[gizmo->room] == 0) {
            continue;
        }
        FUN_0083bf90();
        if (gizmo->flagse0 & 4) {
            FUN_00913e20(gizmo->anim_set, 2, gizmo->delta.y);
        }
        if ((gizmo->flagse0 & 0x1000) == 0) {
            FUN_0083bf80(0);
        }
        if ((gizmo->flagse0 & 0x40) == 0 || (gizmo->flags & 0x200) == 0) {
            continue;
        }
        MagicPieceIndy *piece = PIECES(gizmo)->first;
        if (piece == NULL) {
            continue;
        }
        numtx_s matrix;
        piece->special->kind->GetMatrix(&matrix);
        NuSpecialDrawAt((nuhspecial_s *)gizmo->broken, &matrix, 0);
        if (gizmo->flagse0 & 4) {
            numtx_s mirrored;
            f32 height = gizmo->delta.y + matrix.m31;
            if (MatrixReflection(&matrix, 2, height, *(f32 *)(*(u8 **)((u8 *)WORLD + 0x130) + 0x12c), &mirrored)) {
                FUN_00644990(0);
                NuSpecialDrawAt((nuhspecial_s *)gizmo->broken, &mirrored, 0);
                FUN_006449c0();
            }
        }
    }
    FUN_0083bf90();
}

i32 GameAnimSet_JumpToStart(struct GAMEANIMSET_s *set);
void FUN_00912bd0(GameAnimSetIndy *set);
void FUN_00913cc0(GameAnimSetIndy *set);

void GizmoMagic::FUN_007cfd40(i32 on) {
    if (on && !visible) {
        GameAnimSet_JumpToStart((GAMEANIMSET_s *)anim_set);
    }
    visible = on != 0;
    if (on) {
        flags &= 0xffffbfeb;
        hold_timer = 0.0f;
        shake_timer = 0.0f;
        if (flagse0 & 8) {
            flags &= ~0x80;
        }
        flags &= 0xffffe1ff;
        FUN_00912bd0(anim_set);
        place = position;
        delta.x = 1.0f;
        FUN_00913150(anim_set, &place, &delta.x, 0, 3, 1, 1, 1);
        FUN_009125e0(anim_set, 0);
    } else {
        FUN_00913cc0(anim_set);
    }
}

struct NUGSCN_s;
i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *place);

void GizmoMagic::FUN_007cfe30(WORLDINFO_s *world) {
    speed = 1.0f;
    active = 1;
    visible = 1;
    hold_timer = 0.0f;
    flags &= 0xfff88127;
    shake_timer = 0.0f;
    unka8 = 0;
    if (anim_set == NULL) {
        return;
    }
    for (MagicPieceIndy *piece = PIECES(this)->first; piece != NULL; piece = piece->next) {
        MagicPieceDataIndy *data = piece->data;
        data->id = -1;
        if (world != NULL && *(i32 *)((u8 *)world + 0x1a8) != 0 && (data->flags & 1) == 0 && piece->special != NULL) {
            data->id = ((GunBlowupPartsIndy *)piece->special)->FUN_008062d0();
            if (data->id != -1) {
                flags |= 0x40;
            }
        }
    }
    if (world != NULL && *(NUGSCN_s **)((u8 *)world + 0x184) != NULL) {
        room = NuPortalWhichRoom(*(NUGSCN_s **)((u8 *)world + 0x184), &position);
    } else {
        room = -1;
    }
    FUN_00913790(anim_set, &v000);
    delta.x = 1.0f;
    place = position;
    FUN_00913150(anim_set, &place, &delta.x, 0, 3, 1, 1, 1);
    FUN_00912bd0(anim_set);
}

extern i32 g_unk00ec6fa4; // the context when somebody was let go
extern i32 g_unk00ec6f8c; // the context of throwing
extern i32 g_unk00ec6f98; // the context of holding a shot
extern i16 g_unk00ec7f80;
extern f32 g_unk00ec74f0;
extern f32 g_unk00ec75ac;
extern f32 g_unk00ec75b0;
extern f32 g_unk00ec75b4;
extern f32 g_unk00ec75b8;
extern f32 g_unk00ec75bc;
extern f32 g_unk00ec75c0;
extern f32 g_unk00ec75c4;
extern f32 g_unk00ec75c8;
extern f32 g_unk00ec7580;
extern f32 g_unk010599d4;
extern i32 g_unk01059bc0;
extern i32 MiniCutCam;
extern i32 g_unk00ec7a14;
extern i32 g_unk00ec7028;
extern i16 g_unk00ec7fa0;
u16 SeekRot(u16 angle, u16 target, f32 rate);
f32 FUN_00913810(GameAnimSetIndy *set); // how far it has come
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *place, i32 unk);
void FUN_007c8450(GameObject_s *object);
i32 FUN_008b0470(GameObject_s *object, i32 kind);
void FUN_008b1680(char *object, i32 target, i32 kind);
GizmoMagic *FUN_008b0ee0(GameObject_s *object);
MagicPieceIndy *FUN_008b07a0(GameObject_s *object);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
void FUN_00785dc0(GameObject_s *object);
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

#define CONTEXT_FLAGS(context) (*(u64 *)((u8 *)CInfo + (context) * 0x10 + 8))
#define SPEED(object) ((nuvec_s *)((u8 *)(object) + 0x1fd8))
#define SPIN(object) OBJ_F32(object, 0x818)
#define SPIN_AXIS(object) (((u8 *)(object))[0x1aa5]) // 1 forwards, 3 sideways
#define ANGLE_FORWARD(object) OBJ_U16(object, 0x840)
#define ANGLE_SIDE(object) OBJ_U16(object, 0x844)

// Starts to lift something, goes on with it and lets go. `start` is set when
// the button goes down, `held` while it stays down.
void FUN_007ce1f0(GameObject_s *object_, i32 start, i32 held) {
    if (g_unk00ec6f88 == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
    i32 asked = (OBJ_U32(object, 0x1cfc) >> 25) & 1;
    OBJ_U32(object, 0x1cfc) &= ~0x2000000;
    i16 context = object->context;
    if (context == g_unk00ec6fa4) {
        i32 level = 0;
        MagicVecIndy way;
        way.x = SPEED(object)->x;
        way.z = SPEED(object)->z;
        way.w = 1.0f;
        way.y = 0.0f;
        i32 enough = (i32)(g_unk00ec75b8 * 182.0);
        u16 angle;
        if (SPIN_AXIS(object) == 1) {
            angle = ANGLE_FORWARD(object);
        } else if (SPIN_AXIS(object) == 3) {
            angle = ANGLE_SIDE(object);
        }
        if (way.FUN_004189f0() < g_unk00ec74f0) {
            i32 turn = angle & 0xffff;
            if (turn >= 0x8000) {
                turn -= 0x10000;
            }
            if (turn < enough) {
                level = 1;
            }
        }
        if (SPIN_AXIS(object) == 3) {
            ((u8 *)object)[0x1ee2] = 3;
            OBJ_U16(object, 0x2180) = 0;
        } else if (SPIN_AXIS(object) == 1) {
            ((u8 *)object)[0x1ee2] = 0;
            OBJ_U16(object, 0x2182) = 0;
        }
        if (g_unk00ec75b4 > SPEED(object)->y) {
            f32 fall = SPEED(object)->y;
            fall = fall >= 0.0f ? fall : -fall;
            FUN_007c4ba0((nuvec_s *)&way, (nuvec_s *)&way, &v000, (fall + 0.0f) * g_unk00ec75b0);
            angle = SeekRot(angle, 0, g_unk00ec75ac);
            SPEED(object)->x = way.x;
            SPEED(object)->z = way.z;
            OBJ_U16(object, 0x1fc6) = g_unk00ec7b0c;
        } else {
            angle += (u16)(SPIN(object) * 182.0);
        }
        if (SPIN_AXIS(object) == 1) {
            OBJ_U16(object, 0x2180) = angle;
            ANGLE_FORWARD(object) = angle;
        } else if (SPIN_AXIS(object) == 3) {
            OBJ_U16(object, 0x2182) = angle;
            ANGLE_SIDE(object) = angle;
        }
        object->timer -= FRAMETIME;
        if (object->on_ground != 0 || object->timer <= 0.0f || level) {
            FUN_007afbd0(&object->cursor, -1);
        }
        return;
    }
    if (context == g_unk00ec6f88) {
        if ((held || (((u8 *)object->pad)[0x5a] & 4) != 0) && CHOSEN(object) != NULL && FUN_007a3500(object_, 1, 0, 0, 1) != NULL) {
            GizmoMagic *gizmo = CHOSEN(object);
            i32 useful;
            if (GizForce_Complete((GIZFORCE_s *)gizmo)) {
                useful = 0;
            } else {
                useful = FUN_007c9610(gizmo, object_) == 0;
            }
            AlertSurroundingCreatures(object_, &object->centre, 0);
            if (useful && (object->flags4c & 0x100) != 0 && ((u8 *)object)[0x218b] != 0 && OBJ_F32(object, 0x16f8) > 0.0f &&
                (object->screen_x < -0.8500000238418579 || object->screen_x > 0.8500000238418579)) {
                useful = 0;
            }
            if (((g_unk0106017c != NULL && g_unk0106017c(object_, g_unk00ec7a14)) ||
                 FUN_00913810(CHOSEN(object)->anim_set) < 0.20000000298023224) &&
                useful) {
                CHOSEN(object)->user = object_;
                OBJ_U16(object, 0x1a26) = FUN_007cd830(&object->head, CHOSEN(object));
                AlertSurroundingCreatures(object_, &object->centre, 0);
                FUN_007c8450(object_);
            } else {
                FUN_007afbd0(&object->cursor, -1);
                CHOSEN(object) = NULL;
            }
        } else {
            FUN_007afbd0(&object->cursor, -1);
        }
        if (object->context == -1 && MiniCutCam == 0) {
            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
        }
        return;
    }
    if (g_unk01059bc0 == 1) {
        return;
    }
    if ((((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 8) == 0 || (*(u32 *)(CONFIG(object) + 0x210) & 0x8000000) != 0) &&
        (*(u32 *)(CONFIG(object) + 0x220) & 0x200) == 0) {
        return;
    }
    if ((object->flags1a3c & 0x8000000) != 0 || (g_unk00ec6f8c != -1 && context == g_unk00ec6f8c) || object->on_ground == 0) {
        return;
    }
    if (context != -1 && (CONTEXT_FLAGS(context) & 4) == 0) {
        return;
    }
    if ((object->flags4c & 0x100) == 0 && (((u8 *)object->pad)[0x5a] & 4) == 0 && (!asked || !held)) {
        return;
    }
    if (FUN_008b0470(object_, 0) && FUN_008b0470(object_, 1) && FUN_008b0470(object_, 0x2f)) {
        FUN_007cd010(WORLD, object_);
        if (CHOSEN(object) != NULL) {
            FUN_008b1680((char *)object_, (i32)CHOSEN(object), 0);
        } else if (CHOSEN_PIECE(object) != NULL) {
            FUN_008b1680((char *)object_, (i32)CHOSEN_PIECE(object), 1);
        } else if (OBJ_U32(object, 0x1748) != 0) {
            FUN_008b1680((char *)object_, OBJ_U32(object, 0x1748), 0x2f);
        }
    }
    CHOSEN(object) = NULL;
    CHOSEN_PIECE(object) = NULL;
    if ((object->target != NULL && (PlayerItems_GetAllCarriedItemFlags(object_) & 1) != 0) ||
        (*(u32 *)(CONFIG(object) + 0x220) & 0x200) != 0) {
        if (object->target_kind == 0) {
            CHOSEN(object) = FUN_008b0ee0(object_);
            FUN_007a3500(object_, 1, 0, 0, 1);
        } else if (object->target_kind == 1) {
            CHOSEN_PIECE(object) = FUN_008b07a0(object_);
            FUN_007a3500(object_, 1, 0, 0, 1);
        }
    }
    if (CHOSEN(object) == NULL) {
        return;
    }
    if (*(u32 *)(CONFIG(object) + 0x220) & 0x200) {
        if (!start) {
            return;
        }
        FUN_007afbd0(&object->cursor, g_unk00ec7028);
        object->phase = 1;
        object->animation = g_unk00ec7fa0;
        f32 time = FUN_007aef20(*(i16 *)((u8 *)object + 0x1ec8), object->animation, 0.0f, 0.0f, 1);
        object->timer = time;
        object->lock_timer = time;
        if ((object->flags48 & 0x40000) == 0) {
            nuvec_s *who = (nuvec_s *)(*(u8 **)((u8 *)object + 0x1cac) + 0x11c);
            object->angle = (u16)(FUN_007c9c70(who->x - object->head.x, who->z - object->head.z) * 10430.3779296875);
        }
        FUN_00785dc0(object_);
        return;
    }
    if ((object->flags4c & 0x100) == 0 && !start) {
        return;
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f88);
    object->timer = 0.5f;
    NewRumble(PAD(object), 0.6f, 0);
    CHOSEN(object)->user = object_;
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    OBJ_U16(object, 0x1a26) = FUN_007cd830(&object->head, CHOSEN(object));
}

// Lets go. Who was held flies away, into something if there is something.
void FUN_004c6fa0(GameObject_s *object_, i32 slow) {
    ItemObjIndy *object = OBJ(object_);
    if (object->context == -1) {
        return;
    }
    if (object->context == g_unk00ec6f88) {
        if (object->flags4c & 0x100) {
            GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
        }
        FUN_007cad50(object_);
        return;
    }
    if (object->context == g_unk00ec6f90) {
        ItemObjIndy *held = object->move_target;
        if (held != NULL) {
            if (g_unk00ec6f94 != -1 && held->context == g_unk00ec6f94) {
                if (object->flags1a3c & 0x400) {
                    f32 spin = SPIN(held);
                    u16 side = ANGLE_SIDE(held);
                    u16 forward = ANGLE_FORWARD(held);
                    if ((CONFIG(held)[0x366] & 2) != 0 && spin > 0.0f) {
                        spin = spin * -1.0;
                    }
                    FUN_007afbd0(&held->cursor, g_unk00ec6fa4);
                    held->animation = g_unk00ec7f80;
                    held->timer = g_unk00ec75c8;
                    ANGLE_SIDE(held) = side;
                    SPIN(held) = spin;
                    OBJ_U16(held, 0x1fc6) = g_unk00ec7f80;
                    ANGLE_FORWARD(held) = forward;
                    MagicVecIndy way;
                    way.From(&v001);
                    NuVecRotateY((nuvec_s *)&way, (nuvec_s *)&way, OBJ_U16(held, 0x1fd4) + 0x8000);
                    numtx_s turned = vumtx_identity;
                    MagicVecIndy there;
                    there.From(&held->head);
                    MagicVecIndy here;
                    here.From(&object->head);
                    there.x -= here.x;
                    there.y -= here.y;
                    there.z -= here.z;
                    MagicVecIndy away;
                    away.x = there.x;
                    away.y = there.y;
                    away.z = there.z;
                    away.w = there.w;
                    away.Normalize();
                    MagicVecIndy fly;
                    MagicVecIndy into;
                    if (SPIN_AXIS(held) == 3) {
                        if (spin > 0.0f) {
                            NuMtxPreRotateZ(&turned, (i32)(g_unk00ec75c4 * -182.04444885253906));
                        } else {
                            NuMtxPreRotateZ(&turned, (i32)(g_unk00ec75c4 * 182.04444885253906));
                        }
                        NuMtxRotateY(&turned, OBJ_U16(held, 0x1fd4));
                        fly = ((MagicVecIndy *)&turned.m10)->FUN_00427a50(&into);
                    } else if (SPIN_AXIS(held) == 1) {
                        there.From(&held->centre);
                        here.From(&object->head);
                        there.x -= here.x;
                        there.y -= here.y;
                        there.z -= here.z;
                        there.Normalize();
                        MagicTargetIndy target;
                        if (FUN_007caac0(WORLD, object_, NULL, &target, (nuvec_s *)&there) != NULL) {
                            MagicVecIndy to;
                            to.From((nuvec_s *)&target.special);
                            here.From(&held->centre);
                            to.x -= here.x;
                            to.z -= here.z;
                            to.y = 0.0f;
                            to.Normalize();
                            fly = to.FUN_00427a50(&into);
                        } else {
                            fly = away.FUN_00427a50(&into);
                        }
                    } else {
                        fly = away.FUN_00427a50(&into);
                    }
                    f32 power = FUN_007c9950(FUN_007c9930(spin) - g_unk010599d4, g_unk00ec75c0 - g_unk010599d4) * g_unk00ec75bc;
                    if (spin <= 0.0f) {
                        fly = fly.FUN_00427a50(&into);
                    }
                    MagicVecIndy last;
                    last.x = fly.x;
                    last.y = fly.y;
                    last.z = fly.z;
                    last.w = fly.w;
                    last.Normalize();
                    last.FUN_00418b30(FUN_007c9930(power));
                    NuVecAdd(SPEED(held), SPEED(held), (nuvec_s *)&last);
                    FUN_007afbd0(&object->cursor, -1);
                } else {
                    held->context = -1;
                    held->move_target = NULL;
                }
            }
            object->move_target = NULL;
        }
        FUN_007cad50(object_);
        return;
    }
    if (object->context == g_unk00ec6f98) {
        u8 *part = *(u8 **)((u8 *)object + 0x1744);
        if (part != NULL) {
            part[0x22a] &= ~(1 << object->player);
            part = *(u8 **)((u8 *)object + 0x1744);
            if (part[0x22a] == 0) {
                part[0x22a] = 0xff;
            }
            *(f32 *)(*(u8 **)((u8 *)object + 0x1744) + 0xe8) = g_unk00ec7580;
            *(u8 **)((u8 *)object + 0x1744) = NULL;
        } else if (*(u8 **)((u8 *)object + 0x1748) != NULL) {
            *(f32 *)(*(u8 **)((u8 *)object + 0x1748) + 0x12c) = g_unk00ec7580;
            *(u8 **)((u8 *)object + 0x1748) = NULL;
        }
        FUN_007afbd0(&object->cursor, -1);
        FUN_007cad50(object_);
    }
}

i32 CurrentAnim(ANIMPACKET_s *packet);
void SetHeadTarget(struct HeadObj *object, nuvec_s *place, i8 how, f32 a, f32 b, f32 c);
u8 *FUN_008fa660(nuhspecial_s *special); // the part that flies and looks like this
void Hint_SetComplete(i32 hint);
extern i32 g_unk00ec6758;
extern i16 g_unk00ec7e0c;
extern i16 g_unk00ec7e10;
extern f32 g_unk00ec757c;

#define HEAD(object) ((HeadObj *)(object))

// Throws a thing at the nearest player: it shakes for two seconds and flies.
void FUN_007cee60(GameObject_s *object_, i32 start) {
    ItemObjIndy *object = OBJ(object_);
    if (g_unk00ec6f8c == -1) {
        return;
    }
    f32 distance = 1000000000.0f;
    if (object->context == g_unk00ec6f8c) {
        AlertSurroundingCreatures(object_, &object->centre, 0);
        if (FUN_007ad700(object->model, object->animation) && CurrentAnim((ANIMPACKET_s *)object->anim_packet) != object->animation) {
            return;
        }
        f32 before = object->timer;
        f32 left = object->timer - FRAMETIME;
        object->timer = left;
        if (left <= 0.0f) {
            FUN_007afbd0(&object->cursor, -1);
            CHOSEN(object) = NULL;
            return;
        }
        NewRumble(PAD(object), (f32)(qrand() * 1.52587890625e-05 * 0.5), 0);
        u8 *part = (u8 *)object->context_object;
        if (part != NULL) {
            if (part[0x15c] & 1) {
                nuvec_s *at = (nuvec_s *)(part + 0x30);
                OBJ_U16(object, 0x1a26) = (u16)(FUN_007c9c70(at->x - object->head.x, at->z - object->head.z) * 10430.3779296875);
                SetHeadTarget(HEAD(object), at, 4, 1.0f, 0.0f, 0.0f);
            } else {
                FUN_007afbd0(&object->cursor, -1);
            }
        } else if (CHOSEN(object) != NULL) {
            if (object->aim_flags & 0x40) {
                MagicSetIndy *set = PIECES(CHOSEN(object));
                if (set != NULL && set->count == 1) {
                    u8 *flying = FUN_008fa660(FIRST_SPECIAL(CHOSEN(object)));
                    if (flying != NULL) {
                        nuvec_s *at = (nuvec_s *)(flying + 0x30);
                        object->old_target = flying;
                        object->old_target_kind = 3;
                        SetHeadTarget(HEAD(object), at, 4, 1.0f, 0.0f, 0.0f);
                        object->target = object->old_target;
                        object->target_kind = object->old_target_kind;
                        OBJ_U16(object, 0x1a26) = (u16)(FUN_007c9c70(at->x - object->head.x, at->z - object->head.z) * 10430.3779296875);
                    }
                }
            } else {
                FUN_007c8450(object_);
                OBJ_U16(object, 0x1a26) = FUN_007cd830(&object->head, CHOSEN(object));
            }
        }
        if (before > 1.0f && object->timer <= 1.0f) {
            nuhspecial_s *special = FIRST_SPECIAL(CHOSEN(object));
            f32 speed = g_unk00ec757c;
            f32 gravity = g_unk00ec7580;
            numtx_s *matrix = NuSpecialGetMtx(special);
            nuvec_s velocity;
            FUN_007c7b40(&velocity, NuSpecialGetPos(special), &THROW_AT(object)->centre, &v000, speed, gravity);
            MagicPartIndy thrown = g_unk00ed5a10;
            thrown.matrix = matrix;
            thrown.velocity = &velocity;
            thrown.radius = 0.15f;
            thrown.end_radius = 0.15f;
            thrown.gravity = gravity;
            thrown.special = special;
            thrown.flags = 0xc39b;
            thrown.owner = object_;
            thrown.group = *(i16 *)((u8 *)object + 0x1ec8);
            thrown.collide = FUN_008fa8f0;
            thrown.kill = PartKill_ForceThrow;
            thrown.time_step = FRAMETIME;
            FUN_00a830b0(&thrown, -1);
            NewRumble(PAD(object), 0.5f, 0);
            GameAudio_PlaySfx(0xe4, &object->centre, 0, 0);
            if (CHOSEN(object) != NULL) {
                CHOSEN(object)->SetActive(0);
            }
            object->context_object = FUN_007cd920(object_, CHOSEN(object), g_unk00ec757c, g_unk00ec7580, 1);
            object->aim_flags |= 0x40;
        }
        return;
    }
    if (((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 8) == 0 || (*(u32 *)(CONFIG(object) + 0x210) & 0x8000000) != 0) {
        return;
    }
    if (!start && (((u8 *)object->pad)[0x5a] & 4) == 0) {
        return;
    }
    if (object->flags4c & 0x100) {
        FUN_007cd010(WORLD, object_);
    }
    if (CHOSEN(object) == NULL || (CHOSEN(object)->flagse0 & 0x80) == 0) {
        return;
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f8c);
    if (FUN_007ad700(object->model, object->animation)) {
        object->animation = g_unk00ec7e10;
    } else {
        object->animation = g_unk00ec7e0c;
    }
    object->aim_flags &= ~0x40;
    object->timer = 2.0f;
    object->context_object = NULL;
    THROW_AT(object) = NULL;
    for (i32 i = 0; i < 32; i++) {
        ItemObjIndy *other = OBJ(Player[i]);
        if (other == NULL || (other->flags4c & 1) == 0 || (other->flags4c & 0x2000) == 0 || other->dead != 0 ||
            (*(u32 *)(*(u8 **)((u8 *)other + 0x1fd0) + 0x10) & 0x80000) != 0) {
            continue;
        }
        f32 away = NuVecDistSqr(&object->head, &other->head, NULL);
        if (THROW_AT(object) != NULL) {
            if ((object->flags4c & 0x100) == 0 && (THROW_AT(object)->flags4c & 0x100) != 0) {
                continue;
            }
            if (distance > away) {
                distance = away;
                THROW_AT(object) = OBJ(Player[i]);
            }
        } else {
            distance = away;
            THROW_AT(object) = other;
        }
    }
    NewRumble(PAD(object), 0.6f, 0);
    CHOSEN(object)->user = object_;
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    OBJ_U16(object, 0x1a26) = FUN_007cd830(&object->head, CHOSEN(object));
    if (object->flags4c & 0x100) {
        Hint_SetComplete(g_unk00ec6758);
    }
}

// Goes through a list; the next one is known before the current one may go.
struct MagicStepIndy {
    MagicListIndy *list;
    MagicNodeIndy *node; // 0x04
    i32 unk08[4];
    u32 flags; // 0x18

    MagicStepIndy(MagicListIndy *all) {
        flags &= ~3;
        list = all;
        node = NULL;
        unk08[0] = 0;
        unk08[1] = 0;
        unk08[2] = 0;
        unk08[3] = 0;
        FUN_009c02e0();
    }

    void FUN_009c02e0(); // the first one
    void FUN_009f1930(); // the next one
};

#define ALL(manager) ((MagicListIndy *)((u8 *)(manager) + 0x24)) // those that a shot can hit

extern MemoryManager *g_unk00f16c68;

void MagicListIndy::FUN_007d0970(GizmoMagic **gizmo, MagicNodeIndy *before) {
    FUN_009c01a0(new MagicNodeIndy(*gizmo), before);
}

MagicNodeIndy *MagicListIndy::FUN_007d09d0(MagicNodeIndy *node) {
    MagicNodeIndy *next = node->next;
    FUN_009c0200(node);
    delete node;
    return next;
}

void MagicListIndy::FUN_007d0a00() {
    while (first != NULL) {
        MagicNodeIndy *node = first;
        first = node->next;
        delete node;
    }
    count = 0;
    first = NULL;
    last = NULL;
}

MagicNodeIndy *MagicListIndy::FUN_007d3690(GizmoMagic **gizmo) {
    MagicNodeIndy *node = first;
    while (node != NULL) {
        if (node->gizmo == *gizmo) {
            return FUN_007d09d0(node);
        }
        node = node->next;
    }
    return NULL;
}

struct MagicBoltIndy {
    u8 pad000[4];
    ItemObjIndy *owner; // 0x004
    u8 pad008[0xc8 - 0x8];
    nuvec_s place; // 0x0c8
    u8 pad0d4[0xe0 - 0xd4];
    nuvec_s speed;     // 0x0e0
    nuvec_s direction; // 0x0ec
    u8 pad0f8[0x148 - 0xf8];
    i32 id; // 0x148, what it hit
    u8 pad14c;
    u8 type; // 0x14d
};

struct BoltTypeIndy {
    u8 pad00[0x58];
    u64 flags; // 0x58
    u8 pad60[4];
    f32 near_distance; // 0x64
    f32 mid_distance;  // 0x68
    u16 near_angle;    // 0x6c
    u16 mid_angle;     // 0x6e
    u16 far_angle;     // 0x70
};

BoltTypeIndy *FUN_00860550(i32 type, WORLDINFO_s *world);

i32 GizmoMagicManager::FUN_007d01b0(WORLDINFO_s *world, MagicBoltIndy *bolt, i32 unk) {
    for (MagicStepIndy step(ALL(this)); step.node != NULL; step.FUN_009f1930()) {
        GizmoMagic *gizmo = step.node->gizmo;
        if (!gizmo->active || !gizmo->visible || (gizmo->flags & 0x40) == 0 || (gizmo->flags & 0x4000) != 0) {
            continue;
        }
        for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
            if (piece->data->id == bolt->id) {
                FUN_00860550(bolt->type, world);
                if (bolt->owner != NULL) {
                    FUN_007cda80(gizmo, (i8)bolt->owner->player);
                } else {
                    FUN_007cda80(gizmo, -1);
                }
                return 1;
            }
        }
    }
    return 0;
}

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);

// The best one to shoot at.
GizmoMagic *GizmoMagicManager::FUN_007d02a0(f32 *out_distance, nuvec_s *out_place, nuvec_s *out_speed, GameObject_s *object, nuvec_s *from,
                                            nuvec_s *ahead, f32 radius, f32 reach, i32 aimed, i32 level, i32 bolt) {
    BoltTypeIndy *type = FUN_00860550(bolt, WORLD);
    if (type == NULL) {
        return NULL;
    }
    f32 best_distance = 1000000000.0f;
    GizmoMagic *best = NULL;
    GizmoMagic *old = NULL;
    nuvec_s *old_place = NULL;
    nuvec_s *best_place = NULL;
    nuvec_s aim = *ahead;
    nuvec_s low;
    nuvec_s high;
    low.x = from->x - radius;
    low.z = from->z - radius;
    high.x = radius + from->x;
    high.z = radius + from->z;
    if (aimed && (type->flags & 0x20000) != 0) {
        aim.y = 0.0f;
        NuVecNorm(&aim, &aim);
    }
    for (MagicStepIndy step(ALL(this)); step.node != NULL; step.FUN_009f1930()) {
        GizmoMagic *gizmo = step.node->gizmo;
        if (!gizmo->active || !gizmo->visible || (gizmo->flags & 0x4000) != 0) {
            continue;
        }
        nuvec_s *place = &gizmo->place;
        if (gizmo->place.x < low.x || place->x > high.x || gizmo->place.z < low.z || gizmo->place.z > high.z) {
            continue;
        }
        nuvec_s delta;
        f32 distance = level == 0 ? NuVecDistSqr(place, from, &delta) : NuVecXZDistSqr(place, from, &delta);
        if (distance >= reach) {
            continue;
        }
        if (!aimed) {
            NuVecRotateY(&aim, &v001, (i32)(FUN_007c9c70(place->x - from->x, gizmo->place.z - from->z) * 10430.3779296875));
        }
        if (type->flags & 0x20000) {
            delta.y = 0.0f;
        }
        NuVecNorm(&delta, &delta);
        f32 cosine = NuVecDot(&delta, &aim);
        u16 angle;
        if (type->near_distance > distance && aimed) {
            angle = type->near_angle;
        } else if (type->mid_distance > distance) {
            angle = type->mid_angle;
        } else {
            angle = type->far_angle;
        }
        if (NuCosApprox(angle) >= cosine) {
            continue;
        }
        if (best_distance > distance) {
            if (object != NULL && gizmo == OBJ(object)->shoot_target) {
                old = gizmo;
                old_place = place;
            } else {
                best_distance = distance;
                best = gizmo;
                best_place = place;
            }
        }
    }
    if (best != NULL) {
        *out_place = *best_place;
        *out_distance = best_distance;
        out_speed->x = 0.0f;
        out_speed->y = 0.0f;
        out_speed->z = 0.0f;
        return best;
    }
    if (old != NULL) {
        *out_place = *old_place;
        *out_distance = 1000000000.0f;
        out_speed->x = 0.0f;
        out_speed->y = 0.0f;
        out_speed->z = 0.0f;
        return old;
    }
    return NULL;
}

struct BoltSysIndy {
    u8 pad00[0xc];
    void (*hit)(GameObject_s *object, nuvec_s *points, i32 unk); // 0x0c
};

extern BoltSysIndy *g_unk00ecb160;
i32 SphereSphereOverlap(nuvec_s *a, f32 radius, nuvec_s *b, f32 other_radius);
void FUN_0078b540(MagicBoltIndy *bolt, BoltTypeIndy *type);
void FUN_00862f10(MagicBoltIndy *bolt, nuvec_s *direction, nuvec_s *normal, u8 *hits);

i32 GizmoMagicManager::FUN_007d0660(WORLDINFO_s *world, GameObject_s *object, nuvec_s *points, i32 count, f32 radius, nuvec_s *low,
                                    nuvec_s *high, MagicBoltIndy *bolt, i32 how, u8 *hits) {
    f32 best_distance = 1000000000.0f;
    GizmoMagic *best = NULL;
    for (MagicStepIndy step(ALL(this)); step.node != NULL; step.FUN_009f1930()) {
        GizmoMagic *gizmo = step.node->gizmo;
        if (!gizmo->active || !gizmo->visible || (gizmo->flags & 0x4000) != 0 || (gizmo->flags & 0x40) != 0) {
            continue;
        }
        nuvec_s *place = &gizmo->place;
        if (high->x < place->x - gizmo->delta.x || low->x > gizmo->delta.x + place->x || high->z < gizmo->place.z - gizmo->delta.x ||
            low->z > gizmo->place.z + gizmo->delta.x || high->y < gizmo->place.y - gizmo->delta.x ||
            low->y > gizmo->delta.x + gizmo->place.y) {
            continue;
        }
        for (i32 i = count - 1; i >= 0; i--) {
            if (SphereSphereOverlap(place, gizmo->delta.x, &points[i], radius)) {
                f32 distance = NuVecDistSqr(object != NULL ? &OBJ(object)->centre : &points[i], place, NULL);
                if (best_distance > distance) {
                    best_distance = distance;
                    best = gizmo;
                }
                break;
            }
        }
    }
    if (best == NULL) {
        return 0;
    }
    if (how != 2 && how != 7 && bolt != NULL) {
        FUN_0078b540(bolt, FUN_00860550(bolt->type, WORLD));
    }
    FUN_00860550(bolt->type, world);
    if (FUN_007cda80(best, bolt->owner != NULL ? (i8)bolt->owner->player : -1)) {
        if (object != NULL && (OBJ(object)->flags4c & 0x100) != 0) {
            NewRumble(PAD(object), 0.4f, 0);
            FUN_007f5260(*(void **)((u8 *)object + 0x1cac));
        }
    } else {
        nuvec_s normal;
        NuVecSub(&normal, &best->place, &bolt->place);
        NuVecNorm(&normal, &normal);
        GameAudio_PlaySfx(0x3e, &bolt->place, 0, 0);
        FUN_00862f10(bolt, &bolt->direction, &normal, hits);
    }
    if (g_unk00ecb160->hit != NULL) {
        g_unk00ecb160->hit(object, points, 1);
    }
    return 1;
}

// Throws an object of the level at somebody.
PART_s *FUN_007cffe0(GameObject_s *object, GameObject_s *target, nuhspecial_s *special, u32 flags, f32 speed, nuvec_s *offset) {
    if (object == NULL || target == NULL) {
        return NULL;
    }
    MagicVecIndy ahead;
    ahead.x = OBJ_F32(object, 0x1d68);
    ahead.y = OBJ_F32(object, 0x1d6c);
    ahead.z = OBJ_F32(object, 0x1d70);
    ahead.w = 1.0f;
    MagicVecIndy place;
    place.x = OBJ(object)->centre.x;
    place.y = OBJ(object)->centre.y;
    place.z = OBJ(object)->centre.z;
    if (offset != NULL) {
        place.x += offset->x;
        place.y += offset->y;
        place.z += offset->z;
    }
    numtx_s matrix = vumtx_identity;
    *(MagicVecIndy *)&matrix.m20 = ahead;
    matrix.m23 = 0.0f;
    matrix.m30 = place.x;
    matrix.m31 = place.y;
    matrix.m32 = place.z;
    matrix.m33 = 1.0f;
    nuvec_s velocity;
    FUN_007c7b40(&velocity, (nuvec_s *)&matrix.m30, &OBJ(target)->centre, &v000, speed, -9.81f);
    MagicPartIndy part = g_unk00ed5a10;
    part.end_radius = 0.15f;
    part.radius = 0.15f;
    part.gravity = -9.81f;
    part.time_step = FRAMETIME;
    part.velocity = &velocity;
    part.special = special;
    part.matrix = &matrix;
    part.flags = flags;
    part.owner = object;
    part.group = ((u8 *)object)[0x6f];
    part.collide = FUN_008fa8f0;
    part.kill = PartKill_ForceThrow;
    return FUN_00a830b0(&part, -1);
}

void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 how, f32 a, f32 b, f32 c);
void FUN_007c8590(GameObject_s *object, GameObject_s *held);
i32 FUN_007901c0(GameObject_s *object, i32 pad);
i32 RotDiff(u16 a, u16 b);
void FUN_0048d620(GameObject_s *object, f32 time, i32 unk);
extern i32 g_unk00ec6f9c; // the context of choking somebody
extern i32 g_unk00ec6ee4; // the context of being killed
extern i32 g_unk00ec6e70; // the contexts of taking the gun out
extern i32 g_unk00ec6e74;
extern i32 g_unk010599b4;
extern i32 FreePlay;
extern f32 g_unk00ec7534;
extern f32 g_unk00ec7538;
extern f32 g_unk00ec753c;
extern f32 g_unk00ecac38;
extern f32 g_unk010585d0;

struct AimMessageIndy { // size 0x60
    u8 pad00[4];
    nuvec_s *place; // 0x04
    u8 pad08[4];
    f32 size; // 0x0c
    u8 pad10[4];
    u8 red;    // 0x14
    u8 green;  // 0x15
    u8 blue;   // 0x16
    u8 alpha;  // 0x17
    u32 flags; // 0x18
    u8 pad1c[0x60 - 0x1c];
};

struct AimMessageLiveIndy;
extern AimMessageIndy g_unk00ecf930; // the defaults
AimMessageLiveIndy *FUN_008dd1d0(AimMessageIndy *message);

// Whether the one that is held can still be held.
static __forceinline void CheckHeld(ItemObjIndy *object) {
    ItemObjIndy *held = object->move_target;
    if (held == NULL) {
        return;
    }
    if (g_unk00ec6ee4 != -1 && held->context == g_unk00ec6ee4) {
        object->move_target = NULL;
        FUN_007cad50((GameObject_s *)object);
    } else if ((held->flags4c & 1) == 0 || (held->flags4c & 0x2000) == 0 || held->dead != 0) {
        object->move_target = NULL;
    } else if ((object->flags1a3c & 0xa00) == 0 && held->context != g_unk00ec6f94) {
        object->move_target = NULL;
        FUN_007cad50((GameObject_s *)object);
    }
}

// Holds somebody in the air and chokes him.
void FUN_007cf4e0(GameObject_s *object_, i32 start, i32 held_down) {
    if (g_unk00ec6f9c == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
    if (object->context == g_unk00ec6f9c) {
        i32 hurts = 1;
        if (((u8 *)object->pad)[0x5a] & 0x10) {
            held_down = 1;
        }
        ItemObjIndy *before = object->move_target;
        CheckHeld(object);
        ItemObjIndy *held = object->move_target;
        if (held != NULL) {
            SetObjAsHeadTarget(object_, (GameObject_s *)held, 4, 1.0f, 0.0f, 0.0f);
            SetObjAsHeadTarget((GameObject_s *)held, object_, 4, 1.0f, 0.0f, 0.0f);
            object->old_target = held;
            object->old_target_kind = 5;
            if (object->flags1a3c & 0x800) {
                if (held != NULL && (object->flags1a3c & 0x100) != 0) {
                    FUN_007c8590(object_, (GameObject_s *)held);
                }
            } else {
                if (held != NULL) {
                    NewRumble(PAD(held), (f32)(qrand() * 1.52587890625e-05 * 0.4000000059604645), 0);
                    if (object->flags1a3c & 0x100) {
                        FUN_007c8590(object_, (GameObject_s *)held);
                    }
                }
                if (held->context != g_unk00ec6f94 || ((*(u8 **)((u8 *)held + 0x1fd0))[0x10] & 0x20) != 0 ||
                    !FUN_007ad700(held->model, held->animation) || CurrentAnim((ANIMPACKET_s *)held->anim_packet) == held->animation) {
                    object->timer += FRAMETIME;
                }
                NewRumble(PAD(object), (f32)(qrand() * 1.52587890625e-05 * 0.4000000059604645), 0);
                f32 long_enough;
                if (object->flags1a3c & 0x200) {
                    long_enough = g_unk00ec753c;
                } else if ((object->flags1a3c & 0x80) != 0 || (object->flags1a3c & 0x100) != 0) {
                    long_enough = g_unk00ec7538;
                } else {
                    long_enough = g_unk00ec7534;
                }
                object->phase = 0;
                if ((object->flags4c & 0x100) != 0 && (object->flags48 & 0x40000) == 0 && g_unk010599b4 != 0 &&
                    (held->flags4c & 0x100) == 0 && object->timer > 0.20000000298023224 && OBJ_F32(object->pad, 0x28) > 0.0f) {
                    i32 heavy = (object->flags1a3c >> 8) & 1;
                    if ((!heavy || (*(u32 *)(CONFIG(held) + 0x204) & 0x4000) == 0) && ((object->flags1a3c & 0x80) != 0 || heavy)) {
                        u16 angle = OBJ_U16(object, 0x1fd4);
                        object->phase = 1;
                        object->cursor.x = NuSinApprox(angle) * 0.5 + object->head.x;
                        object->cursor.y = (OBJ_F32(object, 0x30) - OBJ_F32(object, 0x24)) * 0.0 + OBJ_F32(object, 0x24);
                        object->cursor.z = NuCosApprox(angle) * 0.5 + object->head.z;
                        u16 way = (u16)(FUN_007c9c70(held->head.x - object->head.x, held->head.z - object->head.z) * 10430.3779296875);
                        RotDiff(FUN_007901c0(object_, (i32)object->pad), way);
                    }
                }
                if (object->timer >= long_enough ||
                    ((object->flags1a3c & 0x80) == 0 && (object->flags1a3c & 0x300) == 0 && object->timer > 0.20000000298023224 &&
                     ((u8 *)before)[0x1ee0] != 0 && FUN_007c9930(OBJ_F32(before, 0x728)) < NuSinApprox(0x6aaa))) {
                    i32 player_only;
                    i32 damage;
                    if (FreePlay != 0 && (object->flags1a3c & 0x100) != 0 && (*(u32 *)(CONFIG(held) + 0x204) & 0x4000) != 0) {
                        player_only = 1;
                        damage = 0;
                    } else {
                        player_only = 0;
                        damage = 1;
                        if (held->player == 0xff) {
                            damage = ((i8 *)held)[0x1ee7];
                        }
                    }
                    if (ObjHitObj(object_, (GameObject_s *)held, damage, 0, 0, 1) != 2) {
                        if ((object->flags1a3c & 0x80) != 0 && player_only == 0) {
                            OBJ_F32(held, 0x1880) = 0.2f;
                        }
                        i32 angle =
                            (i32)(FUN_007c9c70(held->centre.x - object->centre.x, held->centre.z - object->centre.z) * 10430.3779296875);
                        SPEED(held)->x = NuSinApprox(angle) * 3.0;
                        SPEED(held)->z = NuCosApprox(angle) * 3.0;
                    }
                    if (object->move_target != NULL) {
                        ItemObjIndy *other = object->move_target;
                        other->move_target = NULL;
                        FUN_007cad50((GameObject_s *)other);
                    }
                    object->move_target = NULL;
                    OBJ_U16(object->pad, 0x5a) &= ~0x10;
                    object->lock_timer = 0.0f;
                    OBJ_U32(object, 0x17b8) = 0;
                    if (object->flags4c & 0x100) {
                        FUN_007f5260(*(void **)((u8 *)object + 0x1cac));
                    }
                }
            }
        }
        if (object->lock_timer <= 0.20000000298023224 && held_down && object->move_target != NULL) {
            object->lock_timer -= FRAMETIME;
            if (object->lock_timer <= 0.20000000298023224) {
                object->lock_timer = 0.2f;
            }
            return;
        }
        if (object->flags48 & 0x40000) {
            return;
        }
        object->lock_timer -= FRAMETIME;
        if (object->lock_timer > 0.0f) {
            return;
        }
        held = object->move_target;
        if (object->timer >= 0.4000000059604645 && held != NULL && (held->flags4c & 1) != 0 && held->dead == 0 &&
            ((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 0x10) != 0) {
            FUN_0048d620((GameObject_s *)held, g_unk00ecac38 * 0.5, 0);
            NewRumble(PAD(object), 0.5f, 0);
        }
        FUN_004c6fa0(object_, 0);
        if ((object->flags1a3c & 0x80) != 0 && held != NULL) {
            OBJ_F32(held, 0x1880) = 0.2f;
        }
        return;
    }
    if (((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 8) == 0 || (*(u32 *)(CONFIG(object) + 0x210) & 0x8000000) != 0) {
        return;
    }
    if ((object->flags4c & 0x100) == 0 && (((u8 *)object->pad)[0x5a] & 0x10) == 0) {
        return;
    }
    if (object->on_ground == 0) {
        return;
    }
    if (object->context != -1 && (CONTEXT_FLAGS(object->context) & 4) == 0 && object->context != g_unk00ec6e70 &&
        object->context != g_unk00ec6e74) {
        return;
    }
    i32 special[3];
    NuSpecialFind(*(nugscn_s **)((u8 *)WORLD + 0x184), (nuhspecial_s *)special, "DYNOTEST1", 0);
    NuSpecialExistsFn((nuhspecial_s *)special);
    if (NuSpecialExistsFn((nuhspecial_s *)special) == 0) {
        return;
    }
    AimMessageIndy message = g_unk00ecf930;
    message.size = 3.25f;
    message.red = 0x80;
    message.green = 0;
    message.blue = 0;
    message.alpha = (u8)((0.800000011920929 - g_unk010585d0 * 0.20000000298023224) * 128.0);
    message.flags = 0x87;
    message.place = NuSpecialGetPos((nuhspecial_s *)special);
    FUN_008dd1d0(&message);
    if (!start) {
        return;
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f9c);
    object->timer = 0.0f;
    object->lock_timer = 0.3f;
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    GameAudio_PlaySfx(0xe4, &object->centre, 0, 0);
}

struct Part8380;
struct BoltSlotFind;
Part8380 *FUN_008fa330(void *object, nuvec_s *place, f32 radius, u32 flags, f32 reach);
BoltSlotFind *Bolt_Find(i32 type, nuvec_s *place, void *unk, i32 a, i32 flags);
extern f32 g_unk00ec752c;

#define HELD_PART(object) (*(u8 **)((u8 *)(object) + 0x1744))
#define HELD_BOLT(object) (*(u8 **)((u8 *)(object) + 0x1748))

// Stops a shot or something thrown in the air and sends it back.
void FUN_007d2bd0(GameObject_s *object_, i32 start, i32 held_down) {
    if (g_unk00ec6f98 == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
    i32 again = FUN_00597250(object_, g_unk00ec6f98);
    u8 *part = NULL;
    u8 *shared = NULL;
    i16 context = object->context;
    if (context == g_unk00ec6f98) {
        nuvec_s ahead;
        nuvec_s wanted;
        object->timer += FRAMETIME;
        if (object->flags4c & 0x100) {
            NewRumble(PAD(object), (f32)(qrand() * 1.52587890625e-05 * 0.6000000238418579), 0);
        }
        if (HELD_BOLT(object) != NULL) {
            MagicBoltIndy *bolt = (MagicBoltIndy *)HELD_BOLT(object);
            if (bolt->owner != NULL && bolt->owner->player == 0xff) {
                NuVecSub(&ahead, &bolt->owner->centre, &bolt->place);
                NuVecNorm(&ahead, &ahead);
            } else {
                NuVecRotateY(&ahead, &v001, OBJ_U16(object, 0x1fd4));
            }
            NuVecScale(&wanted, &ahead, g_unk00ec7528);
            bolt = (MagicBoltIndy *)HELD_BOLT(object);
            FUN_007c4ba0(&bolt->speed, &bolt->speed, &wanted, g_unk00ec752c);
            bolt = (MagicBoltIndy *)HELD_BOLT(object);
            object->old_target = bolt;
            object->old_target_kind = 0x2f;
            SetHeadTarget(HEAD(object), &bolt->place, 4, 1.0f, 0.0f, 0.0f);
            if (held_down && HELD_BOLT(object) != NULL) {
                object->lock_timer -= FRAMETIME;
                if (object->lock_timer <= 0.20000000298023224) {
                    object->lock_timer = 0.2f;
                }
            } else {
                object->lock_timer -= FRAMETIME;
                if (object->lock_timer <= 0.0f) {
                    FUN_004c6fa0(object_, 0);
                }
            }
        }
        if (HELD_PART(object) != NULL) {
            OBJ_U32(HELD_PART(object), 0x258) |= 1;
            OBJ_U32(HELD_PART(object), 0x11c) &= ~0x4000;
            if (object->timer < 0.20000000298023224) {
                OBJ_F32(HELD_PART(object), 0x84) =
                    SeekValF(OBJ_F32(HELD_PART(object), 0x84), g_unk00ec7528 * 0.5, g_unk00ec752c + g_unk00ec752c);
            }
            ItemObjIndy *thrower = *(ItemObjIndy **)(HELD_PART(object) + 0xd4);
            if (thrower != NULL && thrower->player == 0xff) {
                NuVecSub(&ahead, &thrower->centre, (nuvec_s *)(HELD_PART(object) + 0x30));
                NuVecNorm(&ahead, &ahead);
            } else {
                NuVecRotateY(&ahead, &v001, OBJ_U16(object, 0x1fd4));
            }
            NuVecScale(&wanted, &ahead, g_unk00ec7528);
            nuvec_s *speed = (nuvec_s *)(HELD_PART(object) + 0x80);
            FUN_007c4ba0(speed, speed, &wanted, g_unk00ec752c);
            object->old_target = HELD_PART(object);
            object->old_target_kind = 3;
            SetHeadTarget(HEAD(object), (nuvec_s *)(HELD_PART(object) + 0x30), 4, 1.0f, 0.0f, 0.0f);
        }
        if ((held_down || (OBJ_U32(object, 0x1cf8) & 0x4000) != 0) && HELD_PART(object) != NULL &&
            object->lock_timer <= 0.20000000298023224 && object->timer < 1.5f) {
            object->lock_timer -= FRAMETIME;
            if (object->lock_timer <= 0.20000000298023224) {
                object->lock_timer = 0.2f;
            }
            return;
        }
        object->lock_timer -= FRAMETIME;
        if (object->lock_timer <= 0.0f) {
            FUN_004c6fa0(object_, 0);
        }
        return;
    }
    if (((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 8) == 0 || (*(u32 *)(CONFIG(object) + 0x210) & 0x8000000) != 0) {
        return;
    }
    i32 is_player = (object->flags4c >> 8) & 1;
    if (!is_player && (OBJ_U32(object, 0x1cf8) & 0x4000) != 0 && player != NULL) {
        shared = HELD_PART(player);
        part = shared;
    }
    if (!is_player && part == NULL) {
        return;
    }
    if (object->on_ground == 0) {
        return;
    }
    if (context != -1 && (CONTEXT_FLAGS(context) & 4) == 0 && context != g_unk00ec6e70 && context != g_unk00ec6e74 &&
        !FUN_00597250(object_, g_unk00ec6f98)) {
        return;
    }
    if (again) {
        part = HELD_PART(object);
    } else if (part == NULL) {
        f32 radius = OBJ_F32(object, 0x212c) < OBJ_F32(object, 0x2130) ? OBJ_F32(object, 0x2130) : OBJ_F32(object, 0x212c);
        part = (u8 *)FUN_008fa330(object, &object->centre, radius, 0x800a, 4.0f);
    }
    u8 *bolt = (u8 *)Bolt_Find(-1, NULL, NULL, 0, 0x1000);
    if (bolt != NULL) {
        object->old_target = bolt;
        object->old_target_kind = 0x2f;
        SetHeadTarget(HEAD(object), (nuvec_s *)(bolt + 0xc8), 4, 1.0f, 0.0f, 0.0f);
        if (start) {
            FUN_007afbd0(&object->cursor, g_unk00ec6f98);
            HELD_BOLT(object) = bolt;
            OBJ_F32(bolt, 0x12c) = 0.0f;
            object->timer = 0.0f;
            object->lock_timer = 0.3f;
            object->move_target = NULL;
            OBJ_U32(object, 0x824) = 0;
            OBJ_U32(object, 0x828) = 0;
            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
            GameAudio_PlaySfx(0xe4, &object->centre, 0, 0);
        }
    }
    if (part == NULL) {
        return;
    }
    object->old_target = part;
    object->old_target_kind = 3;
    SetHeadTarget(HEAD(object), (nuvec_s *)(part + 0x30), 4, 1.0f, 0.0f, 0.0f);
    if (!start && shared == NULL && !again) {
        return;
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f98);
    HELD_PART(object) = part;
    OBJ_F32(part, 0xe8) = 0.0f;
    OBJ_U32(HELD_PART(object), 0x11c) |= 0x10000;
    object->timer = 0.0f;
    object->lock_timer = 0.3f;
    i32 bit = 1 << object->player;
    object->move_target = NULL;
    OBJ_U32(object, 0x824) = 0;
    OBJ_U32(object, 0x828) = 0;
    if (HELD_PART(object)[0x22a] == 0xff) {
        HELD_PART(object)[0x22a] = bit;
    } else {
        HELD_PART(object)[0x22a] |= bit;
    }
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    GameAudio_PlaySfx(0xe4, &object->centre, 0, 0);
}

struct LightMoverIndy {
    i32 FUN_007e1c20();
};

struct CameraIndy {
    i32 FUN_00670770(nuvec_s *place, f32 radius, numtx_s *matrix); // 0 when it is seen
};

extern "C" u8 global_camera[];
extern numtx_s numtx_identity;
extern nuvec_s v010;
extern i32 g_unk00ec74e8;    // how many sparks
extern i32 g_unk010603a0[2]; // dark and light sparks
f32 FUN_00913650(GameAnimSetIndy *set);
void GameAudio_PlaySfxById(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void FUN_008c7b70(nuhspecial_s *special, i32 id);
void NuSpecialGetRadius(nuhspecial_s *special, nuvec_s *centre, f32 *radius);
void FUN_00623f10(nuvec_s *out, nuvec_s *in, numtx_s *matrix);
void NuVecRotateX(nuvec_s *out, nuvec_s *in, i32 angle);
void NuVecRotateZ(nuvec_s *out, nuvec_s *in, i32 angle);
i32 FUN_008bbf90(void); // whether hearts come out too
void FUN_008c0d70(i64 studs, i32 hearts, i32 a, i32 b, nuvec_s *place, nuvec_s *direction, f32 speed, i32 c, f32 reach, f32 far_reach,
                  i32 d, i32 e, i32 f);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);

#define SHAKE() (qrand() * 1.52587890625e-05 * 0.05000000074505806 - 0.02500000037252903)
#define LOOPS(sfx) (SFX_TABLE->FUN_00989f60(sfx))

static __forceinline f32 StackHeight(GizmoMagic *gizmo) {
    return FUN_00913810(gizmo->anim_set) * gizmo->stack->height;
}

// Sparks somewhere on a ball around the thing.
static __forceinline void MagicSparks(GizmoMagic *gizmo, nuvec_s *centre, f32 radius) {
    nuvec_s offset;
    offset.x = 0.0f;
    if (radius == 0.0f) {
        offset.y = 0.0f;
    } else {
        offset.y = qrand() / (65535.0 / (radius * 0.5) + 1.0);
    }
    offset.z = 0.0f;
    NuVecRotateZ(&offset, &offset, qrand());
    NuVecRotateY(&offset, &offset, (u16)qrand());
    NuVecAdd(centre, centre, &offset);
    i32 effect = g_unk010603a0[1];
    if (gizmo->flagse0 & 0x10) {
        effect = g_unk010603a0[0];
    }
    if (effect != -1) {
        AddVariableShotDebrisEffectTimed1(effect, centre, (i32)(g_unk00ec74e8 * radius), FRAMETIME, 0, 0, NULL);
    }
}

// Every frame: things that are lifted go on, the others fall back.
void GizmoMagicManager::FUN_007d3860(WORLDINFO_s *world, f32 time) {
    stacks[0].moving = 0;
    stacks[1].moving = 0;
    stacks[2].moving = 0;
    stacks[3].moving = 0;
    stacks[4].moving = 0;
    stacks[5].moving = 0;
    stacks[6].moving = 0;
    stacks[7].moving = 0;
    for (GizmoMagic *gizmo = (GizmoMagic *)First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
        nuvec_s offset;
        gizmo->flags &= ~0x20;
        *(u16 *)((u8 *)gizmo + 0x4e) &= ~0x10;
        if (gizmo->user != NULL && gizmo->stack != NULL && !gizmo->stacked && gizmo->stack->moving && g_unk00ec6f88 != -1 &&
            OBJ(gizmo->user)->context == g_unk00ec6f88) {
            FUN_007afbd0(&OBJ(gizmo->user)->cursor, -1);
            CHOSEN(gizmo->user) = NULL;
            gizmo->user = NULL;
        }
        GameObject_s *user = gizmo->user;
        gizmo->user = NULL;
        i32 shakes_now = 0;
        i32 forwards = 0;
        i32 moves = 0;
        if (user != NULL) {
            gizmo->flags |= 0x80000;
        } else {
            gizmo->flags &= ~0x80000;
        }
        i32 stopped = (PIECES(gizmo)->flags >> 1) & 1;
        if ((gizmo->flags & 0x400) != 0 && gizmo->shake_timer == 0.0f) {
            offset.x = 0.0f;
            offset.y = gizmo->stacked ? StackHeight(gizmo) : 0.0f;
            offset.z = 0.0f;
            FUN_00913790(gizmo->anim_set, &offset);
            gizmo->flags &= ~0x400;
        }
        if (!gizmo->active || !gizmo->visible || gizmo->anim_set == NULL || gizmo->moved || (gizmo->flags & 0x4000) != 0) {
            continue;
        }
        if (gizmo->managed != NULL && gizmo->managed->unk1f && PARENT(gizmo)->FUN_007e1bd0() && ((LightMoverIndy *)gizmo)->FUN_007e1c20()) {
            gizmo->FUN_007cca50();
        }
        if (((CameraIndy *)global_camera)->FUN_00670770(&gizmo->place, gizmo->delta.x, &numtx_identity) == 0) {
            gizmo->flags |= 0x20;
        }
        i32 rises = user == NULL && gizmo->unkd0 > 1.0f && (gizmo->flagse0 & 2) == 0 && gizmo->stack == NULL &&
                    FUN_00913650(gizmo->anim_set) > gizmo->unkd0 && !GizForce_AnimComplete((GIZFORCE_s *)gizmo);
        gizmo->speed = FUN_007c9440(gizmo, user);
        if (user == NULL && !rises && (gizmo->flags & 0x2000) == 0) {
            gizmo->shake_timer = 0.0f;
            if (GizForce_AnimComplete((GIZFORCE_s *)gizmo)) {
                if (!gizmo->stacked && ((gizmo->flagse0 & 2) != 0 || gizmo->hold_timer > 0.0f)) {
                    f32 left = gizmo->hold_timer - FRAMETIME;
                    gizmo->hold_timer = left;
                    if (left <= 0.0f) {
                        gizmo->hold_timer = 0.0f;
                    }
                    if (gizmo->hold_timer == 0.0f) {
                        if ((gizmo->flagse0 & 0x40) != 0 && (gizmo->flags & 0x200) != 0) {
                            FUN_009139b0(gizmo->anim_set, 1);
                            gizmo->flags &= ~0x200;
                        }
                        FUN_007c95d0(gizmo);
                        gizmo->flags &= ~0x800;
                    }
                }
            } else {
                FUN_007c95d0(gizmo);
            }
        } else {
            gizmo->flags &= ~0x1000;
            forwards = 1;
            if (gizmo->reversed) {
                FUN_007c9530(gizmo);
            } else {
                FUN_007c94b0(gizmo);
            }
            if (gizmo->reversed) {
                gizmo->hold_timer = 0.0f;
                gizmo->shake_timer = 0.0f;
            } else {
                gizmo->hold_timer = gizmo->unkb0;
                if (gizmo->unkb8 > 0.0f && (gizmo->flags & 0x800) == 0 && PIECES(gizmo)->state == 2) {
                    if (gizmo->shake_timer == 0.0f) {
                        shakes_now = 1;
                    }
                    gizmo->shake_timer += FRAMETIME;
                    if (gizmo->shake_timer >= gizmo->unkb8) {
                        gizmo->flags |= 0x800;
                        gizmo->shake_timer = 0.0f;
                    }
                } else {
                    gizmo->shake_timer = 0.0f;
                }
                if ((gizmo->flagse0 & 0x40) != 0 && (gizmo->flags & 0x200) == 0 && GizForce_AnimComplete((GIZFORCE_s *)gizmo) &&
                    (gizmo->unkb8 == 0.0f || (gizmo->flags & 0x800) != 0)) {
                    FUN_009139b0(gizmo->anim_set, 0);
                    gizmo->flags |= 0x200;
                }
            }
        }
        if (gizmo->shake_timer > 0.0f) {
            offset.x = SHAKE();
            offset.y = gizmo->stacked ? StackHeight(gizmo) : 0.0f;
            offset.y = SHAKE() + offset.y;
            offset.z = SHAKE();
            FUN_00913790(gizmo->anim_set, &offset);
            gizmo->flags |= 0x400;
            if (gizmo->sfx[0] != -1) {
                if (shakes_now || LOOPS(gizmo->sfx[0])) {
                    GameAudio_PlaySfxById(gizmo->sfx[0], &gizmo->place, 0, 0);
                }
            } else {
                GameAudio_PlaySfx(0x54, &gizmo->place, 0, 0);
            }
        }
        if ((PIECES(gizmo)->flags & 1) != 0 || stopped || (PIECES(gizmo)->flags & 4) != 0) {
            moves = 1;
            if (gizmo->stack != NULL) {
                if (!gizmo->stacked) {
                    gizmo->FUN_007ccc60();
                }
                if (gizmo->stacked) {
                    gizmo->stack->moving = 1;
                    offset.x = 0.0f;
                    offset.y = StackHeight(gizmo);
                    offset.z = 0.0f;
                    FUN_00913790(gizmo->anim_set, &offset);
                }
            }
            gizmo->delta.x = 1.0f;
            gizmo->place = gizmo->position;
            FUN_00913150(gizmo->anim_set, &gizmo->place, &gizmo->delta.x, 0, 3, 1, 1, 1);
            if (stopped) {
                if (GizForce_AnimComplete((GIZFORCE_s *)gizmo)) {
                    if (gizmo->sfx[1] != -1) {
                        GameAudio_PlaySfxById(gizmo->sfx[1], &gizmo->place, 0, 0);
                    }
                } else if (PIECES(gizmo)->state != 4 && gizmo->sfx[2] != -1) {
                    GameAudio_PlaySfxById(gizmo->sfx[2], &gizmo->place, 0, 0);
                }
            } else if ((PIECES(gizmo)->flags & 5) != 0 && gizmo->shake_timer == 0.0f && forwards) {
                if (gizmo->sfx[0] != -1) {
                    if (PIECES(gizmo)->state == 0 || LOOPS(gizmo->sfx[0])) {
                        GameAudio_PlaySfxById(gizmo->sfx[0], &gizmo->place, 0, 0);
                    }
                } else {
                    GameAudio_PlaySfx(0xe8, &gizmo->place, 0, 0);
                }
            }
            if ((gizmo->flagse0 & 0x2000) == 0) {
                for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                    if ((piece->data->flags & 2) == 0 && piece->data->id != -1) {
                        FUN_008c7b70((nuhspecial_s *)&piece->special->kind->special, piece->data->id);
                    }
                }
            }
        }
        if (PIECES(gizmo)->state == 2) {
            if (gizmo->stacked) {
                if (GizForce_Complete((GIZFORCE_s *)gizmo) && user == NULL) {
                    gizmo->flags |= 0x10;
                }
            } else if ((gizmo->unkb8 <= 0.0f || (gizmo->flags & 0x800) != 0) &&
                       ((gizmo->flagse0 & 0x40) == 0 || (gizmo->flags & 0x200) != 0) &&
                       (((u8 *)PIECES(gizmo))[5] != 0 || gizmo->unkb8 > 0.0f || (gizmo->flagse0 & 0x40) != 0)) {
                if ((gizmo->flags & 0x1000) == 0) {
                    if (gizmo->blowup != NULL && gizmo->blowup->blowup != NULL) {
                        gizmo->FUN_007ccd60((i32)world);
                        gizmo->flags |= 0x4000;
                    }
                    if (gizmo->unkfa != -1) {
                        if (gizmo->flagse0 & 0x20) {
                            if (gizmo->anim_set != NULL) {
                                for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                                    MagicVecIndy at;
                                    piece->special->kind->GetPlace(&at);
                                }
                            }
                        } else {
                            gizmo->FUN_007ccd60((i32)world);
                        }
                        FUN_009139b0(gizmo->anim_set, 0);
                        gizmo->flags |= 0x4000;
                    }
                    if (gizmo->studs != 0 && (gizmo->flags & 0x80) == 0) {
                        nuvec_s from;
                        nuvec_s way;
                        i32 hearts = FUN_008bbf90();
                        NuVecAdd(&from, &gizmo->place, &gizmo->stud_place);
                        NuVecRotateX(&way, &v010, gizmo->stud_angle_x);
                        NuVecRotateY(&way, &way, gizmo->stud_angle_y);
                        FUN_008c0d70(gizmo->studs, hearts, 0, 0, &from, &way, 2.0f, -1, gizmo->reach, 2000000.0f, 0, 1, 0);
                        gizmo->flags |= 0x80;
                    }
                    gizmo->flags |= 0x1000;
                }
                if (gizmo->flagse0 & 0x4000) {
                    GameAnimSet_JumpToStart((GAMEANIMSET_s *)gizmo->anim_set);
                    gizmo->SetVisible(1);
                    continue;
                }
            }
        } else if (!moves && PIECES(gizmo)->state == 0 && gizmo->stacked) {
            gizmo->FUN_007cccc0();
            gizmo->flags &= ~0x10;
        }
        if (gizmo->stack != NULL) {
            if (PIECES(gizmo)->state == 2) {
                if (stopped && gizmo->stack->how_many == (i8)gizmo->stack->count) {
                    gizmo->stack->complete = 1;
                    gizmo->stack->in_order = 1;
                    for (i32 i = 0; i < (u8)gizmo->stack->how_many; i++) {
                        i8 order = gizmo->stack->things[i]->order;
                        if (order != 0 && (order & (1 << i)) == 0) {
                            gizmo->stack->in_order = 0;
                            break;
                        }
                    }
                }
            } else {
                gizmo->stack->complete = 0;
                gizmo->stack->in_order = 0;
            }
        }
        if ((gizmo->flags & 0x2000) != 0 && GizForce_Complete((GIZFORCE_s *)gizmo)) {
            gizmo->flags &= ~0x2000;
        }
        if ((gizmo->flags & 0x4000) == 0 && (gizmo->flagse0 & 0x300) != 0) {
            *(u16 *)((u8 *)gizmo + 0x4e) |= 0x10;
        }
        if ((gizmo->flags & 0x20) != 0 && !GizForce_Complete((GIZFORCE_s *)gizmo)) {
            nuvec_s centre;
            f32 radius;
            if (gizmo->flagse0 & 0x400) {
                for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                    if ((((u16 *)piece->data)[1] & 1) != 0 || piece->special == NULL) {
                        continue;
                    }
                    radius = 0.0f;
                    NuSpecialGetRadius((nuhspecial_s *)&piece->special->kind->special, &centre, &radius);
                    radius = gizmo->delta.z * 1.2000000476837158 * radius;
                    numtx_s matrix;
                    piece->special->kind->GetMatrix(&matrix);
                    FUN_00623f10(&centre, &centre, &matrix);
                    MagicSparks(gizmo, &centre, radius);
                }
            } else if ((gizmo->flags & 0x8000) == 0) {
                radius = 0.0f;
                FUN_00913150(gizmo->anim_set, &centre, &radius, 0, 3, 1, 1, 1);
                radius = gizmo->delta.z * 1.2000000476837158 * radius;
                MagicSparks(gizmo, &centre, radius);
            }
        }
        gizmo->flags &= ~0x8000;
        if (gizmo->flagse0 & 0x400) {
            for (MagicPieceIndy *piece = PIECES(gizmo)->first; piece != NULL; piece = piece->next) {
                ((u16 *)piece->data)[1] &= ~1;
            }
        }
    }
    FUN_007e4f70();
    for (GizmoMagic *gizmo = (GizmoMagic *)First(); gizmo != NULL; gizmo = (GizmoMagic *)gizmo->Next()) {
        if (gizmo->flags & 0x20) {
            if ((gizmo->flags & 0x100000) == 0) {
                unk40.FUN_007d0970(&gizmo, NULL);
                gizmo->flags |= 0x100000;
            }
        } else if (gizmo->flags & 0x100000) {
            unk40.FUN_007d3690(&gizmo);
            gizmo->flags &= ~0x100000;
        }
    }
}

i32 FUN_0079b180(MagicSpecialKindIndy *kind, nuvec_s *place, f32 *radius);

struct GrabKindIndy {
    u8 pad00[2];
    u16 flags; // 0x02
};

struct GrabPieceIndy {
    u8 pad00[8];
    MagicSpecialIndy *special; // 0x08
    u8 pad0c[0xc];
    GrabKindIndy *kind; // 0x18
};

struct MoveGlowTarget *FUN_008b0480(struct MoveObj *object);
#define LOOKED_AT(object) ((ItemObjIndy *)FUN_008b0480((MoveObj *)(object)))
void Unk0062bf20_Init(void *glow);
void *FUN_00458e90(WORLDINFO_s *world);
extern f32 g_unk00ec7530;
extern f32 g_unk00ec758c;

struct BlockManagerIndy {
    void *FUN_00866d60(void *thing);
    void FUN_00868b60(void *thing, nuvec_s *place);
};

BlockManagerIndy *FUN_00867c10(void);

#define GLOW_PLACE(object) ((nuvec_s *)((u8 *)(object) + 0x9c8))
#define GLOW_SIZE(object) OBJ_F32(object, 0x9e8)
#define GLOW_TIME(object) OBJ_U16(object, 0x9f0)

// How big the glow is around what a character looks at with magic.
void FUN_007cb100(GameObject_s *object_, u16 when) {
    ItemObjIndy *object = OBJ(object_);
    if (OBJ_F32(object, 0x9dc) <= 0.0f || object->target == NULL) {
        return;
    }
    u8 *target = (u8 *)object->target;
    switch (object->target_kind) {
        case 0: {
            GizmoMagic *gizmo = (GizmoMagic *)target;
            if (!gizmo->visible) {
                Unk0062bf20_Init(GLOW_PLACE(object));
                return;
            }
            GLOW_SIZE(object) = gizmo->delta.x;
            GLOW_SIZE(object) = GLOW_SIZE(object) * gizmo->delta.z;
            GLOW_TIME(object) = when;
            *GLOW_PLACE(object) = gizmo->place;
            gizmo->flags |= 0x8000;
            break;
        }
        case 1: {
            GrabPieceIndy *piece = (GrabPieceIndy *)target;
            f32 before = GLOW_SIZE(object);
            if (piece->special == NULL) {
                Unk0062bf20_Init(GLOW_PLACE(object));
                return;
            }
            FUN_0079b180((MagicSpecialKindIndy *)piece->special, GLOW_PLACE(object), &GLOW_SIZE(object));
            numtx_s matrix;
            piece->special->kind->GetMatrix(&matrix);
            FUN_00623f10(GLOW_PLACE(object), GLOW_PLACE(object), &matrix);
            GLOW_TIME(object) = when;
            GLOW_SIZE(object) = GLOW_SIZE(object) * before;
            if (piece->kind != NULL) {
                piece->kind->flags |= 1;
            }
            break;
        }
        case 5: {
            ItemObjIndy *other = LOOKED_AT(object_);
            f32 size = OBJ_F32(other, 0x212c) > OBJ_F32(other, 0x2130) ? OBJ_F32(other, 0x212c) : OBJ_F32(other, 0x2130);
            GLOW_TIME(object) = when;
            GLOW_SIZE(object) = size * 1.75;
            GLOW_PLACE(object)->x = other->centre.x;
            GLOW_PLACE(object)->y = (OBJ_F32(other, 0x1e2c) - OBJ_F32(other, 0x1e28)) * 0.5 * OBJ_F32(other, 0x2018) +
                                    (OBJ_F32(other, 0x1e28) * OBJ_F32(other, 0x2018) + other->head.y);
            GLOW_PLACE(object)->z = other->centre.z;
            break;
        }
        case 3: {
            if ((target[0x15c] & 1) == 0) {
                Unk0062bf20_Init(GLOW_PLACE(object));
                return;
            }
            nuhspecial_s *special = (nuhspecial_s *)(target + 0x160);
            if (NuSpecialExistsFn(special)) {
                nuvec_s unused;
                NuSpecialGetRadius(special, &unused, &GLOW_SIZE(object));
                GLOW_SIZE(object) += GLOW_SIZE(object);
            } else {
                GLOW_SIZE(object) = OBJ_F32(target, 0xe0) + OBJ_F32(target, 0xe0);
            }
            GLOW_TIME(object) = when;
            *GLOW_PLACE(object) = *(nuvec_s *)(target + 0x30);
            break;
        }
        case 0x2f:
            if (target[0x14c] == 0) {
                Unk0062bf20_Init(GLOW_PLACE(object));
                return;
            }
            GLOW_TIME(object) = when;
            GLOW_SIZE(object) = OBJ_F32(target, 0x114) + OBJ_F32(target, 0x114);
            *GLOW_PLACE(object) = *(nuvec_s *)(target + 0xc8);
            break;
    }
    GLOW_SIZE(object) = GLOW_SIZE(object) * g_unk00ec7530;
}

// The rope between a magician and who hangs on it. It is part of the character.
struct GrabRopeIndy { // size 0x60
    numtx_s matrix;
    f32 unk40; // 0x40
    f32 unk44; // 0x44
    f32 unk48; // 0x48
    f32 unk4c; // 0x4c
    u8 pad50[4];
    f32 unk54; // 0x54
    u16 flags; // 0x58
    u8 pad5a[2];
    i32 unk5c; // 0x5c

    void FUN_007caa30(u16 value);
    void FUN_007caa40(i32 value);
    void FUN_007caa50(numtx_s *value);
    void FUN_007caa60(f32 value);
    void FUN_007caa70(f32 value);
    void FUN_007caa80(f32 value);
    void FUN_007caa90(f32 value);
    void FUN_007caaa0(f32 value);
};

struct GrabSpotIndy {
    u8 pad00[0xc];
    u8 *unk0c; // 0x0c

    MagicVecIndy *FUN_007caa10();
};

struct GrabSwingIndy { // size 0xf0
    u16 flags;
    u8 pad02[0xd4 - 0x2];
    f32 unkd4; // 0xd4
    f32 unkd8; // 0xd8
    f32 unkdc; // 0xdc
    f32 unke0; // 0xe0
    u8 pade4[0xf0 - 0xe4];

    void FUN_007ca9c0(f32 value);
    void FUN_007ca9d0(f32 value);
    void FUN_007ca9e0(f32 value);
    void FUN_007ca9f0(f32 value);
    void FUN_007caa00(u16 value);
    void FUN_0090ebe0(f32 time, GrabRopeIndy *rope);
    MagicVecIndy FUN_0090ea70(GrabRopeIndy *rope);
    void FUN_0090e970(MagicVecIndy *place, numtx_s *matrix);
    void FUN_0090fa30(GameObject_s *object, GrabSpotIndy *spot, GrabRopeIndy *rope, MagicVecIndy *push, f32 power);
    void FUN_0090f300(GrabSpotIndy *spot, GrabRopeIndy *rope, MagicVecIndy *speed, MagicVecIndy *unk, f32 time, WORLDINFO_s *world);
};

void GrabSwingIndy::FUN_007ca9c0(f32 value) {
    unkd8 = value;
}

void GrabSwingIndy::FUN_007ca9d0(f32 value) {
    unkd4 = value;
}

void GrabSwingIndy::FUN_007ca9e0(f32 value) {
    unkdc = value;
}

void GrabSwingIndy::FUN_007ca9f0(f32 value) {
    unke0 = value;
}

void GrabSwingIndy::FUN_007caa00(u16 value) {
    flags |= value;
}

extern u8 g_unk00ec74d0[];

MagicVecIndy *GrabSpotIndy::FUN_007caa10() {
    if (unk0c != NULL) {
        return (MagicVecIndy *)(unk0c + 0x70);
    }
    return (MagicVecIndy *)g_unk00ec74d0;
}

void GrabRopeIndy::FUN_007caa30(u16 value) {
    flags |= value;
}

void GrabRopeIndy::FUN_007caa40(i32 value) {
    unk5c = value;
}

static __declspec(noinline) void FUN_007ca760(numtx_s *out, numtx_s *in) {
    *(MagicVecIndy *)&out->m00 = *(MagicVecIndy *)&in->m00;
    *(MagicVecIndy *)&out->m10 = *(MagicVecIndy *)&in->m10;
    *(MagicVecIndy *)&out->m20 = *(MagicVecIndy *)&in->m20;
    *(MagicVecIndy *)&out->m30 = *(MagicVecIndy *)&in->m30;
}

void GrabRopeIndy::FUN_007caa50(numtx_s *value) {
    FUN_007ca760(&matrix, value);
}

void GrabRopeIndy::FUN_007caa60(f32 value) {
    unk44 = value;
}

void GrabRopeIndy::FUN_007caa70(f32 value) {
    unk48 = value;
}

void GrabRopeIndy::FUN_007caa80(f32 value) {
    unk40 = value;
}

void GrabRopeIndy::FUN_007caa90(f32 value) {
    unk4c = value;
}

void GrabRopeIndy::FUN_007caaa0(f32 value) {
    unk54 = value;
}

MemoryManager *FUN_007caab0(void) {
    return g_unk00f16c68;
}

f32 NuVecMag(nuvec_s *a);
void NuVecInvMtxTransform(nuvec_s *out, nuvec_s *in, numtx_s *matrix);
void KeepPointOnScreen(nuvec_s *position, nuvec_s *velocity);
void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                     unsigned char green, unsigned char blue, unsigned int flags, float time);
void *FUN_007b02b0(GameObject_s *object, nuvec_s *place, i32 unk);
void FUN_0078ed40(i32 *pad, i32 a, i32 b);
void FUN_007a9e50(void *packet, i32 animation);
void PlayHurtSfx(GameObject_s *object);
void SetFlicker(GameObject_s *object, f32 time);
void FUN_0078ee80(GameObject_s *object);
GameObject_s *FUN_007c8970(GameObject_s *object, i32 unk, i32 *how);
void FUN_008c9910(GameObject_s *object, i32 unk);
extern nuvec_s v100;
extern f32 g_unk00ec7044;
extern f32 g_unk00ecac2c;
extern f32 g_unk00ecac30;
extern i32 g_unk00ec6f80; // the context of being pushed over
extern i32 g_unk010599d8; // where the stick pointed
extern f32 g_unk010599dc;
extern f32 g_unk010599e0; // which way it swings
extern f32 g_unk010599e4; // for how long
extern i16 g_unk00ec7b1c; // animations
extern i16 g_unk00ec7e14;
extern i16 g_unk00ec7e18;
extern i16 g_unk00ec7e1c;
extern i16 g_unk00ec7e24;
extern i16 g_unk00ec7f6c;
extern i16 g_unk00ec7f70;
extern i16 g_unk00ec7f74;
extern i16 g_unk00ec7f78;
extern i16 g_unk00ec7f7c;
extern f32 g_unk00ec751c;
extern f32 g_unk00ec75cc;
extern f32 g_unk00ec75d0;
extern f32 g_unk00ec75d4;
extern f32 g_unk00ec75d8;
extern f32 g_unk00ec75dc;
extern f32 g_unk00ec75e0;
extern f32 g_unk00ec75e4;
extern f32 g_unk00ec75e8;
extern f32 g_unk00ec75ec;
extern f32 g_unk00ec75f0;
extern f32 g_unk00ec75f4;
extern f32 g_unk00ec75f8;
extern f32 g_unk00ec75fc;
extern f32 g_unk00ec7600;
extern f32 g_unk00ec7604;
extern f32 g_unk00ec7608;
extern f32 g_unk00ec760c;
extern f32 g_unk00ec7610;
extern f32 g_unk00ec7614;
extern f32 g_unk00ec7618;
extern f32 g_unk00ec761c;
extern f32 g_unk00ec7620;
extern f32 g_unk00ec7624;
extern f32 g_unk00ec7628;
extern f32 g_unk00ec762c;

struct GrabPadIndy {
    u8 pad00[0x9a];
    u8 stick_x; // 0x9a
    u8 stick_y; // 0x9b
    u8 right;   // 0x9c
    u8 left;    // 0x9d
    u8 up;      // 0x9e
    u8 down;    // 0x9f
    u8 pada0[6];
    u8 trigger_a; // 0xa6
    u8 trigger_b; // 0xa7
};

#define SWING(object) ((GrabSwingIndy *)((u8 *)(object) + 0x1ab0))
#define ROPE(object) ((GrabRopeIndy *)((u8 *)(object) + 0x1ba0))
#define SPOT(object) ((GrabSpotIndy *)((u8 *)(object) + 0x1c00))
#define DEGREES 0.0054931640625

static __forceinline i32 SignedAngle(i32 angle) {
    angle &= 0xffff;
    if (angle >= 0x8000) {
        angle -= 0x10000;
    }
    return angle;
}

static __forceinline void Between(MagicVecIndy *out, nuvec_s *to, nuvec_s *from) {
    MagicVecIndy other;
    out->From(to);
    other.From(from);
    out->x -= other.x;
    out->y -= other.y;
    out->z -= other.z;
}

// Swings who hangs in the air around, with the stick. Returns 0 when he is
// let go.
static __forceinline i32 SwingHeld(ItemObjIndy *object, ItemObjIndy *held, ItemObjIndy *before, i32 held_down) {
    GameObject_s *object_ = (GameObject_s *)object;
    if (object->pad == NULL || PAD(object) == NULL) {
        return 0;
    }
    GrabPadIndy *pad = (GrabPadIndy *)PAD(object);
    f32 pad_x = (f32)pad->right - pad->left;
    f32 pad_y = (f32)pad->up - pad->down;
    f32 x = (pad->stick_x - 127.5f) * 0.007843137718737125;
    f32 y = (pad->stick_y - 127.5f) * -0.007843137718737125;
    if (FUN_007c9930(x) < 0.25f) {
        x = 0.0f;
    }
    if (FUN_007c9930(y) < 0.25f) {
        y = 0.0f;
    }
    if (x == 0.0f && y == 0.0f) {
        x = pad_x;
        y = pad_y;
    }
    MagicVecIndy stick;
    stick.x = x;
    stick.y = 0.0f;
    stick.z = y;
    stick.w = 1.0f;
    if (object->phase <= 1) {
        if (!held_down && g_unk010599e4 < 0.75f) {
            return 0;
        }
        if (object->phase == 1 && !held_down) {
            if (FUN_007c9930(SPIN(before)) > 6.5 || NuVecMag(SPEED(held)) > 0.44999998807907104) {
                return 0;
            }
            object->phase = 2;
        }
    }
    if (object->phase == 3 && !held_down && g_unk00ec762c < FUN_007c9930(SPIN(before))) {
        return 0;
    }
    GrabRopeIndy *rope = ROPE(object);
    MagicVecIndy hangs = SWING(object)->FUN_0090ea70(rope);
    if (object->phase > 0 && hangs.y < -0.8999999761581421 && y < -0.8999999761581421 && object->phase == 1 && SPIN_AXIS(before) == 3) {
        f32 turned = SignedAngle(-ANGLE_SIDE(before)) * DEGREES;
        turned = turned >= 0.0f ? turned : -turned;
        if (g_unk00ec7628 > turned) {
            return 0;
        }
    }
    if (object->phase >= 2 && y < -0.8999999761581421) {
        return 0;
    }
    if (object->phase == 0) {
        g_unk010599e0 = 0.0f;
        SPIN(before) = 0.0f;
        g_unk010599e4 = 0.0f;
        held->move_target = object;
        SPIN_AXIS(held) = 3;
        MagicVecIndy spot = *SPOT(held)->FUN_007caa10();
        MagicVecIndy way;
        Between(&way, &held->head, &object->head);
        way.Normalize();
        MagicVecIndy place;
        place.From(&object->head);
        place.y = object->head.y + 0.75;
        f32 far_away = FUN_007c9950(0.1f, 2.0f) + 0.8999999761581421;
        place.x += way.x * far_away;
        place.y += way.y * far_away;
        place.z += way.z * far_away;
        spot.x = place.x;
        spot.z = place.z;
        spot.w = place.w;
        spot.y = object->head.y + 0.699999988079071;
        numtx_s matrix;
        FUN_007ca760(&matrix, &vumtx_identity);
        NuMtxPreRotateY(&matrix, (i32)(FUN_007c9c70(way.x, way.z) * 10430.3779296875));
        *(MagicVecIndy *)&matrix.m30 = place;
        matrix.m33 = 1.0f;
        rope->unk40 = 1.4f;
        rope->unk48 = 1.2f;
        rope->unk44 = 0.1f;
        rope->unk4c = 0.3f;
        rope->unk54 = 0.5f;
        SWING(object)->flags |= 3;
        rope->flags |= 0xc;
        rope->unk5c = 1;
        FUN_007ca760(&rope->matrix, &matrix);
        SWING(object)->FUN_0090e970(&spot, &rope->matrix);
        SWING(object)->unkdc = g_unk00ec7624;
        SWING(object)->unke0 = g_unk00ec7620;
        FUN_008cb290(object_, &held->head);
        object->phase = 1;
    }
    f32 power = 0.0f;
    if (object->phase == 0) {
        NewRumble(PAD(object), (f32)(FUN_007c9950(g_unk010599e4, 0.75f) * 0.5), 0);
    } else if (object->phase == 1) {
        power = NuSinApprox(ANGLE_SIDE(before)) * FUN_007c9950(SPIN(before), g_unk00ec761c);
        NewRumble(PAD(object), (f32)(FUN_007c9930(power) * 0.5), 0);
    } else if (object->phase == 2 || object->phase == 3) {
        power = NuSinApprox(ANGLE_FORWARD(before)) * FUN_007c9950(SPIN(before), g_unk00ec761c);
        NewRumble(PAD(object), (f32)(FUN_007c9930(power) * 0.5), 0);
    }
    if (object->phase == 2 && SPIN_AXIS(before) == 3) {
        i32 side = SignedAngle(-ANGLE_SIDE(before));
        if (g_unk00ec7618 > FUN_007c9930(SPIN(before))) {
            f32 turned = side * DEGREES;
            turned = turned >= 0.0f ? turned : -turned;
            if (g_unk00ec7628 > turned) {
                SPIN_AXIS(before) = 1;
                SPIN(before) = 0.0f;
                object->phase = 3;
            }
        }
    }
    MagicVecIndy push;
    push.x = 0.0f;
    push.y = 0.0f;
    push.z = 0.0f;
    push.w = 1.0f;
    g_unk010599e4 += FRAMETIME;
    f32 part = FUN_007c9950(g_unk010599e4, g_unk00ec7614);
    if (part > 1.0f) {
        part = 1.0f;
    }
    SWING(object)->unkd8 = g_unk00ec7610;
    SWING(object)->unkd4 = (g_unk00ec760c - g_unk010599dc) * part + g_unk010599dc;
    f32 calm = FUN_007c9950(FUN_007c9930(g_unk010599e0), g_unk00ec7608);
    if (calm > 1.0f) {
        calm = 1.0f;
    } else if (calm < 0.0f) {
        calm = 0.0f;
    }
    calm = 1.0f - calm;
    if (object->phase == 2 || object->phase == 3) {
        calm = 0.0f;
    }
    SWING(object)->FUN_0090fa30(object_, SPOT(held), rope, &push, calm);
    MagicVecIndy speed;
    MagicVecIndy unused;
    SWING(object)->FUN_0090f300(SPOT(held), rope, &speed, &unused, FRAMETIME, WORLD);
    *SPEED(held) = *(nuvec_s *)&speed;
    MagicVecIndy local;
    local.From(SPEED(held));
    numtx_s turned = rope->matrix;
    MagicVecIndy nowhere;
    nowhere.From(&v000);
    *(MagicVecIndy *)&turned.m30 = nowhere;
    turned.m33 = 1.0f;
    NuVecInvMtxTransform((nuvec_s *)&local, (nuvec_s *)&local, &turned);
    MagicVecIndy up;
    up.From(&v010);
    MagicVecIndy side;
    side.From(&v100);
    NuVecRotateZ((nuvec_s *)&up, (nuvec_s *)&up, -ANGLE_SIDE(before));
    NuVecRotateZ((nuvec_s *)&side, (nuvec_s *)&side, -ANGLE_SIDE(before));
    MagicVecIndy way = local;
    way.Normalize();
    f32 along = 0.0f;
    if (SPIN_AXIS(before) == 3) {
        along = NuVecDot((nuvec_s *)&way, (nuvec_s *)&side);
    } else if (SPIN_AXIS(before) == 1) {
        along = NuVecDot((nuvec_s *)&way, (nuvec_s *)&up);
    }
    i32 turns = 0;
    i32 pointed = (i32)(FUN_007c9c70(x, y) * 10430.3779296875);
    if (stick.FUN_004189f0() >= 0.10000000149011612) {
        i32 change = SignedAngle(pointed - g_unk010599d8);
        f32 fast = FUN_007c9950((f32)(change * DEGREES), FRAMETIME);
        if (change < 0) {
            turns = -1;
        }
        fast = FUN_007c9930(fast);
        if (g_unk00ec7604 <= fast && g_unk00ec7600 > fast) {
            if (change > 0) {
                turns = 1;
            } else if (change < 0) {
                turns = -1;
            }
        }
    }
    g_unk010599d8 = pointed;
    if (SPIN_AXIS(before) == 1 && held_down) {
        g_unk010599e0 = -1.0f;
        turns = -1;
    } else if ((f32)((GrabPadIndy *)PAD(object))->trigger_a > 0.0f) {
        turns = 1;
        g_unk010599e0 = 1.0f;
    } else if ((f32)((GrabPadIndy *)PAD(object))->trigger_b > 0.0f) {
        g_unk010599e0 = -1.0f;
        turns = -1;
    }
    f32 swing = g_unk00ec75fc * g_unk010599e0;
    f32 pull = g_unk00ec75fc * (local.FUN_004189f0() * along) * calm;
    f32 total = pull + swing;
    f32 back = g_unk00ec75f8;
    i32 swings = local.FUN_004189f0() > 0.10000000149011612 ? 1 : 0;
    i32 upright = 0;
    if (object->phase == 2 && SPIN_AXIS(before) == 3) {
        back = g_unk00ec75f4;
        upright = 1;
    } else if (object->phase > 0 && hangs.y < -0.8999999761581421 && y < -0.8999999761581421) {
        back = g_unk00ec75f4;
        upright = 1;
    } else if (!swings && FUN_007c9930(g_unk010599e0) < 0.10000000149011612 && g_unk00ec75f0 > FUN_007c9930(SPIN(before))) {
        upright = 1;
    }
    if (upright) {
        i32 off = 0;
        if (SPIN_AXIS(before) == 3) {
            off = SignedAngle(-ANGLE_SIDE(before));
        } else if (SPIN_AXIS(before) == 1) {
            off = SignedAngle(-ANGLE_FORWARD(before));
        }
        f32 soft = 1.0f;
        f32 far_off = (f32)(off * DEGREES);
        f32 how_far = FUN_007c9930(far_off);
        if (g_unk00ec7628 > how_far && ((total < 0.0f && far_off < 0.0f) || (total > 0.0f && far_off > 0.0f))) {
            f32 degrees = FUN_007c9950(how_far, g_unk00ec7628) * 90.0;
            soft = NuSinApprox((i32)(degrees * 182.04444885253906));
        }
        total += far_off * back * soft;
    }
    if (turns == 1) {
        g_unk010599e0 += FUN_007c9950(1.0f, g_unk00ec75ec) * FRAMETIME;
    } else if (turns == -1) {
        g_unk010599e0 -= FUN_007c9950(1.0f, g_unk00ec75ec) * FRAMETIME;
    } else if (g_unk010599e0 < 0.0f) {
        g_unk010599e0 += FUN_007c9950(1.0f, g_unk00ec75e8) * FRAMETIME;
    } else if (g_unk010599e0 > 0.0f) {
        g_unk010599e0 -= FUN_007c9950(1.0f, g_unk00ec75e8) * FRAMETIME;
    }
    if (g_unk010599e0 > 1.0f) {
        g_unk010599e0 = 1.0f;
    } else if (g_unk010599e0 < -1.0f) {
        g_unk010599e0 = -1.0f;
    }
    f32 spin = total * FRAMETIME + SPIN(before);
    SPIN(before) = spin;
    if (spin > g_unk00ec761c) {
        SPIN(before) = g_unk00ec761c;
    } else {
        f32 least = -g_unk00ec761c;
        if (spin < least) {
            SPIN(before) = least;
        }
    }
    if (SPIN_AXIS(before) == 3) {
        ((u8 *)before)[0x1ee2] = 3;
        ANGLE_SIDE(before) += (u16)(SPIN(before) * 182.0);
    } else if (SPIN_AXIS(before) == 1) {
        ((u8 *)before)[0x1ee2] = 0;
        ANGLE_FORWARD(before) += (u16)(SPIN(before) * 182.0);
    }
    f32 keep = 1.0f;
    if (g_unk00ec75e4 < local.FUN_004189f0()) {
        if ((along > 0.0f && SPIN(before) > 0.0f) || (along < 0.0f && SPIN(before) < 0.0f)) {
            f64 rest = 1.0f - FUN_007c9930(g_unk010599e0);
            keep = 1.0f - FUN_007c9930(pull) * g_unk00ec75e0 * rest;
        }
    }
    if ((g_unk00ec75dc < along && g_unk00ec75d8 < local.FUN_004189f0()) || FUN_007c9930(g_unk010599e0) > 0.7f) {
        keep *= g_unk00ec75d4;
    } else {
        keep *= g_unk00ec75d0;
    }
    SPIN(before) = keep * SPIN(before);
    MagicVecIndy lean;
    NuVecRotateZ((nuvec_s *)&lean, (nuvec_s *)&local, -ANGLE_SIDE(before));
    f32 much = g_unk00ec75cc;
    if (much < lean.y) {
        before->animation = g_unk00ec7f78;
    } else if (lean.y < -much) {
        before->animation = g_unk00ec7f7c;
    } else if (lean.z > much) {
        before->animation = g_unk00ec7f80;
    } else if (lean.z < -much) {
        before->animation = g_unk00ec7f6c;
    } else if (lean.x > much) {
        before->animation = g_unk00ec7f70;
    } else if (lean.x < -much) {
        before->animation = g_unk00ec7f74;
    } else {
        before->animation = g_unk00ec7f6c;
    }
    // Shows what he would fly into.
    nuvec_s *mark = NULL;
    MagicTargetIndy target;
    MagicVecIndy ahead;
    Between(&ahead, &before->centre, &object->head);
    ahead.Normalize();
    if (FUN_007caac0(WORLD, object_, NULL, &target, (nuvec_s *)&ahead) != NULL) {
        if (object->flags4c & 0x100) {
            if ((i32)target.gizmo != object->lock_group) {
                FUN_0078ed40((i32 *)PAD(object), 1, 0);
                GameAudio_PlaySfx(object->player == 1 ? 0x83 : 0x82, &object->centre, 0, 0);
            }
            object->lock_timer = g_unk00ec7044;
        }
        *(nuvec_s *)((u8 *)object + 0x7dc) = *(nuvec_s *)&target.special;
        *(nuvec_s *)((u8 *)object + 0x7e8) = v000;
        mark = target.found == 4 ? &OBJ(target.gizmo)->centre : (nuvec_s *)&target.special;
    } else if (object->lock_group != 0 && object->lock_kind != -1 && object->lock_timer > 0.0f) {
        f32 left = object->lock_timer - FRAMETIME;
        object->lock_timer = left;
        if (left <= 0.0f) {
            object->lock_group = 0;
            object->lock_kind = -1;
        } else {
            target.gizmo = (MagicBlowupGizmoIndy *)object->lock_group;
            *(nuvec_s *)&target.special = *(nuvec_s *)((u8 *)object + 0x7dc);
            target.found = object->lock_kind;
            if (target.found == 4) {
                i32 joint = ((i8 *)CONFIG(target.gizmo))[0x321];
                mark = joint == -1 ? &OBJ(target.gizmo)->centre : (nuvec_s *)&OBJ(target.gizmo)->joints[joint].m30;
            } else {
                mark = (nuvec_s *)&target.special;
            }
        }
    }
    object->lock_group = (i32)target.gizmo;
    object->lock_kind = target.found;
    if (mark != NULL) {
        KeepPointOnScreen(&object->cursor, &object->cursor_velocity);
        AddGameMessage((char *)"[ ]", mark, 1.0f, mark, 1.0f, 0xff, 0xff, 0xff, 0, 0.5f);
        FUN_007b02b0(object_, mark, 1);
        GameAudio_PlaySfx(0x6f, &object->centre, 0, 0);
    }
    return 1;
}

// Holds somebody in the air with the Force: throws him around, chokes him or
// lets him swing.
void FUN_007d0a40(GameObject_s *object_, i32 start, i32 held_down) {
    ItemObjIndy *object = OBJ(object_);
    if (object_ == player) {
        SWING(object)->FUN_0090ebe0(FRAMETIME, ROPE(object));
    }
    if (g_unk00ec6f90 == -1 || g_unk00ec6f94 == -1) {
        return;
    }
    if (object->context == g_unk00ec6f90) {
        AlertSurroundingCreatures(object_, &object->centre, 0);
        if (((u8 *)object->pad)[0x5a] & 0x10) {
            held_down = 1;
        }
        ItemObjIndy *before = object->move_target;
        CheckHeld(object);
        ItemObjIndy *held = object->move_target;
        if (held != NULL) {
            SetObjAsHeadTarget(object_, (GameObject_s *)held, 4, 1.0f, 0.0f, 0.0f);
            SetObjAsHeadTarget((GameObject_s *)held, object_, 4, 1.0f, 0.0f, 0.0f);
            object->old_target = held;
            object->old_target_kind = 5;
            if (object->flags1a3c & 0x800) {
                if (held != NULL && (object->flags1a3c & 0x100) != 0) {
                    FUN_007c8590(object_, (GameObject_s *)held);
                }
            } else if (object->flags1a3c & 0x400) {
                if (!SwingHeld(object, held, before, held_down)) {
                    FUN_004c6fa0(object_, 0);
                    return;
                }
            } else {
                if (held != NULL) {
                    NewRumble(PAD(held), (f32)(qrand() * 1.52587890625e-05 * 0.4000000059604645), 0);
                    if (object->flags1a3c & 0x100) {
                        FUN_007c8590(object_, (GameObject_s *)held);
                    }
                }
                if (held->context != g_unk00ec6f94 || ((*(u8 **)((u8 *)held + 0x1fd0))[0x10] & 0x20) != 0 ||
                    !FUN_007ad700(held->model, held->animation) || CurrentAnim((ANIMPACKET_s *)held->anim_packet) == held->animation) {
                    object->timer += FRAMETIME;
                }
                NewRumble(PAD(object), (f32)(qrand() * 1.52587890625e-05 * 0.4000000059604645), 0);
                f32 long_enough;
                if (object->flags1a3c & 0x200) {
                    long_enough = g_unk00ec753c;
                } else if ((object->flags1a3c & 0x80) != 0 || (object->flags1a3c & 0x100) != 0) {
                    long_enough = g_unk00ec7538;
                } else {
                    long_enough = g_unk00ec7534;
                }
                i32 throws = 0;
                object->phase = 0;
                if ((object->flags4c & 0x100) != 0 && (object->flags48 & 0x40000) == 0 && g_unk010599b4 != 0 &&
                    (held->flags4c & 0x100) == 0 && object->timer > 0.20000000298023224 && OBJ_F32(object->pad, 0x28) > 0.0f) {
                    i32 heavy = (object->flags1a3c >> 8) & 1;
                    if ((!heavy || (*(u32 *)(CONFIG(held) + 0x204) & 0x4000) == 0) && ((object->flags1a3c & 0x80) != 0 || heavy)) {
                        u16 angle = OBJ_U16(object, 0x1fd4);
                        object->phase = 1;
                        object->cursor.x = NuSinApprox(angle) * 0.5 + object->head.x;
                        object->cursor.y = (OBJ_F32(object, 0x30) - OBJ_F32(object, 0x24)) * 0.0 + OBJ_F32(object, 0x24);
                        object->cursor.z = NuCosApprox(angle) * 0.5 + object->head.z;
                        u16 way = (u16)(FUN_007c9c70(held->head.x - object->head.x, held->head.z - object->head.z) * 10430.3779296875);
                        i32 off = RotDiff(FUN_007901c0(object_, (i32)object->pad), way);
                        if ((off < 0 ? -off : off) < 0xaaa) {
                            throws = 1;
                        } else {
                            f32 most = long_enough - 0.30000001192092896;
                            if (object->timer >= most) {
                                object->timer = most;
                            }
                        }
                    }
                }
                if (object->timer >= long_enough ||
                    ((object->flags1a3c & 0x80) == 0 && (object->flags1a3c & 0x300) == 0 && object->timer > 0.20000000298023224 &&
                     ((u8 *)before)[0x1ee0] != 0 && FUN_007c9930(OBJ_F32(before, 0x728)) < NuSinApprox(0x6aaa))) {
                    if (throws) {
                        FUN_007afbd0(&object->cursor, -1);
                        object->move_target = NULL;
                        OBJ_U16(object->pad, 0x5a) &= ~0x10;
                        OBJ_U32(object, 0x17b8) = 0;
                        held->move_target = NULL;
                        FUN_007cad50((GameObject_s *)held);
                        if (throws == 1 && g_unk00ec6f80 != -1) {
                            GameAudio_PlaySfx(0xe4, &object->centre, 0, 0);
                            FUN_0078ee80(object_);
                            PlayHurtSfx((GameObject_s *)held);
                            GameCam_NewShake(NULL, 0.75f, 0.75f, 1.0f, 0);
                            FUN_007afbd0(&held->cursor, g_unk00ec6f80);
                            ((u8 *)held)[0x85b] = object->player;
                            if (FUN_007ad700(held->model, g_unk00ec7e24)) {
                                held->animation = g_unk00ec7e24;
                                FUN_007a9e50(held->anim_packet, -1);
                            } else {
                                held->animation = g_unk00ec7b0c;
                            }
                            ((u8 *)held)[0x1ee7] = 1;
                            held->timer = 0.0f;
                            held->lock_timer = 2.0f;
                            i32 angle = (u32)(FUN_007c9c70(held->centre.x - object->centre.x, held->centre.z - object->centre.z) *
                                              10430.3779296875);
                            f32 speed = (qrand() * 1.52587890625e-05 * 0.4000000059604645 + 0.800000011920929) * g_unk00ecac2c;
                            held->cursor.x = NuSinApprox(angle) * speed;
                            held->cursor.z = NuCosApprox(angle) * speed;
                            held->aim_flags &= ~0x200;
                            SPEED(held)->y = (qrand() * 1.52587890625e-05 * 0.4000000059604645 + 0.800000011920929) * g_unk00ecac30;
                            if (object->player == 0 || object->player == 1) {
                                ((u8 *)held)[0x85b] = object->player;
                            } else {
                                ((u8 *)held)[0x85b] = 0xff;
                            }
                            SetFlicker((GameObject_s *)held, 0.4f);
                        }
                    } else if (object->flags1a3c & 0x400) {
                        object->lock_timer = 0.5f;
                        held->lock_timer = 2.0f;
                    } else if ((object->flags1a3c & 0x200) != 0 ||
                               (((*(u8 **)((u8 *)held + 0x1fd0))[0x10] & 0x10) != 0 && ((u8 *)held)[0x1ee6] > 1)) {
                        if (object->flags1a3c & 0x200) {
                            FUN_0048d620((GameObject_s *)held, g_unk00ec751c, 0);
                            held->unk0858 = 1;
                            OBJ_F32(held, 0x800) = qrand() * 1.52587890625e-05 * 0.30000001192092896 + 0.20000000298023224;
                        } else {
                            FUN_0048d620((GameObject_s *)held, g_unk00ecac38, 0);
                        }
                        NewBuzz(PAD(object), 0.1f, 0);
                        GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
                    } else {
                        i32 player_only;
                        i32 damage;
                        if (FreePlay != 0 && (object->flags1a3c & 0x100) != 0 && (*(u32 *)(CONFIG(held) + 0x204) & 0x4000) != 0) {
                            player_only = 1;
                            damage = 0;
                        } else {
                            player_only = 0;
                            damage = 1;
                            if (held->player == 0xff) {
                                damage = ((i8 *)held)[0x1ee7];
                            }
                        }
                        if (ObjHitObj(object_, (GameObject_s *)held, damage, 0, 0, 1) != 2) {
                            if ((object->flags1a3c & 0x80) != 0 && player_only == 0) {
                                OBJ_F32(held, 0x1880) = 0.2f;
                            }
                            i32 angle = (i32)(FUN_007c9c70(held->centre.x - object->centre.x, held->centre.z - object->centre.z) *
                                              10430.3779296875);
                            SPEED(held)->x = NuSinApprox(angle) * 3.0;
                            SPEED(held)->z = NuCosApprox(angle) * 3.0;
                        }
                        if (object->move_target != NULL) {
                            ItemObjIndy *other = object->move_target;
                            other->move_target = NULL;
                            FUN_007cad50((GameObject_s *)other);
                        }
                        object->move_target = NULL;
                        OBJ_U16(object->pad, 0x5a) &= ~0x10;
                        OBJ_U32(object, 0x17b8) = 0;
                    }
                    object->lock_timer = 0.0f;
                    if (object->flags4c & 0x100) {
                        FUN_007f5260(*(void **)((u8 *)object + 0x1cac));
                    }
                }
            }
        }
        if (object->lock_timer <= 0.20000000298023224 && held_down && object->move_target != NULL) {
            object->lock_timer -= FRAMETIME;
            if (object->lock_timer <= 0.20000000298023224) {
                object->lock_timer = 0.2f;
            }
            return;
        }
        if (object->flags48 & 0x40000) {
            return;
        }
        object->lock_timer -= FRAMETIME;
        if (object->lock_timer > 0.0f || (object->flags1a3c & 0x400) != 0) {
            return;
        }
        held = object->move_target;
        if (object->timer >= 0.4000000059604645 && held != NULL && (held->flags4c & 1) != 0 && held->dead == 0 &&
            ((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 0x10) != 0) {
            FUN_0048d620((GameObject_s *)held, g_unk00ecac38 * 0.5, 0);
            NewRumble(PAD(object), 0.5f, 0);
        }
        FUN_004c6fa0(object_, 0);
        if ((object->flags1a3c & 0x80) != 0 && held != NULL) {
            OBJ_F32(held, 0x1880) = 0.2f;
        }
        return;
    }
    if (g_unk01059bc0 == 1 || g_unk0106017c == NULL || g_unk0106017c(object_, g_unk00ec7a14) == 0) {
        return;
    }
    if (((*(u8 **)((u8 *)object + 0x1fd0))[0x10] & 8) == 0 || (*(u32 *)(CONFIG(object) + 0x210) & 0x8000000) != 0) {
        return;
    }
    if ((object->flags4c & 0x100) == 0 && (((u8 *)object->pad)[0x5a] & 0x10) == 0) {
        return;
    }
    if (object->on_ground == 0) {
        return;
    }
    if (object->context != -1 && (CONTEXT_FLAGS(object->context) & 4) == 0 && object->context != g_unk00ec6e70 &&
        object->context != g_unk00ec6e74) {
        return;
    }
    u32 kinds = *(u32 *)(CONFIG(object) + 0x21c);
    i32 crushes = (kinds >> 27) & 1;
    i32 lightning = (kinds >> 28) & 1;
    i32 swings = (kinds >> 29) & 1;
    i32 how = 0;
    ItemObjIndy *target = NULL;
    if (FUN_008b0470(object_, 5)) {
        GameObject_s *found = FUN_007c8970(object_, 1, &how);
        if (found != NULL) {
            FUN_008b1680((char *)object_, (i32)found, 5);
        }
    }
    if (object->target != NULL && object->target_kind == 5) {
        target = LOOKED_AT(object_);
    }
    if (target == NULL || !start) {
        return;
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f90);
    object->timer = 0.0f;
    object->lock_timer = 0.3f;
    object->move_target = target;
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    if (how) {
        object->flags1a3c = (object->flags1a3c & 0xfffffa7f) | 0x200;
        GameAudio_PlaySfx(0xe6, &object->centre, 0, 0);
        return;
    }
    if (swings) {
        object->flags1a3c = (object->flags1a3c & 0xfffffc7f) | 0x400;
        FUN_007afbd0(&target->cursor, g_unk00ec6f94);
        target->animation = g_unk00ec7f6c;
        target->unk0858 = 5;
        return;
    }
    FUN_007afbd0(&target->cursor, g_unk00ec6f94);
    object->flags1a3c &= 0xfffff8ff;
    if (!crushes && !lightning) {
        object->flags1a3c &= ~0x80;
        if (((*(u8 **)((u8 *)target + 0x1fd0))[0x10] & 0x10) != 0 && !FUN_007ad700(target->model, g_unk00ec7e14) &&
            FUN_007ad700(target->model, g_unk00ec7b0c)) {
            target->animation = g_unk00ec7b0c;
        } else {
            target->animation = g_unk00ec7e14;
        }
    } else {
        object->flags1a3c |= 0x80;
        if (lightning) {
            object->flags1a3c |= 0x100;
            target->animation = g_unk00ec7e1c;
        } else {
            object->flags1a3c &= ~0x100;
            if (FUN_007ad700(target->model, g_unk00ec7e18)) {
                target->animation = g_unk00ec7e18;
            } else {
                target->animation = g_unk00ec7b1c;
            }
        }
    }
    if (target->animation == -1 || !FUN_007ad700(target->model, target->animation)) {
        target->animation = g_unk00ec7b0c;
    }
    target->move_target = object;
    FUN_008c9910((GameObject_s *)target, 1);
    GameAudio_PlaySfx(0xe4, &object->centre, 0, 0);
}

// Everything of a GizmoMagic but its name and place, for copying.
struct MagicCopyIndy {
    u8 pad00[0x88];
    i32 unk88;
    i32 unk8c;
    i32 unk90;
    i32 unk94;
    i32 unk98;
    i32 unk9c;
    i32 unka0;
    i32 unka4;
    i32 unka8;
    i32 unkac;
    f32 unkb0;
    f32 unkb4;
    f32 unkb8;
    f32 unkbc;
    f32 unkc0;
    f32 unkc4;
    f32 unkc8;
    f32 unkcc;
    f32 unkd0;
    f32 unkd4;
    f32 unkd8;
    f32 unkdc;
    i32 unke0;
    i32 unke4;
    u8 unke8;
    u8 unke9;
    u8 padea[2];
    i32 unkec;
    u8 unkf0;
    u8 unkf1;
    u16 unkf2;
    u16 unkf4;
    u16 unkf6;
    u16 unkf8;
    u16 unkfa;
    u16 unkfc;
    u16 unkfe;
    u16 unk100;
    u8 pad102[2];
    nuvec_s unk104;
    f32 unk110;
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 bit3 : 1;
    u32 bit4 : 1;
    u32 bit5 : 1;
    u32 bit6 : 1;
    u32 bit7 : 1;
    u32 bit8 : 1;
    u32 bit9 : 1;
    u32 bit10 : 1;
    u32 bit11 : 1;
    u32 bit12 : 1;
    u32 bit13 : 1;
    u32 bit14 : 1;
    u32 bit15 : 1;
    u32 bit16 : 1;
    u32 bit17 : 1;
    u32 bit18 : 1;
    u32 bit19 : 1;
    u32 bit20 : 1;

    f32 unk118;

    void FUN_007b8cc0(MagicCopyIndy *other); // the name and place
    MagicCopyIndy *FUN_007d32b0(MagicCopyIndy *other);
};

MagicCopyIndy *MagicCopyIndy::FUN_007d32b0(MagicCopyIndy *other) {
    FUN_007b8cc0(other);
    unk88 = other->unk88;
    unk8c = other->unk8c;
    unk90 = other->unk90;
    unk94 = other->unk94;
    unk98 = other->unk98;
    unk9c = other->unk9c;
    unka0 = other->unka0;
    unka4 = other->unka4;
    unka8 = other->unka8;
    unkac = other->unkac;
    unkb0 = other->unkb0;
    unkb4 = other->unkb4;
    unkb8 = other->unkb8;
    unkbc = other->unkbc;
    unkc0 = other->unkc0;
    unkc4 = other->unkc4;
    unkc8 = other->unkc8;
    unkcc = other->unkcc;
    unkd0 = other->unkd0;
    unkd4 = other->unkd4;
    unkd8 = other->unkd8;
    unkdc = other->unkdc;
    unke0 = other->unke0;
    unke4 = other->unke4;
    unke8 = other->unke8;
    unke9 = other->unke9;
    unkec = other->unkec;
    unkf0 = other->unkf0;
    unkf1 = other->unkf1;
    unkf2 = other->unkf2;
    unkf4 = other->unkf4;
    unkf6 = other->unkf6;
    unkf8 = other->unkf8;
    unkfa = other->unkfa;
    unkfc = other->unkfc;
    unkfe = other->unkfe;
    unk100 = other->unk100;
    unk104 = other->unk104;
    unk110 = other->unk110;
    bit0 = other->bit0;
    bit1 = other->bit1;
    bit2 = other->bit2;
    bit3 = other->bit3;
    bit4 = other->bit4;
    bit5 = other->bit5;
    bit6 = other->bit6;
    bit7 = other->bit7;
    bit8 = other->bit8;
    bit9 = other->bit9;
    bit10 = other->bit10;
    bit11 = other->bit11;
    bit12 = other->bit12;
    bit13 = other->bit13;
    bit14 = other->bit14;
    bit15 = other->bit15;
    bit16 = other->bit16;
    bit17 = other->bit17;
    bit18 = other->bit18;
    bit19 = other->bit19;
    bit20 = other->bit20;
    unk118 = other->unk118;
    return this;
}

struct GizmoLightBeam;

struct LightAdderIndy {
    GizmoLightBeam *FUN_007dfff0(WORLDINFO_s *world, char *name, i32 index, i32 unk);
};

// The name and place of a thing, kept while the rest is copied over it.
struct MagicKeptIndy {
    u8 pad_pad00[0x4];
    u8 pad00[0x88];

    MagicKeptIndy(MagicCopyIndy *gizmo) {
        FUN_007b8af0(gizmo);
    }

    ~MagicKeptIndy() {
        FUN_007a10b0();
    }

    void FUN_007b8af0(MagicCopyIndy *gizmo);
    void FUN_007a10b0();
};

void FUN_007df280(MagicBlowupIndy *to, MagicBlowupIndy *from);
void FUN_009148a0(GameAnimSetIndy *from, GameAnimSetIndy *to, i32 a, i32 b, i32 c, i32 unk);

// Makes another one just like it somewhere else.
GizmoMagic *GizmoMagicManager::FUN_007d36f0(WORLDINFO_s *world, GizmoMagic *from, char *name, i32 a, i32 index, i32 b, i32 unk) {
    if (world == NULL || from == NULL) {
        return NULL;
    }
    GizmoMagic *gizmo = (GizmoMagic *)((LightAdderIndy *)this)->FUN_007dfff0(world, name, index, 0);
    if (gizmo == NULL) {
        return NULL;
    }
    GameAnimSetIndy *set = gizmo->anim_set;
    MagicKeptIndy kept((MagicCopyIndy *)gizmo);
    if (from->blowup != NULL) {
        MagicBlowupIndy *blowup = (MagicBlowupIndy *)g_unk00f125e4->FUN_00a32530(0x24, 4, 0);
        gizmo->blowup = blowup != NULL ? blowup->FUN_007e1f90(NULL, NULL) : NULL;
        FUN_007df280(gizmo->blowup, from->blowup);
    }
    ((MagicCopyIndy *)gizmo)->FUN_007d32b0((MagicCopyIndy *)from);
    ((MagicCopyIndy *)gizmo)->FUN_007b8cc0((MagicCopyIndy *)&kept);
    gizmo->anim_set = set;
    FUN_009148a0(from->anim_set, set, 0, 0, 0, unk);
    return gizmo;
}

f32 FUN_007c9900(f32 value, f32 positive, f32 other) {
    return value >= 0.0f ? positive : other;
}
