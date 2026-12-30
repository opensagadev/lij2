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

// from lb1 gameapi/gizflock_unk.cpp
#include <xmmintrin.h>
struct GameObject_s;

static void NuVecAddInlineLb1(f32 *outLb1, f32 *a, f32 *b) {
    outLb1[0] = a[0] + b[0];
    outLb1[1] = a[1] + b[1];
    outLb1[2] = a[2] + b[2];
}

static void NuVecSubInlineLb1(f32 *outLb1, f32 *a, f32 *b) {
    outLb1[0] = a[0] - b[0];
    outLb1[1] = a[1] - b[1];
    outLb1[2] = a[2] - b[2];
}

struct nuvec_sLb1;

float NuRandFloat(void);

struct MINIANIMPACKET_sLb1 {
    u8 pad00[0x18];
    u8 flags; // 0x18
    u8 pad19[0xb];
};

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct GIZMO_sLb1 {
    u8 pad00[0x4];
    void *object; // 0x1f84
} GIZMOLb1;

typedef struct nuvec_sLb1 NUVECLb1;
struct GIZMO_sLb1;

struct Boid0066b400 {
    u8 pad00[0x1f84];
    u16 kind; // 0x1f84
    u8 pad1f86[0x2];
    f32 pos[3]; // 0x1f88
    f32 scale;  // 0x1f94
    f32 w;      // 0x1f98
};

extern Boid0066b400 lb1_var_00ad2288[32];
extern i32 lb1_var_00ad2588;
static f32 NuFabs(f32 f);
f32 FUN_0093c430(f32 angle);
f32 FUN_0093c4f0(f32 sin);
static void NuVecZeroInline(f32 *v);

static __forceinline f32 FUN_00665a60(f32 x) {
    return x * x;
}

static __inline f32 FUN_00665a70(void) {
    f32 r = (f32)(NuRandFloat() * 2.0f - 1.0);
    return r;
}

static void NuVecAddInlineLb1(f32 *outLb1, f32 *a, f32 *b);
static void NuVecSubInlineLb1(f32 *outLb1, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);
f32 NuSqrtSafe(f32 x);
static f32 NuVecMagSqrInline(f32 *v);

static f32 NuVec3NormaliseUnk(f32 *dst, const f32 *src) {
    f32 len2 = src[0] * src[0] + src[1] * src[1] + src[2] * src[2];
    f32 len = NuSqrtSafe(len2);
    f32 scale;
    if (len > 0.000001f) {
        scale = 1.0f / len;
    } else {
        scale = 0.0f;
    }
    dst[0] = src[0] * scale;
    dst[1] = src[1] * scale;
    dst[2] = src[2] * scale;
    return len;
}

static void FUN_0093c430(f32 *outLb1, f32 *in, f32 angle) {
    f32 c = FUN_0093c430((f32)(angle + (f64)1.5707964f));
    f32 s = FUN_0093c430(angle);
    f32 x = in[0] * c + in[2] * s;
    outLb1[2] = in[2] * c - in[0] * s;
    outLb1[0] = x;
    outLb1[1] = in[1];
}

static void FUN_00665d40(f32 *outLb1, f32 *in) {
    outLb1[0] = -in[2];
    outLb1[1] = 0.0f;
    outLb1[2] = in[0];
}

static void FUN_00665d60(f32 *outLb1, f32 *in) {
    outLb1[0] = in[2];
    outLb1[1] = 0.0f;
    outLb1[2] = -in[0];
}

static void FUN_00665d80(f32 *outLb1, f32 *a, f32 *b) {
    outLb1[0] = a[0] + b[0];
    outLb1[2] = a[2] + b[2];
}

static void FUN_00665da0(f32 *outLb1, f32 *a, f32 *b) {
    outLb1[0] = a[0] - b[0];
    outLb1[2] = a[2] - b[2];
}

static void FUN_00665dc0(f32 *outLb1, f32 *in) {
    outLb1[0] = -in[0];
    outLb1[2] = -in[2];
}

static void FUN_00665dd0(f32 *outLb1, f32 *in, f32 s) {
    outLb1[0] = in[0] * s;
    outLb1[2] = in[2] * s;
}

static f32 FUN_00665e10(f32 *v) {
    f32 r = v[0] * v[0] + v[2] * v[2];
    return r;
}

static f32 FUN_00665e30(f32 *in, f32 *outLb1) {
    f32 len2 = in[0] * in[0] + in[2] * in[2];
    f32 len = NuSqrtSafe(len2);
    f32 scale;
    if (len > 0.000001f) {
        scale = 1.0f / len;
    } else {
        scale = 0.0f;
    }
    outLb1[0] = in[0] * scale;
    outLb1[2] = in[2] * scale;
    return len;
}

static void FUN_00665eb0(f32 *outLb1, f32 *in, f32 s, f32 c) {
    f32 x = in[0] * c + in[2] * s;
    outLb1[2] = in[2] * c - in[0] * s;
    outLb1[0] = x;
}

typedef struct GIZFLOCKPOINT_sLb1 {
    nuvec_sLb1 pos; // 0x0
    nuvec_sLb1 v0c; // 0xc
    f32 f18;        // 0x18
    u8 type;        // 0x1c
    u8 flags;       // 0x1d
    u8 pad1e[0x42];
    u8 pad_60[0x40];
} GIZFLOCKPOINTLb1;

typedef struct sGizFlockLb1 {
    u8 pad00[0x20];
    GIZFLOCKCREATURE *creatures; // 0x20
    u8 pad24[0x18];
    f32 f2c; // 0x3c
    u8 pad40[0x4];
    f32 f34[4]; // 0x44
    u8 pad54[0x28];
    f32 f6c[5]; // 0x7c
    u8 pad90[0x10];
    f32 f90;        // 0xa0
    nuvec_sLb1 v94; // 0xa4
    u8 padb0[0x4];
    GIZFLOCKPOINTLb1 *points; // 0xb4
    u16 point_count;          // 0xb8
    u8 padba[0x16];
    f32 fb8; // 0xd0
    u8 padd4[0xd8];
    nuvec_sLb1 v194; // 0x1ac
    f32 f1a0;        // 0x1b8
    u8 pad1bc[0xc];
    nuvec_sLb1 v1b0; // 0x1c8
    u8 pad1d4[0x14];
    u16 b0 : 1;        // 0x1e8
    u16 active : 1;    // 0x1e8
    u16 triggered : 1; // 0x1e8
    u16 finished : 1;  // 0x1e8
    u16 b4 : 1;        // 0x1e8
    u8 pad1ea[0x2];
} GIZFLOCKLb1;

struct sGizFlockSysLb1 {
    GIZFLOCKLb1 *flocks; // 0x0
    u16 countLb1;        // 0x4
    u8 pad06[0x2];
    GIZFLOCKCREATURE *creatures; // 0x8
    u8 pad0c[0x4];
    u16 dyn_count; // 0x10
    u8 pad12[0x6];
    GIZFLOCKPOINTLb1 *points; // 0x18
    u16 point_count;          // 0x1c
    u8 pad1e[0x2];
    GIZFLOCKPOINTLb1 *points_end; // 0x20
    u16 moved_count;              // 0x24
    u8 pad26[0x6];
    u16 w2c; // 0x2c
    u8 pad2e[0x36];
};

typedef struct GIZFLOCKPROGRESS_s {
    u32 a0[1]; // 0x0
    u32 a4[1]; // 0x4
    u32 a8[1]; // 0x8
    u32 ac[1]; // 0xc
} GIZFLOCKPROGRESS;

struct Unk006667f0HdrLb1 {
    i16 countLb1; // 0x0
    i16 stride;   // 0x2
    u8 pad04[0x4];
    char *dataLb1; // 0x8
};

struct Unk006667f0SplineLb1 {
    u8 pad00[0x1f84];
    Unk006667f0HdrLb1 *hdr; // 0x1f84
};

void FUN_0093cd40(struct Unk006667f0Spline *, float *, int, int);
typedef void (*FUN_0093cd40_fn)(Unk006667f0SplineLb1 *s, f32 *outLb1, i32 i, i32 unused);
int FUN_0093a8c0(struct Unk006667f0Spline *, float *, int *, float *, float, int);
typedef i32 (*FUN_0093a8c0_fn)(Unk006667f0SplineLb1 *s, f32 *pos, i32 *seg, f32 *frac, f32 dist, i32 wrap);
struct MINIANIMPACKET_sLb1;
float GameShadow(struct GameObject_s *, struct nuvec_s *, float, int);
typedef f32 (*GameShadow_fn)(GameObject_s *object, nuvec_sLb1 *position, f32 probe_height, i32 flags);
void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(MINIANIMPACKET_sLb1 *packet, i32 animation);
extern struct nuvec_s v001;
extern i16 g_unk00ec7d10;

struct FlockInitCreature {
    nuvec_sLb1 pos; // 0x0
    nuvec_sLb1 vel; // 0xc
    f32 f18;        // 0x18
    f32 f1c;        // 0x1c
    u8 pad20[0x4];
    f32 f24; // 0x24
    u8 b28;  // 0x28
    u8 b29;  // 0x29
    u8 pad2a[0x2];
    f32 f2c; // 0x2c
    f32 f30; // 0x30
    f32 f34; // 0x34
};

struct FlockInitView {
    u8 pad00[0x20];
    FlockInitCreature *creatures; // 0x20
    u16 countLb1;                 // 0x24
    u8 pad26[0x2];
    u32 flags;         // 0x28
    nuvec_sLb1 pos;    // 0x2c
    nuvec_sLb1 center; // 0x38
    f32 f34[4];        // 0x44
    u8 pad54[0x28];
    f32 f6c; // 0x7c
    u8 pad80[0xc];
    f32 f7c; // 0x8c
    u8 pad90[0x4];
    f32 f84;        // 0x94
    u32 i88;        // 0x98
    u32 i8c;        // 0x9c
    f32 f90;        // 0xa0
    nuvec_sLb1 v94; // 0xa4
    u8 padb0[0xc];
    Unk006667f0SplineLb1 spline; // 0xbc
    u8 padc4[0x4];
    f32 fb8; // 0xc8
    u8 padcc[0x10];
    f32 anim_time; // 0xdc
    u8 pade0[0x4];
    u8 packets[5][0x24]; // 0xe4
    u8 pad198[0x8];
    u8 kind; // 0x1a0
    u8 pad1a1[0x3];
    nuvec_sLb1 v194; // 0x1a4
    f32 f1a0;        // 0x1b0
    f32 f1a4;        // 0x1b4
    f32 f1a8;        // 0x1b8
    f32 f1ac;        // 0x1bc
    nuvec_sLb1 v1b0; // 0x1c0
    u16 hit_count;   // 0x1cc
    u8 pad1ce[0x12];
    u16 b0 : 1;        // 0x1e0
    u16 active : 1;    // 0x1e0
    u16 triggered : 1; // 0x1e0
    u16 finished : 1;  // 0x1e0
    u16 b4 : 1;        // 0x1e0
};

#define FLOCK_MAX(a, b) ((a) > (b) ? (a) : (b))

void FUN_0093cde0(FlockInitView *f) {
    f32 rx;
    f32 ry;
    f32 rz;
    nuvec_sLb1 v;
    nuvec_sLb1 sum;
    i32 i;
    i32 j;
    i32 pass;

    if (f->flags & 4) {
        rx = ry = rz = f->f90;
    } else if (f->flags & 8) {
        rx = f->v94.x;
        ry = f->v94.y;
        rz = f->v94.z;
    }
    f->f84 = 0.0f;
    f->center = f->pos;
    f->i88 = 0;
    f->i8c = 0;
    for (i = 0; i < f->countLb1; i++) {
        f->creatures[i].f1c = f->f6c;
        f->creatures[i].vel = (*(nuvec_sLb1 *)&v001);
        f->creatures[i].f18 = 0.0f;
        f->creatures[i].f2c = 0.0f;
        f->creatures[i].f30 = 0.0f;
        f->creatures[i].f34 = 0.0f;
        f->creatures[i].b28 = 0;
        f->creatures[i].b29 = 0;
        f->creatures[i].f24 = 0.0f;
        f->creatures[i].b28 = 0;
    }
    if (f->spline.hdr != NULL && (f->flags & 0x200000)) {
        for (i = 0; i < f->countLb1; i++) {
            if (!(f->flags & 0x100000)) {
                if ((u16)f->spline.hdr->countLb1 > 1) {
                    u32 points = f->spline.hdr->countLb1;
                    f->creatures[i].b29 = rand() % (points - 1);
                }
            }
            f->creatures[i].pos = *(nuvec_sLb1 *)(f->spline.hdr->dataLb1 + f->spline.hdr->stride * f->creatures[i].b29);
            ((FUN_0093cd40_fn)FUN_0093cd40)(&f->spline, &f->creatures[i].vel.x, f->creatures[i].b29, 0);
            v.x = f->fb8 * FUN_00665a70() * 0.5;
            v.y = f->fb8 * FUN_00665a70() * 0.5;
            v.z = f->fb8 * FUN_00665a70() * 0.5;
            if (!(f->flags & 2)) {
                v.y = 0.0f;
            }
            NuVecAddInlineLb1(&f->creatures[i].pos.x, &f->creatures[i].pos.x, &v.x);
            if (f->f34[0] > 0.0f) {
                f->creatures[i].f2c = f->f34[1] * FUN_00665a70();
            }
            if (!(f->flags & 2) && f->f34[2] > 0.0f) {
                f->creatures[i].f30 = f->f34[3] * FUN_00665a70();
            }
        }
    } else if (f->flags & 0x100000) {
        for (i = 0; i < f->countLb1; i++) {
            f->creatures[i].pos = f->center;
        }
    } else {
        for (i = 0; i < f->countLb1; i++) {
            v.x = FUN_00665a70() * rx;
            v.y = FUN_00665a70() * ry;
            v.z = FUN_00665a70() * rz;
            if (!(f->flags & 2) || (f->flags & 0x40000)) {
                v.y = 0.0f;
            }
            f->creatures[i].pos = v;
            v.x = FUN_00665a70();
            v.y = NuRandFloat() - 0.5;
            v.z = FUN_00665a70();
            if (!(f->flags & 2)) {
                v.y = 0.0f;
            } else if (f->flags & 0x40000) {
                if (v.y < 0.0f) {
                    v.y = -v.y;
                }
                if (v.y < 0.3f) {
                    v.y = 0.3f;
                }
            }
            f->creatures[i].vel = v;
        }
        f32 limit = FUN_00665a60(f->f7c);
        pass = 8;
        while (pass != 0) {
            pass--;
            for (i = 0; i < f->countLb1; i++) {
                NuVecZeroInline(&sum.x);
                for (j = 0; j < f->countLb1; j++) {
                    NuVecSubInlineLb1(&v.x, &f->creatures[i].pos.x, &f->creatures[j].pos.x);
                    if (NuVecMagSqrInline(&v.x) < limit) {
                        NuVecAddInlineLb1(&sum.x, &sum.x, &v.x);
                    }
                }
                NuVecAddInlineLb1(&f->creatures[i].pos.x, &f->creatures[i].pos.x, &sum.x);
            }
        }
        for (i = 0; i < f->countLb1; i++) {
            NuVecAddInlineLb1(&f->creatures[i].pos.x, &f->center.x, &f->creatures[i].pos.x);
        }
    }
    if (f->flags & 0x80000) {
        for (i = 0; i < f->countLb1; i++) {
            f->creatures[i].pos.y = ((GameShadow_fn)GameShadow)(0, &f->creatures[i].pos, 1.0f, -1);
        }
    }
    f->finished = 0;
    f->triggered = (f->kind == 0);
    f->b0 = !((f->flags >> 15) & 1);
    f->active = 1;
    f->b4 = (f->kind == 2 || f->kind == 3 || f->kind == 4 || f->kind == 5);
    NuVecAddInlineLb1(&f->v1b0.x, &f->pos.x, &f->v194.x);
    if (f->kind == 4 || f->kind == 5) {
        f->f1a0 = FLOCK_MAX(f->f1a4, FLOCK_MAX(f->f1a8, f->f1ac));
    }
    f->anim_time = 0.0f;
    if (f->flags & 0x20000) {
        for (i = 0; i < 5; i++) {
            ((FUN_007a9e50_fn)FUN_007a9e50)((MINIANIMPACKET_sLb1 *)f->packets[i], g_unk00ec7d10);
        }
    }
    f->hit_count = 0;
}

void GizFlock_Reset(void *worldLb1, void *dataLb1, void *progress_ptr) {
    if (worldLb1 == NULL) {
        return;
    }
    sGizFlockSysLb1 *sys = (sGizFlockSysLb1 *)dataLb1;
    if (sys == NULL) {
        return;
    }
    GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
    i32 i;
    if (sys->countLb1 != 0) {
        GIZFLOCKLb1 *f = sys->flocks;
        for (i = 0; i < sys->countLb1; i++, f++) {
            if (progress != NULL && i < 16) {
                f->b0 = (progress->a0[i / 32] & (1 << (i & 31))) != 0;
                f->active = (progress->a4[i / 32] & (1 << (i & 31))) != 0;
                f->triggered = (progress->a8[i / 32] & (1 << (i & 31))) != 0;
                f->finished = (progress->ac[i / 32] & (1 << (i & 31))) != 0;
            }
        }
    }
    for (i = 0; i < sys->countLb1; i++) {
        FUN_0093cde0((FlockInitView *)&sys->flocks[i]);
    }
    sys->dyn_count = 0;
    for (i = 0; i < sys->point_count; i++) {
        sys->points[i].flags &= ~4;
        if (sys->points[i].flags & 2) {
            sys->points[i].flags |= 4;
        }
    }
}

void GizFlock_Activate(GIZMOLb1 *gizmoLb1, i32 active) {
    if (gizmoLb1 && gizmoLb1->object) {
        GIZFLOCKLb1 *f = (GIZFLOCKLb1 *)gizmoLb1->object;
        if (active) {
            if (!f->active) {
                FUN_0093cde0((FlockInitView *)f);
            }
        } else {
            f->active = 0;
        }
    }
}

static f32 FUN_0093d6c0(f32 *c, f32 *o, f32 *d, f32 a, f32 x, f32 y) {
    f32 v[3];
    f32 b;
    f32 len2;
    f32 t;
    f32 u;
    f32 disc;
    v[0] = o[0] - c[0];
    v[1] = o[1] - c[1];
    v[2] = o[2] - c[2];
    b = d[1] * v[1] + d[0] * v[0] + d[2] * v[2];
    if (b < 0.0f) {
        t = a + y;
        f32 vx = v[0];
        len2 = vx * vx + v[1] * v[1] + v[2] * v[2];
        u = t + x;
        if (len2 < FUN_00665a60(u)) {
            disc = len2 - FUN_00665a60(t);
            disc = FUN_00665a60(b) - disc;
            if (disc > 0.0f) {
                return -b - NuSqrtSafe(disc);
            }
        }
    }
    return 1e9f;
}

static f32 FlockRayHit(f32 *q, f32 *p, f32 *d, f32 a, f32 x, f32 y) {
    f32 v[3];
    f32 t;
    f32 w;
    f32 len2;
    f32 b;
    f32 disc;
    t = a + y;
    if (x > t) {
        return 0.1f;
    }
    NuVecSubInlineLb1(v, p, q);
    len2 = NuVecMagSqrInline(v);
    w = t - x;
    if (len2 > FUN_00665a60(w)) {
        b = NuVecDotInline(v, d);
        disc = len2 - FUN_00665a60(t);
        disc = FUN_00665a60(b) - disc;
        return NuSqrtSafe(disc) - b;
    }
    return 1e9f;
}

static void FUN_0093d920(f32 *center, f32 *pos, f32 a, f32 *vel, f32 b) {
    f32 d[3];
    f32 scale = b;
    a = a + scale;
    d[0] = pos[0] - center[0];
    d[1] = pos[1] - center[1];
    d[2] = pos[2] - center[2];
    f32 dx = d[0];
    f32 len2 = dx * dx + d[1] * d[1] + d[2] * d[2];
    if (len2 > FUN_00665a60(a)) {
        scale = a / NuSqrtSafe(len2);
        d[0] = d[0] * scale;
        d[1] = d[1] * scale;
        d[2] = d[2] * scale;
        if (NuFabs(d[1]) > a * (f64)0.9f) {
            vel[1] = -vel[1] * (f64)0.5f;
        }
        pos[0] = center[0] + d[0];
        pos[1] = center[1] + d[1];
        pos[2] = center[2] + d[2];
    }
}

#define FLOCK_SET_X(p, value, u)                                                                                                           \
    do {                                                                                                                                   \
        f64 x_ = (value);                                                                                                                  \
        (p).x = x_;                                                                                                                        \
        (p).z = x_ * (u)[2] / (u)[0];                                                                                                      \
    } while (0)

#define FLOCK_SET_Z(p, value, u)                                                                                                           \
    do {                                                                                                                                   \
        f64 z_ = (value);                                                                                                                  \
        (p).x = (u)[0] * z_ / (u)[2];                                                                                                      \
        (p).z = z_;                                                                                                                        \
    } while (0)

static f32 FUN_0093ab50(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len, f32 margin) {
    nuvec_sLb1 p;
    nuvec_sLb1 h = *(nuvec_sLb1 *)ext;
    h.x += margin;
    h.z += margin;
    nuvec_sLb1 d;
    d.x = a[0] - b[0];
    d.y = a[1] - b[1];
    d.z = a[2] - b[2];
    f32 d2 = d.x * d.x + d.y * d.y + d.z * d.z;
    f32 m = h.x > h.z ? h.x : h.z;
    f32 s = m * (f64)1.4142135f + len;
    if (d2 < FUN_00665a60(s)) {
        p.x = u[0] * len;
        p.y = u[1] * len;
        p.z = u[2] * len;
        p.x += d.x;
        p.y += d.y;
        p.z += d.z;
        if ((-h.x > d.x && p.x < -h.x) || (d.x > h.x && p.x > h.x) || (-h.z > d.z && p.z < -h.z) || (d.z > h.z && p.z > h.z)) {
            return 1e9f;
        }
        if (u[0] > 0.0f) {
            if (d.x < 0.0f) {
                FLOCK_SET_X(p, -h.x - d.x, u);
            }
        } else if (d.x > 0.0f) {
            FLOCK_SET_X(p, h.x - d.x, u);
        }
        f32 d_a = p.x * p.x + p.y * p.y + p.z * p.z;
        if (u[2] > 0.0f) {
            if (d.z < 0.0f) {
                FLOCK_SET_Z(p, -h.z - d.z, u);
            }
        } else if (d.z > 0.0f) {
            FLOCK_SET_Z(p, h.z - d.z, u);
        }
        f32 d_b = p.x * p.x + p.y * p.y + p.z * p.z;
        return d_a < d_b ? d_a : d_b;
    }
    return 1e9f;
}

static f32 FUN_0093ae30(f32 *ext, f32 *b, f32 *a, f32 *u, f32 margin) {
    nuvec_sLb1 p;
    nuvec_sLb1 h = *(nuvec_sLb1 *)ext;
    h.x += margin;
    h.z += margin;
    nuvec_sLb1 d;
    d.x = a[0] - b[0];
    d.z = a[2] - b[2];
    if (u[0] < 0.0f) {
        p.y = 0.0f;
        FLOCK_SET_X(p, -h.x - d.x, u);
    } else {
        p.y = 0.0f;
        FLOCK_SET_X(p, h.x - d.x, u);
    }
    f32 d_a = NuVecMagSqrInline(&p.x);
    if (u[2] < 0.0f) {
        FLOCK_SET_Z(p, -h.z - d.z, u);
    } else {
        FLOCK_SET_Z(p, h.z - d.z, u);
    }
    f32 d_b = NuVecMagSqrInline(&p.x);
    return d_a < d_b ? d_a : d_b;
}

static void FUN_0093af30(f32 *s, f32 *vec, f32 *vel, f32 *pos, f32 f) {
    nuvec_sLb1 b = *(nuvec_sLb1 *)vec;
    b.x += f;
    b.z += f;
    if (vel[0] < 0.0f) {
        if (pos[0] < s[0] - b.x) {
            pos[0] = s[0] - b.x;
            vel[0] = -vel[0];
        }
    } else {
        if (pos[0] > s[0] + b.x) {
            pos[0] = s[0] + b.x;
            vel[0] = -vel[0];
        }
    }
    if (vel[2] < 0.0f) {
        if (pos[2] < s[2] - b.z) {
            pos[2] = s[2] - b.z;
            vel[2] = -vel[2];
        }
    } else {
        if (pos[2] > s[2] + b.z) {
            pos[2] = s[2] + b.z;
            vel[2] = -vel[2];
        }
    }
}

extern f32 FRAMETIME;

struct FlockCreature_00667c60 {
    nuvec_sLb1 pos; // 0x0
    nuvec_sLb1 dir; // 0xc
    f32 angle;      // 0x18
    f32 speed;      // 0x1c
    f32 dist2;      // 0x20
    f32 frac;       // 0x24
    u8 flags;       // 0x28
    u8 segment;     // 0x29
    u8 pad2a[0x2];
    f32 turn;       // 0x2c
    f32 climb;      // 0x30
    f32 rest_timer; // 0x34
};

struct FlockView_00667c60 {
    u8 pad00[0x10];
    FlockCreature_00667c60 *creatures; // 0x10
    u16 countLb1;                      // 0x14
    u8 pad16[0x2];
    u32 flags; // 0x18
    u8 pad1c[0xc];
    nuvec_sLb1 center; // 0x28
    f32 turn_rate;     // 0x34
    f32 turn_max;      // 0x38
    f32 climb_rate;    // 0x3c
    f32 climb_max;     // 0x40
    f32 rest_min;      // 0x44
    f32 rest_max;      // 0x48
    u8 pad4c[0x8];
    u16 crowd_count; // 0x54
    u8 pad56[0x2];
    f32 cohesion;             // 0x58
    f32 cohesion_radius;      // 0x5c
    f32 away_radius;          // 0x60
    f32 alignment;            // 0x64
    f32 alignment_radius;     // 0x68
    f32 max_speed;            // 0x6c
    f32 slow_factor;          // 0x70
    f32 scared_factor;        // 0x74
    f32 look_time;            // 0x78
    f32 radius;               // 0x7c
    f32 spawn_interval;       // 0x80
    f32 spawn_timer;          // 0x84
    u32 spawned_count;        // 0x88
    u32 finished_count;       // 0x8c
    f32 area_radius;          // 0x90
    nuvec_sLb1 area_size;     // 0x94
    f32 center_pull;          // 0xa0
    GIZFLOCKPOINTLb1 *points; // 0xa4
    u16 point_count;          // 0xa8
    u8 padaa[0x2];
    Unk006667f0SplineLb1 spline; // 0xac
    f32 spline_speed;            // 0xb4
    f32 spline_radius;           // 0xb8
    u8 padbc[0x100];
    u16 hit_count; // 0x1bc
    u8 pad1be[0x2];
    f32 min_dist; // 0x1c0
    u8 pad1c4[0xc];
    u16 b0 : 1;        // 0x1d0
    u16 active : 1;    // 0x1d0
    u16 triggered : 1; // 0x1d0
    u16 finished : 1;  // 0x1d0
};

void FUN_0093da80(void *worldLb1, GIZFLOCKLb1 *f) {
    FlockView_00667c60 *flock = (FlockView_00667c60 *)f;
    sGizFlockSysLb1 *sys = (sGizFlockSysLb1 *)worldLb1;
    f32 max_speed = flock->max_speed;
    f32 slow_speed = flock->slow_factor * flock->max_speed;
    f32 scared_speed = flock->scared_factor * flock->max_speed;
    f32 look_time = flock->look_time;
    f32 spline_speed = flock->spline_speed * max_speed;
    f32 rest_from = flock->rest_max + 5.0;
    f32 rest_to = flock->rest_max + 8.0;
    i32 segment = 0;
    i32 spawn = 0;
    FlockCreature_00667c60 *creature;
    u32 i;
    flock->spawn_timer -= FRAMETIME;
    if (flock->spawn_timer < 0.0f) {
        spawn = 1;
    }
    flock->min_dist = 1000000000.0f;
    flock->hit_count = 0;
    creature = flock->creatures;
    for (i = 0; i < flock->countLb1; i++, creature++) {
        u8 flags = creature->flags;
        if (flags & 2) {
            continue;
        }
        if (flags & 1) {
            nuvec_sLb1 pos;
            nuvec_sLb1 dir;
            nuvec_sLb1 step;
            nuvec_sLb1 delta;
            nuvec_sLb1 hit;
            nuvec_sLb1 side;
            nuvec_sLb1 target;
            f32 speed;
            f32 target_speed;
            f32 look;
            f32 nearest;
            f32 nearest2;
            f32 sign;
            f32 angle;
            f32 dist;
            f32 dot;
            i32 hit_type; // kind of the nearest hit, then the number of close
                          // creatures
            i32 avoiding;
            i32 scared;
            u32 j;
            f32 fc;
            f32 fs;
            // Exact, but this spelling is a guess: these two and `delta.y` below give
            // the locals the symbol numbers that sort the float sums and products.
            (void)step.z;
            pos = creature->pos;
            speed = creature->speed;
            dir = creature->dir;
            NuVecScaleInline(&step.x, &dir.x, speed);
            target_speed = max_speed;
            // Exact, but a guess: the parentheses add one expression entry, which
            // sorts later operands.
            look = (speed * look_time);
            if (look < flock->radius) {
                look = flock->radius;
            }
            nearest = look;
            nearest2 = nearest * nearest;
            hit_type = 0;
            avoiding = 0;
            (void)delta.y;
            scared = 0;
            GIZFLOCKPOINTLb1 *point = flock->points;
            for (j = 0; j < (u32)(flock->point_count + sys->moved_count + sys->w2c); j++, point++) {
                if (j == flock->point_count) {
                    point = sys->points_end;
                }
                if (point->flags & 4) {
                    if (point->type == 0) {
                        dist = FUN_0093d6c0(&point->pos.x, &pos.x, &dir.x, point->f18, look, flock->radius);
                        if (dist < nearest) {
                            nearest = dist;
                            nearest2 = nearest * nearest;
                            hit = point->pos;
                            sign = 1.0f;
                            hit_type = 1;
                        }
                    } else {
                        dist = FUN_0093ab50(&point->pos.x, &point->v0c.x, &dir.x, &pos.x, look, flock->radius);
                        if (dist < nearest2) {
                            nearest = NuSqrtSafe(dist);
                            nearest2 = dist;
                            hit = point->pos;
                            sign = 1.0f;
                            hit_type = 2;
                        }
                    }
                }
            }
            for (j = 0; j < (u32)lb1_var_00ad2588; j++) {
                Boid0066b400 *boid = &lb1_var_00ad2288[j];
                NuVecSubInlineLb1(&delta.x, &pos.x, boid->pos);
                if (NuVecMagSqrInline(&delta.x) < FUN_00665a60(look + boid->scale)) {
                    target_speed = scared_speed;
                    creature->rest_timer = 0.0f;
                    if (speed < slow_speed) {
                        speed = slow_speed;
                    }
                    scared = 1;
                    dist = FUN_0093d6c0(boid->pos, &pos.x, &dir.x, boid->scale, 0.0f, 0.0f);
                    if (dist < nearest) {
                        nearest = dist;
                        nearest2 = nearest * nearest;
                        hit = *(nuvec_sLb1 *)boid->pos;
                        sign = 1.0f;
                        hit_type = 3;
                    }
                }
            }
            if (!(flock->flags & 0x4000)) {
                if (flock->flags & 8) {
                    dist = FUN_0093ae30(&flock->area_size.x, &flock->center.x, &pos.x, &dir.x, -flock->radius);
                    if (dist < nearest2) {
                        nearest = NuSqrtSafe(dist);
                        hit = flock->center;
                        sign = -1.0f;
                        hit_type = 4;
                    }
                } else {
                    dist = FlockRayHit(&flock->center.x, &pos.x, &dir.x, flock->area_radius, look, -flock->radius);
                    if (dist < nearest) {
                        nearest = dist;
                        hit = flock->center;
                        sign = -1.0f;
                        hit_type = 4;
                    }
                }
            }
            if (hit_type != 0) {
                avoiding = 1;
            }
            switch (hit_type) {
                default:
                    FUN_00665d40(&side.x, &dir.x);
                    NuVecSubInlineLb1(&delta.x, &pos.x, &hit.x);
                    dist = NuVecMagSqrInline(&delta.x);
                    delta.x += side.x;
                    delta.y += side.y;
                    delta.z += side.z;
                    if (dist > NuVecMagSqrInline(&delta.x)) {
                        FUN_00665dc0(&side.x, &side.x);
                    }
                    creature->flags = flags & 0xf3;
                    FUN_00665dd0(&side.x, &side.x, sign);
                    if (nearest > 0.0f) {
                        f32 k;
                        FUN_00665dd0(&side.x, &side.x, speed * 0.03f);
                        if (scared) {
                            target_speed = max_speed;
                        } else {
                            k = (target_speed - slow_speed) * (nearest / look);
                            target_speed = slow_speed + k;
                        }
                    } else {
                        FUN_00665dd0(&side.x, &side.x, 0.03f);
                        target_speed = slow_speed;
                    }
                    FUN_00665d80(&step.x, &step.x, &side.x);
                    break;
                case 0:
                    creature->flags = flags & 0xf3;
                    break;
            }
            if (flock->spline.hdr != NULL) {
                segment = creature->segment;
                if (creature->rest_timer <= flock->rest_max) {
                    i32 at_end;
                    f32 radius2;
                    at_end = ((FUN_0093a8c0_fn)FUN_0093a8c0)(&flock->spline, &target.x, &segment, &creature->frac, FRAMETIME * spline_speed,
                                                             (flock->flags >> 7) & 1);
                    NuVecSubInlineLb1(&delta.x, &target.x, &pos.x);
                    dist = NuVecMagSqrInline(&delta.x);
                    radius2 = FUN_00665a60(flock->spline_radius);
                    if (at_end) {
                        if (dist > radius2) {
                            step.x = delta.x * 0.01f;
                            step.y = delta.y * 0.01f;
                            step.z = delta.z * 0.01f;
                            goto pull;
                        }
                        if (flock->flags & 0x40) {
                            pos = *(nuvec_sLb1 *)flock->spline.hdr->dataLb1;
                            creature->frac = 0.0f;
                            segment = 0;
                        } else {
                            flock->finished_count++;
                            creature->flags |= 2;
                            if (flock->finished_count == flock->countLb1) {
                                flock->b0 = 0;
                                flock->active = 1;
                                flock->triggered = 1;
                                flock->finished = 1;
                            }
                        }
                    } else if (radius2 > 0.0f) {
                        NuVecScaleInline(&delta.x, &delta.x, dist > radius2 ? dist / radius2 * 0.005f : dist / radius2 * 0.002f);
                        NuVecAddInlineLb1(&step.x, &step.x, &delta.x);
                    }
                }
            }
            if (!avoiding && !scared) {
                if (flock->rest_max > 0.0f) {
                    if (creature->rest_timer <= flock->rest_max) {
                        creature->rest_timer += FRAMETIME;
                        if (creature->rest_timer > flock->rest_max) {
                            creature->rest_timer = NuRandFloat() * (rest_to - rest_from) + flock->rest_max;
                            target_speed = 0.01f;
                        }
                    } else {
                        creature->rest_timer += FRAMETIME;
                        target_speed = 0.01f;
                        if (creature->rest_timer > rest_to) {
                            creature->rest_timer = NuRandFloat() * (flock->rest_max - flock->rest_min);
                            speed = slow_speed;
                        }
                    }
                }
                if (creature->rest_timer <= flock->rest_max) {
                    if (flock->turn_rate > 0.0f) {
                        creature->turn += FRAMETIME * (flock->turn_rate * FUN_00665a70());
                        if (creature->turn < -flock->turn_max) {
                            creature->turn = -flock->turn_max;
                        } else if (creature->turn > flock->turn_max) {
                            creature->turn = flock->turn_max;
                        }
                        FUN_0093c430(&delta.x, &(*(nuvec_sLb1 *)&v001).x, creature->turn * 0.2f);
                        NuVecAddInlineLb1(&delta.x, &delta.x, &(*(nuvec_sLb1 *)&v001).x);
                        NuVecScaleInline(&delta.x, &delta.x, 0.5f);
                        dot = NuVecDotInline(&delta.x, &(*(nuvec_sLb1 *)&v001).x);
                        angle = FUN_0093c4f0(dot);
                        if (delta.x < 0.0f) {
                            angle = 6.2831854820251465 - angle;
                        }
                        fc = FUN_0093c430((f32)(angle + (f64)1.5707964f));
                        fs = FUN_0093c430(angle);
                        {
                            f32 x = step.x * fc + step.z * fs;
                            step.z = step.z * fc - step.x * fs;
                            step.x = x;
                        }
                    }
                    if (flock->climb_rate > 0.0f) {
                        creature->climb += FRAMETIME * (FUN_00665a70() * flock->climb_rate);
                        if (creature->climb < -flock->climb_max) {
                            creature->climb = -flock->climb_max;
                        } else if (creature->climb > flock->climb_max) {
                            creature->climb = flock->climb_max;
                        }
                        step.y += creature->climb * 0.5f;
                    }
                    if (flock->flags & 1) {
                        u32 n;
                        for (j = 0; j < flock->countLb1; j++) {
                            FlockCreature_00667c60 *other = &flock->creatures[j];
                            NuVecSubInlineLb1(&delta.x, &other->pos.x, &pos.x);
                            other->dist2 = NuVecMagSqrInline(&delta.x);
                        }
                        NuVecZeroInline(&delta.x);
                        n = 0;
                        dist = FUN_00665a60(flock->cohesion_radius);
                        for (j = 0; j < flock->countLb1; j++) {
                            if (j != i && flock->creatures[j].dist2 < dist) {
                                n++;
                                NuVecAddInlineLb1(&delta.x, &delta.x, &flock->creatures[j].pos.x);
                            }
                        }
                        if (n != 0) {
                            NuVecScaleInline(&delta.x, &delta.x, 1.0f / n);
                            NuVecSubInlineLb1(&delta.x, &delta.x, &pos.x);
                            if (n > flock->crowd_count) {
                                NuVecScaleInline(&delta.x, &delta.x, flock->cohesion * -0.01f);
                            } else {
                                NuVecScaleInline(&delta.x, &delta.x, flock->cohesion * 0.01f);
                            }
                            NuVecAddInlineLb1(&step.x, &step.x, &delta.x);
                        }
                        NuVecZeroInline(&delta.x);
                        n = 0;
                        dist = FUN_00665a60(flock->alignment_radius);
                        for (j = 0; j < flock->countLb1; j++) {
                            if (j != i && flock->creatures[j].dist2 < dist) {
                                n++;
                                NuVecAddInlineLb1(&delta.x, &delta.x, &flock->creatures[j].dir.x);
                            }
                        }
                        if (n != 0) {
                            NuVecScaleInline(&delta.x, &delta.x, 1.0f / n);
                            NuVecSubInlineLb1(&delta.x, &delta.x, &step.x);
                            NuVecScaleInline(&delta.x, &delta.x,
                                             n > flock->crowd_count ? flock->alignment * -4.0f : flock->alignment * 4.0f);
                            NuVecAddInlineLb1(&step.x, &step.x, &delta.x);
                        }
                    }
                }
            }
        pull:
            if (flock->center_pull > 0.0f) {
                NuVecSubInlineLb1(&delta.x, &flock->center.x, &pos.x);
                NuVecScaleInline(&delta.x, &delta.x, flock->center_pull);
                NuVecAddInlineLb1(&step.x, &step.x, &delta.x);
            }
            if (speed > target_speed) {
                speed *= 1.0f - FRAMETIME * 2.0f;
                if (speed < target_speed) {
                    speed = target_speed;
                }
            } else if (speed < target_speed) {
                speed *= 1.0f + FRAMETIME * 2.0f;
                if (speed > target_speed) {
                    speed = target_speed;
                }
            }
            NuVec3NormaliseUnk(&step.x, &step.x);
            dir = step;
            NuVecScaleInline(&step.x, &step.x, speed);
            dot = NuVecDotInline(&dir.x, &(*(nuvec_sLb1 *)&v001).x);
            angle = FUN_0093c4f0(dot);
            if (dir.x < 0.0f) {
                angle = 6.2831854820251465 - angle;
            }
            NuVecScaleInline(&step.x, &step.x, FRAMETIME);
            NuVecAddInlineLb1(&pos.x, &pos.x, &step.x);
            if (!(flock->flags & 0x4000)) {
                if (flock->flags & 8) {
                    FUN_0093af30(&flock->center.x, &flock->area_size.x, &dir.x, &pos.x, -flock->radius);
                    if (dir.y < 0.0f) {
                        if (pos.y < flock->center.y - flock->area_size.y - flock->radius) {
                            pos.y = flock->center.y - flock->area_size.y - flock->radius;
                            dir.y = dir.y * -0.25f;
                            creature->climb = 0.0f;
                        }
                    } else {
                        if (pos.y > flock->area_size.y + flock->center.y - flock->radius) {
                            pos.y = flock->area_size.y + flock->center.y - flock->radius;
                            dir.y = dir.y * -0.25f;
                            creature->climb = 0.0f;
                        }
                    }
                } else {
                    FUN_0093d920(&flock->center.x, &pos.x, flock->area_radius, &dir.x, -flock->radius);
                }
            }
            creature->pos = pos;
            creature->angle = angle;
            creature->speed = speed;
            creature->dir = dir;
            creature->segment = (u8)segment;
        } else if (spawn) {
            creature->flags = flags | 1;
            flock->spawn_timer += flock->spawn_interval;
            flock->spawned_count++;
            if (flock->spawn_timer > 0.0f) {
                spawn = 0;
            }
        }
    }
}

static f32 FUN_0093ed80(f32 *c, f32 *o, f32 *d, f32 a, f32 x, f32 y) {
    f32 v[3];
    f32 b;
    f32 len2;
    f32 t;
    f32 u;
    f32 disc;
    f32 r;
    v[0] = o[0] - c[0];
    v[2] = o[2] - c[2];
    b = d[2] * v[2] + d[0] * v[0];
    if (b < 0.0f) {
        t = a + y;
        f32 vx = v[0];
        len2 = vx * vx + v[2] * v[2];
        u = t + x;
        if (len2 < FUN_00665a60(u)) {
            disc = len2 - FUN_00665a60(t);
            disc = FUN_00665a60(b) - disc;
            if (disc > 0.0f) {
                r = -b - NuSqrtSafe(disc);
                if (r < 0.0f) {
                    return 0.0001f;
                }
                return r;
            }
        }
    }
    return 1e9f;
}

static f32 FUN_0093eeb0(f32 *c, f32 *o, f32 *d, f32 a, f32 x, f32 y) {
    f32 v[3];
    f32 t;
    f32 w;
    f32 len2;
    f32 b;
    f32 disc;
    t = a + y;
    v[0] = o[0] - c[0];
    v[2] = o[2] - c[2];
    y = v[2];
    len2 = y * y + v[0] * v[0];
    w = t - x;
    if (len2 > FUN_00665a60(w)) {
        b = v[2] * d[2] + v[0] * d[0];
        disc = len2 - FUN_00665a60(t);
        disc = FUN_00665a60(b) - disc;
        return NuSqrtSafe(disc) - b;
    }
    return 1e9f;
}

static void FUN_0093efe0(f32 *q, f32 *p, f32 a, f32 b) {
    f32 d[3];
    a = a + b;
    d[0] = p[0] - q[0];
    d[2] = p[2] - q[2];
    f64 x = d[0];
    f32 len2 = x * x + d[2] * d[2];
    if (len2 > FUN_00665a60(a)) {
        a = a / NuSqrtSafe(len2);
        d[0] = d[0] * a;
        d[2] = d[2] * a;
        p[0] = q[0] + d[0];
        p[2] = q[2] + d[2];
    }
}

static f32 FUN_0093f0c0(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len, f32 margin) {
    nuvec_sLb1 p;
    nuvec_sLb1 h = *(nuvec_sLb1 *)ext;
    h.x += margin;
    h.z += margin;
    nuvec_sLb1 d;
    d.x = a[0] - b[0];
    d.z = a[2] - b[2];
    f32 d2 = d.x * d.x + d.z * d.z;
    f32 m = h.x > h.z ? h.x : h.z;
    f32 s = m * (f64)1.4142135f + len;
    if (d2 < FUN_00665a60(s)) {
        FUN_00665dd0(&p.x, u, len);
        p.x += d.x;
        p.z += d.z;
        if ((-h.x > d.x && p.x < -h.x) || (d.x > h.x && p.x > h.x) || (-h.z > d.z && p.z < -h.z) || (d.z > h.z && p.z > h.z)) {
            return 1e9f;
        }
        if (u[0] > 0.0f) {
            if (d.x < 0.0f) {
                FLOCK_SET_X(p, -h.x - d.x, u);
            }
        } else if (d.x > 0.0f) {
            FLOCK_SET_X(p, h.x - d.x, u);
        }
        f32 d_a = p.x * p.x + p.z * p.z;
        if (u[2] > 0.0f) {
            if (d.z < 0.0f) {
                FLOCK_SET_Z(p, -h.z - d.z, u);
            }
        } else if (d.z > 0.0f) {
            FLOCK_SET_Z(p, h.z - d.z, u);
        }
        f32 d_b = p.x * p.x + p.z * p.z;
        return d_a < d_b ? d_a : d_b;
    }
    return 1e9f;
}

static f32 FUN_0093f0c0(f32 *ext, f32 *b, f32 *a, f32 *u, f32 margin) {
    nuvec_sLb1 p;
    nuvec_sLb1 h = *(nuvec_sLb1 *)ext;
    h.x += margin;
    h.z += margin;
    nuvec_sLb1 d;
    d.x = a[0] - b[0];
    d.z = a[2] - b[2];
    if (NuFabs(u[2] + u[0]) < (f64)0.0001f) {
        return 1e9f;
    }
    if (u[0] < 0.0f) {
        FLOCK_SET_X(p, -h.x - d.x, u);
    } else {
        FLOCK_SET_X(p, h.x - d.x, u);
    }
    f32 d_a = p.x * p.x + p.z * p.z;
    if (u[2] < 0.0f) {
        FLOCK_SET_Z(p, -h.z - d.z, u);
    } else {
        FLOCK_SET_Z(p, h.z - d.z, u);
    }
    f32 d_b = p.x * p.x + p.z * p.z;
    return d_a < d_b ? d_a : d_b;
}

static void FUN_0093b280(f32 *vec, f32 *pos, f32 *vel, f32 *s, f32 f) {
    nuvec_sLb1 b = *(nuvec_sLb1 *)vec;
    b.x += f;
    b.z += f;
    if (vel[0] < 0.0f) {
        if (pos[0] < s[0] - b.x) {
            pos[0] = s[0] - b.x;
            vel[0] = -vel[0];
        }
    } else {
        if (pos[0] > s[0] + b.x) {
            pos[0] = s[0] + b.x;
            vel[0] = -vel[0];
        }
    }
    if (vel[2] < 0.0f) {
        if (pos[2] < s[2] - b.z) {
            pos[2] = s[2] - b.z;
            vel[2] = -vel[2];
        }
    } else {
        if (pos[2] > s[2] + b.z) {
            pos[2] = s[2] + b.z;
            vel[2] = -vel[2];
        }
    }
}

void FUN_0093f1f0(void *worldLb1, GIZFLOCKLb1 *f);
void FUN_0093da80(void *worldLb1, GIZFLOCKLb1 *f);

void FUN_0093f1f0(void *worldLb1, GIZFLOCKLb1 *f) {
    FlockView_00667c60 *flock = (FlockView_00667c60 *)f;
    sGizFlockSysLb1 *sys = (sGizFlockSysLb1 *)worldLb1;
    f32 max_speed = flock->max_speed;
    i32 segment;
    // Exact, but this spelling is a guess: the two equal arms are joined and
    // leave one more use of `sys` and of the 0.
    if (sys->w2c) {
        segment = 0;
    } else {
        segment = 0;
    }
    f32 slow_speed = flock->slow_factor * flock->max_speed;
    f32 scared_speed = flock->scared_factor * flock->max_speed;
    f32 look_time = flock->look_time;
    f32 spline_speed = flock->spline_speed * max_speed;
    f32 side_sin = FUN_0093c430(0.34906587f);
    f32 side_cos = FUN_0093c430(1.9198623f);
    nuvec_sLb1 rays[2]; // the view direction turned to each side
    rays[0].y = 0.0f;
    rays[1].y = 0.0f;
    f32 rest_from = flock->rest_max + 5.0;
    f32 rest_to = flock->rest_max + 8.0;
    i32 spawn = 0;
    FlockCreature_00667c60 *creature;
    u32 i;
    flock->spawn_timer -= FRAMETIME;
    if (flock->spawn_timer < 0.0f) {
        spawn = 1;
    }
    creature = flock->creatures;
    for (i = 0; i < flock->countLb1; i++, creature++) {
        u8 flags = creature->flags;
        if (flags & 1) {
            nuvec_sLb1 pos;
            nuvec_sLb1 dir;
            nuvec_sLb1 step;
            nuvec_sLb1 delta;
            nuvec_sLb1 hit;
            nuvec_sLb1 side;
            nuvec_sLb1 target;
            nuvec_sLb1 away;
            f32 dists[2];
            f32 hits[2]; // kind of each side's nearest hit
            f32 speed;
            f32 target_speed;
            f32 look;
            f32 nearest;
            f32 nearest2;
            f32 sign;
            f32 angle;
            f32 dist;
            f32 dot;
            i32 hit_type; // kind of the nearest hit
            i32 avoiding;
            i32 scared;
            i32 spread;
            i32 both_clear; // nothing ahead on either side
            u32 j;
            pos = creature->pos;
            dir = creature->dir;
            speed = creature->speed;
            FUN_00665dd0(&step.x, &dir.x, speed);
            target_speed = max_speed;
            look = speed * look_time;
            nearest = look;
            nearest2 = look * look;
            // Exact, but this spelling is a guess: the two unused y give delta.y the
            // symbol number that sorts the products of `dot`.
            nuvec_sLb1 unused;
            (void)unused.y;
            (void)delta.y;
            NuVecZeroInline(&side.x);
            hit_type = 0;
            avoiding = 0;
            scared = 0;
            spread = 0;
            // Exact, but this spelling is a guess: always true, it adds expression
            // entries that sort the index of the creature loops below.
            __assume(spawn % 7 != 9);
            GIZFLOCKPOINTLb1 *point = flock->points;
            for (j = 0; j < (u32)(flock->point_count + sys->moved_count + sys->w2c); j++, point++) {
                if (j == flock->point_count) {
                    point = sys->points_end;
                }
                if (point->flags & 4) {
                    if (point->type == 0) {
                        dist = FUN_0093ed80(&point->pos.x, &pos.x, &dir.x, point->f18, look, flock->radius);
                        if (dist < nearest) {
                            nearest = dist;
                            nearest2 = dist * dist;
                            hit = point->pos;
                            sign = 1.0f;
                            hit_type = 1;
                        }
                    } else {
                        dist = FUN_0093f0c0(&point->pos.x, &point->v0c.x, &dir.x, &pos.x, look, flock->radius);
                        if (dist < nearest2) {
                            nearest = NuSqrtSafe(dist);
                            nearest2 = dist;
                            hit = point->pos;
                            sign = 1.0f;
                            hit_type = 2;
                        }
                    }
                }
            }
            for (j = 0; j < (u32)lb1_var_00ad2588; j++) {
                Boid0066b400 *boid = &lb1_var_00ad2288[j];
                FUN_00665da0(&delta.x, &pos.x, boid->pos);
                if (FUN_00665e10(&delta.x) < FUN_00665a60(boid->scale + look)) {
                    target_speed = scared_speed;
                    scared = 1;
                    if (speed < max_speed) {
                        speed = max_speed;
                    }
                    dist = FUN_0093ed80(boid->pos, &pos.x, &dir.x, boid->scale, look, 0.0f);
                    if (dist < nearest) {
                        nearest = dist;
                        nearest2 = dist * dist;
                        hit = *(nuvec_sLb1 *)boid->pos;
                        sign = 1.0f;
                        hit_type = 3;
                    }
                }
            }
            if (!(flock->flags & 0x4000)) {
                if (flock->flags & 8) {
                    dist = FUN_0093f0c0(&flock->area_size.x, &flock->center.x, &pos.x, &dir.x, -flock->radius);
                    if (dist < nearest2) {
                        nearest = NuSqrtSafe(dist);
                        hit = flock->center;
                        sign = -1.0f;
                        hit_type = 4;
                    }
                } else {
                    dist = FUN_0093eeb0(&flock->center.x, &pos.x, &dir.x, flock->area_radius, look, -flock->radius);
                    if (dist < nearest) {
                        nearest = dist;
                        hit = flock->center;
                        sign = -1.0f;
                        hit_type = 4;
                    }
                }
            }
            if (hit_type != 0) {
                u32 k;
                both_clear = 0;
                avoiding = 1;
                FUN_00665eb0(&rays[0].x, &dir.x, -side_sin, side_cos);
                FUN_00665eb0(&rays[1].x, &dir.x, side_sin, side_cos);
                for (k = 0; k < 2; k++) {
                    dists[k] = look;
                    point = flock->points;
                    for (j = 0; j < (u32)(flock->point_count + sys->moved_count + sys->w2c); j++, point++) {
                        if (j == flock->point_count) {
                            point = sys->points_end;
                        }
                        if (point->flags & 4) {
                            if (point->type == 0) {
                                dist = FUN_0093ed80(&point->pos.x, &pos.x, &rays[k].x, point->f18, look, flock->radius);
                                if (dist < dists[k]) {
                                    dists[k] = dist;
                                    hits[k] = 1.0f;
                                }
                            } else {
                                dist = FUN_0093f0c0(&point->pos.x, &point->v0c.x, &rays[k].x, &pos.x, look, flock->radius);
                                if (dist < FUN_00665a60(dists[k])) {
                                    dist = NuSqrtSafe(dist);
                                    dists[k] = dist;
                                    hits[k] = 2.0f;
                                }
                            }
                        }
                    }
                    for (j = 0; j < (u32)lb1_var_00ad2588; j++) {
                        Boid0066b400 *boid = &lb1_var_00ad2288[j];
                        dist = FUN_0093ed80(boid->pos, &pos.x, &rays[k].x, boid->scale, look, 0.0f);
                        if (dist < dists[k]) {
                            dists[k] = dist;
                            hits[k] = 3.0f;
                        }
                    }
                    if (!(flock->flags & 0x4000)) {
                        if (flock->flags & 8) {
                            dist = FUN_0093f0c0(&flock->area_size.x, &flock->center.x, &pos.x, &rays[k].x, -flock->radius);
                            if (dist < FUN_00665a60(dists[k])) {
                                dist = NuSqrtSafe(dist);
                                dists[k] = dist;
                                hits[k] = 4.0f;
                            }
                        } else {
                            dist = FUN_0093eeb0(&flock->center.x, &pos.x, &rays[k].x, flock->area_radius, look, -flock->radius);
                            if (dist < dists[k]) {
                                dists[k] = dist;
                                hits[k] = 4.0f;
                            }
                        }
                    }
                }
                if (dists[0] == look && dists[1] == look) {
                    both_clear = 1;
                } else {
                    if (flags & 4) {
                        FUN_00665d40(&side.x, &dir.x);
                    } else if (flags & 8) {
                        FUN_00665d60(&side.x, &dir.x);
                    } else if (dists[1] < dists[0]) {
                        FUN_00665d40(&side.x, &dir.x);
                        flags = (flags & ~8) | 4;
                        creature->flags = flags;
                    } else {
                        FUN_00665d60(&side.x, &dir.x);
                        flags = (flags & ~4) | 8;
                        creature->flags = flags;
                    }
                    flags = creature->flags;
                    if (flags & 4) {
                        if (nearest > dists[1]) {
                            nearest = dists[1];
                        }
                    } else {
                        if (nearest > dists[0]) {
                            nearest = dists[0];
                        }
                    }
                }
            }
            if (hit_type != 0) {
                if (both_clear) {
                    FUN_00665d40(&side.x, &dir.x);
                    FUN_00665da0(&delta.x, &pos.x, &hit.x);
                    dist = FUN_00665e10(&delta.x);
                    FUN_00665d80(&delta.x, &delta.x, &side.x);
                    if (dist > FUN_00665e10(&delta.x)) {
                        FUN_00665dc0(&side.x, &side.x);
                    }
                    creature->flags = flags & 0xf3;
                    FUN_00665dd0(&side.x, &side.x, sign);
                }
                if (nearest != 0.0f) {
                    f32 k;
                    FUN_00665dd0(&side.x, &side.x, speed * 0.03f);
                    k = (target_speed - slow_speed) * (nearest / look);
                    target_speed = slow_speed + k;
                } else {
                    FUN_00665dd0(&side.x, &side.x, 0.03f);
                    target_speed = slow_speed;
                }
                FUN_00665d80(&step.x, &step.x, &side.x);
            } else {
                flags &= 0xf3;
                creature->flags = flags;
            }
            if (flock->spline.hdr != NULL) {
                segment = creature->segment;
                if (!((FUN_0093a8c0_fn)FUN_0093a8c0)(&flock->spline, &target.x, &segment, &creature->frac, FRAMETIME * spline_speed, 0)) {
                    f32 radius2;
                    NuVecSubInlineLb1(&delta.x, &pos.x, &target.x);
                    radius2 = FUN_00665a60(flock->spline_radius);
                    if (radius2 > 0.0f) {
                        f32 off2 = NuVecMagSqrInline(&delta.x);
                        NuVecScaleInline(&delta.x, &delta.x, off2 / radius2 * -0.002f);
                        NuVecAddInlineLb1(&step.x, &step.x, &delta.x);
                    }
                }
            }
            if (!avoiding && !scared) {
                if (flock->rest_max > 0.0f) {
                    if (creature->rest_timer <= flock->rest_max) {
                        creature->rest_timer += FRAMETIME;
                        if (creature->rest_timer > flock->rest_max) {
                            creature->rest_timer = NuRandFloat() * (rest_to - rest_from) + flock->rest_max;
                            target_speed = 0.01f;
                        }
                    } else {
                        creature->rest_timer += FRAMETIME;
                        target_speed = 0.01f;
                        if (creature->rest_timer > rest_to) {
                            creature->rest_timer = NuRandFloat() * (flock->rest_max - flock->rest_min);
                            speed = slow_speed;
                        }
                    }
                }
                if (creature->rest_timer <= flock->rest_max) {
                    if (flock->turn_rate > 0.0f) {
                        creature->turn += FRAMETIME * (flock->turn_rate * FUN_00665a70());
                        if (creature->turn < -flock->turn_max) {
                            creature->turn = -flock->turn_max;
                        } else if (creature->turn > flock->turn_max) {
                            creature->turn = flock->turn_max;
                        }
                        FUN_0093c430(&delta.x, &(*(nuvec_sLb1 *)&v001).x, creature->turn * 0.2f);
                        NuVecAddInlineLb1(&delta.x, &delta.x, &(*(nuvec_sLb1 *)&v001).x);
                        NuVecScaleInline(&delta.x, &delta.x, 0.5f);
                        dot = NuVecDotInline(&delta.x, &(*(nuvec_sLb1 *)&v001).x);
                        angle = FUN_0093c4f0(dot);
                        if (delta.x < 0.0f) {
                            angle = 6.2831854820251465 - angle;
                        }
                        FUN_0093c430(&step.x, &step.x, angle);
                        FUN_0093c430(&dir.x, &dir.x, angle);
                    }
                    if (flock->flags & 1) {
                        u32 n;
                        for (j = 0; j < flock->countLb1; j++) {
                            FlockCreature_00667c60 *other = &flock->creatures[j];
                            FUN_00665da0(&delta.x, &other->pos.x, &pos.x);
                            other->dist2 = FUN_00665e10(&delta.x);
                        }
                        NuVecZeroInline(&away.x);
                        spread = 1;
                        dist = FUN_00665a60(flock->away_radius);
                        for (j = 0; j < flock->countLb1; j++) {
                            if (j != i && flock->creatures[j].dist2 < dist) {
                                FUN_00665da0(&delta.x, &flock->creatures[j].pos.x, &pos.x);
                                FUN_00665da0(&away.x, &away.x, &delta.x);
                            }
                        }
                        NuVecZeroInline(&delta.x);
                        n = 0;
                        dist = FUN_00665a60(flock->cohesion_radius);
                        for (j = 0; j < flock->countLb1; j++) {
                            if (j != i && flock->creatures[j].dist2 < dist) {
                                n++;
                                FUN_00665d80(&delta.x, &delta.x, &flock->creatures[j].pos.x);
                            }
                        }
                        if (n != 0) {
                            FUN_00665dd0(&delta.x, &delta.x, 1.0f / n);
                            FUN_00665da0(&delta.x, &delta.x, &pos.x);
                            if (n > flock->crowd_count) {
                                FUN_00665dd0(&delta.x, &delta.x, flock->cohesion * -0.01f);
                            } else {
                                FUN_00665dd0(&delta.x, &delta.x, flock->cohesion * 0.01f);
                            }
                            FUN_00665d80(&step.x, &step.x, &delta.x);
                        }
                        NuVecZeroInline(&delta.x);
                        n = 0;
                        dist = FUN_00665a60(flock->alignment_radius);
                        for (j = 0; j < flock->countLb1; j++) {
                            if (j != i && flock->creatures[j].dist2 < dist) {
                                n++;
                                FUN_00665d80(&delta.x, &delta.x, &flock->creatures[j].dir.x);
                            }
                        }
                        if (n != 0) {
                            FUN_00665dd0(&delta.x, &delta.x, 1.0f / n);
                            FUN_00665da0(&delta.x, &delta.x, &step.x);
                            if (n > flock->crowd_count) {
                                FUN_00665dd0(&delta.x, &delta.x, flock->alignment * -4.0f);
                            } else {
                                FUN_00665dd0(&delta.x, &delta.x, flock->alignment * 4.0f);
                            }
                            FUN_00665d80(&step.x, &step.x, &delta.x);
                        }
                    }
                    if (flock->center_pull > 0.0f) {
                        FUN_00665da0(&delta.x, &flock->center.x, &pos.x);
                        FUN_00665dd0(&delta.x, &delta.x, flock->center_pull);
                        FUN_00665d80(&step.x, &step.x, &delta.x);
                    }
                }
            }
            if (speed > target_speed) {
                speed *= 1.0f - FRAMETIME * 2.0f;
                if (speed < target_speed) {
                    speed = target_speed;
                }
            } else if (speed < target_speed) {
                speed *= 1.0f + FRAMETIME * 2.0f;
                if (speed > target_speed) {
                    speed = target_speed;
                }
            }
            FUN_00665e30(&step.x, &step.x);
            dir = step;
            FUN_00665dd0(&step.x, &step.x, speed);
            dot = dir.x * (*(nuvec_sLb1 *)&v001).x + dir.z * (*(nuvec_sLb1 *)&v001).z;
            angle = FUN_0093c4f0(dot);
            if (dir.x < 0.0f) {
                angle = 6.2831854820251465 - angle;
            }
            if (spread) {
                FUN_00665d80(&step.x, &step.x, &away.x);
            }
            FUN_00665dd0(&step.x, &step.x, FRAMETIME);
            FUN_00665d80(&pos.x, &pos.x, &step.x);
            if (!(flock->flags & 0x4000)) {
                if (flock->flags & 8) {
                    FUN_0093b280(&flock->area_size.x, &pos.x, &dir.x, &flock->center.x, -flock->radius);
                } else {
                    FUN_0093efe0(&flock->center.x, &pos.x, flock->area_radius, -flock->radius);
                }
            }
            creature->pos = pos;
            creature->angle = angle;
            creature->speed = speed;
            creature->dir = dir;
            creature->segment = (u8)segment;
        } else if (spawn) {
            creature->flags = flags | 1;
            flock->spawn_timer += flock->spawn_interval;
            flock->spawned_count++;
            if (flock->spawn_timer > 0.0f) {
                spawn = 0;
            }
        }
    }
}

void GizFlock_Activate(GIZMOLb1 *gizmoLb1, i32 active);
void GizFlock_Reset(void *worldLb1, void *unused, void *progress);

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
