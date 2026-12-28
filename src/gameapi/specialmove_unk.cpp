// from lb1 gameapi/specialmove_unk.cpp

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "contextopponent_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <string.h>

// 0x9c bytes per special move (fields as SpecialMoves_Configure parses them).
struct SPECIALMOVE_s {
    i16 attacker_action;       // 0x00
    i16 victim_action;         // 0x02
    i16 attacker_move_action;  // 0x04
    i16 victim_move_action;    // 0x06
    u32 attacker_bits[11];     // 0x08
    u32 victim_bits[11];       // 0x34
    f32 attacker_speed_x;      // 0x60
    f32 attacker_speed_z;      // 0x64
    f32 victim_speed_x;        // 0x68
    f32 victim_speed_z;        // 0x6c
    f32 distance_apart;        // 0x70
    u16 flags;                 // 0x74
    u8 percent_chance;         // 0x76
    u8 layer_bits;             // 0x77
    u8 start_attacker_trans_x; // 0x78
    u8 end_attacker_trans_x;   // 0x79
    u8 start_attacker_trans_z; // 0x7a
    u8 end_attacker_trans_z;   // 0x7b
    u8 start_victim_trans_x;   // 0x7c
    u8 end_victim_trans_x;     // 0x7d
    u8 start_victim_trans_z;   // 0x7e
    u8 end_victim_trans_z;     // 0x7f
    u8 b80;
    u8 b81;
    u8 start_attacker_rot_y; // 0x82
    u8 end_attacker_rot_y;   // 0x83
    i32 d84;
    i32 attacker_rot_dist_y; // 0x88
    i16 sfx;                 // 0x8c
    i16 sfx_delay;           // 0x8e
    f32 min_duration;        // 0x90
    f32 max_duration;        // 0x94
    i8 next_phase;           // 0x98, -1 = single phase
    u8 fps;                  // 0x99
    u8 kill_victim_frame;    // 0x9a
    u8 doomed_sfx;           // 0x9b
};

static SPECIALMOVE_s *SpecialMoves = 0;

extern i32 g_unk0096052c;

i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_) {
    char *obj = (char *)obj_;
    if (obj != 0 && *(char *)(obj + 0x9db) == g_unk0096052c && *(u8 *)(obj + 0x9de) != 0xff) {
        if (*(u16 *)((char *)SpecialMoves + *(char *)(obj + 0x9de) * 0x9c + 0x74) & 0x20) {
            return 1;
        }
    }
    return 0;
}

extern u32 g_unk009623b4;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *, nuvec_s *, f32, f32, i32, u32);

static i32 FUN_008720d0(char *obj, char *other) {
    f32 a[3];
    f32 d[3];
    a[0] = *(f32 *)(obj + 0x5c);
    a[1] = *(f32 *)(obj + 0x1528) * *(f32 *)(obj + 0xa8) + *(f32 *)(obj + 0x60);
    a[2] = *(f32 *)(obj + 0x64);
    if (NuVecDist((nuvec_s *)(other + 0x5c), (nuvec_s *)(obj + 0x5c), (nuvec_s *)d) != 0.0f) {
        if (NewRayCastScaleYMask((nuvec_s *)a, (nuvec_s *)d, 0.0f, 1.0f, 0, g_unk009623b4 | g_unk00aca1f0 | 0x5f)) {
            return 1;
        }
    }
    return 0;
}
