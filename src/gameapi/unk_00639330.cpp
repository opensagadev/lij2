// from lb1 gameapi/unk_00639330.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "contextopponent_unk.h"
#include "gameobject_unk.h"
#include <string.h>
extern nuvec_s v001;

i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent, f32 gap) {
    nuvec_s forward;
    nuvec_s difference;
    f32 distance;
    f32 dot;
    f32 radius;
    f32 radius_squared;
    if (object->force_target == 0) {
        return 0;
    }
    NuVecRotateY(&forward, &v001, object->u246);
    distance = NuVecDistSqr(&opponent->position, &object->position, &difference);
    dot = forward.x * difference.x + forward.z * difference.z;
    if ((!object->facing_reversed && dot >= 0.0f) || (object->facing_reversed && dot <= 0.0f)) {
        radius = object->radius + opponent->radius;
        radius += gap;
        radius_squared = radius * radius;
        if (distance < radius_squared) {
            return 1;
        }
    }
    return 0;
}
