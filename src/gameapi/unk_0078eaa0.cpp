// from lb1 gameapi/gamepads_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
struct FRAME_PAD;

struct nupad_s;
struct GAMEPAD_s;

struct GameObject_s {
    u8 pad00[0x1648];
};

typedef struct nupad_s nupad_s;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x21];
    u8 input_mode;       // 0x25
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x34];
};

extern u16 g_unk01056ba4[2];
extern f32 g_unk01056b90[2];
extern u16 g_unk01056ba0[2];
extern f32 g_unk01056b98[2];
i32 RotDiff(u16 current, u16 target);

struct PlayerObj005a2b30 {
    u8 pad00[0x1730];
    GAMEPAD_s *pad; // 0x1730
};

struct GameObject_s;
extern GameObject_s *Player[8];
extern f32 FRAMETIME;

f32 FUN_0078eaa0(PlayerObj005a2b30 *object) {
    GAMEPAD_s *pad;
    i32 index;
    i32 current_delta;
    i32 previous_delta;
    if (object == (PlayerObj005a2b30 *)Player[0]) {
        index = 0;
    } else if (object == (PlayerObj005a2b30 *)Player[1]) {
        index = 1;
    } else {
        return 0.0f;
    }
    pad = object->pad;
    if (pad->input_magnitude != 0.0f && g_unk01056b98[index] != 0.0f && g_unk01056b90[index] != 0.0f) {
        current_delta = RotDiff(g_unk01056ba4[index], pad->input_angle);
        previous_delta = RotDiff(g_unk01056ba0[index], g_unk01056ba4[index]);
        i32 limit = pad->input_mode == 1 ? 0x6aaa : 0x2000;
        if ((current_delta < 0 && previous_delta < 0 && current_delta > -limit && previous_delta > -limit) ||
            (current_delta > 0 && previous_delta > 0 && current_delta < limit && previous_delta < limit)) {
            return (f32)(((f64)current_delta * (1.0 / 65536.0)) / FRAMETIME);
        }
    }
    return 0.0f;
}
