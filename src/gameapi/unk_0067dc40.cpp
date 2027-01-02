// from saga-pc gamelib/util/Utilities.cpp

#include "../nu2api/nucore/common.h"
#include <new>
void UtilFrameStart(void);

typedef struct NuTime_s {
    u8 pad00[0x8];
} NuTime;

void NuTimeGetTicksPS(unsigned int *, unsigned int *);
typedef void (*NuTimeGetTicksPS_fn)(NuTime *time);

float NuTimeSeconds(struct nutime_s *);
typedef f32 (*NuTimeSeconds_fn)(NuTime *time);

extern u32 frameStartTimeMS;
extern NuTime frameStartTime;

void UtilFrameStart(void) {
    ((NuTimeGetTicksPS_fn)NuTimeGetTicksPS)(&frameStartTime);
    frameStartTimeMS = (u32)((NuTimeSeconds_fn)NuTimeSeconds)(&frameStartTime);
}
