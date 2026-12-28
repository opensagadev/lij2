// from lb1 gameapi/parts_unk.cpp

#include <stddef.h>
#include "../nu2api/numath/nuvec.h"
void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position, NUVEC *emitter_momentum, NUVEC *particle_momentum, i32 count);

#include "../nu2api/numusic/debris_types.h"

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position, NUVEC *emitter_momentum, NUVEC *particle_momentum, i32 count);

i32 CreateScaledEffect(i32 effect_index, f32 requested_scale);

// from saga legoapi/render/fx/parts.cpp
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position, NUVEC *orientation, NUVEC *momentum, i32 count, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddFiniteShotDebrisEffect2(key, scaled, position, orientation, momentum, count);
    }
}

extern debris_key_s *debkeydata;

struct NUSOUNDINFO;

extern "C" {
    extern NUSOUNDINFO *g_soundInfo;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void AddFiniteShotDebrisEffectUserData(i32 *handle, i32 effect, NUVEC *position, i32 count, void *user_data) {
    AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
    if (*handle != -1) {
        debkeydata[*handle].user_data = user_data;
    }
}
