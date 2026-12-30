// from lb1 gameapi/unk_006162c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
typedef struct nugspline_s NUGSPLINE;

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct MINICAM_SUBTITLE_s {
    u8 pad00[0x8];
    f32 start; // 0x8
    f32 end;   // 0xc
    u8 pad10[0x18];
};

typedef struct MINICAM_COMMAND {
    u8 pad00[0x18];
    NUVEC *target; // 0x18
} MINICAM_COMMAND;

typedef union MINICAM { // size 0x540

    struct {                             // size 0x540
        MINICAM_COMMAND commands[32];    // 0x000
        u8 command_count;                // 0x380
        u8 current_command;              // 0x381
        u8 mode;                         // 0x382
        u8 easing;                       // 0x383
        u8 borders;                      // 0x384
        u8 unknown_385_b[0x388 - 0x385]; // 0x385
        // The LB1 subtitles (Minicam_AddSubtitle) cover 0x388..0x4c9; TCS has
        // other members there.
        MINICAM_SUBTITLE_s subtitles[8]; // 0x388
        i8 subtitle_count;               // 0x4c8
        u8 unknown_4c9[0x4cc - 0x4c9];   // 0x4c9
        f32 distance;                    // 0x4cc
        u16 pitch;                       // 0x4d0
        u16 yaw;                         // 0x4d2
        u16 roll;                        // 0x4d4
        u8 unknown_4d6[0x2];             // 0x4d6
        f32 target_distance;             // 0x4d8
        u16 target_pitch;                // 0x4dc
        u16 target_yaw;                  // 0x4de
        u16 target_roll;                 // 0x4e0
        u8 unknown_4e2[0x2];             // 0x4e2
        NUVEC focus_velocity;            // 0x4e4
        NUVEC position_velocity;         // 0x4f0
        f32 start_distance;              // 0x4fc
        u16 start_pitch;                 // 0x500
        u16 start_yaw;                   // 0x502
        u16 start_roll;                  // 0x504
        u8 unknown_506[0x508 - 0x506];   // 0x506
        NUVEC *focus;                    // 0x508
        NUVEC focus_offset;              // 0x50c
        NUVEC target;                    // 0x518
        NUVEC position;                  // 0x524
        NUGSPLINE *position_spline;      // 0x530
        f32 delta_time;                  // 0x534
        f32 duration;                    // 0x538
        f32 elapsed_time;                // 0x53c
    };

    MINICAM_COMMAND duplicate_search[33];
} MINICAM;

struct DoorCamState {
    i16 w0; // 0x0
    i16 w2; // 0x2
    u8 pad04[0x4];
    nuvec_s *pts; // 0x8
    i32 v;        // 0xc
};

extern DoorCamState g_unk0105d494;
extern MINICAM MiniCam;
extern nuvec_s lb1_var_00acb670[2];
extern "C" nuvec_s *ObstacleCamCutTgtPtr;
extern "C" nuvec_s *ObstacleCamCutCamPtr;
union MINICAM;
extern "C" void GameCameraMakeMiniCut(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6);

void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 target_guid, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 follow_target,
                      i32 follow_camera, i32 borders) {
    g_unk0105d494.w0 = 2;
    g_unk0105d494.w2 = 0xc;
    g_unk0105d494.pts = lb1_var_00acb670;
    g_unk0105d494.v = target_guid;
    memset(&MiniCam, 0, sizeof(MiniCam));
    if (camera != NULL) {
        lb1_var_00acb670[0] = *camera;
    }
    if (target != NULL) {
        lb1_var_00acb670[1] = *target;
    }
    GameCameraMakeMiniCut((i32)&g_unk0105d494, start, end, blend_in, blend_out, borders, 0);
    if (target != NULL && follow_target != 0) {
        ObstacleCamCutTgtPtr = target;
    }
    if (camera != NULL && follow_camera != 0) {
        ObstacleCamCutCamPtr = camera;
    }
}
