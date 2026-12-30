// from lb1 gameapi/unk_005d4570.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

typedef struct AREASAVE_s {
    u8 pad00[0xc];
} AREASAVE_s;

struct COLLECTID {
    // size 0x1c
    i16 id;
    u8 pad02[0x1a];
};

struct Sel005d5150 {
    u8 pad00[0x2];
    char kind; // 0x2
    u8 pad03;
    void *p; // 0x4
};

struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
i32 Game_100PercentComplete();
COLLECTID *CollectIDUnlocked(i32);
int FUN_0059cce0();

int FUN_007a8530(Sel005d5150 *s) {
    char k = s->kind;
    if (k == 1) {
        if (s->p != 0) {
            char *a = *(char **)s->p;
            if (a != 0) {
                if (((char *)Game_AreaSave)[(unsigned)(unsigned char)a[0xc8] * 12 + 3] == 0) {
                    return 0;
                }
            }
        }
    } else if (k == 2) {
        unsigned short *q = (unsigned short *)s->p;
        if (q != 0 && *q != 0xffff) {
            if (CollectIDUnlocked((short)*q) == 0) {
                return 0;
            }
        }
    } else if (k == 3) {
        if (Game_100PercentComplete() == 0) {
            return 0;
        }
    } else if (k == 4) {
        if (Game_100PercentComplete() == 0) {
            return 0;
        }
        if (FUN_0059cce0() == 0) {
            return 0;
        }
    }
    return 1;
}
