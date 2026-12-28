// from lb1 batman/credits_unk.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

struct V3 {
    int x, y, z;
};

#include "../gameapi/fadesys_unk.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include <string.h>
extern PcGlobalLightingState PCGlobalLightingState;
void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);

static void FUN_00666680(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5) {
    ((V3 *)PCGlobalLightingState.direction)[0] = *a0;
    ((V3 *)PCGlobalLightingState.direction)[1] = *a2;
    ((V3 *)PCGlobalLightingState.direction)[2] = *a4;
    ((V3 *)PCGlobalLightingState.intensity)[0] = *a1;
    ((V3 *)PCGlobalLightingState.intensity)[1] = *a3;
    ((V3 *)PCGlobalLightingState.intensity)[2] = *a5;
    NuRndrSetDirectionalLightsPS((nuvec_s *)a0, (nuvec_s *)a1, (nuvec_s *)a2, (nuvec_s *)a3, (nuvec_s *)a4, (nuvec_s *)a5);
}

#undef AREA_HAS

#undef LEV

#undef WF

#undef LEVF

#undef AREAF
