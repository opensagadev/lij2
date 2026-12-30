// from lb1 batman/unk_0060d0d0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
i32 NuStrICmp(const char *a, const char *b);

typedef struct LEVELDATA_s {
    u8 pad00[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x4b0];
} LEVELDATA;

struct LEVELDATA_s;
int NuStrICmp(const char *a, const char *b);
extern i32 LEVELCOUNT;
extern LEVELDATA *LDataList;

LEVELDATA *Level_FindByName(char *name, i32 *idx_out) {
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (NuStrICmp(LDataList[i].name, name) == 0) {
            if (idx_out != 0) {
                *idx_out = i;
            }

            return &LDataList[i];
        }
    }

    if (idx_out != 0) {
        *idx_out = -1;
    }

    return 0;
}
