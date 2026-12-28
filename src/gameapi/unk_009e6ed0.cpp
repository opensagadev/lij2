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
typedef struct debris_info_s DEBRIS_INFO;

extern DEBRIS_INFO **debtab;
void DebReAlloc2(DEBRISKEY *key);

void DebReAlloc(DEBRISKEY *key, i32 particle_count) {
    DEBRIS_INFO *effect = debtab[key->effect_index];
    key->previous_particle_count = (i16)particle_count;
    if (effect->particle_type == 7) {
        key->previous_allocated_chunk_count = (i16)((particle_count + 11) / 12);
    } else {
        key->previous_allocated_chunk_count = (i16)((particle_count + 31) / 32);
    }
    if (key->previous_allocated_chunk_count > 32) {
        key->previous_allocated_chunk_count = 32;
        key->previous_particle_count = effect->particle_type == 7 ? 0x180 : 0x400;
    }
    if (key->previous_allocated_chunk_count == key->allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
    } else if (key->previous_allocated_chunk_count != 0 && key->allocated_chunk_count == 0) {
        DebReAlloc2(key);
    }
}

extern DEBRIS_INFO **debtab;
extern DEBRIS_INFO **debtab;
