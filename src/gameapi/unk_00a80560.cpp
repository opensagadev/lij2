// from lb1 gameapi/sfx_unk.cpp

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/debris_types.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "basething_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>
void PlaySfxById(i32 sfx_id, nuvec_s *position);

// from saga legoapi/audio/sfx.cpp
void PlaySfx(char *name, struct nuvec_s *position) {
    i32 sfx_id = g_unk01096610->GetSfxId(name);
    if (sfx_id != -1) {
        PlaySfxById(sfx_id, position);
    }
}

struct nuvec_s;
