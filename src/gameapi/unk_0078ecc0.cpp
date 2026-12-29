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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);
struct GAMEPAD;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80 /* set when a player drops in, cleared when it drops out */
#pragma pack(push, 1)
#pragma pack(pop)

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

extern "C" struct gameobject_s *Player[8];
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
#pragma pack(push, 1)
#pragma pack(pop)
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
    for (index = 0; index < 8; index++) {
        object = Player[index];
        if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->player.pad->bound_pad != NULL) {
            NuSound3AddRumble(object->player.pad->bound_pad, duration, (i32)((f64)strength * 255.0), 0.0f, strength);
        }
    }
}

void DieRumble(GAMEOBJECT *object) {
    if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        ((NewRumble_fn)NewRumble)(object->player.pad->bound_pad, 1.0f, 0);
        ((NewBuzz_fn)NewBuzz)(object->player.pad->bound_pad, 0.3f, 0);
    }
}

void FUN_0078ee80(struct GameObject_s *object_) {
    GAMEOBJECT *object = (GAMEOBJECT *)object_;
    FRAME_PAD *pad;
    if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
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
        if (port < g_unk01056ac0 && Player[port] != NULL) {
            mode = 2;
            if ((Player[port]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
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
