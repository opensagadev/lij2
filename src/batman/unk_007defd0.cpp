// from lb1 batman/players_unk.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "framecounters_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
// KillParts view of the object tree (offsets from the disassembly).
#include "../gameapi/fadesys_unk.h"

#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/numath/numtx.h"
#include <stdlib.h>
extern i32 gizmoerrorlogsize;
struct nuhspecial_s;

// Register-convention static (sys in esi), inlined into LoadGizmoSys.
static void GizmoSysUnk007defd0(GIZMOSYS_s *gizmo_sys) {
    if (gizmo_sys != NULL && gizmo_sys->error_log != NULL) {
        memset(gizmo_sys->error_log, 0, gizmoerrorlogsize);
    }
    gizmo_sys->flags &= ~3;
}

int NuStrNCat(char *dst, const char *src, int n);

// Register-convention static: text in edi, gizmo_sys on the stack (ebx is
// never a parameter register, see common.h). The two length locals put
// gizmo_sys in ebx instead of esi.
static void GizmoSys_WriteToErrorLog(GIZMOSYS_s *gizmo_sys, char *text) {
    if (gizmo_sys == NULL || gizmo_sys->error_log == NULL || text == NULL) {
        return;
    }
    i32 log_len = NuStrLen(gizmo_sys->error_log);
    i32 text_len = NuStrLen(text);
    if (log_len + text_len < gizmoerrorlogsize) {
        NuStrNCat(gizmo_sys->error_log, text, gizmoerrorlogsize);
    } else {
        gizmo_sys->flags |= 1;
    }
}

struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// from saga legoapi/gizmo/base/gizmo.cpp
i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name, i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix, char *suffix) {
    if (NuSpecialFind(scene, special, name, flags) != 0) {
        return 1;
    }
    if (gizmo_sys == NULL || gizmo_sys->error_log == NULL || (gizmo_sys->flags & 4) == 0) {
        return 0;
    }
    GizmoSys_WriteToErrorLog(gizmo_sys, name);
    if (prefix != NULL) {
        GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
        GizmoSys_WriteToErrorLog(gizmo_sys, prefix);
    }
    if (suffix != NULL) {
        GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
        GizmoSys_WriteToErrorLog(gizmo_sys, suffix);
    }
    GizmoSys_WriteToErrorLog(gizmo_sys, "\n");
    return 0;
}
