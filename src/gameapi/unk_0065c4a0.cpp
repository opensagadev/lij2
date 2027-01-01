// from lb1 gameapi/unk_0065c4a0.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
struct GameObject_s;
i32 Unk00920d20(char *obj, f32 *out);

i32 FUN_00920b90(char *obj);

f32 g_unk009677fc = 0.625f;

f32 g_unk00967800 = 0.2f;

i32 g_unk00ad1db4 = 0;

i32 g_unk00ad1db8 = 0;

f32 g_unk00ad1dbc = 0.0f;

i32 (*g_unk00ad1dc0)(char *obj) = 0;

extern i32 g_unk00960574;

i32 Unk_00920730(char *obj) {
    char *p = *(char **)(obj + 0x174c);
    if (p != 0 && (*(u8 *)(p + 0x18) & 0x10) != 0) {
        return 1;
    }
    char *a = *(char **)(*(char **)(obj + 0x1fd0) + 0x2c);
    if ((*(u32 *)(a + 0x214) & 0x40000000) != 0) {
        return 1;
    }
    return (*(u8 *)(a + 0x210) >> 4) & 1;
}

i32 Unk_00920770(char *obj) {
    if (g_unk00960574 != -1 && *(i16 *)(obj + 0x854) == g_unk00960574 && *(char *)(obj + 0x851) == 0) {
        return 1;
    }
    return 0;
}

struct nuvec_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void HitRumble(GameObject_s *object);

struct Obj009207a0 {
    u8 pad00[0x800 - 0x0];
    f32 f988;
    u8 pad804[0x851 - 0x804];
    char b9d9;
    u8 pad852[0x1ff0 - 0x852];
    char pos[0x908];
};

void FUN_009207a0(Obj009207a0 *obj) {
    obj->f988 = 1.0f;
    obj->b9d9 = 2;
    GameAudio_PlaySfx(0xc5, (nuvec_s *)obj->pos, 0, 0);
    HitRumble((GameObject_s *)obj);
}

extern f32 FRAMETIME;

struct Obj0065c570 {
    char pad0[0x988];
    f32 f988;
    char pad98c[0x4d];
    char b9d9;
    void Tick();
};

f32 Unk_00920880(struct JObj *object) {
    char *obj = (char *)object;
    char *a = *(char **)(obj + 0x1fd0);
    if ((*(u32 *)(a + 16) & 0x2000) == 0 && (*(u32 *)(*(char **)(a + 0x2c) + 0x214) & 0x10000000) == 0) {
        return g_unk009677fc;
    }
    return g_unk00967800;
}

struct Obj009208b0 {
    u8 pad0[0x18];
    f32 f60;
    u8 pad1c[0x1e28 - 0x1c];
    f32 f1524;
    f32 f1528;
    u8 pad1e30[0x2018 - 0x1e30];
    f32 fa8;
    u8 pad201c[0x2160 - 0x201c];
    f32 f220;
    i32 Check();
};

i32 Obj009208b0::Check() {
    f32 x = f1524 * fa8 + f60;
    f32 y = f1528 * fa8 + f60;
    f32 d = f220 - x;
    if (d > 0.0f) {
        f32 s = Unk_00920880((struct JObj *)this);
        y = (y - x) * s;
        y = y + (f64)0.0125f;
        return y < d;
    }
    return 0;
}

extern f32 FRAMETIME;
extern i16 g_anim00920d70;

struct Obj65c720Tab {
    char pad0[0xc];
    i32 *tbl;
};

struct Obj65c720Aux {
    char pad0[0x28];
    f32 f28;
};

struct Obj65c720 {
    char pad0[8];
    char pkt[0x48];
    Obj65c720Tab *p50;
    char pad54[0x964 - 0x54];
    f32 f964;
    char pad968[0x998 - 0x968];
    f32 f998;
    char pad99c[0x9d0 - 0x99c];
    i16 f9d0;
    char pad9d2[0x112c - 0x9d2];
    Obj65c720Aux *p112c;
};

static f32 Unk_00920970(char *obj) {
    f32 s;
    f32 t;
    char *a = *(char **)(obj + 0x1fd0);
    if ((*(u32 *)(a + 16) & 0x2000) == 0 && (*(u32 *)(*(char **)(a + 0x2c) + 0x214) & 0x10000000) == 0) {
        s = g_unk009677fc;
    } else {
        s = g_unk00967800;
    }
    t = *(f32 *)(obj + 0x2160) - (*(f32 *)(obj + 0x30) - *(f32 *)(obj + 0x24)) * s;
    t = t - (*(f32 *)(obj + 0x215c) + (f64)0.05f);
    if (t > 1.0f) {
        t = 1.0f;
    }
    return t;
}

void FUN_0065c720(Obj65c720 *p);

struct CCBuilderAbilities {
    i32 FUN_00820ec0(struct WORLDINFO_s *world);
};

extern CCBuilderAbilities *g_unk0105b664;
extern struct WORLDINFO_s *WORLD;

i32 FUN_00920b90(char *obj) {
    if ((*(u32 *)(*(char **)(obj + 0x1fd0) + 16) & 0x2000) == 0 && *(u8 *)(obj + 0x6d) != 0 && *(i16 *)(obj + 0x854) == -1 &&
        (*(u8 *)(obj + 0x218a) != 0 || (*(u8 *)(obj + 0x2185) == 4 && *(f32 *)(obj + 0x24) < *(f32 *)(obj + 0x2160)))) {
        if (*(f32 *)(obj + 0x2160) - (*(f32 *)(obj + 0x2018) * *(f32 *)(obj + 0x1e28) + *(f32 *)(obj + 0x18)) >
                *(f32 *)(obj + 0x2130) * 0.5 &&
            !g_unk0105b664->FUN_00820ec0(WORLD)) {
            return 1;
        }
    }
    return 0;
}

struct Pad0065c900 {
    int x;
};

struct Stats0065c900 {
    char pad0[0xb0];
    f32 fb0;
};

struct Info0065c900 {
    char pad0[0x24];
    Stats0065c900 *p24;
};

struct Obj0065c900 {
    char pad0[0x54];
    Info0065c900 *p54;
    char pad1[0x6c - 0x58];
    f32 f6c;
    char pad2[0x1fc - 0x70];
    u32 flags;
    char pad3[0x112c - 0x200];
    Pad0065c900 **pads;
};

void FUN_0065c900(Obj0065c900 *o);

struct Model00920c30 {
    char pad0[0xc];
    void **anims; // 0x0c
};

struct Obj00920c30 {
    u8 pad00[0x848 - 0x0];
    //
    i16 anim;
    u8 pad84a[0x1fcc - 0x84a];
    // 0x08
    CHARACTERMODEL_s *model;
    char packet[0x50 - 8];
    u8 pad2018[0x3f74 - 0x2018]; // 0x9d0
};

extern i16 g_unk00961ac4;

i32 Unk_00920c30(Obj00920c30 *o) {
    if (g_unk00961ac4 != -1 && ((Model00920c30 *)o->model)->anims[g_unk00961ac4] != 0) {
        f32 *time = AnimPlaying((ANIMPACKET_s *)o->packet, g_unk00961ac4, 1, 1);
        if (time != 0) {
            f32 start = AnimListFrame(o->model, o->anim, 0);
            f32 end = AnimListFrame(o->model, o->anim, 1);
            if (!(start >= 1.0f && end >= 1.0f && start < end)) {
                return 1;
            }
            if (*time >= start && *time <= end) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

i32 Unk00920d20(char *obj, f32 *out) {
    f32 z;
    out[0] = *(f32 *)(obj + 0x1d5c);
    z = *(f32 *)(obj + 0x1d64);
    out[2] = z;
    if (out[0] == 0.0f && z == 0.0f) {
        return 0;
    }
    return 1;
}

struct AnimInfo00920d70 {
    u8 pad00[0x16c - 0x0];
    f32 speed;
};

struct AnimSet00920d70 {
    u8 pad00[0x2c - 0x0];
    AnimInfo00920d70 *info;
};

struct Obj00920d70 {
    u8 pad00[0x1fcc - 0x0];
    void *model;
    AnimSet00920d70 *anims;
};

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

struct TERRSURFACE_s;
extern TERRSURFACE_s LayerTypes[17];
struct GameObject_s;

f32 Obj_GetAnimSpeed(Obj00920d70 *obj) {
    f32 speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->model, g_anim00920d70);
    if (!(speed <= 0.0f)) {
        return speed;
    }
    return (f32)(obj->anims->info->speed * 0.6666666865348816);
}

extern i32 g_unk00aca588;
extern i32 g_unk00960488;
extern i32 g_unk0096048c;
extern i32 g_unk00960494;
extern i32 g_unk0096049c;
extern i32 g_unk009604a0;
extern i32 g_unk009604c4;
extern i32 g_unk00960578;
extern u32 g_unk00ec63c0;
extern u32 g_unk00ec63c4;
extern u32 g_unk00ec63c8;
extern i32 g_unk009665f0;
extern i32 g_unk009665f4;
extern i32 g_unk009665f8;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i16 g_unk00961a9c;
struct APIDEBRISSYS_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z);

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 w);

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

f32 SeekLinearF(f32 current, f32 target, f32 step);

void FUN_005cf760(char *obj, i32 type, i32 sfx);

void Player_ClearContext(GameObject_s *object, i32 mode);

void FastWeaponIn(GameObject_s *object, i32 force_sound);

nuvec_s *FUN_0063a750(struct Unk63a750Obj *attacker, struct Unk63a750Obj *target, f32 unused, f32 gap);

void FUN_00439bf0(struct SplashObjView *obj, nuvec_s *pos, i32 flag);

void FUN_004c6fa0(GameObject_s *obj_, i32 arg);

struct Opp00921520 {
    u32 a, b, c, d;
};

struct CONTEXTOPPONENT_s;
void SelectOpponent(GameObject_s *obj, f32 range, f32 angle, i32 a, i32 b, CONTEXTOPPONENT_s *out, u32 flags);

#define O65_DEBRIS(type)                                                                                                                   \
    AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138), type, *(f32 *)(o + 0x80), *(f32 *)(o + 0x220), *(f32 *)(o + 0x88))

// from lb1 gameapi/unk_0065c4a0.cpp
#include <xmmintrin.h>
extern "C" f32 NuFsqrtLb1(f32 f);

static f32 FUN_00921250(i32 angle) {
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

static f32 NuCosApproxLb1(i32 angle) {
    return FUN_00921250(angle + 0x4000);
}
struct nuvec_s;

i32 FUN_00921110(f32 dx, f32 dy);

struct TERRSURFACE_sLb1 {
    u8 pad00[0x14];
    u32 flags; // 0x14
    u8 pad18[0x4];
};

extern i32 (*g_unk00ed1628)(char *obj, nuvec_s *v);

static f32 FUN_00921250(i32 angle);
static f32 NuCosApproxLb1(i32 angle);
extern i32 g_unk00960574;
struct TERRSURFACE_sLb1;
extern struct TERRSURFACE_s LayerTypes[];
extern nuvec_s v000;

// from lij1 gameapi/unk_00631730.cpp

typedef struct nupad_s {
    u8 pad00[0xa4];
} NUPAD;

struct Stats00631dc0 {
    u8 pad00[0x58];
    f32 f58; // 0x58
};

struct Info00631dc0 {
    u8 pad00[0x24];
    Stats00631dc0 *p24; // 0x24
};

struct Obj00631dc0 {
    u8 pad00[0x1fc4];
    Info00631dc0 *p54; // 0x1fc4
    u8 pad1fc8[0x14];
    f32 f6c; // 0x1fdc
    u8 pad1fe0[0x18c];
    u32 flags; // 0x216c
    u8 pad2170[0xf14];
    Pad0065c900 **pads; // 0x3084
};

void NewRumble(nupad_s *pad, f32 strength, i32 b);
void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32 b);

// from lij1 nu2api/numath/nuvec_unk.cpp
f32 FUN_00920dd0(f32 a, f32 b, f32 c) {
    if (a >= 0.0f) {
        a = b;
    } else {
        a = c;
    }
    return a;
}

void FUN_009212f0(Obj00631dc0 *o) {
    if (o != 0 && (o->flags & 0x80) != 0) {
        f32 v = (f32)(NuFabs(o->f6c) / o->p54->p24->f58 * 0.15f + 0.25);
        if (v > 1.0f) {
            v = 1.0f;
        }
        NewRumble((nupad_s *)(*o->pads), v, 0);
        ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(*o->pads), 1, 0);
    }
}

i32 FUN_009213a0(struct JObj *object) {
    char *obj = (char *)object;
    nuvec_s v;
    if ((*(u8 *)(obj + 0x1fc) & 0x80) != 0 && g_unk00960574 != -1 && *(signed char *)(obj + 0x9db) == g_unk00960574) {
        if (*(signed char *)(obj + 0x2185) >= 0) {
            if (*(signed char *)(obj + 0x2185) < 0x11 &&
                (((TERRSURFACE_sLb1 *)&LayerTypes)[*(signed char *)(obj + 0x2185)].flags & 8) != 0) {
                v = v000;
                if (g_unk00ed1628 != 0 && g_unk00ed1628(obj, &v) != 0) {
                    u16 a = (u16)FUN_00921110(v.x, v.z);
                    f32 d = NuFsqrtLb1(v.x * v.x + v.z * v.z);
                    *(f32 *)(obj + 0x1d44) += FUN_00921250(a) * d * *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x16c);
                    *(f32 *)(obj + 0x1d4c) += NuCosApproxLb1(a) * d * *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x16c);
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Per w climb/ledge-grab update for a character (the ledge-hang state is
// context g_unk00960574).
void FUN_00921520(char *o) {
    f32 hi;
    f32 span;
    f32 k8;
    f32 kc;
    f32 k18;
    i32 hang;
    i32 step;
    i32 who;
    if (g_unk00ad1db4 != 0 || g_unk00960574 == -1) {
        return;
    }
    hi = (*(f32 *)(o + 0x1e28) * *(f32 *)(o + 0x2018)) + *(f32 *)(o + 0x18);
    {
        f32 lo = *(f32 *)(o + 0x1e2c) * *(f32 *)(o + 0x2018) + *(f32 *)(o + 0x18);
        span = lo - hi;
    }
    if ((*(u32 *)(*(char **)(o + 0x1fd0) + 16) & 0x2000) == 0 &&
        (*(u32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x214) & 0x10000000) == 0) {
        k8 = 0.25f;
        k18 = 0.875f;
        kc = 0.625f;
    } else {
        k8 = 0.15f;
        k18 = 0.9f;
        kc = 0.5f;
    }
    step = ((*(u32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x13c) & 0x4000000) != 0 ||
            (*(u32 *)(*(char **)(o + 0x1fd0) + 16) & 0x2000) != 0)
               ? 1
               : 0;
    hang = (*(i8 *)(o + 0x24f) >= 0 && *(i8 *)(o + 0x24f) < 0x11 && (LayerTypes[*(i8 *)(o + 0x24f)].flags & 8) != 0) ? 1 : 0;
    if ((hang || *(i8 *)(o + 0x24f) == 6) && *(f32 *)(o + 0x220) > hi &&
        hi - (*(f32 *)(o + 0x18) - *(f32 *)(o + 0x90)) >= *(f32 *)(o + 0x220)) {
        if (*(f32 *)(o + 0x6c) < -1.0f) {
            O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
        }
        FUN_0065c900((Obj0065c900 *)o);
    }
    who = *(i8 *)(o + 0x9db);
    if (who == g_unk00960574) {
        f32 t;
        *(f32 *)(o + 0x127c) = 0.0f;
        t = *(f32 *)(o + 0x98c) + FRAMETIME;
        *(f32 *)(o + 0x98c) = t;
        if (*(i8 *)(o + 0x24f) == 6 && !step) {
            *(u8 *)(o + 0x9db) = 0xff;
        } else if (!hang && *(i8 *)(o + 0x24f) != 6) {
            *(u8 *)(o + 0x9db) = 0xff;
        } else {
            char *def = *(char **)(o + 0x1fd0);
            if ((*(u32 *)(def + 16) & 0x2000) == 0 && t >= 0.6f && (*(u32 *)(*(char **)(def + 0x2c) + 0x144) & 0x2000) == 0 &&
                (*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk00ec63c0) != 0 && hi + k18 * span > *(f32 *)(o + 0x220)) {
                FUN_005cf760(o, 0, 0x62);
                if (g_unk00ad1dbc > 0.0f) {
                    *(f32 *)(o + 0x6c) = g_unk00ad1dbc;
                }
                *(u32 *)(o + 0x1310) |= 0x8000;
                O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
                FUN_00439bf0((struct SplashObjView *)o, (nuvec_s *)(o + 0x80), 1);
                if (g_unk00ad1dc0 != 0 && g_unk00ad1dc0(o) != 0) {
                    *(u32 *)(o + 0x9e4) |= 0x40000;
                }
            } else {
                if (*(u8 *)(o + 0x24d) != 0 && hi + kc * span > *(f32 *)(o + 0x220)) {
                    if (((Obj009208b0 *)o)->Check() == 0) {
                        char *c2 = *(char **)(def + 0x2c);
                        if ((*(u32 *)(c2 + 0x214) & 0x2000000) == 0 && (*(u32 *)(c2 + 0x14c) & 0x2000) == 0) {
                            *(u8 *)(o + 0x9db) = 0xff;
                        } else {
                            *(u8 *)(o + 0x24d) = 0;
                            *(f32 *)(o + 0x6c) = -1.0f;
                        }
                    }
                } else if (hi + k8 * span > *(f32 *)(o + 0x220)) {
                    char *c2 = *(char **)(def + 0x2c);
                    if ((*(u32 *)(c2 + 0x214) & 0x2000000) == 0 && (*(u32 *)(c2 + 0x14c) & 0x2000) == 0) {
                        *(u8 *)(o + 0x9db) = 0xff;
                        O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
                    }
                }
            }
        }
        if (*(u8 *)(o + 0x9db) == 0xff) {
            FUN_0065c900((Obj0065c900 *)o);
            return;
        }
        if (*(i8 *)(o + 0x9db) != g_unk00960574) {
            return;
        }
        {
            f32 w;
            u8 st = *(u8 *)(o + 0x9d9);
            if (st == 2) {
                ((Obj0065c570 *)o)->Tick();
            } else if (st == 1) {
                f32 *p;
                *(f32 *)(o + 0x964) = 0.0f;
                p = AnimPlaying((ANIMPACKET_s *)(o + 8), *(i16 *)(o + 0x9d0), 1, 0);
                if (p != 0) {
                    i32 done = 0;
                    w = AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50), *(i16 *)(o + 0x9d0), 0);
                    u32 flags = *(u32 *)(o + 0x9e4);
                    u32 bit6 = (flags >> 6) & 1;
                    f32 t2;
                    if (bit6 == 0 && w >= 1.0f && *p >= w) {
                        done = 1;
                    }
                    t2 = *(f32 *)(o + 0x978) - FRAMETIME;
                    *(f32 *)(o + 0x978) = t2;
                    if (t2 <= 0.0f) {
                        *(u8 *)(o + 0x9d9) = 0;
                        if (bit6 == 0) {
                            done = 1;
                        }
                    }
                    if (done) {
                        *(u32 *)(o + 0x9e4) = flags | 0x40;
                        FUN_0063a750((struct Unk63a750Obj *)o, (struct Unk63a750Obj *)(*(void **)(o + 0x9a8)), 0.5f, 0.5f);
                    }
                }
            } else {
                if ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk00ec63c4) != 0 && *(f32 *)(o + 0x968) == 0.0f && st == 0 &&
                    g_unk00961a9c != -1 && (*(i32 **)(*(char **)(o + 0x50) + 0xc))[g_unk00961a9c] != 0 &&
                    AnimPlaying((ANIMPACKET_s *)(o + 8), g_unk00961a9c, 1, 1) == 0) {
                    Opp00921520 opp;
                    *(f32 *)(o + 0x964) = 0.0f;
                    *(u8 *)(o + 0x9d9) = 1;
                    *(i16 *)(o + 0x9d0) = g_unk00961a9c;
                    *(u32 *)(o + 0x9e4) &= 0xffffffbf;
                    *(f32 *)(o + 0x978) = AnimDuration(*(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), 0.0f, 0.0f, 1);
                    SelectOpponent((GameObject_s *)o, 2.0f, 0.75f, 1, 0, (CONTEXTOPPONENT_s *)&opp, 3);
                    *(u32 *)(o + 0x9a8) = opp.a;
                    *(u32 *)(o + 0x9ac) = opp.b;
                    *(u32 *)(o + 0x9b0) = opp.c;
                } else if (*(f32 *)(o + 0x964) > 0.0f) {
                    f32 v;
                    u32 b26;
                    if ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk00ec63c0) != 0) {
                        *(u32 *)(o + 0x1418) |= 0x4000000;
                    }
                    v = Unk_00920970(o);
                    if (v < *(f32 *)(o + 0x1e0) * 0.75) {
                        *(f32 *)(o + 0x964) = 0.0f;
                    } else {
                        if (*(f32 *)(o + 0x964) > 2.5f) {
                            w = 1.0f - (*(f32 *)(o + 0x964) - 2.5) * 2.0;
                        } else if (*(f32 *)(o + 0x964) > 0.5f) {
                            w = 1.0f;
                        } else {
                            w = *(f32 *)(o + 0x964) * 2.0;
                        }
                        b26 = (*(u32 *)(o + 0x1418) >> 26) & 1;
                        *(f32 *)(o + 0x968) = v * w;
                        if (b26 && *(f32 *)(o + 0x964) * 2.0 > w) {
                            *(f32 *)(o + 0x964) = 0.5f;
                        }
                        if ((*(u32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x144) & 0x10) == 0 || *(f32 *)(o + 0x964) * 2.0 > w ||
                            b26) {
                            *(f32 *)(o + 0x964) = *(f32 *)(o + 0x964) - FRAMETIME;
                        }
                    }
                } else {
                    if ((*(u8 *)(o + 0x9d9) == 0 && (*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk00ec63c8) != 0 &&
                         (*(u32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x214) & 0x40000000) != 0 && Unk_00920730(o) == 0 &&
                         g_unk00ad1db8 != 0) ||
                        ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk00ec63c0) != 0 &&
                         (*(u8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x144) & 0x10) != 0)) {
                        if (((*(u32 *)(*(char **)(o + 0x1fd0) + 16) & 0x40002010) == 0 &&
                             (*(u32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x13c) & 0x800) == 0) ||
                            (*(u8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x144) & 0x10) != 0) {
                            f32 v = Unk_00920970(o);
                            *(f32 *)(o + 0x968) = v;
                            if ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk00ec63c0) != 0) {
                                *(u32 *)(o + 0x1418) &= 0xfbffffff;
                            }
                            if (v > *(f32 *)(o + 0x1e0)) {
                                *(f32 *)(o + 0x964) = 3.0f;
                                if ((*(u8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x144) & 0x10) != 0) {
                                    GameAudio_PlaySfx(0xbd, (nuvec_s *)(o + 0x80), 0, 0);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (*(u8 *)(o + 0x9d9) != 1) {
            FUN_0065c720((Obj65c720 *)o);
        }
        if (*(f32 *)(o + 0x964) <= 0.0f) {
            *(f32 *)(o + 0x968) = 0.0f;
        }
        return;
    }
    if (*(u8 *)(o + 0x257) == 0 && (g_unk00960488 == -1 || who != g_unk00960488) && (hang || (*(i8 *)(o + 0x24f) == 6 && step)) &&
        hi + k8 * span < *(f32 *)(o + 0x220) && ((Obj009208b0 *)o)->Check() != 0 &&
        !(*(u8 *)(o + 0x24d) != 0 && hi + kc * span > *(f32 *)(o + 0x220)) &&
        !(g_unk0096049c != -1 && who == g_unk0096049c && *(f32 *)(o + 0x6c) > 0.0f) && !(g_unk0096048c != -1 && who == g_unk0096048c) &&
        !(g_unk009604a0 != -1 && who == g_unk009604a0) &&
        !(g_unk00960494 != -1 && who == g_unk00960494 && *(f32 *)(o + 0x188) - 0.025 >= *(f32 *)(o + 0x220)) &&
        !(g_unk009604c4 != -1 && who == g_unk009604c4)) {
        *(f32 *)(o + 0x127c) += FRAMETIME;
        if (Unk_00920730(o) != 0 && (g_unk00960578 == -1 || (who != g_unk00960578 && (*(u32 *)(o + 0x1418) & 0x4000) == 0)) &&
            (*(u8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x144) & 0x10) == 0) {
            if ((*(u32 *)(o + 0x1310) & 0x2000000) == 0) {
                FUN_0065c900((Obj0065c900 *)o);
            }
            if (g_unk0096049c != -1 && *(i8 *)(o + 0x9db) == g_unk0096049c) {
                *(u8 *)(o + 0x9db) = 0xff;
            }
            if (*(u8 *)(o + 0x9db) == 0xff && *(f32 *)(o + 0x127c) >= 0.3f &&
                (*(u32 *)(*(char **)(o + 0x112c) + 16) & g_unk00ec63c0) != 0 &&
                (*(u8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x144) & 0x10) == 0) {
                *(f32 *)(o + 0x6c) = SeekLinearF(*(f32 *)(o + 0x6c), 0.6f, (f32)(FRAMETIME * 3.0));
            }
            GameAudio_PlaySfx(0xb2, (nuvec_s *)(o + 0x80), 0, 0);
            return;
        }
        Player_ClearContext((GameObject_s *)o, 0);
        *(u8 *)(o + 0x9dc) = *(u8 *)(o + 0x9db);
        *(u8 *)(o + 0x9db) = (u8)g_unk00960574;
        *(f32 *)(o + 0x98c) = 0.0f;
        *(f32 *)(o + 0x998) = 0.0f;
        *(f32 *)(o + 0x964) = 0.0f;
        *(f32 *)(o + 0x968) = 0.0f;
        *(u8 *)(o + 0x9d9) = 0;
        FUN_0065c720((Obj65c720 *)o);
        FastWeaponIn((GameObject_s *)o, 0);
        FUN_004c6fa0((GameObject_s *)o, 0);
        if (GameTimer.time_elapsed >= 0.1f) {
            FUN_0065c900((Obj0065c900 *)o);
            if (g_unk00aca588 != 0) {
                GameAudio_PlaySfx(0x61, (nuvec_s *)(o + 0x80), 0, 0);
                O65_DEBRIS(g_unk009665f4);
            }
        }
        return;
    }
    *(f32 *)(o + 0x127c) = 0.0f;
    if ((*(u32 *)(o + 0x1310) & 0x2000000) != 0 && Unk_00920730(o) != 0 && (g_unk009604c4 == -1 || who != g_unk009604c4)) {
        FUN_005cf760(o, 0, 0x62);
        if (g_unk00ad1dbc > 0.0f) {
            *(f32 *)(o + 0x6c) = g_unk00ad1dbc;
        }
        *(u32 *)(o + 0x1310) |= 0x8000;
        if (hang || (*(i8 *)(o + 0x24f) == 6 && step)) {
            O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
        }
    }
}
