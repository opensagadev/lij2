// from lb1 gameapi/unk_00659930.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <stdlib.h>
typedef void *(*Unk00659cc0Fn)(void *, void *);

Unk00659cc0Fn g_unk00ad1d58 = {0};

struct Unk00659cc0Sys;

struct Unk00659cc0World {
    u8 pad00[0x354 - 0x0];
    Unk00659cc0Sys *gizmoSys;
    u8 pad358[0x2b10 - 0x358];
};

struct Unk00659cc0Data {
    u8 pad00[0x15c - 0x0];
    char f_c4;
};

extern i32 obstacle_gizmotype_id;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type_id, void *data);

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);

extern i32 g_unk009604b4;
extern i32 g_unk009604bc;
struct GameObject_s;

struct Unk659d40Model {
    char pad0[0xc];
    void **anims; // 0x0c
};

struct Unk659d40Part {
    char pad0[0x24];

    struct {
        char pad0[0x14c];
        u8 f14c;
    } *f24;
};

struct Unk659d40Obj {
    char pad0[0x50];
    Unk659d40Model *f50;
    Unk659d40Part *f54;
    u16 f58;
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
    char pad248[0x998 - 0x248];
    f32 f998;
    char pad99c[0x9d0 - 0x99c];
    i16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    i8 b9db;
    char pad9dc[0x112c - 0x9dc];
    f32 *f112c;
    char pad1130[0x1440 - 0x1130];
    f32 f1440;
    char pad1444[0x1448 - 0x1444];
    f32 f1448;
    char pad144c[0x15c0 - 0x144c];
    u8 b15c0;
};

static void FUN_00659c90(Unk659d40Obj *obj) {
    if ((obj->f54->f24->f14c & 4) == 0) {
        obj->f5a = obj->f58 = obj->f246 = obj->f5a + 0x8000;
    }
    obj->b9db = (i8)0xff;
}

i32 FUN_0091b060(void *a, Unk00659cc0Data *data, void **out) {
    void **dst = out;
    if (dst == 0) {
        dst = (void **)&out;
    }
    if (g_unk00ad1d58 == 0 || (*dst = g_unk00ad1d58(a, data)) != 0) {
        if (GizmoGetOutput((GIZMOSYS_s *)((Unk00659cc0World *)WORLD)->gizmoSys,
                           GizmoFindByData((GIZMOSYS_s *)((Unk00659cc0World *)WORLD)->gizmoSys, obstacle_gizmotype_id, data), 0, 1) == 0 ||
            data->f_c4 != 0) {
            return 1;
        }
    }
    return 0;
}

struct Unk659fb0Info {
    char pad0[8];
    u64 flags;
};

struct Unk659fb0Inner {
    u8 pad00[0xb2 - 0x0];
    u8 faa;
};

struct Unk659fb0Obj {
    u8 pad00[0x830 - 0x0];
    Unk659fb0Inner *f9bc;
    u8 pad834[0x9db - 0x834];
    i8 b9db;
    u8 pad9dc[0x1250 - 0x9dc];
    f32 f1250;
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk009604bc;
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

static __inline void EndForce_0091c350(Unk659fb0Obj *obj) {
    obj->f1250 = 0.0f;
    obj->b9db = -1;
}

// from lb1 gameapi/unk_00659930.cpp
#include <xmmintrin.h>
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;

static f32 FUN_0091b670(i32 angle) {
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
    return FUN_0091b670(angle + 0x4000);
}
struct nuvec_s;

i32 FUN_0091b530(f32 dx, f32 dy);

struct TERRSURFACE_sLb1 {
    u8 pad00[0x14];
    u32 flags; // 0x14
    u8 pad18[0x4];
};

#undef ClimbTypes
#define ClimbTypes ((struct ClimbType_s *)&((struct TERRSURFACE_sLb1 *)&SurfaceTypes)[0].flags)
extern i32 g_unk0096049c;
extern i32 g_unk00ec6e40;

struct GAMEPAD_s;

struct GameObject_s {
    u8 pad00[0x48];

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

    u8 pad50[0x1c];
    char b24c; // 0x6c
    u8 pad6d[0x23];
    u16 movement_facing_angle; // 0x90
    u8 pad92[0x222];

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

    u8 pad2b8[0x46c];
    nuvec_s contact_normal; // 0x724
    i8 contact_material[4]; // 0x730
    u8 pad734[0x114];
    i16 context_animation; // 0x848
    u8 pad84a[0xa];
    i16 character_context; // 0x854
    u8 pad856[0x2];
    u8 action_movement_state; // 0x858
    u8 pad859[0x3];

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

    u8 pad860[0xed0];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x308];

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

    u8 pad1a44[0x2b0];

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

    u8 pad1d04[0x1dc];
    u8 contact_count; // 0x1ee0
    u8 pad1ee1[0x3];
};

struct GAMEPAD_s {
    u8 pad00[0x26];
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2e];

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u8 pad5c[0x4];
};

extern i32 g_unk00ed15ec;
static f32 NuFabs(f32 f);
static f32 FUN_0091b670(i32 angle);
static f32 NuCosApproxLb1(i32 angle);

struct Unk659c10Inner {
    u8 pad00[0x8c];
    u32 flags; // 0x8c
};

struct Unk659c10Obj {
    u8 pad00[0x90];
    i16 f5a; // 0x90
    u8 pad92[0x79e];
    Unk659c10Inner *f9bc; // 0x830
    u8 pad834[0x20];
    i16 b9db; // 0x854
    u8 pad856[0x186];
};

extern i32 g_unk00ec6e50;

i32 FUN_0091b720(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type, i32 *out_diff, i32 force);

struct Unk659a20Climb {
    u32 flags; // 0x0
    u8 pad04[0x18];
};

extern i32 g_unk00ec6e58;
extern i32 g_unk00ec6e54;
extern i16 g_unk00ec7b84;
extern i16 g_unk00ec7b88;
struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[];
i32 ClimbType_Allowed(void *obj, u32 type);
struct GameObject_s;
int FUN_007901c0(struct GameObject_s *, int);
typedef u16 (*FUN_007901c0_fn)(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);

i32 FUN_0091b720(Unk659c10Obj *o, i32 *out_angle, i32 *out_type, i32 *out_diff, i32 force) {
    GameObject_s *obj = (GameObject_s *)o;
    i32 pushing_obstacle;
    i32 difference;
    u16 input_angle;
    u16 angle;
    if ((g_unk00ec6e58 != -1 && obj->character_context == g_unk00ec6e58) ||
        (g_unk00ec6e54 != -1 && obj->character_context == g_unk00ec6e54) ||
        (g_unk0096049c != -1 && obj->character_context == g_unk0096049c && obj->action_movement_state == 9)) {
        pushing_obstacle = 1;
    } else {
        pushing_obstacle = 0;
    }
    if (((u8)obj->b24c != 0xff || (obj->flags1414 & 0x600000)) && (obj->p112c->input_magnitude > 0.0f || pushing_obstacle) &&
        obj->contact_count && ClimbType_Allowed(obj, obj->contact_material[0]) == 0 &&
        !(obj->contact_material[0] >= 0 && obj->contact_material[0] < 0x20 &&
          (((Unk659a20Climb *)ClimbTypes)[obj->contact_material[0]].flags & 0x800000)) &&
        NuFabs(obj->contact_normal.y) < FUN_0091b670(0x78e3)) {
        input_angle =
            pushing_obstacle ? obj->movement_facing_angle : ((FUN_007901c0_fn)FUN_007901c0)((GameObject_s *)obj, (GAMEPAD_s *)obj->p112c);
        angle = FUN_0091b530(obj->contact_normal.x, obj->contact_normal.z);
        difference = RotDiff(input_angle, angle);
        if (out_diff != NULL) {
            *out_diff = difference;
        }
        if (force || (difference = abs(difference)) > 0x4e38 ||
            (difference > 0x1555 && (u16)obj->context_animation != 0xffff &&
             ((u16)obj->context_animation == (u16)g_unk00ec7b88 || (u16)obj->context_animation == (u16)g_unk00ec7b84))) {
            if (out_angle != NULL) {
                *(u16 *)out_angle = angle;
            }
            if (out_type != NULL) {
                *out_type = obj->contact_material[0];
            }
            return 1;
        }
    }
    if (out_type != NULL) {
        *out_type = -1;
    }
    return 0;
}

void FUN_0091b960(Unk659c10Obj *obj) {
    i32 base;
    if (FUN_0091b720(obj, &base, 0, 0, 0)) {
        i32 v = 0;
        if (obj->f9bc && g_unk00ec6e50 != -1 && obj->b9db == g_unk00ec6e50) {
            u32 fl = obj->f9bc->flags;
            if (fl & 0x40) {
                v = g_unk00ed15ec;
                if (fl & 1) {
                    v = -v;
                }
            }
        }
        obj->f5a = base + ((v + 180) << 16) / 360;
    }
}

struct Unk659d40ModelLb1 {
    u8 pad00[0xc];
    void **anims; // 0xc
};

struct Unk659d40PartLb1 {
    u8 pad00[0x24];

    struct {
        char pad0[0x14c];
        u8 f14c;
    } *f24;
};

struct Unk659d40ObjLb1 {
    u8 pad00[0x64];
    u16 f246; // 0x64
    u8 pad66[0x28];
    u16 f58; // 0x8e
    u16 f5a; // 0x90
    u8 pad92[0x77e];
    f32 f998; // 0x810
    u8 pad814[0x34];
    i16 f9d0; // 0x848
    u8 pad84a[0xa];
    i16 b9db; // 0x854
    u8 pad856[0xeda];
    f32 *f112c; // 0x1730
    u8 pad1734[0x610];
    f32 f1440; // 0x1d44
    u8 pad1d48[0x4];
    f32 f1448; // 0x1d4c
    u8 pad1d50[0x190];
    u8 b15c0; // 0x1ee0
    u8 pad1ee1[0xeb];
    Unk659d40ModelLb1 *f50; // 0x1fcc
    Unk659d40PartLb1 *f54;  // 0x1fd0
};

static void FUN_0091bc00(Unk659d40ObjLb1 *obj) {
    if ((obj->f54->f24->f14c & 4) == 0) {
        obj->f5a = obj->f58 = obj->f246 = obj->f5a + 0x8000;
    }
    obj->b9db = (i8)0xff;
}

extern i16 g_unk00ec7b80;
extern f32 FRAMETIME;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_0091c0e0(Unk659d40ObjLb1 *obj, u16 input) {
    u16 ang = obj->f5a;
    obj->f1440 = FUN_0091b670(ang);
    obj->f1448 = NuCosApproxLb1(ang);
    u16 side = (u16)(ang + 0x4000);
    f32 a = PushingTowardsAngle(input, side);
    f32 b = PushingTowardsAngle(input, obj->f5a);
    f32 speed;
    if (obj->f112c[10] != 0.0f) {
        f32 lim = FUN_0091b670(0x6aaa);
        if (a > lim) {
            if (g_unk00ec7b88 != -1 && obj->f50->anims[g_unk00ec7b88] != 0) {
                obj->f9d0 = g_unk00ec7b88;
                speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->f50, g_unk00ec7b88);
            } else {
                speed = 0.5f;
            }
            obj->f998 = 0.0f;
        } else if (a < -lim) {
            if (g_unk00ec7b84 != -1 && obj->f50->anims[g_unk00ec7b84] != 0) {
                obj->f9d0 = g_unk00ec7b84;
                speed = -AnimSpeedZ((CHARACTERMODEL_s *)obj->f50, g_unk00ec7b84);
            } else {
                speed = (-0.5f);
            }
            obj->f998 = 0.0f;
        } else {
            if ((f64)b < FUN_0091b670(0x5555)) {
                speed = 0.0f;
                obj->f9d0 = g_unk00ec7b80;
                obj->f998 = obj->f998 + FRAMETIME;
                if (obj->f998 > 0.075f) {
                    FUN_0091bc00(obj);
                    obj->f998 = 0.0f;
                    return 0;
                }
            } else {
                speed = 0.0f;
                obj->f9d0 = g_unk00ec7b80;
                obj->f998 = 0.0f;
            }
        }
    } else {
        speed = 0.0f;
        obj->f9d0 = g_unk00ec7b80;
        obj->f998 = 0.0f;
    }
    if (obj->b9db == g_unk00ec6e40 && obj->b15c0 == 0) {
        FUN_0091bc00(obj);
    }
    if (speed != 0.0f) {
        obj->f1440 = FUN_0091b670(side) * speed + obj->f1440;
        obj->f1448 = NuCosApproxLb1(side) * speed + obj->f1448;
    }
    return 0;
}

void FUN_0091c350(GameObject_s *object) {
    Unk659fb0Obj *obj = (Unk659fb0Obj *)object;
    i32 id = obj->b9db;
    if (((Unk659fb0Info *)CInfo)[id].flags & 0x2000) {
        if (g_unk009604bc != -1 && id == g_unk009604bc) {
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        } else if (g_unk009604b4 != -1 && id == g_unk009604b4) {
            if (obj->f9bc && (obj->f9bc->faa & 0x80)) {
                GameCam_Blend(0, 1.0f, 0.0f, 1);
            }
        } else if (g_unk009604a4 != -1 && id == g_unk009604a4) {
            FUN_00659c90((Unk659d40Obj *)obj);
        }
        EndForce_0091c350(obj);
    }
}

extern i32 g_unk009604bc;
struct GameObject_s;
struct GAMECAMERA_s;
