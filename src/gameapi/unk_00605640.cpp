// from lb1 gameapi/unk_00605640.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
#include "itemobj_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include <stddef.h>
i32 g_unk00962ec8 = 0;

i32 g_unk00962ecc = 0;

i32 g_unk0105b430 = 0;

i32 g_unk0105b434 = 0;

i32 (*g_unk0105b448)(i32, i32) = 0;

extern i32 g_unk00960534; // the whip special move
extern i32 g_unk00ec66dc;
void Hint_SetComplete(i32 id);

void __fastcall FUN_007fdc40(i32 a, i32 b) {
    if (g_unk0105b448 == NULL || g_unk0105b448(b, a) != 0) {
        Hint_SetComplete(g_unk00ec66dc);
    }
}

struct CamPosView {
    u8 pad00[0x14 - 0x0];
    f32 f5c, f60, f64;
    u8 pad20[0x7c4 - 0x20];
    f32 f94c[3];
    f32 f958, f95c, f960, f964[3];
    u8 pad7e8[0x804 - 0x7e8];
    f32 f98c;
    u8 pad808[0x810 - 0x808];
    f32 f998;
    u8 pad814[0x851 - 0x814];
    u8 f9d9;
    u8 pad852[0x85a - 0x852];
    u8 f9e1;
    u8 pad85b[0x85c - 0x85b];
    u8 f9e4;
    u8 pad860[0x9e8 - 0x860];
};

// from lb1 gameapi/unk_00605640.cpp
#include <xmmintrin.h>
struct Unk_GameObject54;

struct nuvec_sLb1;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct GameObject_sLb1 {
    u8 pad00[0x54];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x144];
    nuvec_sLb1 lower_position; // 0x19c
    u8 pad1a8[0x50];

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

    u8 pad484[0x504];
    f32 f988; // 0x988
    u8 pad98c[0x58];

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

typedef struct nuvec_sLb1 NUVECLb1;
extern i32 g_unk00960534;
struct GameObject_sLb1;

struct WhipObjView0 {
    u8 pad00[0x830];
    i32 f9bc; // 0x830
    u8 pad834[0x20];
    i16 f9db; // 0x854
    u8 pad856[0x4];
    u8 f9e1; // 0x85a
    u8 pad85b[0x189];
};

void FUN_007b31c0(char *obj, i32 mode);

void FUN_007fde70(struct GameObject_s *o__) {
    GameObject_sLb1 *o_ = (GameObject_sLb1 *)o__;
    WhipObjView0 *o = (WhipObjView0 *)o_;
    if (g_unk00960534 != -1) {
        if (o->f9db == g_unk00960534 && o->f9e1 == 5 && o->f9bc != 0) {
            FUN_007b31c0((char *)o, 2);
            o->f9db = -1;
        }
    }
}

void FUN_007fdec0(CamPosView *p, nuvec_s *out_) {
    f32 *out = (f32 *)out_;
    if (p->f9d9 == 6 && !(p->f9e4 & 8)) {
        out[0] = p->f958;
        out[2] = p->f960;
        out[1] = p->f60;
        return;
    }
    if (p->f9e1 == 7) {
        f32 t;
        f32 *from;
        f32 *to;
        if (p->f9d9 == 0) {
            t = p->f98c / p->f998;
            from = p->f94c;
            to = &p->f958;
        } else if (p->f9e4 & 8) {
            t = p->f98c / p->f998;
            from = &p->f958;
            to = p->f964;
        } else {
            t = 1.0f;
            to = &p->f958;
            from = to;
        }
        out[0] = (to[0] - from[0]) * t + from[0];
        out[1] = (to[1] - from[1]) * t + from[1];
        out[2] = (to[2] - from[2]) * t + from[2];
        return;
    }
    ((u32 *)out)[0] = ((u32 *)&p->f5c)[0];
    ((u32 *)out)[1] = ((u32 *)&p->f5c)[1];
    ((u32 *)out)[2] = ((u32 *)&p->f5c)[2];
}

struct WhipObjView {
    u8 pad00[0x820 - 0x0];
    i32 f9a8;
    u8 pad824[0x830 - 0x824];
    i32 f9bc;
    u8 pad834[0x854 - 0x834];
    i16 f9db;
    u8 pad856[0x85a - 0x856];
    u8 f9e1;
    u8 pad85b[0x9e4 - 0x85b];
};

i32 WhipObjCheck(WhipObjView *o) {
    if (g_unk00960534 != -1 && o->f9db == g_unk00960534 && o->f9e1 == 2 && o->f9a8 == 0 && o->f9bc == 0) {
        return 1;
    }
    return 0;
}

struct Unk00606ea0Inner {
    u8 pad00[0x2c - 0x0];
    i32 v[3];
};

struct Unk00606ea0Obj {
    u8 pad00[0x830 - 0x0];
    Unk00606ea0Inner *inner9bc;
    u8 pad834[0x854 - 0x834];
    i16 b9db;
    u8 pad856[0x85a - 0x856];
    u8 b9e1;
    u8 pad85b[0x85c - 0x85b];
    u8 b9e4;
    u8 pad85d[0x9e8 - 0x85d];
};

Unk00606ea0Inner *Unk_007fe000(Unk00606ea0Obj *obj, i32 *out) {
    Unk00606ea0Inner *in;
    if (g_unk00960534 != -1 && obj->b9db == g_unk00960534 && (obj->b9e1 == 6 || obj->b9e1 == 7) && (in = obj->inner9bc) != NULL &&
        (obj->b9e4 & 8) == 0) {
        if (out != NULL && obj->b9e1 == 7) {
            out[0] = in->v[0];
            out[1] = in->v[1];
            out[2] = in->v[2];
        }
        return obj->inner9bc;
    }
    return NULL;
}

i32 FUN_007fe070(void) {
    return g_unk0105b430 != 0 && (g_unk0105b448 == NULL || g_unk0105b448(g_unk0105b430, g_unk0105b434) != 0);
}

struct Unk00607140Obj {
    u8 pad00[0x851 - 0x0];
    u8 b9d9;
    u8 pad852[0x85a - 0x852];
    i8 b9e1;
    u8 pad85b[0x85c - 0x85b];
    u8 b9e4;
    u8 pad85d[0x9e5 - 0x85d];
};

i32 Unk_007fe0a0(Unk00607140Obj *obj, i32 flag) {
    if (flag) {
        if (g_unk00962ec8 == 0) {
            return 0;
        }
    } else if (g_unk00962ecc == 0) {
        return 0;
    }
    i8 k = obj->b9e1;
    if (k == 1 || k == 2 || k == 3 || k == 10) {
        return 1;
    }
    if (k == 4 || k == 5) {
        u8 b = obj->b9d9;
        if (b == 0) {
            return 1;
        }
        if (b != k || (obj->b9e4 & 0x40)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

extern struct CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk00ec6e24;
extern i32 g_unk00ec6e3c;
extern i32 g_unk00960534;
extern i32 g_unk00ec6ed4; // Whip_Target
extern i32 g_unk00ec6ed8;
extern i32 g_unk00ec6e80;
extern i32 g_unk0096049c;

struct BusyInfoIndy { // size 0x10
    char *name;
    void *unk4;
    u64 flags; // 0x8
};

struct BusyConfigIndy {
    u8 pad000[0x214];
    u32 flags; // 0x214
};

struct BusyDataIndy {
    u8 pad00[0x2c];
    BusyConfigIndy *config; // 0x2c
};

struct BusyPlaceIndy {
    u8 pad00[0x8c];
    u8 flags; // 0x8c
};

struct BusyObjIndy {
    u8 pad0000[0x4c];
    u32 flags; // 0x4c
    u8 pad0050[0x6e - 0x50];
    u8 dead; // 0x6e
    u8 pad006f[0x830 - 0x6f];
    BusyPlaceIndy *context_object; // 0x830
    u8 pad0834[0x854 - 0x834];
    i16 context; // 0x854
    u8 pad0856[2];
    u8 kind; // 0x858
    u8 pad0859[0x1d00 - 0x859];
    u32 flags1d00; // 0x1d00
    u8 pad1d04[0x1fd0 - 0x1d04];
    BusyDataIndy *data; // 0x1fd0
};

// Whether the character is gone or does something it must not be taken from.
i32 FUN_007fe180(GameObject_s *object_) {
    BusyObjIndy *object = (BusyObjIndy *)object_;
    if (object == NULL || (object->flags & 1) == 0 || (object->flags & 0x2000) == 0 || object->dead != 0) {
        return 1;
    }
    if (object->context != -1) {
        if ((((BusyInfoIndy *)CInfo)[object->context].flags & 0x8000) != 0 || object->context == g_unk00ec6e24 ||
            object->context == g_unk00ec6e3c || object->context == g_unk00960534 || object->context == g_unk00ec6ed4 ||
            object->context == g_unk00ec6ed8 ||
            (object->context == g_unk00ec6e80 && object->context_object != NULL && (object->context_object->flags & 1) != 0) ||
            ((object->data->config->flags & 0x200) != 0 && (object->flags1d00 & 0x4000000) == 0 && object->context == g_unk0096049c &&
             object->kind == 3)) {
            return 1;
        }
    }
    return 0;
}

#define AIM(o) ((ItemObjIndy *)(o))

struct GAMECAMERA_s;
extern i32 Paused;
extern i32 g_unk00962144;
extern i32 g_unk010585f0;
extern i32 g_unk0105b43c;
extern u32 g_unk00ec63c4;
extern u32 g_unk00ec63c8;
extern f32 FRAMETIME;
extern f32 g_unk00ec7044; // for how long the cursor stays on a target
extern f32 g_unk00ec80e4; // for how long the button is held before aiming
extern nuvec_s v000;
extern i16 g_unk00ec7ccc;
extern i16 g_unk00ec7cd0;
extern i16 g_unk00ec7cd8;
extern i16 g_unk00ec7c74;
extern i16 g_unk00ec7c7c;
extern i16 *g_unk00ec80ec[3];
extern i16 *g_unk00ec80f8[3];
extern i16 *g_unk00ec811c[2];

i32 qrand(void);
i32 FUN_0079a2e0(GameObject_s *object);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 unk, i32 unk2);
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *position, i32 unk);
void FUN_007fd9b0(GameObject_s *object);
void SetWeaponIn(GameObject_s *object);
i32 FUN_00800fe0(WORLDINFO_s *world, GameObject_s *object, i32 which);
i32 FUN_007feed0(GameObject_s *object, i32 unk, GameObject_s *enemy);
f32 FUN_007fe840(f32 x, f32 z);
void GameCam_Blend(GAMECAMERA_s *camera, f32 time, f32 blend, i32 unk);
void KeepPointOnScreen(nuvec_s *point, nuvec_s *unk);
bool FUN_008b11c0(GameObject_s *object, i32 unk, i32 unk2, nuvec_s *out);
void FUN_008b1680(char *object, i32 target, i32 kind);

// One of the pairs of whip animations the character has.
i32 FUN_007fda60(GameObject_s *object, i32 animation) {
    i32 found[3];
    i32 count = 0;
    for (i32 i = 0; i < 3; i++) {
        if (g_unk00ec80ec[i] != NULL && g_unk00ec80f8[i] != NULL) {
            i32 first;
            i32 other;
            if (AIM(object)->flags1cf8 & 2) {
                first = *g_unk00ec811c[0];
                other = *g_unk00ec811c[1];
            } else {
                first = *g_unk00ec80ec[i];
                other = *g_unk00ec80f8[i];
            }
            if (FUN_007ad700(AIM(object)->model, first) && FUN_007ad700(AIM(object)->model, other)) {
                found[count++] = first;
            }
        }
    }
    if (count > 0) {
        return found[qrand() / (0xffff / count + 1)];
    }
    return animation;
}

// Swings the whip at something.
static __declspec(noinline) void FUN_007fdb50(ItemObjIndy *object, i32 animation, i32 what) {
    AlertSurroundingCreatures((GameObject_s *)object, &object->centre, 1);
    FUN_007afbd0(&object->cursor, g_unk00960534);
    if (animation == g_unk00ec7c74) {
        if (object->flags1cf8 & 2) {
            animation = g_unk00ec7c7c;
        }
        object->animation = FUN_007fda60((GameObject_s *)object, animation);
    } else {
        object->animation = animation;
    }
    object->timer = 0.0f;
    object->aim_flags &= ~0x200;
    object->phase = 0;
    object->what = what;
    object->lock_timer = FUN_007aef20(*(i16 *)((u8 *)object + 0x1ec8), object->animation, 0.0f, 0.0f, 0);
    object->aim_flags &= ~8;
    FUN_007fd9b0((GameObject_s *)object);
    SetWeaponIn((GameObject_s *)object);
    object->aim_flags &= ~0x100000;
    object->move_target = NULL;
    object->context_object = NULL;
    object->move = -1;
}

// What the whip would catch: enemies first, then players, then things.
static __declspec(noinline) i32 FUN_00801ae0(WORLDINFO_s *world, GameObject_s *object) {
    i32 kind = FUN_00800fe0(world, object, 1);
    if (kind == -1) {
        kind = FUN_00800fe0(world, object, 2);
        if (kind == -1) {
            kind = FUN_00800fe0(world, object, 0);
        }
    }
    return kind;
}

struct WhipTargetIndy {
    u8 pad00[0x3c];
    nuvec_s position; // 0x3c
    u8 pad48[0x88 - 0x48];
    nuvec_s position2; // 0x88
};

struct WhipKindIndy { // size 0xc
    u8 pad00[4];
    u8 flags; // 0x4
    u8 pad05[7];
};

struct Unk0062c340Entry;
extern Unk0062c340Entry g_unk0062c340Table[39];

#define NEEDS_WHIP(object) (g_unk00962144 != 0 && (object->character_data->config->flags214 & 0x80000000) == 0 && g_unk010585f0 != 0)

// from lij1 gameapi/unk_005e4f40.cpp
struct BOLT_s;
typedef struct GIZMO_sLb1_800150 GIZMOLb1_800150;
struct GIZMOSYS_sLb1_800150;
struct nuvec_sLb1_800150;
typedef void (*GIZMOADDGIZMOSFNLb1_800150)(struct GIZMOSYS_sLb1_800150 *gizmo_sysLb1_800150, i32 type_idLb1_800150, void *worldLb1_800150,
                                           void *dataLb1_800150);
typedef void (*GIZMOUPDATEFNLb1_800150)(void *worldLb1_800150, void *dataLb1_800150, f32 delta_time);
typedef struct nuvec_sLb1_800150 *(*GIZMOGETPOSFNLb1_800150)(GIZMOLb1_800150 *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFNLb1_800150)(void *outLb1_800150, void *worldLb1_800150, i32 maxLb1_800150, char *name);
typedef i32 (*GIZMOBOLTHITPLATFNLb1_800150)(void *worldLb1_800150, void *dataLb1_800150, struct BOLT_s *boltLb1_800150, u8 *hit_flags);
typedef void (*GIZMOCLEARPROGRESSFNLb1_800150)(void *worldLb1_800150, void *progress);
typedef void (*GIZMOPROGRESSFNLb1_800150)(void *worldLb1_800150, void *dataLb1_800150, void *progress);
typedef i32 (*GIZMOLOADFNLb1_800150)(void *worldLb1_800150, void *dataLb1_800150);
typedef void (*GIZMOPOSTLOADFNLb1_800150)(void *worldLb1_800150, void *dataLb1_800150);
typedef void (*GIZMOADDLEVELSFXFNLb1_800150)(void *worldLb1_800150, void *dataLb1_800150, i32 *idsLb1_800150, i32 *countLb1_800150,
                                             i32 capacity);

typedef struct GIZMOSYS_sLb1_800150 {
    u8 pad00[0x8];
    u16 flags; // 0x8
    u8 pad0a[0x2];
} GIZMOSYSLb1_800150;

typedef struct nuvec_sLb1_800150 { // size 0xc
    f32 x;                         // 0x0
    f32 y;                         // 0x4
    f32 z;                         // 0x8
} NUVECLb1_800150;

float NuVecDistSqr(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef f32 (*NuVecDistSqr_fn)(NUVECLb1_800150 *v0, NUVECLb1_800150 *v1, NUVECLb1_800150 *delta);

struct GameObject_sLb1_800150 {
    u8 pad00[0x1fc];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad200[0x980];

    struct {
        f32 m[16];
    } locator_mtx[21]; // 0xb80

    u8 pad10c0[0x4f0];
};

struct WORLDINFO_sLb1_800150 {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0x3c94];
    struct WHIPPER_s *whippers; // 0x3dcc
    i32 whipper_count;          // 0x3dd0
    u8 pad3dd4[0x155c];
};

extern "C" WORLDINFO_sLb1_800150 *lij1_fn_800150(void);

typedef struct WHIPPER_s {
    u8 pad00[0x1c];
    nuvec_sLb1_800150 v1c; // 0x1c
    u8 pad28[0x44];
    u16 angle; // 0x6c
    u8 b6e;    // 0x6e
    u8 pad6f[0x21];
} WHIPPER;

extern struct GameObject_s *g_unk01056a98[];

struct WhipTargetObj {
    i16 id; // 0x0
    u8 pad02[0x14];
    u8 b16; // 0x16
    u8 pad17;
};

extern i32 g_unk00ec66d4;
extern i32 g_unk00ec66d8;

struct WhipPlayerPart {
    u8 pad00[0xf8];
    u32 flags; // 0xf8
};

struct WhipPlayerInner {
    u8 pad00[0x24];
    WhipPlayerPart *part; // 0x24
};

struct WhipPlayerObj {
    u8 pad00[0x54];
    WhipPlayerInner *inner; // 0x54
    u8 pad58[0x144];
    nuvec_sLb1_800150 pos; // 0x19c
    u8 pad1a8[0x54];
    u8 b1fc; // 0x1fc
    u8 pad1fd[0x117f];
    u32 f137c; // 0x137c
};

i32 FUN_00800150(WhipTargetObj *obj) {
    if (obj->b16 != 0) {
        return 0;
    }
    WORLDINFO_sLb1_800150 *worldLb1_800150 = lij1_fn_800150();
    WHIPPER *ws;
    i32 which;
    if (worldLb1_800150 == NULL || (ws = worldLb1_800150->whippers) == NULL) {
        return 0;
    }
    if (worldLb1_800150->area != NULL && (*(u8 *)((char *)worldLb1_800150->area + 0x7c) & 0x40) != 0) {
        return 0;
    }
    if (g_unk00ec66d4 != -1 && obj->id == g_unk00ec66d4) {
        which = g_unk00ec66d4;
    } else if (g_unk00ec66d8 != -1 && obj->id == g_unk00ec66d8) {
        which = g_unk00ec66d8;
    } else {
        return 0;
    }
    {
        WhipPlayerObj *list[8];
        i32 n = 0;
#define WHIP_COLLECT(e)                                                                                                                    \
    {                                                                                                                                      \
        WhipPlayerObj *p = (WhipPlayerObj *)(e);                                                                                           \
        if (p != NULL && (p->b1fc & 0x80) != 0 && (p->inner->part->flags & 0x80000000) != 0 && (p->f137c & 0x100000) == 0) {               \
            list[n++] = p;                                                                                                                 \
        }                                                                                                                                  \
    }
        for (i32 i = 0; i < 8; i += 4) {
            WHIP_COLLECT(((GameObject_sLb1_800150 **)&g_unk01056a98)[i]);
            WHIP_COLLECT(((GameObject_sLb1_800150 **)&g_unk01056a98)[i + 1]);
            WHIP_COLLECT(((GameObject_sLb1_800150 **)&g_unk01056a98)[i + 2]);
            WHIP_COLLECT(((GameObject_sLb1_800150 **)&g_unk01056a98)[i + 3]);
        }
        if (n != 0) {
            WHIPPER *w = ws;
            for (i32 k = 0; k < worldLb1_800150->whipper_count; k++, w++) {
                if ((which == g_unk00ec66d4 && w->b6e == 0) || (which == g_unk00ec66d8 && w->b6e == 1)) {
                    for (i32 j = 0; j < n; j++) {
                        if (((NuVecDistSqr_fn)NuVecDistSqr)(&list[j]->pos, &w->v1c, 0) < 0.0625f) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

typedef struct AREADATA_s {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x24];
} AREADATA;

// Aiming with the whip (the context Whip_Target). `buttons` is 1 when the
// button goes down and 2 while it is held.
void FUN_00801b10(WORLDINFO_s *world, GameObject_s *object_, u8 buttons) {
    if (g_unk00ec6ed4 == -1 || g_unk00960534 == -1) {
        return;
    }
    ItemObjIndy *object = AIM(object_);
    if ((object->character_data->config->flags214 & 0x200) == 0 || (*(u32 *)((u8 *)object + 0x1d00) & 0x4000000) != 0) {
        return;
    }
    if (object->context == g_unk00ec6ed4 && (buttons & 2) != 0) {
        if ((object->flags4c & 0x100) == 0 || (NEEDS_WHIP(object) && (FUN_0079a270(object_) & ITEM_WHIP) == 0)) {
            FUN_007afbd0(&object->cursor, -1);
            GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            return;
        }
        if (Paused != 0) {
            return;
        }
        if ((g_unk0105b43c != 0 && (object->pad->held & g_unk00ec63c4) != 0) ||
            (g_unk0105b43c == 0 && (object->pad->held & g_unk00ec63c8) != 0) || object->timer < 0.3f) {
            nuvec_s *locked = NULL;
            i32 type = 0;
            nuvec_s position;
            if (!FUN_007ad700(object->model, object->animation) ||
                AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) != NULL) {
                object->timer += FRAMETIME;
                FUN_007afc00(object_, &object->cursor, &object->cursor_velocity);
                if (FUN_00801ae0(world, object_) != -1) {
                    if (object->target == object->old_target && object->target_kind == object->old_target_kind) {
                        object->lock_group = (i32)object->target;
                        object->lock_kind = object->target_kind;
                        object->lock_timer = g_unk00ec7044;
                        object->lock_type = object->target_type;
                    }
                } else if (object->lock_group != 0 && object->lock_kind != -1) {
                    if (object->lock_timer > 0.0f) {
                        object->lock_timer -= FRAMETIME;
                        if (object->lock_timer <= 0.0f) {
                            object->lock_group = 0;
                            object->lock_kind = -1;
                        } else if (((i32(*)(ItemObjIndy *, i32, i32))FUN_008b1680)(object, object->lock_group, object->lock_kind)) {
                            object->target_type = object->lock_type;
                        }
                    }
                }
                if (object->target == object->old_target && object->target_kind == object->old_target_kind) {
                    type = object->lock_type;
                    if (FUN_008b11c0(object_, 0, 0, &position)) {
                        locked = &position;
                    }
                }
            }
            KeepPointOnScreen(&object->cursor, &object->cursor_velocity);
            FUN_007b02b0(object_, locked, type);
        } else {
            FUN_007b02c0(object_);
            if (object->target == NULL || (((WhipKindIndy *)g_unk0062c340Table)[object->target_kind].flags & 0x20) == 0 ||
                object->target_type != 0) {
                FUN_007afbd0(&object->cursor, -1);
                return;
            }
            FUN_007afbd0(&object->cursor, g_unk00960534);
            u8 kind = object->target_kind;
            if (kind == 0x15 || kind == 0x16 || kind == 0x17) {
                object->animation = -1;
                object->what = 10;
                object->move_target = (ItemObjIndy *)object->target;
                object->unk85d = kind == 0x15;
                FUN_007feed0(object_, 0, (GameObject_s *)object->move_target);
            } else if (kind == 0x1d) {
                FUN_007fdb50(object, g_unk00ec7ccc, 9);
                WhipTargetIndy *target = (WhipTargetIndy *)object->target;
                object->context_object = target;
                if ((object->flags48 & 0x40000) == 0) {
                    object->angle =
                        (u16)(FUN_007fe840(target->position.x - object->head.x, target->position.z - object->head.z) * 10430.378f);
                }
                object->aim_flags |= 0x100000;
            } else if (kind == 0x1e) {
                WhipTargetIndy *target = (WhipTargetIndy *)object->target;
                FUN_007fdb50(object, g_unk00ec7cd8, 8);
                object->context_object = target;
                if ((object->flags48 & 0x40000) == 0) {
                    object->angle =
                        (u16)(FUN_007fe840(target->position2.x - object->head.x, target->position2.z - object->head.z) * 10430.378f);
                }
                object->aim_flags |= 0x100000;
                GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            } else {
                object->animation = -1;
                if (kind == 0x13) {
                    object->what = 5;
                    object->context_object = object->target;
                    FUN_007feed0(object_, 0, NULL);
                    GameCam_Blend(NULL, 0.5f, 0.0f, 1);
                } else if (kind == 0x12) {
                    object->what = 4;
                    object->context_object = object->target;
                    FUN_007feed0(object_, 0, NULL);
                    GameCam_Blend(NULL, 0.5f, 0.0f, 1);
                } else {
                    FUN_007feed0(object_, 0, (GameObject_s *)object->move_target);
                }
            }
            object->flags860 |= 1;
        }
        return;
    }
    if ((object->flags4c & 0x100) == 0 || (buttons & 1) == 0) {
        return;
    }
    if (object->on_ground != 0 && FUN_00852af0(object_)) {
        if (NEEDS_WHIP(object) && (FUN_0079a270(object_) & ITEM_WHIP) == 0) {
            if (FUN_0079a2e0(object_) || (PlayerItems_GetAllCarriedItemFlags(object_) & ITEM_WHIP) == 0) {
                return;
            }
        }
        if (g_unk00ec80e4 > 0.0f) {
            if (g_unk0105b43c != 0) {
                if (object->button_time < g_unk00ec80e4 || g_unk00ec80e4 <= object->button_time - FRAMETIME) {
                    return;
                }
            } else {
                if (object->button_time2 < g_unk00ec80e4 || g_unk00ec80e4 <= object->button_time2 - FRAMETIME) {
                    return;
                }
            }
        }
        if (NEEDS_WHIP(object) && (FUN_0079a270(object_) & ITEM_WHIP) == 0) {
            if (FUN_007a3500(object_, ITEM_WHIP, 0, 0, 1) == NULL) {
                return;
            }
        }
        FUN_007afbd0(&object->cursor, g_unk00ec6ed4);
        object->animation = g_unk00ec7cd0;
        object->cursor.x = object->screen_x;
        object->cursor.y = object->screen_y;
        object->cursor.z = 1.0f;
        object->cursor_velocity = v000;
        KeepPointOnScreen(&object->cursor, (nuvec_s *)(object->unk1750 + 0x150));
        GameCam_Blend(NULL, 0.5f, 0.0f, 1);
        return;
    }
    if (g_unk00ec80e4 > 0.0f && (FUN_0079a270(object_) & ITEM_WHIP) != 0) {
        if (g_unk0105b43c != 0) {
            object->button_time = 0.0f;
        } else {
            object->button_time2 = 0.0f;
        }
    }
}
