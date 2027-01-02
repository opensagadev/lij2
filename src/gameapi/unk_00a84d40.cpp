// from saga-pc gameapi/objectsall.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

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

    u8 pad0c[0x10];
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

void NuMtxPreRotateX(NUMTX *, NUANG);
void NuMtxPreRotateY(NUMTX *, NUANG);
void NuMtxPreRotateZ(NUMTX *, NUANG);
extern "C" void NuMtxAlignY(NUMTX *m, NUVEC *v);
extern "C" void NuMtxLookAtY(NUMTX *m, NUVEC *point);
extern "C" void saga_fn_NuMtxLookAtZ(NUMTX *m, NUVEC *point);
struct PART;
typedef void (*PART_ACTION)(struct PART *);

struct nulstnode_s *NuLstGetByIdx(struct nulst_s *, int);
typedef i32 (*NuLstGetByIdx_fn)(i32 id, NUVEC *position);

struct NUVEC4;
typedef void (*PART_MOVE)(struct PART *, f32);
#define PART_IN_USE 0x1
#define PART_FLAG_DIE_WHEN_STOPPED 0x1
#define PART_FLAG_COLLIDE_WITH_CHARACTERS 0x2
#define PART_FLAG_ROTATE_RANDOMLY 0x80
#define PART_FLAG_NO_BOUNCE 0x100
#define PART_FLAG_IGNORE_TERRAIN 0x400
#define PART_FLAG_FACE_MOVEMENT 0x800
#define PART_FLAG_DISABLE_DRAW 0x1000
#define PART_FLAG_ORDERED_ROTATE_RANDOMLY 0x100000
#define PART_FLAG_DEBRIS_STOPS_WITH_PART 0x200000

typedef struct PART {
    u8 pad00[0x4];

    // size 0x220

    union { // size 0x40
        NUMTX transform;

        struct {                       // size 0x40
            u8 transform_prefix[0x30]; // 0x000
            NUVEC position;            // 0x030
            f32 transform_m33;         // 0x03c
        };
    }; // 0x000

    NUMTX previous_transform; // 0x44
    NUVEC velocity;           // 0x84
    NUVEC collision_min;      // 0x90
    NUVEC collision_max;      // 0x9c
    NUVEC impact_position;    // 0xa8
    NUVEC impact_normal;      // 0xb4
    u8 padc0[0x20];
    f32 radius;      // 0xe0
    f32 glow_radius; // 0xe4
    u8 pade8[0x4];
    f32 gravity;        // 0xec
    f32 bounce;         // 0xf0
    f32 cutoff_height;  // 0xf4
    f32 time_of_impact; // 0xf8
    f32 time_step;      // 0xfc
    f32 scale_time;     // 0x100
    f32 time_remaining; // 0x104
    u8 pad108[0x4];

    union { // size 0x4
        u32 flags;

        struct {                       // size 0x4
            u32 : 3;                   // 0x108:0
            u32 damage_characters : 1; // 0x108:3 (PART_FLAG_DAMAGE_CHARACTERS)
            u32 : 28;                  // 0x108:4
        };
    }; // 0x108

    u8 pad110[0x18];
    /* rotation speeds (x, y, z) and the random spin of the part */
    i32 spin_rates[5];
    u8 pad13c[0xa];
    u8 rotation_axes[2]; // 0x146

    union { // size 0x4
        u32 active;

        struct {                        // size 0x4
            u32 : 1;                    // 0x144:0
            u32 stopped : 1;            // 0x144:1 it has stopped moving
            u32 impact_pending : 1;     // 0x144:2 CastPart found an impact within this step
            u32 : 1;                    // 0x144:3
            u32 impact_on_platform : 1; // 0x144:4 the pending impact is on a platform (platform_id)
            u32 scale_state : 2;        // 0x144:5 1: growing, 2: shrinking
            u32 : 1;                    // 0x144:7
            u32 below_cutoff : 1;       // 0x144:8 fell below its cutoff height
            u32 : 23;                   // 0x144:9
        };
    }; // 0x144

    u8 pad14c[0x64];
    PART_ACTION callback_1ac; // 0x1b0
    PART_MOVE move_fn;        // 0x1b4
    u8 pad1b8[0x4];
    PART_ACTION impact_fn;    // 0x1bc
    PART_ACTION collision_fn; // 0x1c0
    u8 pad1c4[0x4];
    PART_ACTION update_fn; // 0x1c8
    PART_ACTION stop_fn;   // 0x1cc
    u8 pad1d0[0xc];
    i32 *debris_handle;   // 0x1dc
    i32 *lighting_handle; // 0x1e0
    i32 effect_id_1e0;    // 0x1e4
    i32 effect_id_1e4;    // 0x1e8
    f32 trail_rate_a;     // 0x1ec
    f32 trail_rate_b;     // 0x1f0
    i32 effect_id_1f0;    // 0x1f4
    u8 pad1f8[0x4];
    i32 effect_id_1f8; // 0x1fc
    f32 effect_scale;  // 0x200
    u32 platform_id;   // 0x204
    u8 pad208[0x4];
    u8 first_frame; // 0x20c
    u8 pad20d[0x17];
} PART;

struct nuvec_s;
extern "C" f32 PARTSCALEUPTIME;
extern f32 partglobaltime;
extern "C" i32 part_platimpactcnt;
void PartTimeSlip(void);
void FUN_009ed6a0(void);
extern "C" void UpdatePartEmits(f32 time);
extern "C" i16 PartPlatformImpactList[4];
extern "C" f32 PartCollisionInterval;
extern "C" f32 PartStopSpeedSquared;
extern "C" void UpdateParts(f32 time);

void PartRandomizeSeedsUnk(char *);
typedef void (*PartRandomizeSeedsUnk_fn)(PART *);

void FUN_009ae2d0(char *);
typedef void (*FUN_009ae2d0_fn)(PART *);

extern struct PART_s *Part;
extern "C" void CastPart(PART *part, f32 time);
extern i32 MAXPARTS;
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void AddScaledFiniteShotDebrisEffect(i32 *, i32, NUVEC *, NUVEC *, NUVEC *, i32, f32);
void DebrisStatusAlwaysOff(i32 *handle);
void DebrisOrientationMtx(i32, NUMTX *);
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z, i16 y, NUMTX *orientation, f32 scale);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void saga_fn_KillPart(PART *, i32);
i32 AddFiniteShotPART(i32, NUVEC *, i32);
#pragma pack(push, 1)
#pragma pack(pop)

void KillPart(struct PART_s *, int);
typedef void (*KillPart_fn)(void *destination, const void *source, u32 count);

extern "C" void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result);

extern "C" NUMTX vumtx_identity;

static void saga_fn_PartRuntimeMatrixCopyPrivate(NUMTX *destination, NUMTX *source) {
    destination->m00 = source->m00;
    destination->m01 = source->m01;
    destination->m02 = source->m02;
    destination->m03 = source->m03;
    destination->m10 = source->m10;
    destination->m11 = source->m11;
    destination->m12 = source->m12;
    destination->m13 = source->m13;
    destination->m20 = source->m20;
    destination->m21 = source->m21;
    destination->m22 = source->m22;
    destination->m23 = source->m23;
    destination->m30 = source->m30;
    destination->m31 = source->m31;
    destination->m32 = source->m32;
    destination->m33 = source->m33;
}

extern "C" i32 PartRaycastsEnabledPrivate;
i32 AddFiniteShotPART(i32 effect, NUVEC *position, i32 count);

static void PartRuntimeMatrixSetIdentity(NUMTX *matrix) {
    saga_fn_PartRuntimeMatrixCopyPrivate(matrix, &vumtx_identity);
}

extern "C" void UpdateParts(f32 time) {
    i32 i;
    i32 axis;
    i32 angle;
    PART *part;
    partglobaltime += time;
    if (partglobaltime > 900.0f) {
        PartTimeSlip();
    }
    FUN_009ed6a0();
    part_platimpactcnt = 0;
    UpdatePartEmits(time);
    part = (*(PART **)&Part);
    for (i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->active & PART_IN_USE) == 0) {
            continue;
        }
        saga_fn_PartRuntimeMatrixCopyPrivate(&part->previous_transform, &part->transform);
        part->scale_time += time;
        if (part->stopped == 0) {
            f32 movement_time = time;
            if ((part->flags & PART_FLAG_IGNORE_TERRAIN) == 0) {
                if (part->time_of_impact <= movement_time) {
                    if (part->glow_radius < part->radius) {
                        part->scale_state = 1;
                    } else {
                        part->scale_state = 0;
                    }
                    if (part->impact_pending != 0) {
                        if ((part->flags & 0x80000) != 0 && part->impact_on_platform != 0 && part_platimpactcnt < 4) {
                            PartPlatformImpactList[part_platimpactcnt++] = part->platform_id;
                        }
                        if ((part->flags & PART_FLAG_NO_BOUNCE) != 0) {
                            part->stopped = 1;
                            if (part->stop_fn != NULL) {
                                part->stop_fn(part);
                            }
                            if ((part->flags & PART_FLAG_DIE_WHEN_STOPPED) != 0 || part->impact_on_platform != 0) {
                                saga_fn_KillPart(part, 0);
                            }
                        } else {
                            movement_time -= part->time_of_impact;
                            part->position.x = part->impact_position.x;
                            part->position.y = part->impact_position.y;
                            part->position.z = part->impact_position.z;
                            FullReflect(&part->impact_normal, &part->velocity, &part->velocity);
                            if ((part->flags & PART_FLAG_ROTATE_RANDOMLY) != 0) {
                                ((PartRandomizeSeedsUnk_fn)PartRandomizeSeedsUnk)(part);
                            }
                            if ((part->flags & PART_FLAG_ORDERED_ROTATE_RANDOMLY) != 0) {
                                ((FUN_009ae2d0_fn)FUN_009ae2d0)(part);
                            }
                            part->velocity.x *= part->bounce;
                            part->velocity.z *= part->bounce;
                            if (part->impact_normal.y > 0.5f) {
                                part->velocity.y *= part->bounce;
                                if (part->velocity.x * part->velocity.x + part->velocity.y * part->velocity.y +
                                        part->velocity.z * part->velocity.z <
                                    PartStopSpeedSquared) {
                                    part->stopped = 1;
                                    if (part->stop_fn != NULL) {
                                        part->stop_fn(part);
                                    }
                                    if ((part->flags & PART_FLAG_DIE_WHEN_STOPPED) != 0 || part->impact_on_platform != 0 ||
                                        part->below_cutoff != 0) {
                                        saga_fn_KillPart(part, 0);
                                    }
                                } else if (part->below_cutoff != 0) {
                                    saga_fn_KillPart(part, 0);
                                }
                            }
                        }
                        if (part->effect_id_1f0 != -1) {
                            NUMTX mtx;
                            i32 key = -1;
                            PartRuntimeMatrixSetIdentity(&mtx);
                            NuMtxAlignY(&mtx, &part->impact_normal);
                            AddScaledFiniteShotDebrisEffect(&key, part->effect_id_1f0, &part->impact_position, NULL, NULL, 1,
                                                            part->effect_scale);
                            DebrisOrientationMtx(key, &mtx);
                        }
                        if (part->effect_id_1f8 != -1) {
                            AddFiniteShotPART(part->effect_id_1f8, &part->impact_position, 1);
                        }
                        if (part->impact_fn != NULL) {
                            part->impact_fn(part);
                        }
                    }
                    if (PartRaycastsEnabledPrivate != 0) {
                        CastPart(part, PartCollisionInterval);
                    }
                    if (part->impact_pending != 0 && part->time_of_impact <= movement_time) {
                        movement_time = 0.0f;
                    }
                }
                part->time_of_impact -= movement_time;
            }
            if (movement_time > 0.0f) {
                if (part->move_fn != NULL) {
                    part->move_fn(part, movement_time);
                } else {
                    part->position.x += part->velocity.x * movement_time;
                    part->position.y += part->velocity.y * movement_time;
                    part->velocity.y += part->gravity * movement_time;
                    part->position.z += part->velocity.z * movement_time;
                }
            }
            if (part->below_cutoff == 0 && part->cutoff_height != 2000000.0f && part->position.y < part->cutoff_height) {
                part->below_cutoff = 1;
            }
            part->collision_min.x = part->position.x - part->radius;
            part->collision_max.x = part->position.x + part->radius;
            part->collision_min.y = part->position.y - part->radius;
            part->collision_max.y = part->position.y + part->radius;
            part->collision_min.z = part->position.z - part->radius;
            part->collision_max.z = part->position.z + part->radius;
            if (part->scale_state == 1) {
                part->time_step += time;
                part->glow_radius = part->time_step / PARTSCALEUPTIME * part->radius;
                if (part->glow_radius > part->radius) {
                    part->glow_radius = part->radius;
                    part->scale_state = 0;
                }
            } else if (part->scale_state == 2) {
                part->time_step -= time;
                if (part->time_step <= 0.0f) {
                    saga_fn_KillPart(part, 0);
                } else {
                    part->glow_radius = part->time_step / PARTSCALEUPTIME * part->radius;
                }
            }
            if ((part->flags & PART_FLAG_ROTATE_RANDOMLY) != 0) {
                for (axis = 0; axis < 2; ++axis) {
                    angle = (i32)((f32)part->spin_rates[3 + axis] * time);
                    switch (part->rotation_axes[axis]) {
                        case 1:
                            NuMtxPreRotateX(&part->transform, angle);
                            break;
                        case 2:
                            NuMtxPreRotateY(&part->transform, angle);
                            break;
                        case 3:
                            NuMtxPreRotateZ(&part->transform, angle);
                            break;
                    }
                }
            }
            if ((part->flags & PART_FLAG_ORDERED_ROTATE_RANDOMLY) != 0) {
                if (part->spin_rates[0] != 0) {
                    NuMtxPreRotateX(&part->transform, (i32)((f64)part->spin_rates[0] * time));
                }
                if (part->spin_rates[1] != 0) {
                    NuMtxPreRotateY(&part->transform, (i32)((f64)part->spin_rates[1] * time));
                }
                if (part->spin_rates[2] != 0) {
                    NuMtxPreRotateZ(&part->transform, (i32)((f64)part->spin_rates[2] * time));
                }
            }
            if ((part->flags & PART_FLAG_FACE_MOVEMENT) != 0) {
                NUVEC direction;
                NUMTX mtx;
                direction.x = -part->velocity.x;
                direction.y = -part->velocity.y;
                direction.z = -part->velocity.z;
                PartRuntimeMatrixSetIdentity(&mtx);
                saga_fn_NuMtxLookAtZ(&mtx, &direction);
                ((KillPart_fn)KillPart)(&part->transform, &mtx, 0x30);
            }
        }
        if ((part->active & PART_IN_USE) != 0) {
            if ((part->flags & PART_FLAG_COLLIDE_WITH_CHARACTERS) != 0 && part->collision_fn != NULL) {
                part->collision_fn(part);
            }
            if ((part->active & PART_IN_USE) != 0) {
                if (part->update_fn != NULL) {
                    part->update_fn(part);
                }
                if (part->time_remaining > 0.0f) {
                    part->time_remaining -= time;
                    if (part->time_remaining <= 0.0f) {
                        saga_fn_KillPart(part, 0);
                    }
                }
            }
        }
        if ((part->flags & 0x20000) != 0 && part->debris_handle != NULL) {
            NUMTX mtx;
            NUVEC velocity;
            PartRuntimeMatrixSetIdentity(&mtx);
            velocity = part->velocity;
            velocity.x = -velocity.x;
            velocity.y = -velocity.y;
            velocity.z = -velocity.z;
            NuMtxLookAtY(&mtx, &velocity);
            DebrisOrientationMtx(*part->debris_handle, &mtx);
            DebrisEmitterPos(*part->debris_handle, part->position.x, part->position.y, part->position.z);
            if (((part->flags & PART_FLAG_DEBRIS_STOPS_WITH_PART) != 0 && part->stopped != 0) ||
                (part->flags & PART_FLAG_DISABLE_DRAW) != 0) {
                DebrisStatusAlwaysOff(part->debris_handle);
            }
        }
        if (time != 0.0f) {
            if ((part->flags & 0x40000) != 0 && part->effect_id_1e0 != -1 &&
                !((part->flags & PART_FLAG_DEBRIS_STOPS_WITH_PART) != 0 && part->stopped != 0) &&
                (part->flags & PART_FLAG_DISABLE_DRAW) == 0) {
                AddScaledVariableShotDebrisEffect1(part->effect_id_1e0, &part->position, (i32)(part->trail_rate_a), time, 0, 0, NULL,
                                                   part->effect_scale);
            }
            if ((part->flags & 0x40000) != 0 && part->effect_id_1e4 != -1 &&
                !((part->flags & PART_FLAG_DEBRIS_STOPS_WITH_PART) != 0 && part->stopped != 0) &&
                (part->flags & PART_FLAG_DISABLE_DRAW) == 0) {
                AddScaledVariableShotDebrisEffect1(part->effect_id_1e4, &part->position, (i32)(part->trail_rate_b), time, 0, 0, NULL,
                                                   part->effect_scale);
            }
        }
        if (part->lighting_handle != NULL) {
            if ((part->flags & PART_FLAG_DISABLE_DRAW) == 0) {
                ((NuLstGetByIdx_fn)NuLstGetByIdx)(*part->lighting_handle, &part->position);
            } else {
                NUVEC offscreen;
                offscreen.x = 10000.0f;
                offscreen.y = 10000.0f;
                offscreen.z = 10000.0f;
                ((NuLstGetByIdx_fn)NuLstGetByIdx)(*part->lighting_handle, &offscreen);
            }
        }
        if (part->callback_1ac != NULL) {
            part->callback_1ac(part);
        }
        part->first_frame = 0;
        if ((part->active & PART_IN_USE) == 0) {
            saga_fn_KillPart(part, 0);
            memset(part, 0, sizeof(PART));
        }
    }
}
