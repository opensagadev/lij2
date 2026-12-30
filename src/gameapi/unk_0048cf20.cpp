// from lb1 batman/players_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct AddPartParams;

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

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x1f88];
    struct nuspecial_s *special; // 0x1f88
};

struct nuspecial_s {
    u8 pad00[0x48];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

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

    u8 pad50[0x19e];
    u8 b3ce; // 0x1ee
    u8 pad1ef[0xc5];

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

    u8 pad2b8[0x5a4];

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

    u8 pad860[0xf9c];
    f32 weapon_scale; // 0x17fc
    u8 pad1800[0x23c];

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

    u8 pad1a44[0x288];
    f32 f13e4; // 0x1ccc
    u8 pad1cd0[0x24];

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

    u8 pad1d04[0x15c];
    f32 shadow_opacity; // 0x1e60
    u8 pad1e64[0x174];
    nuvec_s velocity; // 0x1fd8
    u8 pad1fe4[0x178];
    f32 f21c; // 0x215c
};

struct PART_s {
    u8 pad00[0x80];
    nuvec_s velocity; // 0x80
    u8 pad8c[0x5c];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x54];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xf4];
};

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct TIMER_s {
    u8 pad00[0xc];
    u32 update_count; // 0xc
};

extern TIMER_s GameTimer;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

void NuMtxSetTranslation(NUMTX *m, NUVEC *v);

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x0
    u8 pad0c[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct LEVELDATA_s *current_level; // 0x130
    u8 pad134[0x218];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

extern WORLDINFO_s *WORLD;
struct GameObject_s;
extern f32 FRAMETIME;
GameObject_s *Player_FindByID(i32 id);
extern f32 DEFENDTIME;

void FindPlayerAndSetWeapon(i32 id, i32 weapon) {
    GameObject_s *object = (GameObject_s *)Player_FindByID(id);
    if (object == NULL) {
        return;
    }
    object->weapon_animation = weapon;
    if (weapon != 0) {
        object->weapon_scale = 1.0f;
        if (!object->player_controlled) {
            object->f13e4 = DEFENDTIME;
        }
    } else {
        object->weapon_scale = 0.0f;
    }
}

struct Unk43d6a0GameChar {
    u8 pad00[0x210];
    u32 flags144; // 0x210
    u8 pad214[0x10];
    u32 layer_mask;        // 0x224
    u32 layer_mask_medium; // 0x228
    u32 layer_mask_low;    // 0x22c
    u32 layer_mask_dead;   // 0x230
    u8 pad234[0x4];
    f32 layer_distance_medium; // 0x238
    f32 layer_distance_low;    // 0x23c
};

struct Unk43d6a0Data {
    u8 pad_pad00[0x2];
    u8 pad00[0x28];
    Unk43d6a0GameChar *gc; // 0x2c
    u8 pad_pad30[0x4];
    u8 pad30[0x20];
};

struct Unk43d6a0CharSys {
    u8 pad00[0x20];
    Unk43d6a0Data *char_data; // 0x20
};

struct Unk43d6a0Level {
    u8 pad00[0x149];
    u8 blob_shadow_fade_near; // 0x149
    u8 blob_shadow_fade_far;  // 0x14a
    u8 pad14b;
};

struct Unk43d6a0Obj {
    u8 pad00[0x1e5c];
    f32 distance;       // 0x1e5c
    f32 shadow_opacity; // 0x1e60
    u8 pad1e64[0x34];
    u32 layers;        // 0x1e98
    u32 extra_layers;  // 0x1e9c
    u32 hidden_layers; // 0x1ea0
    u8 lod;            // 0x1ea4
    u8 pad1ea5[0x127];
    i16 *model;          // 0x1fcc
    Unk43d6a0Data *data; // 0x1fd0
    u8 pad1fd4[0x1ff];
    u8 dead; // 0x21d3
};

struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
u32 FUN_00464fa0(u32 bits, struct Unk4269a0Obj *obj);

void FUN_0048dd00(Unk43d6a0Obj *object) {
    Unk43d6a0GameChar *data;
    u32 mask;

    if (GameTimer.update_count != 0 && object->distance < ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_far) {
        if (object->distance > ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_near) {
            object->shadow_opacity = 1.0f - (object->distance - ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_near) /
                                                (((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_far -
                                                 ((Unk43d6a0Level *)WORLD->current_level)->blob_shadow_fade_near);
        } else {
            object->shadow_opacity = 1.0f;
        }
    } else {
        object->shadow_opacity = 0.0f;
    }
    if (GameTimer.update_count > 0) {
        data = object->data->gc;
        if ((data->flags144 & 0x8000) == 0) {
            if (object->dead != 0 && (mask = ((Unk43d6a0CharSys *)apicharsys)->char_data[*object->model].gc->layer_mask_dead) != 0) {
                object->lod = 4;
                object->layers = mask;
            } else if (object->distance > data->layer_distance_low) {
                object->layers = data->layer_mask_low;
                object->lod = 3;
            } else if (object->distance > data->layer_distance_medium) {
                object->layers = data->layer_mask_medium;
                object->lod = 2;
            } else {
                object->layers = data->layer_mask;
                object->lod = 1;
            }
            object->layers = (object->extra_layers | object->layers) & ~object->hidden_layers;
            object->layers = FUN_00464fa0(object->layers, (struct Unk4269a0Obj *)object);
        }
    }
}

struct AddPartParams;
extern struct MagicPartIndy g_unk00ed5a10;
struct PART_s;

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *params);

struct nuhspecial_s;
static f32 NuSinApprox(i32 angle);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 ObjHitObj_Flags(GameObject_s *object);
extern i32 lb1_var_00936e34;
static f32 NuFdiv(f32 a, f32 b);
static f32 NuCosApprox(i32 angle);
void CreatureCrate_Stop(PART_s *part);

struct CC_Part_s {
    u8 pad00[0x1c8];
    u32 f1b4; // 0x1c8
    u8 pad1cc[0x20];
    u32 f1d8; // 0x1ec
    u8 pad1f0[0x40];
    f32 f21c; // 0x230
    u8 pad234[0x24];
    u32 f228; // 0x258
};

void FUN_0048cea0(CC_Part_s *part, f32 elapsed);
i32 FUN_0048cef0(CC_Part_s *part);

struct CC_AddPart_s {
    u8 pad00[0x7];
    numtx_s *matrix; // 0x7
    u8 pad0b[0x4];
    nuvec_s *velocity; // 0xf
    void *obj;         // 0x13
    u8 pad17[0x4];
    f32 f14;     // 0x1b
    f32 f18;     // 0x1f
    f32 gravity; // 0x23
    u8 pad27[0x4];
    nuhspecial_s *special; // 0x2b
    u8 pad2f[0x4];
    u32 flags; // 0x33
    u8 pad37[0x4];
    void *fn34; // 0x3b
    u8 pad3f[0x4d];
    void *fn50; // 0x8c
    u8 pad90[0x4];
    void *fn58; // 0x94
    u8 pad98[0x40];
    f32 time_step; // 0xd8
};

struct CC_Obj_s {
    u8 pad00[0x80];
    nuvec_s v80; // 0x80
    u8 pad8c[0x170];
    u32 f1fc; // 0x1fc
    u8 pad200[0x1ce];
    u8 b3ce; // 0x3ce
    u8 pad3cf;
};

i32 ObjHitObj_Flags(GameObject_s *obj);
int NuSpecialExistsFn(nuhspecial_s *sp);

void CreateCrateDebrisPart(CC_Obj_s *obj, f32 y_offset, f32 arg3) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuFdiv(0, 0);
        NuCosApprox(0);
    }
    nuvec_s velocity = {0.0f, 0.0f, 0.0f};
    numtx_s matrix;
    CC_AddPart_s parameters;
    CC_Part_s *part;
    i32 index = lb1_var_00936e34 ? 0xb4 : 0xcd;
    if (NuSpecialExistsFn(&WORLD->lev_objs[index].special) == 0) {
        return;
    }
    NuMtxSetTranslation(&matrix, &obj->v80);
    matrix.m31 += y_offset;
    parameters = (*(CC_AddPart_s *)&(*(AddPartParams *)&g_unk00ed5a10));
    parameters.matrix = &matrix;
    parameters.velocity = &velocity;
    parameters.f14 = 0.1f;
    parameters.f18 = 0.1f;
    parameters.special = &WORLD->lev_objs[index].special;
    parameters.time_step = FRAMETIME;
    parameters.gravity = -2.0f;
    parameters.flags = 0x313;
    parameters.obj = obj;
    parameters.fn58 = (void *)FUN_0048cef0;
    parameters.fn34 = (void *)FUN_0048cea0;
    parameters.fn50 = (void *)CreatureCrate_Stop;
    part = (CC_Part_s *)((FUN_00a830b0_fn)FUN_00a830b0)((AddPartParams *)&parameters);
    if (part == NULL) {
        return;
    }
    part->f228 = ObjHitObj_Flags((GameObject_s *)obj);
    if (arg3 > 0.0f) {
        part->f21c = arg3;
    } else {
        part->f1b4 = 0;
        part->f1d8 = 0;
        part->f21c = 0.0f;
    }
    obj->f1fc &= ~0x1000;
    obj->b3ce = 3;
}

struct MGO_Obj_s;

struct MGO_Obj_s {
    u8 pad00[0x68];
    nuvec_s velocity; // 0x68
    u8 pad74[0xc];
    nuvec_s v80; // 0x80
    u8 pad8c[0x170];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 13;
            u32 b1fc_13 : 1;
        };

        u8 b1fc;
    };

    u8 pad200[0x57];
    u8 dead; // 0x257
    u8 pad258;
    u8 index; // 0x259
    u8 pad25a[0x11b2];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 24;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
        };
    };

    u8 pad1410[0x1a0];
    i16 id; // 0x15b0
    u8 pad15b2[0x96];
};

#define object ((MGO_Obj_s *)obj)
