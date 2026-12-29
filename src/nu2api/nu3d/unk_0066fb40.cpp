// from lij1 nu2api/nu3d/nuspecial_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
i32 NuStrICmp(const char *a, const char *b);
char *NuStrIStr(char *str, char *sub);
struct nugscn_s;

struct nugspline_s {
    u8 pad00[0x4];
    char *name; // 0x4
    u8 pad08[0x4];
};

struct nugscn_s {
    u8 pad00[0x34];
    int numsplines;       // 0x34
    nugspline_s *splines; // 0x38
    u8 pad3c[0xdc];
};

int NuStrNICmp(const char *a, const char *b, int n);

i32 NuSplineFindAllSub(nugscn_s *scene, char *name, nugspline_s **results, i32 capacity) {
    i32 count;
    nugspline_s *spline;
    i32 index;
    if (capacity <= 0 || scene == NULL) {
        return 0;
    }
    count = 0;
    spline = scene->splines;
    for (index = 0; index < scene->numsplines; ++spline, ++index) {
        if (NuStrIStr(spline->name, name) != NULL) {
            results[count++] = spline;
            if (count >= capacity) {
                return count;
            }
        }
    }
    return count;
}

extern "C" int NuSplineFindAllBeg(nugscn_s *scene, char *name, nugspline_s **results, int capacity) {
    if (capacity <= 0 || scene == 0) {
        return 0;
    }
    int count = 0;
    nugspline_s *spline = scene->splines;
    for (int i = 0; i < scene->numsplines; spline++, i++) {
        if (NuStrNICmp(name, spline->name, -1) == 0) {
            results[count++] = spline;
            if (count >= capacity) {
                break;
            }
        }
    }
    return count;
}

nugspline_s *NuSplineFindNextBeg(nugscn_s *scene, char *name, nugspline_s *previous) {
    if (scene == 0) {
        return 0;
    }
    nugspline_s *spline = previous + 1;
    if (previous == 0) {
        spline = scene->splines;
    }
    nugspline_s *end = scene->splines + scene->numsplines;
    for (; spline < end; spline++) {
        if (NuStrNICmp(name, spline->name, -1) == 0) {
            return spline;
        }
    }
    return 0;
}

struct TEXTURE_ANIM_PROGRAM {
    // size 0x1bc
    TEXTURE_ANIM_PROGRAM *next;
    TEXTURE_ANIM_PROGRAM *previous; // 0x4
    char name[32];                  // 0x8
    u8 pad28[0x194];
};

extern struct NuTexAnmProg *g_texAnmProgs;

TEXTURE_ANIM_PROGRAM *NuTexAnimProgFind(const char *name) {
    TEXTURE_ANIM_PROGRAM *program;
    for (program = (TEXTURE_ANIM_PROGRAM *)(*(void **)&g_texAnmProgs); program != NULL; program = program->next) {
        if (NuStrICmp(name, program->name) == 0) {
            break;
        }
    }
    return program;
}
