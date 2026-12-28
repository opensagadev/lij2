// from lb1 nu2api/nusound/nusound3_include_unk.cpp

#include "../../batman/leveldata_unk.h"
#include "../../batman/worldinfo_unk.h"
#include "../../gameapi/gamecamera_unk.h"
#include "../gamelib/socksys_unk.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nurand.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec_api.h"
#include "../numusic/numusic_unk.h"
#include "../numusic/sfx_id.h"
#include "nusound_types.h"

struct NARROWSOCKEXCEPTION {
    const char *level_name; // 0x0
    i16 level_index;        // 0x4
    i16 sock_index;         // 0x6
    f32 start_distance;     // 0x8
    f32 end_distance;       // 0xc
};

extern GAMECAMERA_s g_unk00a96130;
extern GAMECAMERA_s *GameCam;

GAMECAMERA_s g_unk00a96130 = {0};

static NARROWSOCKEXCEPTION *NarrowSockException = 0;

i32 g_unk01059de4 = 0;

extern i32 VehicleArea;
extern WORLDINFO_s *WORLD;
struct LEVELDATA_s;
struct GameObject_s;
extern GameObject_s *Player[8];
struct LEVELDATA_s;

void FUN_007f3720(NUVEC *center, NUVEC *player_a, NUVEC *player_b, NUVEC *reference) {
    f32 distances[2];
    f32 blend;
    distances[0] = NuVecDist(reference, player_a, 0);
    distances[1] = NuVecDist(reference, player_b, 0);
    blend = distances[0] / (distances[1] + distances[0]);
    center->x = (player_b->x - player_a->x) * blend + player_a->x;
    center->y = (player_b->y - player_a->y) * blend + player_a->y;
    center->z = (player_b->z - player_a->z) * blend + player_a->z;
}

LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);

void NarrowSockExceptions_Init(NARROWSOCKEXCEPTION *exceptions) {
    i32 level_index;
    if (exceptions == 0) {
        return;
    }
    NarrowSockException = exceptions;
    for (; exceptions->level_name != 0; ++exceptions) {
        Level_FindByName((char *)exceptions->level_name, &level_index);
        exceptions->level_index = level_index;
    }
}

static i32 NarrowSockPositionAllowed(SOCKSYS_s *system, SOCKPOSITION_s *position, i32 level_index) {
    NARROWSOCKEXCEPTION *exception;
    NARROWSOCKEXCEPTION *list;
    if (system == 0 || position->sock_index == -1) {
        return 0;
    }
    if ((system->socks[position->sock_index].flags & 0x800) == 0) {
        return 0;
    }
    list = NarrowSockException;
    if (list != 0) {
        for (exception = list; exception->level_name != 0; ++exception) {
            if (exception->level_index == -1 || exception->level_index != level_index || position->sock_index != exception->sock_index) {
                continue;
            }
            if (position->distance >= exception->start_distance && position->distance <= exception->end_distance) {
                return 0;
            }
        }
    }
    return 1;
}

struct GameObject_s;

struct NarrowSockObj {
    u8 pad00[0x6c - 0x0];
    i8 player_index;
    u8 pad6d[0x1fc - 0x6d];
    u8 flags_1fc;
    u8 pad1fd[0x6e0 - 0x1fd];
    SOCKPOSITION_s sock_position;
    u8 pad718[0x8a8 - 0x718]; // 0x870
};

i32 FUN_007f3860(GameObject_s *obj_, SOCKSYS_s *system, i32 level_index) {
    u8 *obj = (u8 *)obj_;
    NarrowSockObj *object = (NarrowSockObj *)obj;
    NarrowSockObj *other = 0;
    if ((WORLD->current_level->flags & 0x200000) == 0 && VehicleArea == 0) {
        return 0;
    }
    if (g_unk01059de4 != 0) {
        return 0;
    }
    if (object->player_index != -1) {
        if ((object->flags_1fc & 0x80) != 0) {
            if (object == (NarrowSockObj *)Player[0]) {
                other = (NarrowSockObj *)Player[1];
            } else if (object == (NarrowSockObj *)Player[1]) {
                other = (NarrowSockObj *)Player[0];
            }
            if (other != 0 && (other->flags_1fc & 0x80) != 0 && !NarrowSockPositionAllowed(system, &other->sock_position, level_index)) {
                return 0;
            }
        }
        if (NarrowSockPositionAllowed(system, &object->sock_position, level_index)) {
            return 1;
        }
    }
    return 0;
}

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode) {
    if (camera == 0) {
        camera = GameCam;
    }
    if (!(duration > 0.0f) || camera->mode == -1) {
        return;
    }

    camera->blend_start_pitch = camera->desired_pitch;
    camera->blend_start_yaw = camera->desired_yaw;
    camera->blend_start_roll = camera->desired_roll;
    camera->blend_mode = mode == 0 ? 1 : 2;
    camera->previous_camera_mode = camera->previous_mode;
    camera->reset_blend = 1;
    camera->blend_curve = curve;
    camera->blend_time = 0.0f;
    camera->blend_duration = duration;
    camera->blend_start_position = camera->desired_position;
    camera->blend_start_target = camera->target;
    camera->blend_end_position = camera->desired_position;
    camera->blend_end_target = camera->target;
}

u16 FUN_007f3b20(GAMECAMERA_s *camera) {
    if (camera == 0) {
        camera = GameCam;
    }
    return (u16)(camera->input_yaw + (u16)camera->adjusted_yaw_offset);
}
