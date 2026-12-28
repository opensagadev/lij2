// from lb1 gameapi/cheats_unk.cpp

#include "cheats_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "menu_unk.h"

typedef struct CHEATENTRY_s {
    CHEAT_s *cheat; // 0x00
    u8 pad4[0xf - 4];
    i8 b0f; // 0x0f
    u8 pad10[0x18 - 0x10];
    u8 enabled; // 0x18
    i8 b19;     // 0x19
    u8 pad1a[2];
} CHEATENTRY_s;

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 pad0c;
    unsigned __int64 flags; // 0x10
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;

i32 Cheat_FindByName(char *name) {
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        if (NuStrICmp(CheatSystem->cheats[i].cheat->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void Cheats_SetFlags(void);

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags) {
    return CheatSystem->flags & flags;
}

unsigned __int64 Cheat_CheckFlags(i32 index, unsigned __int64 flags) {
    if (index < 0 || index >= CheatSystem->cheats_count) {
        return 0;
    }
    return CheatSystem->cheats[index].cheat->flags & flags;
}

i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unused) {
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        if (CheatSystem->cheats[i].cheat == cheat) {
            CheatSystem->cheats[i].enabled = on != 0;
            Cheats_SetFlags();
            return i;
        }
    }
    return -1;
}

void Cheat_GetOnOffBitfield(i32 *onoffs, i32 count) {
    memset(onoffs, 0, ((count + 31) / 32) * 4);
    for (i32 i = 0; i < count; i++) {
        if (CheatSystem->cheats[i].enabled != 0) {
            onoffs[(u32)i >> 5] |= 1 << (i & 31);
        }
    }
}

extern i32 AREACOUNT;

void Cheat_SetArea(i32 cheat, i32 area_id) {
    if (cheat >= 0 && cheat < CheatSystem->cheats_count && area_id >= 0 && area_id < AREACOUNT) {
        CheatSystem->cheats[cheat].b0f = area_id;
        CheatSystem->cheats[cheat].b19 = CheatSystem->i08;
        CheatSystem->i08++;
    }
}
