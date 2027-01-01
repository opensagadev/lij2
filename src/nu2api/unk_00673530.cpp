// from lij1 nu2api/nulgt_unk.cpp

#include "../nu2api/nucore/common.h"
typedef struct numtl_s NUMTL;
extern "C" void NuThreadCriticalSectionBegin(i32 cs);
extern "C" void NuThreadCriticalSectionEnd(i32 cs);
extern i32 g_unk00fd6bc8;

typedef struct nudisplay_scene_view_s {
    u8 pad00[0x4c];
    u32 material_count;        // 0x4c
    NUMTL **display_materials; // 0x50
    u8 pad54[0x20];
    u32 render_flags; // 0x74
    u8 pad78[0xc];
} NUDISPLAY_LIST_VIEW;

extern i32 PCDisplaySceneList;
extern NUDISPLAY_LIST_VIEW *g_unk00fd6604[];
extern NUDISPLAY_LIST_VIEW g_unk00fd6a04;

void NuDisplayListFlagScenes(void) {
    i32 i;
    NuThreadCriticalSectionBegin(g_unk00fd6bc8);
    i = 0;
    if (PCDisplaySceneList > 0) {
        NUDISPLAY_LIST_VIEW **scenes = g_unk00fd6604;
        do {
            NUDISPLAY_LIST_VIEW *scene = *scenes;
            if ((scene->render_flags & 6) != 0) {
                scene->render_flags |= 8;
            }
            ++i;
            ++scenes;
        } while (i < PCDisplaySceneList);
    }
    if ((g_unk00fd6a04.render_flags & 2) != 0) {
        g_unk00fd6a04.render_flags |= 8;
    }
    NuThreadCriticalSectionEnd(g_unk00fd6bc8);
}
