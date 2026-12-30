// from lb1 batman/unk_005026c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct GIZMOBLOWUP_s;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *wi, char *name);
extern GIZMOBLOWUP_s *lb1_var_009ca23c[9];

void WayneVillainD_Reset(WORLDINFO_s *wi) {
    lb1_var_009ca23c[0] = GizmoBlowUp_FindByName(wi, "Electrode1");
    lb1_var_009ca23c[1] = GizmoBlowUp_FindByName(wi, "Electrode11");
    lb1_var_009ca23c[2] = GizmoBlowUp_FindByName(wi, "Electrode21");
    lb1_var_009ca23c[3] = GizmoBlowUp_FindByName(wi, "Electrode31");
    lb1_var_009ca23c[4] = GizmoBlowUp_FindByName(wi, "Electrode41");
    lb1_var_009ca23c[5] = GizmoBlowUp_FindByName(wi, "Electrode51");
    lb1_var_009ca23c[6] = GizmoBlowUp_FindByName(wi, "Electrode61");
    lb1_var_009ca23c[7] = GizmoBlowUp_FindByName(wi, "Electrode71");
}

GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
