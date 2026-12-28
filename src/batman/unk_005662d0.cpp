// from lb1 batman/credits_unk.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include <string.h>
extern GIZMOBLOWUP_s *g_unk00f0f434[9];
extern f32 g_unk00f0ece0;
extern nuhspecial_s LevHSpecial[88];
extern f32 LevTime[16];

static void Titles_GetName(char *name, char *name2) {
    switch (Text_Language) {
        case 5:
            NuStrCpy(name, "titles_french");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_french");
            }
            break;
        case 4:
            NuStrCpy(name, "titles_german");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_german");
            }
            break;
        case 7:
            NuStrCpy(name, "titles_italian");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_italian");
            }
            break;
        case 6:
            NuStrCpy(name, "titles_spanish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_spanish");
            }
            break;
        case 10:
            NuStrCpy(name, "titles_danish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_danish");
            }
            break;
        default:
            if (Text_Language == 3) {
                NuStrCpy(name, "titles_us");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_us");
                }
            } else {
                NuStrCpy(name, "titles_uk");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_uk");
                }
            }
            break;
    }
}

struct GIZMOBLOWUP_s;
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);

i32 GetMenuID();

i32 NuSpecialExistsFn(nuhspecial_s *special);

static void Titles_Update(WORLDINFO_s *world) {
    if (NuSpecialExistsFn(&LevHSpecial[0]) != 0) {
        i32 menu = GetMenuID();
        f32 target = (menu == -1 || menu == 0 || menu == 1) ? 1.0f : 0.0f;
        (*(f32 *)&g_unk00f0f434[8]) = SeekLinearF((*(f32 *)&g_unk00f0f434[8]), target, FRAMETIME + FRAMETIME);
    }
    g_unk00f0ece0 = SeekLinearF(g_unk00f0ece0, 1.0f, FRAMETIME + FRAMETIME);
    LevTime[1] = (GetMenuID() == 0 && GameTimer.time_elapsed >= 4.0f) ? 1.0f : 0.0f;
    LevTime[0] = SeekLinearF(LevTime[0], LevTime[1], FRAMETIME + FRAMETIME);
}

struct GIZMOBLOWUP_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);

f32 SeekLinearF(f32 current, f32 target, f32 step);

extern f32 FRAMETIME;
extern f32 FRAMETIME;
#undef AREA_HAS

#undef LEV

typedef struct WORLDINFO_s WORLDINFO;

#undef WF

#undef LEVF

#undef AREAF
