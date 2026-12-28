// from lb1 gameapi/gameobjects_unk.cpp

#include "../batman/worldinfo_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include <string.h>

struct EQUIVALENTOBJECTGROUP_s {
    i16 object_count;
    i16 byte_size;
    nuhspecial_s objects[];
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

i32 NuSpecialCompare(nuhspecial_s *first, nuhspecial_s *second);

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

// from saga legoapi/items/objects/objectsall.cpp
void EquivalentObjects_Configure(WORLDINFO_s *world, char *config) {
    world->equivalent_groups = NULL;
    world->equivalent_group_count = 0;
    if (world->scn140 == NULL) {
        return;
    }

    NUFPAR *parser = NuFParCreateMem("equivalentobjects", config, 0xffff);
    if (parser == NULL) {
        return;
    }

    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    u8 *cursor = world->buf104.u8_ptr;
    world->equivalent_groups = (EQUIVALENTOBJECTGROUP_s *)cursor;
    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "equivalentobjects") != 0) {
            continue;
        }

        EQUIVALENTOBJECTGROUP_s *group = (EQUIVALENTOBJECTGROUP_s *)cursor;
        group->object_count = 0;
        group->byte_size = 4;
        while (NuFParGetWord(parser) != 0) {
            if (NuSpecialFind(world->scn140, &group->objects[group->object_count], parser->word_buf, 1) != 0) {
                ++group->object_count;
                group->byte_size += sizeof(nuhspecial_s);
            }
        }
        if (group->object_count > 0) {
            cursor += group->byte_size;
            ++world->equivalent_group_count;
        }
    }
    NuFParDestroy(parser);
    if (world->equivalent_group_count > 0) {
        world->buf104.addr = ((u32)cursor + 15) & ~15;
    } else {
        world->equivalent_groups = NULL;
    }
}

i32 EquivalentObject_Find(WORLDINFO_s *world, nuhspecial_s *special) {
    if (special != 0 && NuSpecialExistsFn(special)) {
        EQUIVALENTOBJECTGROUP_s *group = world->equivalent_groups;
        if (group != 0) {
            for (i32 group_index = 0; group_index < world->equivalent_group_count; ++group_index) {
                for (i32 i = 0; i < group->object_count; ++i) {
                    if (NuSpecialCompare(special, &group->objects[i])) {
                        for (i32 j = 0; j < group->object_count; ++j) {
                            if (NuSpecialGetVisibilityFn(&group->objects[j])) {
                                *special = group->objects[j];
                                return 1;
                            }
                        }
                        return 0;
                    }
                }
                group = (EQUIVALENTOBJECTGROUP_s *)((u8 *)group + group->byte_size);
            }
        }
    }
    return 0;
}
