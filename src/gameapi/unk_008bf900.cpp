// from lb1 gameapi/unk_006334f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
class FadeBase;
struct Owner00652b90;
struct SUPERCOUNTER;
extern "C" f32 NuFsqrt(f32 f);
float NuFmod(float a, float b);

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);

struct FADETYPE {
    i32 type;
};

struct GIZMOPICKUPTYPE_s {
    u8 pad00[0x1f92];
    u8 flags; // 0x1f92
    u8 pad1f93;
};

struct GIZMOPICKUPSYS_s;
extern GIZMOPICKUPSYS_s *GizmoPickupSys;

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u32 update_count; // 0xc
};

extern TIMER_s GameTimer;
typedef struct nuvec_s NUVEC;
struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern GAMECAMERA_s *GameCam;

struct FADETYPE;

struct FADEINFO_s {
    u8 pad00[0x4];
    f32 fade; // 0x4
    u8 pad08[0x8];
    u32 flags; // 0x10
};

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;

typedef struct GAMECAMERA_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x118];
} GAMECAMERA;

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x0
    u8 pad04[0x4];
    u16 count; // 0x8
    u8 pad0a[0x2];
    i8 type_c; // 0xc
    u8 pad0d;
    i8 type_e; // 0xe
    u8 pad0f;
};

struct WORLDINFO_s;
struct MISSIONSYS_s;
f32 NuFmod(f32 a, f32 b);
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
i32 Missions_PickupsOff(MISSIONSYS_s *ms);

struct Unk636d00Obj {
    u8 pad00[0x5224];
};

struct SC_COUNTER;

struct Unk636930Gizmo {
    u8 pad00[0x1f84];
    u8 *object; // 0x1f84
    u8 pad1f88[0x2];
    u8 type_id; // 0x1f8a
    u8 pad1f8b;
};

struct SC_PICKUP {
    u8 pad00[0x4];
    Unk636930Gizmo *position_gizmo; // 0x4
};

struct SC_COUNTER *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world_, struct SC_PICKUP **pickup_out);

struct SUPERCOUNTER;

i32 SuperCounter_AnyCollected(struct SUPERCOUNTER *counter_, WORLDINFO_s *world_);

extern i32 buildit_gizmotype_id;
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

struct Unk636930Item {
    u8 pad00[0x4];
    char name[8]; // 0x4
    u8 pad0c[0x30];
    nuvec_s position; // 0x3c
    u8 pad48[0x44];
    u16 flags; // 0x8c
    u8 pad8e[0x13];
    u8 type_index; // 0xa1
    u16 rotation;  // 0xa2
    f32 timer;     // 0xa4
};

struct Owner00652b90;
extern i32 MiniCutCam;
extern i32 turret_gizmotype_id;

void SuperCounters_ResetProcessed(struct Owner0090cdc0 *);
typedef void (*SuperCounters_ResetProcessed_fn)(Owner00652b90 *o);

SC_COUNTER *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world_, SC_PICKUP **pickup_out);

i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter, WORLDINFO_s *world);
void MiniKitDetector(nuvec_s *position);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

struct Unk636930Counter {
    u8 pad00[0x903];
    u8 processed_flags; // 0x903
};

struct Unk636930Type {
    u8 pad00[0x19];
    u8 disabled; // 0x19
    u8 pad1a[0x14];
    void (*update_fn)(Unk636d00Obj *, Unk636930Item *); // 0x2e
    u8 pad32[0x2];
};

extern f32 FRAMETIME;

void FUN_008bf900(Unk636d00Obj *world, Unk636930Item *pickup, i32 count, i32 play_nearby) {
    i32 detectors;
    i32 index;
    i32 eligible;
    i32 complete;
    f32 nearest_distance;
    nuvec_s *nearest;
    GIZMOPICKUPTYPE_s *type;
    SC_COUNTER *counter;
    SC_PICKUP *counter_pickup;
    Unk636930Gizmo *gizmo;
    i32 effect_flags;
    nuvec_s position;
    f32 distance;
    f32 timer;
    if (pickup == NULL || Missions_PickupsOff((MISSIONSYS_s *)MissionSys)) {
        return;
    }
    nearest_distance = 10000.0f;
    nearest = NULL;
    detectors = 0;
    if (play_nearby && FadeSys.fade == 0.0f && NuFmod(GameTimer.time_elapsed_mod_seconds, 0.2f) < (f64)0.1f) {
        if (Cheats_CheckFlags(0x400)) {
            detectors = 1;
        }
        if (Cheats_CheckFlags(0x80000)) {
            detectors |= 2;
        }
    }
    ((SuperCounters_ResetProcessed_fn)SuperCounters_ResetProcessed)((Owner00652b90 *)world);
    for (index = 0; index < count; ++index, ++pickup) {
        if (!(pickup->flags & 1)) {
            continue;
        }
        pickup->rotation += FRAMETIME * 16384.0;
        pickup->flags |= 0x8;
        if ((pickup->flags & 0x10) && GizmoPickupSys->type_c != -1) {
            type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
        } else if ((pickup->flags & 0x100) && GizmoPickupSys->type_e != -1) {
            type = &GizmoPickupSys->types[GizmoPickupSys->type_e];
        } else {
            type = &GizmoPickupSys->types[pickup->type_index];
        }
        if (!(pickup->flags & 8) && ((Unk636930Type *)type)->disabled == 0) {
            effect_flags = type->flags;
            if (effect_flags & 0x2c) {
                eligible = 1;
                counter = SuperCounter_FindFromNameAndLevel(pickup->name, (WORLDINFO_s *)world, &counter_pickup);
                if (counter != NULL) {
                    complete = 0;
                    if ((!(pickup->flags & 2) || !(pickup->flags & 4)) && !(((Unk636930Counter *)counter)->processed_flags & 1) &&
                        counter_pickup->position_gizmo != NULL) {
                        gizmo = counter_pickup->position_gizmo;
                        if (gizmo->type_id == turret_gizmotype_id) {
                            if (gizmo->object[0x13a] & 0x8) {
                                complete = 1;
                            }
                        } else if (gizmo->type_id == buildit_gizmotype_id) {
                            if (gizmo->object[0xa0] & 1) {
                                complete = 1;
                            }
                        } else if (gizmo->type_id == buildit_gizmotype_id) {
                            if (gizmo->object[0x71] == 2) {
                                complete = 1;
                            }
                        }
                    }
                    if (complete || SuperCounter_AnyCollected((SUPERCOUNTER *)counter, (WORLDINFO_s *)world) ||
                        ((((Unk636930Counter *)counter)->processed_flags & 1) && (((Unk636930Counter *)counter)->processed_flags & 2))) {
                        eligible = 0;
                    }
                    ((Unk636930Counter *)counter)->processed_flags |= 2;
                }
                if (eligible) {
                    if (((detectors & 1) && (effect_flags & 4)) || ((detectors & 2) && (effect_flags & 8))) {
                        position.x = pickup->position.x;
                        position.y = pickup->position.y + 0.2f;
                        position.z = pickup->position.z;
                        MiniKitDetector(&position);
                    }
                    if (play_nearby) {
                        distance = NuVecDistSqr(&pickup->position, &GameCam->position, NULL);
                        if (distance < nearest_distance) {
                            nearest_distance = distance;
                            nearest = &pickup->position;
                        }
                    }
                }
            }
        }
        if (pickup->timer > 0.0f) {
            if (pickup->timer <= 2.0f) {
                if (pickup->timer <= 0.0f) {
                    pickup->flags &= ~2;
                } else if (GameTimer.update_count % 6 >= 3) {
                    pickup->flags &= ~0x8;
                }
            }
            if (MiniCutCam != 2) {
                timer = pickup->timer - FRAMETIME;
                pickup->timer = timer;
                if (timer < 0.0f) {
                    pickup->flags &= ~1;
                }
            }
        }
        if (((Unk636930Type *)type)->disabled == 0 && !(pickup->flags & 8) && (pickup->flags & 2) && (pickup->flags & 4) &&
            ((Unk636930Type *)type)->update_fn != NULL) {
            ((Unk636930Type *)type)->update_fn(world, pickup);
        }
    }
    if (nearest != NULL) {
        f32 volume = 1.0f - NuFsqrt(nearest_distance) / 10.0;
        if (volume < 0.1f) {
            volume = 0.1f;
        }
        GameAudio_PlaySfxAndSetVolume(0x37, nearest, volume);
    }
}
