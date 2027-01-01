// from lij1 legogame/unk_004f9b60.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct nugscn_s;
extern void *g_unk00fd6dc8;
struct nugscn_s;

void NuEffectTexDestroy(struct nueffecttex_s *);
typedef void (*NuEffectTexDestroy_fn)(nugscn_s *);

extern void *g_unk00fd6418;

void FUN_0064c2e0(void) {
    if (g_unk00fd6418 != NULL) {
        ((NuEffectTexDestroy_fn)NuEffectTexDestroy)((nugscn_s *)g_unk00fd6418);
        g_unk00fd6418 = NULL;
    }
    if (g_unk00fd6dc8 != NULL) {
        ((NuEffectTexDestroy_fn)NuEffectTexDestroy)((nugscn_s *)g_unk00fd6dc8);
        g_unk00fd6dc8 = NULL;
    }
}
