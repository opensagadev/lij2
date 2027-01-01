// from lij1 legoapi/charpivot.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct CHARPIVOT;

struct CHARPIVOT {
    // size 0x14
    const char *name;
    u8 pad04[0xc];
    i16 character_id; // 0x10
    u8 pad12[0x2];
};

typedef struct CHARPIVOT CHARPIVOT;
#pragma pack(push, 1)
#pragma pack(pop)

void NuGScnRemove(struct nugscn_s *);
typedef i32 (*NuGScnRemove_fn)(const char *name);

extern CHARPIVOT *CharPivot;

void FUN_00843fc0(CHARPIVOT *table) {
    CharPivot = table;
    if (table != NULL) {
        for (; table->name != NULL; ++table) {
            table->character_id = (i16)((NuGScnRemove_fn)NuGScnRemove)(table->name);
        }
    }
}
