// from lb1 gameapi/unk_006573a0.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/sfx_id.h"
#include "emptystring_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nufile/nufpar.h"
#include <stddef.h>
#include <string.h>

// TCS layout, from saga-pc legoapi/pulses.cpp
typedef struct PULSE {    // size 0x34
    nuhspecial_s special; // 0x00
    f32 on_time;          // 0x0c
    f32 off_time;         // 0x10
    f32 timer;            // 0x14
    f32 start_wait;       // 0x18
    u16 active;           // 0x1c
    u16 disabled;         // 0x1e
    char gizmo_name[16];  // 0x20
    void *gizmo;          // 0x30
} PULSE;

// TCS layout, from saga-pc legoapi/pulses.cpp
struct level_sfx_pulse_prefix_s {    // size 0x20
    PULSE *pulses;                   // 0x00
    u16 pulse_count;                 // 0x04
    i16 sfx_turn_on;                 // 0x06
    i16 sfx_turn_off;                // 0x08
    i16 sfx_on_loop;                 // 0x0a
    i16 sfx_off_loop;                // 0x0c
    i16 sfx_hit_player;              // 0x0e
    f32 collide_radius;              // 0x10
    f32 hit_direction_line;          // 0x14
    f32 hit_direction_radius_origin; // 0x18
    i16 debris_hit_player;           // 0x1c
    u8 radial_hit_direction;         // 0x1e
    u8 unknown_1f;                   // 0x1f
};

// TCS layout, from saga-pc legoapi/items/fx/pulses.h
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// from saga-pc legoapi/pulses.cpp
void Pulses_AddSfx(LEVEL_SFX_PULSE *system, i32 *ids, i32 *count, i32 capacity) {
    if (system == NULL) {
        return;
    }
    if (system->sfx_on_loop != -1) {
        AddLevelSfxFromId(system->sfx_on_loop, ids, count, capacity);
    }
    if (system->sfx_off_loop != -1) {
        AddLevelSfxFromId(system->sfx_off_loop, ids, count, capacity);
    }
    if (system->sfx_turn_on != -1) {
        AddLevelSfxFromId(system->sfx_turn_on, ids, count, capacity);
    }
    if (system->sfx_turn_off != -1) {
        AddLevelSfxFromId(system->sfx_turn_off, ids, count, capacity);
    }
    if (system->sfx_hit_player != -1) {
        AddLevelSfxFromId(system->sfx_hit_player, ids, count, capacity);
    }
}
