// from lb1 gameapi/playeritems_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct nulistlnk_s {
    u8 pad00[0x8];
} NULISTLNK;

typedef struct nulisthdr_s {
    u8 pad00[0x8];
} NULISTHDR;

extern "C" NULISTLNK *NuListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

void FUN_00799190(u8 *obj) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0x980);
    *(u64 *)(obj + 0x9b0) = 0;
    for (u8 *node = (u8 *)NuListGetHead(list); node != 0; node = (u8 *)NuListGetNext(list, (NULISTLNK *)node)) {
        if (node[0x26] == 2) {
            *(u64 *)(obj + 0x9b0) |= *(u64 *)(*(u8 **)(node + 8) + 0x40);
        }
    }
}
