// from lb1 nu2api/nu3d/nuspecial_unk.cpp

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../numath/nuvec_api.h"
#include "nu3d_types.h"
#include "nudynamiclight_unk.h"
#include "nuqfnt.h"
#include "nurndrstat.h"
#include "nuspecial.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern float nuspecial_const_alpha;
extern nuvec_s nuspecial_const_tint;
extern int nuspecial_const_alpha_enabled;
extern int nuspecial_const_tint_enabled;
extern unsigned int nuspecial_draw_state;
void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, nuvec_s *v_);

void NuSpecialConstAlpha(int enabled, float alpha) {
    if (enabled != 0) {
        nuspecial_const_alpha = alpha;
        nuspecial_draw_state |= 1;
    } else {
        enabled = 0;
        nuspecial_draw_state &= ~1;
    }
    nuspecial_const_alpha_enabled = enabled;
    ((void (*)(int, int, float, nuvec_s *))RndrStateSetConstAlphaTint)(nuspecial_const_alpha_enabled, nuspecial_const_tint_enabled,
                                                                       nuspecial_const_alpha, &nuspecial_const_tint);
}

// one swap: orig zeroes ecx before the draw_state &= ~2, ours after.
void NuSpecialConstTint(int enabled, nuvec_s *tint) {
    if (enabled != 0) {
        nuspecial_const_tint_enabled = enabled;
        nuspecial_const_tint = *tint;
        nuspecial_draw_state |= 2;
    } else {
        nuspecial_const_tint_enabled = 0;
        nuspecial_draw_state &= ~2;
    }
    ((void (*)(int, int, float, nuvec_s *))RndrStateSetConstAlphaTint)(nuspecial_const_alpha_enabled, nuspecial_const_tint_enabled,
                                                                       nuspecial_const_alpha, &nuspecial_const_tint);
}
