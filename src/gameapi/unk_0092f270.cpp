// from lb1 gameapi/gizturret_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct GAMEANIMSET_s;
struct nugscn_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

struct GameObject_s {
    u8 pad00[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x190];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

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

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad484[0x560];

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    u8 pad9e8[0x924];

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1314[0xf8];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    u8 pad141c[0x22c];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

extern "C" f32 FUN_0092e990(f32 f);

static f32 FUN_0092ed80(i32 angle) {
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
    return FUN_0092ed80(angle + 0x4000);
}

float NuVecDot(NUVEC *a, NUVEC *b);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
void NuMtxInv(NUMTX *m, NUMTX *m0);
void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
typedef struct numtx_s NUMTX;

extern i32 lb1_var_00967a1c;
struct GAMEANIMSET_s;
static f32 FUN_0092ed80(i32 angle);
static f32 NuCosApprox(i32 angle);
struct GameObject_s;
struct nuhspecial_s;

struct TurretResetWorld {
    u8 pad00[0x140];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x2820];
    i32 f2964; // 0x2964
};

struct TurretResetObjData {
    u8 pad00;
    u8 kind;  // 0x1
    i16 plat; // 0x2
};

struct TurretResetObj {
    u8 pad00[0x4];
    TurretResetObj *next; // 0x4
    int special[3];       // 0x8
    u8 pad14[0x4];
    TurretResetObjData *data; // 0x28
};

struct TurretResetSet {
    u8 pad00[0x1c];
    TurretResetObj *objects; // 0x1c
};

struct TurretResetView {
    u8 pad00[0x3c];
    nuvec_s position; // 0x3c
    u8 pad48[0x6];
    u16 flags13a; // 0x4e
    u8 pad50[0x38];
    TurretResetSet *set;   // 0x88
    TurretResetObj *obj1c; // 0x8c
    TurretResetObj *obj20; // 0x90
    nuvec_s v30;           // 0x94
    nuvec_s v3c;           // 0xa0
    u8 padac[0x5c];
    u8 mtx[0x40]; // 0x108
    u8 pad148[0x8];
    f32 fec; // 0x150
    f32 ff0; // 0x154
    u8 pad158[0x14];
    u32 flags108; // 0x16c
    u8 pad170[0x2];
    i16 s10e; // 0x172
    u8 pad174[0x1c];
    u8 b12e; // 0x190
    u8 b12f; // 0x191
    u8 pad192[0x2];
    u8 fired; // 0x194
    u8 pad195[0x3];
};

i32 lb1_fn_NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialGetInstanceix(nuhspecial_s *sp);
extern "C" i32 FindPlatInst(i32 instance);

short NuPortalWhichRoom(struct NUGSCN_s *, struct nuvec_s *);
typedef i16 (*NuPortalWhichRoom_fn)(nugscn_s *scene, nuvec_s *pos);

int FUN_00913010(struct GameAnimSetIndy *, struct nuvec_s *, int, int, int, int);
typedef i32 (*FUN_00913010_fn)(GAMEANIMSET_s *set, nuvec_s *position, i32 a, i32 b, i32 c);

void FUN_00912bd0(struct GameAnimSetIndy *);
typedef void (*FUN_00912bd0_fn)(GAMEANIMSET_s *set);

numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

void GizTurret_ResetState(TurretResetView *t, TurretResetWorld *world) {
    TurretResetObj *object;
    TurretResetObjData *data;
    numtx_s *primary;
    numtx_s *secondary;

    t->flags13a |= 3;
    t->b12e = t->b12f;
    t->fired = 0;
    memset(&t->obj1c, 0, 8);
    if (t->set == NULL) {
        return;
    }
    for (object = t->set->objects; object != NULL; object = object->next) {
        data = object->data;
        if (data->kind == 1) {
            t->obj1c = object;
        } else if (data->kind == 2) {
            t->obj20 = object;
        }
        data->plat = -1;
        if (world->f2964 != 0 && lb1_fn_NuSpecialExistsFn((nuhspecial_s *)object->special)) {
            data->plat = (i16)FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)object->special));
            if (data->plat != -1) {
                t->flags13a |= 0x200;
            }
        }
    }
    t->s10e = world->current_gscn != NULL ? ((NuPortalWhichRoom_fn)NuPortalWhichRoom)((nugscn_s *)world->current_gscn, &t->position) : -1;
    if (t->flags108 & 2) {
        t->v30 = t->position;
        ((FUN_00913010_fn)FUN_00913010)((GAMEANIMSET_s *)t->set, &t->v30, 0, 1, 1);
        t->v3c = t->v30;
    }
    if (t->flags108 & 0x800) {
        t->ff0 = t->fec;
        t->v3c = t->v30;
    }
    ((FUN_00912bd0_fn)FUN_00912bd0)((GAMEANIMSET_s *)t->set);
    if (t->obj1c != NULL && lb1_fn_NuSpecialExistsFn((nuhspecial_s *)t->obj1c->special) && t->obj20 != NULL &&
        lb1_fn_NuSpecialExistsFn((nuhspecial_s *)t->obj20->special)) {
        primary = NuSpecialGetMtx((nuhspecial_s *)t->obj1c->special);
        secondary = NuSpecialGetMtx((nuhspecial_s *)t->obj20->special);
        NuMtxInv((numtx_s *)t->mtx, secondary);
        NuMtxMul((numtx_s *)t->mtx, primary, (numtx_s *)t->mtx);
    }
}

char *GizTurret_FindTargetObject(void *unused, char *turret) {
    f32 best = 1e9f;
    nuvec_s v;
    nuvec_s d;
    char *result = 0;
    char *o;
    i32 i;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -1.0f;
    NuVecMtxRotate(&v, &v, (numtx_s *)turret);
    o = (char *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, o += 0x22d0) {
        u32 flags = *(u32 *)(o + 0x4c);
        if ((flags & 1) && (flags & 0x2000) && *(u8 *)(o + 0x6e) == 0 && (*(u8 *)(o + 0x48) & 1) && *(u8 *)(o + 0x218b) != 0) {
            f32 dist2 = NuVecDistSqr((nuvec_s *)(o + 0x1ff0), (nuvec_s *)(turret + 0x30), &d);
            if (dist2 < best) {
                f32 inv = FUN_0092e990(dist2);
                if (inv > 0.0f) {
                    inv = 1.0f / inv;
                } else {
                    inv = 0.0f;
                }
                d.x = d.x * inv;
                d.y = d.y * inv;
                d.z = d.z * inv;
                f32 dot = NuVecDot(&d, &v);
                if (dot > NuCosApprox(lb1_var_00967a1c)) {
                    best = dist2;
                    result = o;
                }
            }
        }
    }
    return result;
}
