// gameapi/, file unknown: spells cast by tracing a pattern (GizmoSpellIt),
// left over from Harry Potter.

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmobase_unk.h"
#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct GameAnimSetIndy;
struct GAMECAMERA_s;
struct nuhspecial_s;

void FUN_009139b0(GameAnimSetIndy *set, i32 on);
void FUN_00913c40(GameAnimSetIndy *set, i32 unk);
void FUN_00913c80(GameAnimSetIndy *set, i32 unk, i32 unk2);
void GameCam_Blend(GAMECAMERA_s *camera, f32 time, f32 blend, i32 unk);
extern GAMECAMERA_s *GameCam;
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern i32 g_unk00ec6e68; // the context SpellIt
extern i16 g_unk00ec7ba8; // the animation spellit
extern i32 g_unk01059bc0;
extern const f32 g_unk00d0f4a8; // 0.6
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 unk, i32 unk2);

struct SpecialIndy;

struct TimerEntryIndy { // size 8
    struct TimerThingIndy *thing;
    i32 unk4;
};

struct SpecialKindIndy {
    virtual void Move(void *matrix);
};

struct SpecialIndy {
    u8 pad00[0x18];
    SpecialKindIndy *kind; // 0x18

    void FUN_00807b70(void *matrix);
    void FUN_00807540(i32 unk);
    void FUN_00806d40(i32 unk);
    void FUN_00806390(void *impulse);
    void FUN_008080d0(f32 time, void *matrix, i32 a, i32 b, i32 c);
};

struct TimerThingIndy {
    u8 pad00[8];
    SpecialIndy *special; // 0x08
};

struct GizmoTimerIndy {
    TimerEntryIndy *entries; // 0x00
    u32 count;               // 0x04
    u8 pad08[4];
    i32 state; // 0x0c

    void FUN_00961bb0(bool on);
    void FUN_00962060(i32 unk);
    void FUN_00961990(SpecialIndy *special);
    void FUN_00962160(i32 count);

    TimerThingIndy *Thing(u32 index) {
        if (entries != NULL && index < count) {
            return entries[index].thing;
        }
        return NULL;
    }
};

struct SpellVecIndy {
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    SpellVecIndy &operator=(const SpellVecIndy &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};

struct SpellPlaceIndy : SpellVecIndy {
    SpellPlaceIndy() {
    }

    SpellPlaceIndy(const SpellPlaceIndy &other) : SpellVecIndy(other) {
    }
};

struct SpellMtxIndy {
    SpellVecIndy rows[4];
};

// An object of the pattern.
struct SpellPieceIndy {
    u8 pad00[4];
    SpellPieceIndy *next; // 0x04
    SpecialIndy *special; // 0x08
    f32 start;            // 0x0c
    f32 end;              // 0x10
    u8 pad14[4];
    void *owner; // 0x18
};

// One point of the pattern that is traced.
struct SpellPointIndy { // size 0x1c0
    SpellPointIndy *next;
    SpellPointIndy *previous;
    u8 pad08[8];
    SpellMtxIndy from;     // 0x10
    SpellMtxIndy to;       // 0x50
    SpellMtxIndy start;    // 0x90, its place is at 0xc0
    SpellMtxIndy end;      // 0xd0
    SpellMtxIndy traced;   // 0x110
    SpellVecIndy unk150;   // 0x150
    SpellMtxIndy shown;    // 0x160
    SpellVecIndy velocity; // 0x1a0
    SpellPieceIndy *anim;  // 0x1b0
    SpecialIndy *special;  // 0x1b4
    u8 pad1b8[8];

    SpellPointIndy(SpellPieceIndy *anim);

    ~SpellPointIndy() {
        anim->owner = NULL;
    }

    static void *operator new(size_t size) {
        return g_unk00f125e4->FUN_00a32530(size, 0x10, 0);
    }

    static void operator delete(void *memory) {
        g_unk00f125e4->Free(memory, 0x1c0, 0);
    }
};

struct SpellPointsIndy {
    SpellPointIndy *first;
    SpellPointIndy *last;
    i32 count;

    u32 Count() {
        return ((GizmoCountIndy *)this)->FUN_005f07d0();
    }

    SpellPointIndy *FUN_005f07e0(i32 index);
    void FUN_005f0740(SpellPointIndy *point);
    void FUN_005f06e0(SpellPointIndy *point, SpellPointIndy *before);
};

struct GizmoSpellIt : GizmoIndy { // size 0x220
    u8 pad70[0x8c - 0x70];
    GizmoTimerIndy timer; // 0x8c
    u8 pad9c[0xac - 0x9c];
    SpellPointsIndy points;    // 0xac
    GameAnimSetIndy *anim_set; // 0xb8
    i32 effects[7];            // 0xbc, -1 until first used
    u8 padd8[4];
    i16 unkdc; // 0xdc
    i32 state; // 0xe0, 3 when the spell is done
    u8 pade4[0xf0 - 0xe4];
    SpellVecIndy use_position; // 0xf0
    SpellVecIndy unk100;       // 0x100
    SpellVecIndy unk110;       // 0x110
    SpellVecIndy unk120;       // 0x120
    SpellVecIndy unk130;       // 0x130
    SpellMtxIndy unk140;       // 0x140
    f32 time;                  // 0x180
    f32 end_time;              // 0x184
    f32 unk188;                // 0x188
    f32 fade;                  // 0x18c
    f32 unk190;                // 0x190
    f32 unk194;                // 0x194
    f32 unk198;                // 0x198
    f32 unk19c;                // 0x19c
    f32 range;                 // 0x1a0
    f32 unk1a4;                // 0x1a4
    f32 cast_time;             // 0x1a8
    f32 hold_part;             // 0x1ac
    f32 hold_scale;            // 0x1b0
    f32 unk1b4;                // 0x1b4
    f32 unk1b8;                // 0x1b8
    u16 studs;                 // 0x1bc
    i16 unk1be;                // 0x1be
    i16 unk1c0;                // 0x1c0
    nuvec_s unk1c4;            // 0x1c4
    f32 unk1d0;                // 0x1d0
    u8 step;                   // 0x1d4
    u8 unk1d5;                 // 0x1d5
    u16 flags;                 // 0x1d6
    u8 failed;                 // 0x1d8
    u8 pad1d9;
    u16 unk1da;   // 0x1da
    i32 has_hold; // 0x1dc
    f32 overlap;  // 0x1e0
    u8 cancelled; // 0x1e4
    u8 complete;  // 0x1e5
    u8 pad1e6[0x1f0 - 0x1e6];
    SpellVecIndy from_centre; // 0x1f0
    SpellVecIndy to_centre;   // 0x200
    i32 sound;                // 0x210
    i32 sound_step;           // 0x214
    f32 sound_time;           // 0x218
    u8 pad21c[4];

    i32 FUN_00889180();
    i32 FUN_00885f00(i32 output, i32 always);
    char *FUN_00889190(i32 output);
    void FUN_00884e90(i32 on);
    void FUN_00884ef0(i32 on);
    void FUN_008891d0(i32 unk, i32 unk2);
    GizmoTimerIndy *FUN_008891a0();
    void FUN_008891b0(i32 unk);
    void FUN_00884fc0(GizmoSaveIndy *save, i32 index);
    void FUN_00888800(f32 time);
    f32 FUN_00883690(f32 part);
    i32 FUN_00883710();
    i32 FUN_00883730();
    void FUN_00883740();
    i32 FUN_008837e0();
    i32 FUN_00883840(i32 which);
    f32 FUN_008838f0();
    f32 FUN_00883920();
    f32 FUN_00883950();
    f32 FUN_008839b0();
    f32 FUN_00883a40(u32 index);
    i32 FUN_00883b10();
    i32 FUN_00883b70();
    f32 FUN_00883bc0();
    i32 FUN_00884640();
    TimerThingIndy *FUN_008846f0(u32 index);
    SpellVecIndy *FUN_00884730();
    SpellVecIndy *FUN_00884740();
    SpellVecIndy *FUN_00884750();
    void FUN_00884a70();
    void FUN_00884db0(GameObject_s *object);
    void FUN_00884f50();
    void FUN_00885090();
    void FUN_00885230(f32 unk);
    u8 FUN_00885ff0();
    i32 FUN_00886880(i32 file, i32 version);
    void FUN_008865f0();
    void FUN_00886b00();
    void FUN_00886ce0();
    void FUN_00886f00(f32 time);
    void FUN_00888660(f32 time);
    void FUN_008854a0(f32 time);
    void FUN_00887050(f32 time);
    void FUN_00887750(f32 time);
    void FUN_00888100(f32 time);
    void FUN_00885ba0(f32 time);
    void FUN_008857b0(f32 time);
    SpellPlaceIndy FUN_00884650();
    void FUN_00885360(nuvec_s *position, f32 *distance);
    void FUN_00887410();
    i32 FUN_00883490(i32 unk);
    void FUN_008847b0(WORLDINFO_s *world);
    void FUN_00888d50(WORLDINFO_s *world);
    i32 FUN_00888b40(i32 file, i32 version);

    // What the saved game keeps.
    u8 State() {
        u8 bits = ((u8)visible | ((u8)active << 1)) << 1;
        bits |= failed ? 8 : 0;
        bits |= state == 3;
        return bits;
    }

    f32 Hold() {
        return has_hold == 0 ? 0.0f : hold_part * cast_time;
    }

    f32 HoldPart() {
        return Hold() * hold_scale;
    }

    i32 Effect(i32 which, i32 id) {
        i32 effect = effects[which];
        if (effect == -1) {
            effects[which] = id;
            effect = effects[which];
        }
        return effect;
    }
};

extern f32 g_unk0105d344;

struct GizmoSpellItManager : GizmoManagerIndy {
    nuhspecial_s *shape; // 0x40
    f32 shape_height;    // 0x44
    f32 shape_radius;    // 0x48
    i32 old_file;        // 0x4c

    void FUN_00884950(WORLDINFO_s *world);
    void FUN_008888e0(i32 unk, i32 unk2);
    i32 FUN_00883450();
    void FUN_00883650(i32 unk);
    void FUN_00888880(i32 unk, f32 time);
    i32 FUN_00884b90(GizmoSpellIt *gizmo);
    GizmoSpellIt *FUN_00884bc0(GameObject_s *object, i32 which);
    GizmoSaveIndy *FUN_00885f30(i32 unk);
    void FUN_00886020(i32 unk, GizmoSaveIndy *save);
    void FUN_00886ab0(WORLDINFO_s *world, GizmoSaveIndy *save);
    u32 FUN_00884600();
    GizmoSpellIt *FUN_00884ac0(nuvec_s *position, f32 *distance);
    GizmoSpellIt *FUN_00884b50(char *name);
    i32 FUN_008860b0();
};

i32 GizmoSpellItManager::FUN_00883450() {
    return 3;
}

void GizmoSpellItManager::FUN_00883650(i32 unk) {
}

// Stops casting; the camera goes back.
void FUN_00883750(GameObject_s *object, i32 slow) {
    if (g_unk00ec6e68 != -1 && OBJ(object)->context == g_unk00ec6e68) {
        FUN_007afbd0(&OBJ(object)->cursor, -1);
        GameCam_Blend(GameCam, 0.5f, slow ? g_unk00d0f4a8 : 0.0f, 1);
    }
}

i32 FUN_00799f00(GameObject_s *object, i32 a, i32 b, i32 c, i32 d, i32 e);
i32 FUN_00597250(GameObject_s *object, i32 context);

// Whether the character can cast a spell right now.
i32 FUN_00883c50(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (g_unk01059bc0 == 1) {
        return 0;
    }
    u32 can = g_unk00ec7ba8 != -1;
    can &= FUN_007ad700(object->model, g_unk00ec7ba8) != 0;
    can &= AnimPlaying((ANIMPACKET_s *)object->anim_packet, g_unk00ec7ba8, 1, 1) == NULL;
    can &= (object->character_data->flags10 >> 3) & (object->on_ground != 0) & 1;
    can &= (FUN_00852af0(object_) || FUN_00597250(object_, g_unk00ec6e68)) != 0;
    can &= (FUN_00852af0(object_) || FUN_00597250(object_, g_unk00ec6e68)) != 0;
    if (FUN_00799f00(object_, 1, 0, 0, 0, 0) == 0) {
        can = 0;
    }
    return can;
}

extern GameObject_s *Player[32];
extern nuvec_s v001;
extern i32 editor_active;
extern "C" void NuVecRotateY(nuvec_s *out, nuvec_s *in, i32 angle);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);

// The player who casts this spell, else 32.
static __forceinline i32 SpellCaster(GizmoSpellIt *gizmo) {
    i32 i;
    for (i = 0; i < 32; i++) {
        if (Player[i] != NULL && OBJ(Player[i])->context == g_unk00ec6e68 && OBJ(Player[i])->context_object == gizmo) {
            break;
        }
    }
    return i;
}

// from lsw2 nu2api/nu3d/nudlist.c
#include <stddef.h>
#include <math.h>
#include <stdio.h>
#include <float.h>
#include <string.h>

typedef struct nuvec_sLsw2 {
    float x;
    float y;
    float z;
} NUVECLsw2;

extern "C" float VuVecMagSqr(NUVECLsw2 *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

// The nearest spell in reach.
GizmoSpellIt *GizmoSpellItManager::FUN_00884bc0(GameObject_s *object, i32 which) {
    if (object == NULL) {
        return NULL;
    }
    f32 best = 1000000.0f;
    nuvec_s position = OBJ(object)->centre;
    nuvec_s forward;
    GizmoSpellIt *found = NULL;
    NuVecRotateY(&forward, &v001, (u16)OBJ(object)->angle);
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
        if (which != 2) {
            if (!gizmo->active || !gizmo->visible || ((u8 *)gizmo->anim_set)[5] == 0) {
                continue;
            }
            if (which == 1) {
                if (gizmo->state == 3 || g_unk00ec6e68 == -1 || SpellCaster(gizmo) < 32) {
                    continue;
                }
            }
        }
        f32 range = gizmo->range;
        range = range * range;
        nuvec_s delta;
        f32 distance;
        if (editor_active != 0) {
            distance = NuVecXZDistSqr(&gizmo->position, &position, &delta);
        } else {
            distance = NuVecXZDistSqr((nuvec_s *)&gizmo->use_position, &position, &delta);
        }
        if (distance < range) {
            if (best > distance) {
                best = distance;
                found = gizmo;
            }
        }
    }
    return found;
}

i32 GizmoSpellItManager::FUN_00884b90(GizmoSpellIt *gizmo) {
    for (GizmoIndy *other = First(); other != NULL; other = other->Next()) {
        if (other == gizmo) {
            return 1;
        }
    }
    return 0;
}

void GizmoSpellIt::FUN_00884e90(i32 on) {
    visible = on != 0;
    if (visible) {
        if (flags & 0x200) {
            failed = 0;
        }
        Reset(WORLD);
    } else {
        timer.FUN_00962060(0);
    }
}

void GizmoSpellIt::FUN_00884ef0(i32 on) {
    active = on != 0;
    if (GetTimer() != NULL) {
        GetTimer()->FUN_00961bb0(on != 0);
    }
    FUN_009139b0(anim_set, on);
}

i32 GizmoSpellIt::FUN_00885f00(i32 output, i32 always) {
    if (((active && visible) || always) && state == 3) {
        return 1;
    }
    return 0;
}

GizmoSaveIndy *GizmoSpellItManager::FUN_00885f30(i32 unk) {
    GizmoSaveIndy *save = NULL;
    if (Links()->FUN_005f07d0()) {
        save = new GizmoSaveIndy(2);
        if (save != NULL) {
            save->lists[0]->FUN_007de1b0(Links()->FUN_005f07d0());
            save->lists[1]->FUN_007de1b0(Links()->FUN_005f07d0());
            save->lists[0]->FUN_007de1f0(6);
            save->lists[1]->FUN_007de1f0(0);
        }
    }
    return save;
}

void GizmoSpellItManager::FUN_00886020(i32 unk, GizmoSaveIndy *save) {
    if (save == NULL) {
        return;
    }
    i32 index = 0;
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next(), index++) {
        save->lists[0]->FUN_007de220(index, gizmo->State());
        save->lists[1]->FUN_007de220(index, gizmo->step);
    }
}

void GizmoSpellItManager::FUN_00886ab0(WORLDINFO_s *world, GizmoSaveIndy *save) {
    i32 index = 0;
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next(), index++) {
        gizmo->FUN_00884fc0(save, index);
        gizmo->Reset(world);
    }
}

void GizmoSpellItManager::FUN_00888880(i32 unk, f32 time) {
    if (g_unk0105d344 > 0.0f) {
        g_unk0105d344 -= FRAMETIME;
    }
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
        gizmo->FUN_00888800(time);
    }
}

i32 GizmoSpellIt::FUN_00889180() {
    return 1;
}

char *GizmoSpellIt::FUN_00889190(i32 output) {
    return "Finished";
}

GizmoTimerIndy *GizmoSpellIt::FUN_008891a0() {
    return &timer;
}

void GizmoSpellIt::FUN_008891b0(i32 unk) {
    if (anim_set != NULL) {
        FUN_00913c40(anim_set, unk);
    }
}

void GizmoSpellIt::FUN_008891d0(i32 unk, i32 unk2) {
    if (anim_set != NULL) {
        FUN_00913c80(anim_set, unk, unk2);
    }
}

f32 GizmoSpellIt::FUN_00883690(f32 part) {
    return (unk198 - unk19c) * part / unk190 + unk19c;
}

static __declspec(noinline) GameObject_s *FUN_008836c0(GizmoSpellIt *gizmo) {
    if (g_unk00ec6e68 == -1) {
        return NULL;
    }
    for (i32 i = 0; i < 32; i++) {
        GameObject_s *object = Player[i];
        if (object != NULL && (OBJ(object)->flags4c & 0x100) != 0 && OBJ(object)->context == g_unk00ec6e68 &&
            OBJ(object)->context_object == gizmo) {
            return object;
        }
    }
    return NULL;
}

i32 GizmoSpellIt::FUN_00883710() {
    if (step == 0 && state == 0) {
        return 1;
    }
    return 0;
}

i32 GizmoSpellIt::FUN_00883730() {
    return state == 3;
}

void GizmoSpellIt::FUN_00883740() {
    SetActive(0);
}

extern u32 g_unk00ec63c8;

i32 FUN_008837c0(GameObject_s *object) {
    return (OBJ(object)->pad->held & g_unk00ec63c8) != 0;
}

// Whether enough of the pattern was traced.
i32 GizmoSpellIt::FUN_008837e0() {
    return step >= (u32)((i32)points.Count() * 0.4000000059604645 + 0.5);
}

extern i32 g_unk01060348[7];

i32 GizmoSpellIt::FUN_00883840(i32 which) {
    i32 effect = effects[which];
    if (effect != -1) {
        return effect;
    }
    {
        switch (which) {
            case 0:
                effects[which] = g_unk01060348[0];
                break;
            case 1:
                effects[which] = g_unk01060348[1];
                break;
            case 2:
                effects[which] = g_unk01060348[2];
                break;
            case 3:
                effects[which] = g_unk01060348[3];
                break;
            case 4:
                effects[which] = g_unk01060348[4];
                break;
            case 5:
                effects[which] = g_unk01060348[5];
                break;
            case 6:
                effects[which] = g_unk01060348[6];
                break;
        }
    }
    return effects[which];
}

f32 GizmoSpellIt::FUN_008838f0() {
    return Hold();
}

f32 GizmoSpellIt::FUN_00883920() {
    return HoldPart();
}

f32 GizmoSpellIt::FUN_00883950() {
    return Hold() - HoldPart();
}

// How long one point of the pattern takes.
f32 GizmoSpellIt::FUN_008839b0() {
    f32 all = cast_time;
    f32 each = (all - Hold()) / points.Count();
    return each + (cast_time - each) * overlap;
}

// When a point of the pattern starts.
f32 GizmoSpellIt::FUN_00883a40(u32 index) {
    f32 all = cast_time;
    f32 each = (all - Hold()) / points.Count();
    f32 start = each * index;
    start *= 1.0f - overlap;
    return Hold() + start;
}

i32 GizmoSpellIt::FUN_00883b10() {
    if (state == 1 && time > HoldPart()) {
        return 1;
    }
    return 0;
}

i32 GizmoSpellIt::FUN_00883b70() {
    if (state == 1 && time > Hold()) {
        return 1;
    }
    return 0;
}

f32 GizmoSpellIt::FUN_00883bc0() {
    f32 chance = 0.10000000149011612 - (i32)(points.Count() - step) * 0.0020000000949949026;
    if (chance < 0.01f) {
        chance = 0.01f;
    }
    return 0.10000000149011612 * chance;
}

void FUN_00883c20(i32 unk, GizmoSaveIndy *save) {
    if (save != NULL) {
        save->lists[0]->FUN_007de1f0(6);
        save->lists[1]->FUN_007de1f0(0);
    }
}

i32 GizmoSpellIt::FUN_00884640() {
    return state == 3;
}

TimerThingIndy *GizmoSpellIt::FUN_008846f0(u32 index) {
    if (GetTimer() != NULL) {
        return GetTimer()->Thing(index);
    }
    return NULL;
}

SpellVecIndy *GizmoSpellIt::FUN_00884730() {
    return &use_position;
}

SpellVecIndy *GizmoSpellIt::FUN_00884740() {
    return &unk100;
}

SpellVecIndy *GizmoSpellIt::FUN_00884750() {
    return &unk110;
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
extern char *g_unk00ecb704;
extern i32 g_unk00ecb6c0;
void FUN_008833e0(void);

GizmoTypeIndy *FUN_00884760(i32 type, GizmoTypeIndy *info) {
    *info = g_unk00ec77f0;
    info->name = g_unk00ecb704;
    info->short_name = "";
    info->unk08 = 0;
    info->clear_save = (void *)FUN_00883c20;
    info->add = (void *)FUN_008833e0;
    info->flags = 0x380;
    g_unk00ecb6c0 = type;
    return info;
}

void GizmoSpellIt::FUN_00884a70() {
    SpellPointIndy *next;
    for (SpellPointIndy *point = points.first; point != NULL; point = next) {
        next = point->next;
        points.FUN_005f0740(point);
        delete point;
    }
}

GizmoSpellIt *GizmoSpellItManager::FUN_00884ac0(nuvec_s *position, f32 *distance) {
    f32 best = 1000000000.0f;
    GizmoSpellIt *found = NULL;
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
        f32 current;
        if (editor_active != 0) {
            current = NuVecXZDistSqr(&gizmo->position, position, NULL);
        } else {
            current = NuVecXZDistSqr((nuvec_s *)&gizmo->use_position, position, NULL);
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

i32 NuStrICmp(const char *a, const char *b);

GizmoSpellIt *GizmoSpellItManager::FUN_00884b50(char *name) {
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
        if (NuStrICmp((char *)gizmo + 0x1c, name) == 0) {
            return gizmo;
        }
    }
    return NULL;
}

struct HeadObj;
void SetHeadTarget(HeadObj *object, nuvec_s *position, i8 priority, f32 unk, f32 unk2, f32 unk3);

// Looks at the point that comes next.
void GizmoSpellIt::FUN_00884db0(GameObject_s *object) {
    i32 count = points.Count();
    if (count != 0) {
        i32 index = step;
        count--;
        if (index >= count) {
            index = count;
        }
        SetHeadTarget((HeadObj *)object, (nuvec_s *)&points.FUN_005f07e0(index)->from.rows[3], 1, 2.0f, 1.0f, 2.0f);
    }
}

// Where the point is that the character traces.
void FUN_00884e10(GameObject_s *object, i32 unk, nuvec_s *out) {
#define SPELL ((GizmoSpellIt *)OBJ(object)->context_object)
    if (SPELL != NULL && SPELL->anim_set != NULL && SPELL->points.Count() != 0) {
        i32 count = SPELL->points.Count();
        i32 index = SPELL->step;
        if (index >= count) {
            index = count - 1;
        }
        if (out != NULL) {
            SpellPointIndy *point = SPELL->points.FUN_005f07e0(index);
            *out = *(nuvec_s *)&point->to.rows[3];
        }
    }
}

void GizmoSpellIt::FUN_00884f50() {
    i32 index = 0;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
        TimerThingIndy *thing = FUN_008846f0(index);
        if (thing != NULL && (flags & 0x1000) != 0) {
            thing->special->FUN_00807b70(&point->from);
        }
    }
}

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);

void GizmoSpellIt::FUN_00885090() {
    i32 handle = -1;
    AddFiniteShotDebrisEffect(&handle, Effect(4, g_unk01060348[4]), (nuvec_s *)&unk110, 1);
}

u8 GizmoSpellIt::FUN_00885ff0() {
    return State();
}

// The studs that all the spells give.
i32 GizmoSpellItManager::FUN_008860b0() {
    i32 studs = 0;
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
        studs += gizmo->studs;
    }
    return studs;
}

u32 GizmoSpellItManager::FUN_00884600() {
    return ((SpellPointsIndy *)&link_first)->Count();
}

extern i32 g_unk00ec67f0; // hints
extern i32 g_unk00ec67f4;
extern const f32 g_unk00d0f4a8; // 0.6
void Hint_SetComplete(i32 hint);
void FUN_007a90f0(i32 hint);
void *FUN_007ddc00(void *gizmos, i32 type);

// Waits, casts and finishes.
void GizmoSpellIt::FUN_00886f00(f32 unk) {
    switch (state) {
        case 0:
            if (FUN_008836c0(this)) {
                state = 1;
                time = 0.0f;
                unk1da = 0;
            }
            break;
        case 1:
            if (FUN_008836c0(this) == NULL && FUN_008837e0() == 0) {
                cancelled = 1;
            } else if (step == points.Count()) {
                time = 0.0f;
                end_time = g_unk00d0f4a8;
                FUN_00886b00();
                complete = 0;
                state = 2;
            }
            Hint_SetComplete(g_unk00ec67f0);
            FUN_007a90f0(g_unk00ec67f4);
            break;
        case 2:
            if (time / end_time >= 1.0f) {
                time = 0.0f;
                state = 3;
                if (flags & 1) {
                    SetActive(0);
                }
            }
            break;
        case 3:
            Hint_SetComplete(g_unk00ec67f0);
            FUN_007a90f0(g_unk00ec67f4);
            break;
    }
    if (cancelled) {
        FUN_00886ce0();
        state = 0;
    }
}

void GizmoSpellIt::FUN_00888800(f32 unk) {
    if (active && visible && anim_set != NULL && points.Count() != 0) {
        time += unk;
        FUN_00886f00(unk);
        FUN_00888660(unk);
        FUN_00885ba0(unk);
        FUN_008857b0(unk);
    }
}

GameObject_s *FUN_0078b680(nuvec_s *position, f32 range, i32 unk);

struct HintIndy {
    u8 pad00[0xc];
    i16 id; // 0x0c
};

// Whether to show the hint on how to cast.
i32 FUN_00886460(HintIndy *hint) {
    GizmoSpellItManager *manager = (GizmoSpellItManager *)FUN_007ddc00(*(void **)((u8 *)WORLD + 0x354), g_unk00ecb6c0);
    if (manager == NULL) {
        return 0;
    }
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)manager->First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
        if (gizmo->visible && gizmo->active && gizmo->state == 0) {
            f32 range = gizmo->range;
            GameObject_s *object = FUN_0078b680((nuvec_s *)&gizmo->use_position, range * 1.5, 0);
            if (object != NULL) {
                if (g_unk00ec67f0 != 0 && hint->id == g_unk00ec67f0 && FUN_00883c50(object)) {
                    return 1;
                }
                if (g_unk00ec67f4 != 0 && hint->id == g_unk00ec67f4 && FUN_00883c50(object)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern "C" i32 NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *low, nuvec_s *high);
i32 NuSpecialExistsFn(nuhspecial_s *special);
void NuSpecialGetRadius(nuhspecial_s *special, nuvec_s *centre, f32 *radius);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *special, numtx_s *matrix, f32 alpha, i32 unk);
extern i32 g_unk00ec84dc;
extern nuvec_s v000;

struct LevelSpecialIndy { // size 0x14
    u8 pad00[0x14];
};

#define SPECIAL(world) ((nuhspecial_s *)&(*(LevelSpecialIndy **)((u8 *)(world) + 0x34c))[g_unk00ec84dc])

static f32 FUN_00883dc0(f32 value) {
    return value >= 0.0f ? value : -value;
}

// Finds the shape that floats over a spell.
void GizmoSpellItManager::FUN_00884950(WORLDINFO_s *world) {
    nuvec_s low = v000;
    nuvec_s high = v000;
    nuvec_s centre = v000;
    if (*(void **)((u8 *)world + 0x34c) != NULL && g_unk00ec84dc != -1 && NuSpecialExistsFn(SPECIAL(world))) {
        if (NuSpecialExistsFn(SPECIAL(world))) {
            shape = SPECIAL(world);
            NuSpecialGetBounds(shape, &low, &high);
            shape_height = FUN_00883dc0(low.y);
            NuSpecialGetRadius(shape, &centre, &shape_radius);
        }
    } else {
        shape_height = 0.0f;
    }
    if (old_file == 1) {
        for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
            gizmo->GetPlace((nuvec_s *)&gizmo->use_position);
        }
    }
}

static __forceinline void CopyMtx(SpellMtxIndy *out, SpellMtxIndy *in) {
    out->rows[0] = in->rows[0];
    out->rows[1] = in->rows[1];
    out->rows[2] = in->rows[2];
    out->rows[3] = in->rows[3];
}

// Lets the points float up and down when the spell is done.
void GizmoSpellIt::FUN_00885230(f32 unk) {
    f32 part = (f32)(time / end_time);
    f32 up = NuSinApprox((i32)(part * 180.0 * 182.04444885253906)) * (f64)0.2f;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next) {
        CopyMtx(&point->shown, &point->traced);
        point->shown.rows[3].y += up;
    }
}

extern f32 g_unk00960820[]; // 0, 0, 0, 1
#define ORIGIN (*(SpellVecIndy *)g_unk00960820)
extern SpellVecIndy g_unk00eb47f0; // forwards

// All the points are where they belong.
void GizmoSpellIt::FUN_00886b00() {
    i32 index = 0;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
        SpellMtxIndy *place = index < step ? &point->to : &point->from;
        CopyMtx(&point->shown, place);
        point->velocity = ORIGIN;
        CopyMtx(&point->traced, &point->shown);
        point->unk150 = point->velocity;
    }
}

u32 NuRandInt(void);

// The pattern falls apart.
void GizmoSpellIt::FUN_00886ce0() {
    u32 index = 0;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
        SpellVecIndy impulse;
        if (index < step) {
            SpellVecIndy away;
            away.x = g_unk00eb47f0.x * 1.5;
            away.y = g_unk00eb47f0.y * 1.5;
            away.z = g_unk00eb47f0.z * 1.5;
            numtx_s turn;
            NuMtxSetRotationY(&turn, NuRandInt() >> 16);
            NuVecMtxTransform((nuvec_s *)&away, (nuvec_s *)&away, &turn);
            impulse = away;
        } else {
            impulse = point->velocity;
        }
        point->velocity = impulse;
        TimerThingIndy *thing = FUN_008846f0(index);
        if (thing != NULL) {
            thing->special->FUN_00806390(&impulse);
        }
    }
    unk1da = 0;
    step = 0;
    cancelled = 0;
}

void FUN_009125e0(GameAnimSetIndy *set, i32 unk);
struct GAMEANIMSET_s;
i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);
void FUN_00913d00(GameAnimSetIndy *set);

// Moves the points.
void GizmoSpellIt::FUN_00888660(f32 unk) {
    switch (state) {
        case 0:
            FUN_008854a0(unk);
            break;
        case 1:
            if (has_hold) {
                FUN_00887750(unk);
            } else {
                FUN_00887050(unk);
            }
            break;
        case 2:
            if (flags & 0x20) {
                FUN_00888100(unk);
            } else {
                FUN_00885230(unk);
            }
            break;
        case 3:
            if (time == 0.0f) {
                timer.FUN_00962060(0);
                FUN_009125e0(anim_set, 0);
                GameAnimSet_JumpToEnd((GAMEANIMSET_s *)anim_set);
                FUN_00913d00(anim_set);
                FUN_009139b0(anim_set, 1);
            }
            break;
    }
    if (state != 3) {
        i32 index = 0;
        for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
            TimerThingIndy *thing = FUN_008846f0(index);
            if (thing != NULL) {
                SpecialIndy *special = thing->special;
                if (state != 0 && !(state == 1 && index >= unk1da)) {
                    special->FUN_00807540(0);
                    special->FUN_00806d40(1);
                    thing->special->FUN_00807b70(&point->shown);
                } else {
                    special->FUN_00807540(1);
                    thing->special->kind->Move(&point->shown);
                }
            }
        }
    }
}

extern "C" numtx_s vumtx_identity;

// Draws the shape over each spell.
void GizmoSpellItManager::FUN_008888e0(i32 unk, i32 unk2) {
    for (GizmoSpellIt *gizmo = (GizmoSpellIt *)First(); gizmo != NULL; gizmo = (GizmoSpellIt *)gizmo->Next()) {
        if (shape == NULL) {
            continue;
        }
        f32 fade;
        if (gizmo->visible && gizmo->state != 3) {
            fade = 1.0f;
        } else if ((gizmo->visible && gizmo->state == 3 && gizmo->fade > 0.0f) ||
                   (!gizmo->visible && gizmo->state == 3 && gizmo->fade > 0.0f)) {
            fade = gizmo->fade - FRAMETIME;
        } else {
            continue;
        }
        gizmo->fade = fade;
        SpellVecIndy place = gizmo->use_position;
        place.y += shape_height;
        numtx_s matrix;
        CopyMtx((SpellMtxIndy *)&matrix, (SpellMtxIndy *)&vumtx_identity);
        NuMtxSetRotationY(&matrix, gizmo->yaw);
        u16 z = *(u16 *)((u8 *)gizmo + 0x4c);
        if (z > 0) {
            NuMtxRotateZ(&matrix, z);
        }
        u16 x = *(u16 *)((u8 *)gizmo + 0x48);
        if (x > 0) {
            NuMtxRotateX(&matrix, x);
        }
        NuMtxTranslate(&matrix, (nuvec_s *)&place);
        NuSpecialDrawAtAlpha(shape, &matrix, fade, 0);
    }
}

extern "C" void EdFileRead(void *buffer, i32 size);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" f32 EdFileReadFloat(void);
extern "C" i16 EdFileReadShort(void);
extern "C" i8 EdFileReadChar(void);
void FUN_00961700(GameAnimSetIndy *set, WORLDINFO_s *world, void *read, i32 version, char *type, char *name, i32 unk2);

static __forceinline f32 Limit01(f32 value) {
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > 1.0f) {
        return 1.0f;
    }
    return value;
}

#define NAME(gizmo) ((char *)(gizmo) + 0x1c)

// Reads one from the first versions of the file.
i32 GizmoSpellIt::FUN_00886880(i32 world, i32 version) {
    char unused[0x20];
    char unused2[0x20];
    if (version <= 2) {
        (*(GizmoSpellItManager **)((u8 *)this + 0x14))->old_file = 1;
    }
    EdFileRead(NAME(this), 0x10);
    EdFileReadNuVec((nuvec_s *)&use_position);
    EdFileReadNuVec((nuvec_s *)&unk100);
    EdFileReadNuVec((nuvec_s *)&unk110);
    EdFileReadNuVec((nuvec_s *)&unk120);
    EdFileReadNuVec((nuvec_s *)&unk130);
    FUN_00961700(anim_set, (WORLDINFO_s *)world, NULL, version, "GizSpellIt", NAME(this), 0);
    unk188 = EdFileReadFloat();
    unk188 = Limit01(unk188);
    studs = EdFileReadShort();
    unk1d5 = EdFileReadChar();
    unk1b8 = EdFileReadFloat();
    unk1b4 = EdFileReadFloat();
    unk190 = EdFileReadFloat();
    unk194 = EdFileReadFloat();
    unk198 = EdFileReadFloat();
    unk19c = EdFileReadFloat();
    range = EdFileReadFloat();
    unk1a4 = EdFileReadFloat();
    cast_time = EdFileReadFloat();
    hold_part = EdFileReadFloat();
    hold_scale = EdFileReadFloat();
    has_hold = EdFileReadChar();
    if (version < 3) {
        i32 length = EdFileReadChar();
        if (length > 0) {
            EdFileRead(unused, length);
        }
    }
    unk1be = EdFileReadShort();
    unk1c0 = EdFileReadShort();
    EdFileReadNuVec(&unk1c4);
    unk1d0 = EdFileReadFloat();
    flags = EdFileReadShort();
    unkdc = EdFileReadShort();
    if (EdFileReadChar()) {
        EdFileRead(unused2, 0x10);
    }
    FUN_008865f0();
    for (i32 i = 0; i < 7; i++) {
        effects[i] = -1;
    }
    return version > 1;
}

i32 GizmoSpellIt::FUN_00888b40(i32 world, i32 version) {
    if (version < 3) {
        return FUN_00886880(world, version);
    }
    char unused[0x20];
    EdFileReadNuVec((nuvec_s *)&use_position);
    EdFileReadNuVec((nuvec_s *)&unk100);
    EdFileReadNuVec((nuvec_s *)&unk110);
    EdFileReadNuVec((nuvec_s *)&unk120);
    EdFileReadNuVec((nuvec_s *)&unk130);
    FUN_00961700(anim_set, (WORLDINFO_s *)world, NULL, version, "GizSpellIt", NAME(this), 0);
    unk188 = EdFileReadFloat();
    unk188 = Limit01(unk188);
    studs = EdFileReadShort();
    unk1d5 = EdFileReadChar();
    unk1b8 = EdFileReadFloat();
    unk1b4 = EdFileReadFloat();
    unk190 = EdFileReadFloat();
    unk194 = EdFileReadFloat();
    unk198 = EdFileReadFloat();
    unk19c = EdFileReadFloat();
    range = EdFileReadFloat();
    unk1a4 = EdFileReadFloat();
    cast_time = EdFileReadFloat();
    hold_part = EdFileReadFloat();
    hold_scale = EdFileReadFloat();
    has_hold = EdFileReadChar();
    unk1be = EdFileReadShort();
    unk1c0 = EdFileReadShort();
    EdFileReadNuVec(&unk1c4);
    unk1d0 = EdFileReadFloat();
    flags = EdFileReadShort();
    unkdc = EdFileReadShort();
    if (EdFileReadChar()) {
        EdFileRead(unused, 0x20);
    }
    FUN_008865f0();
    for (i32 i = 0; i < 7; i++) {
        effects[i] = -1;
    }
    return 1;
}

struct SpellSetIndy {
    u8 pad00[4];
    u8 count; // 0x04
    u8 pad05[0x1c - 0x5];
    SpellPieceIndy *first; // 0x1c
};

void FUN_00914b20(GameAnimSetIndy *set);

// Makes a point for each object of the pattern.
void GizmoSpellIt::FUN_008865f0() {
    FUN_00914b20(anim_set);
    from_centre = ORIGIN;
    to_centre = ORIGIN;
    FUN_00884a70();
    timer.FUN_00962160(((SpellSetIndy *)anim_set)->count);
    for (SpellPieceIndy *piece = ((SpellSetIndy *)anim_set)->first; piece != NULL; piece = piece->next) {
        if (piece->special != NULL && (((u8 *)piece->special)[0x28] & 0x10) != 0) {
            SpellPointIndy *point = new SpellPointIndy(piece);
            points.FUN_005f06e0(point, NULL);
            timer.FUN_00961990(point->special);
            from_centre.x += point->start.rows[3].x;
            from_centre.y += point->start.rows[3].y;
            from_centre.z += point->start.rows[3].z;
            to_centre.x += point->end.rows[3].x;
            to_centre.y += point->end.rows[3].y;
            to_centre.z += point->end.rows[3].z;
        }
    }
    f32 part = 1.0f / points.Count();
    from_centre.x *= part;
    from_centre.y *= part;
    from_centre.z *= part;
    part = 1.0f / points.Count();
    to_centre.x *= part;
    to_centre.y *= part;
    to_centre.z *= part;
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
extern f32 g_unk00ecb6c4;
extern f32 g_unk00ecb6c8;

// The humming while a spell is cast.
void GizmoSpellIt::FUN_00885ba0(f32 unk) {
    switch (state) {
        case 1:
            break;
        case 2:
            if (sound == 0x100) {
                return;
            }
        default:
            sound = -1;
            sound_step = 0;
            return;
    }
    if (HoldPart() > time) {
        if (sound != 0xff) {
            sound_step = 1;
            sound_time = 0.0f;
        } else if (sound_step < (i32)points.Count()) {
            u32 count = points.Count();
            if (time >= FUN_00883920() / count * sound_step) {
                GameAudio_PlaySfx(0xff, &position, 0, 0);
                sound_step++;
                sound_time += FRAMETIME;
            }
        }
        if (time > FUN_00883920() * 0.4) {
            GameAudio_PlaySfxAndSetVolume(0xfe, &position, 1.0f / FUN_00883920() * time);
        }
        sound = 0xff;
        sound_time += FRAMETIME;
    } else if (FUN_00883920() <= time && FUN_008838f0() > time) {
        if (sound_time > g_unk00ecb6c8) {
            GameAudio_PlaySfx(0x101, &position, 0, 0);
            sound_time = 0.0f;
        }
        GameAudio_PlaySfxAndSetVolume(0xfe, &position, 1.0f);
        sound = 0x101;
        sound_time += FRAMETIME;
    } else if (FUN_008838f0() < time) {
        f32 passed = time - FUN_008838f0();
        f32 all = cast_time - FUN_008838f0();
        f32 volume = 1.0f;
        f32 late = all * 0.8;
        if (passed > late) {
            f32 rest = all - late;
            volume = 1.0f - 1.0f / rest * (passed - late);
        }
        if (sound_time > g_unk00ecb6c4) {
            GameAudio_PlaySfx(0x101, &position, 0, 0);
            sound_time = 0.0f;
        }
        // Not sound_time: a mistake of the original.
        *(f32 *)&has_hold = sound_time + FRAMETIME;
        GameAudio_PlaySfxAndSetVolume(0xfe, &position, volume);
    }
}

struct SpellBoltSysIndy {
    u8 pad00[0xc];
    void (*stop)(GameObject_s *object, nuvec_s *position, i32 unk); // 0x0c
};

struct BoltSysIndy;
extern BoltSysIndy *g_unk00ecb160;
extern i32 g_unk00962144;
extern u32 g_unk00ec63c8;
extern const f32 g_unk00d0f4ec; // 0.2
i32 FUN_008b0470(GameObject_s *object, i32 kind);
struct SpellTargetIndy;
struct SpellObjIndy;
SpellTargetIndy *FUN_008b0ab0(SpellObjIndy *object);
void FUN_008b1680(char *object, i32 target, i32 kind);
GizmoSpellItManager *FUN_008833c0(WORLDINFO_s *world);

// Casting: starts while the button is held near a spell.
void FUN_00886160(GameObject_s *object_) {
    WORLDINFO_s *world = WORLD;
    if (world == NULL || FUN_007ddc00(*(void **)((u8 *)world + 0x354), g_unk00ecb6c0) == NULL || g_unk00ec6e68 == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
    if ((object->character_data->flags10 & 0x2010) != 0) {
        return;
    }
    if (object->context == g_unk00ec6e68) {
        if (((SpellBoltSysIndy *)g_unk00ecb160)->stop != NULL) {
            ((SpellBoltSysIndy *)g_unk00ecb160)->stop(object_, &object->centre, 1);
        }
        if (object->context_object == NULL) {
            return;
        }
        ((GizmoSpellIt *)object->context_object)->FUN_00884db0(object_);
        if (FUN_007ad700(object->model, object->animation) &&
            AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) == NULL) {
            return;
        }
        if ((object->pad->held & g_unk00ec63c8) != 0 && ((GizmoSpellIt *)object->context_object)->state != 3 && object->timer < (f64)0.2f) {
            object->timer = g_unk00d0f4ec;
            return;
        }
        object->timer -= FRAMETIME;
        if (object->timer <= 0.0f) {
            FUN_007afbd0(&object->cursor, -1);
        }
        return;
    }
    if (!FUN_00883c50(object_)) {
        return;
    }
    if (FUN_008b0470(object_, 0x20)) {
        GizmoSpellIt *near_spell = FUN_008833c0(world)->FUN_00884bc0(object_, 1);
        if (near_spell != NULL && near_spell->GetTimer()->state == 0) {
            FUN_008b1680((char *)object_, (i32)near_spell, 0x20);
        }
    }
    GizmoSpellIt *spell = NULL;
    if (object->target != NULL && object->target_kind == 0x20) {
        spell = (GizmoSpellIt *)FUN_008b0ab0((SpellObjIndy *)object_);
        if (g_unk00962144 != 0) {
            if (FUN_00799f00(object_, 1, 0, 0, 0, 0)) {
                FUN_007a3500(object_, 1, 0, 0, 1);
            }
        }
    }
    if (FUN_00597250(object_, g_unk00ec6e68)) {
        object->timer -= FRAMETIME;
        if (object->timer <= 0.0f) {
            FUN_007afbd0(&object->cursor, -1);
            *(i32 *)((u8 *)object + 0x83c) = 0;
        }
    }
    if (spell != NULL && spell->points.Count() != 0 && (object->flags4c & 0x100) != 0) {
        spell->FUN_00884db0(object_);
        if ((object->pad->held & g_unk00ec63c8) != 0 ||
            (FUN_00597250(object_, g_unk00ec6e68) && (object->pad->held & g_unk00ec63c8) != 0)) {
            FUN_007afbd0(&object->cursor, g_unk00ec6e68);
            object->animation = g_unk00ec7ba8;
            object->timer = 0.5f;
            object->flags1a3c &= ~0x20000;
            object->context_object = spell;
            ((u8 *)object)[0x852] = 0;
        }
    }
}

struct nuquat_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

void NuMtxToQuat(numtx_s *matrix, nuquat_s *out);
void NuQuatSlerp(nuquat_s *out, nuquat_s *a, nuquat_s *b, f32 part);
void NuQuatToMtx(nuquat_s *in, numtx_s *out);

// Something between two places.
void FUN_008850d0(SpellMtxIndy *out, SpellMtxIndy *from, SpellMtxIndy *to, f32 part) {
    SpellMtxIndy first;
    CopyMtx(&first, from);
    first.rows[3].x = ORIGIN.x;
    first.rows[3].y = ORIGIN.y;
    first.rows[3].z = ORIGIN.z;
    first.rows[3].w = 1.0f;
    SpellMtxIndy second;
    CopyMtx(&second, to);
    second.rows[3].x = ORIGIN.x;
    second.rows[3].y = ORIGIN.y;
    second.rows[3].z = ORIGIN.z;
    second.rows[3].w = 1.0f;
    nuquat_s a;
    nuquat_s b;
    nuquat_s between;
    NuMtxToQuat((numtx_s *)&first, &a);
    NuMtxToQuat((numtx_s *)&second, &b);
    NuQuatSlerp(&between, &a, &b, part);
    NuQuatToMtx(&between, (numtx_s *)out);
    SpellVecIndy delta;
    delta.x = to->rows[3].x - from->rows[3].x;
    delta.y = to->rows[3].y - from->rows[3].y;
    delta.z = to->rows[3].z - from->rows[3].z;
    SpellVecIndy step;
    step.x = delta.x * part;
    step.y = delta.y * part;
    step.z = delta.z * part;
    SpellVecIndy place;
    place.x = from->rows[3].x + step.x;
    place.y = step.y + from->rows[3].y;
    place.z = from->rows[3].z + step.z;
    out->rows[3] = place;
    out->rows[3].w = 1.0f;
}

SpellPointIndy::SpellPointIndy(SpellPieceIndy *piece) {
    next = NULL;
    previous = NULL;
    anim = piece;
    special = piece->special;
    special->FUN_008080d0(piece->start, &start, 1, 1, 0);
    special->FUN_008080d0(anim->end, &end, 1, 1, 0);
}

// Moves the points to their places, one after the other.
void GizmoSpellIt::FUN_00887050(f32 passed) {
    i32 index = 0;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
        if (index < step) {
            continue;
        }
        f32 part = (time - FUN_00883a40(index)) / FUN_008839b0();
        if (part > 0.0f && part < 1.0f) {
            SpellMtxIndy now;
            CopyMtx(&now, &point->from);
            numtx_s first = *(numtx_s *)&now;
            first.m30 = 0.0f;
            first.m31 = 0.0f;
            first.m32 = 0.0f;
            numtx_s second = *(numtx_s *)&point->to;
            second.m30 = 0.0f;
            second.m31 = 0.0f;
            second.m32 = 0.0f;
            nuquat_s a;
            nuquat_s b;
            nuquat_s between;
            numtx_s turned;
            NuMtxToQuat(&first, &a);
            NuMtxToQuat(&second, &b);
            NuQuatSlerp(&between, &a, &b, part);
            NuQuatToMtx(&between, &turned);
            SpellVecIndy target;
            target.x = point->to.rows[3].x;
            target.y = point->to.rows[3].y;
            target.z = point->to.rows[3].z;
            target.y += (1.0f - part) * part * 0.4;
            SpellVecIndy place;
            place.x = (target.x - now.rows[3].x) * part + now.rows[3].x;
            place.y = (target.y - now.rows[3].y) * part + now.rows[3].y;
            place.z = (target.z - now.rows[3].z) * part + now.rows[3].z;
            *(SpellVecIndy *)&turned.m30 = place;
            SpellVecIndy before = point->shown.rows[3];
            *(numtx_s *)&point->shown = turned;
            f32 per_second = 1.0f / passed;
            SpellVecIndy velocity;
            velocity.x = (place.x - before.x) * per_second;
            velocity.y = (place.y - before.y) * per_second;
            velocity.z = (place.z - before.z) * per_second;
            point->velocity = velocity;
        } else if (part >= 1.0f) {
            point->velocity = ORIGIN;
            CopyMtx(&point->shown, &point->to);
            step++;
        }
    }
}

i32 qrand(void);

struct SpinnerIndy {
    SpellVecIndy *FUN_008063e0(); // how fast it moves
    SpellVecIndy *FUN_00806500(); // how fast it turns
    void FUN_008064b0(SpellVecIndy *turn);
};

extern nuvec_s v010;
extern i32 g_unk01060348[7];

// The objects jump now and then while they wait.
void GizmoSpellIt::FUN_008854a0(f32 passed) {
    f32 chance = FUN_00883bc0();
    f32 limit = chance * 5.0;
    limit = (1.0f - unk188) * (1.0f - limit) + limit;
    u32 index = 0;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
        if (index < step) {
            continue;
        }
        TimerThingIndy *thing = FUN_008846f0(index);
        if (thing == NULL) {
            continue;
        }
        SpellVecIndy away;
        away.x = unk100.x - point->shown.rows[3].x;
        away.y = 0.0f;
        away.z = unk100.z - point->shown.rows[3].z;
        f32 distance = NuFsqrt(away.x * away.x + 0.0f * 0.0f + away.z * away.z);
        bool far_away = range < distance;
        SpinnerIndy *special = (SpinnerIndy *)thing->special;
        SpellVecIndy *speed = special->FUN_008063e0();
        f32 dice = qrand() * 1.52587890625e-05;
        if (speed->x * speed->x + speed->y * speed->y + speed->z * speed->z < 0.0001 && (chance > dice || (far_away && limit > dice))) {
            point->velocity.x = v010.x;
            point->velocity.y = v010.y;
            point->velocity.z = v010.z;
            point->velocity.w = 1.0f;
            GameAudio_PlaySfx(0x53, (nuvec_s *)&point->shown.rows[3], 0, 0);
            i32 handle = -1;
            AddFiniteShotDebrisEffect(&handle, Effect(1, g_unk01060348[1]), (nuvec_s *)&point->shown.rows[3], 1);
            point->velocity.y = 1.0f;
            if (far_away) {
                NuVecNorm((nuvec_s *)&away, (nuvec_s *)&away);
                away.w = 1.0f;
                point->velocity.x = away.x * 0.75;
                point->velocity.z = away.z * 0.75;
            }
            SpellVecIndy turn = *special->FUN_00806500();
            turn.x += 1.0f;
            turn.y += 1.0f;
            turn.z += 1.0f;
            ((SpecialIndy *)special)->FUN_00806390(&point->velocity);
            special->FUN_008064b0(&turn);
        }
        *(numtx_s *)&point->from = *(numtx_s *)&point->shown;
    }
}

static __declspec(noinline) void FUN_008841e0(SpellMtxIndy *out, SpellMtxIndy *in) {
    out->rows[0] = in->rows[0];
    out->rows[1] = in->rows[1];
    out->rows[2] = in->rows[2];
    out->rows[3] = in->rows[3];
}

// Both matrices one after the other.
static __declspec(noinline) void FUN_008843f0(SpellMtxIndy *out, SpellMtxIndy *a, SpellMtxIndy *b) {
    SpellMtxIndy result;
    result.rows[0].x =
        a->rows[0].x * b->rows[0].x + a->rows[0].y * b->rows[1].x + a->rows[0].z * b->rows[2].x + a->rows[0].w * b->rows[3].x;
    result.rows[0].y =
        a->rows[0].x * b->rows[0].y + a->rows[0].y * b->rows[1].y + a->rows[0].z * b->rows[2].y + a->rows[0].w * b->rows[3].y;
    result.rows[0].z =
        a->rows[0].x * b->rows[0].z + a->rows[0].y * b->rows[1].z + a->rows[0].z * b->rows[2].z + a->rows[0].w * b->rows[3].z;
    result.rows[0].w = 0.0f;
    result.rows[1].x =
        a->rows[1].x * b->rows[0].x + a->rows[1].y * b->rows[1].x + a->rows[1].z * b->rows[2].x + a->rows[1].w * b->rows[3].x;
    result.rows[1].y =
        a->rows[1].x * b->rows[0].y + a->rows[1].y * b->rows[1].y + a->rows[1].z * b->rows[2].y + a->rows[1].w * b->rows[3].y;
    result.rows[1].z =
        a->rows[1].x * b->rows[0].z + a->rows[1].y * b->rows[1].z + a->rows[1].z * b->rows[2].z + a->rows[1].w * b->rows[3].z;
    result.rows[1].w = 0.0f;
    result.rows[2].x =
        a->rows[2].x * b->rows[0].x + a->rows[2].y * b->rows[1].x + a->rows[2].z * b->rows[2].x + a->rows[2].w * b->rows[3].x;
    result.rows[2].y =
        a->rows[2].x * b->rows[0].y + a->rows[2].y * b->rows[1].y + a->rows[2].z * b->rows[2].y + a->rows[2].w * b->rows[3].y;
    result.rows[2].z =
        a->rows[2].x * b->rows[0].z + a->rows[2].y * b->rows[1].z + a->rows[2].z * b->rows[2].z + a->rows[2].w * b->rows[3].z;
    result.rows[2].w = 0.0f;
    result.rows[3].x =
        a->rows[3].x * b->rows[0].x + a->rows[3].y * b->rows[1].x + a->rows[3].z * b->rows[2].x + a->rows[3].w * b->rows[3].x;
    result.rows[3].y =
        a->rows[3].x * b->rows[0].y + a->rows[3].y * b->rows[1].y + a->rows[3].z * b->rows[2].y + a->rows[3].w * b->rows[3].y;
    result.rows[3].z =
        a->rows[3].x * b->rows[0].z + a->rows[3].y * b->rows[1].z + a->rows[3].z * b->rows[2].z + a->rows[3].w * b->rows[3].z;
    result.rows[3].w = 1.0f;
    FUN_008841e0(out, &result);
}

struct SpellAnglesIndy {
    i32 x;
    i32 y;
    i32 z;
    u8 pad_c[0x4];
};

static __declspec(noinline) void FUN_00884270(SpellMtxIndy *out, SpellAnglesIndy *angles) {
    f32 cos_x = NuCosApprox(angles->x);
    f32 sin_x = NuSinApprox(angles->x);
    f32 cos_y = NuCosApprox(angles->y);
    f32 sin_y = NuSinApprox(angles->y);
    f32 cos_z = NuCosApprox(angles->z);
    f32 sin_z = NuSinApprox(angles->z);
    out->rows[0].x = cos_z * cos_y;
    out->rows[0].y = sin_z * cos_y;
    out->rows[0].z = -sin_y;
    f32 w = out->rows[1].w;
    out->rows[1].x = cos_z * sin_y * sin_x - sin_z * cos_x;
    out->rows[1].y = sin_z * sin_y * sin_x + cos_z * cos_x;
    out->rows[1].z = sin_x * cos_y;
    out->rows[1].w = w;
    w = out->rows[4].w;
    out->rows[2].x = cos_z * sin_y * cos_x + sin_z * sin_x;
    out->rows[2].y = sin_z * sin_y * cos_x - cos_z * sin_x;
    out->rows[2].z = cos_x * cos_y;
    out->rows[2].w = w;
}

static __declspec(noinline) void FUN_00884380(SpellMtxIndy *out, i32 angle) {
    f32 cosine = NuCosApprox(angle);
    f32 sine = NuSinApprox(angle);
    out->rows[0].x = cosine;
    out->rows[0].y = 0.0f;
    out->rows[0].z = -sine;
    f32 w = out->rows[1].w;
    out->rows[1].x = 0.0f;
    out->rows[1].y = 1.0f;
    out->rows[1].z = 0.0f;
    out->rows[1].w = w;
    w = out->rows[2].w;
    out->rows[2].x = sine;
    out->rows[2].y = 0.0f;
    out->rows[2].z = cosine;
    out->rows[2].w = w;
}

// The angle with this sine.
static __declspec(noinline) i32 FUN_00883ef0(f32 sine) {
    f32 size = sine >= 0.0f ? sine : -sine;
    f32 other = 1.0f - sine * sine;
    other = other > 0.0f ? NuFsqrt(other) : 0.0f;
    f32 least = other < size ? other : size;
    f32 which = size - 0.7071067690849304;
    f32 side = which > 0.0f ? -1.0f : which < 0.0f ? 1.0f : 0.0f;
    f32 sign = sine > 0.0f ? 1.0f : sine < 0.0f ? -1.0f : 0.0f;
    f32 flip = which > 0.0f ? 1.0f : 0.0f;
    f64 x = least;
    f64 x2 = x * x;
    f64 x3 = x2 * x;
    f64 x4 = x2 * x2;
    f64 angle = flip * 1.5707963705062866 + side * (x + x3 * 0.1666666716337204 + x3 * x2 * 0.07500000298023224 +
                                                    x4 * x3 * 0.0446428582072258 + x4 * x4 * x * 0.0303819440305233);
    return (i32)(angle * sign * 10430.3779296875);
}

extern nuvec_s g_unk00eb4800; // up

// A little above where the objects come together.

SpellPlaceIndy GizmoSpellIt::FUN_00884650() {
    SpellVecIndy half;
    half.x = g_unk00eb4800.x * 0.5;
    half.y = g_unk00eb4800.y * 0.5;
    half.z = g_unk00eb4800.z * 0.5;
    f32 height = unk194 + unk190;
    SpellVecIndy up;
    up.x = half.x * height;
    up.y = height * half.y;
    up.z = height * half.z;
    SpellPlaceIndy place;
    place.x = unk120.x + up.x;
    place.y = unk120.y + up.y;
    place.z = unk120.z + up.z;
    return place;
}

// Where the camera looks while the spell is cast.
void GizmoSpellIt::FUN_00885360(nuvec_s *position, f32 *distance) {
    GameObject_s *object = FUN_008836c0(this);
    if (object == NULL) {
        return;
    }
    nuvec_s place = *(nuvec_s *)&unk110;
    nuvec_s from = *(nuvec_s *)&unk100;
    place.x += from.x;
    place.y += from.y;
    place.z += from.z;
    SpellPlaceIndy top = FUN_00884650();
    place.x += top.x;
    place.y += top.y;
    place.z += top.z;
    nuvec_s centre = OBJ(object)->centre;
    place.x += centre.x;
    place.y += centre.y;
    place.z += centre.z;
    place.x *= 0.25;
    place.y *= 0.25;
    place.z *= 0.25;
    *position = place;
    *distance = unk1b8;
}

void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);
void AddVariableShotDebrisEffectTimed3(i32 effect, nuvec_s *position, nuvec_s *momentum, i32 count, f32 time, numtx_s *emitter,
                                       numtx_s *particle);

// The sparkles around the objects and above the caster.
void GizmoSpellIt::FUN_008857b0(f32 passed) {
    i32 index = 0;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
        if (state == 1 && index > step) {
            SpellVecIndy place = point->to.rows[3];
            if (flags & 0x20) {
                NuVecMtxTransform((nuvec_s *)&place, (nuvec_s *)&place, (numtx_s *)&unk140);
            }
            AddVariableShotDebrisEffectTimed1(Effect(2, g_unk01060348[2]), (nuvec_s *)&place, 2, passed, 0, 0, NULL);
        }
        if (index < unk1da) {
            SpellVecIndy speed = ORIGIN;
            if (index > step) {
                SpellVecIndy velocity = point->velocity;
                speed.x = velocity.x * -0.5;
                speed.y = velocity.y * -0.5;
                speed.z = velocity.z * -0.5;
                speed.w = velocity.w;
            }
            f32 up = speed.y;
            speed.y = 0.0f;
            f32 fast = NuFsqrt(speed.x * speed.x + 0.0f * 0.0f + speed.z * speed.z);
            u32 count = (u32)(fast * 175.0);
            speed.y = up;
            if (index == step) {
                count = 100;
            } else if (count >= 500) {
                count = 500;
            }
            AddVariableShotDebrisEffectTimed3(Effect(6, g_unk01060348[6]), (nuvec_s *)&point->shown.rows[3], (nuvec_s *)&speed, count,
                                              passed, NULL, NULL);
        }
    }
    if (has_hold == 1 && state == 1) {
        f32 many = unk1da * 5.0 / (points.Count() * 0.4) + 15.0;
        u8 count = FUN_008837e0() ? 80 : (u8)many;
        SpellVecIndy place;
        place.x = use_position.x;
        place.y = use_position.y;
        place.z = use_position.z;
        place.w = 1.0f;
        place = FUN_00884650();
        AddVariableShotDebrisEffectTimed1(Effect(3, g_unk01060348[3]), (nuvec_s *)&place, count, passed, 0, 0, NULL);
        if (state == 1 && time < Hold()) {
            AddVariableShotDebrisEffectTimed1(Effect(5, g_unk01060348[5]), (nuvec_s *)&place, count / 30, passed, 0, 0, NULL);
        }
    }
}

struct TIMER_s {
    f32 time;
};

extern TIMER_s GameTimer;
f32 NuFmod(f32 a, f32 b);
extern SpellVecIndy g_unk00ecb6d0; // how far the pattern sways

// The whole pattern sways while the spell is cast.
void GizmoSpellIt::FUN_00887410() {
    FUN_008841e0(&unk140, (SpellMtxIndy *)&vumtx_identity);
    SpellVecIndy sway;
    sway.x = NuSinApprox((u16)(NuFmod(GameTimer.time, 1.2f) / 1.2000000476837158 * 65536.0));
    sway.y = NuSinApprox((u16)(NuFmod(GameTimer.time, 1.0f) * 65536.0));
    sway.z = NuSinApprox((u16)(NuFmod(GameTimer.time, 1.4f) / 1.399999976158142 * 65536.0));
    sway.x = g_unk00ecb6d0.x * sway.x;
    sway.y = g_unk00ecb6d0.y * sway.y;
    sway.z = g_unk00ecb6d0.z * sway.z;
    sway.w = g_unk00ecb6d0.w * sway.w;
    SpellAnglesIndy angles;
    angles.x = (i32)(NuSinApprox((u16)(NuFmod(GameTimer.time, 2.2f) / 2.200000047683716 * 65536.0)) * 512.0);
    angles.y = (i32)(NuSinApprox((u16)(NuFmod(GameTimer.time, 2.0f) * 0.5 * 65536.0)) * 1024.0);
    angles.z = (i32)(NuSinApprox((u16)(NuFmod(GameTimer.time, 2.4f) / 2.4000000953674316 * 65536.0)) * 512.0);
    FUN_00884270(&unk140, &angles);
    unk140.rows[3] = sway;
    unk140.rows[3].w = 1.0f;
    SpellMtxIndy moved;
    FUN_008841e0(&moved, (SpellMtxIndy *)&vumtx_identity);
    SpellVecIndy centre;
    centre.x = unk110.x;
    centre.y = unk110.y;
    centre.z = unk110.z;
    moved.rows[3].w = 1.0f;
    moved.rows[3].x = centre.x * -1.0;
    moved.rows[3].y = centre.y * -1.0;
    moved.rows[3].z = centre.z * -1.0;
    SpellMtxIndy result;
    FUN_008843f0(&result, &moved, &unk140);
    FUN_008841e0(&unk140, &result);
    moved.rows[3].x = unk130.x;
    moved.rows[3].y = unk130.y;
    moved.rows[3].z = unk130.z;
    moved.rows[3].w = 1.0f;
    FUN_008843f0(&unk140, &unk140, &moved);
}

// The finished pattern turns and flies to the caster.
void GizmoSpellIt::FUN_00888100(f32 passed) {
    SpellMtxIndy turn;
    FUN_008841e0(&turn, (SpellMtxIndy *)&vumtx_identity);
    f32 speed = 5.0f;
    SpellVecIndy centre;
    centre.x = unk110.x;
    centre.y = unk110.y;
    centre.z = unk110.z;
    SpellVecIndy away;
    away.x = centre.x - unk130.x;
    away.y = centre.y - unk130.y;
    away.z = centre.z - unk130.z;
    f32 distance = NuFsqrt(away.y * away.y + away.x * away.x + away.z * away.z);
    f32 whole = NuFsqrt((distance + distance) / 5.0);
    if (end_time < whole) {
        f32 part = whole / end_time;
        speed = part * part * 5.0;
        whole = end_time;
    }
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next) {
        f32 fallen = time * (speed * 0.5) * time / distance;
        if (fallen < 1.0f) {
            SpellVecIndy move;
            move.x = away.x * -1.0;
            move.y = away.y * -1.0;
            move.z = away.z * -1.0;
            f32 left = 1.0f - fallen;
            move.x *= left;
            move.y *= left;
            move.z *= left;
            turn.rows[3].x = move.x;
            turn.rows[3].y = move.y;
            turn.rows[3].z = move.z;
            turn.rows[3].w = 1.0f;
        } else {
            if (!complete) {
                i32 handle = -1;
                AddFiniteShotDebrisEffect(&handle, Effect(4, g_unk01060348[4]), (nuvec_s *)&unk110, 1);
                complete = 1;
            }
            f32 part = (time - whole) / end_time;
            f64 left = 1.0f - part;
            SpellAnglesIndy angles;
            angles.x = (i32)(NuSinApprox((u16)(NuFmod(part, 0.3f) / 0.30000001192092896 * 65536.0)) * (left * 512.0));
            angles.y = (i32)(NuSinApprox((u16)(NuFmod(part, 0.5f) * 2.0 * 65536.0)) * (left * 2048.0));
            angles.z = (i32)(NuSinApprox((u16)(NuFmod(part, 0.3f) / 0.30000001192092896 * 65536.0)) * (left * 512.0));
            FUN_00884270(&turn, &angles);
        }
        CopyMtx(&point->shown, &point->to);
        SpellMtxIndy moved;
        moved.rows[0] = ((SpellMtxIndy *)&vumtx_identity)->rows[0];
        moved.rows[1] = ((SpellMtxIndy *)&vumtx_identity)->rows[1];
        moved.rows[2] = ((SpellMtxIndy *)&vumtx_identity)->rows[2];
        SpellVecIndy middle;
        middle.x = unk110.x;
        middle.y = unk110.y;
        middle.z = unk110.z;
        moved.rows[3].w = 1.0f;
        moved.rows[3].x = middle.x * -1.0;
        moved.rows[3].y = middle.y * -1.0;
        moved.rows[3].z = middle.z * -1.0;
        FUN_008843f0(&point->shown, &point->shown, &moved);
        FUN_008843f0(&point->shown, &point->shown, &turn);
        moved.rows[3].x *= -1.0;
        moved.rows[3].y *= -1.0;
        moved.rows[3].z *= -1.0;
        FUN_008843f0(&point->shown, &point->shown, &moved);
    }
}

f32 SeekValF(f32 current, f32 target, f32 rate);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
void FUN_008850d0(SpellMtxIndy *out, SpellMtxIndy *from, SpellMtxIndy *to, f32 part);

// The objects circle around the place and then take their places one by one.
void GizmoSpellIt::FUN_00887750(f32 passed) {
    if (flags & 0x20) {
        FUN_00887410();
    }
    SpellMtxIndy turn;
    FUN_008841e0(&turn, (SpellMtxIndy *)&vumtx_identity);
    u32 count = points.Count();
    f32 whole = Hold() * hold_scale;
    unk1da = (u16)(count * time / whole);
    unk1da = unk1da < points.Count() ? unk1da : points.Count();
    i32 index = 0;
    for (SpellPointIndy *point = points.first; point != NULL; point = point->next, index++) {
        if (index >= unk1da) {
            continue;
        }
        f32 since = time - FUN_00883a40(index);
        f32 part = since / FUN_008839b0();
        if (part < 0.0f) {
            SpellVecIndy place;
            place.x = point->shown.rows[3].x;
            place.y = point->shown.rows[3].y;
            place.z = point->shown.rows[3].z;
            nuvec_s middle = *(nuvec_s *)&unk120;
            SpellVecIndy away;
            away.x = place.x - middle.x;
            away.y = place.y - middle.y;
            away.z = place.z - middle.z;
            f32 high = unk190;
            f32 low = unk194;
            f32 wave = NuSinApprox((i32)((index * 360.0 / points.Count() + time * 180.0) * 65536.0 / 360.0));
            f32 swing = (high - low) * 0.5;
            f32 half = (high + low) * 0.5;
            f32 height = SeekValF(away.y, wave * swing + half, passed * 80.0);
            SpellVecIndy flat = away;
            flat.y = 0.0f;
            f32 distance = NuFsqrt(flat.x * flat.x + 0.0f * 0.0f + flat.z * flat.z);
            NuVecNorm((nuvec_s *)&flat, (nuvec_s *)&flat);
            flat.w = 1.0f;
            f32 rate = passed * 100.0;
            distance = SeekValF(distance, (unk198 - unk19c) * height / unk190 + unk19c, rate);
            f32 wide = (unk198 - unk19c) * height / unk190 + unk19c;
            i32 angle = (i32)(passed * 81920.0 / wide / wide + 0.5);
            FUN_00884380(&turn, angle);
            SpellVecIndy turned;
            NuVecMtxTransform((nuvec_s *)&turned, (nuvec_s *)&flat, (numtx_s *)&turn);
            flat.x = turned.x;
            flat.y = turned.y;
            flat.z = turned.z;
            SpellVecIndy up;
            up.x = g_unk00eb4800.x * height;
            up.y = g_unk00eb4800.y * height;
            up.z = g_unk00eb4800.z * height;
            SpellVecIndy side;
            side.x = turned.x * distance;
            side.y = turned.y * distance;
            side.z = turned.z * distance;
            SpellVecIndy sum;
            sum.x = side.x + middle.x;
            sum.y = side.y + middle.y;
            sum.z = side.z + middle.z;
            SpellVecIndy target;
            target.x = sum.x + up.x;
            target.y = sum.y + up.y;
            target.z = sum.z + up.z;
            SpellVecIndy step_;
            step_.x = target.x - place.x;
            step_.y = target.y - place.y;
            step_.z = target.z - place.z;
            f32 per_second = 1.0f / passed;
            SpellVecIndy velocity;
            velocity.x = step_.x * per_second;
            velocity.y = step_.y * per_second;
            velocity.z = step_.z * per_second;
            point->velocity = velocity;
            nuvec_s level;
            level.x = point->velocity.x;
            level.z = point->velocity.z;
            f32 fast = NuFsqrt(level.x * level.x + 0.0f * 0.0f + level.z * level.z);
            i32 face = (i16)(0x4000 - FUN_00883ef0(level.x / fast));
            i32 yaw = (level.z < 0.0f ? -1 : 1) * face + 0x8000;
            SpellMtxIndy facing;
            CopyMtx(&facing, (SpellMtxIndy *)&vumtx_identity);
            FUN_00884380(&facing, yaw);
            facing.rows[3].x = target.x;
            facing.rows[3].y = target.y;
            facing.rows[3].z = target.z;
            facing.rows[3].w = 1.0f;
            *(numtx_s *)&point->from = *(numtx_s *)&facing;
            FUN_008841e0(&point->shown, &point->from);
        } else if (part > 0.0f && part < 1.0f) {
            SpellVecIndy before;
            before.x = point->shown.rows[3].x;
            before.y = point->shown.rows[3].y;
            before.z = point->shown.rows[3].z;
            numtx_s target;
            if (flags & 0x20) {
                SpellMtxIndy moved;
                FUN_008843f0(&moved, &point->to, &unk140);
                target = *(numtx_s *)&moved;
            } else {
                target = *(numtx_s *)&point->to;
            }
            FUN_008850d0(&point->shown, &point->from, (SpellMtxIndy *)&target, part);
            SpellVecIndy move;
            move.x = point->shown.rows[3].x - before.x;
            move.y = point->shown.rows[3].y - before.y;
            move.z = point->shown.rows[3].z - before.z;
            f32 per_second = 1.0f / passed;
            SpellVecIndy velocity;
            velocity.x = move.x * per_second;
            velocity.y = move.y * per_second;
            velocity.z = move.z * per_second;
            point->velocity = velocity;
        } else {
            if (index == step) {
                SpellVecIndy place = point->shown.rows[3];
                GameAudio_PlaySfx(0x50, (nuvec_s *)&place, 0, 0);
                point->velocity = ORIGIN;
                step++;
                GameAudio_PlaySfxAndSetVolume(0x100, (nuvec_s *)&point->shown.rows[3], 1.0f);
            }
            FUN_008841e0(&point->shown, &point->to);
            if (flags & 0x20) {
                FUN_008843f0(&point->shown, &point->shown, &unk140);
            }
        }
    }
}

struct SpellFileIndy {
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

void FUN_007dd5c0(void *data, i32 size); // these write to the file of the level editor
void FUN_007dd5e0(f32 value);
void FUN_007dd640(u16 value);
void FUN_007dd680(i8 value);
void FUN_007dd6c0(nuvec_s *value);
void FUN_00961800(GameAnimSetIndy *set, i32 unk, i32 version);

i32 GizmoSpellIt::FUN_00883490(i32 unk) {
    void *&hint = *(void **)padd8;
    i32 has_name = 0;
    if (hint != NULL) {
        has_name = 1;
    }
    FUN_007dd6c0((nuvec_s *)&use_position);
    FUN_007dd6c0((nuvec_s *)&unk100);
    FUN_007dd6c0((nuvec_s *)&unk110);
    FUN_007dd6c0((nuvec_s *)&unk120);
    FUN_007dd6c0((nuvec_s *)&unk130);
    GameAnimSetIndy *set = anim_set;
    FUN_00961800(set, 0, (*(SpellFileIndy **)((u8 *)this + 0x14))->Version());
    FUN_007dd5e0(unk188);
    FUN_007dd640(studs);
    FUN_007dd680(unk1d5);
    FUN_007dd5e0(unk1b8);
    FUN_007dd5e0(unk1b4);
    FUN_007dd5e0(unk190);
    FUN_007dd5e0(unk194);
    FUN_007dd5e0(unk198);
    FUN_007dd5e0(unk19c);
    FUN_007dd5e0(range);
    FUN_007dd5e0(unk1a4);
    FUN_007dd5e0(cast_time);
    FUN_007dd5e0(hold_part);
    FUN_007dd5e0(hold_scale);
    FUN_007dd680((i8)has_hold);
    FUN_007dd640(unk1be);
    FUN_007dd640(unk1c0);
    FUN_007dd6c0(&unk1c4);
    FUN_007dd5e0(unk1d0);
    FUN_007dd640(flags);
    FUN_007dd640(unkdc);
    FUN_007dd680(has_name);
    if (has_name > 0) {
        FUN_007dd5c0((u8 *)hint + 0x1c, 0x10);
    }
    return 1;
}

// What a new one looks like.
void GizmoSpellIt::FUN_008847b0(WORLDINFO_s *world) {
    nuvec_s place = position;
    unk130.x = place.x;
    unk130.y = place.y;
    unk130.z = place.z;
    unk130.w = 1.0f;
    unk120 = unk130;
    unk110 = unk120;
    unk100 = unk110;
    studs = 1000;
    flags = 0xf8;
    unk188 = 1.0f;
    unk1d5 = 100;
    unk1b8 = 1.0f;
    has_hold = 1;
    overlap = 0.0f;
    u8 *level = *(u8 **)((u8 *)world + 0x134);
    if (level != NULL && (level[0xc0] & 1) != 0) {
        unk1d0 = 12.0f;
    } else {
        unk1d0 = 1.75f;
    }
    complete = 0;
    unk190 = 1.3f;
    unk194 = 0.7f;
    unk198 = 0.5f;
    unk19c = 0.01f;
    range = 0.5f;
    unk1a4 = 0.7f;
    cast_time = 10.0f;
    hold_part = 0.4f;
    hold_scale = 0.8f;
}

struct SpellLinkIndy {
    i32 FUN_009c0130();
};

struct SpellTimerIndy {
    void FUN_00961d70(WORLDINFO_s *world, i32 unk);
};

// Puts the pattern where the level says that it belongs.
void GizmoSpellIt::FUN_00888d50(WORLDINFO_s *world) {
    time = 0.0f;
    cancelled = 0;
    if (anim_set != NULL && *(i32 *)((u8 *)anim_set + 0x1c) != 0) {
        if (flags & 8) {
            f32 y = from_centre.y;
            f32 z = from_centre.z;
            unk100.x = from_centre.x;
            unk100.y = y;
            unk100.z = z;
            unk100.w = 1.0f;
        }
        if (flags & 0x10) {
            f32 y = to_centre.y;
            f32 z = to_centre.z;
            unk110.x = to_centre.x;
            unk110.y = y;
            unk110.z = z;
            unk110.w = 1.0f;
        }
        SpellVecIndy from_move;
        from_move.x = unk100.x - from_centre.x;
        from_move.y = unk100.y - from_centre.y;
        from_move.z = unk100.z - from_centre.z;
        SpellVecIndy to_move;
        to_move.x = unk110.x - to_centre.x;
        to_move.y = unk110.y - to_centre.y;
        to_move.z = unk110.z - to_centre.z;
        for (SpellPointIndy *point = points.first; point != NULL; point = point->next) {
            FUN_008841e0(&point->from, &point->start);
            if ((flags & 8) == 0) {
                SpellVecIndy place;
                place.x = point->from.rows[3].x + from_move.x;
                place.y = point->from.rows[3].y + from_move.y;
                place.z = point->from.rows[3].z + from_move.z;
                point->from.rows[3] = place;
                point->from.rows[3].w = 1.0f;
            }
            FUN_008841e0(&point->to, &point->end);
            if ((flags & 0x10) == 0) {
                SpellVecIndy place;
                place.x = point->to.rows[3].x + to_move.x;
                place.y = point->to.rows[3].y + to_move.y;
                place.z = point->to.rows[3].z + to_move.z;
                point->to.rows[3] = place;
                point->to.rows[3].w = 1.0f;
            }
        }
    }
    if (flags & 2) {
        unk120 = unk110;
    }
    if ((flags & 0x20) == 0) {
        SpellVecIndy up;
        up.x = g_unk00eb4800.x * 0.3499999940395355;
        up.y = g_unk00eb4800.y * 0.3499999940395355;
        up.z = g_unk00eb4800.z * 0.3499999940395355;
        SpellVecIndy place;
        place.x = unk110.x + up.x;
        place.y = unk110.y + up.y;
        place.z = unk110.z + up.z;
        unk130 = place;
    }
    FUN_00886b00();
    if (state != 3 && visible && GetTimer() != NULL && ((SpellLinkIndy *)((u8 *)GetTimer() + 0x10))->FUN_009c0130() == 0) {
        ((SpellTimerIndy *)GetTimer())->FUN_00961d70(world, 0);
        FUN_00884f50();
    }
}

i32 FUN_008860e0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    nuvec_s place = object->head;
    GizmoSpellIt *gizmo = (GizmoSpellIt *)object->context_object;
    if (gizmo != NULL && gizmo->anim_set != NULL && gizmo->points.Count() != 0) {
        ((GizmoSpellIt *)object->context_object)->points.Count();
    }
    *(f32 *)((u8 *)object + 0x1d44) = (place.x - object->head.x) * 3.0;
    *(f32 *)((u8 *)object + 0x1d4c) = (place.z - object->head.z) * 3.0;
    return 1;
}
