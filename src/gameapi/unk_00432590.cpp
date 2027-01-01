// from lij1 legoapi/characters.cpp

#include "../nu2api/nucore/common.h"
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

i32 FUN_00432590(i32 id, i16 *list, i32 count) {
    for (i32 i = 0; i < count; i++) {
        if (list[i] == id) {
            return 1;
        }
    }
    return 0;
}
