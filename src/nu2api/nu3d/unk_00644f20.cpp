// from lij1 nu2api/nu3d/nutexanm_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct NUANIM_TIME2;
extern "C" i32 NuAtan2D(f32 dx, f32 dy);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct NUANIM_LEGACY_CURVE {
    u8 pad00[0x10];
} NUANIM_LEGACY_CURVE;

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
f32 (*Unk_CurveEvalUser_006eac00(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);

void NuRndrAnglesZX(NUVEC *direction, NUVEC *angles) {
    NUVEC rotated;
    angles->x = NuAtan2D(direction->z, direction->y);
    NuVecRotateX(&rotated, direction, -(i32)angles->x);
    angles->z = -(f32)NuAtan2D(rotated.x, rotated.y);
}
