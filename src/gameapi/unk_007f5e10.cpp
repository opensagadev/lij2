// from lb1 gameapi/terrain_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamelib/terrain_init.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
#include "../batman/leveldata_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

struct Line007f5e10 {
    f32 x0, y0, z0, x1, y1, z1;
};

struct Wall007f5e10 {
    char pad0[8];
    Line007f5e10 *line;
};

struct World007f5e10 {
    char pad0[0x2b08];
    Wall007f5e10 **walls;
};

extern i32 g_unk00963190;
i32 InsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1);

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

static i32 FUN_007f5e10(World007f5e10 *world, i32 *out, nuvec_s *in_pos, i32 a, i32 b) {
    Wall007f5e10 *wall;
    nuvec_s pos;
    if (g_unk00963190 != -1 && (wall = world->walls[g_unk00963190]) != NULL) {
        if (in_pos != NULL) {
            pos = *in_pos;
        } else if (!Players_AveragePos(&pos, NULL)) {
            return 0;
        }
        Line007f5e10 *l = wall->line;
        if (InsideLineXZ(pos.x, pos.z, l->x0, l->z0, l->x1, l->z1)) {
            *out = a;
        } else {
            *out = b;
        }
        return 1;
    }
    return 0;
}
