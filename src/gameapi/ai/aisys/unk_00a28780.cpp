// from lb1 gameapi/ai/aisys/AIBugPit.cpp

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nu3d/nuspecial.h"
#include "../../../nu2api/nucore/common.h"
#include "../../../nu2api/nucore/nufile.h"
#include "../../../nu2api/nucore/nulist.h"
#include "../../../nu2api/nucore/numem.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../../../nu2api/nucore/nuthread.h"
#include "../../../nu2api/nufile/nufpar.h"
#include "../../../nu2api/numath/nufloat.h"
#include "../../../nu2api/numath/nuinline_unk.h"
#include "../../../nu2api/numath/numtx_inline_unk.h"
#include "../../../nu2api/numath/nuplane.h"
#include "../../../nu2api/numath/nurand.h"
#include "../../../nu2api/numath/nutrig.h"
#include "../../../nu2api/numath/nutrig_unk.h"
#include "../../emptystring_unk.h"
#include "../../gameapi_types.h"
#include "../ai_types.h"
#include "../aisys_alloc.h"
#include "../aisys_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

void *Condition_BaddyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_GoodyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_InTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_OpponentInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_PlayerInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
struct AISYS_s;
extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
#undef BE0L

#undef BE0N

#undef BE0HEAD

#undef BEND

#undef BEEO

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
struct AISYS_s;
struct AISCRIPT_s;
extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

void *Condition_InTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

void *Condition_PlayerInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

void *Condition_BaddyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

void *Condition_GoodyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

void *Condition_OpponentInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL ? AISysFindArea(sys, arg) : NULL;
}

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
