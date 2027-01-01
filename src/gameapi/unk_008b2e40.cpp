// from lij1 legoapi/missions.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct TIMER_s {
    u8 pad00[0x10];
} TIMER;

void ResetTimer(TIMER *timer, f32 reset_time);
struct mission_data_s;

typedef struct mission_sys_s {
    // size 0x30
    struct mission_data_s *missions;
    struct mission_data_s *active_mission; // 0x4
    TIMER timer;                           // 0x8
    u8 pad18[0x9];
    u8 state; // 0x21
    u8 pad22[0x12];
} MISSIONSYS;

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct mission_sys_s;

struct mission_data_s {
    u8 pad00[0x12];
    i8 index; // 0x12
    u8 pad13[0x5];
};

typedef struct mission_data_s MISSIONDATA;
void Cheats_TurnOff(i32 cheat);

void InitMission(MISSIONSYS *system, i32 index) {
    system->active_mission = &system->missions[index];
    system->state = 1; /* MISSION_STATE_ACTIVE */
    ResetTimer(&system->timer, 0.0f);
    Cheats_TurnOff(0);
}
