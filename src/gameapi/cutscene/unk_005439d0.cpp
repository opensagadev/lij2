// from lij1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"

struct Unk006ca3c0Entry {
    u8 pad00[0x10];
    int id; // 0x10
    u8 pad14[0xc];
};

struct FindTexAnimFromMtl {
    u8 pad00[0x60];
    int entryCount;            // 0x60
    Unk006ca3c0Entry *entries; // 0x64
};

int FUN_005439d0(FindTexAnimFromMtl *o, int id);

int FUN_005439d0(FindTexAnimFromMtl *o, int id) {
    int i = 0;
    if (o->entryCount > 0) {
        Unk006ca3c0Entry *e = o->entries;
        do {
            i++;
            if (e->id == id) {
                return i;
            }
            e++;
        } while (i < o->entryCount);
    }
    return 0;
}
