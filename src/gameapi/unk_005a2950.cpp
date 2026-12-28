// from lb1 gameapi/unk_005a2950.cpp

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamepads_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
i32 RotDiff(u16 current, u16 target);

extern f32 FRAMETIME;

// from saga-pc legoapi/gamepads.cpp
i32 GamePad_Waggle(GAMEPAD_s *pad) {
    if (pad->input_magnitude != 0.0f && abs(RotDiff(pad->previous_input_angle, pad->input_angle)) > 0x2000) {
        return 1;
    }
    if (pad->input_magnitude != 0.0f && pad->previous_input_magnitude == 0.0f) {
        return 1;
    }
    if (pad->input_magnitude == 0.0f && pad->previous_input_magnitude != 0.0f) {
        return 1;
    }
    return 0;
}

extern f32 FRAMETIME;

// from saga-pc legoapi/gamepads.cpp
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet) {
    if (packet->duration > 0.0f) {
        packet->duration -= FRAMETIME;
    }
    if (packet->amount > 0.0f) {
        packet->amount -= FRAMETIME;
    }
    if (packet->active > 0) {
        --packet->active;
    }
}
