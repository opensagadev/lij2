// from lb1 gameapi/unk_00603a30.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "gameanim_unk.h"
#include <stddef.h>

void GameAnimSet_GetFrameRangeUnk00912cb0(GAMEANIMSET *set) {
    GAMEANIMOBJ *obj;

    if (set != NULL) {
        set->min_frame = 1000000000.0f;
        obj = set->objects;
        set->max_frame = 1.0f;
        set->animated_count = 0;
        for (; obj != NULL; obj = obj->next) {
            if (obj->instance_anim != NULL) {
                if (obj->start_frame < set->min_frame) {
                    set->min_frame = obj->start_frame;
                }
                if (obj->end_frame > set->max_frame) {
                    set->max_frame = obj->end_frame;
                }
                set->animated_count++;
            }
        }
        if (set->animated_count == 0) {
            set->max_frame = set->min_frame = 0.0f;
        }
    }
}

void GameAnimSet_RemoveObject(GAMEANIMSET *set, GAMEANIMOBJ *object, i32 unk);

void GameAnimSet_RemoveAllObjects(GAMEANIMSET *set) {
    if (set != NULL) {
        while (set->objects != NULL) {
            GameAnimSet_RemoveObject(set, set->objects, 0);
        }
    }
}

int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

void GameAnimSet_RemoveSpecial(GAMEANIMSET *set, nuhspecial_s *special) {
    if (set == NULL || special == NULL) {
        return;
    }
    GAMEANIMOBJ *object = set->objects;
    while (object != NULL && NuSpecialCompare(&object->special, special) == 0) {
        object = object->next;
    }
    if (object != NULL) {
        GameAnimSet_RemoveObject(set, object, 1);
    }
}
