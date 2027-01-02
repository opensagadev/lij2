// from lsw2 legogame/creature.cpp

#include "../nu2api/nucore/common.h"
typedef struct nuvec_s NUVEC;

typedef struct nuvec4_s {
    float x;
    float y;
    float z;
    float w;
} NUVEC4;

typedef struct numtx_s {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTX;

typedef void nuhgobjevalanimblendrootfn(NUMTX *m, void *rootdata, NUVEC *t1, NUVEC *t2, NUVEC *loc_off, float blend);

static __inline void VuVecCopy(NUVEC4 *v, NUVEC4 *v0) {
    v->x = v0->x;
    v->y = v0->y;
    v->z = v0->z;
    v->w = v0->w;
}

void VuMtxCopy(NUMTX *m, NUMTX *m0) {
    VuVecCopy((NUVEC4 *)&m->_00, (NUVEC4 *)&m0->_00);
    VuVecCopy((NUVEC4 *)&m->_10, (NUVEC4 *)&m0->_10);
    VuVecCopy((NUVEC4 *)&m->_20, (NUVEC4 *)&m0->_20);
    VuVecCopy((NUVEC4 *)&m->_30, (NUVEC4 *)&m0->_30);
}
