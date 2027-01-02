// from lb1 gameapi/techno_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct GAMEPAD_s;
struct Unk_GameObject54;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s {
    u8 pad00[0x4c];
    f32 f4c; // 0x4c
    u8 pad50[0x4];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x4];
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

    u8 pad9e8[0x744];
    GAMEPAD_s *p112c; // 0x112c
    u8 pad1130[0x1dc];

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

    u8 pad141c[0x194];
    i16 character_id; // 0x15b0
    u8 pad15b2[0x96];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

static f32 FUN_007bb630(i32 angle) {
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
    return FUN_007bb630(angle + 0x4000);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
extern i32 lb1_var_0096049c;
struct GameObject_s;
static f32 FUN_007bb630(i32 angle);
static f32 NuCosApprox(i32 angle);
extern i32 g_unk00ec6e80;
extern i32 lb1_var_009604e4;
extern i32 lb1_var_009604e8;

static i32 FindTwoGameObjects(char **out, i32 a, char *skip, i32 c) {
    if (g_unk00ec6e80 == -1 || lb1_var_009604e4 == -1 || lb1_var_009604e8 == -1) {
        return 0;
    }
    if (out != 0) {
        out[1] = 0;
        out[0] = 0;
    }
    i32 n = 0;
    char *obj = (char *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
        u32 fl = *(u32 *)(obj + 0x1fc);
        if ((fl & 1) && (fl & 0x1000) && skip != obj) {
            i8 id = *(i8 *)(obj + 0x9db);
            if (id != -1 && (id == g_unk00ec6e80 || id == lb1_var_009604e4 || id == lb1_var_009604e8) && *(i32 *)(obj + 0x830) == a) {
                if (out != 0) {
                    out[n] = obj;
                }
                n++;
            }
            if (n < 2) {
                if (c != 0 && *(i32 *)(obj + 0x3ec) == c && lb1_var_0096049c != -1 && *(i8 *)(obj + 0x9db) == lb1_var_0096049c) {
                    if (out != 0) {
                        out[n] = obj;
                    }
                    n++;
                }
            }
            if (n == 2) {
                if (c == 0 && out != 0) {
                    char *p = out[1];
                    char *q = out[0];
                    if (*(f32 *)(p + 0x800) < *(f32 *)(q + 0x800)) {
                        out[0] = p;
                        out[1] = q;
                    }
                }
                return 2;
            }
        }
    }
    return n;
}

struct Pair_005aabd0 {
    i32 a, b;
};

extern i16 lb1_var_00961974;

struct GrappleAngleObj {
    u8 pad[0x4a]; // 0x0
    u16 angle;    // 0x20
};

i32 RotDiff(u16 current, u16 target);

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

float NuVecDistSqr(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef float (*NuVecDistSqr_fn)(NUVECLb1 *a, NUVECLb1 *b, NUVECLb1 *d);

struct Unk5a9b80Ent {
    u8 pad00[0x1fa8];
    f32 f24; // 0x1fa8
    f32 f28; // 0x1fac
    f32 f2c; // 0x1fb0
    f32 f30; // 0x1fb4
    f32 f34; // 0x1fb8
    f32 f38; // 0x1fbc
};

struct Unk5a9b80Obj {
    u8 pad00[0x51f4];
    Unk5a9b80Ent *ents; // 0x51f4
    i32 count;          // 0x51f8
};

Unk5a9b80Ent *FUN_007bc250(Unk5a9b80Obj *obj, nuvec_sLb1 *pos) {
    nuvec_sLb1 center;
    Unk5a9b80Ent *found = 0;
    f32 best = 1e9f;
    Unk5a9b80Ent *e = obj->ents;
    i32 i;
    if (e == 0) {
        return 0;
    }
    for (i = 0; i < obj->count; i++, e++) {
        f32 d;
        f64 h = 0.5;
        center.x = (e->f30 + e->f24) * h;
        center.y = (e->f34 + e->f28) * h;
        center.z = (e->f38 + e->f2c) * h;
        d = ((NuVecDistSqr_fn)NuVecDistSqr)(&center, pos, 0);
        if (d < best) {
            best = d;
            found = e;
        }
    }
    return found;
}

u16 Grapple_QuantizeAngle(GrappleAngleObj *obj, u16 angle) {
    if (abs(RotDiff(angle, (u16)(obj->angle + 0x4000))) <= 0x4000) {
        return obj->angle + 0x4000;
    }
    return obj->angle - 0x4000;
}

struct GrappleSelView {
    u8 pad00[0x830];
    struct GrappleSelA *a; // 0x830
    u8 pad834[0xefc];
    struct GrappleSelB *b; // 0x1730
};

struct GrappleSelA {
    u8 pad00[0x1e];
    u8 flags; // 0x1e
    u8 pad1f;
    u16 target; // 0x20
};

struct GrappleSelB {
    u8 pad00[0x26];
    u16 base; // 0x26
};

// from saga-pc legoapi/grapples.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct DETONATOR_s;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct techno_s;
struct zipup_s;
typedef i32 NUANG;
struct gameobject_s;
struct gizobstacle_s;

typedef struct gizobstacle_s {
    u8 pad00[0xa0];
} GIZOBSTACLE;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xd4];

    union { // size 0x4
        void *grapple;
        struct GRAPPLE_MOTION *grapple_motion;
        struct GIZBUILDIT *buildit;
        struct GIZMOBLOWUP *carried_blowup;
        struct GIZSPINNER_s *pushed_spinner;
        struct PART *force_throw_part;
        struct techno_s *techno;
        struct gizobstacle_s *push_obstacle;
        struct zipup_s *attached_zipup;
        struct TUBE *attached_tube;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct security_door_record_s *security_door;
        struct attracto_s *attracto;
        struct SIGNAL_s *signal;
        struct TELEPORT_CONFIG *teleport;
        struct TIGHTROPE_s *tightrope;
        struct HATMACHINE *hat_machine;
        struct DETONATOR_s *detonator;
    }; // 0x0d4

    u8 padd8[0xa];
    u16 takeover_start_angle; // 0xe2
    u8 pade4[0x4fc];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x1a4];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x5a];
    u16 movement_facing_angle; // 0x5a
    u8 pad5c[0xc];
    NUVEC velocity; // 0x68
    u8 pad74[0x650];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0x28c];
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct GAMEPAD {
    u8 pad00[0x28];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2e];

    union { // size 0x2
        u16 runtime_flags;

        struct {               // size 0x2
            u16 allocated : 1; // 0x5a:0 (GamePad_Allocate)
            u16 : 2;           // 0x5a:1
            u16 waggle : 1;    // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 12;          // 0x5a:4
        };
    }; // 0x5a

    u8 pad5c[0x4];
} GAMEPAD;

typedef struct GRAPPLE_MOTION {
    u8 pad00[0x20];
    u16 y_rotation; // 0x20
    u8 pad22[0xd6];
} GRAPPLE_MOTION;

extern i32 g_unk00ec721c;
i32 RotDiff(u16 current, u16 target);
extern "C" GAMEOBJECT *player;
NUANG FUN_007bb4f0(f32 dx, f32 dy);

static u16 Grapple_QuantizeAngleTcs(GRAPPLE_MOTION *grapple, u16 angle) {
    i32 difference = RotDiff(angle, (u16)(grapple->y_rotation + 0x4000));
    if (abs(difference) <= 0x4000) {
        return grapple->y_rotation + 0x4000;
    }
    return grapple->y_rotation - 0x4000;
}

void Grapple_InitializeSwingAngle(GAMEOBJECT *object) {
    if (!(object->player.pad->input_magnitude > 0.0f) && (object->velocity.x != 0.0f || object->velocity.z != 0.0f)) {
        object->player.takeover_start_angle = FUN_007bb4f0(object->velocity.x, object->velocity.z);
    } else {
        object->player.takeover_start_angle = object->movement_facing_angle;
    }
    if (g_unk00ec721c == 1) {
        object->player.takeover_start_angle = Grapple_QuantizeAngleTcs(object->player.grapple_motion, object->player.takeover_start_angle);
    }
}

u16 Grapple_SelectAngle(GrappleSelView *obj, u16 angle) {
    u32 base = obj->b->base;
    GrappleSelA *a = obj->a;
    if (a->flags & 8) {
        if (RotDiff(angle, a->target) < 0) {
            base += 0xc000;
        } else {
            base += 0x4000;
        }
    }
    return (u16)base;
}

struct TechnoView_005ac110 {
    u8 pad00[0x830];

    struct {
        char pad[0x20];
        u16 target;
    } *p9bc;

    u8 pad834[0x28];
    u32 flags; // 0x85c
    u8 pad860[0x1660];
    u16 f9cc; // 0x1ec0
    u8 pad1ec2[0x2];
};

void FUN_007be7d0(TechnoView_005ac110 *t, u16 angle, i32 flag) {
    if (flag) {
        t->flags |= 0x800000;
        t->f9cc = 0xa000;
    } else {
        t->flags &= 0xff7fffff;
        t->f9cc = 0xe000;
    }
    if (abs(RotDiff(angle, t->p9bc->target)) >= 0x4000) {
        t->flags |= 0x10000000;
    } else {
        t->flags &= 0xefffffff;
    }
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

void FUN_007beda0(char *self, nuvec_s *out) {
    char *tgt = *(char **)(self + 0x830);
    Pair_005aabd0 p;
    FindTwoGameObjects((char **)&p, (i32)tgt, 0, 0);
    if (p.b != 0 && self == (char *)p.b) {
        NuVecSub(out, (nuvec_s *)(p.a + 0x20e4), (nuvec_s *)(tgt + 0x9c));
        NuVecNorm(out, out);
        NuVecScale(out, out, *(f32 *)(self + 0x800));
        NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x830) + 0xa8));
    } else {
        out->x = 0.0f;
        out->y = -*(f32 *)(self + 0x800);
        out->z = 0.0f;
        f32 s = FUN_007bb630(*(u16 *)(self + 0x9cc));
        i32 n = ((i32)(*(u8 *)(self + 0x852) << 16)) / 360;
        NuVecRotateX(out, out, (i32)(s * n * *(f32 *)(*(char **)(self + 0x830) + 0x4c)));
        NuVecRotateY(out, out, *(u16 *)(self + 0x842));
        NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x830) + 0xa8));
    }
}

static __forceinline i32 SteerToPoint_005adc70(char *self) {
    *(f32 *)(self + 0x1d44) = (*(f32 *)(self + 0x7c4) - *(f32 *)(self + 0x20e4)) * 20.0;
    *(f32 *)(self + 0x1d48) = (*(f32 *)(self + 0x7c8) - *(f32 *)(self + 0x20e8)) * 20.0;
    *(f32 *)(self + 0x1d4c) = (*(f32 *)(self + 0x7cc) - *(f32 *)(self + 0x20ec)) * 20.0;
    return 1;
}

i32 FUN_007beeb0(char *self) {
    if (lb1_var_00961974 != -1 && *(i16 *)(self + 0x848) == lb1_var_00961974) {
        char *t = *(char **)(self + 0x830);
        *(f32 *)(self + 0x1d44) = (*(f32 *)(t + 0x90) - *(f32 *)(self + 0x14)) * 7.0;
        *(f32 *)(self + 0x1d4c) = (*(f32 *)(t + 0x98) - *(f32 *)(self + 0x1c)) * 7.0;
        return 0;
    }
    if (*(u8 *)(self + 0x851) == 1 && *(i8 *)(self + 0x9db) == g_unk00ec6e80) {
        return SteerToPoint_005adc70(self);
    }
    if (*(u8 *)(self + 0x851) == 2) {
        return SteerToPoint_005adc70(self);
    }
    nuvec_s v;
    FUN_007beda0(self, &v);
    *(f32 *)(self + 0x1d44) = (v.x - *(f32 *)(self + 0x20e4)) * 5.0;
    *(f32 *)(self + 0x1d48) = (v.y - *(f32 *)(self + 0x20e8)) * 5.0;
    *(f32 *)(self + 0x1d4c) = (v.z - *(f32 *)(self + 0x20ec)) * 5.0;
    char *t = *(char **)(self + 0x830);
    if (t != 0 && (*(u8 *)(t + 0x1e) & 4) && *(u8 *)(self + 0x852) == 0) {
        f32 amp = (f32)(*(f32 *)(self + 0x800) * (f64)0.075f);
        f64 sa = FUN_007bb630(*(u16 *)(self + 0x9cc)) * amp;
        *(f32 *)(self + 0x1d44) = (f32)(sa + ((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.10000000149011612 + *(f32 *)(self + 0x1d44));
        f32 c = NuCosApprox(*(u16 *)(self + 0x9cc));
        *(f32 *)(self + 0x1d4c) =
            (f32)(((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.10000000149011612 + c * amp + *(f32 *)(self + 0x1d4c));
    }
    return 1;
}

void FUN_007bb0c0(char *o, nuvec_s *out_) {
    f32 *out = (f32 *)out_;
    if (*(u8 *)(o + 0x851) == 1 && *(i16 *)(o + 0x854) == g_unk00ec6e80) {
        out[0] = *(f32 *)(o + 0x7c4);
        out[1] = *(f32 *)(o + 0x7c8) - (*(f32 *)(o + 0x30) - *(f32 *)(o + 0x24));
        out[2] = *(f32 *)(o + 0x7cc);
    } else {
        ((u32 *)out)[0] = *(u32 *)(o + 0x14);
        ((u32 *)out)[1] = *(u32 *)(o + 0x18);
        ((u32 *)out)[2] = *(u32 *)(o + 0x1c);
    }
}

void FUN_007bb120(char *obj, f32 *out) {
    char *t = *(char **)(obj + 0x830);
    char *pair[2];
    if (FindTwoGameObjects(pair, (i32)t, 0, 0) == 2 && pair[1] == obj) {
        *(nuvec_s *)out = *(nuvec_s *)(pair[0] + 0x20e4);
    } else {
        *(nuvec_s *)out = *(nuvec_s *)(t + 0x9c);
    }
}
