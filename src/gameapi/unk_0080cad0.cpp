// from lij1 gameapi/unk_00616130.cpp

#include "../nu2api/nucore/common.h"

struct ItemTable {
    char *items; // 0x0
    i32 count;   // 0x4
};

struct SuitRouteRecord;

struct SuitRouteList {
    SuitRouteRecord *items; // 0x0
    i32 count;              // 0x4
};

extern SuitRouteList *g_itemTable;

char *FUN_0080cad0(i32 id) {
    ItemTable *t = (ItemTable *)g_itemTable;
    i32 i;
    i32 count = t->count;
    char *items;
    char *p;
    i = 0;
    if (count > 0) {
        items = t->items;
        p = items + 0x40;
        do {
            if (*(i16 *)p == id) {
                return items + i * 0x510;
            }
            i++;
            p += 0x510;
        } while (i < count);
    }
    return 0;
}
