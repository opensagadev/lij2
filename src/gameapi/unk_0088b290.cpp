// from lij1 legogame/unk_005eb9f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
typedef struct GIZMO_s GIZMO;
struct nuvec_s;
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

void NuVecScale(nuvec_s *out, nuvec_s *v, float s);

struct PushBlockDirView {
    u8 pad00[0x184];
    nuvec_s dir; // 0x184
    u8 pad190[0x34];
    u32 flags; // 0x1c4
};

extern "C" void KnockPushBlock(PushBlockDirView *block, nuvec_s *v) {
    if (block != NULL) {
        block->dir.x = -v->x;
        block->dir.y = -v->y;
        block->dir.z = -v->z;
        NuVecScale(&block->dir, &block->dir, 0.005f);
        block->flags |= 0x80;
    }
}
