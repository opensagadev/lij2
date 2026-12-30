// from lb1 gameapi/area_unk.cpp

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <stdio.h>
#include "../batman/leveldata_unk.h"
#include "timer_unk.h"
#include <string.h>
static i32 g_unk00ed1278 = 30;

i32 qrand(void);

extern nuvec_s v010;
extern i16 temp_zrot;
extern u16 temp_xrot;
extern f32 AreaPickupScale;
extern f32 AreaPickupGravity;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

void MakePartVector(nuvec_s *out, nuvec_s *normal, f32 scale) {
    if (normal != 0) {
        i32 spread;
        u16 z_random;
        u16 x_random;
        FindAnglesZX(normal, 0, 0);
        *out = v010;
        spread = g_unk00ed1278 * 2 + 1;
        z_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((g_unk00ed1278 << 16) / 360));
        x_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((g_unk00ed1278 << 16) / 360));
        NuVecRotateZ(out, out, (u16)(z_random + temp_zrot));
        NuVecRotateX(out, out, (u16)(x_random + temp_xrot));
        NuVecScale(out, out, scale);
    } else {
        f64 random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        out->x = (f32)(random + random - 1.0);
        if (AreaPickupGravity == 0.0f) {
            out->y = 0.0f;
        } else {
            out->y = (f64)qrand() * (1.0f / 65535.0f) + 1.0;
        }
        random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        out->z = (f32)(random + random - 1.0);
        NuVecScale(out, out, AreaPickupScale);
    }
}

static f32 NuCosApprox(i32 angle);

struct PART_s {
    u8 pad00[0x100 - 0x0];
    f32 f100;
    u8 pad104[0x22e - 0x104];
    u8 b21a;
    u8 pad22f[0x230 - 0x22f];
    f32 f22c;
};

struct nupad_s;

struct AreaCharInfoView {
    u8 pad000[0x13c];
    u32 flags13c; // 0x13c
    u8 pad140[0x236 - 0x140];
    i8 b236; // 0x236
};

struct AreaCharDataView {
    u8 pad00[4];
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 8];
    AreaCharInfoView *p24; // 0x24
};

struct AreaPadView {
    nupad_s *pad0;
};

struct AreaDeflectView {
    u8 pad00[0x14];
    u8 b14; // 0x14
};

struct GameObject_s { // size 0x1648
    u8 pad000[0x54];
    AreaCharDataView *p54; // 0x54
    u8 pad058[0x80 - 0x58];
    nuvec_s v80; // 0x80
    u8 pad08c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[4];
    unsigned __int64 collide_mask; // 0x1e8
    u8 pad1f0[8];
    u32 flags1f8; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc
        u8 b1fc;
    };

    f32 f200; // 0x200
    u8 pad204[4];
    f32 f208; // 0x208
    u8 pad20c[0x24c - 0x20c];
    char b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 b257; // 0x257
    u8 pad258[0x9db - 0x258];
    i8 b9db; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    AreaPadView *p112c; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    AreaDeflectView *p1144; // 0x1144
    u8 pad1148[0x11cc - 0x1148];
    f32 f11cc; // 0x11cc
    u8 pad11d0[0x1321 - 0x11d0];
    u8 shield_hitpoints; // 0x1321
    u8 pad1322[0x140c - 0x1322];
    u32 flags140c; // 0x140c
    u32 flags1410; // 0x1410
    u8 pad1414[0x142c - 0x1414];
    u32 invulnerable_except; // 0x142c
    u8 pad1430[0x1534 - 0x1430];
    f32 f1534; // 0x1534
    u8 pad1538[0x154c - 0x1538];
    f32 flicker_time; // 0x154c
    u8 pad1550[0x15c7 - 0x1550];
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x1648 - 0x15c8];
};

struct WORLDINFO_s {
    u8 pad0[0x80];
    char config_file[0x84]; // 0x80
    variptr_u giz_buffer;   // 0x104
    variptr_u giz_end;      // 0x108
    u8 pad10c[0x12c - 0x10c];
    LEVELDATA *current_level; // 0x12c
    u8 pad130[0x13c - 0x130];
    void *part_debris_sys; // 0x13c
    void *current_gscn;    // 0x140
    u8 pad144[0x2adc - 0x144];
    i32 page_pp;   // 0x2adc
    i32 page_part; // 0x2ae0
};

extern i32 part_debris_count;

struct BoltTypeKw_s;

struct BTWorld_s;

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);

extern WORLDINFO_s *WORLD;

i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

// from saga-pc legoapi/parts.c
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position) {
    i32 effect;

    if (sys == NULL || index < 0 || index >= part_debris_count) {
        return;
    }
    effect = sys->entries[index].id;
    if (effect == -1) {
        return;
    }
    AddFiniteShotPART(effect, position, 1);
}

void PartStop_Flickerer(PART_s *part) {
    part->f100 = 5.0f;
    if ((part->b21a & 1) != 0) {
        part->f100 = 2.5f;
    } else if ((part->b21a & 2) != 0) {
        part->f100 = 10.0f;
    }
}

extern i32 MAXPARTS;

struct Part8380 {
    u8 pad00[0x30 - 0x0];
    nuvec_s position;
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity;
    u8 pad8c[0xd4 - 0x8c];
    void *owner;
    u8 padd8[0x11c - 0xd8];
    u32 flags10c;
    u8 pad120[0x15c - 0x120];
    u8 flags148;
    u8 pad15d[0x160 - 0x15d];
    char special150[0x250 - 0x150];
    u8 pad_end[0x20];
};

extern PART_s *Part;

i32 PartDraw_Flickerer(PART_s *part) {
    i32 result = 1;
    if (part->f100 > 0.0f && GameTimer.update_count % 6 >= 3) {
        u8 b = part->b21a;
        if (b & 0x8) {
            if (((Part8380 *)part)->flags148 & 2) {
                result = 0;
            }
        } else {
            f32 limit = 2.0f;
            if (b & 1) {
                limit = 1.0f;
            } else if (b & 2) {
                limit = 4.0f;
            }
            if (part->f100 < limit) {
                result = 0;
            }
        }
    }
    return result;
}

i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center, f32 radius_squared, f32 *distance_squared);

Part8380 *FUN_008fa330(void *owner, nuvec_s *position, f32 radius, u32 flags, f32 range) {
    f32 radius_squared = radius * radius;
    Part8380 *nearest = 0;
    Part8380 *part = (Part8380 *)Part;
    f32 nearest_distance = range > 0.0f ? range : 100.0f;
    f32 distance;
    i32 i;
    for (i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->flags148 & 1) == 0 || part->owner == owner || (part->flags10c & flags) != flags) {
            continue;
        }
        if (range > 0.0f) {
            distance = NuVecDistSqr(&part->position, position, 0);
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest = part;
            }
        } else {
            f32 speed = NuVecMag(&part->velocity);
            if (speed != 0.0f) {
                nuvec_s direction;
                f32 reciprocal = 1.0f / speed;
                f32 half_speed;
                f32 limit;
                NuVecScale(&direction, &part->velocity, reciprocal);
                half_speed = speed * 0.5;
                distance = NuVecDistSqr(&part->position, position, 0);
                limit = half_speed * half_speed;
                if (distance < limit && LineIntersectSphere(&part->position, &direction, position, radius_squared, 0)) {
                    nearest_distance = distance;
                    nearest = part;
                }
            }
        }
    }
    return nearest;
}

extern nuvec_s v001;

struct BoltTypeTargetView {
    u8 pad0[0x58];
    u64 flags58; // 0x58
    u8 pad60[4];
    f32 near_dist;  // 0x64
    f32 mid_dist;   // 0x68
    u16 near_angle; // 0x6c
    u16 mid_angle;  // 0x6e
    u16 far_angle;  // 0x70
};

struct TargeterView {
    u8 pad00[0x1758 - 0x0];
    Part8380 *collision_target; // 0x1150
};

// from lij1 gameapi/area_unk.cpp
#include <xmmintrin.h>
struct nuhspecial_s;
struct nuhspecial_s;
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern i32 MAXPARTS;

struct Part8380Lij1 {
    u8 pad00[0x15c];
    u8 flags148; // 0x15c
    u8 pad15d[0x3];
    char special150[0x250 - 0x150]; // 0x160
    u8 pad260[0x20];
};

extern struct PART_s *Part;

unsigned char *FUN_008fa660(nuhspecial_s *special) {
    if (special == 0) {
        return (unsigned char *)(0);
    }
    Part8380Lij1 *p = (*(Part8380Lij1 **)&Part);
    for (i32 i = 0; i < MAXPARTS; i++, p++) {
        if ((p->flags148 & 1) && NuSpecialCompare((nuhspecial_s *)p->special150, special) != 0) {
            return (unsigned char *)(p);
        }
    }
    return (unsigned char *)(0);
}

// from lb1 gameapi/unk_005f7790.cpp
#include <stddef.h>
struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

float NuVecMag(struct nuvec_s *);
typedef f32 (*NuVecMag_fn)(NUVECLb1 *v);

static f32 NuSinApproxLb1(i32 angle) {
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

struct PART_sLb1 {
    u8 pad00[0x25c];

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    };
};

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVECLb1 *out, NUVECLb1 *a, NUVECLb1 *b);
float NuVecMagSqr(struct nuvec_s *);
typedef float (*NuVecMagSqr_fn)(NUVECLb1 *v);
extern f32 g_unk00ed1274;
extern f32 brickimpactwait;
static f32 NuSinApproxLb1(i32 angle);
extern struct nuvec_s g_unk00f08050;
void KillPart(struct PART_s *, int);
typedef void (*KillPart_fn)(PART_sLb1 *part, i32 reason);
void GameAudio_PlaySfxAndSetVolume(int, struct nuvec_s *, float);
typedef void (*GameAudio_PlaySfxAndSetVolume_fn)(i32 sfx, nuvec_sLb1 *position, f32 volume);

void PartImpact_Brick(struct PART_s *part_) {
    PART_sLb1 *part = (PART_sLb1 *)part_;
    f32 t = ((NuVecMagSqr_fn)NuVecMagSqr)(&(*(nuvec_sLb1 *)&g_unk00f08050));
    nuvec_sLb1 *v80;
    if (t > 0.0f) {
        part->f22c = part->f22c + 1.0;
        if (g_unk00ed1274 < part->f22c) {
            ((KillPart_fn)KillPart)(part, 0);
        }
    }
    v80 = (nuvec_sLb1 *)((char *)part + 0x80);
    if (((NuVecMagSqr_fn)NuVecMagSqr)(v80) < t) {
        ((NuVecAdd_fn)NuVecAdd)(v80, &(*(nuvec_sLb1 *)&g_unk00f08050), v80);
    }
    if (brickimpactwait <= 0.0f) {
        f32 m = ((NuVecMag_fn)NuVecMag)(v80);
        if (m > 0.0f) {
            if (m > 1.0f) {
                m = 1.0f;
            }
            ((GameAudio_PlaySfxAndSetVolume_fn)GameAudio_PlaySfxAndSetVolume)(0x52, (nuvec_sLb1 *)((char *)part + 0x30),
                                                                              NuSinApproxLb1(0x4000 - (i32)((1.0f - m) * -16384.0)));
            brickimpactwait = 0.1f;
        }
    }
}

Part8380 *FUN_008fafb0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                       i32 bolt_id) {
    TargeterView *object = (TargeterView *)object_;
    Part8380 *previous = 0;
    nuvec_s aim = *direction;
    nuvec_s delta;
    nuvec_s minimum;
    nuvec_s maximum;
    BoltTypeTargetView *bolt = (BoltTypeTargetView *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
    Part8380 *part = (Part8380 *)Part;
    Part8380 *best = 0;
    f32 nearest_distance = range_squared;
    f32 distance;
    f32 dot;
    u16 angle;
    i32 i;
    minimum.x = position->x - radius;
    minimum.z = position->z - radius;
    maximum.x = position->x + radius;
    maximum.z = position->z + radius;
    if (directional != 0) {
        aim = *direction;
        if ((bolt->flags58 & 0x20000) != 0) {
            aim.y = 0.0f;
            NuVecNorm(&aim, &aim);
        }
    }
    for (i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->flags148 & 1) == 0 || ((part->flags10c & 0x8000000) == 0 && (part->flags10c & 0xa) != 0xa)) {
            continue;
        }
        if (part->position.x < minimum.x || part->position.x > maximum.x || part->position.z < minimum.z || part->position.z > maximum.z) {
            continue;
        }
        distance = NuVecDistSqr(&part->position, position, &delta);
        if (!(distance < range_squared)) {
            continue;
        }
        if (directional == 0) {
            NuVecRotateY(&aim, &v001, NuAtan2D(part->position.x - position->x, part->position.z - position->z));
        }
        if ((bolt->flags58 & 0x20000) != 0) {
            delta.y = 0.0f;
        }
        NuVecNorm(&delta, &delta);
        dot = NuVecDot(&delta, &aim);
        if (distance < bolt->near_dist && directional != 0) {
            angle = bolt->near_angle;
        } else if (bolt->mid_dist > distance) {
            angle = bolt->mid_angle;
        } else {
            angle = bolt->far_angle;
        }
        if (!(dot > NuCosApprox(angle)) || !(distance < nearest_distance)) {
            continue;
        }
        if (part == object->collision_target) {
            previous = part;
        } else {
            nearest_distance = distance;
            best = part;
        }
    }
    if (best == 0 && previous != 0) {
        best = previous;
    }
    return best;
}

extern WORLDINFO_s *WORLD;
