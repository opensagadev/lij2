// from lij1 gameapi/unk_0063b9b0.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct BOLT_s;
struct GAMEANIMSET_s;
typedef struct GIZMO_s GIZMO;
struct GameObject_s;
struct nupad_s;
typedef i32 NUANG;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" void NuVecRotateX(NUVEC *out, NUVEC *input, NUANG angle);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
extern "C" void lij1_fn_NuVecAdd(NUVEC *dst, const NUVEC *a, const NUVEC *b);
extern "C" NUVEC v010;
struct nupad_s;

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nuhspecial_s NUHSPECIAL;
struct GIZMOSYS_s;

struct WORLDINFO_s {
    u8 pad00[0x5330];
};

struct nuvec_s;
typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
typedef void (*GIZMOUPDATEFN)(void *world, void *data, f32 delta_time);
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
typedef i32 (*GIZMOBOLTHITPLATFN)(void *world, void *data, struct BOLT_s *bolt, u8 *hit_flags);
typedef void (*GIZMOCLEARPROGRESSFN)(void *world, void *progress);
typedef void (*GIZMOPROGRESSFN)(void *world, void *data, void *progress);
typedef i32 (*GIZMOLOADFN)(void *world, void *data);
typedef void (*GIZMOPOSTLOADFN)(void *world, void *data);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct GIZMOSYS_s {
    u8 pad00[0x8];
    u16 flags; // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

typedef struct GIZTURRET_s {
    u8 pad00[0x24];
    nuvec_s position; // 0x24
    u8 pad30[0x10c];
} GIZTURRET_s;

void FUN_009139b0(struct GameAnimSetIndy *, int);
typedef void (*FUN_009139b0_fn)(void *parts, i32 visible);

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
struct GAMEANIMSET_s;
struct nuhspecial_s;
extern struct GAMECAMERA_s *GameCam;

struct TurretPad {
    u8 pad00[0x34];
};

struct TurretCandidateData {
    u8 pad00[0x8];
};

struct TurretCandidate {
    u8 pad00[0x54];
    TurretCandidateData *data; // 0x54
    u8 pad58[0x10d4];
    TurretPad *pad; // 0x112c
    u8 pad1130[0x2c];
};

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 a);
extern TurretCandidate *player;

struct Unklb1x_661_d60Obj {
    Unklb1x_661_d60Obj *next; // 0x0
    u8 pad04[0x20];
    char *data; // 0x24
};

struct Unklb1x_661_d60Set {
    u8 pad00[0x1c];
    Unklb1x_661_d60Obj *objects; // 0x1c
};

struct Unklb1x_661_d60Pad {
    void *bound_pad;
};

struct Unklb1x_661_d60Player {
    u8 pad00[0x1fc];
    u32 flags; // 0x1fc
    u8 pad200[0xf2c];
    Unklb1x_661_d60Pad *pad; // 0x112c
};

i32 qrand(void);

void GameCam_Judder(struct GAMECAMERA_s *, float, int, struct nuvec_s *);
typedef void (*GameCam_Judder_fn)(void *camera, f32 amount, i32 axis, nuvec_s *source);

void FUN_0078ed80(f32 strength, f32 duration, i32 frames, i32 a);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);

void FUN_00913150(struct GameAnimSetIndy *, struct nuvec_s *, float *, int, int, int, int, int);
typedef i32 (*FUN_00913150_fn)(GAMEANIMSET_s *set, nuvec_s *a, f32 *b, f32 *c, i32 d, i32 e, i32 f);

void FUN_008c0d70(__int64, int, int, int, struct nuvec_s *, struct nuvec_s *, float, int, float, float, int, int, int);
typedef void (*FUN_008c0d70_fn)(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused,
                                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);

void Hint_SetComplete(i32 id);
void NewBuzz(nupad_s *pad, f32 duration, i32 a);
extern "C" nuvec_s v010;
extern i32 g_unk00ec6688;
extern "C" Unklb1x_661_d60Player *Player[];

i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage) {
    f32 judder;
    Unklb1x_661_d60Obj *object;
    nuvec_s centre;
    nuvec_s position;
    nuvec_s direction;
    char *t = (char *)turret;
    if ((*(u16 *)(t + 0x4e) & 2) == 0) {
        return 1;
    }
    if (damage != 0 && (i8)t[0x190] > 0) {
        if (damage == -1) {
            t[0x190] = 0;
        } else {
            t[0x190] = (u8)(t[0x190] - (u8)damage);
        }
    } else {
        return 0;
    }
    if ((i8)t[0x190] <= 0) {
        t[0x190] = 0;
        judder = qrand() < 0x8000 ? 0.4f : -0.4f;
        ((GameCam_Judder_fn)GameCam_Judder)((*(void **)&GameCam), judder, 2, NULL);
        FUN_0078ed80(1.0f, 0.0f, 0, 0);
        if (*(u32 *)(t + 0x16c) & 0x2000) {
            *(u16 *)(t + 0x4e) |= 0x10;
        } else {
            *(u16 *)(t + 0x4e) |= 0x20;
            ((FUN_009139b0_fn)FUN_009139b0)(*(void **)(t + 0x88), 0);
            Unklb1x_661_d60Set *set = *(Unklb1x_661_d60Set **)(t + 0x88);
            if (set != NULL) {
                for (object = set->objects; object != NULL; object = object->next) {
                    if (object->data[1] == 3) {
                        NuSpecialSetVisibility((char *)object + 4, 1);
                    }
                }
            }
        }
        if (*(i16 *)(t + 0x124) != -1) {
            GizmoBlowUpTypeBlowUp((WORLDINFO_s *)world, *(i16 *)(t + 0x124),
                                  NuSpecialGetDrawPos((nuhspecial_s *)(*(char **)(t + 0x1c) + 4)));
        }
        centre = *(nuvec_s *)(t + 0x24);
        ((FUN_00913150_fn)FUN_00913150)((GAMEANIMSET_s *)(*(void **)(t + 0x88)), &centre, NULL, 0, 2, 1, 1);
        if (*(u16 *)(t + 0x138) != 0xffff) {
            GameAudio_PlaySfxById(*(i16 *)(t + 0x138), &centre, 0, 0);
        }
        if (*(u16 *)(t + 0x10c) != 0 && ((*(u16 *)(t + 0x4e) & 0x400) == 0 || (*(u32 *)(t + 0x16c) & 0x40000) != 0)) {
            lij1_fn_NuVecAdd(&position, &centre, (nuvec_s *)(t + 0x114));
            NuVecRotateX(&direction, &v010, *(u16 *)(t + 0x110));
            NuVecRotateY(&direction, &direction, *(u16 *)(t + 0x112));
            ((FUN_008c0d70_fn)FUN_008c0d70)(*(u16 *)(t + 0x10c), 0, 0, 0, &position, &direction, 2.0f, -1, *(f32 *)(t + 0x120), 2000000.0f,
                                            NULL, 1, 0);
            *(u16 *)(t + 0x4e) |= 0x400;
        }
        if ((*(u32 *)(t + 0x16c) & 0x4000) && !(*(u32 *)(t + 0x16c) & 0x10) && g_unk00ec6688 != -1) {
            Hint_SetComplete(g_unk00ec6688);
        }
    } else if (player != -1 && (Player[player]->flags & 0x80) != 0) {
        NewBuzz((nupad_s *)Player[player]->pad->bound_pad, 0.1f, 0);
    }
    return 1;
}

typedef struct GIZMOSYS_s GIZMOSYS;
