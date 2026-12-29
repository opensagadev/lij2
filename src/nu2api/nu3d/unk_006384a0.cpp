// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

extern i32 PCRndrGlobalId;
extern u16 PCRndrAmbientId;
extern i32 PCRndrAmbientFlag;
extern f32 PCRndrAmbientR;
extern f32 PCRndrAmbientG;
extern f32 PCRndrAmbientB;
extern struct PcGlobalLightingState PCGlobalLightingState;

static inline void SetAmbientIntensity_006ca150(const NUVEC *colour) {
    PCRndrAmbientR = colour->x;
    PCRndrAmbientG = colour->y;
    PCRndrAmbientB = colour->z;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

void PcSetAmbientLight(const NUVEC *colour) {
    (*(NUVEC *)&PCGlobalLightingState) = *colour;
    SetAmbientIntensity_006ca150(colour);
}
