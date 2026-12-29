// from lij1 gameapi/unk_0048d3f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
struct GameObject_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
extern nuvec_s v010;
int FUN_008bbf90(void);

void FUN_008c0d70(__int64, int, int, int, struct nuvec_s *, struct nuvec_s *, float, int, float, float, int, int, int);
typedef void (*FUN_008c0d70_fn)(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel, f32 f, i32 d, f32 g, f32 h, GameObject_s *obj,
                                i32 e, i32 k);

void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e) {
    if (b != 0) {
        ((FUN_008c0d70_fn)FUN_008c0d70)(type, 0, b, 0, pos, &v010, 5.0f, d, 1.0f, 2000000.0f, 0, e, 0);
    } else {
        ((FUN_008c0d70_fn)FUN_008c0d70)(type, FUN_008bbf90(), 0, 0, pos, &v010, 5.0f, d, 1.0f, 2000000.0f, 0, e, 0);
    }
}
