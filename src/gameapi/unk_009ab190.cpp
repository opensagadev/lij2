// from lij1 gameapi/saveload_unk.cpp

#include "../nu2api/nucore/common.h"
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\gameapi\\gui\\gamemenu\\apisave.c"
extern "C" void *NuAllocUntracked(int size, const char *file, int line);
extern i32 SAVESLOTS;
typedef i32 (*SAVE_HASH_FN)(void);
extern SAVE_HASH_FN memcard_hashfn;
extern void *memcard_savedata;
extern i32 memcard_savedatasize;
extern void *memcard_savedatabuffer;
extern i32 memcard_autosave;
extern i32 g_unk0109b350;

extern "C" void SaveSystemInitialiseEx(i32 slots, SAVE_HASH_FN make_save_hash, void *save, i32 save_size, i32 arg5, i32 arg6) {
    SAVESLOTS = slots;
    if (slots >= 6) {
        SAVESLOTS = 6;
    }
    memcard_hashfn = make_save_hash;
    memcard_savedata = save;
    memcard_savedatasize = save_size;
    memcard_savedatabuffer = NuAllocUntracked(save_size + 4, ORIGINAL_FILE, 0x6d);
    memcard_autosave = arg5;
    g_unk0109b350 = arg6;
}
