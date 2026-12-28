// from lb1 gameapi/gamelib/terrain.c

#include "../../nu2api/nu3d/nucamera.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/nuinline_fn_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#undef IS_SNAN

#undef IS_SNAN

void FullDeflect(NUVEC *normal, NUVEC *movement, NUVEC *result) {
    f32 deflection = (-movement->y * normal->y) + (-movement->x * normal->x) + (-movement->z * normal->z) + 0.0003f;
    result->x = normal->x * deflection + movement->x;
    result->y = normal->y * deflection + movement->y;
    result->z = normal->z * deflection + movement->z;
}

void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result) {
    f32 reflection = (-movement->y * normal->y) + (-movement->x * normal->x) + (-movement->z * normal->z);
    result->x = normal->x * reflection * 2.0f + movement->x;
    result->y = normal->y * reflection * 2.0f + movement->y;
    result->z = normal->z * reflection * 2.0f + movement->z;
}
