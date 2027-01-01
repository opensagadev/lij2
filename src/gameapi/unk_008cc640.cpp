// from lij1 gameapi/unk_005c6510.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
struct nuvec_s;
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern f32 g_unk0105ff20;

void FUN_008cc680(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x7c4), g_unk0105ff20);
    ((NuVecAdd_fn)NuVecAdd)(vec, vec, (nuvec_s *)(obj + 0x7d0));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x14));
}

extern f32 g_unk01060158;

void FUN_008cc640(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x7c4), g_unk01060158);
    ((NuVecAdd_fn)NuVecAdd)(vec, vec, (nuvec_s *)(obj + 0x7d0));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x14));
}
