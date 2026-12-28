// from lb1 nu2api/numath/nugraph_gen.cpp

#include "numath_types.h"
#include "nuvec.h"
#include <stddef.h>
extern i32 curve_points;
extern nuvec_s *curve;
struct nuvec_s;

// from saga-pc nu2api/numath_includes.cpp
extern "C" f32 nugraphGetXatT(nugraph_s *graph, f32 t) {
    i32 index;
    t *= (f32)curve_points;
    // MATCH-EXCEPTION: The native index conversion adds 0.5 then truncates,
    // including for negative positions.
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): retain the native index
    // conversion.
    index = (i32)(t + 0.5f);
    if (index >= curve_points) {
        index = curve_points - 1;
    }
    if (curve == NULL) {
        return 0.0f;
    }
    return curve[index].x;
}

// from saga-pc nu2api/numath_includes.cpp
extern "C" f32 nugraphGetYatT(nugraph_s *graph, f32 t) {
    i32 index;
    t *= (f32)curve_points;
    // MATCH-EXCEPTION: The native index conversion adds 0.5 then truncates,
    // including for negative positions.
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): retain the native index
    // conversion.
    index = (i32)(t + 0.5f);
    if (index >= curve_points) {
        index = curve_points - 1;
    }
    if (curve == NULL) {
        return 0.0f;
    }
    return curve[index].y;
}

f32 nugraphGetYatX(nugraph_s *graph, f32 x, i32 iterations);

// from saga-pc nu2api/numath_includes.cpp
extern "C" f32 nugraphGetYatXScaled(nugraph_s *graph, f32 x, i32 iterations) {
    return graph->y_extent * graph->y_scale * nugraphGetYatX(graph, x, iterations);
}
