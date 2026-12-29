// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
extern f32 panelglobaltime;
extern f32 globaltime;
extern i32 debinf_count;
extern struct debris_info_s *debtab[];

struct DebEffectView {
    u8 pad00[0x2f3];
};

extern i32 freeDmaDebType;
extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
extern i32 *DmaDebTypes;
void FUN_009e8f30(i32 a);
extern f32 panelglobaltime, globaltime, debris_render_global_time, debris_render_panel_time;
void FUN_00a18090(void);

struct Unk5835b0Eff {
    u8 pad00[0x2b0];
    i32 slot; // 0x2b0
    f32 age;  // 0x2b4
    u8 pad2b8[0x41];
    u8 kind; // 0x2f9
    u8 pad2fa[0x132];
    i32 f424; // 0x42c
};

#define DT ((Unk5835b0Eff **)(*(struct DebEffectView ***)&debtab))
extern i32 g_unk00eda440, freeDmaDebType, g_unk010a40f8, debinf_count;

void FUN_00a18090(void) {
    g_unk010a40f8++;
    if (g_unk010a40f8 > 5) {
        i32 i = g_unk00eda440;
        if ((DT[i] != 0 ? (g_unk010a40f8 = 0, 1) : (g_unk010a40f8 = 0, 0)) && DT[i]->slot != 0) {
            f32 lim = DT[i]->kind == 4 ? globaltime : panelglobaltime;
            if (lim > DT[i]->age + 5.0) {
                freeDmaDebType--;
                DmaDebTypes[freeDmaDebType] = DT[i]->slot;
                DT[i]->slot = 0;
                if (DT[i]->f424 != 0) {
                    FUN_009e8f30(i);
                    i = g_unk00eda440;
                }
            }
        }
        i++;
        g_unk00eda440 = i;
        if (i >= debinf_count) {
            g_unk00eda440 = 1;
        }
    }
}
