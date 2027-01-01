// from lij1 gameapi/gizturret_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stdlib.h>
struct BOLT_s;
struct BTWorld_s;
struct BoltObj_s;
struct NUANGVEC;
struct TurretCandidateData;
struct BTWorld_s;
typedef struct GIZMO_s GIZMO;
struct NUANGVEC;
typedef i32 NUANG;
NUANG NuAngAdd(NUANG a, NUANG b);
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
void NuVecInvMtxRotate(NUVEC *dst, NUVEC *src, struct numtx_s *matrix);

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nuhspecial_s NUHSPECIAL;
struct GIZMOSYS_s;

struct WORLDINFO_s {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0x51f8];
};

extern WORLDINFO_s *WORLD;
extern "C" f32 FUN_0092e990(f32 f);

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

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
} NUMTX;

void FUN_006238f0(struct numtx_s *, int *);
typedef void (*FUN_006238f0_fn)(NUMTX *, struct NUANGVEC *);

void NuMtxSetTranslation(NUMTX *matrix, NUVEC *translation);
void NuMtxMul(NUMTX *matrix, NUMTX *left, NUMTX *right);
void NuMtxPreTranslate(NUMTX *matrix, NUVEC *translation);
extern "C" void lij1_fn_NuMtxPreRotateX(NUMTX *, NUANG);
void NuMtxPreRotateY(NUMTX *, NUANG);

typedef struct AREADATA_s {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
    u8 index;  // 0xc4
    u8 padc5[0x3];
} AREADATA;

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
    u8 pad00[0x1c];
    char *anim1c;     // 0x1c
    char *anim20;     // 0x20
    nuvec_s position; // 0x24
    nuvec_s v30;      // 0x30
    nuvec_s v3c;      // 0x3c
    nuvec_s v48;      // 0x48
    u8 pad54[0x64];
    i32 pitch;                          // 0xb8
    i32 i58;                            // 0xbc
    i32 i5c;                            // 0xc0
    i32 yaw;                            // 0xc4
    i32 i64;                            // 0xc8
    i32 i68;                            // 0xcc
    i32 i6c;                            // 0xd0
    i32 i70;                            // 0xd4
    nuvec_s v74[4];                     // 0xd8
    numtx_s mtxa4;                      // 0x108
    void *opponent;                     // 0x148
    struct TurretCandidate *controller; // 0x14c
    f32 fec;                            // 0x150
    f32 ff0;                            // 0x154
    u8 pad158[0x4];
    f32 fire_cooldown; // 0x15c
    f32 ffc;           // 0x160
    f32 f100;          // 0x164
    f32 f104;          // 0x168
    u32 flags108;      // 0x16c
    u8 pad170[0x7e];
    i16 sfx126;       // 0x1ee
    i16 s128;         // 0x1f0
    i16 sfx12a;       // 0x1f2
    i8 opponent_type; // 0x1f4
    char b12d;        // 0x1f5
    u8 pad1f6[0x2];
    u8 b130; // 0x1f8
    u8 pad1f9[0x3];
    i16 s134; // 0x1fc
    u8 pad1fe[0x4];
    u16 b0 : 1;      // 0x202
    u16 active : 1;  // 0x202
    u16 visible : 1; // 0x202
    u16 b3 : 1;      // 0x202
    u16 b4 : 1;      // 0x202
    u16 b5 : 1;      // 0x202
    u16 b6 : 1;      // 0x202
    u16 b7 : 1;      // 0x202
    u16 b8 : 1;      // 0x202
    u16 b9 : 1;      // 0x202
    u16 b10 : 1;     // 0x202
    u16 b11 : 1;     // 0x202
    u16 b12 : 1;     // 0x202
    u16 b13 : 1;     // 0x202
} GIZTURRET_s;

typedef struct GIZTURRETSYS_s {
    GIZTURRET_s *turrets; // 0x0
    u8 pad04[0x4];
    u16 count; // 0x8
    u8 pad0a[0x2];
    i8 opponent_cursor; // 0xc
    u8 pad0d[0x3];
} GIZTURRETSYS_s;

static void Unk_lb1x0065fa80(numtx_s *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    ((FUN_006238f0_fn)FUN_006238f0)(m, (NUANGVEC *)a);
}

struct nuhspecial_s;
extern "C" i32 lij1_fn_NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" numtx_s *FUN_00807b20(nuhspecial_s *sp);
char *GizTurret_FindTargetObject(void *unused, char *turret);

void GizTurret_CalculateInterceptVector(nuvec_s *origin, numtx_s *matrix, nuvec_s *target, nuvec_s *velocity, f32 speed,
                                        nuvec_s *intercept_out, nuvec_s *velocity_out, u32 fallback);

struct TurretPad {
    u8 pad00[0x4];
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x20];
    f32 input_direction_z; // 0x2c
    f32 input_direction_x; // 0x30
};

struct TurretCandidate {
    u8 pad00[0x4c];
    u32 b0_6 : 7;          // 0x4c
    u32 player_active : 1; // 0x4c
    u8 pad50[0x68];
    TurretCandidateData *data; // 0xb8
    u8 padbc[0x10];
    nuvec_s velocity; // 0xcc
    u8 padd8[0x1658];
    TurretPad *pad; // 0x1730
    u8 pad1734[0x34];
    void *rider; // 0x1768
    u8 pad176c[0x884];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x18f];
    u8 model_draw_result; // 0x218b
};

struct BoltTypeKw_s;

struct TurretUpdateBoltType {
    u8 pad00[0x10];
    f32 speed; // 0x10
    u8 pad14[0x28];
    i32 spread; // 0x3c
};

struct TurretBolt {
    u8 pad00[0x138];
    u64 flags; // 0x138
};

struct BoltTypeIndy *FUN_00860550(int, struct WORLDINFO_s *);
typedef BoltTypeKw_s *(*FUN_00860550_fn)(i32 id, BTWorld_s *world);

struct bolt_s;
bolt_s *Bolt_Add(BoltObj_s *owner, nuvec_s *position, numtx_s *matrix, i32 type_id, u32 hit_flags);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern "C" i32 NuSpecialGetOnScreenFn(nuhspecial_s *special);

void NuMtxPreRotateX(struct numtx_s *, int);
typedef void (*NuMtxPreRotateX_fn)(nuhspecial_s *special);

f32 NuRandFloat(void);
extern "C" f32 FUN_0092ec40(f32 x, f32 y);
i32 NuAngAdd(i32 a, i32 b);
i32 qrand(void);
u16 SeekRot(u16 current, u16 target, f32 rate);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
extern "C" i32 lij1_fn_IsSfxLooping(i32 id);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 a);
extern u32 g_unk00ec63c4;
extern f32 g_unk00ed1924;
extern u16 g_unk00ed1950;
extern i32 MiniCutCam;
extern u16 temp_xrot;
extern u16 temp_yrot;
extern struct GameObject_s *player;
extern struct GameObject_s *player2;
extern i32 g_unk0105d1dc;

void GizTurrets_Update(void *context, void *system_ptr, f32 frame_time) {
    numtx_s fallback_draw;
    numtx_s fallback_base;
    nuvec_s local_direction;
    numtx_s muzzle_matrix;
    numtx_s direction_matrix;
    nuvec_s direction;
    i32 should_fire;
    GIZTURRETSYS_s *system = static_cast<GIZTURRETSYS_s *>(system_ptr);
    if (system != NULL) {
        GIZTURRET_s *turret = system->turrets;
        for (i32 index = 0; index < system->count; ++index, ++turret) {
            turret->b7 = 0;
            u32 rotation_sound_playing = turret->b11;
            turret->b11 = 0;
            if (turret->visible) {
                if (turret->active) {
                    if (!turret->b5) {
                        TurretUpdateBoltType *bolt_type =
                            (TurretUpdateBoltType *)((FUN_00860550_fn)FUN_00860550)(turret->b12d, (BTWorld_s *)context);
                        TurretCandidate *autoaim_target = NULL;
                        should_fire = 0;
                        numtx_s *primary_draw;
                        numtx_s *primary_base;
                        numtx_s *secondary_draw;
                        numtx_s *secondary_base;
                        numtx_s *reference;
                        u16 home_yaw = 0;
                        if (turret->anim1c != NULL && lij1_fn_NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4))) {
                            primary_draw = NuSpecialGetDrawMtx((nuhspecial_s *)(turret->anim1c + 4));
                            primary_base = FUN_00807b20((nuhspecial_s *)(turret->anim1c + 4));
                            if (turret->anim20 != NULL && lij1_fn_NuSpecialExistsFn((nuhspecial_s *)(turret->anim20 + 4))) {
                                secondary_base = FUN_00807b20((nuhspecial_s *)(turret->anim20 + 4));
                                secondary_draw = NuSpecialGetDrawMtx((nuhspecial_s *)(turret->anim20 + 4));
                                reference = secondary_base;
                            } else {
                                secondary_base = NULL;
                                secondary_draw = NULL;
                                reference = primary_base;
                            }
                        } else {
                            NuMtxSetTranslation(&fallback_draw, &turret->position);
                            lij1_fn_NuMtxPreRotateX(&fallback_draw, turret->pitch);
                            NuMtxPreRotateY(&fallback_draw, turret->yaw);
                            NuMtxSetTranslation(&fallback_base, &turret->position);
                            NuMtxPreRotateY(&fallback_base, turret->s128);
                            home_yaw = turret->s128;
                            primary_draw = &fallback_draw;
                            reference = &fallback_base;
                            primary_base = NULL;
                            secondary_base = NULL;
                            secondary_draw = NULL;
                        }
                        turret->fire_cooldown -= frame_time;
                        if (turret->fire_cooldown < 0.0f) {
                            turret->fire_cooldown = 0.0f;
                        }
                        i32 desired_pitch = 0;
                        i32 desired_yaw = static_cast<i16>(home_yaw);
                        if (turret->controller != NULL) {
                            TurretCandidate *controller = turret->controller;
                            if (controller->rider != NULL && controller->player_active) {
                                TurretPad *pad = controller->pad;
                                f32 pitch_rate = -pad->input_direction_x * turret->f100;
                                if (pitch_rate < 0.0f) {
                                    desired_pitch = turret->i58;
                                    pitch_rate = -pitch_rate;
                                } else if (pitch_rate > 0.0f) {
                                    desired_pitch = turret->i5c;
                                } else {
                                    desired_pitch = turret->pitch;
                                }
                                f32 yaw_rate = -pad->input_direction_z * turret->f104;
                                if (yaw_rate < 0.0f) {
                                    desired_yaw = turret->i64;
                                    yaw_rate = -yaw_rate;
                                } else if (yaw_rate > 0.0f) {
                                    desired_yaw = turret->i68;
                                } else {
                                    desired_yaw = turret->yaw;
                                }
                                turret->pitch = SeekRot(turret->pitch, desired_pitch, pitch_rate);
                                turret->yaw = SeekRot(turret->yaw, desired_yaw, yaw_rate);
                                if (turret->fire_cooldown > 0.0f && (turret->controller->pad->buttons_pressed & g_unk00ec63c4)) {
                                    if (turret->fire_cooldown > turret->ffc * g_unk00ed1924) {
                                        turret->fire_cooldown = turret->ffc * g_unk00ed1924;
                                    }
                                    turret->b6 = 1;
                                }
                                if (turret->fire_cooldown == 0.0f &&
                                    ((turret->controller->pad->buttons_held & g_unk00ec63c4) || (turret->b6))) {
                                    should_fire = 1;
                                    if (turret->b6) {
                                        turret->fire_cooldown = turret->ffc * g_unk00ed1924;
                                    } else {
                                        turret->fire_cooldown = turret->ffc;
                                    }
                                    turret->b6 = 0;
                                    if (turret->flags108 & 0x200) {
                                        autoaim_target = (TurretCandidate *)GizTurret_FindTargetObject(turret, (char *)primary_draw);
                                    }
                                }
                            } else {
                                turret->pitch = SeekRot(turret->pitch, 0, turret->f100);
                                turret->yaw = SeekRot(turret->yaw, desired_yaw, turret->f104);
                                turret->b6 = 0;
                            }
                        } else {
                            nuvec_s *target_velocity = NULL;
                            nuvec_s *target_position = NULL;
                            f32 distance;
                            if (!turret->b3) {
                                if (turret->b4) {
                                    desired_pitch = turret->i6c;
                                    desired_yaw = turret->i70;
                                } else if ((turret->flags108 & 0xc0) == 0xc0) {
                                    if (!((turret->flags108 & 0x100) && turret->anim1c != NULL &&
                                          lij1_fn_NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4)) &&
                                          !NuSpecialGetOnScreenFn((nuhspecial_s *)(turret->anim1c + 4)))) {
                                        if (turret->fire_cooldown == 0.0f) {
                                            turret->fire_cooldown = (NuRandFloat() + 0.5f) * turret->ffc;
                                            should_fire = 1;
                                        }
                                    }
                                } else {
                                    if (turret->opponent != NULL) {
                                        switch (turret->opponent_type) {
                                            case 0: {
                                                TurretCandidate *target = static_cast<TurretCandidate *>(turret->opponent);
                                                target_position = &target->collision_position;
                                                target_velocity = &target->velocity;
                                                distance = NuVecDistSqr(target_position, &turret->v3c, &local_direction);
                                                break;
                                            }
                                            case 1:
                                                target_position = reinterpret_cast<nuvec_s *>(static_cast<u8 *>(turret->opponent) + 0x11c);
                                                distance = NuVecDistSqr(target_position, &turret->v3c, &local_direction);
                                                break;
                                            case 2:
                                                target_position = static_cast<nuvec_s *>(turret->opponent);
                                                distance = NuVecDistSqr(target_position, &turret->v3c, &local_direction);
                                                break;
                                        }
                                    } else {
                                        // The original performs this initial home seek before the
                                        // common aiming seek.
                                        turret->pitch = SeekRot(turret->pitch, 0, turret->f100);
                                        turret->yaw = SeekRot(turret->yaw, home_yaw, turret->f104);
                                        turret->b6 = 0;
                                    }
                                    if (target_position != NULL) {
                                        u32 player_controlled = 0;
                                        if (turret->controller != NULL) {
                                            player_controlled = 1;
                                        }
                                        if ((turret->flags108 & 0x200) && target_velocity != NULL && bolt_type != NULL) {
                                            GizTurret_CalculateInterceptVector((nuvec_s *)&reference->m30, primary_draw, target_position,
                                                                               target_velocity, bolt_type->speed, &direction, NULL,
                                                                               player_controlled);
                                        } else {
                                            NuVecSub(&direction, target_position, (nuvec_s *)&reference->m30);
                                        }
                                        if ((turret->flags108 & 0xc0) != 0xc0) {
                                            NuVecInvMtxRotate(&local_direction, &direction, reference);
                                            if (!(turret->flags108 & 0x80)) {
                                                i32 angle =
                                                    static_cast<i32>(FUN_0092ec40(-local_direction.x, -local_direction.z) * 10430.378f);
                                                desired_yaw = NuAngAdd(angle, 0);
                                                if (turret->i64 != 0 && desired_yaw > turret->i64) {
                                                    desired_yaw = turret->i64;
                                                } else if (turret->i68 != 0 && desired_yaw < turret->i68) {
                                                    desired_yaw = turret->i68;
                                                }
                                            }
                                            if (!(turret->flags108 & 0x40)) {
                                                NuVecRotateY(&local_direction, &local_direction, -desired_yaw);
                                                if (secondary_base != NULL) {
                                                    local_direction.y -= turret->mtxa4.m31;
                                                    NuVecInvMtxRotate(&local_direction, &local_direction, &turret->mtxa4);
                                                    local_direction.y -= turret->v74[0].y;
                                                }
                                                f32 length = FUN_0092e990(local_direction.x * local_direction.x +
                                                                          local_direction.z * local_direction.z);
                                                i32 angle = static_cast<i32>(FUN_0092ec40(local_direction.y, length) * 10430.378f);
                                                desired_pitch = NuAngAdd(angle, 0);
                                                if (turret->i58 != 0 && desired_pitch > turret->i58) {
                                                    desired_pitch = turret->i58;
                                                } else if (turret->i5c != 0 && desired_pitch < turret->i5c) {
                                                    desired_pitch = turret->i5c;
                                                }
                                            }
                                        }
                                        if (!((turret->flags108 & 0x100) && turret->anim1c != NULL &&
                                              lij1_fn_NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4)) &&
                                              !NuSpecialGetOnScreenFn((nuhspecial_s *)(turret->anim1c + 4)))) {
                                            if (distance < turret->ff0 * turret->ff0 && turret->fire_cooldown == 0.0f) {
                                                turret->fire_cooldown = (NuRandFloat() + 0.5f) * turret->ffc;
                                                should_fire = 1;
                                            }
                                        }
                                    }
                                }
                            }
                            if (!(turret->anim1c != NULL && lij1_fn_NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4)))) {
                                desired_yaw = NuAngAdd(desired_yaw, turret->s128);
                            }
                            if (turret->flags108 & 0x400) {
                                turret->pitch = desired_pitch;
                                turret->yaw = desired_yaw;
                            } else {
                                turret->pitch = SeekRot(turret->pitch, desired_pitch, turret->f100);
                                turret->yaw = SeekRot(turret->yaw, desired_yaw, turret->f104);
                            }
                        }
                        if (turret->anim1c != NULL && lij1_fn_NuSpecialExistsFn((nuhspecial_s *)(turret->anim1c + 4))) {
                            if (secondary_base != NULL) {
                                *secondary_draw = *secondary_base;
                                if (turret->yaw != 0) {
                                    NuMtxPreRotateY(secondary_draw, turret->yaw);
                                }
                                NuMtxMul(primary_draw, &turret->mtxa4, secondary_draw);
                                if (turret->pitch != 0 && !(turret->flags108 & 0x40)) {
                                    lij1_fn_NuMtxPreRotateX(primary_draw, turret->pitch);
                                }
                            } else {
                                *primary_draw = *primary_base;
                                if (turret->yaw != 0) {
                                    NuMtxPreRotateY(primary_draw, turret->yaw);
                                }
                                if (turret->pitch != 0 && !(turret->flags108 & 0x40)) {
                                    lij1_fn_NuMtxPreRotateX(primary_draw, turret->pitch);
                                }
                            }
                        }
                        if (turret->anim1c != NULL) {
                            ((NuMtxPreRotateX_fn)NuMtxPreRotateX)((nuhspecial_s *)(turret->anim1c + 4));
                        }
                        if (turret->anim20 != NULL) {
                            ((NuMtxPreRotateX_fn)NuMtxPreRotateX)((nuhspecial_s *)(turret->anim20 + 4));
                        }
                        if (turret->sfx126 != -1) {
                            nuvec_s *position = (nuvec_s *)&reference->m30;
                            if ((*(TurretCandidate **)&player) != NULL) {
                                bool nearby = WORLD->area != NULL && (WORLD->area->flags & 1);
                                if (!nearby) {
                                    f32 delta_x = position->x - (*(TurretCandidate **)&player)->collision_position.x;
                                    f32 delta_y = position->y - (*(TurretCandidate **)&player)->collision_position.y;
                                    f32 delta_z = position->z - (*(TurretCandidate **)&player)->collision_position.z;
                                    nearby = delta_x * delta_x + delta_y * delta_y + delta_z * delta_z < 9.0f &&
                                             (*(TurretCandidate **)&player)->model_draw_result != 0;
                                    if (!nearby && (*(TurretCandidate **)&player2) != NULL) {
                                        f32 delta_x = position->x - (*(TurretCandidate **)&player2)->collision_position.x;
                                        f32 delta_y = position->y - (*(TurretCandidate **)&player2)->collision_position.y;
                                        f32 delta_z = position->z - (*(TurretCandidate **)&player2)->collision_position.z;
                                        nearby = delta_x * delta_x + delta_y * delta_y + delta_z * delta_z < 9.0f &&
                                                 (*(TurretCandidate **)&player2)->model_draw_result != 0;
                                    }
                                }
                                // These are absolute differences of unsigned angles, not
                                // wrapped rotation differences.
                                if (nearby && (abs((static_cast<u16>(desired_pitch)) - (static_cast<u16>(turret->pitch))) > g_unk00ed1950 ||
                                               abs((static_cast<u16>(desired_yaw)) - (static_cast<u16>(turret->yaw))) > g_unk00ed1950)) {
                                    if (!rotation_sound_playing || lij1_fn_IsSfxLooping(turret->sfx126)) {
                                        GameAudio_PlaySfxById(turret->sfx126, position, 0, 0);
                                    }
                                    turret->b11 = 1;
                                }
                            }
                        }
                        if (should_fire && bolt_type != NULL && (MiniCutCam == 0 || turret->b12) && (turret->flags108 & 0x4000) == 0) {
                            if (turret->sfx12a != -1) {
                                GameAudio_PlaySfxById(turret->sfx12a, (nuvec_s *)&reference->m30, 0, 0);
                                g_unk0105d1dc = 1;
                            }
                            i32 scatter_pitch;
                            i32 scatter_yaw;
                            if (bolt_type->spread != 0) {
                                scatter_pitch = (i32)((f64)bolt_type->spread - (f64)bolt_type->spread * NuRandFloat() * 2.0) / 2;
                                scatter_yaw = (i32)((f64)bolt_type->spread - (f64)bolt_type->spread * NuRandFloat() * 2.0);
                            } else {
                                scatter_pitch = 0;
                                scatter_yaw = 0;
                            }
                            i32 sound_muzzle;
                            if (turret->b130 != 0) {
                                sound_muzzle = qrand() / (65535 / turret->b130 + 1);
                            } else {
                                sound_muzzle = 0;
                            }
                            turret->b7 = 1;
                            for (i32 muzzle = 0; muzzle < turret->b130; ++muzzle) {
                                nuvec_s *offset = &turret->v74[muzzle];
                                muzzle_matrix = *primary_draw;
                                if (offset->x != 0.0f || offset->y != 0.0f || offset->z != 0.0f) {
                                    NuMtxPreRotateY(&muzzle_matrix, 0x8000);
                                    NuMtxPreTranslate(&muzzle_matrix, offset);
                                }
                                direction_matrix = *primary_draw;
                                if (turret->flags108 & 0x40) {
                                    lij1_fn_NuMtxPreRotateX(&direction_matrix, turret->pitch);
                                }
                                NuMtxPreRotateY(&direction_matrix, 0x8000);
                                if (bolt_type->spread != 0) {
                                    lij1_fn_NuMtxPreRotateX(&direction_matrix, scatter_pitch);
                                    NuMtxPreRotateY(&direction_matrix, scatter_yaw);
                                }
                                if (autoaim_target != NULL) {
                                    f32 speed = bolt_type->speed;
                                    u32 player_controlled = 0;
                                    if (turret->controller != NULL) {
                                        player_controlled = 1;
                                    }
                                    GizTurret_CalculateInterceptVector((nuvec_s *)&muzzle_matrix.m30, primary_draw,
                                                                       &autoaim_target->collision_position, &autoaim_target->velocity,
                                                                       speed, &direction, NULL, player_controlled);
                                    FindAnglesXY(&direction, NULL, NULL);
                                    Unk_lb1x0065fa80(&direction_matrix, temp_xrot, temp_yrot);
                                }
                                i32 flags = turret->controller != NULL ? 4 : 2;
                                if (muzzle != sound_muzzle) {
                                    g_unk0105d1dc = 1;
                                }
                                TurretBolt *bolt =
                                    (TurretBolt *)Bolt_Add(NULL, (nuvec_s *)&muzzle_matrix.m30, &direction_matrix, turret->b12d, flags);
                                if (bolt != NULL && (turret->flags108 & 0x8000)) {
                                    bolt->flags |= 0x10;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
