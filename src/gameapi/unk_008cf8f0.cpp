// from lb1 gameapi/unk_005caa40.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct GAMEANIMSET_s;
struct GAMEANIMSET_s;

typedef struct GIZBUILDIT_s {
    u8 pad00[0x88];
    void *parts; // 0x88
    u8 pad8c[0x4];
    void *p18; // 0x90
    u8 pad94[0x62];
    u16 active : 1;  // 0xf6
    u16 visible : 1; // 0xf6
    u16 b2 : 1;      // 0xf6
    u16 b3 : 1;      // 0xf6
    u16 b4 : 1;      // 0xf6
    u16 b5 : 1;      // 0xf6
    u16 b6 : 1;      // 0xf6
    u16 b7 : 1;      // 0xf6
    u16 b8 : 1;      // 0xf6
    u16 b9 : 1;      // 0xf6
} GIZBUILDIT;

void FUN_009139b0(struct GameAnimSetIndy *, int);
typedef void (*FUN_009139b0_fn)(struct GAMEANIMSET_s *set, i32 visibility);

void FUN_008cf8f0(GIZBUILDIT *buildit) {
    if (buildit != NULL) {
        if (buildit->p18 == NULL) {
            ((FUN_009139b0_fn)FUN_009139b0)((GAMEANIMSET_s *)buildit->parts, 0);
        }
        buildit->visible = 0;
    }
}
