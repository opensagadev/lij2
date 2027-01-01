// from lij1 gameapi/unk_005c4a60.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct TRANSFORM_TYPE_s {
    char *name; // 0x0
    u8 *id;     // 0x4
    u8 pad08[0x8];
} TRANSFORM_TYPE_s;

extern TRANSFORM_TYPE_s *TransformTypes;
extern i32 NumTransformTypes;

void RegisterTransformTypes(TRANSFORM_TYPE_s *types, i32 count) {
    NumTransformTypes = 0;
    if (types != NULL && count >= 1 && count <= 3) {
        TransformTypes = types;
        for (; types->name != NULL; types++) {
            NumTransformTypes++;
            *types->id = NumTransformTypes;
        }
    }
}
