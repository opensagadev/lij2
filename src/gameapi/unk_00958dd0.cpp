// from lb1 gameapi/playeritems_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct FRAME_PAD;
struct GIZMOBLOWUP_s;
struct nupad_s;
struct GIZMOBLOWUP_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;

struct GAMEPAD_s;

struct Unk_GameObject50 {
    u8 pad00[0x18];
};

struct Unk_GameObject54_24 {
    u8 pad00[0x238];
};

struct Unk_GameObject54 {
    u8 pad00[0x24];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x18];
};

struct GameObject_s {
    u8 pad00[0x50];
    Unk_GameObject50 *p50; // 0x50
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x1a4];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x7b8];
    void *p9b8; // 0x9b8
    u8 pad9bc[0x198];
    i16 sb54; // 0xb54
    u8 padb56;
    u8 bb57; // 0xb57
    u8 padb58[0x5d4];
    GAMEPAD_s *p112c; // 0x112c
    u8 pad1130[0x518];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;

static f32 FUN_00958cc0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return FUN_00958cc0(angle + 0x4000);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

struct ANIMPACKET_s {
    u8 pad00[0x30];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 pad31[0x17];
};

struct CHARACTERMODEL_s {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03[0x69];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
struct PLAYERITEMTYPE_s;

struct PLAYERITEM_s {
    u8 pad00[0x27];
    u8 flags; // 0x27
};

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x56];

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u8 pad5c[0x4];
};

static f32 FUN_00958cc0(i32 angle);
static f32 NuCosApprox(i32 angle);
__declspec(noinline) PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
extern f32 FRAMETIME;

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage, GameObject_s *obj, i32 c);

struct PLAYERITEMTYPE_s {
    u8 pad00[0x30];
    u64 flags; // 0x30
    u8 pad38[0xc8];
};

extern i32 g_unk00ec6f24;

struct Unk5f1f20View {
    u8 pad00[0xa0];
    u32 flags; // 0xa0
};

static __declspec(noinline) i32 FUN_0079f760(Unk5f1f20View *p) {
    if (p != NULL && !(p->flags & 1) && (p->flags & 0x800000) && (p->flags & 0x4000) && !(p->flags & 0x20000000)) {
        return 1;
    }
    return 0;
}

struct Unk5f1Tgt {
    u8 pad00[0x8];
    char *p8; // 0x8
    u8 pad0c[0x88];
    f32 x; // 0x94
    u8 pad98[0x4];
    f32 z; // 0x9c
};

i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_00958dd0(char *o) {
    nuvec_s *vel = (nuvec_s *)(o + 0x1d44);
    *(f32 *)(o + 0x1d44) = 0.0f;
    *(f32 *)(o + 0x1d4c) = 0.0f;
    if (*(u8 *)(o + 0x851) == 0) {
        Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x830);
        if (t != NULL) {
            nuvec_s p;
            if (*(u8 *)(o + 0x85a) != 0) {
                p.x = t->x;
                p.z = t->z;
            } else {
                nuvec_s d;
                d.x = *(f32 *)(o + 0x14) - t->x;
                d.y = 0.0f;
                d.z = *(f32 *)(o + 0x1c) - t->z;
                NuVecNorm(&d, &d);
                Unk5f1Tgt *t2 = *(Unk5f1Tgt **)(o + 0x830);
                d.x = d.x * 0.245f;
                d.z = d.z * 0.245f;
                p.x = t2->x + d.x;
                p.z = t2->z + d.z;
            }
            vel->x = (p.x - *(f32 *)(o + 0x14)) * 5.0;
            *(f32 *)(o + 0x1d4c) = (p.z - *(f32 *)(o + 0x1c)) * 5.0;
        } else {
            nuvec_s v;
            if (AnimSpeedXZ((CHARACTERMODEL_s *)(*(void **)(o + 0x1fcc)), *(i16 *)(o + 0x848), &v.x, &v.z)) {
                NuVecRotateY((nuvec_s *)vel, (nuvec_s *)&v, *(u16 *)(o + 0x90));
            }
        }
    } else if (*(u8 *)(o + 0x851) == 1) {
        Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x830);
        if (*(u16 *)(o + 0x848) == *(u16 *)(t->p8 + 0xde)) {
            f32 s = AnimSpeedZ((CHARACTERMODEL_s *)(*(void **)(o + 0x830)), *(i16 *)(o + 0x848));
            if (s <= 0.0f) {
                s = *(f32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x168);
            }
            i32 ang = *(u16 *)(o + 0x90);
            vel->x = FUN_00958cc0(ang) * s;
            *(f32 *)(o + 0x1d4c) = NuCosApprox(ang) * s;
        }
    }
    return 0;
}

struct PLAYERITEM_s;

PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f);

int FUN_007a2aa0(struct GameObject_s *, struct ItemLinkIndy *, int, struct nuvec_s *);
typedef int (*FUN_007a2aa0_fn)(GameObject_s *, PLAYERITEM_s *, int, nuvec_s *);

f32 FUN_007aef20(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern "C" void PlatOnOff(i32 index, i32 enabled);
extern u32 g_unk00ec63c8;

struct Unk5f4730Anim {
    u8 pad00[0xf6];
    i16 sce; // 0xf6
    u8 padf8[0x6];
    i16 sd2; // 0xfe
    u8 pad100[0xa];
    i16 sde; // 0x10a
};

struct Unk5f4730Inner {
    u8 pad00[0x106];
    i8 b106; // 0x106
};

struct Unk5f4730Gizmo {
    u8 pad00[0x8];
    Unk5f4730Anim *anim; // 0x8
    u8 pad0c[0x1b];
    u8 b27; // 0x27
    u8 pad28[0x78];
    u32 fa0; // 0xa0
    u8 pada4[0xc];
    Unk5f4730Inner *fb0; // 0xb0
    u8 padb4[0x6e];
    u16 f122; // 0x122
};

struct Unk5f4730Ctl {
    u8 pad00[0x8];
    u32 f8; // 0x8
    u8 pad0c[0x1c];
    f32 f28; // 0x28
};

struct Unk5f4730Info {
    u8 pad00[0xa0];
    f32 fa0; // 0xa0
};

struct Unk5f4730Mid {
    u8 pad00[0x24];
    Unk5f4730Info *p24; // 0x24
};

struct Unk5f4730Obj {
    u8 pad00[0x1a];
    u32 f1fc; // 0x1a
    u8 pad1e[0x46];
    u16 w246; // 0x64
    u8 pad66[0x79e];
    f32 f98c; // 0x804
    u8 pad808[0x8];
    f32 f998; // 0x810
    u8 pad814[0x1c];
    void *p9b8;           // 0x830
    Unk5f4730Gizmo *p9bc; // 0x834
    u8 pad838[0x10];
    i16 s9d0; // 0x848
    u8 pad84a[0x7];
    u8 b9d9; // 0x851
    u8 pad852;
    i8 b9db; // 0x853
    u8 pad854[0x8];
    u32 f9e4; // 0x85c
    u8 pad860[0x16c];
    i16 sb54; // 0x9cc
    u8 pad9ce;
    u8 bb57; // 0x9cf
    u8 pad9d0[0x1074];
    Unk5f4730Ctl *p112c; // 0x1a44
    u8 pad1a48[0x480];
    i16 s15b0; // 0x1ec8
    u8 pad1eca[0xf6];
    void *p50;         // 0x1fc0
    Unk5f4730Mid *p54; // 0x1fc4
    u16 w58;           // 0x1fc8
    u16 w5a;           // 0x1fca
    u8 pad1fcc[0x8];
    nuvec_s vel; // 0x1fd4
    u8 pad1fe0[0x34];
    f32 fa8; // 0x2014
};

void FUN_00958fc0(Unk5f4730Obj *o) {
    i32 ready = 0;
    if (*(i32 *)&g_unk00ec6f24 != -1 && o->b9db == *(i32 *)&g_unk00ec6f24) {
        f32 reach = o->p54->p24->fa0 * o->fa8;
        f32 dist = o->vel.x * o->vel.x + o->vel.y * o->vel.y + o->vel.z * o->vel.z;
        if (dist <= reach * reach) {
            PlatOnOff(o->sb54, 1);
            o->bb57 = 1;
        } else {
            PlatOnOff(o->sb54, 0);
            o->bb57 = 0;
            if (!(o->f1fc & 0x80)) {
                ready = 1;
            }
        }
        if (o->b9d9 == 0) {
            f32 af;
            f32 *ap;
            if (o->p9bc != 0 && FUN_0079f760((Unk5f1f20View *)o->p9bc) == 0) {
                o->p9bc = 0;
                o->b9db = -1;
                return;
            }
            o->f98c = o->f98c - FRAMETIME;
            af = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9d0, 0);
            ap = AnimPlaying((ANIMPACKET_s *)((char *)o + 8), o->s9d0, 1, 0);
            if ((af > 1.0f && ap != 0 && *ap >= af) || o->f98c <= 0.0f) {
                Unk5f4730Gizmo *g = o->p9bc;
                if (g != 0) {
                    PLAYERITEMTYPE_s *t = PlayerItemType_FindFromIx(g->fb0->b106);
                    if (t != 0) {
                        void *item = PlayerItems_AddItem((GameObject_s *)o, t, (GIZMOBLOWUP_s *)g, 1, 1, 0, *(f32 *)((char *)t + 0x40));
                        if (item != 0) {
                            o->p9b8 = item;
                            o->p9bc->fa0 |= 0x20000000;
                            o->p9bc->f122 |= 1;
                            GizmoBlowupBlowup((GIZMOBLOWUP_s *)o->p9bc, 0, 7, -1, 0, 1);
                            o->p9bc = 0;
                        }
                    }
                }
            }
            if (o->f98c <= 0.0f) {
                Unk5f4730Gizmo *n = (Unk5f4730Gizmo *)o->p9b8;
                o->p9bc = n;
                if (n == 0) {
                    o->b9db = -1;
                    return;
                }
                o->b9d9 = 1;
                o->s9d0 = n->anim->sce;
                o->f998 = 0.1f;
                o->w58 = o->w246;
                o->w5a = o->w246;
            }
        } else if (o->b9d9 == 1) {
            Unk5f4730Gizmo *g = o->p9bc;
            if (g == 0 || !(g->b27 & 1) || g->anim == 0) {
                o->b9db = -1;
                return;
            }
            if (ready == 0 && !(o->p112c->f8 & g_unk00ec63c8)) {
                if (o->f998 > 0.0f) {
                    o->f998 = o->f998 - FRAMETIME;
                } else {
                    i32 anim;
                    if (o->p112c->f28 > 0.0f) {
                        anim = g->anim->sde;
                    } else {
                        anim = g->anim->sce;
                        o->w58 = o->w246;
                        o->w5a = o->w246;
                    }
                    if (anim != o->s9d0) {
                        o->f998 = 0.2f;
                        o->s9d0 = anim;
                    }
                }
                return;
            }
            o->b9d9 = 2;
            i16 sd2 = g->anim->sd2;
            o->s9d0 = sd2;
            o->f9e4 &= ~0x40;
            o->f98c = FUN_007aef20(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
            if (o->f98c <= 0.0f) {
                o->f98c = 0.5f;
            }
        } else if (o->b9d9 == 2) {
            f32 af;
            f32 *ap;
            o->f98c = o->f98c - FRAMETIME;
            af = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9d0, 0);
            ap = AnimPlaying((ANIMPACKET_s *)((char *)o + 8), o->s9d0, 1, 0);
            if ((af > 1.0f && ap != 0 && *ap >= af) || o->f98c <= 0.0f) {
                Unk5f4730Gizmo *g = o->p9bc;
                if (g != 0 && (g->b27 & 1)) {
                    if (((FUN_007a2aa0_fn)FUN_007a2aa0)((GameObject_s *)o, (PLAYERITEM_s *)g, 0, 0)) {
                        o->p9bc = 0;
                    }
                }
            }
            if (o->f98c <= 0.0f) {
                o->b9db = -1;
            }
        }
    }
}
