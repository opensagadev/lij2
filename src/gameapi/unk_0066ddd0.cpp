// from lb1 gameapi/unk_0066ddd0.cpp

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nurndr_dbg.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include <stddef.h>
#include <string.h>

#include "../nu2api/numath/numtx.h"
#include "gameanim_unk.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct nuinstanim_s { // size 0x60
    NUMTX matrix;             // 0x00
    f32 tfactor;              // 0x40
    f32 first_frame;          // 0x44
    f32 interval;             // 0x48
    f32 ltime;                // 0x4c
    u32 flags;                // 0x50
    f32 fparam1;              // 0x54
    f32 prev_eval_time;       // 0x58
    u16 animation_index;      // 0x5c
    u16 instance_index;       // 0x5e
} NUINSTANIM;

struct numtl_cross_s {
    u8 pad0[0x54];
    f32 r; // 0x54
    f32 g; // 0x58
    f32 b; // 0x5c
};

// from saga-pc legoapi/edbobs.cpp
extern "C" void edbobsDrawBox(NUVEC *minimum, NUVEC *maximum, i32 colour) {
    NuRndrLine3dDbg(minimum->x, minimum->y, minimum->z, maximum->x, minimum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, minimum->z, maximum->x, minimum->y, maximum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, maximum->z, minimum->x, minimum->y, maximum->z, colour);
    NuRndrLine3dDbg(minimum->x, minimum->y, maximum->z, minimum->x, minimum->y, minimum->z, colour);
    NuRndrLine3dDbg(minimum->x, maximum->y, minimum->z, maximum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, maximum->y, minimum->z, maximum->x, maximum->y, maximum->z, colour);
    NuRndrLine3dDbg(maximum->x, maximum->y, maximum->z, minimum->x, maximum->y, maximum->z, colour);
    NuRndrLine3dDbg(minimum->x, maximum->y, maximum->z, minimum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(minimum->x, minimum->y, minimum->z, minimum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, minimum->z, maximum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, maximum->z, maximum->x, maximum->y, maximum->z, colour);
    NuRndrLine3dDbg(minimum->x, minimum->y, maximum->z, minimum->x, maximum->y, maximum->z, colour);
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format, ...);

// from saga-pc legoapi/edbobs.cpp
extern "C" void edbobs_DrawCoordinateInfo(NUVEC *position, i32 x, i32 y) {
    const i32 row = 1000 + y * 8;
    NuQFntPrintEx(system_qfont, (x + 10) * 16, row, 0x10, "%.3f", position->x);
    NuQFntPrintEx(system_qfont, (x + 80) * 16, row, 0x10, "%.3f", position->y);
    NuQFntPrintEx(system_qfont, (x + 150) * 16, row, 0x10, "%.3f", position->z);
}

extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);

void *FUN_00605570(void *set, void *scene, char *name, f32 a, f32 b, i32 c, void *ptr, char *prefix, char *suffix, i32 d);
void GameAnimSet_GetFrameRangeUnk00603ea0(GAMEANIMSET *set);
