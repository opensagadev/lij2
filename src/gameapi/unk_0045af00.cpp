// from lij1 legogame/unk_00415d00.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>
struct GAMEANIMSET_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_c[0x4];
} NUVEC;

struct nuvec_s;
#define U418_RAW(T, p, off) (*(T *)((u8 *)(p) + (off)))

struct Unk4166b0Player {
    u8 pad00[0x1fc];
    u8 f1fc; // 0x1fc
};

extern "C" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

struct WORLDINFO_s;
struct GAMEANIMSET_s;
extern "C" WORLDINFO_s *WORLD;
extern "C" i32 VehicleArea;
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern "C" f32 NuVecMagVU0(nuvec_s *v);
void CentreTwoPlayerCamera(nuvec_s *out, nuvec_s *a, nuvec_s *b, i32 camera);
i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *pos, f32 *radius, f32 *a, i32 b, i32 c, i32 d);
i32 lij1_fn_005e6620(u8 *object, nuvec_s *position);
nuvec_s *lij1_fn_0059a740(u8 *object);
extern "C" i32 Grapple_LookAtPos(u8 *object, nuvec_s *out);
i32 lij1_fn_005a5940(u8 *object, nuvec_s *out);

struct Detonator_415e20 {
    u8 pad00[0xc];
    nuvec_s position; // 0xc
    u8 pad18[0x1c];
    f32 timer; // 0x34
    u8 pad38[0x28];
};

Detonator_415e20 *lij1_fn_005bc850(i32 *count);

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

static void FUN_0045a490(u8 *obj, nuvec_s *out, i32 arg) {
    nuvec_s mid;
    nuvec_s look;
    nuvec_s *target;
    f32 height;
    u8 *world;
    i32 count;
    height = ((U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x38) + U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x34)) *
              U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x3c) * 0.5);
    world = (u8 *)WorldInfo_CurrentlyActive();
    if ((U418_RAW(u8, obj, 0x257) != 0 || U418_RAW(i8, obj, 0x9c5) == 0x2b) &&
        !(U418_RAW(u32, U418_RAW(u8 *, ((u8 *)WORLD), 0x12c), 0x64) & 0x40000)) {
        if (U418_RAW(u8, obj, 0x257) != 0) {
            *out = U418_RAW(nuvec_s, obj, 0x5c);
        } else if ((U418_RAW(u32, U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x54), 0x24), 0xfc) & 0x200000) && U418_RAW(f32, obj, 0x980) < 0.5f) {
            *out = U418_RAW(nuvec_s, obj, 0x5c);
        } else {
            *out = U418_RAW(nuvec_s, obj, 0x1c0);
        }
        out->y += height;
        if (VehicleArea != 0 && (U418_RAW(u8, obj, 0x1fc) & 0x80) && U418_RAW(f32, obj, 0x14a8) > 0.0f) {
            f32 k = 1.0 - U418_RAW(f32, obj, 0x14a8) * 0.5;
            if (k < 0.5f) {
                k = NuSinApprox((i32)(k * 2.0 * 16384.0));
            } else {
                k = 1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(((k - 0.5) + (k - 0.5)) * -32768.0)) + 1.0) * 0.5);
            }
            out->x += k * U418_RAW(f32, obj, 0x68);
            out->z += k * U418_RAW(f32, obj, 0x70);
        }
        return;
    }
    target = 0;
    if (U418_RAW(u8, obj, 0x9c5) == 0xf && U418_RAW(u8 *, obj, 0x9a8) != 0 && (U418_RAW(u8, U418_RAW(u8 *, obj, 0x9a8), 0xae) & 0x10)) {
        u8 *p = U418_RAW(u8 *, obj, 0x9a8);
        nuvec_s *a = (nuvec_s *)(p + 0x64);
        nuvec_s *b = (nuvec_s *)(p + 0x40);
        nuvec_s d1;
        nuvec_s d2;
        f32 inv;
        NuVecSub(&d1, b, a);
        NuVecSub(&d2, b, (nuvec_s *)(obj + 0x5c));
        inv = 1.0f / NuVecMagVU0(&d1);
        d1.x = NuFabs(a->x - b->x) * inv;
        d1.y = NuFabs(a->y - b->y) * inv;
        d1.z = NuFabs(a->z - b->z) * inv;
        out->x = b->x - d2.x * d1.x;
        out->y = b->y - d2.y * d1.y;
        out->z = b->z - d2.z * d1.z;
        return;
    }
    out->x = U418_RAW(f32, obj, 0x5c);
    out->y = U418_RAW(f32, obj, 0x60) + height;
    out->z = U418_RAW(f32, obj, 0x64);
    u8 *hook = U418_RAW(u8 *, obj, 0x14e0);
    if (hook != 0 && (hook = U418_RAW(u8 *, hook, 4)) != 0) {
        target = (nuvec_s *)(hook + 0x80);
    } else if (lij1_fn_005e6620(obj, out) != 0) {
        target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x10);
    } else if (U418_RAW(u32, obj, 0x137c) & 0x200) {
        if (U418_RAW(u8 *, obj, 0x1140) != 0) {
            mid.x = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1140), 0x80) + U418_RAW(f32, obj, 0x80)) * 0.5;
            mid.y = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1140), 0x84) + U418_RAW(f32, obj, 0x84)) * 0.5;
            mid.z = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1140), 0x88) + U418_RAW(f32, obj, 0x88)) * 0.5;
            target = &mid;
        }
    } else {
        switch (U418_RAW(i8, obj, 0x9c5)) {
            case 8:
                if (U418_RAW(u8 *, obj, 0x1570) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x1570) + 0x1c);
                }
                break;
            case 27:
                if (U418_RAW(u8 *, obj, 0x994) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x994) + 0x80);
                }
                break;
            case 29: {
                u8 *q = U418_RAW(u8 *, obj, 0x1128);
                if (q != 0 && (U418_RAW(u8, q, 0x148) & 1)) {
                    target = (nuvec_s *)(q + 0x30);
                }
                break;
            }
            case 45:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x34);
                }
                break;
            case 81:
                if (U418_RAW(f32, U418_RAW(u8 *, obj, 0x9a8), 0x6c) > 0.0f) {
                    target = lij1_fn_0059a740(U418_RAW(u8 *, obj, 0x9a8));
                    if (target != 0) {
                        nuvec_s delta;
                        NuVecSub(&delta, target, out);
                        NuVecScale(&delta, &delta, U418_RAW(f32, U418_RAW(u8 *, obj, 0x9a8), 0x6c));
                        NuVecAdd(&delta, &delta, out);
                        *out = delta;
                        target = 0;
                    }
                }
                break;
            case 89:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x28);
                }
                break;
            case 70:
            case 107:
            case 108:
                if (Grapple_LookAtPos(obj, &look) != 0) {
                    target = &look;
                }
                break;
            case 40:
                if (lij1_fn_005a5940(obj, &look) != 0) {
                    target = &look;
                }
                break;
            case 105:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    target = (nuvec_s *)(U418_RAW(u8 *, obj, 0x9a8) + 0x10);
                }
                break;
            case 100:
                if (U418_RAW(u8 *, obj, 0x9a8) != 0) {
                    void *anim = U418_RAW(void *, U418_RAW(u8 *, obj, 0x9a8), 0x34);
                    if (anim != 0) {
                        GameAnimSet_GetCentreAndRadius((GAMEANIMSET_s *)anim, &look, 0, 0, 2, 1, 0);
                        target = &look;
                    }
                }
                break;
            default: {
                Detonator_415e20 *detonator = lij1_fn_005bc850(&count);
                if (detonator != 0) {
                    for (i32 left = count; left != 0; left--, detonator++) {
                        if (detonator->timer > 0.0f) {
                            if (NuVecDist(&detonator->position, out, 0) < 5.0f) {
                                target = &detonator->position;
                            }
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
    if ((U418_RAW(u32, U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x54), 0x24), 0xfc) & 0x80000) && U418_RAW(u8 *, world, 0x47cc) != 0) {
        mid.x = (U418_RAW(f32, U418_RAW(u8 *, world, 0x47cc), 0x58c) + out->x) * 0.5;
        mid.y = out->y;
        mid.z = (U418_RAW(f32, U418_RAW(u8 *, world, 0x47cc), 0x594) + out->z) * 0.5;
        target = &mid;
    }
    if (target != 0) {
        CentreTwoPlayerCamera(out, out, target, arg);
    }
}

extern "C" Unk4166b0Player *Player[2];
extern i32 LookAtBoth;
extern i32 g_unk00f07dac;

void FUN_0045af00(i32 arg, nuvec_s *out) {
    nuvec_s tmp;
    i32 count;
    out->z = 0.0f;
    out->y = 0.0f;
    out->x = 0.0f;
    count = 0;
    for (Unk4166b0Player **pp = Player; (i32)pp < (i32)Player + 8; pp++) {
        Unk4166b0Player *p = *pp;
        if (p != 0 && ((p->f1fc & 0x80) != 0 || LookAtBoth != 0 || g_unk00f07dac != 0)) {
            FUN_0045a490((u8 *)p, &tmp, arg);
            ((void (*)(void *, void *, void *))NuVecAdd)(out, out, &tmp);
            count++;
        }
    }
    if (count > 0) {
        ((void (*)(void *, void *, f32 s))NuVecScale)(out, out, 1.0f / (f32)count);
    }
}
