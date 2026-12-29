// from lb1 gameapi/unk_0063feb0.cpp

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <string.h>

struct CollectEntry_s {
    i16 id;
    char pad2[0x1c - 2];
};

i32 g_unk00ad0bf0 = 0;

static CollectEntry_s *g_unk00ad0bf4 = 0;

// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s {       // size 0x18
    struct COLLECTID *list; // 0x00
    u16 count_x;            // 0x04
    u16 count_y;            // 0x06
    void *unknown_8;        // 0x08
    void *field_c;          // 0x0c
    f32 unknown_10;         // 0x10
    f32 unknown_14;         // 0x14
};

struct GCDataView_s {
    char pad0[0x13c];
    u32 f13c;
    char pad140[0x1c8 - 0x140];
    i16 s1c8;
    char pad1ca[0x240 - 0x1ca];
};

struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;

struct CDATA48_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x48 - 8];
};

struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

// from saga-pc legoapi/collection.cpp
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y) {
    i32 i;

    for (i = 0; i < collection->count_y; i++) {
        if (collection->list[i].id == id) {
            *x = ((float *)&collection->list[i].cheat_code[8])[0];
            *y = ((float *)&collection->list[i].cheat_code[8])[1];
            return;
        }
    }
}

i32 Collection_Got(i32 id, i32 unk);

i32 FUN_008c2d10(i32 a, u32 mask) {
    if (g_unk00ad0bf4 == 0) {
        return 0;
    }
    for (i32 i = 0; i < g_unk00ad0bf0; i++) {
        i32 id = *(i16 *)((char *)g_unk00ad0bf4 + i * 0x1c);
        if (a == -1 || *((i8 *)(GCDataView_s *)GCDataList + id * 0x398 + 0x332) == a) {
            if (mask == 0 || (*(u32 *)((char *)(CDATA48_s *)CDataList + id * 0x48 + 16) & mask) == mask) {
                if (Collection_Got(id, -1) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

i32 AddToCollection(i32 id, i32 unk, i32 unk2);

// from saga-pc legoapi/collection.cpp
extern "C" void CollectAllCharacters(i32 only_story, i32 unk) {
    i32 i;

    for (i = 0; i < g_unk00ad0bf0; i++) {
        if (only_story == 0 || ((COLLECTID *)g_unk00ad0bf4)[i].type == 1) {
            AddToCollection(((COLLECTID *)g_unk00ad0bf4)[i].id, unk, 0);
        }
    }
}

struct Unk640aa0List {
    char *entries;
    char pad4[2];
    u16 count;
};

i32 FUN_008c30a0(Unk640aa0List *list, u32 mask, u32 value, i16 *out, i32 *first, i32 *second, i32 unused) {
    i32 n = 0;
    if (first != NULL) {
        *first = -1;
    }
    if (second != NULL) {
        *second = -1;
    }
    for (i32 i = 0; i < list->count; i++) {
        i32 id = *(i16 *)(list->entries + i * 0x1c);
        if ((*(u32 *)((char *)(CDATA48_s *)CDataList + id * 0x48 + 16) & mask) == value && Collection_Got(id, -1) != 0) {
            if (out != NULL) {
                out[n] = (i16)id;
            }
            n++;
            if (first != NULL) {
                if (*first == -1) {
                    *first = id;
                } else if (second != NULL && *second == -1) {
                    *second = id;
                }
            }
        }
    }
    if (out != NULL) {
        out[n] = -1;
    }
    return n;
}
