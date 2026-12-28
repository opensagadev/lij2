// from lb1 nu2api/numath/nugraph_gen.cpp

#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "numath_types.h"
#include "nuvec.h"
#include <stddef.h>

// TCS layout, from saga-pc legoapi/legoapi_types.h

static i32 curve_points = 0;
static nuvec_s *curve = 0;
static nuvec_s *control = 0;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

struct nuvec_s;

extern "C" void nugraphFreeTempCurveData(void);

extern "C" void *NuMemAllocFn(i32 size, const char *file, i32 line);

void nugraph_linear(i32 segment_count, NUVEC *control_points, NUVEC *out, i32 n);

void nugraph_catmullrom(i32 segment_count, NUVEC *control_points, NUVEC *out, i32 n);

extern "C" void nugraph_bspline(i32 segment_count, i32 degree, NUVEC *control_points, NUVEC *output, i32 output_count);

// from saga-pc nu2api/numath_includes.cpp
i32 nugraphCalcCurve(nugraph_s *graph, i32 point_count) {
    i32 i;
    if (graph == NULL) {
        return 0;
    }
    nugraphFreeTempCurveData();
    if (curve == NULL) {
        curve = static_cast<NUVEC *>(NuMemAllocFn(100 * sizeof(NUVEC), SOURCE_DIR "\\nu2api\\numath\\nugraph_gen.cpp", 0x4b0));
    }
    if (control == NULL) {
        control = static_cast<NUVEC *>(NuMemAllocFn(8 * sizeof(NUVEC), SOURCE_DIR "\\nu2api\\numath\\nugraph_gen.cpp", 523));
    }
    if (curve == NULL || control == NULL) {
        return 0;
    }
    if (point_count > 100) {
        point_count = 100;
    }
    curve_points = point_count;
    for (i = 0; i < graph->point_count; ++i) {
        control[i].x = graph->x[i];
        control[i].y = graph->y[i];
        control[i].z = 0.0f;
    }
    switch (graph->interpolation) {
        case 0:
            nugraph_linear(graph->point_count - 1, control, curve, curve_points);
            break;
        case 1:
            nugraph_catmullrom(graph->point_count - 1, control, curve, curve_points);
            break;
        case 2:
            nugraph_bspline(graph->point_count - 1, 3, control, curve, curve_points);
            break;
    }
    return 1;
}

extern "C" f32 nugraphGetXatT(nugraph_s *graph, f32 t);

extern "C" f32 nugraphGetYatT(nugraph_s *graph, f32 t);

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

int NuFileWrite(int file, void *data, int size);
int NuFileOpen(char *path, int mode);
void NuFileClose(int file);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
extern "C" i32 nugraphGenerateLookupTable(nugraph_s *graph, f32 *table, i32 table_count) {
    i32 i;
    f32 x;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 fraction;
    f32 parameter = 0.0f;
    f32 table_step = 1.0f / (f32)(table_count - 1);

    nugraphCalcCurve(graph, 100);
    for (i = 0; i < table_count; ++i) {
        x = (f32)i * table_step;
        x0 = nugraphGetXatT(graph, parameter);
        x1 = nugraphGetXatT(graph, parameter + 1.0f / 99.0f);
        while (x >= x1) {
            parameter += 1.0f / 99.0f;
            x0 = x1;
            x1 = nugraphGetXatT(graph, parameter + 1.0f / 99.0f);
        }
        if (x0 == x1) {
            fraction = 0.0f;
        } else {
            fraction = (x - x0) / (x1 - x0);
        }
        y0 = nugraphGetYatT(graph, parameter);
        y1 = nugraphGetYatT(graph, parameter + 1.0f / 99.0f);
        table[i] = y0 + (y1 - y0) * fraction;
        if (table[i] > 1.0f) {
            table[i] = 1.0f;
        }
        table[i] = graph->y_extent * table[i];
    }
    return 0;
}

int NuFileRead(int file, void *buf, int size);

struct legacy_nugraph_s {
    char pad0[0x38];
    i8 interpolation;
    i8 point_count;
    char pad1[2];
    f32 x[8];
    char pad2[0x60];
    f32 y[8];
    char pad3[0x13c - 0xdc];
    f32 x_scale;
    f32 y_scale;
    f32 x_extent;
    f32 y_extent;
    f32 x_offset;
    f32 y_offset;
};

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
