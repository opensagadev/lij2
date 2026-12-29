// from lij1 legoapi/gizbuildit_00610c90.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
typedef struct gameanimset_s GAMEANIMSET;
#define GIZBUILDIT_BUILD_BUILT 2

struct gameanimset_s {
    u8 pad00[0x28];
};

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDIT;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

void FUN_009139b0(struct GameAnimSetIndy *, int);
typedef void (*FUN_009139b0_fn)(GAMEANIMSET *set, i32 visibility);

struct gameanimset_s;

typedef struct GIZBUILDIT {
    u8 pad00[0x18];
    struct GIZBUILDIT *linked_buildit; // 0x18
    u8 pad1c[0x6c];
    struct gameanimset_s *anim_set; // 0x88
    u8 pad8c[0x74];
    u8 build_state; // 0x100
    u8 pad101[0x5];
    u16 state_flags; // 0x106
    u8 pad108[0x6];

    union { // size 0x2
        u16 availability_flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x7a:0
            u16 visible : 1;         // 0x7a:1
            u16 flag_04 : 1;         // 0x7a:2
            u16 unknown_bits_3 : 4;  // 0x7a:3
            u16 flag_80 : 1;         // 0x7a:7
            u16 unknown_bit_8 : 1;   // 0x7a:8
            u16 reward_released : 1; // 0x7a:9
        } availability;
    }; // 0x7a
} GIZBUILDIT;

extern "C" void (*GizBuildIt_FinishFn)(struct GIZBUILDIT *input);
extern "C" void GizBuildIt_Finish(struct GIZBUILDIT *buildit);

extern "C" void GizBuildIt_Finish(GIZBUILDIT *buildit) {
    buildit->build_state = GIZBUILDIT_BUILD_BUILT;
    if ((buildit->state_flags & 2) != 0) {
        if (buildit->linked_buildit == NULL) {
            ((FUN_009139b0_fn)FUN_009139b0)(buildit->anim_set, 0);
        }
        buildit->availability_flags &= (u16)~2u;
    }
    if (GizBuildIt_FinishFn != NULL) {
        GizBuildIt_FinishFn(buildit);
    }
}
