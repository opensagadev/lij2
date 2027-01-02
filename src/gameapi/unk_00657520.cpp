// from saga-pc gamelib/util/Utilities.cpp

#include "../nu2api/nucore/common.h"
#include <new>
u32 UtilGetTime(void);

typedef struct NuTime_s {
    u8 pad00[0x8];
} NuTime;

extern "C" void NuTimeGet(NuTime *time);

void NuTimeGetTicksPS(unsigned int *, unsigned int *);
typedef f32 (*NuTimeGetTicksPS_fn)(NuTime *time);

u32 UtilGetTime(void) {
    NuTime now;
    NuTimeGet(&now);
    return (u32)((NuTimeGetTicksPS_fn)NuTimeGetTicksPS)(&now);
}
