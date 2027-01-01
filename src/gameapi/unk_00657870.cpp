// from lij1 legogame/unk_00652470.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
extern i32 saveload_autosave;
extern char *fullslotname(i32, i32);

i32 saveloadCheckSlotsUsed(void) {
    i32 used = 0;
    i32 slot;
    char *name;
    FILE *file;
    for (slot = 0; slot < 51; ++slot) {
        name = fullslotname(slot, 1);
        file = fopen(name, "rb");
        if (file != NULL) {
            ++used;
            fclose(file);
        }
    }
    return used;
}

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash, i32 unk);

// from lij1 legogame/unk_00652470.cpp
extern i32 saveload_status;
extern i32 saveload_autosave;
extern u32 savetimer;
i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size);
extern i32 SaveloadPending;
extern i32 saveload_slotid;

void saveloadASLoad(i32 slot, void *buffer, i32 size) {
    u32 tick;
    saveload_status = 7;
    saveloadLoadSlot(slot, buffer, size);
    SaveloadPending = 1;
    tick = GetTickCount();
    saveload_slotid = slot;
    saveload_autosave = slot;
    savetimer = tick;
}

i32 saveloadAutoSave(void *buffer, i32 size, u32 hash) {
    if (saveload_autosave == -1 || saveload_autosave >= 51) {
        return 0;
    }
    saveloadASSave(saveload_autosave, buffer, size, hash, 1);
    return 1;
}
