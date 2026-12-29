// from lb1 gameapi/unk_00629750.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
#include "timer_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SECURITYDOOR_s {
    u8 pad0[0x140];
    char name[0x10];  // 0x140
    nuvec_s position; // 0x150
    u8 pad15c[0x160 - 0x15c];
    i16 plats[5];    // 0x160, -1 = none
    i16 s16a;        // 0x16a
    u16 active : 1;  // 0x16c
    u16 visible : 1; // 0x16c bit 1
    u16 open : 1;    // 0x16c bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1; // 0x16c bit 7, cleared every frame
    u16 b8 : 1; // 0x16c bit 8, cleared every frame
    u16 state;  // 0x16e, 8 = fully open
    u8 pad170[0x1ba - 0x170];
    char type; // 0x1ba
    u8 pad1bb[0x1c4 - 0x1bb];
    u32 special1c4[3];
    u8 pad_end[0x78]; // 0x1c4, nuhspecial_s
} SECURITYDOOR;

typedef struct SECURITYDOORSYS_s {
    SECURITYDOOR *doors; // 0x00
    i32 count;           // 0x04
} SECURITYDOORSYS;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

#undef DT

void *SecurityDoors_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SECURITYDOORSYS *sys = NULL;
    if (world->current_level->max_securitydoors > 0) {
        sys = (SECURITYDOORSYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(SECURITYDOORSYS));
        if (sys != NULL) {
            world->securitydoor_sys = sys;
            sys->doors = (SECURITYDOOR *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                                         world->current_level->max_securitydoors * sizeof(SECURITYDOOR));
        }
    }
    return sys;
}

struct SteerTarget {
    u8 pad00[0x1e8 - 0x0];
    f32 x;
    u8 pad1ec[0x1f0 - 0x1ec];
    f32 z;
};

struct SteerObj {
    u8 pad00[0x14 - 0x0];
    f32 px;
    u8 pad18[0x1c - 0x18];
    f32 pz;
    u8 pad20[0x830 - 0x20];
    SteerTarget *target;
    u8 pad834[0x1d44 - 0x834];
    f32 outx;
    u8 pad1d48[0x1d4c - 0x1d48];
    f32 outz;
};

i32 SteerTowardsTarget(SteerObj *o) {
    SteerTarget *t = o->target;
    if (t != NULL) {
        o->outx = (t->x - o->px) * 5.0;
        o->outz = (t->z - o->pz) * 5.0;
        return 1;
    }
    return 0;
}
