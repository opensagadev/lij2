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
// The gizmo callbacks (Mac GizFlock_*), named by their RegisterGizmo
// 0x66c150 slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct nufpar_s NUFPAR;

typedef struct GIZFLOCKEXTRA_s {
    u32 pad0;
    f32 anim_speed; // 0x04
} GIZFLOCKEXTRA;

struct Boid0066b400 {
    u16 kind;
    u16 pad2;
    f32 pos[3];
    f32 scale;
    f32 w;
};

void GizFlock_Config_anim_speed(NUFPAR *parser);

i32 flock_gizmotype_id = -1;
void *g_unk00967db8[4] = {(void *)"anim_speed", (void *)GizFlock_Config_anim_speed, 0, 0};
Boid0066b400 g_unk00ad2288[32] = {0};
static i32 g_unk00ad2588 = 0;
GIZFLOCKEXTRA *g_unk00ad258c = 0;
u8 g_unk00ad2590 = 0;
u8 g_unk00ad2591 = 0;
u16 g_unk00ad2594 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);

f32 NuSinApproxRad_006657d0(f32 angle);

extern f32 NuFmin(f32 a, f32 b);
extern f32 NuFmax(f32 a, f32 b);

f32 FUN_00665a10(f32 sin);

static void NuVecZeroInline(f32 *v);

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

static __declspec(noinline) f32 FUN_00665a70(void) {
    f32 r = (f32)(NuRandFloat() * 2.0f - 1.0);
    return r;
}

// Keeps FUN_00665a70 alive and static; no caller is known.
f32 Unk_InlineUser_00665a70(void) {
    return FUN_00665a70();
}

static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);

static __forceinline f32 FlockSq(f32 x) {
    return x * x;
}

f32 NuSqrtSafe(f32 x);

static f32 NuVecMagSqrInline(f32 *v);

static __forceinline void FlockVecSub(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __forceinline f32 FlockVecMagSqr(f32 *v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static f32 NuVecDistSqrUnk(f32 *v0, f32 *v1, f32 *d) {
    f32 dist[3];
    if (d != 0) {
        FlockVecSub(d, v0, v1);
        return FlockVecMagSqr(d);
    } else {
        FlockVecSub(dist, v0, v1);
        return FlockVecMagSqr(dist);
    }
}

// Keeps NuVecDistSqrUnk alive and static until its caller is in this file.
f32 Unk_InlineUser_00665b70(f32 *a, f32 *b, f32 *d) {
    return NuVecDistSqrUnk(a, b, d) + NuVecDistSqrUnk(b, a, d);
}

f32 NuFParGetFloat(NUFPAR *parser);

extern "C" f64 FUN_00742510(f64 x);

static __declspec(noinline) void FUN_00665c90(f32 *out, f32 *in, f32 angle) {
    f32 c = NuSinApproxRad_006657d0((f32)(angle + (f64)1.5707964f));
    f32 s = NuSinApproxRad_006657d0(angle);
    f32 x = in[0] * c + in[2] * s;
    out[2] = in[2] * c - in[0] * s;
    out[0] = x;
    out[1] = in[1];
}

// Keeps FUN_00665c90 alive and static; no caller is known.
void Unk_InlineUser_00665c90(f32 *out, f32 *in, f32 angle) {
    FUN_00665c90(out, in, angle);
}

static __declspec(noinline) void FUN_00665d00(f32 *out, f32 *in, f32 s, f32 c) {
    f32 x = in[0] * c + in[2] * s;
    out[2] = in[2] * c - in[0] * s;
    out[0] = x;
    out[1] = in[1];
}

// Keeps FUN_00665d00 alive and static; no caller is known.
void Unk_InlineUser_00665d00(f32 *out, f32 *in, f32 s, f32 c) {
    FUN_00665d00(out, in, s, c);
}

static __declspec(noinline) void FUN_00665d40(f32 *out, f32 *in) {
    out[0] = -in[2];
    out[1] = 0.0f;
    out[2] = in[0];
}

// Keeps FUN_00665d40 alive and static; no caller is known.
void Unk_InlineUser_00665d40(f32 *out, f32 *in) {
    FUN_00665d40(out, in);
}

static __declspec(noinline) void FUN_00665d60(f32 *out, f32 *in) {
    out[0] = in[2];
    out[1] = 0.0f;
    out[2] = -in[0];
}

// Keeps FUN_00665d60 alive and static; no caller is known.
void Unk_InlineUser_00665d60(f32 *out, f32 *in) {
    FUN_00665d60(out, in);
}

static __declspec(noinline) void FUN_00665d80(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] + b[0];
    out[2] = a[2] + b[2];
}

// Keeps FUN_00665d80 alive and static; no caller is known.
void Unk_InlineUser_00665d80(f32 *out, f32 *a, f32 *b) {
    FUN_00665d80(out, a, b);
}

static __declspec(noinline) void FUN_00665da0(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] - b[0];
    out[2] = a[2] - b[2];
}

static __declspec(noinline) void FUN_00665dc0(f32 *out, f32 *in) {
    out[0] = -in[0];
    out[2] = -in[2];
}

// Keeps FUN_00665da0 alive and static; no caller is known.
void Unk_InlineUser_00665da0(f32 *out, f32 *a, f32 *b) {
    FUN_00665da0(out, a, b);
}

// Keeps FUN_00665dc0 alive and static; no caller is known.
void Unk_InlineUser_00665dc0(f32 *out, f32 *in) {
    FUN_00665dc0(out, in);
}

static __declspec(noinline) void FUN_00665dd0(f32 *out, f32 *in, f32 s) {
    out[0] = in[0] * s;
    out[2] = in[2] * s;
}

// Keeps FUN_00665dd0 alive and static; no caller is known.
void Unk_InlineUser_00665dd0(f32 *out, f32 *in, f32 s) {
    FUN_00665dd0(out, in, s);
}

static __declspec(noinline) f32 FUN_00665df0(f32 *a, f32 *b) {
    f32 r = a[0] * b[0] + a[2] * b[2];
    return r;
}

// Keeps FUN_00665df0 alive and static; no caller is known.
f32 Unk_InlineUser_00665df0(f32 *a, f32 *b) {
    return FUN_00665df0(a, b);
}

static __declspec(noinline) f32 FUN_00665e10(f32 *v) {
    f32 r = v[0] * v[0] + v[2] * v[2];
    return r;
}

// Keeps FUN_00665e10 alive and static; no caller is known.
f32 Unk_InlineUser_00665e10(f32 *v) {
    return FUN_00665e10(v);
}

static __declspec(noinline) f32 FUN_00665e30(f32 *in, f32 *out) {
    f32 len2 = in[0] * in[0] + in[2] * in[2];
    f32 len = NuSqrtSafe(len2);
    f32 scale;
    if (len > 0.000001f) {
        scale = 1.0f / len;
    } else {
        scale = 0.0f;
    }
    out[0] = in[0] * scale;
    out[2] = in[2] * scale;
    return len;
}

// Keeps FUN_00665e30 alive and static; no caller is known.
f32 Unk_InlineUser_00665e30(f32 *in, f32 *out) {
    return FUN_00665e30(in, out);
}

static __declspec(noinline) void FUN_00665eb0(f32 *out, f32 *in, f32 s, f32 c) {
    f32 x = in[0] * c + in[2] * s;
    out[2] = in[2] * c - in[0] * s;
    out[0] = x;
}

// Keeps FUN_00665eb0 alive and static; no caller is known.
void Unk_InlineUser_00665eb0(f32 *out, f32 *in, f32 s, f32 c) {
    FUN_00665eb0(out, in, s, c);
}

struct Unk6665f10Inner {
    char pad0[0x34];

    struct {
        void *ptr;
        i32 extra;
    } ents[1];

    char pad1[0x5c - 0x3c];
    u8 count;
};

struct Unk665f10 {
    u8 pad00[0x205c - 0x0];
    Unk6665f10Inner *inner;
    u8 pad2060[0x481c - 0x2060];
};
struct nugscn_s;
extern void NuGScnRemove(nugscn_s *p);

void GizFlock_Config_anim_speed(NUFPAR *parser);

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

typedef struct GIZFLOCKPROGRESS_s {
    u32 a0[1]; // 0x00
    u32 a4[1]; // 0x04
    u32 a8[1]; // 0x08
    u32 ac[1]; // 0x0c
} GIZFLOCKPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 NuSpecialExistsFn(nuhspecial_s *special);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

struct Ent006662d0 {
    char pad0[0x20];
    char name[0x40];
};

struct List006662d0 {
    char pad0[0x18];
    Ent006662d0 *a;
    u16 a_count;
    char pad1e[0x28 - 0x1e];
    Ent006662d0 *b;
    u16 b_count;
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

GIZFLOCK *GizFlock_FindByName(const char *name);

void GizFlock_ActivateAntinode(struct sGizFlockAntinode *antinode, int on) {
    char *p = (char *)antinode;
    if (p) {
        if (on) {
            p[0x1d] |= 4;
        } else {
            p[0x1d] &= ~4;
        }
    }
}

struct Entry0093a5b0 {
    u32 pos[3];
    char pad0[0x18 - 12];
    f32 val;
    u8 b1c;
    u8 b1d;
    char pad1[0xa0 - 0x1e];
};

struct Pool0093a5b0 {
    char pad0[4];
    u16 enabled;
    char pad1[0x28 - 6];
    Entry0093a5b0 *entries;
    u16 used;
    char pad2[0x62 - 0x2e];
    u16 capacity;
};

struct Owner0093a5b0 {
    u8 pad00[0x205c - 0x0];
    Pool0093a5b0 *pool; // 0x205c
};

Entry0093a5b0 *GizFlock_AddDynamicAntinodeSphere(Owner0093a5b0 *o, Entry0093a5b0 *src, f32 val) {
    Pool0093a5b0 *p;
    if (o && (p = o->pool) && p->enabled && p->used < p->capacity) {
        Entry0093a5b0 *e = &p->entries[p->used++];
        e->b1d = 0xc;
        e->b1c = 0;
        e->pos[0] = src->pos[0];
        e->pos[1] = src->pos[1];
        e->pos[2] = src->pos[2];
        e->val = val;
        return e;
    }
    return 0;
}

void GizFlock_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL || world->gizflock_sys == NULL) {
        return;
    }
    for (i32 i = 0; i < world->gizflock_sys->count; i++) {
        if (NuStrLen(world->gizflock_sys->flocks[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->gizflock_sys->flocks[i]);
        }
    }
}

i32 Unk_0093a6a0(i32 a) {
    return a;
}

GIZFLOCK *GizFlock_FindByName(const char *name, WORLDINFO_s *world) {
    i32 i;
    for (i = 0; i < world->gizflock_sys->count; i++) {
        if (NuStrICmp(world->gizflock_sys->flocks[i].name, name) == 0) {
            return &world->gizflock_sys->flocks[i];
        }
    }
    for (i = 0; i < world->gizflock_sys->dyn_count; i++) {
        if (NuStrICmp(world->gizflock_sys->dyn_flocks[i].name, name) == 0) {
            return &world->gizflock_sys->dyn_flocks[i];
        }
    }
    return NULL;
}

char *GizFlock_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "Triggered";
        case 1:
            return "Finished";
    }
    return NULL;
}

i32 GizFlock_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

i32 edSpline_GetNumSplines(WORLDINFO_s *p_);
i32 edSpline_GetSplineType(WORLDINFO_s *p_, i32 i);
i32 edSpline_GetSplinePtr(WORLDINFO_s *p_, i32 i);
extern i32 dat_00ad1fd0;

void GizFlock_CalcSplineLengths(WORLDINFO_s *p_);

void GizFlockSpline_SetLengthPtr(WORLDINFO_s *p_, i32 *q) {
    char *p = (char *)p_;
    if (p != 0) {
        char *s = *(char **)(p + 0x205c);
        if (s != 0) {
            u32 n = edSpline_GetNumSplines((WORLDINFO_s *)p);
            i32 acc = *(i32 *)(s + 0x30);
            for (u32 i = 0; i < n; i++) {
                if (edSpline_GetSplineType((WORLDINFO_s *)p, i) == dat_00ad1fd0) {
                    i16 *e = (i16 *)edSpline_GetSplinePtr((WORLDINFO_s *)p, i);
                    if ((i16 *)q[0] == e) {
                        q[1] = acc;
                        return;
                    }
                    acc += *e * 4;
                }
            }
        }
    }
}

i32 FUN_0093a890(i16 **p) {
    return **p;
}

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

char *FUN_0093a8a0(Unk006667f0Spline *s, i32 i) {
    Unk006667f0Hdr *h = s->hdr;
    return h->data + h->stride * i;
}

struct FlockRawVec3 {
    u32 x, y, z;
};

// Advance along the spline from segment *seg / fraction *frac by dist; writes
// the position to pos. Returns 1 when the end is reached without wrapping.
i32 FUN_0093a8c0(Unk006667f0Spline *s, f32 *pos, i32 *seg, f32 *frac, f32 dist, i32 wrap) {
    i32 n = 1 + *seg;
    i32 count = s->hdr->count;

    f32 *temp15;
    if (n == count) {
        n = 0;
    }
    f32 zero = 0.0f;
    f32 *len;
    f32 d = *frac * s->lens[n];
    dist = d + dist;
    while (dist > s->lens[n]) {
        dist = dist - s->lens[n];
        n++;
        if (n == count) {
            if (wrap == 0) {
                *frac = 1.0f;
                *(FlockRawVec3 *)pos = *(FlockRawVec3 *)(s->hdr->data + s->hdr->stride * (*seg + 1));
                return 1;
            }
            n = 0;
        }
        (*seg)++;
        if (*seg == count) {
            *seg = 0;
        }
    }
    len = &s->lens[n];
    if (*len > 0.0f) {
        *frac = dist / *len;
        *(FlockRawVec3 *)pos = *(FlockRawVec3 *)(s->hdr->data + s->hdr->stride * *seg);
        f32 *p1 = (f32 *)(s->hdr->data + s->hdr->stride * n);
        f32 df[3];
        df[0] = p1[0] - pos[0];
        df[1] = p1[1] - pos[1];
        df[2] = p1[2] - pos[2];
        dist = *frac;
        df[0] *= dist;
        df[1] *= dist;
        df[2] *= dist;
        pos[0] += df[0];
        pos[1] = pos[1] + df[1];
        pos[2] += df[2];
        return 0;
    }
    *frac = zero;
    *(FlockRawVec3 *)pos = *(FlockRawVec3 *)(s->hdr->data + s->hdr->stride * *seg);
    return 0;
}

static __inline f32 FlockRandSigned(void) {
    f32 r = (f32)(NuRandFloat() * 2.0f - 1.0);
    return r;
}

struct GameObject_s;
struct MINIANIMPACKET_s;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);

extern nuvec_s v001;
extern i16 g_unk00961a54;

struct FlockInitCreature {
    nuvec_s pos; // 0x00
    nuvec_s vel; // 0x0c
    f32 f18;     // 0x18
    f32 f1c;     // 0x1c
    u8 pad20[4];
    f32 f24; // 0x24
    u8 b28;  // 0x28
    u8 b29;  // 0x29
    u8 pad2a[2];
    f32 f2c; // 0x2c
    f32 f30; // 0x30
    f32 f34; // 0x34
};

struct FlockInitView {
    u8 pad00[0x10];
    FlockInitCreature *creatures; // 0x10
    u16 count;                    // 0x14
    u8 pad16[2];
    u32 flags;      // 0x18
    nuvec_s pos;    // 0x1c
    nuvec_s center; // 0x28
    f32 f34[4];     // 0x34
    u8 pad44[0x28];
    f32 f6c; // 0x6c
    u8 pad70[0xc];
    f32 f7c; // 0x7c
    u8 pad80[4];
    f32 f84;     // 0x84
    u32 i88;     // 0x88
    u32 i8c;     // 0x8c
    f32 f90;     // 0x90
    nuvec_s v94; // 0x94
    u8 padA0[0xc];
    Unk006667f0Spline spline; // 0xac
    u8 padB4[4];
    f32 fb8; // 0xb8
    u8 padBC[0x10];
    f32 anim_time; // 0xcc
    u8 padD0[4];
    u8 packets[5][0x24]; // 0xd4
    u8 pad188[8];
    u8 kind; // 0x190
    u8 pad191[3];
    nuvec_s v194;  // 0x194
    f32 f1a0;      // 0x1a0
    f32 f1a4;      // 0x1a4
    f32 f1a8;      // 0x1a8
    f32 f1ac;      // 0x1ac
    nuvec_s v1b0;  // 0x1b0
    u16 hit_count; // 0x1bc
    u8 pad1be[0x12];
    u16 b0 : 1; // 0x1d0
    u16 active : 1;
    u16 triggered : 1;
    u16 finished : 1;
    u16 b4 : 1;
};

void GizFlock_Reset(void *world, void *data, void *progress_ptr);

void GizFlock_Activate(GIZMO *gizmo, i32 active);

void *GizFlock_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZFLOCKPROGRESS));
}

void GizFlock_ClearProgress(void *world, void *progress_ptr) {
    GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->a0[0] = 0xffffffff;
        progress->a4[0] = 0xffffffff;
        progress->a8[0] = 0;
        progress->ac[0] = 0;
    }
}

extern "C" i32 EdFileReadInt(void);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void GizFlock_CalcSplineLengths(WORLDINFO_s *world);
void GizFlockSpline_SetLengthPtr(WORLDINFO_s *p_, i32 *q);
extern i32 (*g_unk010964dc)(i32 id);
extern char *(*g_unk00ad6904)(i32 id);

struct Rec0093aaa0 {
    u8 pad00[0x1e8 - 0x0];
    u8 mask; // 0x1e8
    u8 pad1e9[0x1ec - 0x1e9];
};

struct Set0093aaa0 {
    Rec0093aaa0 *recs;
    u16 count;
};

void GizFlock_StoreProgress(i32 enable, Set0093aaa0 *set, u32 *bits) {
    Rec0093aaa0 *rec;
    i32 i;
    if (bits == NULL) {
        return;
    }
    if (set == NULL) {
        return;
    }
    bits[0] = 0xffffffffu;
    bits[1] = 0xffffffffu;
    bits[2] = 0;
    bits[3] = 0;
    if (enable == 0 || set->count == 0) {
        return;
    }
    rec = set->recs;
    for (i = 0; i < set->count; ++i, ++rec) {
        i32 word;
        u32 mask;
        word = i / 32;
        mask = 1u << (i & 31);
        if (!(rec->mask & 1)) {
            bits[word] &= ~mask;
        }
        if (!(rec->mask & 2)) {
            bits[word + 1] &= ~mask;
        }
        if (rec->mask & 4) {
            bits[word + 2] |= mask;
        }
        if (rec->mask & 8) {
            bits[word + 3] |= mask;
        }
    }
}

static __inline void FlockSetX_00669500(nuvec_s *p, f64 x, const f32 *u) {
    p->x = x;
    p->z = x * u[2] / u[0];
}

static __inline void FlockSetZ_00669500(nuvec_s *p, f64 z, const f32 *u) {
    p->x = u[0] * z / u[2];
    p->z = z;
}

static __inline void FlockScale_00669280(nuvec_s *p, const f32 *u, f32 s) {
    p->x = u[0] * s;
    p->z = u[2] * s;
}

static __inline f32 FlockSqr_00669280(f32 a) {
    f32 r = a * a;
    return r;
}

// 3D form of FlockRayBox_00669280 (y is carried, never clipped).
// original takes u/a/b in ecx/eax/esi.
static f32 FlockRayBox3_0093ab50(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len, f32 margin) {
    nuvec_s p;
    nuvec_s h = *(nuvec_s *)ext;
    h.x += margin;
    h.z += margin;
    nuvec_s d;
    d.x = a[0] - b[0];
    d.y = a[1] - b[1];
    d.z = a[2] - b[2];
    f32 d2 = d.x * d.x + d.y * d.y + d.z * d.z;
    f32 m = h.x > h.z ? h.x : h.z;
    f32 s = m * (f64)1.4142135f + len;
    if (d2 < FlockSqr_00669280(s)) {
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
                FlockSetX_00669500(&p, -h.x - d.x, u);
            }
        } else if (d.x > 0.0f) {
            FlockSetX_00669500(&p, h.x - d.x, u);
        }
        f32 d_a = p.x * p.x + p.y * p.y + p.z * p.z;
        if (u[2] > 0.0f) {
            if (d.z < 0.0f) {
                FlockSetZ_00669500(&p, -h.z - d.z, u);
            }
        } else if (d.z > 0.0f) {
            FlockSetZ_00669500(&p, h.z - d.z, u);
        }
        f32 d_b = p.x * p.x + p.y * p.y + p.z * p.z;
        return d_a < d_b ? d_a : d_b;
    }
    return 1e9f;
}

static __inline void FlockSetZ_00667aa0(nuvec_s *p, f64 z, const f32 *u) {
    p->x = u[0] * z / u[2];
    p->z = z;
}

static __inline void FlockSetX_00667aa0(nuvec_s *p, f64 x, const f32 *u) {
    p->x = x;
    p->y = 0.0f;
    p->z = x * u[2] / u[0];
}

static void FlockBounce_0093af30(f32 *s, f32 *vec, f32 *vel, f32 *pos, f32 f) {
    nuvec_s b = *(nuvec_s *)vec;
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

static __inline void FlockPerp_00667c60(f32 *out, f32 *in);
static __inline void FlockAddXZ_00667c60(f32 *out, f32 *a, f32 *b);
static __inline void FlockNegXZ_00667c60(f32 *out, f32 *in);
static __inline void FlockScaleXZ_00667c60(f32 *out, f32 *in, f32 s);
static __inline void FlockRotateY_00667c60(f32 *out, const f32 *in, f32 angle);
extern f32 FRAMETIME;

struct FlockCreature_00667c60 {
    nuvec_s pos; // 0x00
    nuvec_s dir; // 0x0c
    f32 angle;   // 0x18
    f32 speed;   // 0x1c
    f32 dist2;   // 0x20, to the creature being moved
    f32 frac;    // 0x24, along the spline segment
    u8 flags;    // 0x28, 1 alive, 2 finished
    u8 segment;  // 0x29
    u8 pad2a[2];
    f32 turn;       // 0x2c
    f32 climb;      // 0x30
    f32 rest_timer; // 0x34
};

struct FlockView_00667c60 {
    u8 pad00[0x10];
    FlockCreature_00667c60 *creatures; // 0x10
    u16 count;                         // 0x14
    u8 pad16[2];
    u32 flags;        // 0x18
    nuvec_s position; // 0x1c
    nuvec_s center;   // 0x28
    f32 turn_rate;    // 0x34
    f32 turn_max;     // 0x38
    f32 climb_rate;   // 0x3c
    f32 climb_max;    // 0x40
    f32 rest_min;     // 0x44
    f32 rest_max;     // 0x48
    u8 pad4c[0x54 - 0x4c];
    u16 crowd_count; // 0x54
    u8 pad56[2];
    f32 cohesion;          // 0x58
    f32 cohesion_radius;   // 0x5c
    f32 away_radius;       // 0x60
    f32 alignment;         // 0x64
    f32 alignment_radius;  // 0x68
    f32 max_speed;         // 0x6c
    f32 slow_factor;       // 0x70
    f32 scared_factor;     // 0x74
    f32 look_time;         // 0x78
    f32 radius;            // 0x7c
    f32 spawn_interval;    // 0x80
    f32 spawn_timer;       // 0x84
    u32 spawned_count;     // 0x88
    u32 finished_count;    // 0x8c
    f32 area_radius;       // 0x90
    nuvec_s area_size;     // 0x94
    f32 center_pull;       // 0xa0
    GIZFLOCKPOINT *points; // 0xa4
    u16 point_count;       // 0xa8
    u8 padaa[2];
    Unk006667f0Spline spline; // 0xac
    f32 spline_speed;         // 0xb4
    f32 spline_radius;        // 0xb8
    u8 padbc[0x1bc - 0xbc];
    u16 hit_count; // 0x1bc
    u8 pad1be[2];
    f32 min_dist;    // 0x1c0
    nuvec_s min_pos; // 0x1c4
    u16 b0 : 1;
    u16 active : 1;    // 0x1d0 bit 1
    u16 triggered : 1; // 0x1d0 bit 2
    u16 finished : 1;  // 0x1d0 bit 3
};

void FUN_00667c60(void *world, GIZFLOCK *f);

static void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count, sGizFlockSys *sys);

// Same body as FlockBounce_0093af30, a second copy.
// original takes vel/pos/s in ecx/edx/esi.
static void FlockBounce_0093b280(f32 *vec, f32 *pos, f32 *vel, f32 *s, f32 f) {
    nuvec_s b = *(nuvec_s *)vec;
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

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
void FUN_006696e0(void *world, GIZFLOCK *f);
void FUN_00667c60(void *world, GIZFLOCK *f);

struct CHARACTER_MODEL_LAYERS;

struct Blk8 {
    f32 weight; // 0x00
    i32 f1;
    i32 idx;  // 0x08
    i32 next; // 0x0c
    i32 a;    // 0x10
    i32 b;    // 0x14
    i32 c;    // 0x18
    i32 d;    // 0x1c
};

extern i16 g_unk00961adc;
extern i16 g_unk00961a54;
extern "C" f32 NuAnimEndFrame(void *animation_data);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model_, MINIANIMPACKET_s *mini_packet, f32 frame_step, f32 movement_speed, f32 blend_step);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet, ANIMPACKET_s *packet);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 SetRndrBlock(Blk8 *src, i32 value);
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix, numtx_s *secondary, numtx_s *reflection, numtx_s *auxiliary,
                           char *object, u32 flags, void *character_data);

struct FlockCharModel {
    u32 pad0[3];
    void **animations; // 0x0c
    u32 pad10[(0x6c - 0x10) / 4];
};

struct APICHARSYS_s {
    u32 pad0[6];
    FlockCharModel *models; // 0x18
    i16 *model_ids;         // 0x1c
    u8 *char_data;          // 0x20
};

extern APICHARSYS_s *apicharsys;

struct FlockPlayerView {
    u32 pad0[0x17];
    nuvec_s pos; // 0x5c
    u32 pad68[(0x1fc - 0x68) / 4];
    u32 flags; // 0x1fc
};

extern GameObject_s *Player[32];
struct JObj;

struct FlockCreatureView {
    nuvec_s pos; // 0x00
    u32 pad0c[3];
    f32 angle; // 0x18
    u32 pad1c[3];
    u8 flags; // 0x28
    u8 pad29[3];
    u32 pad2c[3];
};

struct FlockDrawView {
    u32 pad0[4];
    FlockCreatureView *creatures; // 0x10
    u16 count;                    // 0x14
    u16 pad16;
    u32 flags; // 0x18
    u32 pad1c[(0xbc - 0x1c) / 4];
    nuhspecial_s special; // 0xbc
    f32 anim_speed;       // 0xc8
    f32 anim_time;        // 0xcc
    u16 char_id;          // 0xd0
    u16 padd2;
    MINIANIMPACKET_s packets[5]; // 0xd4
    u32 pad188[(0x1bc - 0x188) / 4];
    u16 hit_count; // 0x1bc
    u16 pad1be;
    f32 min_dist;    // 0x1c0
    nuvec_s min_pos; // 0x1c4
    u8 b1d0;         // 0x1d0
    u8 pad1d1[3];
    u32 pad1d4;
};

// Inlined copies of the flat (xz) vector helpers above.
static __inline void FlockPerp_00667c60(f32 *out, f32 *in) {
    out[0] = -in[2];
    out[1] = 0.0f;
    out[2] = in[0];
}

static __inline void FlockAddXZ_00667c60(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] + b[0];
    out[2] = a[2] + b[2];
}

static __inline void FlockNegXZ_00667c60(f32 *out, f32 *in) {
    out[0] = -in[0];
    out[2] = -in[2];
}

static __inline void FlockScaleXZ_00667c60(f32 *out, f32 *in, f32 s) {
    out[0] = in[0] * s;
    out[2] = in[2] * s;
}

// Same rotation as FUN_00665c90, inlined.
static __inline void FlockRotateY_00667c60(f32 *out, const f32 *in, f32 angle) {
    f32 c = NuSinApproxRad_006657d0((f32)(angle + (f64)1.5707964f));
    f32 s = NuSinApproxRad_006657d0(angle);
    f32 x = in[0] * c + in[2] * s;
    out[2] = in[2] * c - in[0] * s;
    out[0] = x;
    out[1] = in[1];
}

static __inline f32 FlockAngle_00667c60(f32 *dir) {
    f32 angle = FUN_00665a10(NuVecDotInline(dir, &v001.x));
    if (dir[0] < 0.0f) {
        angle = 6.2831854820251465 - angle;
    }
    return angle;
}

static __inline void FlockPerpXZ_006696e0(f32 *out, f32 *in) {
    out[0] = -in[2];
    out[2] = in[0];
}

static __inline void FlockRight_006696e0(f32 *out, f32 *in) {
    out[0] = in[2];
    out[2] = -in[0];
}

static __inline void FlockSubXZ_006696e0(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] - b[0];
    out[2] = a[2] - b[2];
}

static __inline f32 FlockMagSqrXZ_006696e0(f32 *v) {
    f32 r = v[0] * v[0] + v[2] * v[2];
    return r;
}

static __inline void FlockTurnXZ_006696e0(f32 *out, f32 *in, f32 s, f32 c) {
    f32 x = in[0] * c + in[2] * s;
    out[2] = in[2] * c - in[0] * s;
    out[0] = x;
}

static __inline void FlockNormaliseXZ_006696e0(f32 *in, f32 *out) {
    f32 len = NuSqrtSafe(FlockMagSqrXZ_006696e0(in));
    f32 scale;
    if (len > 0.000001f) {
        scale = 1.0f / len;
    } else {
        scale = 0.0f;
    }
    out[0] = in[0] * scale;
    out[2] = in[2] * scale;
}

void FUN_006696e0(void *world, GIZFLOCK *f);

static __declspec(noinline) void FUN_0066acd0(void *world, GIZFLOCK *f) {
    if (f->w1bc != 0) {
        GameAudio_PlaySfxById(g_unk01096610->GetSfxId("Bat_Swarm"), &f->v1c4, 0, 0);
    }
    if (f->flags_lo & 2) {
        FUN_00667c60(world, f);
    } else {
        FUN_006696e0(world, f);
    }
}

// Keeps FUN_0066acd0 alive and static; no caller is known.
void Unk_InlineUser_0066acd0(void *world, GIZFLOCK *f) {
    FUN_0066acd0(world, f);
}

static __declspec(noinline) void FUN_0066ad20(numtx_s *m, nuvec_s *pos, f32 angle) {
    NuMtxSetRotationY(m, 0x8000 - (i32)(angle * (f64)-10430.378f));
    m->m30 = pos->x;
    m->m31 = pos->y;
    m->m32 = pos->z;
}

// Keeps FUN_0066ad20 alive and static; no caller is known.
void Unk_InlineUser_0066ad20(numtx_s *m, nuvec_s *pos, f32 angle) {
    FUN_0066ad20(m, pos, angle);
}

// Animates one flock's creature models (char special) or draws its creature
// specials (extra special); the flock arrives in esi.
static void FUN_0066ad60(FlockDrawView *f) {
    Blk8 blks[5];
    ANIMPACKET_s full;
    numtx_s mtx;
    nuvec_s d;
    FlockPlayerView *p1;
    FlockPlayerView *p2;
    MINIANIMPACKET_s *pk;
    FlockCreatureView *c;
    FlockCharModel *model;
    f32 t;
    f32 dist;
    f32 step;
    f32 acc;
    i32 i;
    i32 b;
    i32 per;
    i32 idx;
    i32 nxt;

    if (f->flags & 0x10000) {
        t = f->anim_time;
        memset(blks, 0, sizeof(blks));
        for (i = 0; i < 5; i++) {
            idx = (i32)t;
            blks[i].idx = idx;
            nxt = idx + 1;
            blks[i].weight = 1.0f - (t - idx);
            if (nxt >= 8) {
                nxt = 0;
            }
            t = (f32)(t + 1.3333333730697632);
            blks[i].next = nxt;
            blks[i].d = 0x20;
            blks[i].c = 0x80;
            blks[i].b = 0x80;
            blks[i].a = 0x80;
            if (t >= 8.0f) {
                t = (f32)(t - 8.0);
            }
        }
        f->anim_time = f->anim_speed * FRAMETIME + f->anim_time;
        if (f->anim_time >= 8.0f) {
            f->anim_time = 0.0f;
        }
    } else if (f->flags & 0x20000) {
        if ((i16)f->char_id >= 0) {
            if (f->b1d0 & 4) {
                if (f->packets[0].requested_animation_id != g_unk00961adc) {
                    step = NuAnimEndFrame(apicharsys->models[apicharsys->model_ids[(i16)f->char_id]].animations[g_unk00961adc]) / 6.0;
                    acc = 0.0f;
                    for (i = 0; i < 5; i++) {
                        f->packets[i].requested_animation_id = g_unk00961adc;
                        ResetMiniAnimPacket(&f->packets[i], g_unk00961adc);
                        f->packets[i].previous_time = acc;
                        f->packets[i].current_time = acc;
                        acc = acc + step;
                    }
                }
            } else if (f->packets[0].requested_animation_id != g_unk00961a54) {
                step = NuAnimEndFrame(apicharsys->models[apicharsys->model_ids[(i16)f->char_id]].animations[g_unk00961a54]) / 6.0;
                acc = 0.0f;
                for (i = 0; i < 5; i++) {
                    f->packets[i].requested_animation_id = g_unk00961a54;
                    ResetMiniAnimPacket(&f->packets[i], g_unk00961a54);
                    f->packets[i].previous_time = acc;
                    f->packets[i].current_time = acc;
                    acc = acc + step;
                }
            }
        }
    }
    if ((f->flags & 0x20000) && (i16)f->char_id >= 0) {
        per = (i32)f->count / 5;
        pk = &f->packets[0];
        b = 0;
        UpdateMiniAnimPacket((CHARACTERMODEL_s *)((CHARACTER_MODEL_LAYERS *)&apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]),
                             pk, FRAMETIME * 30.0, 1.0f, FRAMETIME);
        AnimPacket_MiniToFull(pk, &full);
        for (i = 0; i < f->count; i++) {
            if ((f->creatures[i].flags & 1) && !(f->creatures[i].flags & 2)) {
                c = &f->creatures[i];
                NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
                mtx.m30 = c->pos.x;
                mtx.m31 = c->pos.y;
                mtx.m32 = c->pos.z;
                GameDrawCharacterModel((char *)(&apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]), &full, (numtx_s *)&mtx, 0, 0,
                                       0, 0, *(i32 *)(*(u8 **)(apicharsys->char_data + (i16)f->char_id * 0x48 + 0x24) + 0x160), 0);
                if (--per == 0) {
                    per = (i32)f->count / 5;
                    b++;
                    if (b < 5) {
                        UpdateMiniAnimPacket(
                            (CHARACTERMODEL_s *)((CHARACTER_MODEL_LAYERS *)&apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]),
                            &f->packets[b], FRAMETIME * 30.0, 1.0f, FRAMETIME);
                        AnimPacket_MiniToFull(&f->packets[b], &full);
                    }
                }
            }
        }
    } else {
        c = f->creatures;
        p1 = 0;
        p2 = 0;
        if ((FlockPlayerView *)Player[0] != 0 && (((FlockPlayerView *)Player[0])->flags & 1) &&
            (((FlockPlayerView *)Player[0])->flags & 0x1000) && (((FlockPlayerView *)Player[0])->flags & 0x80)) {
            p1 = (FlockPlayerView *)Player[0];
        }
        if ((FlockPlayerView *)Player[1] != 0 && (((FlockPlayerView *)Player[1])->flags & 1) &&
            (((FlockPlayerView *)Player[1])->flags & 0x1000) && (((FlockPlayerView *)Player[1])->flags & 0x80)) {
            p2 = (FlockPlayerView *)Player[1];
        }
        per = (i32)f->count / 5;
        b = 0;
        SetRndrBlock(&blks[0], 1);
        for (i = 0; i < f->count; i++) {
            if ((c->flags & 1) && !(c->flags & 2)) {
                NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
                mtx.m30 = c->pos.x;
                mtx.m31 = c->pos.y;
                mtx.m32 = c->pos.z;
                if (NuSpecialDrawAt(&f->special, &mtx)) {
                    f->hit_count++;
                    if (p1 != 0) {
                        d.x = p1->pos.x - c->pos.x;
                        d.y = p1->pos.y - c->pos.y;
                        d.z = p1->pos.z - c->pos.z;
                        dist = d.x * d.x + d.y * d.y + d.z * d.z;
                        if (dist < f->min_dist) {
                            f->min_dist = dist;
                            f->min_pos = c->pos;
                        }
                        if (p2 != 0) {
                            d.x = p2->pos.x - c->pos.x;
                            d.y = p2->pos.y - c->pos.y;
                            d.z = p2->pos.z - c->pos.z;
                            dist = d.x * d.x + d.y * d.y + d.z * d.z;
                            if (dist < f->min_dist) {
                                f->min_dist = dist;
                                f->min_pos = c->pos;
                            }
                        }
                    }
                }
                if (--per == 0) {
                    per = (i32)f->count / 5;
                    b++;
                    if (b < 5) {
                        SetRndrBlock(&blks[b], 1);
                    }
                }
            }
            c++;
        }
    }
}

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
                Boid0066b400 *b = g_unk00ad2288;
                for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
                    GameObject_s *obj = (GameObject_s *)((char *)Obj) + i;
                    if ((obj->flags1fc & 1) != 0 && (obj->flags1fc & 0x1000) != 0 && obj->b257 == 0) {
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

void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys);

struct FlockEntry {
    u8 pad00[0x1e8 - 0x0];
    u8 flags; // 0x1e8
    u8 pad1e9[0x1ec - 0x1e9];
};

void GizFlock_Draw(void *unused, u8 *sys) {
    i32 i;
    i32 j;
    for (i = 0; i < *(u16 *)(sys + 4); i++) {
        if ((*(FlockEntry **)sys)[i].flags & 1) {
            FUN_0066ad60((FlockDrawView *)&(*(FlockEntry **)sys)[i]);
        }
    }
    for (j = 0; j < *(u16 *)(sys + 0x10); j++) {
        if ((*(FlockEntry **)(sys + 0xc))[j].flags & 1) {
            FUN_0066ad60((FlockDrawView *)&(*(FlockEntry **)(sys + 0xc))[j]);
        }
    }
}

static i32 GizFlock_AssignCreatures(WORLDINFO_s *world) {
    sGizFlockSys *sys;
    GIZFLOCKCREATURE *creature;
    i16 remaining;
    i32 i;

    if (world == NULL || (sys = world->gizflock_sys) == NULL) {
        return 0;
    }
    remaining = world->current_level->max_flock_creatures;
    creature = sys->creatures;
    for (i = 0; i < sys->count; i++) {
        if (remaining <= 0) {
            sys->flocks[i].creatures = NULL;
            sys->flocks[i].creature_count = 0;
        } else {
            GIZFLOCK *flocks = sys->flocks;

            flocks[i].creatures = creature;
            if (sys->flocks[i].creature_count > remaining) {
                sys->flocks[i].creature_count = remaining;
            }
            creature += sys->flocks[i].creature_count;
            remaining -= sys->flocks[i].creature_count;
        }
    }
    return 1;
}

struct GizFlockAlloc {
    char pad0[0xc];
    GIZFLOCK *items; // 0x0c
    u16 next;        // 0x10
    u16 pad12;
    GIZFLOCKCREATURE *creatures; // 0x14
    char pad18[0x5e - 0x18];
    u16 capacity; // 0x5e
    u16 max_creatures;
};

struct GizFlockAllocOwner {
    u8 pad00[0x205c - 0x0];
    GizFlockAlloc *alloc;
    u8 pad2060[0x481c - 0x2060];
};

static GIZFLOCKCREATURE *FUN_0093bb20(GizFlockAllocOwner *owner, u16 *out) {
    GizFlockAlloc *a;
    GIZFLOCKCREATURE *creature;
    i16 remaining;
    i32 i;

    if (owner == NULL || (a = owner->alloc) == NULL) {
        return NULL;
    }
    creature = a->creatures;
    if (creature == NULL) {
        return NULL;
    }
    remaining = a->max_creatures;
    i = a->next;
    if (i > 0) {
        u8 *p = (u8 *)a->items + 0x24;
        do {
            remaining -= *(u16 *)p;
            creature += *(u16 *)p;
            p += 0x1ec;
        } while (--i != 0);
    }
    if (remaining <= 0) {
        goto none;
    }
    if (remaining < *out) {
        *out = remaining;
    }
    return creature;
none:
    return NULL;
}

sGizFlockSys *GizFlock_ReserveBufferSpace(WORLDINFO_s *world) {
    sGizFlockSys *sys;
    sys = (sGizFlockSys *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x64);
    if (world->current_level->max_flocks > 0) {
        sys->flocks = (GIZFLOCK *)GameBufferAlloc(&world->buf104, &world->bufEnd108, world->current_level->max_flocks * sizeof(GIZFLOCK));
    }
    if ((u16)world->current_level->max_flock_creatures > 0) {
        sys->creatures =
            (GIZFLOCKCREATURE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, (u16)world->current_level->max_flock_creatures * 0x38);
    }
    i32 points = world->current_level->max_dynamic_flock_antinodes + world->current_level->max_flock_antinodes + g_unk00ad2591;
    if (points != 0) {
        sys->points = (GIZFLOCKPOINT *)GameBufferAlloc(&world->buf104, &world->bufEnd108, points * 0xa0);
        sys->points_top = sys->points + world->current_level->max_flock_antinodes;
    }
    sys->dyn_point_cap = world->current_level->max_dynamic_flock_antinodes + g_unk00ad2591;
    sys->dyn_flock_cap = world->current_level->max_dynamic_flocks + g_unk00ad2590;
    if (sys->dyn_flock_cap != 0) {
        sys->dyn_flocks = (GIZFLOCK *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->dyn_flock_cap * sizeof(GIZFLOCK));
    }
    sys->dyn_creature_cap = world->current_level->max_dynamic_flock_creatures + g_unk00ad2594;
    if (sys->dyn_creature_cap != 0) {
        sys->dyn_creatures = (GIZFLOCKCREATURE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->dyn_creature_cap * 0x38);
    }
    sys->count = 0;
    sys->dyn_count = 0;
    sys->point_count = 0;
    sys->w2c = 0;
    world->gizflock_sys = sys;
    return sys;
}

static i32 GizFlock_FindExtraSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name, f32 *anim_speed) {
    sGizFlockSys *sys;
    i32 i;

    if (world == NULL || (sys = world->gizflock_sys) == NULL || special == NULL) {
        return 0;
    }
    for (i = 0; i < sys->extra_count; i++) {
        nugscn_s *scene = sys->extras[i].scene;
        if (NuSpecialFind(scene, special, name, 1)) {
            *anim_speed = sys->extras[i].anim_speed;
            return 1;
        }
    }
    return 0;
}

void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys);
void GizFlock_Draw(void *unused, u8 *sys);
void GizFlock_Activate(GIZMO *gizmo, i32 active);
void GizFlock_StoreProgress(i32 enable, Set0093aaa0 *set, u32 *bits);
void GizFlock_Reset(void *world, void *unused, void *progress);
sGizFlockSys *GizFlock_ReserveBufferSpace(WORLDINFO_s *world);

extern GIZFLOCKEXTRA *g_unk01061d18;

void FUN_0093a2a0(Unk665f10 *o) {
    if (o != 0) {
        Unk6665f10Inner *in = o->inner;
        if (in != 0) {
            for (i32 i = 0; i < in->count; i++) {
                if (in->ents[i].ptr != 0) {
                    NuGScnRemove((nugscn_s *)in->ents[i].ptr);
                    in->ents[i].ptr = 0;
                }
            }
        }
    }
}

// keyword "anim_speed" in table 0x00967db8
void GizFlock_Config_anim_speed(NUFPAR *parser) {
    g_unk01061d18->anim_speed = NuFParGetFloat(parser);
}

void GizFlock_ConfigureExtras(WORLDINFO_s *world, const char *config, u32 load_swarm) {
    sGizFlockSys *sys;
    NUFPAR *parser;
    i32 inside;
    char path[0x40];

    if (world == 0) {
        return;
    }
    sys = world->gizflock_sys;
    if (sys == 0 || config == 0) {
        return;
    }
    parser = NuFParCreateMem("flock_extras", (char *)config, 0xffff);
    if (parser == 0) {
        return;
    }
    inside = 0;
    NuFParPushCom(parser, g_unk00967db8);
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser) == 0) {
            continue;
        }
        g_unk01061d18 = (GIZFLOCKEXTRA *)&sys->extras[sys->extra_count];
        if (inside) {
            if (NuStrICmp(parser->word_buf, "flock_extra_end") == 0) {
                inside = 0;
                ++sys->extra_count;
                if (sys->extra_count >= 5) {
                    break;
                }
            } else if (NuStrICmp(parser->word_buf, "name") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    NuStrCpy(path, "stuff\\extra\\");
                    NuStrCat(path, parser->word_buf);
                    NuStrCat(path, ".gsc");
                    if (NuStrICmp(parser->word_buf, "BatSwarm") == 0) {
                        load_swarm = 0;
                    }
                    world->buf104.addr = (world->buf104.addr + 3) & ~3;
                    *(nugscn_s **)g_unk01061d18 = NuGScnRead(&world->buf104, world->bufEnd108, path);
                }
            } else {
                NuFParInterpretWord(parser);
            }
        } else if (NuStrICmp(parser->word_buf, "flock_extra_start") == 0) {
            inside = 1;
            GIZFLOCKEXTRA *e = g_unk01061d18;
            e->anim_speed = 0.0f;
            e->pad0 = 0;
        }
    }
    NuFParDestroy(parser);
    if (load_swarm != 0 && sys->extra_count < 5) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        sys->extras[sys->extra_count].scene = NuGScnRead(&world->buf104, world->bufEnd108, "stuff\\extra\\BatSwarm.gsc");
        sys->extras[sys->extra_count].anim_speed = 24.0f;
        sys->extra_count++;
    }
}

i32 Unk0093a520(char *world, nuhspecial_s *special, char *name) {
    char *sys;
    i32 i;
    if (world == NULL || (sys = *(char **)(world + 0x205c)) == NULL) {
        return 0;
    }
    for (i = 0; i < (i32) * (u8 *)(sys + 0x5c); i++) {
        NuSpecialFind(*(nugscn_s **)(sys + 0x34 + i * 8), special, name, 1);
        if (NuSpecialExistsFn(special)) {
            return 1;
        }
    }
    return 0;
}

struct Ent0093cb30 {
    char pad0[0x20];
    char name[0x40];
};

struct List0093cb30 {
    char pad0[0x18];
    Ent0093cb30 *a;
    u16 a_count;
    char pad1e[0x28 - 0x1e];
    Ent0093cb30 *b;
    u16 b_count;
};

struct sGizFlockAntinode *GizFlock_FindAntinodeByName(char *name) {
    WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
    List0093cb30 *l;
    i32 i;
    if (wi != 0) {
        l = *(List0093cb30 **)((char *)wi + 0x4818);
        if (l != 0) {
            for (i = 0; i < l->a_count; i++) {
                if (NuStrCmp(l->a[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->a[i];
                }
            }
            for (i = 0; i < l->b_count; i++) {
                if (NuStrCmp(l->b[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->b[i];
                }
            }
            return 0;
        }
    }
    return 0;
}

i32 GizFlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GIZFLOCK *flock = (GIZFLOCK *)gizmo->object;
        if (flock->active || b != 0) {
            switch (output) {
                case 0:
                    if (flock->triggered) {
                        return 1;
                    }
                    break;
                case 1:
                    if (flock->finished) {
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}

nuvec_s *GizFlock_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZFLOCK *)gizmo->object)->position;
    }
    return NULL;
}

static __inline void FlockScale_0093aff0(nuvec_s *p, const f32 *u, f32 s) {
    p->x = u[0] * s;
    p->z = u[2] * s;
}

static __inline f32 FlockSqr_0093aff0(f32 a) {
    f32 r = a * a;
    return r;
}

static __inline void FlockSetZ_0093ae30(nuvec_s *p, f64 z, const f32 *u) {
    p->x = u[0] * z / u[2];
    p->z = z;
}

static __inline void FlockSetX_0093ae30(nuvec_s *p, f64 x, const f32 *u) {
    p->x = x;
    p->y = 0.0f;
    p->z = x * u[2] / u[0];
}

// 669500 without the near-parallel early out. Original takes u/a/b in
// ecx/edx/esi.
static f32 FlockRayBox2_0093ae30(f32 *ext, f32 *b, f32 *a, f32 *u, f32 margin) {
    nuvec_s p;
    nuvec_s h = *(nuvec_s *)ext;
    h.x += margin;
    h.z += margin;
    nuvec_s d;
    d.x = a[0] - b[0];
    d.z = a[2] - b[2];
    if (u[0] < 0.0f) {
        FlockSetX_0093ae30(&p, -h.x - d.x, u);
    } else {
        FlockSetX_0093ae30(&p, h.x - d.x, u);
    }
    f32 d_a = NuVecMagSqrInline(&p.x);
    if (u[2] < 0.0f) {
        FlockSetZ_0093ae30(&p, -h.z - d.z, u);
    } else {
        FlockSetZ_0093ae30(&p, h.z - d.z, u);
    }
    f32 d_b = NuVecMagSqrInline(&p.x);
    return d_a < d_b ? d_a : d_b;
}

// Squared distance along (u * len) from point a-b to the entry face of an
// xz box of half extents ext[0..1] + margin; 1e9f on a miss.
// original takes u/a/b in ecx/edx/esi.
static f32 FlockRayBox_0093aff0(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len, f32 margin) {
    nuvec_s p;
    nuvec_s h = *(nuvec_s *)ext;
    h.x += margin;
    h.z += margin;
    nuvec_s d;
    d.x = a[0] - b[0];
    d.z = a[2] - b[2];
    f32 d2 = d.x * d.x + d.z * d.z;
    f32 m = h.x > h.z ? h.x : h.z;
    f32 s = m * (f64)1.4142135f + len;
    if (d2 < FlockSqr_0093aff0(s)) {
        FlockScale_0093aff0(&p, u, len);
        p.x += d.x;
        p.z += d.z;
        if ((-h.x > d.x && p.x < -h.x) || (d.x > h.x && p.x > h.x) || (-h.z > d.z && p.z < -h.z) || (d.z > h.z && p.z > h.z)) {
            return 1e9f;
        }
        if (u[0] > 0.0f) {
            if (d.x < 0.0f) {
                FlockSetX_00669500(&p, -h.x - d.x, u);
            }
        } else if (d.x > 0.0f) {
            FlockSetX_00669500(&p, h.x - d.x, u);
        }
        f32 d_a = p.x * p.x + p.z * p.z;
        if (u[2] > 0.0f) {
            if (d.z < 0.0f) {
                FlockSetZ_00669500(&p, -h.z - d.z, u);
            }
        } else if (d.z > 0.0f) {
            FlockSetZ_00669500(&p, h.z - d.z, u);
        }
        f32 d_b = p.x * p.x + p.z * p.z;
        return d_a < d_b ? d_a : d_b;
    }
    return 1e9f;
}

// Animates one flock's creature models (char special) or draws its creature
// specials (extra special); the flock arrives in esi.
static void FUN_0093b380(FlockDrawView *f) {
    Blk8 blks[5];
    ANIMPACKET_s full;
    numtx_s mtx;
    nuvec_s d;
    FlockPlayerView *p1;
    FlockPlayerView *p2;
    MINIANIMPACKET_s *pk;
    FlockCreatureView *c;
    FlockCharModel *model;
    f32 t;
    f32 dist;
    f32 step;
    f32 acc;
    i32 i;
    i32 b;
    i32 per;
    i32 idx;
    i32 nxt;

    if (f->flags & 0x10000) {
        t = f->anim_time;
        memset(blks, 0, sizeof(blks));
        for (i = 0; i < 5; i++) {
            idx = (i32)t;
            blks[i].idx = idx;
            nxt = idx + 1;
            blks[i].weight = 1.0f - (t - idx);
            if (nxt >= 8) {
                nxt = 0;
            }
            t = (f32)(t + 1.3333333730697632);
            blks[i].next = nxt;
            blks[i].d = 0x20;
            blks[i].c = 0x80;
            blks[i].b = 0x80;
            blks[i].a = 0x80;
            if (t >= 8.0f) {
                t = (f32)(t - 8.0);
            }
        }
        f->anim_time = f->anim_speed * FRAMETIME + f->anim_time;
        if (f->anim_time >= 8.0f) {
            f->anim_time = 0.0f;
        }
    } else if (f->flags & 0x20000) {
        if ((i16)f->char_id >= 0) {
            if (f->b1d0 & 4) {
                if (f->packets[0].requested_animation_id != g_unk00961adc) {
                    step = NuAnimEndFrame(apicharsys->models[apicharsys->model_ids[(i16)f->char_id]].animations[g_unk00961adc]) / 6.0;
                    acc = 0.0f;
                    for (i = 0; i < 5; i++) {
                        f->packets[i].requested_animation_id = g_unk00961adc;
                        ResetMiniAnimPacket(&f->packets[i], g_unk00961adc);
                        f->packets[i].previous_time = acc;
                        f->packets[i].current_time = acc;
                        acc = acc + step;
                    }
                }
            } else if (f->packets[0].requested_animation_id != g_unk00961a54) {
                step = NuAnimEndFrame(apicharsys->models[apicharsys->model_ids[(i16)f->char_id]].animations[g_unk00961a54]) / 6.0;
                acc = 0.0f;
                for (i = 0; i < 5; i++) {
                    f->packets[i].requested_animation_id = g_unk00961a54;
                    ResetMiniAnimPacket(&f->packets[i], g_unk00961a54);
                    f->packets[i].previous_time = acc;
                    f->packets[i].current_time = acc;
                    acc = acc + step;
                }
            }
        }
    }
    if ((f->flags & 0x20000) && (i16)f->char_id >= 0) {
        per = (i32)f->count / 5;
        pk = &f->packets[0];
        b = 0;
        UpdateMiniAnimPacket((CHARACTERMODEL_s *)((CHARACTER_MODEL_LAYERS *)&apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]),
                             pk, FRAMETIME * 30.0, 1.0f, FRAMETIME);
        AnimPacket_MiniToFull(pk, &full);
        for (i = 0; i < f->count; i++) {
            if ((f->creatures[i].flags & 1) && !(f->creatures[i].flags & 2)) {
                c = &f->creatures[i];
                NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
                mtx.m30 = c->pos.x;
                mtx.m31 = c->pos.y;
                mtx.m32 = c->pos.z;
                GameDrawCharacterModel((char *)(&apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]), &full, (numtx_s *)&mtx, 0, 0,
                                       0, 0, *(i32 *)(*(u8 **)(apicharsys->char_data + (i16)f->char_id * 0x48 + 0x24) + 0x160), 0);
                if (--per == 0) {
                    per = (i32)f->count / 5;
                    b++;
                    if (b < 5) {
                        UpdateMiniAnimPacket(
                            (CHARACTERMODEL_s *)((CHARACTER_MODEL_LAYERS *)&apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]),
                            &f->packets[b], FRAMETIME * 30.0, 1.0f, FRAMETIME);
                        AnimPacket_MiniToFull(&f->packets[b], &full);
                    }
                }
            }
        }
    } else {
        c = f->creatures;
        p1 = 0;
        p2 = 0;
        if ((FlockPlayerView *)Player[0] != 0 && (((FlockPlayerView *)Player[0])->flags & 1) &&
            (((FlockPlayerView *)Player[0])->flags & 0x1000) && (((FlockPlayerView *)Player[0])->flags & 0x80)) {
            p1 = (FlockPlayerView *)Player[0];
        }
        if ((FlockPlayerView *)Player[1] != 0 && (((FlockPlayerView *)Player[1])->flags & 1) &&
            (((FlockPlayerView *)Player[1])->flags & 0x1000) && (((FlockPlayerView *)Player[1])->flags & 0x80)) {
            p2 = (FlockPlayerView *)Player[1];
        }
        per = (i32)f->count / 5;
        b = 0;
        SetRndrBlock(&blks[0], 1);
        for (i = 0; i < f->count; i++) {
            if ((c->flags & 1) && !(c->flags & 2)) {
                NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
                mtx.m30 = c->pos.x;
                mtx.m31 = c->pos.y;
                mtx.m32 = c->pos.z;
                if (NuSpecialDrawAt(&f->special, &mtx)) {
                    f->hit_count++;
                    if (p1 != 0) {
                        d.x = p1->pos.x - c->pos.x;
                        d.y = p1->pos.y - c->pos.y;
                        d.z = p1->pos.z - c->pos.z;
                        dist = d.x * d.x + d.y * d.y + d.z * d.z;
                        if (dist < f->min_dist) {
                            f->min_dist = dist;
                            f->min_pos = c->pos;
                        }
                        if (p2 != 0) {
                            d.x = p2->pos.x - c->pos.x;
                            d.y = p2->pos.y - c->pos.y;
                            d.z = p2->pos.z - c->pos.z;
                            dist = d.x * d.x + d.y * d.y + d.z * d.z;
                            if (dist < f->min_dist) {
                                f->min_dist = dist;
                                f->min_pos = c->pos;
                            }
                        }
                    }
                }
                if (--per == 0) {
                    per = (i32)f->count / 5;
                    b++;
                    if (b < 5) {
                        SetRndrBlock(&blks[b], 1);
                    }
                }
            }
            c++;
        }
    }
}

char *FUN_0093bb90(GizFlockAllocOwner *owner, u16 value) {
    GizFlockAlloc *a = owner->alloc;
    GIZFLOCK *item = NULL;
    u16 idx = a->next;
    if (idx < a->capacity) {
        item = a->items + idx;
        GIZFLOCKCREATURE *r = FUN_0093bb20(owner, &value);
        item->creatures = r;
        if (r == 0) {
            return NULL;
        }
        item->creature_count = value;
        a->next += 1;
    }
    return (char *)item;
}
