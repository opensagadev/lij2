// from lb1 gameapi/utilities_unk.cpp

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "emptystring_unk.h"
#include "gamelib/terrain_init.h"
#include "gamemsg_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numath_types.h"
#include "../nu2api/numath/nutrig.h"
#include "gameapi_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#undef NuFsign

#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "splinepos_unk.h"
// The camera position is its matrix row 3 (+0x30).
#include "../nu2api/nu3d/nucamera.h"

#include "../nu2api/nufile/nufpar.h"
static f32 NuFdiv(f32 a, f32 b);

f32 XZLinesClosest(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, f32 *first, f32 *second);

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);

f32 XZLinesClosest(NUVEC *a0, NUVEC *a1, NUVEC *b0, NUVEC *b1, f32 *ta, f32 *tb);

// Nearest control point of a spline to a position.
void Unk007c6440(nuvec_s *origin, SPLINEPOS_s *result, nugspline_s *spline, i32 looping, i16 first_point, i16 last_point) {
    f32 nearest = 1e9f;
    i32 logical_count;
    i32 index;
    i32 stride;
    NUVEC *point;
    NUVEC *current;
    NUVEC *next;
    NUVEC offset;

    if (result == NULL) {
        return;
    }
    memset(result, 0, sizeof(*result));
    if (origin == NULL || spline == NULL || spline->length <= 1) {
        return;
    }
    result->spline = spline;
    result->looping = (u8)looping;
    logical_count = result->looping ? spline->length + 1 : spline->length;
    if (first_point >= 0) {
        index = first_point;
        if (index >= logical_count) {
            return;
        }
    } else {
        index = 0;
    }
    if (last_point < 0) {
        last_point = spline->length;
    } else if (last_point > spline->length) {
        last_point = spline->length;
    }
    point = (NUVEC *)((u8 *)spline->pts + index * spline->pt_size);
    do {
        f32 distance = NuVecDistSqr(origin, point, &offset);
        if (distance < nearest) {
            nearest = distance;
            result->segment = (i16)index;
        }
        point = (NUVEC *)((u8 *)point + result->spline->pt_size);
        index++;
    } while (index < last_point);

    spline = result->spline;
    stride = spline->pt_size;
    current = (NUVEC *)((u8 *)spline->pts + result->segment * stride);
    next = (NUVEC *)((u8 *)spline->pts + ((result->segment + 1) % spline->length) * stride);
    result->distance = 0.0f;
    result->segment_length = NuVecDist(next, current, &offset);
    result->position = *current;
    result->along = (NuFdiv(result->distance, result->segment_length) + result->segment) / (logical_count - 1);
}

void GetNearestSplinePos(nugspline_s *sa, i32 loop_a, SPLINEPOS_s *pa, nugspline_s *sb, i32 loop_b, SPLINEPOS_s *pb) {
    f32 closest = 1e9f;
    i32 first_count;
    i32 second_count;
    i32 i;
    i32 j;
    i32 first_segment;
    i32 second_segment;
    NUVEC *first_start;
    NUVEC *first_end;
    NUVEC *second_start;
    NUVEC *second_end;
    f32 distance;
    f32 first_fraction;
    f32 second_fraction;
    NUVEC direction;

    memset(pa, 0, sizeof(*pa));
    memset(pb, 0, sizeof(*pb));
    pa->spline = sa;
    pa->looping = (u8)loop_a;
    pb->spline = sb;
    pb->looping = (u8)loop_b;
    if (sa == NULL || sb == NULL || sa->length == 0 || sb->length == 0) {
        return;
    }
    first_count = sa->length;
    if (loop_a) {
        first_count++;
    }
    second_count = sb->length;
    if (loop_b) {
        second_count++;
    }
    for (i = 0; i < first_count - 1; ++i) {
        first_segment = i % sa->length;
        first_start = &sa->pts[first_segment];
        first_end = &sa->pts[(i + 1) % sa->length];
        for (j = 0; j < second_count; ++j) {
            second_segment = j % sb->length;
            second_start = &sb->pts[second_segment];
            second_end = &sb->pts[(j + 1) % sb->length];
            distance = XZLinesClosest(first_start, first_end, second_start, second_end, &first_fraction, &second_fraction);
            if (distance < closest) {
                closest = distance;
                pa->segment = (i16)first_segment;
                pa->distance = first_fraction;
                pb->segment = (i16)second_segment;
                pb->distance = second_fraction;
                if (distance == 0.0f) {
                    break;
                }
            }
        }
    }
    first_start = &sa->pts[pa->segment];
    first_end = &sa->pts[(pa->segment + 1) % sa->length];
    pa->segment_length = NuVecDist(first_end, first_start, &direction);
    pa->distance *= pa->segment_length;
    MoveSplinePosition(pa, 1e-5f);
    second_start = &sb->pts[pb->segment];
    second_end = &sb->pts[(pb->segment + 1) % sb->length];
    pb->segment_length = NuVecDist(second_end, second_start, &direction);
    pb->distance *= pb->segment_length;
    MoveSplinePosition(pb, 1e-5f);
}

void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
