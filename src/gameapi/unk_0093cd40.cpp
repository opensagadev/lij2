// from lb1 gameapi/gizflock_unk.cpp

#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "sfx_unk.h"
#include <math.h>
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct Unk006667f0Hdr {
    i16 count;
    i16 stride;
    char pad4[4];
    char *data;
};

struct Unk006667f0Spline {
    Unk006667f0Hdr *hdr;
    f32 *lens;
};

// The caller passes a fourth argument that is never read.
void FUN_0093cd40(Unk006667f0Spline *s, f32 *out, i32 i, i32 unused) {
    f32 zero = 0.0f;
    i32 n = i + 1;
    Unk006667f0Hdr *h = s->hdr;
    if (n == h->count) {
        n = 0;
    }
    f32 *len = &s->lens[n];
    if (*len > zero) {
        f32 *p0 = (f32 *)(h->data + h->stride * i);
        f32 *p1 = (f32 *)(h->data + h->stride * n);
        out[0] = p1[0] - p0[0];
        out[1] = p1[1] - p0[1];
        out[2] = p1[2] - p0[2];
        f32 inv = 1.0f / *len;
        out[0] *= inv;
        out[1] *= inv;
        out[2] *= inv;
    } else {
        out[2] = zero;
        out[1] = zero;
        out[0] = zero;
    }
}

struct Boid00940810 {
    u16 kind;
    u16 pad2;
    f32 pos[3];
    f32 scale;
    f32 w;
};

extern Boid00940810 g_unk00ad2288[32];

extern i32 g_unk00ad2588;

static void NuVecSubInline(f32 *out, f32 *a, f32 *b);

static f32 NuVecMagSqrInline(f32 *v);

struct nugscn_s;

typedef struct GIZFLOCKCREATURE_s {
    u8 pad0[0x38];
} GIZFLOCKCREATURE;

// Editor waypoints of a flock, 0x60 bytes each.
typedef struct GIZFLOCKPOINT_s {
    nuvec_s pos;    // 0x00
    nuvec_s v0c;    // 0x0c
    f32 f18;        // 0x18
    u8 type;        // 0x1c
    u8 flags;       // 0x1d, 1 moved to the end
    u16 pad1e;      // 0x1e
    u32 name[0x10]; // 0x20
} GIZFLOCKPOINT;

typedef struct sGizFlock {
    char name[0x10];             // 0x00
    GIZFLOCKCREATURE *creatures; // 0x10
    u16 creature_count;          // 0x14
    u16 pad16;
    u32 flags_lo : 16;     // 0x18
    u32 extra_special : 1; // 0x18 bit 16
    u32 char_special : 1;  // 0x18 bit 17
    u32 flags_hi : 14;
    nuvec_s position; // 0x1c
    u8 pad28[0x2c - 0x28];
    f32 f2c; // 0x2c
    u8 pad30[0x34 - 0x30];
    f32 f34[4]; // 0x34
    f32 f44[4]; // 0x44
    u16 w54;    // 0x54
    u16 pad56;
    f32 f58[5]; // 0x58
    f32 f6c[5]; // 0x6c
    f32 f80;    // 0x80
    u8 pad84[0x90 - 0x84];
    f32 f90;               // 0x90
    nuvec_s v94;           // 0x94
    f32 fa0;               // 0xa0
    GIZFLOCKPOINT *points; // 0xa4
    u16 point_count;       // 0xa8
    u16 padaa;
    void *pac; // 0xac
    u8 padb0[0xb4 - 0xb0];
    f32 fb4;              // 0xb4
    f32 fb8;              // 0xb8
    nuhspecial_s special; // 0xbc
    f32 anim_speed;       // 0xc8
    u8 padcc[0xd0 - 0xcc];
    u16 char_id; // 0xd0
    u8 padd2[0x188 - 0xd2];
    f32 f188; // 0x188
    f32 f18c; // 0x18c
    u8 b190;  // 0x190
    u8 b191;  // 0x191
    u8 pad192[2];
    nuvec_s v194; // 0x194
    f32 f1a0;     // 0x1a0
    nuvec_s v1a4; // 0x1a4
    nuvec_s v1b0; // 0x1b0
    u16 w1bc;     // 0x1bc
    u8 pad1be[0x1c4 - 0x1be];
    nuvec_s v1c4; // 0x1c4
    u16 b0 : 1;
    u16 active : 1;    // 0x1d0 bit 1
    u16 triggered : 1; // 0x1d0 bit 2
    u16 finished : 1;  // 0x1d0 bit 3
    u16 b4 : 1;        // 0x1d0 bit 4
    u8 pad1d2[0x1ec - 0x1d2];
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
    nugscn_s *scene; // 0x00
    f32 anim_speed;  // 0x04
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
    GIZFLOCK *flocks; // 0x00
    u16 count;        // 0x04
    u16 pad6;
    GIZFLOCKCREATURE *creatures; // 0x08
    GIZFLOCK *dyn_flocks;        // 0x0c
    u16 dyn_count;               // 0x10
    u16 pad12;
    GIZFLOCKCREATURE *dyn_creatures; // 0x14
    GIZFLOCKPOINT *points;           // 0x18
    u16 point_count;                 // 0x1c
    u16 pad1e;
    GIZFLOCKPOINT *points_end; // 0x20
    u16 moved_count;           // 0x24
    u16 pad26;
    GIZFLOCKPOINT *points_top; // 0x28
    u16 w2c;                   // 0x2c
    u16 pad2e;
    void *p30;                    // 0x30
    GIZFLOCKEXTRASCENE extras[5]; // 0x34
    u8 extra_count;               // 0x5c
    u8 pad5d;
    u16 dyn_flock_cap;    // 0x5e
    u16 dyn_creature_cap; // 0x60
    u16 dyn_point_cap;    // 0x62
};

struct GameObject_s;

void FUN_00667c60(void *world, GIZFLOCK *f);

static void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count, sGizFlockSys *sys);

extern i32 HIGHGAMEOBJECT;

extern GameObject_s *Obj;

void FUN_006696e0(void *world, GIZFLOCK *f);

void FUN_00667c60(void *world, GIZFLOCK *f);

void FUN_006696e0(void *world, GIZFLOCK *f);

static void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count, sGizFlockSys *sys) {
    if (flocks == NULL) {
        return;
    }
    GIZFLOCK *flock = flocks;
    for (i32 n = 0; n < count; n++, flock++) {
        u16 *fl = (u16 *)((char *)flock + 0x1d0);
        if ((*fl & 2) == 0) {
            continue;
        }
        if ((*fl & 0xc) == 0) {
            if ((*fl & 0x10) != 0) {
                for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
                    GameObject_s *obj = (GameObject_s *)((char *)Obj) + i;
                    if ((obj->flags1fc & 0x1000) == 0 || obj->b257 != 0) {
                        continue;
                    }
                    u8 mask = flock->b191;
                    if ((mask & 1) != 0 && obj->b24c == -1) {
                        continue;
                    }
                    if ((mask & 2) != 0 && (obj->flags1f8 & 1) == 0) {
                        continue;
                    }
                    if ((mask & 4) != 0 && (obj->p54->model_flags & 0x2000) == 0) {
                        continue;
                    }
                    nuvec_s d;
                    nuvec_s *center = &flock->v1b0;
                    NuVecSubInline(&d.x, &obj->v80.x, &center->x);
                    if (NuVecMagSqrInline(&d.x) < flock->f1a0 * flock->f1a0 &&
                        (flock->b190 != 4 && flock->b190 != 5 ||
                         !(obj->v80.x < flock->v1b0.x - flock->v1a4.x || obj->v80.x > flock->v1a4.x + center->x ||
                           obj->v80.z < flock->v1b0.z - flock->v1a4.z || obj->v80.z > flock->v1a4.z + center->z ||
                           obj->v80.y < flock->v1b0.y - flock->v1a4.y || obj->v80.y > flock->v1a4.y + center->y))) {
                        *fl |= 5;
                        break;
                    }
                }
            }
        } else {
            g_unk00ad2588 = 0;
            if ((flock->flags_lo & 0x200) != 0) {
                Boid00940810 *b = g_unk00ad2288;
                for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
                    GameObject_s *obj = (GameObject_s *)((char *)Obj) + i;
                    if ((obj->flags1fc & 1) != 0 && (obj->flags1fc & 0x2000) != 0 && obj->b257 == 0) {
                        b->kind = 0;
                        *(nuvec_s *)b->pos = obj->v80;
                        if ((flock->flags_lo & 2) == 0) {
                            b->pos[1] = flock->f2c;
                        }
                        b->kind = 0;
                        b->scale = obj->collision_radius * 3.0;
                        b->w = 1.0f;
                        if ((obj->flags1f8 & 1) != 0) {
                            if ((flock->flags_lo & 0x800) != 0) {
                                b->kind = 1;
                                b->scale = flock->f188 * b->scale;
                                b->w = 1.0f;
                            } else if ((flock->flags_lo & 0x2000) != 0) {
                                b->kind = 2;
                                b->scale = flock->f18c * b->scale;
                                b->w = -1.0f;
                            }
                        } else {
                            if ((flock->flags_lo & 0x400) != 0) {
                                b->kind = 1;
                                b->scale = flock->f188 * b->scale;
                                b->w = 1.0f;
                            } else if ((flock->flags_lo & 0x1000) != 0) {
                                b->kind = 2;
                                b->scale = flock->f18c * b->scale;
                                b->w = -1.0f;
                            }
                        }
                        g_unk00ad2588++;
                        b++;
                    }
                }
            }
            if (flock->w1bc != 0) {
                GameAudio_PlaySfxById(g_unk01096610->GetSfxId("Bat_Swarm"), &flock->v1c4, 0, 0);
            }
            if (flock->flags_lo & 2) {
                FUN_00667c60(sys, flock);
            } else {
                FUN_006696e0(sys, flock);
            }
        }
    }
}

void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys) {
    u8 *p = (u8 *)sys;
    if (*(u16 *)(p + 4) != 0) {
        GizFlock_UpdateBoids(*(GIZFLOCK **)p, *(u16 *)(p + 4), sys);
    }
    if (*(u16 *)(p + 0x10) != 0) {
        GizFlock_UpdateBoids(*(GIZFLOCK **)(p + 0xc), *(u16 *)(p + 0x10), sys);
    }
    *(u16 *)(p + 0x2c) = 0;
}

void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys);
