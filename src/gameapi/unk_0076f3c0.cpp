// from lsw2 legoapi/lighting.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s {
    float x;
    float y;
    float z;
} NUVEC;

typedef struct nucolour3_s {
    u8 pad00[0xc];
} NUCOLOUR3;

extern "C" int NuRndrSetAmbientLight(NUVEC *c0);
extern "C" int NuRndrSetDirectionalLights(NUVEC *d0, NUCOLOUR3 *c0, NUVEC *d1, NUCOLOUR3 *c1, NUVEC *d2, NUCOLOUR3 *c2);
extern "C" void FUN_0076f3c0(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1, NUVEC *direction1, NUVEC *colour2, NUVEC *direction2,
                             NUVEC *ambient);

extern "C" void FUN_0076f3c0(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1, NUVEC *direction1, NUVEC *colour2, NUVEC *direction2,
                             NUVEC *ambient) {
    NuRndrSetDirectionalLights(direction0, (NUCOLOUR3 *)colour0, direction1, (NUCOLOUR3 *)colour1, direction2, (NUCOLOUR3 *)colour2);
    NuRndrSetAmbientLight(ambient);
}
