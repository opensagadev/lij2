// from lb1 batman/unk_004f28c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
struct GAMEPAD_s;
struct GameObject_s;
struct nuhspecial_s;
struct GAMEPAD_s;
struct GameObject_s;
struct nuhspecial_s;

typedef struct CHEAT_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHEAT_s;

enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct GAMECAMERA_s {
    u8 pad00[0x110];
    NUVEC dir;      // 0x110
    NUVEC position; // 0x11c
    NUVEC target;   // 0x128
    u8 pad134[0x10c];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;
extern "C" f32 NuFsqrt(f32 f);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

static f32 NuSinApprox(i32 angle) {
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
    return NuSinApprox(angle + 0x4000);
}

struct nuvec_s;

i32 FUN_0059ea10(f32 dx, f32 dy);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
float NuVecDot(NUVEC *a, NUVEC *b);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);

struct Unk004f3110Slot {
    u8 pad00[0x8];
    nuvec_s pos; // 0x8
    u8 pad_hit[0x4];
    nuvec_s hit; // 0x14
    char *obj;
    char *target;  // 0x24
    f32 f20;       // 0x28
    f32 best_dist; // 0x2c
    f32 f28;       // 0x30
    u16 state;     // 0x34
    i16 index;     // 0x36
};

extern Unk004f3110Slot g_unk00f10c80[2];
extern i32 g_unk00f10cec;
static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
extern CHEAT_s g_unk00dfb1b0[71];
i32 Cheat_IsOn(CHEAT_s *cheat);

int FUN_007901c0(struct GameObject_s *, int);
typedef u16 (*FUN_007901c0_fn)(GameObject_s *object, GAMEPAD_s *pad);

u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern nuvec_s g_unk00ec7434;
char *FUN_0093bb90(struct GizFlockAllocOwner *owner, u16 value);
i32 Unk0093a520(char *world, nuhspecial_s *special, char *name);
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
static f32 FUN_0059e4a0(f32 value);
static f32 FUN_004f2b60(f32 value);

static f32 FUN_0059e4a0(f32 value) {
    f32 absolute = NuFabs(value);
    f32 root = NuFsqrt(1.0f - value * value);
    f32 small = NuFmin(root, absolute);
    f64 step = (absolute - 0.70710677f) * (f64)3.40282e+38f;
    f32 side = NuFmax(step < 1.0 ? step : 1.0, -1.0f);
    f32 sign = NuFmin(value * (f64)3.40282e+38f, 1.0f);
    sign = NuFmax(sign, -1.0f);
    f32 d = side * sign + sign;
#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))
    f32 angle = d * 0.785398f + (-1.0f * (side * sign * small)) + (-0.166667f * (side * sign * small) * POW2(side * sign * small)) +
                (-0.075f * POW2(side * sign * small) * POW3(side * sign * small)) +
                (-0.0446429f * POW3(side * sign * small) * POW4(side * sign * small)) +
                (-0.0303819f * POW4(side * sign * small) * POW5(side * sign * small));
    return angle;
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;

struct Unk004f3110Obj {
    char raw[0x1648];
    u8 pad_1648[0xc88];
};

#define OBJ(n) (((Unk004f3110Obj *)Obj)[n])

extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);

__declspec(noinline) static f32 FUN_004f2b60(f32 value) {
    f32 r = (f32)((f64)1.5707964f - FUN_0059e4a0(value));
    return r;
}

void FUN_0059ec50(char *world) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuCosApprox(0);
        FUN_004f2b60(0);
    }
    for (i32 i = 0; i < 2; i++) {
        char *o = FUN_0093bb90((struct GizFlockAllocOwner *)world, 10);
        g_unk00f10c80[i].obj = o;
        if (o == 0) {
            continue;
        }
        g_unk00f10c80[i].state = 0;
        g_unk00f10c80[i].f20 = 0.0f;
        g_unk00f10c80[i].target = 0;
        *(f32 *)(o + 0x94) = 0.0f;
        *(u16 *)(o + 0x54) = *(u16 *)(o + 0x24);
        *(u16 *)(o + 0x1e8) &= 0xfff0;
        *(f32 *)(o + 0xa0) = 0.8f;
        *(f32 *)(o + 0xac) = 0.8f;
        *(u8 *)(o + 0x190) = 1;
        *(f32 *)(o + 0xa8) = 0.8f;
        *(u32 *)(o + 0x28) = 0x1a007;
        *(f32 *)(o + 0xa4) = 0.8f;
        *(u32 *)(o + 0x98) = 0;
        *(u32 *)(o + 0x9c) = 0;
        *(f32 *)(o + 0xb0) = 0.1f;
        *(u16 *)(o + 0xb8) = 0;
        *(u32 *)(o + 0xa4) = 0;
        *(f32 *)(o + 0x44) = 1.0f;
        *(u32 *)(o + 0xc4) = 0;
        *(f32 *)(o + 0x48) = 1.0f;
        *(u32 *)(o + 0xc8) = 0;
        *(f32 *)(o + 0x4c) = 1.0f;
        *(f32 *)(o + 0x50) = 1.0f;
        *(f32 *)(o + 0x1fd4) = 0.01f;
        *(f32 *)(o + 0x14) = 0.01f;
        *(f32 *)(o + 0x60) = 0.0f;
        *(f32 *)(o + 0x64) = 0.001f;
        *(f32 *)(o + 0x68) = 0.01f;
        *(f32 *)(o + 0x6c) = 3.0f;
        *(f32 *)(o + 0x70) = 0.5f;
        *(f32 *)(o + 0x74) = 1.5f;
        *(f32 *)(o + 0x78) = 0.5f;
        *(f32 *)(o + 0x7c) = 0.1f;
        *(f32 *)(o + 0xb4) = 1.0f;
        *(f32 *)(o + 0x1a0) = 1.0f;
        *(nuvec_s *)(o + 0x1a4) = g_unk00ec7434;
        *(f32 *)(o + 0x18c) = 2.0f;
        *(f32 *)(o + 0x188) = 0.0f;
        memset(o + 0xbc, 0, 12);
        Unk0093a520(world, (nuhspecial_s *)(o + 0xbc), "Bat_Special");
        *(f32 *)(o + 0xc8) = 20.0f;
    }
}

extern nuvec_s v001;
f32 NuRandFloat(void);

struct Unk004f2da0Part {
    nuvec_s pos; // 0x0
    nuvec_s dir; // 0xc
    f32 angle;   // 0x18
    f32 f1c;     // 0x1c
    f32 f20;     // 0x20
    u8 pad24[0x4];
    u8 f28; // 0x28
    u8 pad29[0x3];
    f32 f2c, f30, f34; // 0x2c
};

struct Unk004f2da0Obj {
    u8 pad00[0x20];
    Unk004f2da0Part *parts; // 0x20
    u16 count;              // 0x24
    u8 pad26[0x12];
    nuvec_s v28; // 0x38
    u8 pad44[0x38];
    f32 f6c; // 0x7c
    f32 f70; // 0x80
    f32 f74; // 0x84
};

void FUN_0059ee60(char *target) {
    if (target == 0) {
        return;
    }
    i32 k;
    for (k = 0; k < 2; k++) {
        if (g_unk00f10c80[k].obj == 0) {
            return;
        }
        if (g_unk00f10c80[k].target == 0) {
            break;
        }
        if (g_unk00f10c80[k].target == target && (*(u8 *)(g_unk00f10c80[k].obj + 0x1e8) & 2) != 0) {
            return;
        }
    }
    if (k != 2) {
        g_unk00f10c80[k].f20 = 0.0f;
        g_unk00f10c80[k].target = target;
        Unk004f2da0Obj *o = (Unk004f2da0Obj *)g_unk00f10c80[k].obj;
        g_unk00f10c80[k].f28 = 2.0f;
        g_unk00f10c80[k].state = 1;
        g_unk00f10c80[k].index = 0;
        g_unk00f10c80[k].best_dist = 1e9f;
        g_unk00f10c80[k].pos = *&GameCam->position;
        g_unk00f10c80[k].pos.y += (f64)0.1f;
        g_unk00f10c80[k].pos.x += NuRandFloat() * 2.0f - 1.0f;
        o->v28 = g_unk00f10c80[k].pos;
        o->f70 = 0.1f;
        o->f74 = 0.5f;
        for (i32 j = 0; j < o->count; j++) {
            o->parts[j].pos = g_unk00f10c80[k].pos;
            nuvec_s r;
            r.x = NuRandFloat() * 2.0f - 1.0f;
            r.y = NuRandFloat() * 2.0f - 1.0f;
            r.z = NuRandFloat() * 2.0f - 1.0f;
            f32 dot = NuVecDot(&r, &v001);
            f32 ang = (f64)1.5707964f - FUN_0059e4a0(dot);
            o->parts[j].angle = ang;
            if (r.x < 0.0f) {
                o->parts[j].angle = (f64)6.2831855f - o->parts[j].angle;
            }
            o->parts[j].dir = r;
            o->parts[j].f1c = o->f6c;
            o->parts[j].f2c = 0.0f;
            o->parts[j].f30 = 0.0f;
            o->parts[j].f34 = 0.0f;
            o->parts[j].f28 = 0;
            o->parts[j].f20 = 0.0f;
        }
    }
}

struct Unk004f3070Obj {
    u8 pad00[0x2c];
    nuvec_s v1c; // 0x2c
    nuvec_s v28; // 0x38
    u8 pad44[0x5c];
    f32 f90; // 0xa0
    u8 pada4[0x144];
    u16 flags; // 0x1e8
    u8 pad1ea[0x2];
};

static void FUN_0059f120(u32 index) {
    if (index < 2) {
        Unk004f3070Obj *o = (Unk004f3070Obj *)g_unk00f10c80[index].obj;
        if (o != 0 && g_unk00f10c80[index].target != 0) {
            g_unk00f10c80[index].state = 2;
            o->flags = (o->flags & 0xfff7) | 7;
            o->v1c = g_unk00f10c80[index].hit;
            o->v1c.y = o->f90 + o->v1c.y;
            o->v28 = g_unk00f10c80[index].pos;
        }
    }
}

i32 FUN_0059f1d0(u32 index) {
    if (index >= 2) {
        g_unk00f10c80[index].state = 0;
        return -1;
    }
    i32 i = g_unk00f10c80[index].index;
    if (i < HIGHGAMEOBJECT) {
        do {
            if ((*(u32 *)((char *)&OBJ(i) + 0x4c) & 0x2000) != 0 && *(u8 *)((char *)&OBJ(i) + 0x6e) == 0 &&
                *(u8 *)((char *)&OBJ(i) + 0x218b) != 0 && *(u8 *)((char *)&OBJ(i) + 0x6c) == 0xff &&
                (*(u8 *)((char *)&OBJ(i) + 0x48) & 1) != 0) {
                f32 d = NuVecDistSqr((nuvec_s *)((char *)&OBJ(i) + 0x1ff0), (nuvec_s *)(g_unk00f10c80[index].target + 0x1ff0), 0);
                if (d < g_unk00f10c80[index].best_dist) {
                    nuvec_s dir;
                    NuVecSub(&dir, (nuvec_s *)((char *)&OBJ(i) + 0x1ff0), &g_unk00f10c80[index].pos);
                    if (NewRayCastScaleYMask(&g_unk00f10c80[index].pos, &dir, 0.0f, 1.0f, 0, 0) == 0) {
                        g_unk00f10c80[index].best_dist = d;
                        g_unk00f10c80[index].hit = *(nuvec_s *)(((char *)Obj) + i * 0x22d0 + 0x14);
                        g_unk00f10c80[index].index++;
                        if (g_unk00f10c80[index].index >= HIGHGAMEOBJECT) {
                            goto finish;
                        }
                        break;
                    }
                }
            }
            i++;

        } while (i < HIGHGAMEOBJECT);
    }
    if (i != HIGHGAMEOBJECT) {
        return 0;
    }
finish:
    if (g_unk00f10c80[index].best_dist == 1e9) {
        g_unk00f10c80[index].hit = *(nuvec_s *)(g_unk00f10c80[index].target + 0x14);
    }
    FUN_0059f120(index);
    return 1;
}

extern f32 FRAMETIME;
extern f32 g_unk00e0c170;
void FUN_007c4ba0(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);

#define S g_unk00f10c80[index]
#define SOBJ ((Unk004f3070Obj *)S.obj)

void FUN_0059f430(u32 index) {
    if (index >= 2) {
        return;
    }
    if (S.obj == 0 || S.target == 0 || ((SOBJ->flags >> 1) & 1) == 0) {
        return;
    }
    f32 t = S.f20 + FRAMETIME;
    S.f20 = t;
    if (S.state == 2) {
        if (*(i16 *)(S.target + 0x854) != 0x54) {
            S.state = 3;
            S.f20 = 0.0f;
            SOBJ->v1c = *&GameCam->position;
            SOBJ->v1c.y = (f32)(SOBJ->v1c.y + 1.0);
            Unk004f3070Obj *p = SOBJ;
            p->v1c.x = NuRandFloat() * 2.0f - 1.0 + p->v1c.x;
            return;
        }
        S.f28 -= FRAMETIME;
        char *found = 0;
        i32 i = 0;
        f32 best = 1e9f;
        if (HIGHGAMEOBJECT > 0) {
            do {
                char *o = (char *)&OBJ(i);
                if ((*(u32 *)(o + 0x4c) & 0x2000) != 0 && *(u8 *)(o + 0x6e) == 0 && *(u8 *)(o + 0x218b) != 0 && *(u8 *)(o + 0x6c) == 0xff &&
                    (*(u8 *)(o + 0x48) & 1) != 0 && (*(u32 *)(o + 0x140c) & 0x80000000) == 0) {
                    f32 d = NuVecDistSqr((nuvec_s *)(S.obj + 0x28), (nuvec_s *)(o + 0x1ff0), 0);
                    if (d < best) {
                        if (d < g_unk00e0c170 && S.f28 > 0.0f) {
                            goto none;
                        }
                        if (*(u8 *)((char *)&OBJ(i) + 0x9db) != 0x90) {
                            best = d;
                            found = (char *)&OBJ(i);
                        }
                    }
                }
                i++;
            } while (i < HIGHGAMEOBJECT);
        }
        if (found != 0) {
            SOBJ->v1c = *(nuvec_s *)(found + 0x14);
            Unk004f3070Obj *p = SOBJ;
            p->v1c.y = p->f90 + p->v1c.y;
            if (S.f28 < 0.0f) {
                S.f28 = 1.0f;
                if (ObjHitObj((GameObject_s *)S.target, (GameObject_s *)found, 0, 0x40000, 0, 1) != 0) {
                    char *tg = S.target;
                    i32 a = FUN_0059ea10(*(f32 *)(tg + 0x14) - *(f32 *)(found + 0x14), *(f32 *)(tg + 0x64) - *(f32 *)(found + 0x64));
                    *(u16 *)(found + 0x64) = a;
                    *(u16 *)(found + 0x1fd4) = a;
                    *(u16 *)(found + 0x90) = a;
                }
            }
            goto seek;
        }
    none:
        if (best == 1e9) {
            SOBJ->v1c = *(nuvec_s *)(S.target + 0x14);
            Unk004f3070Obj *p = SOBJ;
            p->v1c.y = p->f90 + p->v1c.y;
        }
        goto seek;
    }
    if (S.state == 3) {
        if (*(i16 *)(S.target + 0x854) == 0x54) {
            S.state = 2;
            S.f28 = 2.0f;
            return;
        }
        if (t > 2.0f) {
            S.state = 0;
            S.target = 0;
            SOBJ->flags &= 0xfffd;
            SOBJ->flags &= 0xfffe;
            SOBJ->flags |= 8;
            return;
        }
    }
seek:
    FUN_007c4ba0(&SOBJ->v28, &SOBJ->v28, &SOBJ->v1c, 1.0f);
}

i32 FUN_005a03a0(char *obj) {
    if (g_unk00f10cec != 0 && Cheat_IsOn(&g_unk00dfb1b0[CHEAT_SONAR360]) == 0) {
        char *pad = *(char **)(obj + 0x1730);
        if (*(f32 *)(pad + 0x28) > 0.0f) {
            *(u16 *)(obj + 0x90) = ((FUN_007901c0_fn)FUN_007901c0)((GameObject_s *)obj, (GAMEPAD_s *)pad);
        }
    }
    *(u16 *)(obj + 0x1fd4) = TurnRot(*(u16 *)(obj + 0x1fd4), *(u16 *)(obj + 0x90), 0x8000, 0);
    *(u16 *)(obj + 0x64) = SeekRot(*(u16 *)(obj + 0x64), *(u16 *)(obj + 0x1fd4), 10.0f);
    *(u16 *)(obj + 0x64) = *(u16 *)(obj + 0x1fd4);
    return 1;
}
