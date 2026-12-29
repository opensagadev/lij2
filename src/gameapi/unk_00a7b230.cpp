// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
extern i32 g_unk01075b7c;
extern f32 globaltime;
extern f32 panelglobaltime;
extern f32 g_debrisSetterF32;
extern i32 g_unk0109a8b4;
extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
void DebrisProcessTriggers(void);
void DebrisProcessAllocation(void);
void FUN_00a31140(i32 count);
extern i32 update_debris_enabled;
extern i32 update_debris_enabled, g_unk00ed4444;
extern i32 g_unk0109a8b4, globalframes;
extern f32 globaltime, panelglobaltime, debris_render_global_time, debris_render_panel_time;
void DebrisProcessControlChunks(i32 a);
void FUN_00a7a730(void);
void FUN_00a18090(void);

void FUN_00a7b230(i32 a) {
    if (update_debris_enabled && g_unk00ed4444 && !g_unk0109a8b4) {
        panelglobaltime += g_debrisSetterF32;
        debris_render_panel_time += g_debrisSetterF32;
        DebrisProcessControlChunks(1);
        if (!a) {
            if (g_unk01075b7c) {
                FUN_00a31140(0x10);
            }
            globaltime += g_debrisSetterF32;
            globalframes++;
            debris_render_global_time += g_debrisSetterF32;
            FUN_00a18090();
            DebrisProcessTriggers();
            DebrisProcessAllocation();
            FUN_00a7a730();
            a = 0;
            DebrisProcessControlChunks(a);
        }
    }
}
