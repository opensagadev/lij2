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

extern i32 ONEPLAYERPOWERUPS;

extern f32 Cheat_PowerUpTime;

extern u32 *g_unk00abe2c0;

extern i32 VehicleArea;

i32 Cheats_CountUpgrades(i32 *list) {
    i32 count = 0;
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        if ((CheatSystem->cheats[i].cheat->flags & 0x4000000) != 0) {
            if (list != 0) {
                list[count] = i;
            }
            count++;
        }
    }
    return count;
}

void Cheats_SetFlags(void) {
    CheatSystem->flags = 0;
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        if (CheatSystem->cheats[i].enabled != 0 || (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f &&
                                                    (VehicleArea != 0 ? (CheatSystem->cheats[i].cheat->flags & 0x40000) != 0
                                                                      : (CheatSystem->cheats[i].cheat->flags & 0x20000) != 0))) {
            CheatSystem->flags |= CheatSystem->cheats[i].cheat->flags;
        }
    }
}

i32 Cheat_IsOn(CHEAT_s *cheat) {
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        if (CheatSystem->cheats[i].cheat == cheat) {
            if (CheatSystem->cheats[i].enabled != 0) {
                return 1;
            }
            if (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f) {
                if (VehicleArea != 0 ? (cheat->flags & 0x40000) != 0 : (cheat->flags & 0x20000) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void Cheats_TurnOff(i32 cheat) {
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        if (cheat == 0 || (CheatSystem->cheats[i].cheat->flags & 0x4400000) != 0) {
            CheatSystem->cheats[i].enabled = 0;
        }
    }
    Cheats_SetFlags();
}

void UnlockCheat(i32 cheat) {
    if (g_unk00abe2c0 != 0) {
        g_unk00abe2c0[cheat / 32] |= 1 << (cheat & 31);
    }
}

i32 CheatUnlocked(i32 cheat) {
    if (g_unk00abe2c0 != 0) {
        return g_unk00abe2c0[cheat / 32] & (1 << (cheat & 31));
    }
    return 0;
}

static __forceinline i32 CheatHasFlag(i32 i, unsigned __int64 mask) {
    return i >= 0 && i < CheatSystem->cheats_count && (CheatSystem->cheats[i].cheat->flags & mask) != 0;
}

i32 Cheat_GetRealRedBrickIndex(i32 slot, i32 flag) {
    i32 count = 0;
    for (i32 i = 0; i < CheatSystem->cheats_count; i++) {
        i8 b = CheatSystem->cheats[i].b19;
        if (b == -1) {
            continue;
        }
        if (b == slot) {
            return count;
        }
        if (CheatHasFlag(i, 0x8000000)) {
            continue;
        }
        if (flag) {
            if (CheatHasFlag(i, 0x4000000)) {
                count++;
            }
        } else {
            if (!CheatHasFlag(i, 0x4000000)) {
                count++;
            }
        }
    }
    return slot;
}
