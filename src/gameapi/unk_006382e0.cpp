// from lsw2 legoapi/gizturret.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s {
    float x;
    float y;
    float z;
} NUVEC;

float DistanceSqr(NUVEC *a, NUVEC *b) {
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}
