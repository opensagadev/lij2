// from lb1 batman/unk_0040d270.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

typedef struct CHEAT_s {
    char *name; // 0x0
    u8 pad04[0x4];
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

struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecMag(NUVEC *v);

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct numtx_s NUMTX;

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    u8 pad00[0x17];
    u8 alpha; // 0x17
    u8 pad18[0x170];
    char *text;        // 0x188
    nuvec_s *position; // 0x18c
    u8 pad190[0x4];
    f32 scale; // 0x194
    u8 pad198[0x4];
    u8 red;   // 0x19c
    u8 green; // 0x19d
    u8 blue;  // 0x19e
    u8 pad19f;
    u32 flags; // 0x1a0
    u8 pad1a4[0x34];
} ADDGAMEMSG;

extern "C" f32 NuFsqrt(f32 f);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_008c4900(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static f32 NuFsign(f32 f) {
    if (f > 0.0f) {
        return 1.0f;
    }
    if (f < 0.0f) {
        return -1.0f;
    }
    return 0.0f;
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

static i16 FUN_008c4df0(f32 sin) {
    f32 abs = NuFabs(sin);
    f32 sqrt = NuFsqrt(1.0f - sin * sin);
    f32 a = sqrt < abs ? sqrt : abs;
    f32 b = NuFsign(abs - 0.70710677f);
    f32 c = NuFsign(sin);
    f32 d = b * c + c;
    return (i16)((d * 0.785398f + (-1.0f * (b * c * a)) + (-0.166667f * (b * c * a) * POW2(b * c * a)) +
                  (-0.075f * POW2(b * c * a) * POW3(b * c * a)) + (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
                  (-0.0303819f * POW4(b * c * a) * POW5(b * c * a))) *
                 10430.4f);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

extern "C" void NuVecCross(struct nuvec_s *out, const struct nuvec_s *left, const struct nuvec_s *right);

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
float NuVecDot(NUVEC *a, NUVEC *b);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
void NuMtxSetIdentity(NUMTX *m);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
extern CHEAT_s lb1_var_00936f10[71];
extern f32 g_unk010585d0;

struct Slot40d5f0 {
    i32 id; // 0x0
    u8 pad04[0x10];
};

struct Group40d5f0 {
    // size 0x190
    union {
        Slot40d5f0 slots[19];

        struct {
            char pad0[0x164];
            i32 owner; // 0x164
            char pad168[0x174 - 0x168];
            i32 f174;
            char pad178[0x184 - 0x178];
            i16 f184;
            i16 f186;
        };
    };

    u8 count;  // 0x188
    u8 active; // 0x189
    u8 pad18a[0x6];
};

extern Group40d5f0 lb1_var_009be678[8];
static f32 NuFabs(f32 f);
static f32 FUN_008c4900(f32 a, f32 b);
static f32 NuFsign(f32 f);
static i16 FUN_008c4df0(f32 sin);
i32 Cheat_IsOn(CHEAT_s *cheat);

struct Unk0040eee0Obj {
    u8 pad00[0x15c];
    nuvec_s vec; // 0x158
    u8 pad164[0x4];
    f32 timer; // 0x16c
    u8 pad170[0x1c];
    u8 flags; // 0x18c
    u8 pad18d[0x3];
};

extern nuvec_s v000;
extern f32 FRAMETIME;

static void FUN_0040e630(char *p) {
    p[0x189] = 0;
    p[0x188] = 0;
    *(i32 *)(p + 0x164) = 0;
    *(i16 *)(p + 0x184) = 0x1f;
    *(i16 *)(p + 0x186) = 0x20;
    *(i32 *)(p + 0x174) = 0;
}

void FUN_00619090(numtx_s *m, i32 angle, nuvec_s *axis);
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct BatarangRicochet40eb80 {
    nuvec_s normal; // 0x0
    u8 pad0c[0x4];
    f32 timer; // 0x10
    u8 pad14[0xc4];
    nuvec_s velocity; // 0xd8
    u8 pade4[0xa7];
    i8 count; // 0x18b
    u8 flags; // 0x18c
    u8 pad18d[0x3];
};

i32 FUN_008c6200(BatarangRicochet40eb80 *batarang, nuvec_s *normal) {
    if (batarang == 0 || normal == 0) {
        return 0;
    }
    u32 step = Cheat_IsOn(&lb1_var_00936f10[CHEAT_FASTBATARANGS]) ? 25 : 10;
    if (batarang->count > 4) {
        batarang->flags &= ~1u;
        --batarang->count;
        *(nuvec_s *)&batarang->normal = v000;
        return 0;
    }
    batarang->flags |= 1;
    batarang->normal = *normal;
    ++batarang->count;
    batarang->timer = 0.0f;
    nuvec_s original_velocity = batarang->velocity;
    nuvec_s reflected_velocity = batarang->velocity;
    nuvec_s axis;
    NuVecCross(&axis, &batarang->normal, &reflected_velocity);
    NuVecNorm(&axis, &axis);
    f32 rotation[0x16c];
    NuMtxSetIdentity((numtx_s *)rotation);
    f32 magnitudes = NuVecMag(&batarang->normal) * NuVecMag(&reflected_velocity);
    f32 dot = NuVecDot(&batarang->normal, &reflected_velocity);
    f32 cosine = FUN_008c4900(dot, magnitudes);
    // An i16 in the original, as move_unk.cpp's Jumping_AcosFromSin.
    i32 angle = (i16)(0x4000 - ((i16(*)(f32))FUN_008c4df0)(cosine));
    FUN_00619090((numtx_s *)rotation, 0x8000 - angle * 2, &axis);
    NuVecMtxRotate(&reflected_velocity, &reflected_velocity, (numtx_s *)rotation);
    f32 speed = NuVecNorm(&original_velocity, &original_velocity);
    NuVecNorm(&reflected_velocity, &reflected_velocity);
    NuVecAdd(&reflected_velocity, &reflected_velocity, &original_velocity);
    NuVecNorm(&reflected_velocity, &reflected_velocity);
    NuVecScale(&reflected_velocity, &reflected_velocity, (f32)(speed * (f64)0.8f));
    batarang->velocity.x = SeekLinearF(batarang->velocity.x, reflected_velocity.x, (f32)step);
    batarang->velocity.y = SeekLinearF(batarang->velocity.y, reflected_velocity.y, (f32)step);
    batarang->velocity.z = SeekLinearF(batarang->velocity.z, reflected_velocity.z, (f32)step);
    return 1;
}

void FUN_008c4640(Unk0040eee0Obj *o) {
    if (o && (o->flags & 1)) {
        if (o->timer < (f64)0.2f) {
            o->timer += FRAMETIME;
        } else {
            o->flags &= 0xfe;
            o->vec = v000;
            o->timer = 0.0f;
        }
    }
}

struct Unk40f1e0Slot {
    void *object; // 0x0
    u8 type;      // 0x4
    u8 lost;      // 0x5
    u8 pad06[0x2];
    nuvec_s fallback; // 0x8
};

struct Unk40f1e0Rec {
    Unk40f1e0Slot slots[10];
    u8 padc8[0x9c];
    void *owner; // 0x164
    u8 pad168[0x1c];
    i16 s1;      // 0x184
    i16 s2;      // 0x186
    u8 count;    // 0x188
    u8 inFlight; // 0x189
    u8 pad18a[0x6];
};

void FUN_008c46b0(void *data) {
    Unk40f1e0Rec *r = (Unk40f1e0Rec *)lb1_var_009be678;
    for (i32 i = 0; i < 8; ++i, ++r) {
        if (r->owner == data) {
            FUN_0040e630((char *)r);
        } else if (r->count > 0) {
            for (i32 j = 0; j < r->count; ++j) {
                if (r->slots[j].object != data) {
                    continue;
                }
                if (data == r->owner) {
                    FUN_0040e630((char *)r);
                } else if (r->inFlight != 0) {
                    r->slots[j].lost = 1;
                } else if (*(char *)((char *)r->slots[j].object + 0x9db) == 0x3b) {
                    r->slots[j].lost = 1;
                } else {
                    for (i32 k = j; k < r->count - 1; ++k) {
                        r->slots[k] = r->slots[k + 1];
                    }
                    --r->count;
                }
            }
        }
    }
}

void FUN_008c4f90(struct GameObject_s *, int *, int *, int *, int);
typedef void (*FUN_008c4f90_fn)(i32 mode, i32 *a, i32 *b, i32 *c, char *name);

extern struct AimMessageIndy g_unk00ecf930;
f32 NuPowCached(f32 base, f32 exponent);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG_s *m);

void FUN_008c55e0(char *obj, ADDGAMEMSG *msg, u8 alpha, f32 scale) {
    i32 b;
    i32 c;
    i32 a;
    char name[32];
    ((FUN_008c4f90_fn)FUN_008c4f90)(*(i16 *)(obj + 0x15b0), &a, &b, &c, name);
    *msg = (*(ADDGAMEMSG *)&g_unk00ecf930);
    msg->scale = scale;
    msg->red = (u8)a;
    msg->green = (u8)b;
    msg->blue = (u8)c;
    msg->text = name;
    msg->flags = 0x1080;
    i32 i = *(i32 *)(*(char **)(obj + 0x1750) + 0x178) - 1;
    if (i > 0) {
        i32 j = i * 2;
        do {
            if (NuVecDistSqr((nuvec_s *)(*(char **)(obj + 0x1750) + i * 12 + 0xec), (nuvec_s *)(*(char **)(obj + 0x1750) + i * 12 + 0xe0),
                             0) != 0.0f) {
                msg->position = (nuvec_s *)(*(char **)(obj + 0x1750) + i * 12 + 0xec);
                msg->alpha = (u8)(NuPowCached(0.75f, (f32)j) * ((g_unk010585d0 * (f64)0.2f + (f64)0.8f) * 128.0));
                ((FUN_008dd1d0_fn)FUN_008dd1d0)(msg);
            }
            j -= 2;
            i--;
        } while (i > 0);
    }
    msg->position = (nuvec_s *)(*(char **)(obj + 0x1750) + 0xe0);
    msg->alpha = alpha;
    ((FUN_008dd1d0_fn)FUN_008dd1d0)(msg);
}

i32 FUN_008c6200(BatarangRicochet40eb80 *batarang, nuvec_s *normal);
void FUN_008c4640(Unk0040eee0Obj *o);
