// from lb1 batman/thermaldetonators_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <xmmintrin.h>
#include <stddef.h>
struct ANIMPACKET_s;
struct AddPartParams;
struct CHARACTERMODEL_s;
struct nupad_s;
struct ANIMPACKET_s;
struct AddPartParams;
struct CHARACTERMODEL_s;
struct nupad_s;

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

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

struct GameObject_s {
    u8 pad00[0x68];
    nuvec_s velocity; // 0x68
    u8 pad74[0x184];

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

struct PART_s {
    u8 pad00[0x80];
    nuvec_s velocity; // 0x80
    u8 pad8c[0x48];
    GameObject_s *owner; // 0xd4
    u8 padd8[0x10];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x4];
    f32 time_remaining; // 0x100
    u8 pad104[0x58];

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte
    };

    u8 pad160[0x4];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad170[0xf4];
};

void PlaySfx(char *name, nuvec_s *pos);

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
void NuMtxSetTranslation(NUMTX *m, NUVEC *v);
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x0
    u8 pad0c[0x2];
    u8 active; // 0xe
    u8 pad0f;
};

struct WORLDINFO_s {
    u8 pad00[0x34c];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

extern WORLDINFO_s *WORLD;
void KillPart(PART_s *part, i32 unk);
void PartImpact_ThermalDetonator(PART_s *part);
void PartUpdate_ThermalDetonator(PART_s *part);
i32 PartDraw_ThermalDetonator(PART_s *part);
#define TAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
struct GameObject_s;
struct WORLDINFO_s;
void PartKill_ThermalDetonator(PART_s *obj_, i32 arg);

struct TdAddPart {
    u8 pad00[0x8e];
    i32 (*draw_fn)(PART_s *); // 0x8e
    u8 padd2[0x1eb2];
    numtx_s *matrix; // 0x1f84
    u8 pad1f88[0x4];
    nuvec_s *velocity;   // 0x1f8c
    GameObject_s *owner; // 0x1f90
    u8 pad1f94[0x4];
    f32 start_radius; // 0x1f98
    f32 end_radius;   // 0x1f9c
    f32 gravity;      // 0x1fa0
    u8 pad1fa4[0x4];
    nuhspecial_s *special; // 0x1fa8
    u8 pad1fac[0x4];
    u32 flags; // 0x1fb0
    u8 pad1fb4[0xc];
    void (*impact_fn)(PART_s *);    // 0x1fc0
    void (*collide)(PART_s *);      // 0x1fc4
    void (*kill_fn)(PART_s *, i32); // 0x1fc8
    void (*stop_fn)(PART_s *);      // 0x1fcc
    u8 pad1fd0[0x3c];
    f32 time_step; // 0x200c
    u8 pad2010[0x10];
    f32 fade_time; // 0x2020
    u8 pad2024[0x1c];
    u8 flicker; // 0x2040
    u8 pad2041[0x3];
};

extern AddPartParams Default_ADDPART;
extern u32 g_unk00ecb728;
extern f32 FRAMETIME;
void PartStop_Flickerer(PART_s *part);
void FUN_008fa8f0(PART_s *part);
void PartKill_ThermalDetonator(PART_s *part, i32 reason);
struct PART_s;

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *part);

i32 ObjHitObj_Flags(GameObject_s *object);

extern "C" i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c, u32 mask);

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32 c);

void ThermalDetonator_ThrowMom(GameObject_s *object, nuvec_s *velocity) {
    nuvec_s movement;
    nuvec_s origin;
    nuvec_s centre;
    TdAddPart params = (*(TdAddPart *)&Default_ADDPART);
    numtx_s matrix;
    i32 locator;
    PART_s *part;
    if (WORLD->lev_objs[0xd0].active == 0) {
        return;
    }
    locator = TAT(TAT(TAT(object, 0x1fd0, char *), 0x24, char *), 0x219, i8);
    if (locator != -1 && TAT(TAT(object, 0x1fcc, char *), 0x14 + locator * 4, i32) != 0) {
        matrix = *(numtx_s *)((char *)object + 0xb98 + locator * 0x40);
        NuVecNorm((nuvec_s *)&matrix.m00, (nuvec_s *)&matrix.m00);
        NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
        NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
        origin.x = TAT(object, 0x1ff0, f32);
        origin.y = (TAT(object, 0x188, f32) - TAT(object, 0x24, f32)) * 0.75 + TAT(object, 0x24, f32);
        origin.z = TAT(object, 0x1ff8, f32);
        NuVecSub(&movement, (nuvec_s *)&matrix.m30, &origin);
        NewRayCastScaleYMask(&origin, &movement, 0.0f, 1.0f, 0, g_unk00ecb728 | 0x1f);
    } else {
        NuMtxSetTranslation(&matrix, (nuvec_s *)((char *)object + 0x1ff0));
    }
    params.matrix = &matrix;
    params.velocity = velocity;
    NuSpecialGetRadius(&WORLD->lev_objs[0xd0].special, &centre, &params.start_radius);
    params.end_radius = params.start_radius;
    params.start_radius *= 0.75;
    params.gravity = -5.0f;
    params.special = &WORLD->lev_objs[0xd0].special;
    params.time_step = FRAMETIME;
    params.flags = 0x08000292;
    params.fade_time = 10.0f;
    params.owner = object;
    params.flicker = 1;
    params.stop_fn = PartStop_Flickerer;
    params.draw_fn = PartDraw_ThermalDetonator;
    params.impact_fn = PartImpact_ThermalDetonator;
    params.kill_fn = PartKill_ThermalDetonator;
    params.collide = FUN_008fa8f0;
    part = ((FUN_00a830b0_fn)FUN_00a830b0)((AddPartParams *)&params);
    if (part != NULL) {
        TAT(part, 0x228, u32) = ObjHitObj_Flags(object);
        TAT(part, 0x216, u8) = 0;
        TAT(part, 0x1cc, void *) = (void *)PartUpdate_ThermalDetonator;
        TAT(part, 0x22c, f32) = 2000000.0f;
        TAT(part, 0x15c, u32) &= ~0x38000;
    }
    PlaySfx("ThrowDet", (nuvec_s *)((char *)object + 0x1ff0));
    ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(*TAT(object, 0x1730, void **)), 2, 0);
}

extern f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

extern f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET_s *packet, i32 animation);

extern f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

PART_s *FindPart(nuvec_s *position, i32 player, void *owner);
extern u32 g_unk00ec63c8;
i32 FUN_0078b940(GameObject_s *object);

i32 FUN_0087c360(GameObject_s *object) {
    i32 result = 0;
    if (TAT(object, 0x9db, i8) == 0x2e) {
        f32 *frame = 0;
        if (TAT(TAT(object, 0x1fcc, char *), 0xc, void **)[TAT(object, 0x848, i16)] == 0 ||
            (frame = AnimPlaying((ANIMPACKET_s *)((char *)object + 8), TAT(object, 0x848, i16), 1, 0)) != 0) {
            TAT(object, 0x804, f32) -= FRAMETIME;
            if (TAT(object, 0x804, f32) <= 0.0f) {
                TAT(object, 0x9db, i8) = -1;
                if (!(TAT(object, 0x85c, u32) & 0x40)) {
                    TAT(object, 0x1310, u32) |= 0x20000;
                }
            } else if (!(TAT(object, 0x85c, u32) & 0x40)) {
                if (TAT(TAT(object, 0x1fcc, char *), 0xc, void **)[TAT(object, 0x848, i16)] != 0) {
                    f32 release = AnimListFrame(TAT(object, 0x1fcc, CHARACTERMODEL_s *), TAT(object, 0x848, i16), 2);
                    if (frame != 0 && *frame > 0.0f && *frame >= release) {
                        TAT(object, 0x1310, u32) |= 0x20000;
                    }
                } else if (TAT(object, 0x804, f32) < 0.5f) {
                    TAT(object, 0x1310, u32) |= 0x20000;
                }
            }
            if (TAT(object, 0x1310, u32) & 0x20000) {
                TAT(object, 0x85c, u32) |= 0x40;
            }
        }
    } else if (WORLD->lev_objs[0xd0].active != 0 && (TAT(object, 0x1fc, u8) & 0x1ff0) &&
               (TAT(TAT(object, 0x1730, char *), 8, u32) & g_unk00ec63c8) &&
               ((TAT(TAT(object, 0x1fd0, char *), 4, u32) & 0x1000000) || FUN_0078b940(object)) &&
               (TAT(object, 0x6d, u8) != 0 || TAT(object, 0x1a50, u8) == 1)) {
        i8 context = TAT(object, 0x9db, i8);
        if (context == -1 || context == 6 || context == 7 || (TAT((u8 *)CInfo, context * 16 + 8, u64) & 4)) {
            PART_s *part = FindPart(0, 0, object);
            if (part != 0) {
                if (!(part->flags148 & 2) || part->time_remaining > 1.0f) {
                    KillPart(part, 0);
                    result = 1;
                }
            } else {
                {
                    TAT(object, 0x9db, i8) = 0x2e;
                    if (TAT(object, 0x1a50, u8) == 1) {
                        TAT(object, 0x848, i16) = 0x6f;
                    } else if (TAT(object, 0x1a3c, u32) & 0x80000) {
                        TAT(object, 0x848, i16) = 0x6e;
                    } else {
                        TAT(object, 0x848, i16) = 0x65;
                    }
                    if (TAT(TAT(object, 0x1fcc, char *), 0xc, void **)[TAT(object, 0x848, i16)] == 0) {
                        TAT(object, 0x848, i16) = 0x65;
                    }
                    if (AnimPlaying((ANIMPACKET_s *)((char *)object + 8), TAT(object, 0x848, i16), 1, 1) != 0) {
                        ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)((char *)object + 8), -1);
                    }
                    TAT(object, 0x85c, u32) &= ~0x40;
                    if (TAT(TAT(object, 0x1fcc, char *), 0xc, void **)[TAT(object, 0x848, i16)] != 0) {
                        TAT(object, 0x804, f32) = FUN_007aef20(TAT(object, 0x15b0, i16), TAT(object, 0x848, i16), 0.0f, 0.0f, 1);
                    } else {
                        TAT(object, 0x804, f32) = 1.0f;
                    }
                }
            }
        }
    }
    return result;
}
