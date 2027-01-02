// from saga-pc nu2api/numath_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" void saga_fn_NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
f32 NuVecMag(NUVEC *vec);

typedef struct NUVEC4 {
    u8 pad00[0x10];
} NUVEC4;

struct NUVEC4;

typedef union nuplane_s { // size 0x10

    struct {   // size 0x10
        f32 a; // 0x0
        f32 b; // 0x4
        f32 c; // 0x8
        f32 d; // 0xc
    };

    struct {          // size 0x10
        NUVEC normal; // 0x0
        f32 distance; // 0xc
    };

    NUVEC4 equation;
} NUPLANE;

extern "C" i32 saga_fn_NuPlnLine(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 NuPtInPoly(NUVEC *, NUVEC *, NUVEC *, NUVEC *, NUPLANE *);
f32 NuVecMag(NUVEC *v0);
extern "C" i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane);

extern "C" i32 NuPlnLine2(NUPLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *start, NUVEC *end, NUVEC *out, f32 *distance,
                          f32 *fraction) {
    if (saga_fn_NuPlnLine(plane, start, end, out)) {
        if (NuPtInPoly(out, a, b, c, plane)) {
            if (distance != NULL || fraction != NULL) {
                f32 hit_distance;
                f32 line_length;
                NUVEC delta;
                NUVEC line;
                saga_fn_NuVecSub(&delta, out, start);
                hit_distance = NuVecMag(&delta);
                if (distance != NULL) {
                    *distance = hit_distance;
                }
                if (fraction != NULL) {
                    saga_fn_NuVecSub(&line, end, start);
                    line_length = NuVecMag(&line);
                    *fraction = hit_distance / line_length;
                }
            }
            return 1;
        }
    }
    return 0;
}
