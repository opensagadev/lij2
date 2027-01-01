// from lij1 nu2api/nuvp_unk.cpp

#include "../nu2api/nucore/common.h"
extern i32 NuPrimCSPos;
extern i32 lij1_var_029f23ec;
extern u32 g_unk00f80274;
void NuRndrRoundDownTo24(u32 *a, i32 b);
void NuPrimSetCoordinateSystem(i32 mode);

void FUN_005e5030(u32 *p, i32 b) {
    NuRndrRoundDownTo24(p, b);
    NuPrimCSPos++;
    NuPrimSetCoordinateSystem(0);
    lij1_var_029f23ec = 0;
    g_unk00f80274 = (*p + 15) & ~15;
    *p = ((*p + 15) & ~15) + 0xc00;
}
