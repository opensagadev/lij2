// from lb1 nu2api/numath/nugraph_gen.cpp

#include "numath_types.h"
// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

int NuFileWrite(int file, void *data, int size);

// from saga-pc nu2api/numath_includes.cpp
extern "C" i32 nugraphFileSaveGraphOnlyToFile(nugraph_s *graph, NUFILE file) {
    i32 version = 2;
    if (file != 0) {
        NuFileWrite(file, &version, sizeof(version));
        NuFileWrite(file, graph, sizeof(*graph));
        return 1;
    }
    return 0;
}
