// from lb1 gameapi/losehat_unk.cpp

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"

struct HatPartView {
    u8 pad00[0x100 - 0x0];
    f32 f100;
    u8 pad104[0x270 - 0x104];
    u32 f240;
};

struct HatObjView {
    u8 pad00[0x804 - 0x0];
    f32 timer;
    u8 pad808[0x830 - 0x808];
    HatPartView *part;
    u8 pad834[0x848 - 0x834];
    short anim;
    u8 pad84a[0x850 - 0x84a];
    unsigned char flag;
    u8 pad851[0x854 - 0x851];
    i16 slot;
    u8 pad856[0x1e88 - 0x856];
    u32 f1574;
    u8 pad1e8c[0x1fa8 - 0x1e8c];
    char packet[0x24];
    void *model;
};

extern i32 g_unk009605a0;
extern f32 FRAMETIME;
void KillPart(PART_s *part, i32 reason);

struct PART_s;
struct PART_s;

void FUN_007afbd0(void *context, i32 value);

void HatTimerUpdate(GameObject_s *o_) {
    HatObjView *o = (HatObjView *)o_;
    if (o->slot != g_unk009605a0) {
        return;
    }
    o->timer = o->timer - FRAMETIME;
    if (o->part != 0) {
        o->part->f100 = 5.0f;
    }
    f32 a = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 0);
    f32 b = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 1);
    f32 *p = AnimPlaying((ANIMPACKET_s *)o->packet, o->anim, 1, 0);
    if ((a > 1.0f && p != 0 && *p >= a) || o->timer <= 0.0f) {
        if (o->part != 0) {
            o->f1574 = o->part->f240;
            KillPart((PART_s *)o->part, 2);
            o->part = 0;
        }
        if (o->timer <= 0.0f) {
            FUN_007afbd0((u8 *)o + 0x7c4, -1);
        }
    }
    if (o->flag == 0) {
        if (b > 1.0f && p != 0 && *p >= b) {
            o->flag = 1;
        }
    }
}
