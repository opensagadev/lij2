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

struct GameAnimSpecialIndy {
    u8 pad00[0x24];
    i32 special[3]; // 0x24, the handle
};

// Indy 2 keeps the special handle and the flags in an object of its own.
struct GameAnimObjectIndy {
    u8 pad00[0x18];
    GameAnimSpecialIndy *special_owner; // 0x18
    u8 pad1c[0x28 - 0x1c];
    u8 flags; // 0x28
};

struct GameAnimLinkIndy {
    void *unk0;
    GameAnimLinkIndy *next;     // 0x04
    GameAnimObjectIndy *object; // 0x08
    f32 start_frame;            // 0x0c
    f32 end_frame;              // 0x10
};

void GameAnimSet_GetFrameRangeUnk00912cb0(GAMEANIMSET *set) {
    GameAnimLinkIndy *obj;

    if (set != NULL) {
        set->min_frame = 1000000000.0f;
        obj = (GameAnimLinkIndy *)set->objects;
        set->max_frame = 1.0f;
        set->animated_count = 0;
        for (; obj != NULL; obj = obj->next) {
            if ((obj->object->flags & 0x10) != 0) {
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
    for (GameAnimLinkIndy *link = (GameAnimLinkIndy *)set->objects; link != NULL; link = link->next) {
        GameAnimObjectIndy *object = link->object;
        if (NuSpecialCompare((nuhspecial_s *)&object->special_owner->special, special) != 0) {
            GameAnimSet_RemoveObject(set, (GAMEANIMOBJ *)link, 1);
            return;
        }
    }
}
