// from lb1 gameapi/gamemessages_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
struct GameObject_s;

typedef struct DETONATOR_s {
    nuvec_s pos; // 0x00
    u32 padc[(0x24 - 0xc) / 4];
    GameObject_s *owner; // 0x24
    u8 pad28;
    u8 flags; // 0x29
    u8 pad2a[0x30 - 0x2a];
    f32 timer;               // 0x30
    GameObject_s *character; // 0x34
    void *node;              // 0x38
    u32 pad3c[(0x5c - 0x3c) / 4];
    u8 f5c; // 0x5c
    u8 pad5d[3];
} DETONATOR_s;

typedef struct DETONATORTYPE_s {
    f32 f00;         // 0x00
    f32 f04;         // 0x04
    u16 u08;         // 0x08
    u16 u0a;         // 0x0a
    i16 light;       // 0x0c
    u16 u0e;         // 0x0e
    u32 v10[3];      // 0x10
    u16 pad1c;       // 0x1c
    u16 u1e;         // 0x1e
    u16 u20;         // 0x20
    u16 u22;         // 0x22
    u16 u24;         // 0x24
    u16 u26;         // 0x26
    i16 u28;         // 0x28
    u16 u2a;         // 0x2a
    char name[0x10]; // 0x2c
    u32 u3c;         // 0x3c
} DETONATORTYPE;

typedef struct DETONATORSYS_s {
    DETONATOR_s *detonators;
    // 0x00
    DETONATORTYPE bombs[3];
    u8 padc4[0xc8 - 0xc4];
    i16 param_c8;
    // 0xc8
    i16 param_ca;
    // 0xca
    i16 param_cc;
    // 0xcc
    i16 param_ce;
    // 0xce
    void (*callback)(DETONATOR_s *, float &);
    u8 padd4[0x144 - 0xd4];
    // 0x04, 0x40 each (GetBombLight shl 6, bound 0xc5)
    u8 count;
    // 0xc4
    u8 bomb_count; // 0xd0
} DETONATORSYS_s;

f32 g_unk00960f94 = 0.3f;

DETONATORSYS_s *Detonator = 0;

struct nuhspecial_s;
struct nuhspecial_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

i16 Detonators_GetBombLight(i16 bomb) {
    if (Detonator != 0 && bomb >= 0 && bomb < Detonator->bomb_count) {
        return Detonator->bombs[bomb].light;
    }
    return -1;
}

void Detonators_Reset() {
    if (Detonator != 0) {
        memset(Detonator->detonators, 0, Detonator->count * sizeof(DETONATOR_s));
    }
}

extern CHEAT_s g_unk00dfb180[71];
extern i32 g_unk00960b00;
i32 Cheat_IsOn(CHEAT_s *cheat);

// What FindFreeSlot reads of the thrower: obj->p54->p24->b236.
struct DETTHROWER_s {
    u8 pad0[0x54];

    struct {
        u8 pad0[0x24];

        struct {
            u8 pad0[0x236];
            i8 detonator_type; // 0x236
        } *p24;
    } *p54;
};

// close: orig loads obj into ebx before the Detonator test; ours after it.
static DETONATOR_s *Detonator_FindFreeSlot(GameObject_s *obj) {
    if (Detonator != 0) {
        i32 type = ((DETTHROWER_s *)obj)->p54->p24->detonator_type;
        i16 max;
        if (Cheat_IsOn(&g_unk00dfb180[g_unk00960b00]) && type == 0) {
            max = type + 6;
        } else {
            max = type == 2.0f ? 1 : 3;
        }
        i32 limit = max;
        i32 owned = 0;
        i32 slot = -1;
        for (i32 i = 0; i < Detonator->count; i++) {
            DETONATOR_s *det = &Detonator->detonators[i];
            if (det->flags & 1) {
                if (det->owner == obj && ++owned == limit) {
                    return 0;
                }
            } else if (slot == -1) {
                slot = i;
            }
        }
        if (slot != -1) {
            return &Detonator->detonators[slot];
        }
    }
    return 0;
}

DETONATOR_s *Detonator_FindNearest(nuvec_s *pos, float range, GameObject_s *owner) {
    DETONATOR_s *best = 0;
    if (Detonator != 0) {
        DETONATOR_s *d = Detonator->detonators;
        f32 best_dist = range != 0.0f ? range * range : 1.0e9f;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if ((d->flags & 1) && (owner == 0 || d->owner == owner)) {
                f32 dist = NuVecDistSqr(pos, &d->pos, 0);
                if (dist < best_dist) {
                    best_dist = dist;
                    best = d;
                }
            }
        }
    }
    return best;
}

DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range) {
    DETONATOR_s *oldest = 0;
    if (Detonator != 0) {
        f32 oldest_time = -1.0f;
        DETONATOR_s *d = Detonator->detonators;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if ((d->flags & 1) && d->owner == owner && d->timer > oldest_time) {
                if (!(range > 0.0f) || (d->flags & 2) ||
                    !(NuVecDistSqr((nuvec_s *)((char *)d + 0xc), (nuvec_s *)((char *)owner + 0x1ff0), 0) > range)) {
                    oldest_time = d->timer;
                    oldest = d;
                }
            }
        }
    }
    return oldest;
}

DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character) {
    if (Detonator != 0) {
        DETONATOR_s *list = Detonator->detonators;
        DETONATOR_s *det = list;
        for (i32 i = 0; i < Detonator->count; i++, det++) {
            if ((det->flags & 1) && list[i].character == character) {
                return &list[i];
            }
        }
    }
    return 0;
}

struct DetDrawWorld {
    u8 pad00[0x12c - 0x0];
    i32 f12c;
    u8 pad130[0x34c - 0x130];
    struct DetDrawSpecial *specials;
    u8 pad350[0x2b08 - 0x350]; // 0x2b04
};

struct DetDrawSpecial {
    u8 pad_pad0[0x4];
    u8 pad0[0x8];
    u8 fe; // 0x0e
    u8 pad_padf[0x6];
    u8 padf;
};

// The flag byte at DETONATOR_s +0x29: bit 1 holds the last draw result.
struct DetDrawFlags {
    u8 b0 : 1;
    u8 drawn : 1;
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

struct Unk5d5f70P {
    u8 pad00[0x1ff0 - 0x0];
    NUVEC pos;
    u8 pad1ffc[0x212c - 0x1ffc];
    f32 f1dc;
};

struct Unk5d5f70Obj {
    char pad0[0x2c];
    u16 angle;
    char pad2e[6];
    Unk5d5f70P *p;
    i32 FUN_0087b7e0();
};

extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask, i32 unk);

i32 Unk5d5f70Obj::FUN_0087b7e0() {
    NUVEC b;
    NUVEC a;
    i32 z = 0;
    a = p->pos;
    b.x = b.y = 0.0f;
    b.z = p->f1dc + 0.1f;
    NuVecRotateY(&b, &b, angle);
    if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, z, z, 0xffff)) {
        z = 1;
    }
    IgnoreWallSplines = 0;
    return z;
}

struct DetDrawOwner {
    u8 pad00[0x18c0 - 0x0];
    f32 f126c;
    u8 pad18c4[0x1a3c - 0x18c4];
    u32 flags_130c; // 0x130c
};

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *m);

void FUN_0087b870() {
    if (Detonator != 0) {
        DETONATOR_s *d = Detonator->detonators;
        f32 mtx[16];
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            d->flags &= 0xfd;
            if ((d->flags & 1) && d->pad28 <= Detonator->bomb_count) {
                if ((i16)Detonator->bombs[d->pad28].u0a >= 0) {
                    NuMtxSetRotationY((numtx_s *)mtx, *(u16 *)((u8 *)d + 0x2c));
                    NuMtxRotateZ((numtx_s *)mtx, *(u16 *)((u8 *)d + 0x2e));
                    NuMtxRotateX((numtx_s *)mtx, *(u16 *)((u8 *)d + 0x2a));
                    NuMtxTranslate((numtx_s *)mtx, (nuvec_s *)d);
                    NuSpecialDrawAt((nuhspecial_s *)(&((DetDrawWorld *)WORLD)->specials[(i16)Detonator->bombs[d->pad28].u0a]),
                                    (numtx_s *)mtx);
                    NuMtxPreTranslate((numtx_s *)mtx, (nuvec_s *)&Detonator->bombs[d->pad28].v10);
                }
                if (GameTimer.update_count % 6 < 3 &&
                    (d->timer >= Detonator->bombs[d->pad28].f00 ||
                     (d->owner != 0 && *((u8 *)d->owner + 0x6e) == 0 && ((DetDrawOwner *)d->owner)->f126c >= g_unk00960f94))) {
                    u16 l = Detonator->bombs[d->pad28].light;
                    if (l != 0xffff) {
                        if (((DetDrawWorld *)WORLD)->specials[(i16)l].fe != 0) {
                            u8 c = NuSpecialDrawAt((nuhspecial_s *)(&((DetDrawWorld *)WORLD)->specials[(i16)l]), (numtx_s *)mtx);
                            ((DetDrawFlags *)&d->flags)->drawn = c;
                            i16 sfx = Detonator->bombs[d->pad28].u22;
                            if (sfx >= 0) {
                                GameAudio_PlaySfx(sfx, (nuvec_s *)d, 0, 0);
                            }
                            if (d->owner != 0) {
                                ((DetDrawOwner *)d->owner)->flags_130c |= 0x100000;
                            }
                        }
                    }
                } else {
                    u16 l = Detonator->bombs[d->pad28].u0e;
                    if (l != 0xffff) {
                        if (((DetDrawWorld *)WORLD)->specials[(i16)l].fe != 0) {
                            u8 c = NuSpecialDrawAt((nuhspecial_s *)(&((DetDrawWorld *)WORLD)->specials[(i16)l]), (numtx_s *)mtx);
                            ((DetDrawFlags *)&d->flags)->drawn = c;
                        }
                    }
                }
            }
        }
    }
}

struct nuvec_s;
struct WORLDINFO_s;
