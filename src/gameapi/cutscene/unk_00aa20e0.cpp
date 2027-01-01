// from lij1 gameapi/cutscene/unk_006a7730.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>

struct CutLocScene_s {
    u8 pad00[0x20];
};

struct INSTNUGCUTSCENE {
    INSTNUGCUTSCENE *next; // 0x0
    u8 pad04[0x54];
};

struct INSTNUGCUTSCENE_V {
    u8 pad00[0x58];
    CutLocScene_s *scene; // 0x58
    u8 pad5c[0x2c];
    u32 flags_88; // 0x88
    u8 pad8c[0x20];
};

extern struct instnugcutscene_s *active_cutscene_instances;
void lij1_fn_006a7ef0(void *inst_p, f32 frame, i32 paused);
extern i32 lij1_var_0097065c;
extern i32 lij1_var_00970660;
void CutSceneLocatorSysUpdate(INSTNUGCUTSCENE_V *instance, f32 frame, i32 paused);

struct CutRenderScene_s {
    u8 pad00[0x8];
    f32 f8; // 0x8
};

struct CutRenderInst_s {
    u8 pad00[0x58];
    CutRenderScene_s *scene; // 0x58
    u8 pad5c[0x2c];
    u32 flags_88; // 0x88
    u32 flags_8c; // 0x8c
    f32 f90;      // 0x90
    f32 f94;      // 0x94
    u8 pad98[0x8];
    i32 ia0; // 0xa0
    i32 ia4; // 0xa4
    i32 ia8; // 0xa8
};

extern i32 lij1_var_00970664;
void GCutsceneFireItemCallback(void *inst, f32 frame, i32 paused);

static void FUN_00a9c4a0(CutRenderInst_s *inst, i32 paused) {
    u32 f = inst->flags_88;
    if ((f & 0x800) == 0 && (f & 2) != 0 && (f & 0x400) != 0 && (inst->flags_8c & 0x2000) == 0) {
        if ((f & 0x40000) != 0) {
            if (lij1_var_0097065c != 0 && inst->ia0 != 0) {
                lij1_fn_006a7ef0(inst, inst->scene->f8 - inst->f94, paused);
            }
            if (lij1_var_00970660 != 0 && inst->ia4 != 0) {
                GCutsceneFireItemCallback(inst, inst->scene->f8 - inst->f94, paused);
            }
            if ((inst->flags_8c & 0x40) != 0 && inst->f90 == inst->scene->f8 - 1.0) {
                return;
            }
            if ((inst->flags_88 & 0x40000000) == 0 && lij1_var_00970664 != 0 && inst->ia8 != 0) {
                CutSceneLocatorSysUpdate((INSTNUGCUTSCENE_V *)inst, inst->scene->f8 - inst->f94, paused);
            }
        } else {
            if (lij1_var_0097065c != 0 && inst->ia0 != 0) {
                lij1_fn_006a7ef0(inst, inst->f94, paused);
            }
            if (lij1_var_00970660 != 0 && inst->ia4 != 0) {
                GCutsceneFireItemCallback(inst, inst->f94, paused);
            }
            if ((inst->flags_8c & 0x40) != 0 && inst->f90 == inst->scene->f8 - 1.0) {
                return;
            }
            if ((inst->flags_88 & 0x40000000) == 0 && lij1_var_00970664 != 0 && inst->ia8 != 0) {
                CutSceneLocatorSysUpdate((INSTNUGCUTSCENE_V *)inst, inst->f94, paused);
            }
        }
    }
}

void NuGCutSceneSysRender(i32 paused) {
    INSTNUGCUTSCENE *owner;
    for (owner = (*(INSTNUGCUTSCENE **)&active_cutscene_instances); owner != NULL; owner = owner->next) {
        FUN_00a9c4a0((CutRenderInst_s *)owner, paused);
    }
}
