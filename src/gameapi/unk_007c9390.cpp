// gameapi/, file unknown: objects moved by magic (GizmoMagic), left over from
// Harry Potter. It is the Force of LEGO Star Wars: the functions with known
// names are still called GizForce.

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
};

struct GizmoFinderIndy {
    void *FUN_007dff30(char *name);
};

struct GizmoMagic;

// Things stacked on each other.
struct MagicStackIndy {
    GizmoMagic *things[8];
    f32 height; // 0x20
    u8 pad24[2];
    u8 count; // 0x26
};

struct GizmoMagic : GizmoIndy { // size 0x11c
    u8 pad70[0x88 - 0x70];
    nuvec_s place;             // 0x88
    GameAnimSetIndy *anim_set; // 0x94
    u8 pad98[0xac - 0x98];
    MagicStackIndy *stack; // 0xac
    u8 padb0[0xb8 - 0xb0];
    f32 unkb8; // 0xb8
    u8 padbc[0xc0 - 0xbc];
    f32 unkc0;         // 0xc0
    f32 speed;         // 0xc4
    f32 forward_speed; // 0xc8
    f32 back_speed;    // 0xcc
    u8 padd0[0xd4 - 0xd0];
    nuvec_s delta; // 0xd4, its middle also is a size
    u32 flagse0;   // 0xe0
    u8 pade4[0xe8 - 0xe4];
    u8 unke8; // 0xe8
    u8 pade9[0xec - 0xe9];
    MagicBlowupIndy *blowup; // 0xec
    i32 unkf0;               // 0xf0
    i16 sfx[3];              // 0xf4
    i16 unkfa;               // 0xfa
    u16 studs;               // 0xfc
    u16 unkfe;               // 0xfe
    i32 unk100[4];           // 0x100
    f32 reach;               // 0x110

    union {
        u32 flags; // 0x114

        struct {
            u32 flags_low : 2;
            u32 moved : 1;    // 0x114:2
            u32 stacked : 1;  // 0x114:3
            u32 reversed : 1; // 0x114:4
            u32 flags_high : 27;
        };
    };

    f32 unk118; // 0x118

    void FUN_007c9220(WORLDINFO_s *world);
    i32 FUN_007c9390(i32 a, i32 b, i32 c, f32 d, f32 e, i32 f, i32 g, i32 h, u32 colour);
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

struct MagicListIndy {
    void FUN_007d3690(GizmoMagic **gizmo);
};

struct GizmoMagicManager : GizmoManagerIndy {
    MagicListIndy unk40; // 0x40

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
    u16 GetSfxId(char *name);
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

void FUN_007c95f0(variptr_u *buffer, variptr_u *end) {
    g_unk010599c4 = GameBufferAlloc(buffer, end, 0xc60);
}

struct MagicSpecialKindIndy {
    virtual void v0();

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
    u8 pad0c[0x18 - 0xc];
    MagicSpecialKindIndy *kind; // 0x18
};

struct MagicSetIndy {
    u8 pad00[0x14];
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
                if (piece->kind->id == id) {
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

void NuStrNCpy(char *out, const char *in, i32 size);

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
    gizmo->delta.x = 1.0f;
    gizmo->place = gizmo->position;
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
        if (low > from.y) {
            low = from.y;
        }
        if (high < to.y) {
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

f32 FUN_007c9c70(f32 x, f32 z);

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
