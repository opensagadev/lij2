// gameapi/, file unknown: light beams turned with mirrors (GizmoLightBeam).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmobase_unk.h"
#include "itemobj_unk.h"
#include <string.h>

#define OBJ(o) ((ItemObjIndy *)(o))

struct GAMECAMERA_s;

void AddSfxIdUnique007846e0(i32 id, i32 *ids, i32 *count, i32 max);
void GameCam_Blend(GAMECAMERA_s *camera, f32 time, f32 blend, i32 unk);
extern i32 g_unk00ec6ffc; // the context LightBeam

extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern nuvec_s v000;
extern i32 obstacle_gizmotype_id;
extern i32 g_unk00ecfa78; // the gizmo type
extern i32 g_unk00962144;
void *FUN_007ddc00(void *gizmos, i32 type);
#define GIZMOS(world) (*(void **)((u8 *)(world) + 0x354))

struct LightPartKindIndy {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetVisible(i32 on); // 0x1c

    u8 pad04[0x24 - 0x4];
    u8 unk24[0x31 - 0x24];
    u8 owned : 1; // 0x31:0
};

struct SpecialIndy {
    void FUN_00807b70(void *matrix);
};

struct LightBeamPartIndy {
    virtual void Delete(i32 unk);

    u8 pad04[0x18 - 0x4];
    LightPartKindIndy *kind; // 0x18

    void Place(numtx_s *matrix) {
        ((SpecialIndy *)this)->FUN_00807b70(matrix);
    }
};

struct GizmoLightBeam;

// One stretch of light between two mirrors.
struct LightRayIndy { // size 0x30
    nuvec_s from;
    nuvec_s to;               // 0x0c
    f32 width;                // 0x18
    GizmoLightBeam *previous; // 0x1c
    GizmoLightBeam *owner;    // 0x20
    u8 dirty : 1;             // 0x24:0
    u8 end : 3;               // 0x24:1, what it hits: 1 the next mirror
    u8 colour : 3;            // 0x24:4
    u8 unk24_7 : 1;
    f32 bright;           // 0x28
    GizmoLightBeam *next; // 0x2c

    void FUN_008e4950(nuvec_s *position);
    nuvec_s *FUN_008e4970();
    void FUN_008e4980(nuvec_s *position);
    nuvec_s *FUN_008e49a0();
    void FUN_008e49b0(u8 value);
    u8 FUN_008e49d0();
    void FUN_008e49e0(GizmoLightBeam *next);
    GizmoLightBeam *FUN_008e49f0();
    void FUN_008e4a00(u8 value);
    u8 FUN_008e4a20();
    void FUN_008e4a30(f32 value);
    f32 FUN_008e4a40();
    void FUN_008e4a50(f32 value);
    f32 FUN_008e4a60();
    void FUN_008e5880(GizmoLightBeam *next);
    void FUN_008e5890(GizmoLightBeam *next);
    void FUN_008e58a0(f32 value);

    // What the light hits is further away or nearer now.
    void Restart(f32 length) {
        if (colour == 2) {
            if (bright > length) {
                colour = 3;
            }
        } else if (colour == 3) {
            if (length > width) {
                bright = width;
                colour = 2;
            }
        }
    }
};

struct GizmoLightBeam : GizmoIndy { // size 0x154
    u8 pad70[0xc8 - 0x70];
    nuvec_s direction; // 0xc8
    nuvec_s source;    // 0xd4
    nuvec_s ground;    // 0xe0
    f32 unkec;         // 0xec
    f32 unkf0;         // 0xf0
    f32 unkf4;         // 0xf4
    f32 radius;        // 0xf8
    f32 unkfc;         // 0xfc, counts down
    u16 tilt_x;        // 0x100
    u16 tilt_y;        // 0x102
    u16 ground_z;      // 0x104
    u16 ground_x;      // 0x106
    f32 unk108;
    u16 kind : 2;    // 0x10c:0, 0 a source, 1 a receiver, 2 a mirror on a staff
    u16 unk10c : 1;  // 0x10c:2
    u16 unk10c3 : 1; // 0x10c:3
    u16 unk10c4 : 1;
    u16 unk10c5 : 1;
    u16 unk10c6 : 1;
    u16 unk10c7 : 1;
    u16 unk10c8 : 1;
    u16 unk10c9 : 1;
    u16 unk10c10 : 1;
    u16 unk10c11 : 1;
    u16 unk10c12 : 1;
    u16 unk10c13 : 1;
    u16 in_use : 1; // 0x10c:14
    u16 unk10cf : 1;
    u8 pad10e[0x110 - 0x10e];
    LightRayIndy ray; // 0x110
    i16 angles[4];    // 0x140
    u8 ray_index : 6; // 0x148:0, the stretch that is looked at now
    u8 flat : 1;      // 0x148:6
    u8 unk148 : 1;
    u8 pad149[3];
    LightBeamPartIndy *part_a; // 0x14c
    LightBeamPartIndy *part_b; // 0x150

    i32 FUN_008e4ac0(i32 version);
    void FUN_008e4920(i32 on);
    u16 FUN_008e4940();
    void FUN_008e4c30();
    i32 FUN_008e4eb0(i32 on, i32 how);
    i32 FUN_008e4ef0(i32 output, i32 always);
    char *FUN_008e4f30(i32 output);
    i32 FUN_008e4f50();
    static void *FUN_008e57b0();
    void FUN_008e7f30();
    void FUN_008e8180(i32 on);
    void FUN_008e8210(i32 on);
    void FUN_008e9720(WORLDINFO_s *world);
    i32 FUN_008e9ac0(WORLDINFO_s *world, i32 version);
    void FUN_008e9e70(WORLDINFO_s *world);
};

struct GizmoLightBeamManager : GizmoManagerIndy {
    void *materials[3]; // 0x40
    void *burning;      // 0x4c, what the light burns now
    f32 burn_time;      // 0x50

    static void *FUN_008e57f0();
    void *FUN_008e4910();
    void FUN_008e4a70(WORLDINFO_s *world, i32 *ids, i32 *count, i32 max);
    i32 FUN_008e5840();
    void FUN_008e6370(GizmoLightBeam *gizmo);
    GizmoLightBeam *FUN_008e4c90(WORLDINFO_s *world, GizmoLightBeam *from, char *name, i32 a, i32 index, i32 b, i32 c);
    void FUN_008e6ae0(GizmoLightBeam *gizmo);
    void FUN_008e6e80(WORLDINFO_s *world, GizmoLightBeam *gizmo);
    GizmoSaveIndy *FUN_008e7bf0(i32 unk);
    void FUN_008e7c90(i32 unk, GizmoSaveIndy *save);
    void FUN_008e7d10(WORLDINFO_s *world, GizmoSaveIndy *save);
    void FUN_008e7db0(WORLDINFO_s *world, i32 unk);
    GizmoLightBeam *FUN_008e83e0(nuvec_s *position, i32 usable, f32 *distance);
    i32 FUN_008e8670(GizmoLightBeam *gizmo);
    void FUN_008e9840(WORLDINFO_s *world, i32 unk);
};

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);

void GizmoLightBeamManager::FUN_008e4a70(WORLDINFO_s *world, i32 *ids, i32 *count, i32 max) {
    if (Links()->FUN_005f07d0() > 0) {
        AddSfxIdUnique007846e0(0x102, ids, count, max);
        AddSfxIdUnique007846e0(0x103, ids, count, max);
        AddSfxIdUnique007846e0(0x104, ids, count, max);
    }
}

// Lets go of the mirror.
void FUN_008e4e30(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (g_unk00ec6ffc != -1 && object->context == g_unk00ec6ffc) {
        if (object->context_object != NULL) {
            ((GizmoLightBeam *)object->context_object)->in_use = 0;
            ((GizmoLightBeam *)object->context_object)->ray.dirty = 1;
        }
        FUN_007afbd0(&object->cursor, -1);
        ((u8 *)object)[0x870] &= ~1;
        GameCam_Blend(NULL, 0.75f, 0.0f, 1);
    }
}

i32 GizmoLightBeam::FUN_008e4eb0(i32 on, i32 how) {
    if (how & 1) {
        if (visible) {
            return on;
        }
        return on == 0;
    }
    visible = on == 0;
    return 1;
}

i32 GizmoLightBeam::FUN_008e4ef0(i32 output, i32 always) {
    if (((visible && active) || always) && output == 0 && in_use) {
        return 1;
    }
    return 0;
}

char *GizmoLightBeam::FUN_008e4f30(i32 output) {
    if (kind == 0) {
        return NULL;
    }
    return output == 0 ? (char *)"Got Beam" : NULL;
}

i32 GizmoLightBeam::FUN_008e4f50() {
    return kind != 0;
}

i32 GizmoLightBeamManager::FUN_008e5840() {
    return 14;
}

GizmoSaveIndy *GizmoLightBeamManager::FUN_008e7bf0(i32 unk) {
    GizmoSaveIndy *save = NULL;
    if (Links()->FUN_005f07d0()) {
        save = new GizmoSaveIndy(2);
        if (save != NULL) {
            save->lists[0]->FUN_007de0a0(Links()->FUN_005f07d0());
            save->lists[1]->FUN_007de0a0(Links()->FUN_005f07d0());
        }
    }
    return save;
}

void GizmoLightBeamManager::FUN_008e7c90(i32 unk, GizmoSaveIndy *save) {
    if (save == NULL) {
        return;
    }
    save->lists[0]->FUN_007de0f0(1);
    save->lists[1]->FUN_007de0f0(1);
    i32 index = 0;
    for (GizmoLightBeam *gizmo = (GizmoLightBeam *)First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next(), index++) {
        save->lists[0]->FUN_007de130(index, gizmo->visible);
        save->lists[1]->FUN_007de130(index, gizmo->active);
    }
}

void GizmoLightBeamManager::FUN_008e7d10(WORLDINFO_s *world, GizmoSaveIndy *save) {
    i32 index = 0;
    for (GizmoLightBeam *gizmo = (GizmoLightBeam *)First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next(), index++) {
        gizmo->Reset(world);
        if (save != NULL) {
            gizmo->visible = save->lists[0]->FUN_007de170(index);
            gizmo->active = save->lists[1]->FUN_007de170(index);
            if (!gizmo->active && !gizmo->unk10c) {
                gizmo->SetActive(0);
            }
        }
    }
}

void GizmoLightBeam::FUN_008e9e70(WORLDINFO_s *world) {
    FUN_008e9720(world);
    unkfc = 0.0f;
    unk108 = 0.0f;
    angles[0] = 0;
    angles[1] = 0;
    angles[2] = 0;
    angles[3] = 0;
    active = 1;
    SetActive(1);
    visible = 0;
    SetVisible(1);
}

void *GizmoLightBeamManager::FUN_008e4910() {
    return materials[1];
}

void GizmoLightBeam::FUN_008e4920(i32 on) {
    in_use = on;
}

u16 GizmoLightBeam::FUN_008e4940() {
    return in_use;
}

void LightRayIndy::FUN_008e4950(nuvec_s *position) {
    from = *position;
}

nuvec_s *LightRayIndy::FUN_008e4970() {
    return &from;
}

void LightRayIndy::FUN_008e4980(nuvec_s *position) {
    to = *position;
}

nuvec_s *LightRayIndy::FUN_008e49a0() {
    return &to;
}

void LightRayIndy::FUN_008e49b0(u8 value) {
    end = value;
}

u8 LightRayIndy::FUN_008e49d0() {
    return end;
}

void LightRayIndy::FUN_008e49e0(GizmoLightBeam *beam) {
    next = beam;
}

GizmoLightBeam *LightRayIndy::FUN_008e49f0() {
    return next;
}

void LightRayIndy::FUN_008e4a00(u8 value) {
    colour = value;
}

u8 LightRayIndy::FUN_008e4a20() {
    return colour;
}

void LightRayIndy::FUN_008e4a30(f32 value) {
    bright = value;
}

f32 LightRayIndy::FUN_008e4a40() {
    return bright;
}

void LightRayIndy::FUN_008e4a50(f32 value) {
    bright = value;
}

f32 LightRayIndy::FUN_008e4a60() {
    return bright;
}

void LightRayIndy::FUN_008e5880(GizmoLightBeam *beam) {
    next = beam;
}

void LightRayIndy::FUN_008e5890(GizmoLightBeam *beam) {
    next = beam;
}

void LightRayIndy::FUN_008e58a0(f32 value) {
    width = value;
}

void FUN_007dd5e0(f32 value); // writes to the file of the level editor
void FUN_007dd660(u16 value);
i32 FUN_007dd7d0(char *name);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" i8 EdFileReadChar(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 GizmoLightBeam::FUN_008e4ac0(i32 version) {
    FUN_007dd660(*(u16 *)((u8 *)this + 0x48));
    FUN_007dd660(yaw);
    FUN_007dd660(*(u16 *)((u8 *)this + 0x4c));
    FUN_007dd660(tilt_x);
    FUN_007dd660(tilt_y);
    FUN_007dd660(ground_z);
    FUN_007dd660(ground_x);
    FUN_007dd5e0(unkec);
    FUN_007dd5e0(unkf0);
    FUN_007dd5e0(unkf4);
    FUN_007dd5e0(radius);
    u16 flags = kind;
    if (unk10c) {
        flags |= 4;
    }
    if (unk10c3) {
        flags |= 8;
    }
    if (unk10c4) {
        flags |= 0x10;
    }
    if (unk10c5) {
        flags |= 0x20;
    }
    if (unk10c6) {
        flags |= 0x40;
    }
    if (unk10c7) {
        flags |= 0x80;
    }
    if (unk10c9) {
        flags |= 0x100;
    }
    if (unk10c10) {
        flags |= 0x200;
    }
    if (unk10c11) {
        flags |= 0x400;
    }
    if (unk10c12) {
        flags |= 0x800;
    }
    if (unk10c13) {
        flags |= 0x1000;
    }
    if (unk10c8) {
        flags |= 0x2000;
    }
    FUN_007dd660(flags);
    return 1;
}

void FUN_008e4c00(i32 unk, GizmoSaveIndy *save) {
    if (save != NULL) {
        save->lists[0]->FUN_007de0f0(1);
        save->lists[1]->FUN_007de0f0(1);
    }
}

// Goes out slowly.
void GizmoLightBeam::FUN_008e4c30() {
    if (unkfc > 0.0f) {
        unkfc -= FRAMETIME * 4.0;
        if (unkfc <= 0.0f) {
            visible = 0;
            in_use = 0;
            ray.previous = NULL;
        }
    }
}

void *GizmoLightBeam::FUN_008e57b0() {
    return g_unk00f125e4->FUN_00a32530(0x154, 4, 0);
}

void FUN_008e57d0(void *memory) {
    g_unk00f125e4->Free(memory, 0x154, 0);
}

void *GizmoLightBeamManager::FUN_008e57f0() {
    return g_unk00f125e4->FUN_00a32530(0x54, 4, 0);
}

void FUN_008e5810(void *memory) {
    g_unk00f125e4->Free(memory, 0x54, 0);
}

void FUN_007ddc50(numtx_s *matrix, i32 x, i32 y, i32 z);

struct MagicParentIndy {
    void FUN_007e1cd0(numtx_s *matrix, nuvec_s *position, i32 unk);
};

static __declspec(noinline) void FUN_008e58c0(numtx_s *matrix, GizmoLightBeam *gizmo, numtx_s *copy) {
    FUN_007ddc50(matrix, *(u16 *)((u8 *)gizmo + 0x48), gizmo->yaw, *(u16 *)((u8 *)gizmo + 0x4c));
    if (copy != NULL) {
        *copy = *matrix;
        if (gizmo->managed != NULL && gizmo->managed->unk1f) {
            ((MagicParentIndy *)gizmo)->FUN_007e1cd0(copy, NULL, 1);
        }
    }
}

static __declspec(noinline) void FUN_008e5920(numtx_s *matrix, GizmoLightBeam *gizmo, numtx_s *base) {
    NuMtxSetRotationY(matrix, gizmo->tilt_y);
    NuMtxRotateX(matrix, gizmo->tilt_x);
    NuMtxMulVU0(matrix, matrix, base);
    if (gizmo->managed != NULL && gizmo->managed->unk1f) {
        ((MagicParentIndy *)gizmo)->FUN_007e1cd0(matrix, &gizmo->position, 1);
    }
}

void FUN_00623f10(nuvec_s *out, nuvec_s *in, numtx_s *matrix);
void NuVecScale(nuvec_s *out, nuvec_s *in, f32 scale);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern const f32 g_unk00d13428; // 0.1
extern const f32 g_unk00d1342c; // 0.07

// Points a source of light.
static __declspec(noinline) void FUN_008e5970(GizmoLightBeam *gizmo, i32 move) {
    if (gizmo == NULL || gizmo->kind != 0) {
        return;
    }
    numtx_s matrix;
    numtx_s place;
    numtx_s base;
    FUN_008e58c0(&base, gizmo, move ? &place : NULL);
    FUN_008e5920(&matrix, gizmo, &base);
    gizmo->direction.x = 0.0f;
    gizmo->direction.y = 0.0f;
    gizmo->direction.z = -1.0f;
    FUN_00623f10(&gizmo->direction, &gizmo->direction, &matrix);
    NuVecScale(&gizmo->source, &gizmo->direction, g_unk00d13428);
    NuVecAdd(&gizmo->source, &gizmo->source, &gizmo->position);
    if (move && gizmo->part_a != NULL) {
        NuMtxTranslate(&place, &gizmo->position);
        gizmo->part_a->Place(&place);
    }
    gizmo->ground.x = 0.0f;
    gizmo->ground.y = 0.0f;
    gizmo->ground.z = 1.0f;
    if (gizmo->unk10c12) {
        FUN_007ddc50(&matrix, gizmo->ground_z, gizmo->ground_x, 0);
        FUN_00623f10(&gizmo->ground, &gizmo->ground, &matrix);
    }
}

// Points a receiver.
static __declspec(noinline) void FUN_008e5aa0(GizmoLightBeam *gizmo, i32 move) {
    if (gizmo == NULL || gizmo->kind != 1) {
        return;
    }
    numtx_s matrix;
    numtx_s place;
    numtx_s base;
    FUN_008e58c0(&base, gizmo, move ? &place : NULL);
    FUN_008e5920(&matrix, gizmo, &base);
    gizmo->direction.x = 0.0f;
    gizmo->direction.y = 0.0f;
    gizmo->direction.z = -1.0f;
    FUN_00623f10(&gizmo->direction, &gizmo->direction, &matrix);
    NuVecScale(&gizmo->source, &gizmo->direction, g_unk00d1342c);
    NuVecAdd(&gizmo->source, &gizmo->source, &gizmo->position);
    if (move) {
        if (gizmo->part_a != NULL) {
            NuMtxTranslate(&place, &gizmo->position);
            gizmo->part_a->Place(&place);
        }
        if (gizmo->part_b != NULL) {
            NuMtxTranslate(&matrix, &gizmo->position);
            gizmo->part_b->Place(&matrix);
        }
    }
    gizmo->ground.x = 0.0f;
    gizmo->ground.y = 0.0f;
    gizmo->ground.z = 1.0f;
    if (gizmo->unk10c12) {
        FUN_007ddc50(&matrix, gizmo->ground_z, gizmo->ground_x, 0);
        FUN_00623f10(&gizmo->ground, &gizmo->ground, &matrix);
    }
}

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 height, i32 unk);
void FindAnglesZX(nuvec_s *normal, u16 *z, u16 *x);
extern nuvec_s g_unk01084150;
extern "C" void NuVecRotateY(nuvec_s *out, nuvec_s *in, i32 angle);

// Puts a spot for the staff on the ground.
static __declspec(noinline) void FUN_008e5c00(GizmoLightBeam *gizmo) {
    if (gizmo == NULL || gizmo->kind != 2) {
        return;
    }
    gizmo->ground = gizmo->position;
    f32 height = GameShadow(NULL, &gizmo->ground, 0.2f, -1);
    gizmo->ground.y = height;
    if (height != 2000000.0) {
        gizmo->source = gizmo->ground;
        f32 up = gizmo->source.y + (f64)0.26f;
        gizmo->source.y = up;
        if (!gizmo->unk10c13) {
            gizmo->source.y = up + (f64)0.16f;
        }
        gizmo->ground.y = height + (f64)0.005f;
        FindAnglesZX(&g_unk01084150, &gizmo->ground_z, &gizmo->ground_x);
    }
    if (!gizmo->in_use) {
        gizmo->direction.y = 0.0f;
        gizmo->direction.x = 0.0f;
        gizmo->direction.z = -1.0f;
        NuVecRotateY(&gizmo->direction, &gizmo->direction, gizmo->yaw);
    }
}

struct ObstacleLinkIndy {
    u8 pad00[4];
    ObstacleLinkIndy *next; // 0x04
    u8 pad08[0x18 - 0x8];
    struct ObstacleHitIndy *hit; // 0x18
};

struct ObstacleHitIndy {
    u8 pad00[4];
    i32 id; // 0x04
};

struct ObstacleSetIndy {
    u8 pad00[0x1c];
    ObstacleLinkIndy *first; // 0x1c
};

struct GizmoObstacleIndy : GizmoIndy {
    u8 pad70[0xa0 - 0x70];
    ObstacleSetIndy *set; // 0xa0
    u8 pada4[0x118 - 0xa4];
    u32 flags118; // 0x118
    u8 pad11c[0x170 - 0x11c];
    u32 flags170; // 0x170
};

// Whether a mirror is in the level.
i32 FUN_008e6820(void) {
    GizmoManagerIndy *manager = (GizmoManagerIndy *)FUN_007ddc00(GIZMOS(WORLD), obstacle_gizmotype_id);
    if (manager != NULL) {
        for (GizmoObstacleIndy *gizmo = (GizmoObstacleIndy *)manager->First(); gizmo != NULL; gizmo = (GizmoObstacleIndy *)gizmo->Next()) {
            if (gizmo->active && gizmo->visible && (gizmo->flags170 & 9) == 0 && (gizmo->flags170 & 0x400) != 0 &&
                (gizmo->flags118 & 0x400000) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// The mirror that a ray hit.
static __declspec(noinline) GizmoObstacleIndy *FUN_008e6890(i32 id) {
    if (id != -1 && WORLD != NULL) {
        GizmoManagerIndy *manager = (GizmoManagerIndy *)FUN_007ddc00(GIZMOS(WORLD), obstacle_gizmotype_id);
        if (manager != NULL) {
            for (GizmoObstacleIndy *gizmo = (GizmoObstacleIndy *)manager->First(); gizmo != NULL;
                 gizmo = (GizmoObstacleIndy *)gizmo->Next()) {
                if (gizmo->active && gizmo->visible && (gizmo->flags170 & 9) == 0 && (gizmo->flags170 & 0x400) != 0 && gizmo->set != NULL &&
                    (gizmo->flags118 & 0x400000) != 0) {
                    for (ObstacleLinkIndy *link = gizmo->set->first; link != NULL; link = link->next) {
                        if (link->hit->id == id) {
                            return gizmo;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

// Every light has to be traced again.
void FUN_008e6930(void) {
    if (WORLD != NULL) {
        GizmoLightBeamManager *manager = (GizmoLightBeamManager *)FUN_007ddc00(GIZMOS(WORLD), g_unk00ecfa78);
        if (manager != NULL) {
            for (GizmoLightBeam *gizmo = (GizmoLightBeam *)manager->First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next()) {
                if (gizmo->kind == 0 || gizmo->kind == 2) {
                    gizmo->ray.dirty = 1;
                }
            }
        }
    }
}

static f32 FUN_008e4f90(f32 value) {
    return value >= 0.0f ? value : -value;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecMagSqr(nuvec_s *a);

// The nearest free spot for a character with the staff.
GizmoLightBeam *FUN_008e6990(GameObject_s *object) {
    if (g_unk00962144 != 0 && (PlayerItems_GetAllCarriedItemFlags(object) & 0x100000) == 0) {
        return NULL;
    }
    if (WORLD == NULL) {
        return NULL;
    }
    GizmoLightBeam *found = NULL;
    GizmoLightBeamManager *manager = (GizmoLightBeamManager *)FUN_007ddc00(GIZMOS(WORLD), g_unk00ecfa78);
    if (manager != NULL) {
        f32 best = 1000000000.0f;
        for (GizmoLightBeam *gizmo = (GizmoLightBeam *)manager->First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next()) {
            if (gizmo->kind != 2 || !gizmo->visible || !gizmo->active || gizmo->in_use) {
                continue;
            }
            if (FUN_008e4f90(gizmo->ground.y - OBJ(object)->head.y) > 0.2) {
                continue;
            }
            nuvec_s delta;
            NuVecSub(&delta, &OBJ(object)->centre, &gizmo->ground);
            f32 distance = NuVecMagSqr(&delta);
            if (distance < best) {
                f32 reach = gizmo->radius * 0.4;
                reach *= reach;
                if (distance < reach) {
                    best = distance;
                    found = gizmo;
                }
            }
        }
    }
    return found;
}

extern i32 g_unk00ecfa7c;
extern i32 g_unk00ec84a0;
extern i32 g_unk01059bc0;
struct nuhspecial_s;
void FUN_0083bf80(i32 unk);
void FUN_0083bf90(void);
i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix, i32 unk);
void FUN_007c7470(WORLDINFO_s *world, nuvec_s *position, u16 z, u16 x, f32 alpha, f32 radius, i32 unk, i32 unk2);

struct LevelSpecialIndy { // size 0x14
    u8 pad00[0xc];
    u8 loaded; // 0x0c
    u8 pad0d[0x14 - 0xd];
};

#define SPECIALS(world) (*(LevelSpecialIndy **)((u8 *)(world) + 0x34c))

void GizmoLightBeamManager::FUN_008e7db0(WORLDINFO_s *world, i32 unk) {
    if (g_unk00ecfa7c == 0) {
        return;
    }
    LevelSpecialIndy *special = &SPECIALS(world)[g_unk00ec84a0];
    if (special->loaded == 0) {
        return;
    }
    FUN_0083bf80(0);
    for (GizmoLightBeam *gizmo = (GizmoLightBeam *)First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next()) {
        if ((*(u16 *)((u8 *)gizmo + 0x4e) & 0x40) != 0 || !gizmo->active) {
            continue;
        }
        if (!gizmo->unk10c) {
            if (gizmo->kind == 2) {
                if (gizmo->visible) {
                    FUN_007c7470(world, &gizmo->ground, gizmo->ground_z, gizmo->ground_x, 1.0f, gizmo->radius, -1, -1);
                }
            } else if (gizmo->kind == 0) {
                numtx_s matrix;
                numtx_s base;
                numtx_s place;
                FUN_008e58c0(&base, gizmo, &place);
                FUN_008e5920(&matrix, gizmo, &base);
                NuMtxTranslate(&place, &gizmo->position);
                NuMtxTranslate(&matrix, &gizmo->position);
                NuSpecialDrawAt((nuhspecial_s *)special, &matrix, 0);
            }
        }
        if (gizmo->visible && (gizmo->kind == 0 || gizmo->kind == 2) && g_unk01059bc0 != 1) {
            FUN_008e6370(gizmo);
        }
    }
    FUN_0083bf90();
}

void GizmoLightBeam::FUN_008e7f30() {
    if (kind == 0) {
        ray.dirty = 1;
        FUN_008e5970(this, 1);
    } else if (kind == 1) {
        FUN_008e5aa0(this, 1);
    } else if (kind == 2) {
        ray.dirty = 1;
        FUN_008e5c00(this);
    }
}

void GizmoLightBeam::FUN_008e8180(i32 on) {
    i32 before = active;
    active = on != 0;
    if (part_a != NULL) {
        part_a->kind->SetVisible(unk10c ? 0 : active);
    }
    if (part_b != NULL) {
        part_b->kind->SetVisible(unk10c ? 0 : active);
    }
    if (!before && visible) {
        FUN_008e6930();
    }
}

// Lets the light in or out.
void GizmoLightBeam::FUN_008e8210(i32 on) {
    i32 before = visible;
    visible = on != 0;
    if (active && visible) {
        if (!before || unkfc > 0.0f) {
            in_use = 0;
            unkfc = 0.0f;
            ray.previous = NULL;
            if (kind == 0) {
                ray.dirty = 1;
                in_use = 1;
                ray.FUN_008e4a00(0);
                if (!unk10c4) {
                    if (unkec > 0.0f) {
                        ray.colour = 1;
                        ray.bright = unkec;
                    } else if (unkf0 > 0.0f) {
                        ray.colour = 2;
                        ray.bright = 0.0f;
                    } else {
                        ray.colour = 3;
                    }
                }
                FUN_008e5970(this, 1);
            } else if (kind == 1) {
                FUN_008e5aa0(this, 1);
            } else if (kind == 2) {
                ray.dirty = 1;
                ray.colour = 0;
                FUN_008e5c00(this);
            }
            FUN_008e6930();
            return;
        }
    }
    if (unk10c7 && active && before) {
        unkfc = 1.0f;
        visible = 1;
    } else {
        ray.previous = NULL;
        in_use = 0;
    }
}

GizmoLightBeam *GizmoLightBeamManager::FUN_008e83e0(nuvec_s *position, i32 usable, f32 *distance) {
    f32 best = 1000000000.0f;
    GizmoLightBeam *found = NULL;
    for (GizmoLightBeam *gizmo = (GizmoLightBeam *)First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next()) {
        f32 current;
        if (usable) {
            if (!gizmo->visible || !gizmo->active) {
                continue;
            }
            current = NuVecDistSqr(position, &gizmo->position, NULL);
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

struct LightTracerIndy {
    bool FUN_008e8480(GizmoLightBeam *gizmo, u8 end, GizmoLightBeam *next);
};

// Whether the light reaches something, over all the mirrors.
bool LightTracerIndy::FUN_008e8480(GizmoLightBeam *gizmo, u8 end, GizmoLightBeam *next) {
    LightRayIndy *ray = &gizmo->ray;
    while (ray != NULL) {
        if (ray->end == end && next == ray->next) {
            return true;
        }
        switch (ray->end) {
            case 1:
                ray = ray->next != NULL ? &ray->next->ray : NULL;
                break;
            default:
                ray = NULL;
                break;
        }
    }
    return false;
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
extern char *g_unk00ecfaac;
void FUN_008e84e0(void);

void FUN_008e8540(i32 type, GizmoTypeIndy *info) {
    *info = g_unk00ec77f0;
    info->name = g_unk00ecfaac;
    info->short_name = "";
    info->unk08 = 0;
    info->add = (void *)FUN_008e84e0;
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
    info->clear_save = (void *)FUN_008e4c00;
    info->unk68 = NULL;
    info->unk6c = NULL;
    info->unk70 = NULL;
    info->unk74 = NULL;
    info->unk78 = NULL;
    info->unk7c = NULL;
    info->unk80 = NULL;
    info->flags = 0x69c0;
    g_unk00ecfa78 = type;
}

// Pulls the character to the spot.
i32 FUN_008e85f0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if ((object->flags48 & 0x40000) == 0) {
        nuvec_s target = object->cursor;
        f32 speed = object->timer * 10.0 + 5.0;
        *(f32 *)((u8 *)object + 0x1d44) = (target.x - object->head.x) * speed;
        *(f32 *)((u8 *)object + 0x1d4c) = (target.z - object->head.z) * speed;
    }
    return 1;
}

extern i16 g_unk00ec7eb4;

struct LightObjIndy {
    u8 pad00[0x840];
    u16 turn;  // 0x840
    u16 front; // 0x842
    u16 tilt;  // 0x844
};

#define LIGHT(o) ((LightObjIndy *)(o))

// Puts the staff in its spot.
void FUN_008e8c60(GameObject_s *object_, GizmoLightBeam *gizmo) {
    ItemObjIndy *object = OBJ(object_);
    if (object == NULL || gizmo == NULL) {
        return;
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6ffc);
    object->context_object = gizmo;
    object->timer = 0.0f;
    object->animation = g_unk00ec7eb4;
    object->cursor = gizmo->ground;
    LIGHT(object)->turn = 0;
    LIGHT(object)->tilt = 0;
    u16 angle = gizmo->yaw + 0x8000;
    LIGHT(object)->front = angle;
    if ((object->flags48 & 0x40000) == 0) {
        object->angle = angle;
    }
    if (object->lock_timer <= 0.0f) {
        object->lock_timer = 1.0f;
    }
    object->aim_flags &= ~0x40;
    GameCam_Blend(NULL, 0.75f, 0.0f, 1);
    gizmo->in_use = 0;
    FUN_008e5c00(gizmo);
    gizmo->in_use = 1;
    gizmo->ray.dirty = 1;
    gizmo->ray.colour = 0;
    if (WORLD != NULL) {
        (*(GizmoLightBeamManager **)((u8 *)gizmo + 0x14))->FUN_008e6e80(WORLD, gizmo);
    }
}

// Turns the mirror on the staff to the side.
void FUN_008e8d70(GameObject_s *object_, i32 turn) {
    ItemObjIndy *object = OBJ(object_);
    GizmoLightBeam *gizmo = (GizmoLightBeam *)object->context_object;
    if (gizmo == NULL) {
        return;
    }
    LIGHT(object)->turn = turn;
    if ((object->flags48 & 0x40000) == 0) {
        object->angle = LIGHT(object)->front + turn + 0x4000;
    }
    gizmo->direction.x = 0.0f;
    gizmo->direction.y = NuCosApprox(LIGHT(object)->tilt);
    gizmo->direction.z = 1.0f;
    NuVecRotateY(&gizmo->direction, &gizmo->direction, LIGHT(object)->front + LIGHT(object)->turn);
    if (gizmo->ray.previous != NULL) {
        gizmo->ray.previous->ray.dirty = 1;
    }
}

// Turns it up and down.
void FUN_008e8e10(GameObject_s *object_, u16 tilt) {
    ItemObjIndy *object = OBJ(object_);
    GizmoLightBeam *gizmo = (GizmoLightBeam *)object->context_object;
    if (gizmo == NULL) {
        return;
    }
    LIGHT(object)->tilt = tilt;
    gizmo->direction.x = 0.0f;
    gizmo->direction.y = NuCosApprox(LIGHT(object)->tilt);
    gizmo->direction.z = 1.0f;
    NuVecRotateY(&gizmo->direction, &gizmo->direction, LIGHT(object)->front + LIGHT(object)->turn);
    if (gizmo->ray.previous != NULL) {
        gizmo->ray.previous->ray.dirty = 1;
    }
}

// The arc tangent.
static __declspec(noinline) f32 FUN_008e5010(f32 x) {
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
static __declspec(noinline) f32 FUN_008e52a0(f32 x, f32 z) {
    if (x == 0.0f) {
        return z >= 0.0f ? 0.0f : 3.1415927f;
    }
    f32 size = z >= 0.0f ? z : -z;
    f32 least = size - 1.1754943508222875e-38;
    f32 side = x >= 0.0f ? 1.5707964f : -1.5707964f;
    f32 ratio = x * z == 0.0f ? 0.0f : x / z;
    f32 angle = least >= 0.0f ? FUN_008e5010(ratio) : side;
    f32 other = x >= 0.0f ? angle + 3.1415927410125732 : angle - 3.1415927410125732;
    f32 result = z < 0.0f ? other : angle;
    return least >= 0.0f ? result : side;
}

// Turns it to a direction.
void FUN_008e8e90(GameObject_s *object_, nuvec_s *direction) {
    ItemObjIndy *object = OBJ(object_);
    GizmoLightBeam *gizmo = (GizmoLightBeam *)object->context_object;
    if (gizmo == NULL) {
        return;
    }
    gizmo->direction = *direction;
    if ((object->flags48 & 0x40000) == 0) {
        i16 back = (u16)(FUN_008e52a0(gizmo->direction.x, gizmo->direction.z) * -10430.378f);
    }
    if (gizmo->ray.previous != NULL) {
        gizmo->ray.previous->ray.dirty = 1;
    }
}

void FUN_008e8f40(GameObject_s *object_, u16 tilt, i32 turn) {
    ItemObjIndy *object = OBJ(object_);
    GizmoLightBeam *gizmo = (GizmoLightBeam *)object->context_object;
    if (gizmo == NULL) {
        return;
    }
    LIGHT(object)->tilt = tilt;
    LIGHT(object)->turn = turn;
    if ((object->flags48 & 0x40000) == 0) {
        object->angle = LIGHT(object)->front + turn + 0x4000;
    }
    gizmo->direction.x = 0.0f;
    gizmo->direction.y = NuCosApprox(LIGHT(object)->tilt);
    gizmo->direction.z = 1.0f;
    NuVecRotateY(&gizmo->direction, &gizmo->direction, LIGHT(object)->front + LIGHT(object)->turn);
    NuVecNorm(&gizmo->direction, &gizmo->direction);
    if (gizmo->ray.previous != NULL) {
        gizmo->ray.previous->ray.dirty = 1;
    }
}

i32 NuStrICmp(const char *a, const char *b);

struct StaffModelIndy {
    void FUN_007b0c60(numtx_s *matrix);
};

struct StaffItemIndy {
    u8 pad00[0xa8];
    char *type;            // 0xa8
    StaffModelIndy *model; // 0xac
};

// Holds the staff upright in its spot.
void FUN_008e8ff0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (g_unk00ec6ffc == -1 || object->context != g_unk00ec6ffc) {
        return;
    }
    GizmoLightBeam *gizmo = (GizmoLightBeam *)object->context_object;
    if (gizmo == NULL || gizmo->kind != 2) {
        return;
    }
    if ((object->flags1cf8 & 2) != 0 && object->current != NULL) {
        ((u8 *)object->current)[0x1d] |= 4;
    }
    if (object->current != NULL && NuStrICmp(((StaffItemIndy *)object->current->item)->type, "Staff") == 0 &&
        ((StaffItemIndy *)object->current->item)->model != NULL) {
        numtx_s matrix;
        NuMtxSetRotationY(&matrix, LIGHT(object)->front + LIGHT(object)->turn + 0x4000);
        nuvec_s place = ((GizmoLightBeam *)object->context_object)->ground;
        place.y += 0.1599999964237213;
        NuMtxTranslate(&matrix, &place);
        ((StaffItemIndy *)object->current->item)->model->FUN_007b0c60(&matrix);
    }
}

struct LightModelIndy {
    u8 pad00[0x3c];
    numtx_s matrix; // 0x3c
};

struct FinderIndy {
    nuhspecial_s *FUN_00910ed0(WORLDINFO_s *world, char *name);

    LightModelIndy *Find(WORLDINFO_s *world, char *name) {
        return (LightModelIndy *)FUN_00910ed0(world, name);
    }
};

struct ScenesIndy {
    struct MixerSpecialIndy *FUN_00857190(nuhspecial_s *special, numtx_s *matrix, i32 unk, i32 unk2);

    LightBeamPartIndy *Make(LightModelIndy *model, numtx_s *matrix, i32 unk, i32 unk2) {
        return (LightBeamPartIndy *)FUN_00857190((nuhspecial_s *)model, matrix, unk, unk2);
    }
};

extern FinderIndy *g_unk01061774;

static __forceinline void DeletePart(LightBeamPartIndy *&part) {
    if (part != NULL) {
        if (part->kind->owned) {
            part->Delete(1);
        }
        part = NULL;
    }
}

// Makes the lamp and the glass it needs.
void GizmoLightBeam::FUN_008e9720(WORLDINFO_s *world) {
    if (kind == 0 || kind == 1) {
        if (part_a == NULL && world != NULL) {
            LightModelIndy *model = g_unk01061774->Find(world, "LightBase");
            if (model != NULL) {
                part_a = (*(ScenesIndy **)((u8 *)world + 0x3dec))->Make(model, &model->matrix, 0, 1);
            }
        }
        if (kind == 1) {
            if (part_b == NULL && world != NULL) {
                LightModelIndy *model = g_unk01061774->Find(world, "LightReceiver");
                if (model != NULL) {
                    part_b = (*(ScenesIndy **)((u8 *)world + 0x3dec))->Make(model, &model->matrix, 0, 1);
                }
            }
        }
    }
    if (kind == 0 || kind == 2) {
        DeletePart(part_b);
        if (kind == 2) {
            DeletePart(part_a);
        }
    }
}

struct LightMoverIndy {
    i32 FUN_007e1c20();
};

extern u8 *g_unk0109b524;
extern GameObject_s *player;
extern GameObject_s *player2;
void FUN_00784640(i32 sfx, nuvec_s *position, i16 *handle, i32 unk, i32 unk2);
void FUN_0079b5a0(nuvec_s *position, f32 alpha);
f32 SeekLinearF(f32 value, f32 target, f32 step);

// Moves the lights with what they stand on and traces them.
void GizmoLightBeamManager::FUN_008e9840(WORLDINFO_s *world, i32 unk) {
    for (GizmoLightBeam *gizmo = (GizmoLightBeam *)First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next()) {
        if ((!gizmo->active && !(gizmo->unkfc > 0.0f)) || !gizmo->visible) {
            continue;
        }
        if (gizmo->managed != NULL && gizmo->managed->unk1f && ((LightMoverIndy *)gizmo)->FUN_007e1c20()) {
            if (gizmo->kind == 0) {
                FUN_008e5970(gizmo, 1);
            } else if (gizmo->kind == 1) {
                FUN_008e5aa0(gizmo, 1);
            } else if (gizmo->kind == 2) {
                FUN_008e5c00(gizmo);
            }
            if (gizmo->kind == 0 || gizmo->kind == 2) {
                gizmo->ray.dirty = 1;
            } else {
                FUN_008e6930();
            }
        }
        if (gizmo->kind == 0 || (gizmo->kind == 2 && gizmo->in_use)) {
            if (g_unk0109b524 != NULL && *(void **)(g_unk0109b524 + 0x914) != NULL) {
                FUN_00784640(0x102, &gizmo->position, gizmo->angles, 0, 0);
            }
        }
        if (gizmo->kind == 2) {
            f32 target = 0.0f;
            if (!gizmo->in_use && !(player != NULL && OBJ(player)->target == gizmo) &&
                !(player2 != NULL && OBJ(player2)->target == gizmo)) {
                if ((player != NULL && (PlayerItems_GetAllCarriedItemFlags(player) & 0x100000) != 0) ||
                    (player2 != NULL && (PlayerItems_GetAllCarriedItemFlags(player2) & 0x100000) != 0)) {
                    target = 1.0f;
                }
            }
            if (target != gizmo->unk108) {
                f32 step = FRAMETIME * 3.0;
                gizmo->unk108 = SeekLinearF(gizmo->unk108, target, step);
            }
            if (gizmo->unk108 > 0.0f) {
                FUN_0079b5a0(&gizmo->ground, gizmo->unk108);
            }
        }
        if (gizmo->kind == 0 || gizmo->kind == 2) {
            FUN_008e6ae0(gizmo);
            if (gizmo->ray.dirty || FUN_008e8670(gizmo)) {
                FUN_008e6e80(world, gizmo);
            }
        }
    }
}

void FUN_008e9a90(WORLDINFO_s *world, GizmoLightBeam *gizmo) {
    if (gizmo->kind != 1) {
        GizmoLightBeamManager *manager = *(GizmoLightBeamManager **)((u8 *)gizmo + 0x14);
        if (manager != NULL) {
            manager->FUN_008e6e80(world, gizmo);
        }
    }
}

void FUN_008e9ed0(GameObject_s *object, i32 by) {
    FUN_008e8d70(object, LIGHT(object)->turn + by);
}

struct LightAdderIndy {
    GizmoLightBeam *FUN_007dfff0(WORLDINFO_s *world, char *name, i32 index, i32 unk);
};

// Makes a copy of a light in the editor.
GizmoLightBeam *GizmoLightBeamManager::FUN_008e4c90(WORLDINFO_s *world, GizmoLightBeam *from, char *name, i32 a, i32 index, i32 b, i32 c) {
    if (world == NULL || from == NULL) {
        return NULL;
    }
    GizmoLightBeam *gizmo = ((LightAdderIndy *)this)->FUN_007dfff0(world, name, index, 0);
    if (gizmo == NULL) {
        return NULL;
    }
    gizmo->tilt_x = from->tilt_x;
    gizmo->tilt_y = from->tilt_y;
    gizmo->ground_z = from->ground_z;
    gizmo->ground_x = from->ground_x;
    gizmo->kind = from->kind;
    gizmo->unk10c = from->unk10c;
    gizmo->unk10c3 = from->unk10c3;
    gizmo->unk10c4 = from->unk10c4;
    gizmo->unk10c5 = from->unk10c5;
    gizmo->unk10c6 = from->unk10c6;
    gizmo->unk10c7 = from->unk10c7;
    gizmo->unk10c9 = from->unk10c9;
    gizmo->unk10c10 = from->unk10c10;
    gizmo->unk10c11 = from->unk10c11;
    gizmo->unk10c12 = from->unk10c12;
    gizmo->unk10c13 = from->unk10c13;
    return gizmo;
}

// Draws one in the editor at another place.
i32 FUN_008e7f80(GizmoLightBeam *gizmo, nuvec_s *place, u16 x, u16 y, u16 z, i32 unk, i32 unk2, i32 unk3, i32 move) {
    if (gizmo == NULL) {
        return 0;
    }
    WORLDINFO_s *world = WORLD;
#define TILT(gizmo, offset) (*(u16 *)((u8 *)(gizmo) + (offset)))
    nuvec_s old = gizmo->position;
    i32 old_x = TILT(gizmo, 0x48);
    i32 old_y = gizmo->yaw;
    i32 old_z = TILT(gizmo, 0x4c);
    gizmo->position = *place;
    TILT(gizmo, 0x48) = x;
    gizmo->yaw = y;
    TILT(gizmo, 0x4c) = z;
    LevelSpecialIndy *special = &SPECIALS(world)[g_unk00ec84a0];
    if (special->loaded == 0) {
        return 0;
    }
    if (move) {
        if (gizmo->kind == 0) {
            FUN_008e5970(gizmo, 0);
        } else if (gizmo->kind == 1) {
            FUN_008e5aa0(gizmo, 0);
        }
    }
    if (gizmo->kind == 2) {
        FUN_007c7470(world, &gizmo->ground, gizmo->ground_z, gizmo->ground_x, 1.0f, gizmo->radius, -1, -1);
    } else {
        numtx_s matrix;
        numtx_s copy;
        numtx_s base;
        FUN_008e58c0(&base, gizmo, &copy);
        FUN_008e5920(&matrix, gizmo, &base);
        NuMtxTranslate(&copy, &gizmo->position);
        NuMtxTranslate(&matrix, &gizmo->position);
        if (gizmo->part_a != NULL) {
            ((StaffModelIndy *)gizmo->part_a)->FUN_007b0c60(&copy);
        }
        if (gizmo->kind == 0) {
            NuSpecialDrawAt((nuhspecial_s *)special, &matrix, 0);
        } else if (gizmo->part_b != NULL) {
            ((StaffModelIndy *)gizmo->part_b)->FUN_007b0c60(&matrix);
        }
    }
    gizmo->position = old;
    TILT(gizmo, 0x48) = old_x;
    gizmo->yaw = old_y;
    TILT(gizmo, 0x4c) = old_z;
    return 1;
}

extern i32 MiniCutCam;
extern u32 g_unk00ec63c8;
extern u32 g_unk00ec63c0;
extern u8 g_unk01059d44[];
extern u8 g_unk01059d38[];
extern i32 g_unk00ec6f6c;
extern i16 g_unk00ec7eb8;
extern i16 g_unk00ec7ebc;

struct ScreensIndy {
    bool FUN_005bef40();
};

extern ScreensIndy g_unk00f144d0;
i32 OnOrInsidePlane(nuvec_s *position, nuvec_s *plane, nuvec_s *normal, nuvec_s *unk, f32 radius, f32 *distance);
i32 FUN_007901c0(GameObject_s *object, i32 unk);
u16 SeekRot(u16 angle, u16 target, f32 rate);
i32 FUN_00597250(GameObject_s *object, i32 context);
i32 FUN_008b0470(GameObject_s *object, i32 kind);
void FUN_008b1680(char *object, i32 target, i32 kind);
ItemLinkIndy *FUN_0079a320(GameObject_s *object, u64 flags);

// Turning a mirror with the staff (the context LightBeam).
void FUN_008e9110(GameObject_s *object_) {
    if (g_unk00ec6ffc == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
#define SPOT ((GizmoLightBeam *)object->context_object)
    if (object->context == g_unk00ec6ffc) {
        if ((object->flags4c & 0x100) != 0 && MiniCutCam == 0 && !g_unk00f144d0.FUN_005bef40()) {
            f32 distance = 0.0f;
            if (OnOrInsidePlane(&object->centre, (nuvec_s *)g_unk01059d38, (nuvec_s *)g_unk01059d44, NULL, -*(f32 *)((u8 *)object + 0x212c),
                                &distance) == 0) {
                FUN_008e4e30(object_);
                return;
            }
        }
        if (SPOT != NULL && MiniCutCam == 0 && !SPOT->unk10cf) {
            u32 pressed = *(u32 *)((u8 *)object->pad + 8);
            if ((pressed & g_unk00ec63c8) != g_unk00ec63c8 && (pressed & g_unk00ec63c0) != g_unk00ec63c0 &&
                (FUN_0079a270(object_) & 0x100000) != 0) {
                ItemLinkIndy *link = FUN_00799c20(object_);
                if (link != NULL) {
                    ((u8 *)link)[0x1d] |= 4;
                    if ((object->flags1cf8 & 2) == 0) {
                        ((u8 *)link)[0x1d] |= 8;
                    }
                }
                GizmoLightBeam *gizmo = SPOT;
                object->timer += FRAMETIME;
                if (object->timer > 1.0f) {
                    object->timer = 1.0f;
                }
                if (object->timer > 0.7f) {
                    i32 animation = g_unk00ec7eb4;
                    if ((object->flags4c & 0x100) != 0 && *(f32 *)((u8 *)object->pad + 0x28) > 0.0f) {
                        u16 wanted = FUN_007901c0(object_, 0);
                        u16 angle = LIGHT(object)->front + LIGHT(object)->turn;
                        i32 turn = (angle - wanted) & 0xffff;
                        if (turn >= 0x8000) {
                            turn -= 0x10000;
                        }
                        if ((turn < 0 ? -turn : turn) > 0x222) {
                            animation = turn > 0 ? g_unk00ec7eb8 : g_unk00ec7ebc;
                        }
                        u16 now = SeekRot(angle, wanted, 1.5f);
                        u16 front = LIGHT(object)->front;
                        i32 side = now - front;
                        if (side & 0x8000) {
                            side = ((now - front) & 0x7fff) - 0x7fff;
                        }
                        if ((i16)side < -0x4000) {
                            now = front - 0x4000;
                            animation = g_unk00ec7eb4;
                        } else if ((i16)side > 0x4000) {
                            now = front + 0x4000;
                            animation = g_unk00ec7eb4;
                        }
                        LIGHT(object)->turn = now - front;
                        if ((object->flags48 & 0x40000) == 0) {
                            object->angle = front;
                        }
                        if (gizmo->ray.previous != NULL) {
                            gizmo->ray.previous->ray.dirty = 1;
                        }
                        gizmo->direction.x = 0.0f;
                        gizmo->direction.y = 0.0f;
                        gizmo->direction.z = 1.0f;
                        NuVecRotateY(&gizmo->direction, &gizmo->direction, LIGHT(object)->front + LIGHT(object)->turn);
                    }
                    if (animation != object->animation) {
                        object->animation = animation;
                    }
                }
                return;
            }
            if (SPOT != NULL && (SPOT->unk10cf || MiniCutCam != 0)) {
                return;
            }
            ((u8 *)object->current)[0x1d] |= 4;
            FUN_008e4e30(object_);
            return;
        }
        if ((object->flags4c & 0x100) != 0 && (SPOT == NULL || (!SPOT->unk10cf && MiniCutCam == 0))) {
            FUN_008e4e30(object_);
        }
        return;
    }
    if (!FUN_007ad700(object->model, g_unk00ec7eb4) || object->on_ground == 0 || object->context == g_unk00ec6f6c) {
        return;
    }
    if (!FUN_00852af0(object_) && !FUN_00597250(object_, g_unk00ec6ffc)) {
        return;
    }
    if (!FUN_008b0470(object_, 0x2d)) {
        return;
    }
    GizmoLightBeam *spot = FUN_008e6990(object_);
    if (FUN_00597250(object_, g_unk00ec6ffc)) {
        object->timer -= FRAMETIME;
        if (object->timer <= 0.0f) {
            FUN_007afbd0(&object->cursor, -1);
            *(i32 *)((u8 *)object + 0x83c) = 0;
        }
    }
    if (spot == NULL) {
        return;
    }
    FUN_008b1680((char *)object_, (i32)spot, 0x2d);
    i32 pressed = (*(u32 *)((u8 *)object->pad + 8) & g_unk00ec63c8) != 0;
    if (g_unk00962144 != 0) {
        ItemLinkIndy *link = FUN_0079a320(object_, 0x100000);
        if (link == NULL) {
            link = FUN_007a3500(object_, 0x100000, 0, 2, 1);
        }
        if (link != NULL) {
            ((u8 *)link)[0x1d] |= 4;
        } else {
            pressed = 0;
        }
    }
    if (pressed || FUN_00597250(object_, g_unk00ec6ffc)) {
        FUN_008e8c60(object_, spot);
    }
}

i32 GizmoLightBeam::FUN_008e9ac0(WORLDINFO_s *world, i32 version) {
    char unused[0x100];
    if (version < 2) {
        char *name = (char *)this + 0x1c;
        memset(name, 0, 0x20);
        FUN_007dd7d0(name);
        EdFileReadNuVec(&position);
    }
    i16 first = EdFileReadShort();
    if (version < 3) {
        yaw = first;
        TILT(this, 0x48) = EdFileReadShort();
    } else {
        TILT(this, 0x48) = first;
        yaw = EdFileReadShort();
        TILT(this, 0x4c) = EdFileReadShort();
    }
    tilt_x = EdFileReadShort();
    tilt_y = EdFileReadShort();
    if (version >= 9) {
        ground_z = EdFileReadShort();
        ground_x = EdFileReadShort();
    } else {
        ground_z = 0;
        ground_x = 0;
    }
    if (version > 6) {
        unkec = EdFileReadFloat();
        unkf0 = EdFileReadFloat();
    } else {
        unkec = 0.0f;
        unkf0 = 0.0f;
    }
    unkf4 = version >= 8 ? EdFileReadFloat() : 0.0f;
    radius = version >= 14 ? EdFileReadFloat() : 1.0f;
#define FLAGS (*(u16 *)((u8 *)this + 0x10c))
    if (version >= 13) {
        i32 bits = EdFileReadUnsignedShort();
        FLAGS = ((bits & 0x1f00) << 1) | ((bits >> 5) & 0x1f00) | (FLAGS & 0xc000) | (u8)bits;
    } else {
        unk10c13 = 0;
        if (version >= 12) {
            i32 bits = EdFileReadUnsignedShort();
            FLAGS = ((bits & 0xf00) << 1) | (FLAGS & 0xe100) | (u8)bits;
        } else if (version == 11) {
            i32 bits = EdFileReadUnsignedShort();
            FLAGS = (((((bits & 0x780) << 1) | (bits & 0x7e)) << 1) | (~bits & 1)) | (FLAGS & 0xe100);
        } else {
            kind = EdFileReadChar() == 0;
            unk10c = EdFileReadChar();
            unk10c3 = EdFileReadChar();
            if (version >= 4) {
                unk10c5 = EdFileReadChar();
                unk10c6 = EdFileReadChar();
            } else {
                unk10c5 = 1;
                unk10c6 = 0;
            }
            if (version >= 5) {
                unk10c9 = EdFileReadChar();
            } else {
                unk10c9 = 0;
            }
            if (version < 6) {
                FUN_007dd7d0(unused);
            }
            if (version >= 9) {
                unk10c10 = EdFileReadChar();
                unk10c11 = EdFileReadChar();
                unk10c12 = EdFileReadChar();
            } else {
                unk10c10 = 0;
                unk10c11 = 0;
                unk10c12 = 0;
            }
            if (version >= 10) {
                unk10c7 = EdFileReadChar();
            } else {
                unk10c7 = 0;
            }
        }
    }
    FUN_008e9720(world);
    return 1;
}

// The buffer that triangles are written into while a frame is drawn.
struct PrimBufferIndy { // size 0x64
    u16 *layout;        // 0x00: size, position, colour, ?, ?, texture
    u8 *vertex;         // 0x04
    i32 count;          // 0x08
    u32 left;           // 0x0c
    u8 pad10[0x50 - 0x10];
    i32 half; // 0x50
    u8 pad54[0x64 - 0x54];
};

extern PrimBufferIndy g_unk00f3cf88[];
extern u32 g_unk00ecfa84;       // the colour of the strong light
extern const u32 g_unk00d1343c; // the colour of the light
extern i32 g_unk01060380[4];    // sparks
void FUN_006d4be0(void *unk, i32 kind, void *material, i32 a, i32 b, i32 c, i32 d, i32 buffer);
void FUN_0068d300(i32 count, i32 buffer);
void FUN_0068d510(i32 buffer);
extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);
extern "C" u8 global_camera[];

// The colour in the order of the graphics card.
static __forceinline u32 PrimColour(i32 buffer, u32 colour) {
    u32 red = (colour & 0xff) << 24;
    u32 green = (colour & 0xff00) << 8;
    u32 blue = ((colour >> 16) & 0xff) << 8;
    if (g_unk00f3cf88[buffer].half) {
        red = (red >> 1) & 0x7f000000;
        green = (green >> 1) & 0x7f0000;
        blue = (blue >> 1) & 0x7f00;
    }
    u32 all = red | blue | green | (colour >> 24);
    return (all >> 8) | (all << 24);
}

static __forceinline void PrimVertex(i32 buffer, u32 colour, f32 u, f32 v, nuvec_s *position) {
    PrimBufferIndy *prim = &g_unk00f3cf88[buffer];
    *(u32 *)(prim->vertex + prim->layout[3]) = colour;
    u8 *normal = prim->vertex + prim->layout[2];
    u32 alpha = (colour >> 23) & 0x1fe;
    normal[3] = alpha > 0xff ? 0xff : alpha;
    f32 *uv = (f32 *)(prim->vertex + prim->layout[5]);
    uv[0] = u;
    uv[1] = v;
    f32 *place = (f32 *)(prim->vertex + prim->layout[1]);
    place[0] = position->x;
    place[1] = position->y;
    place[2] = position->z;
    if (prim->left > 0) {
        prim->vertex += prim->layout[0];
        prim->count++;
    } else {
        FUN_0068d300(1, buffer);
    }
}

struct LightVecIndy {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

// Draws a flat stretch of light that faces the camera.
void FUN_008e5d20(LightVecIndy *ends, f32 width_from, f32 width_to, u32 colour, f32 v_from, f32 v_to, void *material) {
    if (material == NULL && WORLD != NULL) {
        GizmoLightBeamManager *manager = (GizmoLightBeamManager *)FUN_007ddc00(GIZMOS(WORLD), g_unk00ecfa78);
        material = manager != NULL ? manager->materials[0] : NULL;
    }
    FUN_006d4be0(NULL, 0x25, material, 0, 0, 0, 0, 0);
    u32 packed = PrimColour(0, colour);
    LightVecIndy along;
    along.x = ends[1].x - ends[0].x;
    along.y = ends[1].y - ends[0].y;
    along.z = ends[1].z - ends[0].z;
    LightVecIndy sum;
    sum.x = ends[0].x + ends[1].x;
    sum.y = ends[1].y + ends[0].y;
    sum.z = ends[1].z + ends[0].z;
    LightVecIndy middle;
    middle.x = sum.x * 0.5;
    middle.y = sum.y * 0.5;
    middle.z = sum.z * 0.5;
    LightVecIndy view;
    view.x = middle.x - *(f32 *)(global_camera + 0x30);
    view.y = middle.y - *(f32 *)(global_camera + 0x34);
    view.z = middle.z - *(f32 *)(global_camera + 0x38);
    LightVecIndy side;
    NuVecCross((nuvec_s *)&side, (nuvec_s *)&view, (nuvec_s *)&along);
    NuVecNorm((nuvec_s *)&side, (nuvec_s *)&side);
    side.w = 1.0f;
    f32 half = width_from * 0.5;
    LightVecIndy near_side;
    near_side.x = side.x * half;
    near_side.y = side.y * half;
    near_side.z = side.z * half;
    half = width_to * 0.5;
    LightVecIndy far_side;
    far_side.x = side.x * half;
    far_side.y = side.y * half;
    far_side.z = side.z * half;
    LightVecIndy a;
    a.x = ends[0].x + near_side.x;
    a.y = near_side.y + ends[0].y;
    a.z = ends[0].z + near_side.z;
    LightVecIndy b;
    b.x = ends[0].x - near_side.x;
    b.y = ends[0].y - near_side.y;
    b.z = ends[0].z - near_side.z;
    LightVecIndy c;
    c.x = ends[1].x + far_side.x;
    c.y = ends[1].y + far_side.y;
    c.z = ends[1].z + far_side.z;
    LightVecIndy d;
    d.x = ends[1].x - far_side.x;
    d.y = ends[1].y - far_side.y;
    d.z = ends[1].z - far_side.z;
    PrimVertex(0, packed, v_from, 0.0f, (nuvec_s *)&a);
    PrimVertex(0, packed, v_to, 0.0f, (nuvec_s *)&c);
    PrimVertex(0, packed, v_from, 1.0f, (nuvec_s *)&b);
    PrimVertex(0, packed, v_to, 0.0f, (nuvec_s *)&c);
    PrimVertex(0, packed, v_to, 1.0f, (nuvec_s *)&d);
    PrimVertex(0, packed, v_from, 1.0f, (nuvec_s *)&b);
    FUN_0068d510(0);
}

void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);
extern i32 g_unk01058510; // the frame

// Draws the light from mirror to mirror.
void GizmoLightBeamManager::FUN_008e6370(GizmoLightBeam *gizmo) {
    if (gizmo == NULL) {
        return;
    }
    i32 stop = 0;
    i32 count = 0;
    i32 sparks = 0;
    f32 fade = 1.0f;
    nuvec_s place = gizmo->source;
    i32 end = gizmo->ray.end;
    LightRayIndy *ray = &gizmo->ray;
    i32 visible = gizmo->kind == 2 ? gizmo->in_use : !gizmo->unk10c4;
    void *material = materials[0];
    if (gizmo->unkfc > 0.0f) {
        fade = gizmo->unkfc;
    }
    u32 colour = g_unk00d1343c;
    u8 alpha = (u8)((NuSinApprox(((g_unk01058510 * 0xfa) & 0xffff) + 0x4000) * 40.0 + 210.0) * fade);
    if (gizmo->unk10c13) {
        material = materials[2];
        colour = g_unk00ecfa84;
    }
    ((u8 *)&colour)[0] = alpha;
    do {
        if (ray->colour < 2) {
            return;
        }
        f32 length = ray->colour == 2 ? ray->bright : ray->width;
        if (visible) {
            visible = 1;
        }
        LightVecIndy ends[2];
        ends[0].x = place.x;
        ends[0].y = place.y;
        ends[0].z = place.z;
        ends[0].w = 1.0f;
        switch (end) {
            case 1:
                place = ray->next->source;
                if (ray->colour == 2) {
                    place.x -= ends[0].x;
                    place.y -= ends[0].y;
                    place.z -= ends[0].z;
                    f32 part = length / ray->width;
                    place.x *= part;
                    place.y *= part;
                    place.z *= part;
                    place.x += ends[0].x;
                    place.y += ends[0].y;
                    place.z += ends[0].z;
                }
                ends[1].x = place.x;
                ends[1].y = place.y;
                ends[1].z = place.z;
                ends[1].w = 1.0f;
                ray = &ray->next->ray;
                end = ray->end;
                break;
            case 2:
                NuVecScale((nuvec_s *)&ends[1], &ray->to, length);
                ends[1].x += place.x;
                ends[1].y += place.y;
                ends[1].z += place.z;
                if (ray->colour == 3) {
                    sparks = 1;
                }
                stop = 1;
                break;
            case 3:
                NuVecScale((nuvec_s *)&ends[1], &ray->from, length);
                ends[1].x += place.x;
                ends[1].y += place.y;
                ends[1].z += place.z;
                if (ray->colour == 3) {
                    sparks = 1;
                }
                break;
            case 0:
                NuVecScale((nuvec_s *)&ends[1], &ray->from, length);
                ends[1].x += place.x;
                ends[1].y += place.y;
                ends[1].z += place.z;
                if (ray->colour == 3 || gizmo->unk10c13) {
                    sparks = 1;
                }
                stop = 1;
                break;
        }
        if (visible) {
            FUN_008e5d20(ends, 0.125f, 0.125f, colour, -10.0f, 1.0f, material);
        }
        if (++count >= 10) {
            return;
        }
        if (visible && sparks) {
            if (gizmo->unk10c13) {
                AddVariableShotDebrisEffectTimed1(g_unk01060380[2], (nuvec_s *)&ends[1], 0x10, FRAMETIME, 0, 0, NULL);
                AddVariableShotDebrisEffectTimed1(g_unk01060380[3], (nuvec_s *)&ends[1], 0x32, FRAMETIME, 0, 0, NULL);
            } else {
                AddVariableShotDebrisEffectTimed1(g_unk01060380[0], (nuvec_s *)&ends[1], 0x10, FRAMETIME, 0, 0, NULL);
                AddVariableShotDebrisEffectTimed1(g_unk01060380[1], (nuvec_s *)&ends[1], 0x32, FRAMETIME, 0, 0, NULL);
            }
            return;
        }
    } while (!stop);
}

struct LightAnimSetIndy {
    u8 pad00[8];
    f32 unk08; // 0x08
    u8 pad0c[8];
    i32 state; // 0x14
};

#define PLAYER_HERE (g_unk0109b524 != NULL && *(i32 *)(g_unk0109b524 + 0x914) != 0)
i32 FUN_00872a30(GameObject_s *object, GameObject_s **carrier, GameObject_s **carried);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void FUN_007d5470(void *obstacle);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);

// Lets the light grow along its way and does what it does where it arrives.
void GizmoLightBeamManager::FUN_008e6ae0(GizmoLightBeam *first) {
    if (g_unk01059bc0 == 1) {
        return;
    }
    first->FUN_008e4c30();
    if (!first->active) {
        return;
    }
    first->unk10cf = 0;
    if (!first->in_use) {
        return;
    }
    if (first->ray.colour == 0) {
        if (first->unkec > 0.0f) {
            first->ray.colour = 1;
            first->ray.bright = first->unkec;
        } else if (first->unkf0 > 0.0f) {
            first->ray.colour = 2;
            first->ray.bright = 0.0f;
        } else {
            first->ray.colour = 3;
        }
    }
    LightRayIndy *ray = &first->ray;
    GizmoLightBeam *gizmo = first;
    i32 stop = 0;
    i32 count = 0;
    i32 arrived = 0;
    do {
        if (ray->colour == 1) {
            f32 left = ray->bright - FRAMETIME;
            ray->bright = left;
            if (left <= 0.0f || gizmo->unkec <= 0.0f) {
                ray->bright = 0.0f;
                if (gizmo->unkf0 > 0.0f) {
                    ray->bright = 0.0f;
                    ray->colour = 2;
                } else {
                    ray->colour = 3;
                }
            }
        } else if (ray->colour == 2) {
            f32 now = gizmo->unkf0 * FRAMETIME + ray->bright;
            ray->bright = now;
            if (now >= ray->width || gizmo->unkf0 <= 0.0f) {
                ray->colour = 3;
            }
        }
        if (ray->colour == 3) {
            arrived = 1;
            if (ray->end == 1) {
                if (!ray->next->in_use && PLAYER_HERE) {
                    GameAudio_PlaySfx(0x103, &ray->next->position, 0, 0);
                }
                ray->next->in_use = 1;
            }
        } else if (ray->end == 1 && ray->next->unk10c8) {
            first->unk10cf = 1;
        }
        if (++count >= 10) {
            return;
        }
        switch (ray->end) {
            case 1:
                gizmo = ray->next;
                ray = &gizmo->ray;
                break;
            case 3:
                if (ray->colour == 3) {
                    LightAnimSetIndy *set = *(LightAnimSetIndy **)((u8 *)ray->next + 0xa0);
                    if (set->state != 1 || set->unk08 > 0.0f) {
                        FUN_007d5470(ray->next);
                    }
                }
                stop = 1;
                break;
            case 2:
                if (ray->colour == 3) {
                    ItemObjIndy *object = (ItemObjIndy *)ray->next;
                    GameObject_s *carrier;
                    GameObject_s *carried;
                    if (FUN_00872a30((GameObject_s *)object, &carrier, &carried)) {
                        if (carrier != NULL) {
                            ObjHitObj(NULL, carrier, 1, 0x2000000, 0, 1);
                        }
                        if (carried != NULL) {
                            ObjHitObj(NULL, carried, 1, 0x2000000, 0, 1);
                        }
                    } else {
                        ObjHitObj(NULL, (GameObject_s *)object, 1, 0x2000000, 0, 1);
                    }
                    if (object->context == -1 && (object->flags48 & 0x40000) == 0) {
                        object->angle = 0x8000 - (u16)(FUN_008e52a0(ray->to.x, ray->to.z) * -10430.3779296875);
                    }
                    if (PLAYER_HERE) {
                        FUN_00784640(0x104, &((ItemObjIndy *)ray->next)->head, &gizmo->angles[2], 0, 0);
                    }
                }
                stop = 1;
                break;
            case 0:
                stop = 1;
                break;
        }
        if (arrived) {
            if (ray->colour == 0) {
                ray->colour = 1;
                ray->bright = gizmo->unkec;
            }
            arrived = 0;
        }
    } while (!stop);
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuVecMag(nuvec_s *a);
f32 FUN_00618500(nuvec_s *out, nuvec_s *in); // normalizes, returns the length
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 unk, i32 scan_flags, u32 mask);
extern "C" void FullReflect(nuvec_s *normal, nuvec_s *in, nuvec_s *out);
i32 FUN_0099e7b0(void); // what the last ray hit

#define HEIGHT(object) (*(f32 *)((u8 *)(object) + 0x201c))
#define RADIUS(object) (*(f32 *)((u8 *)(object) + 0x10))
#define ALIVE(object) (((object)->flags4c & 1) != 0 && ((object)->flags4c & 0x2000) == 0 && (object)->dead == 0)

// Whether something moved into the light or out of it. Looks at one stretch
// at a time.
i32 GizmoLightBeamManager::FUN_008e8670(GizmoLightBeam *gizmo) {
    f32 width = gizmo->unkf4;
    nuvec_s place = gizmo->source;
    nuvec_s next = {0.0f, 0.0f, 0.0f};
    LightRayIndy *ray = &gizmo->ray;
    i32 on = gizmo->kind == 2 ? gizmo->in_use : !gizmo->unk10c4;
    if (!on) {
        return 0;
    }
    i32 index = gizmo->ray_index;
    i32 count = 0;
    do {
        count++;
    } while (count < 10 && ray->end != 0 && ray->end != 2 && ray->end != 3);
    if (index >= count) {
        index = 0;
    }
    gizmo->ray_index = 0;
    i32 stop = 0;
    for (i32 i = 0; i != index; i++) {
        switch (ray->end) {
            case 1:
                next = ray->next->source;
                ray = &ray->next->ray;
                break;
            case 0:
            case 2:
            case 3:
                stop = 1;
                break;
        }
        place = next;
        if (stop) {
            break;
        }
    }
    if (!stop) {
        if (ray->end == 1 || ray->end == 2) {
            gizmo->flat = !gizmo->flat;
        } else {
            gizmo->flat = 0;
        }
        nuvec_s direction;
        if (gizmo->flat) {
            direction = ray->to;
        } else {
            direction = ray->from;
        }
        f32 best = 1000000000.0f;
        nuvec_s level = direction;
        level.y = 0.0f;
        NuVecNorm(&level, &level);
        ItemObjIndy *found = NULL;
        ItemObjIndy *object = OBJ(Obj);
        for (i32 i = 0; i < HIGHGAMEOBJECT && object != NULL; i++, object = (ItemObjIndy *)((u8 *)object + 0x22d0)) {
            if (!ALIVE(object) || (g_unk00ec6ffc != -1 && object->context == g_unk00ec6ffc)) {
                continue;
            }
            nuvec_s middle = object->head;
            middle.y = object->head.y + HEIGHT(object);
            nuvec_s delta;
            NuVecSub(&delta, &middle, &place);
            f32 along = NuVecDot(&delta, &direction);
            if (along <= 0.0f) {
                continue;
            }
            f64 high = HEIGHT(object);
            f64 high2 = high * high;
            f32 beside = NuVecDot(&delta, &delta) - along * along;
            beside = high2 - beside;
            if (beside <= 0.0f) {
                continue;
            }
            nuvec_s flat_delta = delta;
            flat_delta.y = 0.0f;
            f32 level_along = NuVecDot(&flat_delta, &level);
            f64 wide = RADIUS(object);
            f64 wide2 = wide * wide;
            beside = NuVecDot(&flat_delta, &flat_delta) - level_along * level_along;
            beside = wide2 - beside;
            if (beside <= 0.0f) {
                continue;
            }
            f32 distance;
            if (width > 0.0f) {
                NuVecNorm(&delta, &delta);
                f32 cosine = NuVecDot(&delta, &direction);
                f32 skin = RADIUS(object) * 0.25;
                if (cosine > 1e-05f || cosine < -1e-05f) {
                    distance = (along - skin) / cosine;
                } else {
                    distance = along - skin;
                    if (distance < 0.0f) {
                        distance = 0.0f;
                    }
                }
            } else {
                distance = FUN_00618500(&delta, &delta);
            }
            distance = distance * distance;
            if (best > distance) {
                best = distance;
                found = object;
            }
        }
        f32 length;
        if (ray->end == 2) {
            if (found == NULL || found != (ItemObjIndy *)ray->next || *(i16 *)((u8 *)found + 0x64) != *(i16 *)((u8 *)found + 0x1ec2)) {
                return 1;
            }
            length = NuFsqrt(best);
        } else if (found != NULL) {
            if (ray->width * ray->width > best) {
                return 1;
            }
            length = NuFsqrt(best);
        } else {
            length = 20.0f;
        }
        nuvec_s move;
        NuVecScale(&move, &direction, length);
        if (NewRayCastScaleYMask(&place, &move, 0.0f, 1.0f, 0, 0x1f, 0xffff)) {
            length = NuVecMag(&move);
        }
        if (ray->end == 0) {
            if (ray->width != length) {
                return 1;
            }
        } else if (ray->end == 3) {
            if (ray->width != length) {
                return 1;
            }
        } else if (ray->end == 1) {
            if (ray->width > length) {
                return 1;
            }
        } else if (length < 20.0f) {
            return 1;
        }
    }
    gizmo->ray_index = index + 1;
    if (gizmo->ray_index >= count) {
        gizmo->ray_index = 0;
    }
    return 0;
}

struct GunBlowupPartsIndy {
    i32 FUN_008062d0();
};

struct LightBlowupIndy : GizmoIndy {
    u8 pad70[0x88 - 0x70];
    u8 *type; // 0x88
    u8 pad8c[0xd4 - 0x8c];
    u8 unkd4; // 0xd4

    void FUN_007fc410(WORLDINFO_s *world, i32 unk);
};

struct LightBlowupsIndy {
    LightBlowupIndy *FUN_007fb200(i32 id);
};

extern i32 blowup_gizmotype_id;
extern i32 g_unk00f0f534;

// Finds the way of the light: from mirror to mirror, or into somebody.
void GizmoLightBeamManager::FUN_008e6e80(WORLDINFO_s *world, GizmoLightBeam *first) {
    for (GizmoLightBeam *gizmo = (GizmoLightBeam *)First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next()) {
        if (gizmo->kind == 1 && gizmo->ray.previous == first) {
            gizmo->ray.previous = NULL;
            gizmo->in_use = 0;
        }
    }
    nuvec_s source = first->source;
    nuvec_s direction = first->direction;
    LightRayIndy *ray = &first->ray;
    GizmoLightBeam *last = first;
    i32 count = 0;
    i32 obstacles = FUN_008e6820();
    f32 width = first->unkf4;
    first->ray.dirty = 0;
    i32 through = first->unk10c11;
    i32 changed = 0;
    i32 on = first->kind == 2 ? first->in_use : !first->unk10c4;
    if (!on) {
        return;
    }
    i32 other_level = world != NULL && *(i32 *)((u8 *)world + 0x130) != g_unk00f0f534;
    i32 sound = 0;
    i32 behind;
    while (ray != NULL) {
        f32 best = 400.0f;
        nuvec_s place = source;
        GizmoLightBeam *found = NULL;
        ItemObjIndy *hit = NULL;
        NuVecNorm(&direction, &direction);
        nuvec_s level = direction;
        level.y = 0.0f;
        NuVecNorm(&level, &level);
        u8 end = ray->end;
        ray->end = 0;
        nuvec_s target;
        nuvec_s move;
        for (GizmoLightBeam *gizmo = (GizmoLightBeam *)First(); gizmo != NULL; gizmo = (GizmoLightBeam *)gizmo->Next()) {
            if (!gizmo->visible || !gizmo->active || gizmo->kind != 1 || ray == &gizmo->ray) {
                continue;
            }
            nuvec_s normal;
            NuVecSub(&move, &gizmo->source, &place);
            f32 distance = NuVecMagSqr(&move);
            if (best <= distance) {
                continue;
            }
            NuVecNorm(&normal, &move);
            if (width > 0.0f) {
                f32 along = NuVecDot(&move, &direction);
                if (along <= 0.0f) {
                    continue;
                }
                nuvec_s beside;
                NuVecScale(&beside, &direction, along);
                NuVecSub(&beside, &move, &beside);
                f64 wide = width;
                if (wide * wide < NuVecMagSqr(&beside)) {
                    continue;
                }
            } else {
                f32 cosine = NuVecDot(&normal, &direction);
                if (cosine <= NuSinApprox(0x471c)) {
                    continue;
                }
            }
            f32 facing;
            if (gizmo->unk10c12) {
                facing = NuVecDot(&normal, &gizmo->ground);
                if (other_level) {
                    if (facing < 0.0f) {
                        behind = 0;
                    } else {
                        facing = NuVecDot(&normal, &gizmo->direction);
                        if (facing < 0.25f) {
                            behind = 1;
                            best = distance;
                            found = gizmo;
                            target = normal;
                            continue;
                        }
                    }
                }
            } else {
                facing = NuVecDot(&normal, &gizmo->direction);
            }
            if (facing < 0.0f) {
                best = distance;
                found = gizmo;
                target = normal;
            }
        }
        ItemObjIndy *object = OBJ(Obj);
        for (i32 i = 0; i < HIGHGAMEOBJECT && object != NULL; i++, object = (ItemObjIndy *)((u8 *)object + 0x22d0)) {
            if (!ALIVE(object)) {
                continue;
            }
            if (g_unk00ec6ffc != -1 && object->context == g_unk00ec6ffc) {
                if ((object->context_object != NULL && object->context_object == last) || !through) {
                    continue;
                }
            }
            nuvec_s middle = object->head;
            middle.y = object->head.y + HEIGHT(object);
            f32 reach = RADIUS(object) + width;
            nuvec_s delta;
            NuVecSub(&delta, &middle, &place);
            f32 along = NuVecDot(&delta, &direction);
            if (along <= 0.0f) {
                continue;
            }
            f64 high = HEIGHT(object);
            f64 high2 = high * high;
            f32 beside = NuVecDot(&delta, &delta) - along * along;
            beside = high2 - beside;
            if (beside <= 0.0f) {
                continue;
            }
            nuvec_s flat_delta = delta;
            flat_delta.y = 0.0f;
            f32 level_along = NuVecDot(&flat_delta, &level);
            f64 wide = reach;
            f64 wide2 = wide * wide;
            f32 level_beside = NuVecDot(&flat_delta, &flat_delta) - level_along * level_along;
            level_beside = wide2 - level_beside;
            if (level_beside <= 0.0f) {
                continue;
            }
            f32 distance;
            if (width > 0.0f) {
                NuVecNorm(&delta, &delta);
                f32 cosine = NuVecDot(&delta, &direction);
                f32 skin = RADIUS(object) * 0.25;
                if (cosine > 1e-05f || cosine < -1e-05f) {
                    distance = (along - skin) / cosine;
                } else {
                    distance = along - skin;
                    if (distance < 0.0f) {
                        distance = 0.0f;
                    }
                }
            } else {
                distance = FUN_00618500(&delta, &delta);
            }
            distance = distance * distance;
            if (best > distance) {
                best = distance;
                hit = object;
                target = delta;
            }
        }
        f32 length;
        if (found != NULL || hit != NULL) {
            length = NuFsqrt(best);
            f32 before = length - 0.25;
            NuVecScale(&move, &target, before);
            if (NewRayCastScaleYMask(&place, &move, 0.0f, 1.0f, 0, 0x1f, 0xffff)) {
                if (found != NULL) {
                    i32 id = FUN_0099e7b0();
                    if (id == -1 || !((found->part_a != NULL && id == ((GunBlowupPartsIndy *)found->part_a)->FUN_008062d0()) ||
                                      (found->part_b != NULL && id == ((GunBlowupPartsIndy *)found->part_b)->FUN_008062d0()))) {
                        found = NULL;
                    }
                }
                hit = NULL;
            }
        }
        i32 id = -1;
        if (found == NULL && hit == NULL) {
            NuVecScale(&move, &direction, 20.0f);
            if (NewRayCastScaleYMask(&place, &move, 0.0f, 1.0f, 0, 0x1f, 0xffff)) {
                id = FUN_0099e7b0();
                best = NuVecMagSqr(&move);
            }
        }
        if (obstacles && id != -1) {
            GizmoObstacleIndy *obstacle = FUN_008e6890(id);
            if (obstacle != NULL) {
                length = NuFsqrt(best);
                if (changed) {
                    ray->colour = 0;
                } else if (end != 3 || (GizmoObstacleIndy *)ray->next != obstacle) {
                    ray->Restart(length);
                }
                ray->end = 3;
                ray->from = direction;
                ray->width = length;
                ray->previous = first;
                ray->next = (GizmoLightBeam *)obstacle;
                break;
            }
        }
        if (hit != NULL) {
            if (changed) {
                ray->colour = 0;
            } else if (end != 2 || (ItemObjIndy *)ray->next != hit) {
                ray->Restart(length);
            }
            ray->end = 2;
            ray->from = direction;
            ray->to = target;
            ray->width = length;
            ray->previous = first;
            ray->next = (GizmoLightBeam *)hit;
            break;
        }
        if (found == NULL) {
            length = NuFsqrt(best);
            if (changed) {
                ray->colour = 0;
            } else {
                ray->Restart(length);
            }
            ray->end = 0;
            ray->from = direction;
            ray->width = length;
            ray->previous = first;
            ray->next = NULL;
            if (id != -1) {
                WORLDINFO_s *where = world != NULL ? world : WORLD;
                LightBlowupsIndy *blowups = (LightBlowupsIndy *)FUN_007ddc00(GIZMOS(where), blowup_gizmotype_id);
                if (blowups != NULL) {
                    LightBlowupIndy *blowup = blowups->FUN_007fb200(id);
                    if (blowup != NULL && (blowup->unkd4 & 2) == 0 && blowup->visible && blowup->active &&
                        (*(u64 *)(blowup->type + 0x38) & 0x800) != 0) {
                        if (blowup == burning) {
                            burn_time += FRAMETIME;
                            if (burn_time >= 0.5f) {
                                blowup->FUN_007fc410(world, 1);
                            }
                        } else {
                            burning = blowup;
                            burn_time = 0.0f;
                        }
                    }
                }
            }
            break;
        }
        if (changed) {
            ray->colour = 0;
        } else {
            if (end != 1 || ray->next != found) {
                ray->Restart(length);
            }
            if (ray->colour < 3) {
                changed = 1;
            } else {
                if (end != 1) {
                    sound = 1;
                }
                found->in_use = 1;
            }
        }
        ray->end = 1;
        ray->from = direction;
        ray->to = target;
        ray->width = length;
        last = found;
        if (found->unk10c10) {
            if (other_level && behind) {
                direction.x = (found->ground.x - found->direction.x) * 0.25 + found->direction.x;
                direction.y = (found->ground.y - found->direction.y) * 0.25 + found->direction.y;
                direction.z = (found->ground.z - found->direction.z) * 0.25 + found->direction.z;
                direction.y *= 0.25;
            } else {
                direction = found->direction;
            }
        } else {
            FullReflect(&found->direction, &ray->to, &direction);
        }
        ray->previous = first;
        ray->next = found;
        source = found->source;
        ray = &found->ray;
        if (found->unk10c3) {
            ray->end = 0;
            ray->previous = first;
            break;
        }
        width = found->unkf4;
        through = found->unk10c11;
        if (ray->previous == first) {
            ray->end = 0;
            break;
        }
        if (++count >= 10) {
            break;
        }
    }
    if (sound && PLAYER_HERE) {
        GameAudio_PlaySfx(0x103, &last->position, 0, 0);
    }
}
