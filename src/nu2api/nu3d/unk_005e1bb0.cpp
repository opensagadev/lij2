// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

typedef struct NUHGOBJ_POI {
    u8 pad00[0x50];
} NUHGOBJ_POI;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x18c];
    NUHGOBJ_POI *points;   // 0x18c
    i32 point_index_count; // 0x190
    u8 *point_index_map;   // 0x194
    u8 pad198[0x2c];
} NUHGOBJ_EVAL;

NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index) {
    if (index < object->point_index_count) {
        index = object->point_index_map[index];
        if (index != 0xff) {
            return &object->points[index];
        }
    }
    return NULL;
}
