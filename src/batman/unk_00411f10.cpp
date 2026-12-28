// from lb1 batman/text_unk.cpp

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamefog_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/nusound/nusound_types.h"
#include "batman_types.h"
#include "framecounters_unk.h"
#include "pcsettings_unk.h"
#include "windowoptions_unk.h"
#include <stdio.h>
#include <string.h>
extern "C" i32 PcInput_PortIsKeyboard(i32 port);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/pcbatman.cpp
i32 PcInputCommandAllowed(i32 port, i32 command) {
    if (PcInput_PortIsKeyboard(port) && ((command >= 4 && command <= 7) || (u32)(command - 8) <= 3)) {
        return 0;
    }
    return 1;
}

extern u32 g_unk00ec63c0;
extern u32 g_unk00ec63c4;
extern u32 g_unk00ec63c8;
extern u32 g_unk00ec63cc;
extern u32 g_unk00ec6410;
extern u32 g_unk00ec6414;

void FUN_00412250(void) {
    g_unk00ec63c0 = 0x40;
    g_unk00ec63c4 = 0x80;
    g_unk00ec63c8 = 0x20;
    g_unk00ec63cc = 0x10;
    g_unk00ec63e8 = 0x840;
    g_unk00ec6414 = 0x120;
    g_unk00ec6410 = 0x20;
    if (Text_Language != 0) {
        g_unk00ec6410 = 0x40;
    }
}
