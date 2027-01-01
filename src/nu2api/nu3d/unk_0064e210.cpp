// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

extern i32 PCRndrGlobalId;
extern u16 PCRndrAmbientId;
extern i32 PCRndrAmbientFlag;
extern f32 PCRndrAmbientR;
extern f32 PCRndrAmbientG;
extern f32 PCRndrAmbientB;
extern struct PcGlobalLightingState PCGlobalLightingState;
extern f32 g_rndr_global_specular;

i32 NuRndrSetAmbientLightSpecular(const NUVEC4 *colour) {
    g_rndr_global_specular = colour->w;
    (*(NUVEC *)&PCGlobalLightingState) = *(const NUVEC *)colour;
    PCRndrAmbientR = colour->x;
    PCRndrAmbientG = colour->y;
    PCRndrAmbientB = colour->z;
    PCRndrGlobalId += 1;
    PCRndrAmbientId += 1;
    PCRndrAmbientFlag = 0;
    return 0;
}
