// from lb1 batman/aiactions_unk.cpp

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct UnkAIArea {
    u8 pad[0x10];
    NUVEC position;
    f32 half_width;
    f32 height;
    f32 half_depth;
    i16 rotation;
};

i32 CheckPosAIArea(UnkAIArea *area, NUVEC *position, float tolerance) {
    NUVEC local_position;
    if (area == NULL || position == NULL) {
        return 0;
    }

    NuVecSub(&local_position, position, &area->position);
    NuVecRotateY(&local_position, &local_position, -area->rotation);

    return local_position.x + tolerance >= -area->half_width && local_position.y + tolerance >= -0.1f &&
           local_position.z + tolerance >= -area->half_depth && local_position.x - tolerance <= area->half_width &&
           local_position.y - tolerance <= area->height && local_position.z - tolerance <= area->half_depth;
}

extern char *g_unk00e0144c[];

// from saga-pc legogame/gameai.cpp
static i32 IsSpecialRouteCharacterSkipped(char *name) {
    for (i32 i = 0; g_unk00e0144c[i] != NULL; ++i) {
        if (NuStrICmp(name, g_unk00e0144c[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static i32 GameAIActionParseSpeed(char *str, u8 *out) {
    if (!NuStrICmp(str, "RUN")) {
        *out = 0;
        return 1;
    }
    if (!NuStrICmp(str, "WALK")) {
        *out = 1;
        return 1;
    }
    if (!NuStrICmp(str, "TIPTOE")) {
        *out = 2;
        return 1;
    }
    return 0;
}

struct nuvec_s;
static i32 GameAIActionParseSpeed(char *, u8 *);

extern char *g_unk00e0144c[4];
typedef i16 (*GlobalTypeFn_0045c1d0)(i16 id);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
#undef packet

#undef processor

extern char *g_unk00e0144c[4];
extern char *g_unk00e0144c[4];
