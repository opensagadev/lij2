// gameapi/, file unknown: mixing potions in a cauldron (GizmoMixer), left over
// from Harry Potter.

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmobase_unk.h"
#include "itemobj_unk.h"
#include <string.h>

#define OBJ(o) ((ItemObjIndy *)(o))

struct GAMECAMERA_s;
struct nuhspecial_s;
struct vufnt_s;
union variptr_u;

extern WORLDINFO_s *WORLD;
extern GameObject_s *Player[32];
extern GameObject_s *player;
extern GameObject_s *player2;
extern i32 g_unk00962144;
extern f32 FRAMETIME;
extern nuvec_s v000;
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrCmp(const char *a, const char *b);
i32 NuStrCpy(char *out, const char *in);
i32 NuStrLen(const char *text);
char *NuStrIStr(char *text, char *part);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
char *FUN_0079d900(WORLDINFO_s *world, i32 item); // the name of an item type
i32 FUN_0079d830(WORLDINFO_s *world, char *name); // the number of an item type
void *FUN_0079d6d0(WORLDINFO_s *world, char *name);
void FUN_008eb690(i32 effect, nuvec_s *position, i32 count);
void Hint_SetComplete(i32 hint);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 unk, i16 unk2, numtx_s *matrix);

struct MixerSpecialKindIndy {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual i32 GetVisible();        // 0x18
    virtual void SetVisible(i32 on); // 0x1c
};

struct SpecialIndy {
    void FUN_00807b70(void *matrix);
};

struct MixerSpecialIndy {
    u8 pad00[0x18];
    MixerSpecialKindIndy *kind; // 0x18

    void Place(numtx_s *matrix) {
        ((SpecialIndy *)this)->FUN_00807b70(matrix);
    }
};

static __declspec(noinline) f32 FUN_008dff20(f32 a, f32 b) {
    const f32 zero = 0.0f;
    f32 product = a * b;
    return (f32)(product == zero ? zero : a / b);
}

// The arc tangent.
static __declspec(noinline) f32 FUN_008dff60(f32 x) {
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
static __declspec(noinline) f32 FUN_008e01f0(f32 x, f32 z) {
    if (x == 0.0f) {
        return z >= 0.0f ? 0.0f : 3.1415927f;
    }
    f32 size = z >= 0.0f ? z : -z;
    f32 least = size - 1.1754943508222875e-38;
    f32 side = x >= 0.0f ? 1.5707964f : -1.5707964f;
    f32 ratio = x * z == 0.0f ? 0.0f : x / z;
    f32 angle = least >= 0.0f ? FUN_008dff60(ratio) : side;
    f32 other = x >= 0.0f ? angle + 3.1415927410125732 : angle - 3.1415927410125732;
    f32 result = z < 0.0f ? other : angle;
    return least >= 0.0f ? result : side;
}

struct IngredientIndy { // size 0x24
    char name[0x20];
    u8 count; // 0x20
    u8 pad21[3];
};

// What goes into a potion and what comes out.
struct PotionIndy { // size 0xc8
    IngredientIndy ingredients[4];
    char name[0x24]; // 0x90
    i32 count;       // 0xb4
    f32 unkb8;       // 0xb8
    u8 padbc[0xc8 - 0xbc];

    void FUN_008dfdf0(char *name, u8 count);
    void FUN_008dfe30(char *name);
    void FUN_008e0440(char *name);
    IngredientIndy *FUN_008e0460(i32 index);
    i32 FUN_008e0470();
    void FUN_008e0480(f32 value);
    i32 FUN_008e2ea0(i32 index);
};

struct MixedIndy { // size 4
    u16 item;
    u8 count; // 0x02
    u8 unk3;
};

struct GizmoMixer : GizmoIndy { // size 0x138
    u8 pad70[0x88 - 0x70];
    numtx_s matrix;             // 0x88
    nuvec_s front;              // 0xc8, where to stand
    u16 angle_z;                // 0xd4
    u16 angle_x;                // 0xd6
    MixedIndy mixed[4];         // 0xd8
    MixerSpecialIndy *cauldron; // 0xe8
    MixerSpecialIndy *boiling;  // 0xec
    f32 unkf0;                  // 0xf0
    f32 unkf4;                  // 0xf4
    f32 unkf8;                  // 0xf8
    f32 unkfc;                  // 0xfc
    f32 unk100;                 // 0x100
    f32 unk104;                 // 0x104
    f32 flash;                  // 0x108
    f32 unk10c;                 // 0x10c
    u16 last_item;              // 0x110
    u8 pad112[2];
    i32 effect;         // 0x114
    i32 mode;           // 0x118
    PotionIndy *potion; // 0x11c
    u8 unk120;          // 0x120
    u8 ingredients;     // 0x121
    u8 pad122[2];
    i32 state;     // 0x124: 1 filled, 3 mixed
    u8 full : 1;   // 0x128:0
    u8 unk128 : 1; // 0x128:1
    u8 unk1282 : 1;
    u8 unk1283 : 1;
    u8 unk1284 : 1;
    u8 unk1285 : 1;
    u8 near_player : 1; // 0x128:6
    u8 unk1287 : 1;
    u8 pad129[3];
    f32 wobble_x;   // 0x12c, both go round between 0 and 1
    f32 wobble_z;   // 0x130
    f32 state_time; // 0x134

    void FUN_008dfaf0(nuvec_s *out);
    char *FUN_008dfb20(i32 output);
    void FUN_008dfb60(i32 state);
    void FUN_008dfb80(i32 on);
    static void *FUN_008e0490();
    numtx_s *FUN_008e04d0();
    u8 FUN_008e04e0();
    void FUN_008e04f0(u8 value);
    u8 FUN_008e0500();
    void FUN_008e0510(i32 value);
    void FUN_008e0520(nuvec_s *out);
    u16 FUN_008e0550();
    u16 FUN_008e0560();
    void FUN_008e0570(i32 value);
    f32 FUN_008e0580();
    void FUN_008e0590(f32 value);
    f32 FUN_008e05a0();
    void FUN_008e05b0(f32 value);
    f32 FUN_008e05c0();
    void FUN_008e05d0(f32 value);
    f32 FUN_008e05e0();
    i32 FUN_008e05f0();
    void FUN_008e0610(i32 value);
    i32 FUN_008e0620();
    i32 FUN_008e0630();
    i32 FUN_008e0640();
    i32 FUN_008e0650();
    void FUN_008e0660(i32 on);
    void FUN_008e0680(i32 on);
    void FUN_008e06a0(i32 on);
    void FUN_008e0800(i32 unk);
    i32 FUN_008e08c0(char *name);
    i32 FUN_008e0950(ItemLinkIndy *link);
    void FUN_008e09e0(ItemLinkIndy *link);
    void FUN_008e0a60(ItemLinkIndy *link);
    i32 FUN_008e0bc0(i32 output, i32 always);
    void FUN_008e0c00(WORLDINFO_s *world);
    i32 FUN_008e3150();
    i32 FUN_008e0d50();
    i32 FUN_008e3220(i32 unk);
    i32 FUN_008e32f0(i32 version);
    i32 FUN_008e4660(i32 version, i32 unk);
};

struct FinderIndy {
    nuhspecial_s *FUN_00910ed0(WORLDINFO_s *world, char *name);
};

struct ScenesIndy {
    MixerSpecialIndy *FUN_00857190(nuhspecial_s *special, numtx_s *matrix, i32 unk, i32 unk2);
};

struct HintIndy {
    u8 pad00[0xc];
    i16 id; // 0x0c
};

struct GizmoMixerManager : GizmoManagerIndy {
    nuhspecial_s *specials[5]; // 0x40
    void *spoon;               // 0x54
    i32 unk58;                 // 0x58
    i32 unk5c;                 // 0x5c
    i32 unk60;                 // 0x60
    i32 unk64;                 // 0x64
    i32 walk_up;               // 0x68

    static void *FUN_008e06c0();
    nuhspecial_s *FUN_008e0740(i32 which);
    void *FUN_008e0750();
    void FUN_008dfba0(WORLDINFO_s *world);
    i32 FUN_008e0730();
    PotionIndy *FUN_008e0e70(char *name);
    void FUN_008e0ee0();
    void FUN_008e0f30(WORLDINFO_s *world);
    GizmoMixer *FUN_008e1050(nuvec_s *position, i32 usable, f32 *distance);
    void FUN_008e1500(i32 unk, i32 unk2);
    i32 FUN_008e2240(HintIndy *hint);
    GizmoSaveIndy *FUN_008e2b80(i32 unk);
    void FUN_008e2c50(i32 unk, GizmoSaveIndy *save);
    void FUN_008e2d20(WORLDINFO_s *world, GizmoSaveIndy *save);
    void FUN_008e2330(struct CarriedIndy *carried, i32 unk);
    void FUN_008e25c0(WORLDINFO_s *world, i32 unk);
    void FUN_008e44a0(i32 draw, i32 unk);
    void FUN_008e1600(WORLDINFO_s *world, f32 time);
    void FUN_008dfc50(GameObject_s *object, nuvec_s *out);
    void FUN_008e3470(GameObject_s *object);
    struct CupTargetIndy *FUN_008e12c0(WORLDINFO_s *world, GameObject_s *object);
    void FUN_008e1260(GameObject_s *object);
    void FUN_008e33f0(GameObject_s *object);

    // Turns the character to the cauldron.
    void Face(ItemObjIndy *object, GizmoMixer *gizmo, nuvec_s *from) {
        if (walk_up) {
            nuvec_s delta;
            NuVecDistSqr(&gizmo->position, from, &delta);
            if ((object->flags48 & 0x40000) == 0) {
                object->angle = (u16)(FUN_008e01f0(delta.x, delta.z) * 10430.3779296875);
            }
        } else if ((object->flags48 & 0x40000) == 0) {
            object->angle = gizmo->yaw + 0x8000;
        }
    }
};

extern i32 g_unk00ecfa18; // the gizmo type
extern i32 g_unk00ec6f18; // a context
extern i32 g_unk00ec67d4; // hints
extern i32 g_unk00ec67e0;
extern i32 g_unk0106050c;
extern i32 g_unk01060508;
struct List008df230;
struct Src008df230;
i32 List00430f60Add(List008df230 *list, Src008df230 *source);

// A potion wears off, sooner while the player shakes the stick.
void FUN_008df520(GameObject_s *object_, f32 time) {
    if (g_unk00ec6f18 == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
    if (object == NULL) {
        return;
    }
    if (object->context != g_unk00ec6f18 && (((u8 *)object)[0x1d02] & 1) == 0) {
        return;
    }
    if (((u8 *)object->pad)[0x5a] & 8) {
        *(f32 *)((u8 *)object + 0x800) -= time * 20.0;
        Hint_SetComplete(g_unk00ec67d4);
    } else {
        *(f32 *)((u8 *)object + 0x800) -= time;
    }
    AddVariableShotDebrisEffectTimed1(g_unk0106050c, &object->centre, 0x39, FRAMETIME, 0, 0, NULL);
    if (*(f32 *)((u8 *)object + 0x800) < 0.0f) {
        if (object->context == g_unk00ec6f18) {
            FUN_007afbd0(&object->cursor, -1);
        }
        *(u32 *)((u8 *)object + 0x1d00) &= ~0x10000;
        List00430f60Add(*(List008df230 **)((u8 *)WORLD + 0x3dfc), (Src008df230 *)&object->item_matrix);
        if (g_unk01060508 != -1) {
            AddVariableShotDebrisEffectTimed1(g_unk01060508, &object->centre, 0x43, FRAMETIME, 0, 0, NULL);
        }
    }
}

i32 FUN_008dfa90(void) {
    if (g_unk00ec6f18 != -1) {
        if (player != NULL && (OBJ(player)->context == g_unk00ec6f18 || (((u8 *)player)[0x1d02] & 1) != 0)) {
            return 1;
        }
        if (player2 != NULL && (OBJ(player2)->context == g_unk00ec6f18 || (((u8 *)player2)[0x1d02] & 1) != 0)) {
            return 1;
        }
    }
    return 0;
}

// Just above the cauldron.
void GizmoMixer::FUN_008dfaf0(nuvec_s *out) {
    if (out != NULL) {
        *out = position;
        out->y += 1.0;
    }
}

char *GizmoMixer::FUN_008dfb20(i32 output) {
    switch (output) {
        case 0:
            return "Filled";
        case 1:
            return "Mixed";
        case 2:
            return "Active";
        default:
            return "DEFAULT";
    }
}

extern f32 g_unk00cfe864; // 0.12

void GizmoMixer::FUN_008dfb60(i32 value) {
    state = value;
    if (value == 2) {
        state_time = g_unk00cfe864;
    }
}

void GizmoMixer::FUN_008dfb80(i32 on) {
    active = on != 0;
}

extern FinderIndy *g_unk01061774;

void GizmoMixerManager::FUN_008dfba0(WORLDINFO_s *world) {
    specials[0] = g_unk01061774->FUN_00910ed0(world, "Cauldron");
    specials[1] = g_unk01061774->FUN_00910ed0(world, "CauldronBoil");
    specials[2] = g_unk01061774->FUN_00910ed0(world, "PotionCup");
    specials[3] = g_unk01061774->FUN_00910ed0(world, "Cauldron_PJ");
    specials[4] = g_unk01061774->FUN_00910ed0(world, "CauldronBoil_PJ");
    for (i32 i = 0; i < 5; i++) {
        if (specials[i] == NULL) {
            switch (i) { // warnings once
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    break;
            }
        }
    }
}

// Where the hand is that stirs.
void GizmoMixerManager::FUN_008dfc50(GameObject_s *object_, nuvec_s *out) {
    ItemObjIndy *object = OBJ(object_);
    *out = object->centre;
    if (((u8 *)object)[0x1a40] & 0x80) {
        i32 joint = ((i8 *)object->character_data->config)[0x32a];
        if ((u8)FUN_007adb60(object->model, joint)) {
            *out = *(nuvec_s *)&object->joints[joint].m30;
        }
    }
}

void FUN_008dfdb0(i32 unk, GizmoSaveIndy *save) {
    if (save != NULL) {
        save->lists[0]->FUN_007de0f0(1);
        save->lists[1]->FUN_007de0f0(1);
        save->lists[2]->FUN_007de0f0(0);
        save->lists[3]->FUN_007de1f0(0);
    }
}

void PotionIndy::FUN_008dfdf0(char *item, u8 amount) {
    NuStrCpy(ingredients[count].name, item);
    ingredients[count].count = amount;
    count++;
}

// Takes an ingredient out.
void PotionIndy::FUN_008dfe30(char *item) {
    i32 i = 0;
    while (NuStrICmp(item, ingredients[i].name) == 1) {
        i++;
    }
    for (; i < 3; i++) {
        ingredients[i] = ingredients[i + 1];
    }
    count--;
}

extern vufnt_s *QFont2D;
extern vufnt_s *g_unk0106019c;
extern i32 g_unk00ecfa1c;
vufnt_s *NuQFntDuplicate(vufnt_s *font, i32 unk, i32 unk2, variptr_u *buffer, variptr_u *end);

void FUN_008dfea0(variptr_u *buffer, variptr_u *end) {
    if (QFont2D != NULL) {
        g_unk0106019c = NuQFntDuplicate(QFont2D, 0x4c, g_unk00ecfa1c, buffer, end);
    }
}

void PotionIndy::FUN_008e0440(char *text) {
    NuStrCpy(name, text);
}

IngredientIndy *PotionIndy::FUN_008e0460(i32 index) {
    return &ingredients[index];
}

i32 PotionIndy::FUN_008e0470() {
    return count;
}

void PotionIndy::FUN_008e0480(f32 value) {
    unkb8 = value;
}

void *GizmoMixer::FUN_008e0490() {
    return g_unk00f125e4->FUN_00a32530(0x138, 4, 0);
}

void FUN_008e04b0(void *memory) {
    g_unk00f125e4->Free(memory, 0x138, 0);
}

numtx_s *GizmoMixer::FUN_008e04d0() {
    return &matrix;
}

u8 GizmoMixer::FUN_008e04e0() {
    return unk120;
}

void GizmoMixer::FUN_008e04f0(u8 value) {
    ingredients = value;
}

u8 GizmoMixer::FUN_008e0500() {
    return ingredients;
}

void GizmoMixer::FUN_008e0510(i32 value) {
    effect = value;
}

void GizmoMixer::FUN_008e0520(nuvec_s *out) {
    *out = front;
}

u16 GizmoMixer::FUN_008e0550() {
    return angle_z;
}

u16 GizmoMixer::FUN_008e0560() {
    return angle_x;
}

void GizmoMixer::FUN_008e0570(i32 value) {
}

f32 GizmoMixer::FUN_008e0580() {
    return unkf0;
}

void GizmoMixer::FUN_008e0590(f32 value) {
    unkf4 = value;
}

f32 GizmoMixer::FUN_008e05a0() {
    return unkf4;
}

void GizmoMixer::FUN_008e05b0(f32 value) {
    unkf8 = value;
}

f32 GizmoMixer::FUN_008e05c0() {
    return unkf8;
}

void GizmoMixer::FUN_008e05d0(f32 value) {
    unkfc = value;
}

f32 GizmoMixer::FUN_008e05e0() {
    return unkfc;
}

// How many ingredients the potion needs.
i32 GizmoMixer::FUN_008e05f0() {
    if (potion != NULL) {
        return potion->count;
    }
    return 0;
}

void GizmoMixer::FUN_008e0610(i32 value) {
    mode = value;
}

i32 GizmoMixer::FUN_008e0620() {
    return state;
}

i32 GizmoMixer::FUN_008e0630() {
    return full;
}

i32 GizmoMixer::FUN_008e0640() {
    return unk1282;
}

i32 GizmoMixer::FUN_008e0650() {
    return near_player;
}

void GizmoMixer::FUN_008e0660(i32 on) {
    full = on != 0;
}

void GizmoMixer::FUN_008e0680(i32 on) {
    unk128 = on != 0;
}

void GizmoMixer::FUN_008e06a0(i32 on) {
    near_player = on != 0;
}

void *GizmoMixerManager::FUN_008e06c0() {
    return g_unk00f125e4->FUN_00a32530(0x6c, 4, 0);
}

void FUN_008e06e0(void *memory) {
    g_unk00f125e4->Free(memory, 0x6c, 0);
}

i32 GizmoMixerManager::FUN_008e0730() {
    return 6;
}

nuhspecial_s *GizmoMixerManager::FUN_008e0740(i32 which) {
    return specials[which];
}

void *GizmoMixerManager::FUN_008e0750() {
    return spoon;
}

void GizmoMixer::FUN_008e0800(i32 unk) {
    potion = NULL;
    memset(mixed, 0, sizeof(mixed));
    NuMtxSetIdentity(&matrix);
    unk120 = 0;
    ingredients = 0;
    effect = 0;
    front = v000;
    full = 0;
    unk128 = 0;
    unk1282 = 0;
    unk1283 = 0;
    unk1285 = 0;
    unk1287 = 0;
    unkf0 = 0.0f;
    unkf4 = 0.0f;
    unkf8 = 0.0f;
    unkfc = 0.0f;
    angle_z = 0;
    angle_x = 0;
    unk100 = 0.0f;
    unk104 = 0.0f;
    state = 0;
    mode = 0;
    unk10c = 0.0f;
}

// How much of an ingredient the potion needs.
i32 GizmoMixer::FUN_008e08c0(char *name) {
    if (name == NULL || *name == 0) {
        return 0;
    }
    {
        if (g_unk00962144 != 0) {
            for (i32 i = 0; i < FUN_008e05f0(); i++) {
                char *item = FUN_0079d900(WORLD, mixed[i].item);
                if (item != NULL && NuStrICmp(item, name) == 0) {
                    return potion->ingredients[i].count;
                }
            }
        }
    }
    return 0;
}

// Whether it still needs what somebody carries.
i32 GizmoMixer::FUN_008e0950(ItemLinkIndy *link) {
    if (link == NULL) {
        return 0;
    }
    for (i32 i = 0; i < FUN_008e05f0(); i++) {
        char *type = FUN_0079d900(WORLD, mixed[i].item);
        if (type != NULL && type == (char *)link->item->type) {
            return mixed[i].count < potion->ingredients[i].count;
        }
    }
    return 0;
}

extern i32 g_unk01060378; // effects
extern i32 g_unk0106037c;

void GizmoMixer::FUN_008e09e0(ItemLinkIndy *link) {
    if (link != NULL) {
        if (state == 0) {
            state_time = g_unk00cfe864;
            state = 2;
        }
        nuvec_s above = position;
        above.y += 0.25;
        GameAudio_PlaySfx(0xb9, &above, 0, 0);
        FUN_008eb690(g_unk01060378, &above, 1);
    }
}

// Throws an ingredient in.
void GizmoMixer::FUN_008e0a60(ItemLinkIndy *link) {
    i32 done = 1;
    nuvec_s above = position;
    if (link != NULL) {
        above.y += 0.25;
        GameAudio_PlaySfx(0xb9, &above, 0, 0);
        for (i32 i = 0; i < FUN_008e05f0(); i++) {
            char *type = FUN_0079d900(WORLD, mixed[i].item);
            if ((char *)link->item->type == type) {
                if (mixed[i].count < potion->ingredients[i].count) {
                    mixed[i].count++;
                    flash = 0.6f;
                    last_item = mixed[i].item;
                    FUN_008eb690(g_unk01060378, &above, 1);
                    if (mixed[i].count < potion->ingredients[i].count || !done) {
                        return;
                    }
                }
            } else if (mixed[i].count < potion->ingredients[i].count) {
                done = 0;
            }
        }
        if (done) {
            full = 1;
            state = unk1287 ? 1 : 3;
            FUN_008eb690(g_unk0106037c, &position, 1);
        }
    }
}

i32 GizmoMixer::FUN_008e0bc0(i32 output, i32 always) {
    switch (output) {
        case 0:
            if (state == 1) {
                return 1;
            }
            break;
        case 1:
            if (state == 3) {
                return 1;
            }
            break;
        case 2:
            if (visible) {
                return 1;
            }
            break;
    }
    return 0;
}

extern "C" void NuVecRotateY(nuvec_s *out, nuvec_s *in, i32 angle);
extern "C" void NewTerrPlatformsOff(void);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *in, f32 scale);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 height, i32 unk);
void FindAnglesZX(nuvec_s *normal, u16 *z, u16 *x);
extern const f32 g_unk00d13264; // 0.2518, how far from the cauldron to stand
extern f32 g_unk009ca98c;
extern nuvec_s g_unk01084150;

void GizmoMixer::FUN_008e0c00(WORLDINFO_s *world) {
    front = v000;
    front.z = g_unk00d13264;
    NuVecRotateY(&front, &front, yaw);
    NuVecAdd(&front, &front, &position);
    NewTerrPlatformsOff();
    f32 ground = GameShadow(NULL, &front, g_unk009ca98c, -1);
    front.y = ground;
    if (ground != 2000000.0) {
        front.y = ground + 0.005;
        FindAnglesZX(&g_unk01084150, &angle_z, &angle_x);
    }
    unk100 = 0.0f;
    active = 1;
    visible = 1;
    full = 0;
    unk128 = 0;
    near_player = 0;
    flash = 0.0f;
    last_item = 0;
    NuMtxSetRotationY(&matrix, yaw);
    NuMtxTranslate(&matrix, &position);
    if (cauldron != NULL) {
        cauldron->Place(&matrix);
        cauldron->kind->SetVisible(1);
    }
    if (boiling != NULL) {
        boiling->Place(&matrix);
        boiling->kind->SetVisible(0);
    }
}

extern PotionIndy *g_unk01060198; // 12 of them

PotionIndy *GizmoMixerManager::FUN_008e0e70(char *name) {
    for (i32 i = 0; i < 12; i++) {
        if (g_unk01060198[i].name[0] == 0) {
            break;
        }
        if (NuStrCmp(g_unk01060198[i].name, name) == 0) {
            return &g_unk01060198[i];
        }
    }
    return NULL;
}

extern i32 g_unk00ecfa14;
i32 FUN_00a79f90(numtx_s *matrix, i32 effect);

void GizmoMixerManager::FUN_008e0ee0() {
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
        if (g_unk00ecfa14 != -1) {
            gizmo->effect = FUN_00a79f90(&gizmo->matrix, g_unk00ecfa14);
        } else {
            gizmo->effect = -1;
        }
    }
}

void FUN_007ddc50(numtx_s *matrix, i32 x, i32 y, i32 z);

void GizmoMixerManager::FUN_008e0f30(WORLDINFO_s *world) {
    spoon = FUN_0079d6d0(world, "spoon");
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
        nuhspecial_s *boiling;
        numtx_s place;
        NuMtxSetIdentity(&place);
        FUN_007ddc50(&place, 0, 0, 0);
        NuMtxTranslate(&place, &gizmo->position);
#define SCENES (*(ScenesIndy **)((u8 *)world + 0x3dec))
        if (gizmo->potion != NULL && NuStrIStr(gizmo->potion->name, "polyjuice") != NULL) {
            gizmo->cauldron = SCENES->FUN_00857190(specials[0], &place, 0, 0);
            boiling = specials[4];
        } else {
            gizmo->cauldron = SCENES->FUN_00857190(specials[0], &place, 0, 0);
            boiling = specials[1];
        }
        gizmo->boiling = SCENES->FUN_00857190(boiling, &place, 0, 0);
        gizmo->cauldron->kind->SetVisible(1);
        gizmo->boiling->kind->SetVisible(0);
    }
}

static f32 FUN_008dff00(f32 value) {
    return value >= 0.0f ? value : -value;
}

// The nearest cauldron, with `usable` only those in use.
GizmoMixer *GizmoMixerManager::FUN_008e1050(nuvec_s *position, i32 usable, f32 *distance) {
    f32 best = 1000000000.0f;
    GizmoMixer *found = NULL;
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
        f32 current;
        if (usable) {
            if (!gizmo->active || !gizmo->visible) {
                continue;
            }
            if (walk_up) {
                current = NuVecDistSqr(position, &gizmo->position, NULL) - 0.06340324133634567;
                current = FUN_008dff00(current);
            } else {
                current = NuVecDistSqr(position, &gizmo->position, NULL);
            }
        } else {
            current = NuVecDistSqr(position, &gizmo->position, NULL);
        }
        if (current < best) {
            best = current;
            found = gizmo;
        }
    }
    if (distance != NULL) {
        *distance = best;
    }
    return found;
}

void *FUN_007ddc00(void *gizmos, i32 type);
#define GIZMOS(world) (*(void **)((u8 *)(world) + 0x354))

// Walks up to the cauldron.
i32 FUN_008e1140(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (((GizmoMixerManager *)FUN_007ddc00(GIZMOS(WORLD), g_unk00ecfa18))->walk_up) {
        nuvec_s *position = &((GizmoMixer *)object->lock_group)->position;
        nuvec_s target;
        NuVecSub(&target, &object->head, position);
        NuVecNorm(&target, &target);
        NuVecScale(&target, &target, g_unk00d13264);
        NuVecAdd(&target, &target, position);
        *(f32 *)((u8 *)object + 0x1d44) = target.x - object->head.x;
        *(f32 *)((u8 *)object + 0x1d4c) = target.z - object->head.z;
        return 1;
    }
    nuvec_s target = ((GizmoMixer *)object->context_object)->front;
    *(f32 *)((u8 *)object + 0x1d44) = (target.x - object->head.x) * 5.0;
    target = ((GizmoMixer *)object->context_object)->front;
    *(f32 *)((u8 *)object + 0x1d4c) = (target.z - object->head.z) * 5.0;
    return 1;
}

struct CameraIndy {
    void FUN_00671ab0(nuvec_s *screen, nuvec_s *position, i32 unk, i32 unk2);
};

extern "C" CameraIndy global_camera;

// The cursor starts on the hand.
void GizmoMixerManager::FUN_008e1260(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    nuvec_s hand;
    FUN_008dfc50(object_, &hand);
    global_camera.FUN_00671ab0(&object->cursor, &hand, 0, 1);
    object->cursor.z = 1.0f;
    object->cursor_velocity = v000;
}

i32 FUN_00786bb0(GameObject_s *object);

// Runs down the flash and notes where a player is close by.
void GizmoMixerManager::FUN_008e1500(i32 unk, i32 unk2) {
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
        if (!gizmo->visible || !gizmo->active) {
            continue;
        }
        gizmo->near_player = 0;
        gizmo->unk1282 = 0;
        if (gizmo->flash > 0.0f) {
            gizmo->flash -= FRAMETIME;
        } else {
            gizmo->last_item = 0;
            gizmo->flash = 0.0f;
        }
        for (i32 i = 0; i < 32; i++) {
            if (Player[i] != NULL && FUN_00786bb0(Player[i])) {
                f32 reach = *(f32 *)((u8 *)Player[i] + 0x212c) + 0.95;
                f32 distance = NuVecDistSqr(&OBJ(Player[i])->head, &gizmo->position, NULL);
                if (distance < reach * reach && gizmo->state != 3) {
                    gizmo->near_player = 1;
                }
            }
        }
    }
}

// Whether to show the hint about cauldrons.
i32 GizmoMixerManager::FUN_008e2240(HintIndy *hint) {
    if (WORLD == NULL) {
        return 0;
    }
    if (hint->id == g_unk00ec67e0) {
        for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
            if (gizmo->visible && gizmo->active && !gizmo->full) {
                for (i32 i = 0; i < 32; i++) {
                    GameObject_s *object = Player[i];
                    if (object != NULL && (OBJ(object)->flags4c & 0x100) != 0 && *(i16 *)((u8 *)object + 0x1ec4) != 0) {
                        u8 *unk = *(u8 **)((u8 *)object + 0x174c);
                        if (unk != NULL && (unk[0x18] & 0x80) != 0) {
                            nuvec_s place;
                            gizmo->FUN_008e0520(&place);
                            if (NuVecDistSqr(&OBJ(object)->centre, &place, NULL) < 0.16000001f) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

GizmoSaveIndy *GizmoMixerManager::FUN_008e2b80(i32 unk) {
    GizmoSaveIndy *save = NULL;
    if (Links()->FUN_005f07d0()) {
        save = new GizmoSaveIndy(4);
        if (save != NULL) {
            save->lists[0]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[1]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[2]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[3]->FUN_007de0a0(Links()->FUN_005f07d0());
        }
    }
    return save;
}

void GizmoMixerManager::FUN_008e2c50(i32 unk, GizmoSaveIndy *save) {
    if (save == NULL) {
        return;
    }
    save->lists[0]->FUN_007de0f0(1);
    save->lists[1]->FUN_007de0f0(1);
    save->lists[2]->FUN_007de0f0(0);
    save->lists[3]->FUN_007de1f0(0);
    i32 index = 0;
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next(), index++) {
        save->lists[0]->FUN_007de130(index, gizmo->visible);
        save->lists[1]->FUN_007de130(index, gizmo->active);
        save->lists[2]->FUN_007de130(index, gizmo->full);
        save->lists[3]->FUN_007de130(index, gizmo->ingredients);
    }
}

i32 FUN_007ee800(void);

void GizmoMixerManager::FUN_008e2d20(WORLDINFO_s *world, GizmoSaveIndy *save) {
    unk58 = 0;
    unk5c = 0;
    unk60 = 1;
    unk64 = 1;
    walk_up = 1;
    i32 index = 0;
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next(), index++) {
        gizmo->Reset(world);
        if (save != NULL) {
            if (gizmo->mode == 1) {
                gizmo->SetVisible(FUN_007ee800() == 0);
                gizmo->FUN_008e0660(FUN_007ee800() == 0);
                gizmo->SetActive(FUN_007ee800() == 0);
                gizmo->ingredients = FUN_007ee800() == 0;
            } else {
                gizmo->SetVisible(save->lists[0]->FUN_007de170(index));
                gizmo->full = save->lists[2]->FUN_007de170(index) != 0;
                gizmo->SetActive(save->lists[1]->FUN_007de170(index));
                gizmo->ingredients = save->lists[3]->FUN_007de260(index);
            }
        }
    }
}

struct GizmoTypeIndy { // size 0x8c
    char *name;
    char *short_name; // 0x04
    u16 unk08;
    void *add; // 0x0c
    u8 pad10[0x64 - 0x10];
    void *clear_save; // 0x64
    u8 pad68[0x88 - 0x68];
    i32 flags; // 0x88
};

extern GizmoTypeIndy g_unk00ec77f0; // the defaults
void FUN_008e0790(void);

void FUN_008e2e50(i32 type, GizmoTypeIndy *info, i32 unk) {
    *info = g_unk00ec77f0;
    info->name = "Mixer";
    info->short_name = "mxr";
    info->unk08 = 0;
    info->add = (void *)FUN_008e0790;
    info->clear_save = (void *)FUN_008dfdb0;
    info->flags = 0x83;
    g_unk00ecfa18 = type;
}

i32 PotionIndy::FUN_008e2ea0(i32 index) {
    i32 item = 0;
    if (g_unk00962144 != 0) {
        item = (i16)FUN_0079d830(WORLD, ingredients[index].name);
    }
    return item;
}

void FUN_008e2ed0(WORLDINFO_s *world) {
    GizmoMixerManager *manager = (GizmoMixerManager *)FUN_007ddc00(GIZMOS(world), g_unk00ecfa18);
    if (manager != NULL) {
        manager->FUN_008e0ee0();
    }
}

i32 GizmoMixer::FUN_008e3150() {
    return 3;
}

extern i32 g_unk00ec6fb8;
extern i16 g_unk00ec7c1c;
extern const f32 g_unk00d13168; // 0.2

void GizmoMixerManager::FUN_008e33f0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    FUN_007afbd0(&object->cursor, g_unk00ec6fb8);
    object->timer = 0.0f;
    object->aim_flags &= ~0x200;
    object->lock_timer = g_unk00d13168;
    *(f32 *)((u8 *)object + 0x800) = 0.0f;
    object->animation = g_unk00ec7c1c;
    FUN_008e1260(object_);
    GameAudio_PlaySfx(0xb5, &object->centre, 0, 0);
}

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *low, nuvec_s *high);

struct FrameIndy {
    u8 pad00[0x4 - 0x0];
    MixerSpecialIndy *special;
    u8 pad08[0xc - 0x8];
    numtx_s from;
    u8 pad4c[0x58 - 0x4c];
    // 0x0c
    numtx_s to; // 0x4c
};

struct FrameListIndy {
    u8 pad00[4];
    i16 count; // 0x04
    u8 pad06[2];
    FrameIndy **frames; // 0x08
};

// Something in the air.
struct CarriedIndy {
    u8 pad00[0xb0];
    FrameListIndy *list; // 0xb0
    nuvec_s place;       // 0xb4
    u8 padc0[0xd0 - 0xc0];
    f32 time;     // 0xd0
    f32 all_time; // 0xd4
    u8 padd8[0x100 - 0xd8];
    u8 done;  // 0x100
    u8 shown; // 0x101
    u8 frame; // 0x102

    u8 FUN_008cfeb0();
    void FUN_008dfcd0(i32 frame);
};

// How long each step takes: quick in the middle, slow at the ends.
void CarriedIndy::FUN_008dfcd0(i32 unk) {
    i32 step = FUN_008cfeb0();
    time = 0.3f;
    all_time = 0.3f;
    if (list == NULL) {
        return;
    }
    i32 middle = list->count - 10;
    f64 half = (middle > list->count * 0.5) ? list->count * 0.5 : (f64)middle;
    if (step >= (i32)half) {
        step = list->count - step;
    }
    if (step > 10) {
        step = 10;
    } else if (step < 0) {
        step = 0;
    }
    f32 speed = step / 10.0 + 1.0;
    speed = 0.30000001192092896 / speed;
    all_time = speed;
    time = speed;
}

struct nuquat_s {
    u8 pad_x[0x1];
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

void NuMtxToQuat(numtx_s *matrix, nuquat_s *out);
void NuQuatSlerp(nuquat_s *out, nuquat_s *a, nuquat_s *b, f32 part);
void NuQuatToMtx(nuquat_s *in, numtx_s *out);
f32 NuVecDist(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
i32 qrand(void);
void NuLgtLaser(i32 unk, f32 a, f32 b, f32 c, nuvec_s *from, nuvec_s *to, i32 colour, f32 d, f32 e);
i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix, i32 unk);

// Draws an ingredient that flies into the cauldron, with a spark behind it.
void GizmoMixerManager::FUN_008e2330(CarriedIndy *carried, i32 unk) {
    if (carried == NULL || carried->shown == 0 || carried->done != 0 || carried->list == NULL || carried->list->count == 0) {
        return;
    }
    numtx_s matrix;
    NuMtxSetIdentity(&matrix);
    FrameIndy *frame = carried->list->frames[carried->FUN_008cfeb0()];
    f32 part = 1.0f - carried->time / carried->all_time;
    GizmoMixer *gizmo = FUN_008e1050(&carried->place, 0, NULL);
    if (gizmo == NULL) {
        return;
    }
    nuvec_s above;
    gizmo->FUN_008dfaf0(&above);
    nuvec_s from = above;
    if (part > 0.0f) {
        numtx_s first = frame->from;
        first.m30 = 0.0f;
        first.m31 = 0.0f;
        first.m32 = 0.0f;
        numtx_s second = frame->to;
        second.m30 = 0.0f;
        second.m31 = 0.0f;
        second.m32 = 0.0f;
        nuquat_s a;
        nuquat_s b;
        nuquat_s between;
        NuMtxToQuat(&first, &a);
        NuMtxToQuat(&second, &b);
        NuQuatSlerp(&between, &a, &b, part);
        NuQuatToMtx(&between, &matrix);
        nuvec_s to = *(nuvec_s *)&frame->to.m30;
        nuvec_s delta;
        matrix.m30 = (to.x - from.x) * part + from.x;
        matrix.m31 = (to.y - from.y) * part + from.y;
        matrix.m32 = (to.z - from.z) * part + from.z;
        f32 length = NuVecDist((nuvec_s *)&matrix.m30, &from, &delta);
        // The game shifts by 36, which the processor takes as 4; 24 was surely meant.
        i32 shift = 36;
        NuLgtLaser(0, 0.0001f, 0.02f, 0.001f, &from, &delta, ((i32)(qrand() * 0.001953125) << shift) | 0xf0, 0.2f, length);
    }
    NuSpecialDrawAt((nuhspecial_s *)((u8 *)frame->special->kind + 0x24), &matrix, 0);
}

struct TIMER_s {
    f32 time;
};

f32 NuFmod(f32 value, f32 by);
extern TIMER_s GameTimer;
extern f32 g_unk01058598;
extern i32 g_unk00ec8444;
extern u16 g_unk010601a4;
extern f32 g_unk010585d0;
void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                     unsigned char green, unsigned char blue, unsigned int flags, float time);
void FUN_007c7470(WORLDINFO_s *world, nuvec_s *position, u16 z, u16 x, f32 radius, f32 alpha, i32 unk, i32 unk2);
extern "C" i32 NuSPrintf(char *out, const char *format, ...);
extern "C" void MatrixText(vufnt_s *font, char *text, f32 size, f32 x, f32 y, f32 z, f32 w, i32 unk, u32 colour, numtx_s *matrix, i32 unk2);
void NuMtxPreRotateY(numtx_s *m, i32 a);

struct LevelSpecialIndy { // size 0x14
    u8 pad00[0xc];
    u8 loaded; // 0x0c
    u8 pad0d[0x14 - 0xd];
};

// The A that circles over a cauldron, the spot to stand on, and how many
// ingredients are still missing.
void GizmoMixerManager::FUN_008e25c0(WORLDINFO_s *world, i32 unk) {
    if (g_unk00ec8444 == -1 || (*(LevelSpecialIndy **)((u8 *)world + 0x34c))[g_unk00ec8444].loaded == 0) {
        return;
    }
    NuFmod(GameTimer.time, 5.0f);
    NuFmod(g_unk01058598, 0.5f);
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
        nuvec_s place = gizmo->front;
        gizmo->unk128 = 0;
        if (walk_up) {
            if (!gizmo->full) {
                g_unk010601a4 += (u16)FRAMETIME << 15;
                u16 angle = g_unk010601a4;
                nuvec_s around = gizmo->front;
                nuvec_s text;
                text.x = NuCosApprox(angle) * 0.2518 + gizmo->position.x;
                text.y = around.y;
                text.z = NuSinApprox(angle) * 0.2518 + gizmo->position.z;
                AddGameMessage("x", &text, 1.0f, 0, 1.0f, 0xff, 0xff, 0xff, 0x87, 0.0f);
            }
        } else if (!gizmo->full && gizmo->visible && gizmo->unkf0 > 0.0f) {
            FUN_007c7470(world, &place, gizmo->angle_z, gizmo->angle_x, gizmo->unkf0, 1.0f, -1, -1);
        }
        if (gizmo->active && gizmo->visible && !gizmo->full && gizmo->unk120 != 0) {
            char text[0x1c];
            i32 missing = gizmo->unk120 - gizmo->ingredients;
            if (missing >= 10) {
                NuSPrintf(text, "%i", missing);
            } else {
                NuSPrintf(text, "0%i", missing);
            }
            numtx_s matrix = gizmo->matrix;
            NuMtxPreRotateY(&matrix, 0x8000);
            u8 alpha = (g_unk010585d0 * 0.2 + 0.6) * 128.0;
            MatrixText(g_unk0106019c, text, 0.0002f, 0.52f, -0.35f, 0.75f, 0.75f, 0, (alpha << 24) | 0xffffff, &matrix, 0);
        }
    }
}

struct MixerMessageIndy {
    u8 pad000[0x124];
    GizmoMixer *gizmo; // 0x124
};

i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u16 ax, u16 ay, u16 az, nuhspecial_s *special, i32 unk, f32 alpha);

// Draws what the potion still needs, in a balloon over the cauldron.
void FUN_008e28e0(i32 unk, MixerMessageIndy *message, nuvec_s *at, f32 size) {
    f32 full = 1.0f;
    GizmoMixer *gizmo = message->gizmo;
    i32 flashing = 0;
    at->x -= 0.0;
    if (gizmo->flash > 0.0f) {
        flashing = 1;
    }
    if (gizmo->state == 1 && !flashing) {
        f32 alpha = gizmo->unkfc;
        u8 *cup = (u8 *)(*(GizmoMixerManager **)((u8 *)gizmo + 0x14))->spoon + 0x17c;
        DrawPanel3DObject(at->x, at->y, at->z, 0.1f, 0.1f, 0.1f, 0x2000, (i32)(NuFmod(GameTimer.time, 2.5f) / 2.5 * 65536.0), 0,
                          (nuhspecial_s *)cup, 2, alpha);
        return;
    }
    WORLDINFO_s *world = WORLD;
    for (i32 i = 0; i < gizmo->FUN_008e05f0(); i++) {
        i32 missing = gizmo->potion->ingredients[i].count - gizmo->mixed[i].count;
        if (missing != 0 || flashing) {
            u8 *type = (u8 *)FUN_0079d900(world, gizmo->mixed[i].item);
            for (; missing > 0; missing--) {
                nuvec_s low;
                nuvec_s high;
                NuSpecialGetBounds((nuhspecial_s *)(type + 0x17c), &low, &high);
                f32 height = high.y - low.y;
                f32 alpha = gizmo->unkfc * full;
                at->y += height * 0.5;
                DrawPanel3DObject(at->x, at->y, at->z, size, size, size, 0, (i32)(NuFmod(GameTimer.time, 2.5f) / 2.5 * 65536.0), 0,
                                  (nuhspecial_s *)(type + 0x17c), 2, alpha);
                f32 next = at->y + 0.05;
                at->y = next + height * 0.5;
            }
        }
    }
}

struct AimMessageIndy { // size 0x60
    u8 pad00[4];
    nuvec_s *position; // 0x04
    u8 pad08[4];
    f32 unk0c; // 0x0c
    f32 unk10; // 0x10
    u8 pad14[4];
    i32 flags; // 0x18
    u8 pad1c[0x54 - 0x1c];
    void *draw; // 0x54
    u8 pad58[7];
    u8 unk5f; // 0x5f
};

struct AimMessageLiveIndy;
extern AimMessageIndy g_unk00ecf930;
extern f32 g_unk00ecfa74;
AimMessageLiveIndy *FUN_008dd1d0(AimMessageIndy *message);

void GizmoMixerManager::FUN_008e44a0(i32 draw, i32 unk) {
    if (draw == 0) {
        return;
    }
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
        if (!(gizmo->unkfc > 0.0f) || gizmo->mode == 1) {
            continue;
        }
        i32 missing = 0;
        i32 count = gizmo->FUN_008e05f0();
        for (i32 i = 0; i < count; i++) {
            missing += gizmo->potion->ingredients[i].count - gizmo->mixed[i].count;
        }
        if ((missing == 0 && gizmo->state != 3) || (gizmo->state != 3 && !gizmo->near_player)) {
            continue;
        }
        nuvec_s above = gizmo->position;
        AimMessageIndy message = g_unk00ecf930;
        above.y += 0.25;
        message.unk0c = g_unk00ecfa74;
        message.unk10 = g_unk00ecfa74;
        message.position = &above;
        message.flags = 0xd1;
        message.unk5f = 4;
        message.draw = (void *)FUN_008e28e0;
        AimMessageLiveIndy *live = FUN_008dd1d0(&message);
        if (live != NULL) {
            ((MixerMessageIndy *)live)->gizmo = gizmo;
        }
    }
}

struct EditVersionIndy {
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

#define VERSION(gizmo) ((*(EditVersionIndy **)((u8 *)(gizmo) + 0x14))->Version())
#define NAME(gizmo) ((char *)(gizmo) + 0x1c)
void FUN_007dd5c0(void *data, i32 size); // these write to the file of the level editor
void FUN_007dd5e0(f32 value);
void FUN_007dd660(u16 value);
void FUN_007dd680(i8 value);
void FUN_007dd6a0(u8 value);
void FUN_007dd6c0(nuvec_s *value);
void FUN_007dd750(char *text);

i32 GizmoMixer::FUN_008e0d50() {
    if (VERSION(this) < 2) {
        FUN_007dd5c0(NAME(this), 0x10);
    } else {
        FUN_007dd750(NAME(this));
    }
    FUN_007dd6c0(&position);
    FUN_007dd660(yaw);
    FUN_007dd6a0(unk120);
    FUN_007dd6a0(potion != NULL ? potion->count : 0);
    for (i32 i = 0; i < FUN_008e05f0(); i++) {
        if (g_unk00962144 != 0) {
            char *name = FUN_0079d900(WORLD, mixed[i].item);
            if (name != NULL) {
                i32 length = NuStrLen(name);
                FUN_007dd6a0(length);
                FUN_007dd5c0(name, length);
            } else {
                FUN_007dd6a0(0);
            }
        }
        FUN_007dd6a0(potion->ingredients[i].count);
    }
    return 0;
}

i32 GizmoMixer::FUN_008e3220(i32 unk) {
    if (VERSION(this) < 3) {
        FUN_008e0d50();
        return 0;
    }
    FUN_007dd660(yaw);
    if (potion != NULL) {
        FUN_007dd750(potion->name);
    } else {
        FUN_007dd750("noPotion");
    }
    FUN_007dd5e0(unk104);
    FUN_007dd5e0(unk10c);
    FUN_007dd6a0(unk1283 ? 1 : 0);
    FUN_007dd6a0(unk1284 ? 1 : 0);
    FUN_007dd6a0(unk1285 ? 1 : 0);
    FUN_007dd680(mode);
    return 1;
}

extern "C" void EdFileRead(void *buffer, i32 size);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" i16 EdFileReadShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);
i32 FUN_007dd7d0(char *name);

i32 GizmoMixer::FUN_008e32f0(i32 version) {
    if (version < 2) {
        EdFileRead(NAME(this), 0x10);
    } else {
        FUN_007dd7d0(NAME(this));
    }
    EdFileReadNuVec(&position);
    SetYaw(EdFileReadShort());
    EdFileReadUnsignedChar();
    i32 count = EdFileReadUnsignedChar();
    for (i32 i = 0; i < count; i++) {
        i32 length = EdFileReadUnsignedChar();
        if (length != 0) {
            char unused[0x40];
            memset(unused, 0, sizeof(unused));
            EdFileRead(unused, length);
        }
        EdFileReadUnsignedChar();
    }
    potion = &g_unk01060198[0];
    for (i32 i = 0; i < potion->count; i++) {
        mixed[i].item = potion->FUN_008e2ea0(i);
    }
    return 0;
}

struct nufpar_s {
    u8 pad000[0x910];
    char *word; // 0x910
};

void *GameBufferAlloc(variptr_u *buffer, variptr_u *end, i32 size);
nufpar_s *NuFParCreate(char *name);
void NuFParDestroy(nufpar_s *file);
i32 NuFParGetLine(nufpar_s *file);
i32 NuFParGetWord(nufpar_s *file);
i32 NuFParGetInt(nufpar_s *file);
f32 NuFParGetFloat(nufpar_s *file);
extern i32 g_unk00ecfa20; // how many potions there are

// Reads the potions from a text file: a name, its ingredients and a time.
void FUN_008e2f00(char *name, void (*found)(PotionIndy *potion), variptr_u *buffer, variptr_u *end) {
    g_unk01060198 = (PotionIndy *)GameBufferAlloc(buffer, end, 0x960);
    memset(g_unk01060198, 0, 0x960);
    nufpar_s *file = NuFParCreate(name);
    if (file == NULL) {
        g_unk01060198[0].FUN_008e0440("default_potion");
        g_unk01060198[0].FUN_008dfdf0("default_ingredient", 1);
        g_unk01060198[0].unkb8 = 30.0f;
        g_unk00ecfa20 = 0;
        return;
    }
    i32 index = -1;
    while (NuFParGetLine(file)) {
        if (NuFParGetWord(file) == 0) {
            continue;
        }
        if (NuStrICmp(file->word, "name") == 0) {
            index++;
            NuFParGetWord(file);
            g_unk01060198[index].FUN_008e0440(file->word);
            g_unk01060198[index].unkb8 = 30.0f;
            if (found != NULL) {
                found(&g_unk01060198[index]);
            }
        } else if (NuStrICmp(file->word, "ingredient") == 0) {
            char ingredient[0x20];
            NuFParGetWord(file);
            NuStrCpy(ingredient, file->word);
            i32 count = NuFParGetInt(file);
            if (count == 0) {
                count = 1;
            }
            g_unk01060198[index].FUN_008dfdf0(ingredient, count);
        } else if (NuStrICmp(file->word, "time") == 0) {
            f32 time = NuFParGetFloat(file);
            g_unk01060198[index].unkb8 = time;
            if (g_unk01060198[index].unkb8 <= 0.0f) {
                g_unk01060198[index].unkb8 = 30.0f;
            }
        }
    }
    NuFParDestroy(file);
}

// The two halves of a chest that opens, or of whatever flies apart.
struct BurstIndy { // size 0x48
    numtx_s matrix;
    f32 time;      // 0x40
    u8 active : 1; // 0x44:0
    u8 done : 1;   // 0x44:1
    u8 unk44 : 6;
};

struct BurstListIndy {
    i32 count;
    BurstIndy *items; // 0x04
};

extern i32 g_unk00ec843c; // the two objects
extern i32 g_unk00ec8440;
i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix, i32 unk);

struct LevelObjectIndy { // size 0x14
    u8 pad00[0xc];
    u8 exists; // 0x0c
    u8 pad0d[7];
};

#define LEVEL_OBJECT(i) (&(*(LevelObjectIndy **)((u8 *)WORLD + 0x34c))[i])

void FUN_008df640(BurstListIndy *list) {
    if (list == NULL) {
        return;
    }
    BurstIndy *item = list->items;
    for (i32 i = 0; i < list->count; i++, item++) {
        if (!item->active) {
            continue;
        }
        i32 finished = 0;
        i32 sound = 0;
        f32 height;
        i32 angle;
        if (item->time < 0.2f) {
            height = NuSinApprox(0xc000 - (i32)(item->time / 0.20000000298023224 * -16384.0)) + 1.0;
            angle = (i32)(height * 1820.0);
        } else if (item->time < 0.4000000059604645) {
            f32 time = item->time - 0.20000000298023224;
            height = 1.0f - NuSinApprox(0x10000 - (i32)(time / 0.20000000298023224 * -16384.0));
            angle = 0x71c;
        } else if (item->time < 0.54f) {
            f32 time = item->time - 0.4000000059604645;
            height = NuSinApprox((i32)(time / 0.14000000059604645 * 32768.0)) * 0.25;
            angle = 0x71c;
        } else if (item->time < 0.64f) {
            f32 time = item->time - 0.5400000214576721;
            height = NuSinApprox((i32)(time / 0.10000000149011612 * 32768.0)) * 0.10000000149011612;
            angle = 0x71c;
        } else if (item->time < 1.5f) {
            angle = 0x71c;
            height = 0.11f;
        } else if (item->time < 1.7999999523162842) {
            f32 time = item->time - 1.5;
            height = NuSinApprox(0xc000 - (i32)(time / 0.30000001192092896 * -16384.0)) + 1.0;
            angle = (i32)(height * 14563.0 + 1820.0);
        } else {
            if (!item->done) {
                item->done = 1;
                sound = 1;
            }
            height = 1.0f;
            finished = 1;
            angle = 0x4000;
        }
        f32 side;
        if (item->time < 1.5f) {
            side = NuSinApprox(0x10000 - (i32)(item->time / 1.5 * -16384.0)) * 0.5;
        } else {
            side = 0.5f;
        }
        height = NuSinApprox((i32)(height * 16384.0)) * 0.17499999701976776;
        nuvec_s move;
        move.x = -side;
        move.y = height;
        move.z = 0.0f;
        NuVecMtxRotate(&move, &move, &item->matrix);
        numtx_s matrix = item->matrix;
        NuMtxPreRotateZ(&matrix, angle);
        NuMtxTranslate(&matrix, &move);
        if (g_unk00ec843c != -1 && LEVEL_OBJECT(g_unk00ec843c)->exists) {
            NuSpecialDrawAt((nuhspecial_s *)LEVEL_OBJECT(g_unk00ec843c), &matrix, 0);
        }
        if (finished && g_unk01060508 != -1) {
            AddVariableShotDebrisEffectTimed1(g_unk01060508, (nuvec_s *)&matrix.m30, 0x43, FRAMETIME, 0, 0, NULL);
        }
        move.x = side;
        move.y = height;
        move.z = 0.0f;
        NuVecMtxRotate(&move, &move, &item->matrix);
        matrix = item->matrix;
        NuMtxPreRotateZ(&matrix, -angle);
        NuMtxTranslate(&matrix, &move);
        if (g_unk00ec8440 != -1 && LEVEL_OBJECT(g_unk00ec8440)->exists) {
            NuSpecialDrawAt((nuhspecial_s *)LEVEL_OBJECT(g_unk00ec8440), &matrix, 0);
        }
        if (finished && g_unk01060508 != -1) {
            AddVariableShotDebrisEffectTimed1(g_unk01060508, (nuvec_s *)&matrix.m30, 0x43, FRAMETIME, 0, 0, NULL);
        }
        if (sound) {
            GameAudio_PlaySfx(0xc3, (nuvec_s *)&matrix.m30, 0, 0);
        }
    }
}

f32 NuFmod(f32 a, f32 b);
i32 qrand(void);
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 rate);
void NuVecMtxTranslate(nuvec_s *out, nuvec_s *in, numtx_s *matrix);
void NuMtxPreScaleUVU0(numtx_s *matrix, f32 scale);
void AddVariableShotDebrisEffectTimed3(i32 effect, nuvec_s *position, nuvec_s *momentum, i32 count, f32 time, numtx_s *emitter,
                                       numtx_s *particle);
extern i32 editor_active;
extern i32 g_unk00ecf5c4;   // how many things there are that jump out
extern i16 g_unk00ecf5c8[]; // their effects
extern f32 g_unk00ecfa44;   // seconds for a swing sideways
extern f32 g_unk00ecfa48;   // and forwards
extern f32 g_unk00ecfa4c;
extern f32 g_unk00ecfa50;
extern f32 g_unk00ecfa54;
extern i32 g_unk01060364[5]; // steam, three for filled, mixed
#define RANDOM(count) (qrand() / (0xffff / (count) + 1))

static __forceinline f32 Swing(f32 value) {
    if (value > 1.0f || value < 0.0f) {
        return NuFmod(value, 1.0f);
    }
    return value;
}

// The cauldrons wobble, steam and throw things out again.
void GizmoMixerManager::FUN_008e1600(WORLDINFO_s *world, f32 time) {
    for (GizmoMixer *gizmo = (GizmoMixer *)First(); gizmo != NULL; gizmo = (GizmoMixer *)gizmo->Next()) {
        if (gizmo->visible) {
            if (gizmo->cauldron != NULL) {
                gizmo->cauldron->kind->SetVisible(gizmo->state != 3);
            }
            if (gizmo->boiling != NULL) {
                gizmo->boiling->kind->SetVisible(gizmo->state == 3);
            }
        } else {
            if (gizmo->cauldron != NULL) {
                gizmo->cauldron->kind->SetVisible(0);
            }
            if (gizmo->boiling != NULL) {
                gizmo->boiling->kind->SetVisible(0);
            }
        }
        if (gizmo->state != 3 && (gizmo->mode == 1 || (gizmo->potion != NULL && gizmo->potion->count == 0))) {
            gizmo->state = 3;
        }
        if (gizmo->full) {
            if (gizmo->ingredients != 0) {
                if (gizmo->unkf4 < 0.10000000149011612) {
                    gizmo->unkf4 += FRAMETIME * 3.0;
                } else {
                    f32 when = gizmo->ingredients * 2.25 + GameTimer.time;
                    nuvec_s place;
                    f64 out = 1.0f - NuSinApprox((u16)(NuFmod(when, 5.0f) / 5.0 * 65536.0)) * 0.75;
                    place.x = NuSinApprox((u16)(NuFmod(when, 2.0f) * 0.5 * 65536.0)) * 0.14000000059604645 * out;
                    place.y = NuSinApprox((u16)(NuFmod(when, 5.0f) / 5.0 * 65536.0)) * 0.25 + 0.3799999952316284;
                    f32 cosine = NuCosApprox((u16)(NuFmod(when, 2.0f) * 0.5 * 65536.0));
                    place.z = cosine * 0.14000000059604645 * (1.0f - NuSinApprox((u16)(NuFmod(when, 5.0f) / 5.0 * 65536.0)) * 0.75);
                    NuVecMtxTranslate(&place, &place, &gizmo->matrix);
                    FUN_008eb690(g_unk00ecf5c8[RANDOM(g_unk00ecf5c4)], &place, 1);
                    gizmo->ingredients--;
                    gizmo->unkf4 = 0.0f;
                }
            }
        } else {
            f32 left = gizmo->ingredients;
            if (left > 0.0f) {
                gizmo->ingredients = (u8)(left - FRAMETIME);
            }
        }
        MixerSpecialIndy *special;
        if (gizmo->boiling != NULL && gizmo->boiling->kind->GetVisible()) {
            special = gizmo->boiling;
        } else if (gizmo->cauldron != NULL && gizmo->cauldron->kind->GetVisible()) {
            special = gizmo->cauldron;
        } else {
            special = NULL;
        }
        if (special != NULL) {
            f32 size = g_unk00ecfa54;
            numtx_s matrix = gizmo->matrix;
            matrix.m30 = v000.x;
            matrix.m31 = v000.y;
            matrix.m32 = v000.z;
            matrix.m33 = 1.0f;
            f32 swing_x = NuSinApprox((i32)(gizmo->wobble_x * 32768.0));
            f32 swing_z = NuSinApprox((i32)(gizmo->wobble_z * 32768.0));
            f32 scale = 1.0f;
            if (gizmo->state == 2) {
                f32 part = FUN_008dff20(gizmo->state_time, 0.12f);
                size = part * g_unk00ecfa50;
                if (gizmo->state_time < 0.0f) {
                    gizmo->state_time = 0.0f;
                }
                f32 now = FUN_008dff20(gizmo->state_time, 0.12f);
                scale = NuSinApprox((i32)(now * 16384.0)) * g_unk00ecfa4c + 1.0;
            }
            f64 half = size * 0.5;
            f64 least = -size * 0.5;
            f32 angle = swing_x * half + least;
            NuMtxRotateX(&matrix, (i32)(angle * 182.04444885253906));
            angle = swing_z * half + least;
            NuMtxPreRotateZ(&matrix, (i32)(angle * 182.04444885253906));
            NuMtxPreScaleUVU0(&matrix, scale);
            nuvec_s place = gizmo->position;
            matrix.m30 = place.x;
            matrix.m31 = place.y;
            matrix.m32 = place.z;
            matrix.m33 = 1.0f;
            special->Place(&matrix);
        }
        if (gizmo->state == 2) {
            if (gizmo->state_time <= 0.0f) {
                if (gizmo->wobble_x < 0.5f) {
                    gizmo->wobble_x += FUN_008dff20(1.0f, g_unk00ecfa48) * FRAMETIME;
                    if (gizmo->wobble_x > 0.5f) {
                        gizmo->wobble_x = 0.5f;
                    }
                } else if (gizmo->wobble_x != 0.5f) {
                    gizmo->wobble_x += FUN_008dff20(1.0f, g_unk00ecfa48) * FRAMETIME;
                    gizmo->wobble_x = Swing(gizmo->wobble_x);
                }
                if (gizmo->wobble_z < 0.5f) {
                    gizmo->wobble_z += FUN_008dff20(1.0f, g_unk00ecfa44) * FRAMETIME;
                    if (gizmo->wobble_z > 0.5f) {
                        gizmo->wobble_z = 0.5f;
                    }
                } else if (gizmo->wobble_z != 0.5f) {
                    gizmo->wobble_z += FUN_008dff20(1.0f, g_unk00ecfa44) * FRAMETIME;
                    gizmo->wobble_z = Swing(gizmo->wobble_z);
                }
            } else {
                gizmo->wobble_x += FUN_008dff20(1.0f, g_unk00ecfa48) * FRAMETIME;
                gizmo->wobble_x = Swing(gizmo->wobble_x);
                gizmo->wobble_z += FUN_008dff20(1.0f, g_unk00ecfa44) * FRAMETIME;
                gizmo->wobble_z = Swing(gizmo->wobble_z);
            }
        } else if (gizmo->state == 3) {
            gizmo->wobble_x += FUN_008dff20(1.0f, g_unk00ecfa48) * FRAMETIME;
            gizmo->wobble_x = Swing(gizmo->wobble_x);
            gizmo->wobble_z += FUN_008dff20(1.0f, g_unk00ecfa44) * FRAMETIME;
            gizmo->wobble_z = Swing(gizmo->wobble_z);
        } else {
            gizmo->wobble_x = SeekValF(gizmo->wobble_x, 0.5f, 0.5f);
            gizmo->wobble_z = SeekValF(gizmo->wobble_z, 0.5f, 0.5f);
        }
        nuvec_s above = gizmo->position;
        above.y += 0.1754000037908554;
        if (gizmo->state == 1) {
            AddVariableShotDebrisEffectTimed3(g_unk01060364[1], &above, NULL, 30, FRAMETIME, NULL, NULL);
            AddVariableShotDebrisEffectTimed3(g_unk01060364[2], &above, NULL, 8, FRAMETIME, NULL, NULL);
            AddVariableShotDebrisEffectTimed3(g_unk01060364[3], &above, NULL, 8, FRAMETIME, NULL, NULL);
        } else if (gizmo->visible) {
            if (gizmo->state == 3) {
                AddVariableShotDebrisEffectTimed3(g_unk01060364[4], &above, NULL, 11, FRAMETIME, NULL, NULL);
            } else {
                AddVariableShotDebrisEffectTimed3(g_unk01060364[0], &above, NULL, 11, FRAMETIME, NULL, NULL);
            }
            f32 target = editor_active || (gizmo->active && gizmo->visible && !gizmo->full) ? 1.0f : 0.0f;
            if (gizmo->unkf0 != target) {
                SeekLinearF(gizmo->unkf0, target, FRAMETIME * 4.0);
            }
            target = editor_active || (gizmo->active && gizmo->visible && !gizmo->full && gizmo->unk1282) ? 1.0f : 0.0f;
            if (gizmo->unkf8 != target) {
                gizmo->unkf8 = SeekLinearF(gizmo->unkf8, target, FRAMETIME * 4.0);
            }
            if (gizmo->near_player) {
                if (gizmo->unkfc != 1.0f) {
                    gizmo->unkfc = SeekLinearF(gizmo->unkfc, 1.0f, FRAMETIME * 4.0);
                }
            } else {
                if (gizmo->unkfc != 0.0f) {
                    gizmo->unkfc = SeekLinearF(gizmo->unkfc, 0.0f, FRAMETIME * 4.0);
                }
            }
        }
        switch (gizmo->state) {
            case 2:
                gizmo->state_time -= FRAMETIME;
                if (gizmo->state_time <= 0.0f && gizmo->wobble_x == 0.5f && gizmo->wobble_z == 0.5f) {
                    gizmo->state = 0;
                }
                break;
        }
    }
}

extern i32 g_unk01059bc0;
extern u32 g_unk00ec63c8;
extern i32 g_unk00ec6fc4; // the context to stir
extern i32 g_unk00ec6fc0; // the context to fill a cup
extern i32 g_unk00ec6fbc; // the context to throw something in
extern i32 g_unk00ec6fb8; // the context to throw the cup
extern i16 g_unk00ec7c20; // their animations
extern i16 g_unk00ec7c28;
extern i16 g_unk00ec7c2c;
extern i32 g_unk00ec844c;
extern const f32 g_unk00d13168; // 0.2
struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 unk, i32 unk2);
void FUN_0078ed40(i32 *pad, i32 a, i32 b);
void FUN_007a36f0(GameObject_s *object, i32 a, i32 b, i32 c);
i32 FUN_00799f00(GameObject_s *object, i32 a, i32 b, i32 c, i32 d, i32 e);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
void KeepPointOnScreen(nuvec_s *position, nuvec_s *velocity);
i32 FUN_008b0fc0(GameObject_s *object);
i32 FUN_008b0470(GameObject_s *object, i32 kind);
void FUN_008b1680(char *object, i32 target, i32 kind);
void FUN_008c4f90(GameObject_s *object, i32 *red, i32 *green, i32 *blue, i32 unk);
u64 Cheats_CheckFlags(u64 flags);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);

#define MIXER ((GizmoMixer *)object->context_object)
#define PAD_WORD(offset) (*(u32 *)((u8 *)object->pad + (offset)))
#define PAD_FLOAT(offset) (*(f32 *)((u8 *)object->pad + (offset)))
#define HELD(object) (*(u16 *)((u8 *)(object) + 0x1ec4))
#define CAN_BREW(object) ((*(u32 *)(*(u8 **)(*(u8 **)((u8 *)(object) + 0x1fd0) + 0x2c) + 0x21c) & 0x1000) != 0)
#define CAN_BREW2(object) (*(u8 **)((u8 *)(object) + 0x174c) != NULL && ((*(u8 **)((u8 *)(object) + 0x174c))[0x18] & 0x80) != 0)
#define ANIM_DONE(object)                                                                                                                  \
    (!FUN_007ad700((object)->model, (object)->animation) ||                                                                                \
     AnimPlaying((ANIMPACKET_s *)(object)->anim_packet, (object)->animation, 1, 0) != NULL)

// What a character does at a cauldron: throws things in, stirs and drinks.
void GizmoMixerManager::FUN_008e3470(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    WORLDINFO_s *world = WORLD;
    i32 can_throw = unk60 != 0 || CAN_BREW(object) || CAN_BREW2(object);
    i32 can_drink = CAN_BREW(object) || CAN_BREW2(object);
    i32 can_stir = unk64 != 0 || CAN_BREW(object) || CAN_BREW2(object);
    if (g_unk00ec6fc4 != -1 && object->context == g_unk00ec6fc4) {
        if (!ANIM_DONE(object)) {
            return;
        }
        GizmoMixer *gizmo = MIXER;
        if (gizmo == NULL) {
            return;
        }
        if (FUN_0079a2e0(object_)) {
            FUN_007a36f0(object_, 0, 0, 1);
        }
        object->timer += FRAMETIME;
        object->lock_timer -= FRAMETIME;
        if ((*(LevelObjectIndy **)((u8 *)world + 0x34c))[g_unk00ec844c].exists) {
            *(f32 *)((u8 *)object + 0x17f8) = SeekLinearF(*(f32 *)((u8 *)object + 0x17f8), 0.66f, FRAMETIME * 5.0);
        }
        gizmo->unk1282 = 1;
        if (object->lock_timer <= 0.0f) {
            FUN_0078ed40(*(i32 **)object->pad, 1, 0);
            FUN_007afbd0(&object->cursor, -1);
            void (*drunk)(GameObject_s *, GizmoMixer *) = *(void (**)(GameObject_s *, GizmoMixer *))((u8 *)gizmo->potion + 0xc0);
            if (drunk != NULL) {
                drunk(object_, gizmo);
            }
        }
        Face(object, gizmo, &object->head);
        return;
    }
    if (g_unk01059bc0 == 1) {
        return;
    }
    if (g_unk00ec6fc0 != -1 && object->context == g_unk00ec6fc0) {
        GameAudio_PlaySfx(0xbb, &object->centre, 0, 0);
        if (!ANIM_DONE(object)) {
            return;
        }
        if ((PAD_WORD(4) & g_unk00ec63c8) == 0) {
            FUN_007afbd0(&object->cursor, -1);
            return;
        }
        GizmoMixer *gizmo = MIXER;
        if (gizmo == NULL) {
            return;
        }
        object->timer += FRAMETIME;
        object->lock_timer -= FRAMETIME;
        gizmo->unk1282 = 1;
        FUN_008b1680((char *)object_, (i32)gizmo, 0x29);
        if (object->lock_timer <= 0.0f) {
            GameAudio_PlaySfx(0xb9, &object->centre, 0, 0);
            FUN_0078ed40(*(i32 **)object->pad, 1, 0);
            gizmo->state = 3;
            FUN_007afbd0(&object->cursor, -1);
        }
        Face(object, gizmo, &object->head);
        return;
    }
    if (g_unk00ec6fbc != -1 && object->context == g_unk00ec6fbc) {
        GameAudio_PlaySfx(0xba, &object->centre, 0, 0);
        if (!ANIM_DONE(object)) {
            return;
        }
        if (g_unk00962144 != 0) {
            if ((PlayerItems_GetAllCarriedItemFlags(object_) & 0x40000) == 0) {
                return;
            }
            ItemLinkIndy *link = FUN_007a3500(object_, 0x40000, 0, 2, 1);
            if (link == NULL) {
                return;
            }
            GizmoMixer *gizmo = MIXER;
            gizmo->unk1282 = 1;
            FUN_007afbd0(&object->cursor, g_unk00ec7004);
            object->phase = 9;
            object->context_object = link;
            object->lock_group = (i32)gizmo;
            object->animation = g_unk00ec7c20;
            object->cursor = gizmo->position;
            Face(object, gizmo, &object->head);
            object->timer = FUN_007aef20(*(i16 *)((u8 *)object + 0x1ec8), object->animation, 0.0f, 0.0f, 1);
            if (object->timer <= 0.0f) {
                object->timer = 0.5f;
            }
            return;
        }
        if (PAD_WORD(4) & g_unk00ec63c8) {
            object->timer += FRAMETIME;
            object->lock_timer -= FRAMETIME;
            if (object->lock_timer > 0.0f) {
                return;
            }
            if (HELD(object) > 0 && MIXER->ingredients < MIXER->unk120) {
                GameAudio_PlaySfx(0xb9, &object->centre, 0, 0);
                Hint_SetComplete(g_unk00ec67e0);
                HELD(object)--;
                MIXER->ingredients++;
                object->lock_timer = g_unk00d13168;
                MIXER->unkf4 = 0.1f;
                FUN_0078ed40(*(i32 **)object->pad, 1, 0);
                if (MIXER->ingredients == MIXER->unk120) {
                    MIXER->full = 1;
                    MIXER->unkf4 = 0.0f;
                } else if (HELD(object) != 0) {
                    return;
                }
            }
        } else {
            object->lock_timer -= FRAMETIME;
            if (object->lock_timer > 0.0f) {
                return;
            }
        }
        FUN_007afbd0(&object->cursor, -1);
        return;
    }
    if (g_unk00ec6fb8 != -1 && object->context == g_unk00ec6fb8) {
        if (object->phase == 1) {
            object->timer += FRAMETIME;
            if (object->timer > 0.25f) {
                FUN_007afbd0(&object->cursor, -1);
                GameAudio_PlaySfx(0xb7, &object->centre, 0, 0);
            }
            return;
        }
        if ((PAD_WORD(4) & g_unk00ec63c8) == 0 && object->timer >= 0.3f) {
            object->timer = 0.0f;
            object->phase = 1;
            return;
        }
        if (ANIM_DONE(object)) {
            object->timer += FRAMETIME;
            f32 x = PAD_FLOAT(0x2c) * 1.25;
            f32 y = PAD_FLOAT(0x30) * 1.25;
            if (x != 0.0f || y != 0.0f) {
                object->aim_flags |= 0x200;
            }
            if ((object->aim_flags & 0x200) == 0) {
                FUN_008e1260(object_);
            } else {
                if (object->timer < 0.25f) {
                    f32 part = object->timer * 4.0;
                    x = x * part;
                    y = y * part;
                }
                object->cursor_velocity.x = SeekValF(object->cursor_velocity.x, x, 10.0f);
                object->cursor_velocity.y = SeekValF(object->cursor_velocity.y, y, 10.0f);
                object->cursor.x += object->cursor_velocity.x * FRAMETIME;
                object->cursor.y += object->cursor_velocity.y * FRAMETIME;
            }
        }
        KeepPointOnScreen(&object->cursor, &object->cursor_velocity);
        if (Cheats_CheckFlags(0x100000000) == 0 || unk58 == 0) {
            i32 red;
            i32 green;
            i32 blue;
            FUN_008c4f90(object_, &red, &green, &blue, 0);
            void *message = AddGameMessage((char *)"[    ]", &object->cursor, 1.0f, NULL, 0.0f, red, green, blue, 0x1080, 0.0f);
            if (message != NULL && object->timer < 0.25f) {
                ((u8 *)message)[0x103] = (u8)(((u8 *)message)[0x103] * (object->timer * 4.0));
            }
        }
        if (*(f32 *)((u8 *)object + 0x800) > 0.0f) {
            *(f32 *)((u8 *)object + 0x800) -= FRAMETIME;
        }
        GameAudio_PlaySfx(0xb6, &object->centre, 0, 0);
        return;
    }
    if (!((g_unk00ec6fbc != -1 && can_throw) || (g_unk00ec6fc0 != -1 && can_drink))) {
        return;
    }
    if (object->on_ground == 0 || !FUN_00852af0(object_)) {
        return;
    }
    i32 second = ((u8 *)object)[0x1d03] & 1;
    f32 reach;
    if (FUN_008b0fc0(object_)) {
        reach = *(f32 *)((u8 *)object + 0x212c) + 0.44999998807907104;
    } else {
        reach = *(f32 *)((u8 *)object + 0x212c) + 0.25;
    }
    if (FUN_008b0470(object_, 0x29)) {
        f32 distance;
        GizmoMixer *near_gizmo = FUN_008e1050((nuvec_s *)((u8 *)object + 0x20f0), (i32)object_, &distance);
        if (near_gizmo != NULL) {
            reach = reach * reach;
            if (reach > distance) {
                *(u32 *)((u8 *)object + 0x1d00) |= 0x1000000;
                if (object->flags4c & 0x100) {
                    near_gizmo->unk1282 = 1;
                }
                if ((near_gizmo->state == 1 && can_drink) || (near_gizmo->state == 3 && can_stir) ||
                    (can_throw && g_unk00962144 != 0 && (PlayerItems_GetAllCarriedItemFlags(object_) & 0x40000) != 0 &&
                     (second == 0 ? (i32)FUN_007a3500(object_, 0x40000, 0, 0, 1) : FUN_00799f00(object_, 0x40000, 0, 0, 0, 0)))) {
                    FUN_008b1680((char *)object_, (i32)near_gizmo, 0x29);
                }
            }
        }
    }
    GizmoMixer *gizmo = (GizmoMixer *)FUN_008b0fc0(object_);
    if (gizmo != NULL) {
        if (gizmo->state == 3 && FUN_007ad700(object->model, g_unk00ec7c2c)) {
            if ((PAD_WORD(8) & g_unk00ec63c8) == 0) {
                return;
            }
            FUN_007afbd0(&object->cursor, g_unk00ec6fc4);
            object->context_object = gizmo;
            object->lock_group = (i32)gizmo;
            object->timer = 0.0f;
            object->lock_timer = 3.5f;
            object->animation = g_unk00ec7c2c;
            Face(object, gizmo, &gizmo->position);
        } else if (gizmo->state == 1) {
            if (g_unk00962144 == 0 || (PlayerItems_GetAllCarriedItemFlags(object_) & 0x80000) == 0) {
                return;
            }
            FUN_007a3500(object_, 0x80000, 0, 2, 1);
            if ((PAD_WORD(8) & g_unk00ec63c8) == 0) {
                return;
            }
            FUN_007afbd0(&object->cursor, g_unk00ec6fc0);
            object->context_object = gizmo;
            object->lock_group = (i32)gizmo;
            object->animation = g_unk00ec7c28;
            object->timer = 0.0f;
            object->lock_timer = 2.0f;
            if (walk_up) {
                nuvec_s delta;
                NuVecDistSqr(&gizmo->position, &gizmo->position, &delta);
                NuVecDistSqr(&gizmo->position, &gizmo->position, &delta);
                if ((object->flags48 & 0x40000) == 0) {
                    object->angle = (u16)(FUN_008e01f0(delta.x, delta.z) * 10430.3779296875);
                }
            } else if ((object->flags48 & 0x40000) == 0) {
                object->angle = gizmo->yaw + 0x8000;
            }
        } else {
            if (g_unk00962144 == 0) {
                return;
            }
            if (HELD(object) == 0 && (PlayerItems_GetAllCarriedItemFlags(object_) & 0x40000) == 0) {
                return;
            }
            if ((PAD_WORD(8) & g_unk00ec63c8) == 0) {
                return;
            }
            FUN_007afbd0(&object->cursor, g_unk00ec6fbc);
            object->context_object = gizmo;
            object->lock_group = (i32)gizmo;
            object->animation = g_unk00ec7c20;
            object->timer = 0.0f;
            Face(object, gizmo, &object->head);
        }
        return;
    }
    if (unk5c != 0 && ((u8 *)object)[0x218b] != 0 && *(f32 *)((u8 *)object + 0x16f8) > 0.0f && (PAD_WORD(8) & g_unk00ec63c8) != 0) {
        // the cup is thrown
        FUN_008e33f0(object_);
    }
}

extern "C" f32 EdFileReadFloat(void);
extern "C" i8 EdFileReadChar(void);

i32 GizmoMixer::FUN_008e4660(i32 version, i32 unk) {
    if (version < 3) {
        FUN_008e32f0(version);
        return 0;
    }
    SetYaw(EdFileReadShort());
    i32 length = EdFileReadUnsignedChar();
    if (length != 0) {
        char name[0x80];
        memset(name, 0, sizeof(name));
        EdFileRead(name, length);
        potion = ((GizmoMixerManager *)this)->FUN_008e0e70(name);
    } else {
        potion = NULL;
    }
    if (version >= 4) {
        if (version == 4) {
            i32 other = EdFileReadUnsignedChar();
            if (other != 0) {
                char unused[0x40];
                memset(unused, 0, sizeof(unused));
                EdFileRead(unused, other);
            }
        }
        unk104 = EdFileReadFloat();
    }
    if (version >= 5) {
        unk10c = EdFileReadFloat();
        unk1283 = EdFileReadUnsignedChar() != 0;
        unk1284 = EdFileReadUnsignedChar() != 0;
        unk1285 = EdFileReadUnsignedChar() != 0;
    }
    if (version >= 6) {
        mode = EdFileReadChar();
    }
    if (potion != NULL) {
        for (i32 i = 0; i < potion->count; i++) {
            char *name = potion->ingredients[i].name;
            i16 item = 0;
            if (g_unk00962144 != 0) {
                item = FUN_0079d830(WORLD, name);
            }
            mixed[i].item = item;
            mixed[i].count = 0;
        }
    }
    return 1;
}

// Something that a cup can be thrown at.
struct CupTargetIndy { // size 0x64
    u8 pad00[0x20];
    nuvec_s position; // 0x20
    u8 pad2c[0x38 - 0x2c];
    f32 screen_x; // 0x38
    f32 screen_y; // 0x3c
    u8 pad40[0x46 - 0x40];
    u16 angle_x; // 0x46
    u16 angle_z; // 0x48
    u8 pad4a[2];
    u8 active : 1;    // 0x4c:0
    u8 visible : 1;   // 0x4c:1
    u8 used : 2;      // 0x4c:2
    u8 on_screen : 1; // 0x4c:4
    u8 unk4c : 3;
    u8 pad4d[0x64 - 0x4d];
};

void NuVecRotateZ(nuvec_s *out, nuvec_s *in, i32 angle);
void NuVecRotateX(nuvec_s *out, nuvec_s *in, i32 angle);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 FUN_008dff00(f32 value);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 unk, i32 scan_flags, u32 mask);

// The nearest target below the cursor that nothing is in front of.
CupTargetIndy *GizmoMixerManager::FUN_008e12c0(WORLDINFO_s *world, GameObject_s *object_) {
    CupTargetIndy *target = *(CupTargetIndy **)((u8 *)world + 0x3da8);
    if (target == NULL) {
        return NULL;
    }
    i32 any = Cheats_CheckFlags(0x100000000) != 0 && unk58 != 0;
    f32 reach = Cheats_CheckFlags(0x100000000) != 0 ? 0.25f : 0.15f;
    f32 best = 64.0f;
    ItemObjIndy *object = OBJ(object_);
    CupTargetIndy *found = NULL;
    for (i32 i = 0; i < *(i32 *)((u8 *)world + 0x3dac); i++, target++) {
        if (!target->active || !target->visible || !target->on_screen || target->used) {
            continue;
        }
        if (any ||
            (reach > FUN_008dff00(target->screen_x - object->cursor.x) && reach > FUN_008dff00(target->screen_y - object->cursor.y))) {
            nuvec_s delta;
            f32 distance = NuVecDistSqr(&target->position, &object->centre, &delta);
            if (best > distance) {
                best = distance;
                found = target;
            }
        }
    }
    CupTargetIndy *result = found;
    if (found != NULL) {
        nuvec_s from;
        from.x = object->centre.x;
        from.y = (*(f32 *)((u8 *)object + 0x20e8) + object->centre.y) * 0.5;
        from.z = object->centre.z;
        nuvec_s to;
        to.z = 0.0f;
        to.x = 0.0f;
        to.y = 0.05f;
        if (found->angle_z != 0) {
            NuVecRotateZ(&to, &to, found->angle_z);
        }
        if (found->angle_x != 0) {
            NuVecRotateX(&to, &to, found->angle_x);
        }
        NuVecAdd(&to, &to, &found->position);
        nuvec_s move;
        NuVecSub(&move, &to, &from);
        if (NewRayCastScaleYMask(&from, &move, 0.0f, 1.0f, 0, 0x1f, 0xffff)) {
            result = NULL;
        }
    }
    return result;
}
