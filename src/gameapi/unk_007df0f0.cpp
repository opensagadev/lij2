// from lij1 legogame/players_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct nugscn_s;
struct GIZMOSYS_s;
typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);

typedef struct GIZMOSYS_s {
    u8 pad00[0x4];
    char *error_log; // 0x4
    u16 flags;       // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

extern "C" i32 NuStrLen(const char *str);
struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_s {
    nugscn_s *scene;      // 0x0
    nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_s NUHSPECIAL;
extern "C" i32 FUN_00857350(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
struct nuhspecial_s;
extern i32 gizmoerrorlogsize;
int NuStrNCat(char *dst, const char *src, int n);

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

i32 FUN_007df0f0(nugscn_s *scene, nuhspecial_s *special, char *name, i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix, char *suffix) {
    if (FUN_00857350(scene, special, name, flags) != 0) {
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
