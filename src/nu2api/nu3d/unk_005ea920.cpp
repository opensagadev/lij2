// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>

void PCApplyGammaTable(u8 *colour, const u8 *table, i32 offset) {
    i32 r;
    i32 g;
    i32 b;
    if (colour[0] == 0 && colour[1] == 0 && colour[2] == 0) {
        b = g = r = table[0];
    } else {
        r = table[colour[0]] + offset;
        g = table[colour[1]] + offset;
        b = table[colour[2]] + offset;
    }
    if (r > 255) {
        r = 255;
    }
    if (g > 255) {
        g = 255;
    }
    if (b > 255) {
        b = 255;
    }
    if (r < 0) {
        r = 0;
    }
    if (g < 0) {
        g = 0;
    }
    if (b < 0) {
        b = 0;
    }
    colour[0] = r;
    colour[1] = g;
    colour[2] = b;
}

typedef struct NUHGOBJ_POI {
    u8 pad00[0x50];
} NUHGOBJ_POI;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x18c];
    NUHGOBJ_POI *points;   // 0x18c
    i32 point_index_count; // 0x190
    u8 *point_index_map;   // 0x194
    u8 pad198[0x34];
} NUHGOBJ_EVAL;

struct Unk006c8760Inner {
    u8 pad00[0x3c];
    f32 value; // 0x3c
};

struct Unk006c8760Obj {
    u8 pad00[0x4];
    Unk006c8760Inner *inner; // 0x4
};

static inline f32 Unk006f1c80Clamp(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

void NuSetInnerClamped(Unk006c8760Obj *obj, i32, f32 v) {
    Unk006c8760Inner *in = obj->inner;
    if (in != 0) {
        in->value = Unk006f1c80Clamp(v, 0.0f, 1.0f);
    }
}

int FUN_005eac10(void *object_, int index_) {
    NUHGOBJ_EVAL *object = (NUHGOBJ_EVAL *)object_;
    u8 index = (u8)index_;
    if (index < object->point_index_count) {
        index = object->point_index_map[index];
        if (index != 0xff) {
            return (int)(&object->points[index]);
        }
    }
    return (int)(NULL);
}
