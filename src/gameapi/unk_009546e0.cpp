// from lb1 gameapi/unk_005e4dd0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct Unk5e5570P24;
struct Unk_GameObject54_24;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct Unk_GameObject54 {
    u8 pad00[0x4];

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
        };
    };

    u8 pad08[0x1c];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x18];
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

    u8 pad50[0x1e];
    char b257; // 0x6e
    u8 b259;   // 0x6f
    u8 pad70[0x1e];
    nuvec_s position; // 0x8e
    u8 pad9a[0x216];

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

    u8 pad2b4[0x46c];
    nuvec_s contact_normal; // 0x720
    u8 pad72c[0x100];

    union {
        void *context_object;          // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;   // 0x9bc
        struct GIZPANEL_s *gizpanel;   // 0x9bc
        struct GRAPPLE_s *grapple;     // 0x9bc
        struct LEDGE_s *ledge;         // 0x9bc
        struct LEVER_s *lever;         // 0x9bc
        struct SIGNAL_s *signal;       // 0x9bc
        struct TECHNO_s *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope; // 0x9bc
        struct TUBE_s *tube;           // 0x9bc
        struct ZIPUP_s *zipup;         // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad830[0x28];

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

    u8 pad85c[0x11dc];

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

    u8 pad1a40[0x264];
    nuvec_s *context_target_position; // 0x1ca4
    u8 pad1ca8[0x48];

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

    u8 pad1d00[0x1c4];
    i16 character_id; // 0x1ec4
    u8 pad1ec6[0x16];
    u8 contact_count; // 0x1edc
    u8 pad1edd[0xef];
    Unk_GameObject54 *p54; // 0x1fcc
    u8 pad1fd0[0x1c];
    nuvec_s collision_position; // 0x1fec
    u8 pad1ff8[0x130];
    f32 radius; // 0x2128
    f32 height; // 0x212c
    u8 pad2130[0x18];
    nuvec_s v200; // 0x2148
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct nuvec_s;
typedef struct nuvec_s NUVEC;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x47a0];
    struct TUBE_s *tubes; // 0x47a0
    i32 tube_count;       // 0x47a4
    u8 pad47a8[0xc20];
};

extern "C" f32 FUN_009547d0(f32 f);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_00954c80(i32 angle) {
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
    return FUN_00954c80(angle + 0x4000);
}

i32 FUN_00954b40(f32 dx, f32 dy);
extern i32 g_unk00ec6e10;

struct GameObject_s;
static f32 NuFabs(f32 f);
static f32 FUN_00954c80(i32 angle);
static f32 NuCosApprox(i32 angle);

typedef struct TUBE_s {
    u8 pad00[0x3c];
    nuvec_s position; // 0x3c
    u8 pad48[0x40];
    u32 special[3]; // 0x88
    f32 f28;        // 0x94
    f32 height;     // 0x98
    f32 radius;     // 0x9c
    u8 pada0[0x4];
    f32 top; // 0xa4
    u8 pada8[0x4];
    f32 f40;         // 0xac
    u8 active : 1;   // 0xb0
    u8 visible : 1;  // 0xb0
    u8 b2 : 1;       // 0xb0
    u8 reversed : 1; // 0xb0
    u8 b4 : 1;       // 0xb0
    u8 b5 : 1;       // 0xb0
    u8 padb1[0x3];
    u32 occupied_object_masks[2]; // 0xb4
} TUBE;

int NuSpecialExistsFn(nuhspecial_s *sp);
void Tubes_Update(void *world, void *unused, f32 dt);

struct BitsObj005e57f0 {
    u8 pad00[0x48];
    u32 bits[1]; // 0x48
};

struct Unk005e54c0A {
    u8 pad00[0x30];
    f32 f30; // 0x30
    u8 pad34[0x4];
    f32 f38; // 0x38
    u8 pad3c[0x54];
    f32 f90; // 0x90
    u8 pad94[0x8];
    f32 f9c; // 0x9c
    u8 pada0[0x40];
    f32 fe0; // 0xe0
};

struct Unk005e54c0B {
    u8 pad00[0x3c];
    f32 f1c; // 0x3c
    f32 f20; // 0x40
    f32 f24; // 0x44
    u8 pad48[0x50];
    f32 f30; // 0x98
    u8 pad9c[0x8];
    f32 f38; // 0xa4
    u8 pada8[0x8];
    u32 flags; // 0xb0
};

struct Unk5e5570P54 {
    u8 pad00[0x24];
    Unk5e5570P24 *p24; // 0x24
};

struct Unk5e5570Obj {
    u8 pad00[0x54];
    Unk5e5570P54 *p54; // 0x54
    u8 pad58[0x28];
    f32 x80; // 0x80
    f32 y80; // 0x84
    f32 z80; // 0x88
    u8 pad8c[0xf0];
    f32 f17c; // 0x17c
    u8 pad180[0x8];
    f32 f188; // 0x188
    u8 pad18c[0x50];
    f32 radius; // 0x1dc
};

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern i32 g_unk00ec6e0c;

struct Unk5e5a20Link {
    u8 pad00[0xb0];
    u32 flags; // 0x44
};

struct Unk5e5a20Obj {
    u8 pad00[0x830];
    Unk5e5a20Link *link; // 0x830
    u8 pad834[0x1e];
    signed char slot; // 0x852
    u8 pad853[0x189];
};

struct GAMECHARACTERDATA_s {
    u8 pad00[0x24b];
    u32 flags144; // 0x24b
    u8 pad24f;
};

extern GAMECHARACTERDATA_s *GCDataList;
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

i32 FUN_00955190(Unk005e54c0A *a, Unk005e54c0B *b, f32 *out, i32 force) {
    if (a == 0 || b == 0 || (b->flags & 0x8)) {
        return 0;
    }
    if (force == 0) {
        if (a->f9c < b->f20) {
            return 0;
        }
        if (a->f90 > b->f38) {
            return 0;
        }
    }
    f32 dx = a->f30 - b->f1c;
    f32 dz = a->f38 - b->f24;
    f32 d2 = dx * dx + dz * dz;
    f32 r = a->fe0 + b->f30;
    if (d2 > r * r) {
        return 0;
    }
    if (out != 0) {
        *out = d2;
    }
    return 1;
}

i32 FUN_00955250(Unk5e5570Obj *player, TUBE *tube, f32 *out, i32 force);

void FUN_00954680(struct SOCK_s *, int);
typedef void (*FUN_00954680_fn)(BitsObj005e57f0 *o, i32 idx);

int FUN_009546b0(struct SOCK_s *, int);
typedef i32 (*FUN_009546b0_fn)(BitsObj005e57f0 *o, i32 idx);

int FUN_009546e0(Unk5e5a20Obj *o) {
    if (g_unk00ec6e0c != -1 && *(i16 *)((u8 *)o + 0x854) == g_unk00ec6e0c && o->link != 0 && (o->link->flags & 0x4) == 0) {
        return 1;
    }
    if (g_unk00ec6e10 != -1 && *(i16 *)((u8 *)o + 0x854) == g_unk00ec6e10 && o->link != 0) {
        return 1;
    }
    return 0;
}

void Tubes_Update(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TUBE *tube;
    i32 i;
    i32 j;
    if (world == NULL || world->tubes == NULL) {
        return;
    }
    tube = world->tubes;
    for (i = 0; i < world->tube_count; ++i, ++tube) {
        if (NuSpecialExistsFn((nuhspecial_s *)tube->special)) {
            tube->position = *NuSpecialGetDrawPos((nuhspecial_s *)tube->special);
        }
        if (tube->f40 > 0.0f) {
            tube->f40 -= dt;
        }
        if (tube->f40 < 0.0f) {
            tube->f40 = 0.0f;
        }
        if (tube->b2 && tube->active && tube->visible) {
            GameObject_s *object;
            GameAudio_PlaySfx(0x43, &tube->position, 0, 0);
            object = (GameObject_s *)Obj;
            for (j = 0; j < HIGHGAMEOBJECT; ++j, ++object) {
                f32 distance;
                f32 tx;
                f32 tz;
                f32 inverse;
                u16 angle;
                if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 || object->b257 != 0 || !(object->p54->b4 & 0x10) ||
                    (GCDataList[object->character_id].flags144 & 0x100000)) {
                    continue;
                }
                if (FUN_00955250((Unk5e5570Obj *)object, tube, &distance, 0) == 0) {
                    continue;
                }
                nuvec_s *object_pos = &object->collision_position;
                tx = tube->position.x - object_pos->x;
                tz = tube->position.z - object_pos->z;
                angle = (u16)FUN_00954b40(tx, tz);
                object->v200.x = FUN_00954c80(angle);
                object->v200.z = NuCosApprox(angle);
                object->context_target_position = &tube->position;
                if (((FUN_009546b0_fn)FUN_009546b0)((BitsObj005e57f0 *)tube, object->b259) != 0 || object->contact_count == 0 ||
                    !(distance < 0.1224999949336052)) {
                    continue;
                }
                f32 ny = NuFabs(object->contact_normal.y);
                if (ny < FUN_00954c80(0x78e3)) {
                    inverse = 1.0f / FUN_009547d0(distance);
                    tx *= inverse;
                    tz *= inverse;
                    if (tx * object->contact_normal.x + tz * object->contact_normal.z < -FUN_00954c80(0x471c)) {
                        GameAudio_PlaySfx(0x43, object_pos, GameAudio_GetPlrSfxBits(object), 0);
                        ((FUN_00954680_fn)FUN_00954680)((BitsObj005e57f0 *)tube, object->b259);
                    }
                }
            }
        }
        memset(tube->occupied_object_masks, 0, sizeof(tube->occupied_object_masks));
    }
}
