// from lb1 gameapi/playeritems_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct WORLDINFO_s;
struct GameObject_s;
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

struct GameObject_s;

Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name) {
    if (world != 0 && name != 0) {
        Unk_WorldInfo5220Entry *pickup = world->p5220->list;
        if (pickup != 0) {
            for (i32 index = 0; index < world->p5220->count; ++index, ++pickup) {
                if (NuStrICmp(pickup->name, name) == 0) {
                    return pickup;
                }
            }
        }
    }
    return 0;
}

void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on) {
    if (pickup != 0) {
        if (on != 0) {
            pickup->enabled = 1;
            pickup->visible = 1;
            pickup->activated = 1;
        } else {
            pickup->enabled = 0;
            pickup->visible = 0;
        }
    }
}

i32 GizmoPickup_BeenTurnedOn(Unk_WorldInfo5220Entry *pickup) {
    return pickup != 0 ? pickup->activated : 0;
}
