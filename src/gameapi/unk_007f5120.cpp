// from lij1 legoapi/camera.cpp

#include "../nu2api/nucore/common.h"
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

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *dist);
struct WORLDINFO_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct level_data_s;

typedef struct gamecamera_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0xac];
    f32 judder_time;     // 0x1d4
    f32 judder_duration; // 0x1d8
    u8 pad1dc[0x40];
    u8 judder_reverse; // 0x21c
    u8 judder_axis;    // 0x21d
    u8 pad21e[0x6];
} GAMECAMERA;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct level_data_s {
    u8 pad00[0xdd];
    u8 reflection_range; // 0xdd
    u8 padde[0x6a];
} LEVELDATA;

void GameCam_Judder(struct GAMECAMERA_s *, float, int, struct nuvec_s *);
typedef void (*GameCam_Judder_fn)(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *source);

typedef struct WORLDINFO_s {
    u8 pad00[0x12c];
    struct level_data_s *current_level; // 0x12c
    u8 pad130[0x5200];
} WORLDINFO;

extern "C" WORLDINFO *WORLD;
extern struct GAMECAMERA_s *GameCam;

static f32 LegoapiCameraFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

void GameCam_Judder(struct GAMECAMERA_s *camera_, f32 amount, i32 axis, struct nuvec_s *source_) {
    GAMECAMERA *camera = (GAMECAMERA *)camera_;
    NUVEC *source = (NUVEC *)source_;

    union {
        f32 value;
        u32 bits;
    } magnitude;

    f32 distance;
    f32 maximum_distance;
    if (camera == NULL) {
        camera = (*(GAMECAMERA **)&GameCam);
    }
    magnitude.value = LegoapiCameraFabs(amount);
    if (magnitude.value > camera->judder_time) {
        if (source != NULL) {
            distance = NuVecDist(&camera->position, source, NULL);
            maximum_distance = (f32)WORLD->current_level->reflection_range;
            if (distance < maximum_distance) {
                magnitude.value *= (maximum_distance - distance) / maximum_distance;
                if (magnitude.value > camera->judder_time) {
                    camera->judder_duration = magnitude.value;
                    camera->judder_time = magnitude.value;
                    if (amount < 0.0f) {
                        camera->judder_reverse = 1;
                    } else {
                        camera->judder_reverse = 0;
                    }
                }
            }
        } else {
            camera->judder_duration = magnitude.value;
            camera->judder_time = magnitude.value;
            if (amount < 0.0f) {
                camera->judder_reverse = 1;
            } else {
                camera->judder_reverse = 0;
            }
        }
        camera->judder_axis = (u8)axis;
    }
}
