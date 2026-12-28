// from lb1 gameapi/unk_00584780.cpp

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "addpart_unk.h"
#include "gameobject_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "../nu2api/nu3d/nulightstate_unk.h"
void AddVariableShotPARTEffect(i32, NUVEC *, f32, f32, NUMTX *);

i32 CreateScaledPARTEffect(i32, f32);

void AddVariableShotPARTEffect(i32 effect_index, NUVEC *position, f32 rate, f32 duration, NUMTX *orientation);

i32 CreateScaledPARTEffect(i32 effect_index, f32 requested_scale);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/objectsall.cpp
void AddScaledVariableShotPARTEffect(i32 effect, NUVEC *position, f32 rate, f32 time, NUMTX *orientation, f32 scale) {
    i32 scaled = CreateScaledPARTEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotPARTEffect(scaled, position, rate, time, orientation);
    }
}
