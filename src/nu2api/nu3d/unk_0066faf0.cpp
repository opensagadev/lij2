// from lij1 nu2api/nu3d/nuspecial_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>
i32 NuStrICmp(const char *a, const char *b);
struct nugscn_s;

struct nugspline_s {
    u8 pad00[0x4];
    char *name; // 0x4
    u8 pad08[0x4];
};

struct nugscn_s {
    u8 pad00[0x30];
    int numsplines;       // 0x30
    nugspline_s *splines; // 0x34
    u8 pad38[0xdc];
};

nugspline_s *NuSplineFind(nugscn_s *scene, char *name) {
    int i;
    nugspline_s *s;
    if (scene) {
        s = scene->splines;
        for (i = 0; i < scene->numsplines; i++, s++) {
            if (NuStrICmp(name, s->name) == 0) {
                return s;
            }
        }
    }
    return 0;
}
