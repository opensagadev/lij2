// from lb1 gameapi/unk_0059f140.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct LEVELDATA_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATA;

struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct WORLDINFO_s {
    u8 pad00[0x12c];
    struct LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x5298];
};

int qrand(void);

struct Unk_GameObject54_24 {
    u8 pad00[0x204];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    };

    u8 pad208[0x8];

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    };

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    };

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 21;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    };

    u8 pad21c[0x6e];
    i16 sfx_die; // 0x28a
    u8 pad28c[0x2];
    i16 sfx_doomed; // 0x28e
    i16 sfx_grunt;  // 0x290
    i16 s1a8;       // 0x292
    u8 pad294[0x14];
    i16 s1ba; // 0x2a8
    i16 s1bc; // 0x2aa
    i16 s1be; // 0x2ac
    i16 s1c0; // 0x2ae
    i16 s1c2; // 0x2b0
    u8 pad2b2[0x2];
};

struct Unk_GameObject54 {
    u8 pad00[0x10];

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

    u8 pad14[0x18];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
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

    u8 pad50[0x1d];
    i8 ground_flags; // 0x6d
    u8 pad6e;
    u8 b259; // 0x6f
    u8 pad70[0x244];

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

    u8 pad2b8[0x59c];
    i16 character_context; // 0x854
    u8 pad856[0x6];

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

    u8 pad860[0x100c];
    f32 f1228; // 0x186c
    u8 pad1870[0x1cc];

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

    u8 pad1d04[0x2cc];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x1c];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0xf4];
    nuvec_s lower_position; // 0x20f0
    u8 pad20fc[0x8d];
    u8 is_underwater;    // 0x2189
    u8 intersects_water; // 0x218a
    u8 b254;             // 0x218b
};

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

extern TIMER_s GameTimer;
struct GAMEAUDIO;
extern WORLDINFO_s *WORLD;
extern struct SfxTableIndy *g_unk00ec5980;
void lb1_fn_PlaySfxById(i32 sfx_id, nuvec_s *position);

struct GAMEAUDIO {
    u8 pad00[0x8];
    i16 sfx_ids[201]; // 0x8
    u8 pad19a[0x2];
};

void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);
extern f32 FRAMETIME;
extern f32 g_unk00ec5988;
extern i32 g_unk00ec6f28;
extern i32 g_unk0105d0f8;
f32 SeekLinearF(f32 current, f32 target, f32 step);

void lb1_fn_PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

struct PlayJumpObj {
    u8 pad00[0x1fd0];

    struct {
        u8 p[4];
        u32 model_flags;
    } *character_data;

    u8 pad1fd4[0x11c];
    nuvec_s lower_position; // 0x20f0
};

extern void (*ExtraDieSfxFn)(GameObject_s *object);

void EngineNoiseCode(GameObject_s *obj, i32 flag, i32 amount) {
    if ((*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x4e0) == 0) {
        Unk_GameObject54_24 *chr = obj->p54->p24;
        i32 sfx = chr->s1a8;
        if (sfx != -1) {
            f32 target = (f32)amount;
            f32 lo;
            f32 rate;
            if ((chr->b14c & 0x20) != 0) {
                lo = 0.0f;
                rate = 2.0f;
            } else {
                lo = 0.5f;
                rate = 1.0f;
            }
            if (g_unk0105d0f8 != 0 && obj->ground_flags == 0) {
                target = 1.0f;
            } else if (target > 1.0f) {
                target = 1.0f;
            }
            f32 cur = SeekLinearF(obj->f1228, target, FRAMETIME * rate);
            obj->f1228 = cur;
            f32 volume = (1.0f - lo) * cur + lo;
            f64 k = (f64)0.6f;
            if ((obj->b1fc & 0x80) == 0) {
                volume = volume * k;
            }
            f32 base = cur * (f64)0.4f + k;
            f32 fv = ((f64)obj->b259 / 63.0 * (f64)0.05f - (f64)0.025f) + base;
            f32 pitch = ((f32)qrand() * 1.5259021893143654e-05 * (f64)0.03f + (f64)0.985f) * fv;
            if ((g_unk00ec6f28 != -1 && obj->character_context == g_unk00ec6f28) || (g_unk0105d0f8 != 0 && obj->ground_flags == 0)) {
                pitch = g_unk00ec5988 * pitch;
            }
            lb1_fn_PlaySfxByIdAndSetVolumeAndPitch(sfx, &obj->collision_position, volume, pitch);
        }
        sfx = obj->p54->p24->s1c2;
        if (sfx != -1 && flag == 0 && GameTimer.time_elapsed != 0.0f) {
            lb1_fn_PlaySfxById(sfx, &obj->collision_position);
        }
    }
}

void PlayJumpSfx(GameObject_s *object_, i32 type) {
    PlayJumpObj *object = (PlayJumpObj *)object_;
    i32 sfx;
    const u32 flags = object->character_data->model_flags;
    if ((flags & 0x40) != 0) {
        sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[1];
    } else if ((flags & 8) != 0) {
        switch (type) {
            case 0:
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[2];
                break;
            case 1:
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[3];
                break;
            case 3:
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[4];
                break;
            case 4:
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[5];
                break;
            case 2:
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[6];
                break;
            default:
                return;
        }
    } else {
        sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0];
    }
    if (sfx != -1) {
        if ((((u8 *)object)[0x1fc] & 0x80) == 0 && (*(u32 *)((u8 *)object + 0x140c) & 0x80000000) == 0) {
            PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
        } else {
            lb1_fn_PlaySfxById(sfx, &object->lower_position);
        }
    }
}

void PlayGruntSfx(GameObject_s *object) {
    if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000) || object->b254) {
        Unk_GameObject54 *character = object->p54;
        Unk_GameObject54_24 *game_character = character->p24;
        i16 configured_sfx = game_character->sfx_grunt;
        i32 sfx;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x4000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x4000))) {
            sfx = configured_sfx;
        } else if (character->model_flags & 0x40000000) {
            sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x1f];
        } else {
            if ((character->model_flags & 0x4002010) || (game_character->flags14c & 0x400)) {
                return;
            }
            if (object->flags1414 & 0x4000) {
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x20];
            } else {
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x21];
            }
        }
        if (sfx != -1) {
            lb1_fn_PlaySfxById(sfx, &object->collision_position);
        }
    }
}

i32 PlayDoomedSfx(GameObject_s *object) {
    if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000) || object->b254) {
        Unk_GameObject54_24 *game_character = object->p54->p24;
        i16 configured_sfx = game_character->sfx_doomed;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x4000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x4000))) {
            lb1_fn_PlaySfxById(configured_sfx, &object->collision_position);
            return 1;
        }
    }
    return 0;
}

void PlayDieSfx(GameObject_s *object) {
    if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000) || object->b254) {
        Unk_GameObject54 *character = object->p54;
        Unk_GameObject54_24 *game_character = character->p24;
        i16 configured_sfx = game_character->sfx_die;
        i32 sfx;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x4000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x4000))) {
            sfx = configured_sfx;
        } else if (game_character->flags13c & 0x800) {
            sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x25];
        } else if (character->model_flags & 0x2000) {
            if (game_character->flags14c & 0x4000) {
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x26];
            } else if (game_character->flags14c & 0x2000) {
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x27];
            } else {
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x25];
            }
        } else if (character->model_flags & 0x4000000) {
            sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x28];
        } else if (character->model_flags & 0x10) {
            sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x29];
        } else if (character->model_flags & 0x40000000) {
            sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x2a];
        } else {
            if (game_character->flags14c & 0x400) {
                goto extra;
            }
            if (object->flags1414 & 0x4000) {
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x2b];
            } else {
                sfx = (*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[0x2c];
            }
        }
        if (sfx != -1) {
            lb1_fn_PlaySfxById(sfx, &object->collision_position);
        }
    extra:
        if (ExtraDieSfxFn != 0) {
            ExtraDieSfxFn(object);
        }
    }
}
