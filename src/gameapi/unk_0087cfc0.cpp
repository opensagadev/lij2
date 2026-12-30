// from lb1 gameapi/unk_005d5590.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>

static f32 FUN_0087cf10(i32 angle) {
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

struct nuvec_s;
struct numtx_s;
extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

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

void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 angle);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
float NuVecDot(NUVEC *a, NUVEC *b);
float NuVecMagSqr(NUVEC *v);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
i32 FUN_0087cdd0(f32 dx, f32 dy);
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct GameObject_s;

typedef struct DETONATOR_s {
    nuvec_s pos; // 0x0
    u8 pad0c[0x18];
    GameObject_s *owner; // 0x24
    u8 pad28;
    u8 flags; // 0x29
    u8 pad2a[0x6];
    f32 timer;               // 0x30
    GameObject_s *character; // 0x34
    void *node;              // 0x38
    u8 pad3c[0x24];
} DETONATOR_s;

typedef struct DETONATORTYPE_s {
    f32 f00; // 0x0
    f32 f04; // 0x4
    i16 u08; // 0x8
    u8 pad0a[0x16];
    i16 u20; // 0x20
    u8 pad22[0x2];
    i16 u24; // 0x24
    u8 pad26[0x2];
    i16 u28; // 0x28
    i16 u2a; // 0x2a
    u8 pad2c[0x14];
} DETONATORTYPE;

typedef struct DETONATORSYS_s {
    DETONATOR_s *detonators; // 0x0
    DETONATORTYPE bombs[3];  // 0x4
    u8 padc4[0x80];
    u8 count;      // 0x144
    u8 bomb_count; // 0x145
    u8 pad146[0xe];
} DETONATORSYS_s;

typedef struct numtx_s NUMTX;
extern f32 default_path_heighttol;

struct nugspline_s {
    u8 pad00[0x8];
    struct nuvec_s *pts; // 0x8
};

struct SPLINEPOS_s {
    // size 0x20
    struct nugspline_s *spline;
    u8 pad04[0xc];
    nuvec_s position; // 0x10
    u8 pad1c[0x4];
};

struct GameObject_s {
    u8 pad00[0x12];
    nuvec_s position; // 0x12
    u8 pad1e[0x2e];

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

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x8];
    char b257; // 0x6e
    u8 pad6f[0x1f];
    u16 facing_angle;          // 0x8e
    u16 movement_facing_angle; // 0x90
    u8 pad92[0x7b6];
    i16 context_animation; // 0x848
    u8 pad84a[0x8];
    char character_context; // 0x852
    u8 pad853[0x106d];
    f32 f126c; // 0x18c0
    u8 pad18c4[0x43c];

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

    u8 pad1d04[0x3c];
    nuvec_s target_velocity; // 0x1d40
    u8 pad1d4c[0x176];
    u16 previous_movement_angle; // 0x1ec2
    u8 pad1ec4[0x78];
    nuvec_s saved_position; // 0x1f3c
    f32 f1614;              // 0x1f48
    u8 pad1f4c[0x76];
    i16 animation_index; // 0x1fc2
    u8 pad1fc4[0x10];
    nuvec_s velocity; // 0x1fd4
    u8 pad1fe0[0xc];
    nuvec_s collision_position; // 0x1fec
    nuvec_s start_position;     // 0x1ff8
    u8 pad2004[0x14];
    f32 collision_height; // 0x2018
    u8 pad201c[0x10c];
    f32 radius; // 0x2128
};

extern f32 g_unk00ecb650;
extern f32 g_unk00ecb654;
extern f32 g_unk00ecb658;
static f32 FUN_0087cf10(i32 angle);
extern f32 g_unk00ecb64c;
extern DETONATORSYS_s *Detonator;
extern i32 lb1_var_00960ecc;
extern nuvec_s v001;

void lb1_fn_NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct DETWORLD_s {
    u8 pad00[0x5284];
};

void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *det, i32 clear_char);

struct Unk5d6000Node {
    NUVEC pos; // 0x0
    f32 f0c;   // 0xc
    f32 f10;   // 0x10
    f32 f14;   // 0x14
    u8 pad18[0x1b];
    u8 c33; // 0x33
    u8 c34; // 0x34
    u8 c35; // 0x35
    u8 c36; // 0x36
    u8 pad37;
};

struct Unk5d6000Spl {
    u8 pad00[0x8];
    NUVEC *pts; // 0x8
};

struct Unk5d6000Det {
    NUVEC pos;           // 0x0
    NUVEC pos2;          // 0xc
    NUVEC screen;        // 0x18
    GameObject_s *owner; // 0x24
    u8 type;             // 0x28

    union {
        u8 flags; // 0x29

        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1;
        };
    };

    u16 ax;                  // 0x2a
    u16 ay;                  // 0x2c
    u16 az;                  // 0x2e
    f32 timer;               // 0x30
    GameObject_s *character; // 0x34
    Unk5d6000Node *node;     // 0x38
    Unk5d6000Spl *spline;    // 0x3c
    i16 seg;                 // 0x40
    u8 pad42;
    u8 f43;  // 0x43
    f32 f44; // 0x44
    u8 pad48[0x4];
    NUVEC target; // 0x4c
    f32 f58;      // 0x58
    u8 pad5c[0x4];
};

struct SPLINEPOS_s;

void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline, f32 distance, i32 looping);

f32 FUN_008eec60(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c, f32 *d, f32 *e);

struct GravityLevel;
extern GravityLevel *lb1_var_009ca80c;

struct DetDrawWorld {
    u8 pad00[0x12c];
    i32 f12c; // 0x12c
    u8 pad130[0x29d8];
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

static void FUN_0087cfc0(Unk5d6000Det *d, void *hit) {
    if (d->character != 0) {
        f32 dist = 0.0f;
        d->spline = (Unk5d6000Spl *)hit;
        FUN_008eec60(hit, (nuvec_s *)d, 0, 0, 0, 0, &d->f58, &dist);
        d->b3 = d->f58 >= 0.5f ? 1 : 0;
        if (((DetDrawWorld *)WORLD)->f12c == (i32)lb1_var_009ca80c && (d->flags & 8)) {
            d->spline = 0;
            return;
        }
        {
            NUVEC dir;
            InitSplinePosition((SPLINEPOS_s *)&d->spline, (nugspline_s *)d->spline, d->f58 * dist, 0);
            d->character->flags1418 |= 0x10000;
            d->flags |= 0x14;
            NuVecSub(&dir, &d->target, &d->character->collision_position);
            d->ay = (u16)FUN_0087cdd0(dir.x, dir.z);
        }
    }
}

struct Unk5d5f70P {
    u8 pad00[0x1ff0];
    NUVEC pos; // 0x1ff0
};

struct Unk5d5f70Obj {
    u8 pad00[0x2c];
    u16 angle; // 0x2c
    u8 pad2e[0x6];
    Unk5d5f70P *p; // 0x34
    i32 FUN_0087b7e0();
};

void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
void FUN_007c4ba0(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate);
extern "C" void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);

void GameAntinode_FindGridPosition(void *world, nuvec_s *node, f32 a, f32 b, u8 *c, u8 *d, u8 *e, u8 *f);

extern "C" void PushAway(NUVEC *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g, i32 h);

struct Unk5dec50Obj *FindNearestGizmoBlowUpRadius(struct Unk5dec50World *world, f32 *pos, f32 radius);

void Hint_SetComplete(i32 id);
extern f32 FRAMETIME;
extern f32 g_unk009ca98c;
extern i32 g_unk01060618;

void *FUN_008eef10(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt, i32 mode, void **outEntry);

struct Unk5dec50Hit {
    u8 pad00[0xa4];
    u8 fa4; // 0xa4
};

void FUN_0087d0b0(void *world) {
    if (Detonator != 0) {
        NUVEC v;
        Unk5d6000Det *d = (Unk5d6000Det *)Detonator->detonators;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if (d->flags & 1) {
                if (d->type > Detonator->bomb_count) {
                    continue;
                }
                d->timer = FRAMETIME + d->timer;
                lb1_fn_NuCameraTransformScreenClip((nuvec_s *)&d->screen, (nuvec_s *)&d->pos2, 1, 0);
                if (d->timer >= Detonator->bombs[d->type].f00 + (f64)0.7f) {
                    Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)d, 0);
                } else {
                    i16 sfx;
                    u16 flags;
                    if (d->timer >= Detonator->bombs[d->type].f00 ||
                        (d->owner != 0 && (u8)d->owner->b257 == 0 && d->owner->f126c >= g_unk00ecb64c)) {
                        sfx = Detonator->bombs[d->type].u24;
                        if (sfx >= 0) {
                            GameAudio_PlaySfx(sfx, (nuvec_s *)d, 0, 0);
                        }
                    } else {
                        sfx = Detonator->bombs[d->type].u20;
                        if (sfx >= 0) {
                            GameAudio_PlaySfx(sfx, (nuvec_s *)d, 0, 0);
                        }
                    }
                    flags = Detonator->bombs[d->type].u08;
                    if ((flags & 1) && d->character != 0) {
                        if (flags & 2) {
                            i16 moved = 0;
                            if (flags & 8) {
                                void *hit;
                                f32 dist;
                                if (d->spline == 0) {
                                    if (!(d->flags & 0x10)) {
                                        hit = FUN_008eef10((char *)world, (nuvec_s *)&d->character->collision_position, &dist,
                                                           (nuvec_s *)&v, g_unk01060618, 0);
                                        if (hit != 0 && dist < g_unk00ecb658) {
                                            NuVecSub(&v, &v, &d->character->collision_position);
                                            if (NuVecDot(&d->character->velocity, &v) > 0.0f) {
                                                FUN_0087cfc0(d, hit);
                                            }
                                        }
                                    }
                                }
                                if (d->spline != 0) {
                                    MoveSplinePosition((SPLINEPOS_s *)&d->spline, (d->flags & 8) ? -FRAMETIME : FRAMETIME);
                                    if (!(d->flags & 4)) {
                                        i32 cur;
                                        i32 next;
                                        d->character->collision_position = d->target;
                                        d->character->position = d->character->collision_position;
                                        d->character->position.y = d->character->position.y - d->character->collision_height;
                                        cur = d->seg;
                                        if (d->flags & 8) {
                                            if (cur > 1) {
                                                next = d->seg - 1;
                                            } else {
                                                cur = 1;
                                                next = 0;
                                            }
                                        } else {
                                            next = cur + 1;
                                        }
                                        NuVecSub(&v, &d->spline->pts[next], &d->spline->pts[cur]);
                                        d->ay = (u16)FUN_0087cdd0(v.x, v.z);
                                        if (d->f43 != 0 || ((d->flags & 8) && d->f44 <= 0.0f)) {
                                            d->spline = 0;
                                            d->character->flags1418 &= 0xfffeffff;
                                            d->character->character_context = 0xff;
                                        }
                                    }
                                    if (d->flags & 4) {
                                        FUN_007c4ba0(&d->character->collision_position, &d->character->collision_position, &d->target,
                                                     3.0f);
                                        d->character->position = d->character->collision_position;
                                        d->character->position.y = d->character->position.y - d->character->collision_height;
                                        NuVecSub(&v, &d->target, &d->character->collision_position);
                                        d->ay = (u16)FUN_0087cdd0(v.x, v.z);
                                        if (NuVecMagSqr(&v) < 0.2f * 0.2f) {
                                            d->flags &= 0xfb;
                                        }
                                    }
                                    d->character->movement_angle = d->ay;
                                    NUVEC *velocity = &d->character->velocity;
                                    velocity->x = velocity->y = velocity->z = 0.0f;
                                    moved = 1;
                                }
                            }
                            if (d->spline == 0) {
                                v.x = v.y = 0.0f;
                                v.z = Detonator->bombs[d->type].f04;
                                NuVecRotateY(&v, &v, d->ay);
                                if ((u8)d->character->character_context == 0xff) {
                                    d->character->velocity.x = v.x;
                                    d->character->velocity.z = v.z;
                                } else {
                                    d->ay = d->character->movement_angle;
                                }
                                if (((Unk5d5f70Obj *)d)->FUN_0087b7e0() != 0) {
                                    NUVEC n;
                                    if (NewRayCastGetImpactTerrainType() == 1) {
                                        Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)d, 0);
                                        continue;
                                    }
                                    moved = 1;
                                    NewRayCastGetImpactNormal(&n);
                                    FullReflect(&n, &d->character->velocity, &d->character->velocity);
                                    if (d->character->velocity.y > 2.0f) {
                                        d->character->velocity.y = 2.0f;
                                    }
                                }
                                d->ay = (u16)FUN_0087cdd0(d->character->velocity.x, d->character->velocity.z);
                                d->character->facing_angle = d->ay;
                                d->character->previous_movement_angle = d->character->facing_angle;
                            }
                            if (moved != 0) {
                                Unk5dec50Hit *h = (Unk5dec50Hit *)FindNearestGizmoBlowUpRadius((struct Unk5dec50World *)world,
                                                                                               (f32 *)&d->character->collision_position,
                                                                                               (d->character->radius + (f64)0.1f));
                                if (h != 0 && (h->fa4 & 2)) {
                                    Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)d, 0);
                                    Hint_SetComplete(lb1_var_00960ecc);
                                    continue;
                                }
                            }
                            d->character->saved_position = d->character->position;
                            d->character->start_position = d->character->saved_position;
                            d->character->movement_facing_angle = d->ay;
                            d->character->movement_angle = d->character->movement_facing_angle;
                            d->character->target_velocity = d->character->velocity;
                            d->character->f1614 = 0.0f;
                            d->pos = d->character->position;
                            d->pos2 = d->character->position;
                            d->pos2.y = d->pos2.y + (f64)0.0775f;
                        }
                        if ((u8)d->character->character_context == 0xff) {
                            d->character->context_animation = Detonator->bombs[d->type].u2a;
                            d->character->animation_index = (u16)d->character->context_animation;
                        }
                    } else {
                        if (d->character != 0) {
                            f32 y = GameShadow((GameObject_s *)d->character, &d->character->position, g_unk009ca98c, 0);
                            d->character->position.y = y;
                            d->pos.y = y;
                            d->pos2.x = d->pos2.z = 0.0f;
                            d->pos2.y = 0.0775f;
                            NuVecRotateZ(&d->pos2, &d->pos2, d->az);
                            NuVecRotateX(&d->pos2, &d->pos2, d->ax);
                            NuVecAdd(&d->pos2, &d->pos2, &d->pos);
                        } else {
                            d->pos.y = GameShadow(0, &d->pos, g_unk009ca98c, 0);
                            d->pos2.x = d->pos2.z = 0.0f;
                            d->pos2.y = 0.0775f;
                            NuVecRotateZ(&d->pos2, &d->pos2, d->az);
                            NuVecRotateX(&d->pos2, &d->pos2, d->ax);
                            NuVecAdd(&d->pos2, &d->pos2, &d->pos);
                        }
                    }
                    if (d->node != 0) {
                        if (d->timer >= Detonator->bombs[d->type].f00 ||
                            (d->owner != 0 && (u8)d->owner->b257 == 0 && d->owner->f126c >= g_unk00ecb64c)) {
                            d->node->f0c = g_unk00ecb650;
                        } else {
                            d->node->f0c = 0.08f;
                        }
                        d->node->pos = d->pos2;
                        d->node->f10 = d->pos2.y - default_path_heighttol;
                        d->node->f14 = d->pos2.y + default_path_heighttol;
                        GameAntinode_FindGridPosition(world, (nuvec_s *)d->node, d->node->f0c, d->node->f0c, &d->node->c33, &d->node->c34,
                                                      &d->node->c35, &d->node->c36);
                        if (Detonator->bombs[d->type].u08 & 2) {
                            d->node->pos = d->pos2;
                            GameAntinode_FindGridPosition(world, (nuvec_s *)d->node, d->node->f0c, d->node->f0c, &d->node->c33,
                                                          &d->node->c34, &d->node->c35, &d->node->c36);
                        }
                    }
                }
            }
            if ((d->flags & 1) && Detonator->bombs[d->type].u28 == -1) {
                PushAway(&d->pos2, 0.0775f, 0, 0, 0, 0, 0, (d->timer < 0.5f ? d->timer + d->timer : 1.0f) * 2.0f, 5);
            }
        }
    }
}

struct Unk5d6ac0Obj {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
    u8 pad0c[0x20];
    u16 angle; // 0x2c
    u8 pad2e[0x6];
    Unk5d5f70P *p; // 0x34
};

struct GIZMOBLOWUP_s;

GIZMOBLOWUP_s *lb1_fn_005dda90(f32 *pos, f32 *dir, f32 radius, i32 angle, i32 xz, u32 require, u32 exclude);

void FUN_0087d9e0(void *world, Unk5d6ac0Obj *obj) {
    NUVEC dir;
    NUVEC pt;
    NUVEC d;
    f32 dist;
    NuVecRotateY(&dir, &v001, obj->angle);
    if (FUN_008eef10((char *)world, (nuvec_s *)&obj->p->pos, &dist, (nuvec_s *)&pt, g_unk01060618, 0) != 0 && dist < g_unk00ecb654) {
        f64 dot;
        NuVecSub(&d, &pt, (NUVEC *)obj);
        NuVecNorm(&d, &d);
        dot = NuVecDot(&d, &dir);
        if (dot > FUN_0087cf10(0x4e38)) {
            obj->angle = (u16)FUN_0087cdd0(pt.x - obj->x, pt.z - obj->z);
            return;
        }
    }
    {
        f32 *b = (f32 *)lb1_fn_005dda90((f32 *)obj, (f32 *)&dir, 8.0f, 0xe38, 0, 2, 0);
        if (b != 0) {
            obj->angle = (u16)FUN_0087cdd0(b[0x58 / 4] - obj->x, b[0x60 / 4] - obj->z);
        }
    }
}

struct nugspline_s;
