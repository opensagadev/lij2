// from lb1 gameapi/unk_0065e670.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
struct nuvec_s;

// Nearest point on a polyline path: returns the squared distance, writes the
// closest point, the two bracketing node indices and the path fractions.
__forceinline f32 FUN_008eec60(void *surf, nuvec_s *pos, nuvec_s *out, i32 *outA, i32 *outB, f32 *frac, f32 *frac2, f32 *total) {
    short *path = (short *)surf;
    if (path == 0) {
        return 1000000000.0f;
    }
    nuvec_s closest;
    nuvec_s prev;
    nuvec_s cur;
    nuvec_s c;
    nuvec_s segA0;
    nuvec_s segA1;
    f32 bestSeg;
    f32 bestAcc;
    i32 index = -1;
    closest.z = closest.y = closest.x = 1000000000.0f;
    char *data = *(char **)(path + 4);
    prev = *(nuvec_s *)data;
    f32 seg = 0.0f;
    f32 acc = 0.0f;
    f32 best = 1000000000.0f;
    i32 i = 1;
    if (1 < *path) {
        do {
            data += path[1];
            cur = *(nuvec_s *)data;
            f32 d = NuLineSegToPointDistSqrEx((nuvec_s *)&prev, (nuvec_s *)&cur, pos, (nuvec_s *)&c);
            if (frac2 != 0 || frac != 0 || total != 0) {
                seg = NuVecDist((nuvec_s *)&prev, (nuvec_s *)&cur, 0);
            }
            if (d < best) {
                best = d;
                closest = c;
                bestSeg = seg;
                bestAcc = acc;
                index = i - 1;
                segA0 = prev;
                segA1 = cur;
            }
            acc += seg;
            prev = cur;
            i++;
        } while (i < *path);
    }
    if (out != 0) {
        *(nuvec_s *)out = closest;
    }
    if (total != 0) {
        *total = acc;
    }
    if (index != -1) {
        if (NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA0, 0) < NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA1, 0)) {
            if (outA != 0) {
                *outA = index;
            }
            if (outB != 0) {
                *outB = index + 1;
            }
            if (frac2 != 0 || frac != 0) {
                f32 d = NuVecDist((nuvec_s *)&segA0, (nuvec_s *)&closest, 0);
                if (frac != 0) {
                    *frac = d / bestSeg;
                }
                if (frac2 != 0) {
                    *frac2 = (d + bestAcc) / acc;
                }
            }
        } else {
            if (outA != 0) {
                *outA = index + 1;
            }
            if (outB != 0) {
                *outB = index;
            }
            if (frac2 != 0 || frac != 0) {
                f32 d = bestSeg - NuVecDist((nuvec_s *)&segA1, (nuvec_s *)&closest, 0);
                if (frac != 0) {
                    *frac = d / bestSeg;
                }
                if (frac2 != 0) {
                    *frac2 = (d + bestAcc) / acc;
                }
            }
        }
    }
    return best;
}
