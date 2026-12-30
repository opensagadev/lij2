// from lij1 legoapi/gamepads.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
struct WORLDINFO_s;
struct gameobject_s;
struct FRAME_PAD;
i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);
struct GAMEPAD;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80 /* set when a player drops in, cleared when it drops out */

typedef struct PLAYERPACKET {
    u8 pad00[0x84c];
    struct GAMEPAD *pad; // 0x84c
    u8 pad850[0x1b8];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x1fc];

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad200[0x4c];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x024c

    u8 pad24d[0xc97];
    PLAYERPACKET player; // 0xee4
    u8 pad18ec[0x2e0];
} GAMEOBJECT;

extern struct GameObject_s *Player[32];
#define PLAYER(index) (*(GAMEOBJECT **)&Player[index])
extern i32 g_unk01056ac0;

typedef struct FRAME_PAD {
    u8 pad00[0x70];
    u32 digital_buttons; // 0x70
    u8 pad74[0x4];
    u32 digital_buttons_pressed; // 0x78
    u8 pad7c[0x4];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad84[0xc];
    u8 analog_right_x; // 0x90
    u8 pad91[0x8];
    u8 analog_right_y; // 0x99
    u8 analog_left_x;  // 0x9a
    u8 analog_left_y;  // 0x9b
    u8 pad9c[0x10];
} FRAME_PAD;

struct level_data_s;
extern f32 DEFAULTFPS;
extern "C" struct level_data_s *CREDITS_LDATA;
struct PLAYERPACKET;

typedef struct GAMEPAD {
    // size 0x60
    struct FRAME_PAD *bound_pad;
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u32 left_held;       // 0xc
    u32 left_pressed;    // 0x10
    u32 left_previous;   // 0x14
    u32 right_held;      // 0x18
    u32 right_pressed;   // 0x1c
    u32 right_previous;  // 0x20
    u8 input_ready;      // 0x24
    u8 pad25[0x3b];
} GAMEPAD;

extern "C" GAMEPAD GamePadStorage[64];

typedef struct WORLDINFO_s {
    u8 pad00[0x130];
    struct level_data_s *current_level; // 0x130
    u8 pad134[0x5200];
} WORLDINFO;

extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void);

void FUN_0078ee80(struct GameObject_s *);
typedef void (*FUN_0078ee80_fn)(GAMEOBJECT *object);

void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(void *pad, i32 frames, i32 ignored);

extern "C" i32 readpads_always;

void NewRumble(struct nupad_s *, float, int);
typedef void (*NewRumble_fn)(void *pad, f32 strength, i32 ignored);

void NewBuzz(struct nupad_s *, float, int);
typedef void (*NewBuzz_fn)(void *pad, f32 duration, i32 ignored);

extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_DLEFT;
extern "C" u32 GAMEPAD_DRIGHT;
void FUN_0078ed80(f32 strength, f32 duration, i32 frames, i32 player_index);
extern "C" u32 GAMEPAD_START;
extern "C" i32 ReadPad(i32 port);
extern "C" FRAME_PAD *pActivePad;
extern "C" void DieRumble(GAMEOBJECT *);

enum LEVEL_FLAGS {
    LEVEL_CONFIG_LOADED = 0x1,                   /* set once the level's config file has been read */
    LEVEL_GAMEPLAY = 0x2,                        /* a playable level: AI and gizmos load (status_level clears it) */
    LEVEL_TERRAIN = 0x8,                         /* the level has terrain (status_level clears it) */
    LEVEL_FLAT_TERRAIN = 0x10,                   /* flat_terrain */
    LEVEL_INTRO = 0x20,                          /* intro_level */
    LEVEL_MIDTRO = 0x40,                         /* midtro_level, cutscene_level */
    LEVEL_OUTRO = 0x80,                          /* outro_level */
    LEVEL_FIX_STROBING_ANIMS = 0x100,            /* fix_strobing_anims */
    LEVEL_TEST = 0x200,                          /* test_level */
    LEVEL_STATUS = 0x400,                        /* status_level */
    LEVEL_DOUBLE_SCORE = 0x800,                  /* double_score */
    LEVEL_METAL = 0x1000,                        /* metal */
    LEVEL_SHOW_COIN_TOTAL = 0x2000,              /* story levels of an episode: Super Story draws the coin total */
    LEVEL_CAMERA_RAIN = 0x4000,                  /* camera_rain */
    LEVEL_TERRAIN_RAIN = 0x8000,                 /* terrain_rain */
    LEVEL_NEWGAME = 0x10000,                     /* newgame_level */
    LEVEL_LOADGAME = 0x20000,                    /* loadgame_level */
    LEVEL_IN_SPACE = 0x40000,                    /* in_space */
    LEVEL_PICKUPS_TO_PANEL = 0x80000,            /* pickups_to_panel */
    LEVEL_FORGET_TAKEOVERS = 0x100000,           /* forget_takeovers */
    LEVEL_NARROW_SOCKS = 0x200000,               /* narrow_socks */
    LEVEL_OVERRIDE_NO_PICKUP_GRAVITY = 0x400000, /* override_nopickupgravity */
    LEVEL_HIDE_ICONS = 0x800000                  /* hidden_icons off */
};

typedef struct level_data_s {
    u8 pad00[0x62];
    i16 index; // 0x62
    u32 flags; // 0x64
    u8 pad68[0xe0];
} LEVELDATA;

extern struct LEVELDATA_s *TITLES_LDATA;
extern "C" GAMEOBJECT *player;
extern "C" void NuSound3AddRumble(void *, f32, i32, f32, f32);
extern GAMEPAD GamePadStorage[64];

void NewRumble(struct nupad_s *pad_, f32 strength, i32 ignored) {
    void *pad = (void *)pad_;
    i32 amount;
    if (pad != NULL) {
        amount = (i32)(strength * 255.0);
        if (amount > 255) {
            amount = 255;
        }
        NuSound3AddRumble(pad, 0.0f, amount, 0.0f, strength);
    }
}

void NewBuzz(struct nupad_s *pad_, f32 duration, i32 ignored) {
    void *pad = (void *)pad_;
    if (pad != NULL) {
        NuSound3AddRumble(pad, duration, 0, 0.0f, 0.0f);
    }
}

void FUN_0078ed40(int *pad_, i32 frames, i32 ignored) {
    void *pad = (void *)pad_;
    if (pad != NULL) {
        NuSound3AddRumble(pad, (f32)frames / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
}

void FUN_0078ed80(f32 strength, f32 duration, i32 frames, i32 player_index) {
    i32 index;
    GAMEOBJECT *object;

    if (frames > 0) {
        f32 rounded_duration = (f64)frames / DEFAULTFPS;
        if (rounded_duration > duration) {
            duration = rounded_duration;
        }
    }
    for (index = 0; index < 32; index++) {
        object = PLAYER(index);
        if (object != NULL && (*(u32 *)((u8 *)object + 0x4c) & 0x100) != 0 && object->player.pad->bound_pad != NULL) {
            NuSound3AddRumble(object->player.pad->bound_pad, duration, (i32)((f64)strength * 255.0), 0.0f, strength);
        }
    }
}

void DieRumble(GAMEOBJECT *object) {
    if (object != NULL && (*(u32 *)((u8 *)object + 0x4c) & 0x100) != 0) {
        ((NewRumble_fn)NewRumble)(object->player.pad->bound_pad, 1.0f, 0);
        ((NewBuzz_fn)NewBuzz)(object->player.pad->bound_pad, 0.1f, 0);
    }
}

void FUN_0078ee80(struct GameObject_s *object_) {
    GAMEOBJECT *object = (GAMEOBJECT *)object_;
    FRAME_PAD *pad;
    if (object != NULL && (*(u32 *)((u8 *)object + 0x4c) & 0x100) != 0) {
        ((NewRumble_fn)NewRumble)(object->player.pad->bound_pad, 0.5f, 0);
        pad = object->player.pad->bound_pad;
        if (pad != NULL) {
            NuSound3AddRumble(pad, 2.0f / DEFAULTFPS, 0, 0.0f, 0.0f);
        }
    }
}

extern i32 (*GamePads_IgnoreInputFn)(void);
extern FRAME_PAD *pActivePad;
extern i32 readpads_always;
extern u32 GAMEPAD_START;

// from lb1 gameapi/gamepads_unk.cpp
#include <stdlib.h>
class FadeBase;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

float NuFmod(float a, float b);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_0078f870(i32 angle) {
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
    return FUN_0078f870(angle + 0x4000);
}

struct nupad_s;

typedef struct FRAME_PADLb1 {
    u8 pad00[0x80];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad84[0x20];
} FRAME_PADLb1;

struct FADETYPE {
    i32 type;
};

extern i32 CUTSTOPGAME;
extern i32 NewMode;
extern i32 Paused;
extern i32 g_unk0105c214;
struct GAMEPAD_s;

struct GameObject_s {
    u8 pad00[0x1f8];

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

    u8 pad141c[0x22c];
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

typedef struct LEVELDATA_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATALb1;

typedef struct nupad_s nupad_s;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PADLb1 *bound_pad; // 0x00
        struct nupad_s *pad;            // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x20];
    u8 input_ready; // 0x24
    u8 pad25[0x3b];
};

extern GAMEPAD_s GamePad[64];
extern i32 (*g_unk01056bc0)(void *);
struct GameObject_s;
static f32 NuFabs(f32 f);

__declspec(noinline) void FUN_0078ed80(float strength, float duration, i32 frames, i32);

static f32 FUN_0078f870(i32 angle);
static f32 NuCosApprox(i32 angle);
void NewRumble(nupad_s *pad, float strength, i32);
void FUN_0078ed80(float strength, float duration, i32 frames, i32);

void ConstantRumble(GameObject_s *object, float strength, float phase) {
    phase = NuFmod(phase + GameTimer.time_elapsed, 1.25f);
    f32 weight;
    if (phase < 1.0f) {
        weight = 1.0f - NuFabs(NuCosApprox(-(i32)(phase * -32768.0f)));
    } else {
        weight = 0.0f;
    }
    strength = weight * strength;
    if (object != 0) {
        if (object->b1fc & 0x80) {
            NewRumble(object->p112c->pad, strength, 0);
        }
    } else {
        FUN_0078ed80(strength, 0.0f, 0, 0);
    }
}

i32 GetMenuID();
extern i32 g_unk00ecbd2c;
extern i32 g_unk00ecbd38;
extern LEVELDATALb1 *NewLData;
struct FADETYPE;

struct FADEINFO_s {
    u8 pad00[0x4];
    f32 fade; // 0x4
    u8 pad08[0x8];
    u32 flags; // 0x10
};

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
extern i32 MiniCutCam;

struct PlrA {
    u8 pad00[0xc0];
    u32 flags7c; // 0xc0
};

struct PlrB {
    u8 pad00[0x64];
    u32 flags64; // 0x64
};

struct PlrView {
    u8 pad00[0x130];
    PlrB *b; // 0x130
    PlrA *a; // 0x134
};

void PauseGame(i32 pad_index);

void FUN_0078f040(i32 pad, PlrView *plr) {
    if (Paused != 0) {
        return;
    }
    i32 menu = GetMenuID();

    if (GamePad[pad].input_ready == 0) {
        return;
    }
    if ((GamePad[pad].bound_pad->flags & 4) != 0) {
        return;
    }
    if (g_unk00ecbd2c != -1 && menu == g_unk00ecbd2c) {
        return;
    }
    if (g_unk00ecbd38 != -1 && menu == g_unk00ecbd38) {
        return;
    }
    if (NewMode != 0 || NewLData != 0) {
        return;
    }
    if (FadeSys.fade != 0.0f) {
        return;
    }
    if (g_unk01056bc0 != 0 && g_unk01056bc0(plr) != 0) {
        return;
    }
    if (MiniCutCam != 0 && MiniCutCam != 3) {
        return;
    }
    if (plr->a != 0 && (plr->a->flags7c & 2) != 0) {
        return;
    }
    if ((plr->b->flags64 & 0xe0) != 0) {
        return;
    }
    if (GetMenuID() != -1 || CUTSTOPGAME != 0 || g_unk0105c214 != 0) {
        return;
    }
    PauseGame(pad);
}

i32 ReadPad(i32 port) {
    GAMEPAD *gamepad = &GamePadStorage[port];
    FRAME_PAD *pad = gamepad->bound_pad;
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    i32 mode;
    f32 axis_x;
    f32 axis_y;
    if (GamePads_IgnoreInputFn != NULL && GamePads_IgnoreInputFn() != 0) {
        mode = 1;
    } else if (readpads_always != 0 || world == NULL || world->current_level == NULL ||
               world->current_level == (*(LEVELDATA **)&TITLES_LDATA) || world->current_level == CREDITS_LDATA ||
               (world->current_level->flags & LEVEL_STATUS) != 0) {
        mode = 2;
    } else {
        mode = 1;
        if (port < g_unk01056ac0 && PLAYER(port) != NULL) {
            mode = 2;
            if ((PLAYER(port)->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
                mode = 3;
            }
        }
    }

    gamepad->left_held = 0;
    gamepad->left_pressed = 0;
    gamepad->right_held = 0;
    gamepad->right_pressed = 0;
    gamepad->buttons_held = 0;
    gamepad->buttons_pressed = 0;
    if (pad == NULL || GamePadReadBackend(pad, 0) == 0) {
        if (mode != 1) {
            mode = 0;
        }
    } else if (mode != 1) {
        if (mode == 3) {
            gamepad->buttons_pressed |= pad->digital_buttons_pressed & GAMEPAD_START;
        } else {
            gamepad->left_held = 0;
            axis_x = pad->analog_left_x - 127.5;
            if (axis_x < -85.0f) {
                gamepad->left_held = GAMEPAD_DLEFT;
            } else if (axis_x > 85.0f) {
                gamepad->left_held = GAMEPAD_DRIGHT;
            }
            axis_y = pad->analog_left_y - 127.5;
            if (axis_y < -85.0f) {
                gamepad->left_held |= GAMEPAD_DUP;
            } else if (axis_y > 85.0f) {
                gamepad->left_held |= GAMEPAD_DDOWN;
            }
            gamepad->left_pressed = (gamepad->left_previous ^ gamepad->left_held) & gamepad->left_held;
            gamepad->left_previous = gamepad->left_held;
            gamepad->right_held = 0;
            axis_x = pad->analog_right_x - 127.5;
            if (axis_x < -85.0f) {
                gamepad->right_held = GAMEPAD_DLEFT;
            } else if (axis_x > 85.0f) {
                gamepad->right_held = GAMEPAD_DRIGHT;
            }
            axis_y = pad->analog_right_y - 127.5;
            if (axis_y < -85.0f) {
                gamepad->right_held |= GAMEPAD_DUP;
            } else if (axis_y > 85.0f) {
                gamepad->right_held |= GAMEPAD_DDOWN;
            }
            gamepad->right_pressed = (gamepad->right_previous ^ gamepad->right_held) & gamepad->right_held;
            gamepad->right_previous = gamepad->right_held;
            gamepad->input_ready = 1;
            gamepad->buttons_held = pad->digital_buttons;
            gamepad->buttons_pressed = pad->digital_buttons_pressed;
            pActivePad = gamepad->bound_pad;
        }
    }
    return mode;
}
