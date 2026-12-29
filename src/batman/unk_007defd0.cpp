// from lb1 batman/players_unk.cpp

#include <xmmintrin.h>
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

// Empty debug hooks (0x5bba50 and 0x5bba60 are lone `ret`s); the Mac has
// _NuError and _NuDebugMsg at this spot.
static void NuErrorUnk005bba50(...) {
}

// from saga legoapi/gizmo/base/gizmo.cpp
void *GizmoBufferAlloc(variptr_u *buffer, variptr_u *buffer_end, i32 size) {
    void *ptr = NULL;
    if (buffer != NULL && buffer_end != NULL) {
        if (buffer->addr + size < buffer_end->addr) {
            ptr = (void *)((buffer->addr + 15) & ~15);
            buffer->addr = ((buffer->addr + 15) & ~15) + size;
            memset(ptr, 0, size);
        } else {
            NuErrorUnk005bba50();
        }
    } else {
        NuErrorUnk005bba50();
    }
    return ptr;
}

extern GIZMOTYPES *gizmotypes;

GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
    if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
        if (type_id >= 0 && type_id <= gizmotypes->count) {
            GIZMOTYPE &type = gizmotypes->types[type_id];
            GIZMOSET &set = gizmo_sys->sets[type_id];
            if (type.fns.get_gizmo_name_fn != 0) {
                GIZMO *gizmo = set.gizmos;
                for (i32 i = 0; i < set.count; ++i, ++gizmo) {
                    char *gizmo_name = type.fns.get_gizmo_name_fn(gizmo);
                    if (NuStrICmp(gizmo_name, name) == 0) {
                        return gizmo;
                    }
                }
            }
        } else {
            GIZMOTYPE *type = gizmotypes->types;
            GIZMOSET *set = gizmo_sys->sets;
            for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index, ++type, ++set) {
                if (type->fns.get_gizmo_name_fn != 0) {
                    GIZMO *gizmo = set->gizmos;
                    for (i32 gizmo_index = 0; gizmo_index < set->count; ++gizmo_index, ++gizmo) {
                        char *gizmo_name = type->fns.get_gizmo_name_fn(gizmo);
                        if (NuStrICmp(gizmo_name, name) == 0) {
                            return gizmo;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 a, i32 b) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL) {
        return 0;
    }
    if (gizmo->type_id >= gizmotypes->count || gizmotypes->types[gizmo->type_id].fns.get_output_fn == NULL) {
        return 0;
    }
    return gizmotypes->types[gizmo->type_id].fns.get_output_fn(gizmo, a, b);
}

i32 GizmoGetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
    if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL || gizmo->type_id >= gizmotypes->count ||
        gizmotypes->types[gizmo->type_id].fns.get_visibility_fn == NULL) {
        return 0;
    }
    return gizmotypes->types[gizmo->type_id].fns.get_visibility_fn(gizmo);
}
