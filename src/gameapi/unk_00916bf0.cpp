// from lb1 gameapi/ripples_unk.cpp

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "timer_unk.h"
#include <stddef.h>
void LMC_AddCutSceneStrike(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);

int NuAToI(const char *s);

struct Special00916760;

#define LM_OF(w) (*(LightningManager **)((u8 *)(w) + 0x53b4))
