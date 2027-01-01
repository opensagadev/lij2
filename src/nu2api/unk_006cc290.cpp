// from lij1 nu2api/numath_includes.cpp

#include "../nu2api/nucore/common.h"
struct nugraph_s;
typedef i32 NUFILE;

int NuFileOpenDF(char *, int, struct NUDATHDR *, int);
typedef NUFILE (*NuFileOpenDF_fn)(const char *, i32);

void NuFileClose(NUFILE file);
typedef struct nugraph_s nugraph_s;

struct nugraph_s {
    u8 pad00[0x5c];
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern "C" i32 nugraphFileLoadGraphOnlyToFile(nugraph_s *graph, NUFILE file);

extern "C" i32 nugraphFileLoadGraphOnly(nugraph_s *graph, char *filename) {
    i32 result = 0;
    NUFILE file = ((NuFileOpenDF_fn)NuFileOpenDF)(filename, 0);
    if (file != 0) {
        result = nugraphFileLoadGraphOnlyToFile(graph, file);
        NuFileClose(file);
    }
    return result;
}
