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
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

i32 NuFParGetInt(NUFPAR *parser);

typedef struct PORTALDOOR_s {
    nuhspecial_s special; // 0x00
    u16 flags;            // 0x0c
    u8 portal_id;         // 0x0e
    u8 pad_0f;
} PORTALDOOR;

// from saga legoapi/gizmos/transport/gizportal.cpp
void PortalDoors_Configure(WORLDINFO_s *world, char *config) {
    world->portal_doors = NULL;
    world->portal_door_count = 0;
    if (world->scn140 == NULL) {
        return;
    }

    NUFPAR *parser = NuFParCreateMem("portaldoors", config, 0xffff);
    if (parser == NULL) {
        return;
    }

    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    PORTALDOOR *portal_door = (PORTALDOOR *)world->buf104.void_ptr;
    world->portal_doors = portal_door;

    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "portaldoor") != 0) {
            continue;
        }

        memset(portal_door, 0, sizeof(PORTALDOOR));
        if (NuFParGetWord(parser) == 0 || NuSpecialFind(world->scn140, &portal_door->special, parser->word_buf, 1) == 0) {
            continue;
        }

        portal_door->portal_id = (u8)NuFParGetInt(parser);
        while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "trigger_at_end") == 0) {
                portal_door->flags |= 1;
            }
        }

        ++world->portal_door_count;
        ++portal_door;
    }

    NuFParDestroy(parser);
    if (world->portal_door_count > 0) {
        world->buf104.addr = ((u32)portal_door + 15) & ~15;
    } else {
        world->portal_doors = NULL;
    }
}

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

extern "C" f32 NuAnimEndFrameOld(void *animation);
struct NUGSCN_s;
void NuPortalSetActive(NUGSCN_s *scene, i32 portal_id, i32 active);

void PortalDoors_Update(WORLDINFO_s *world) {
    PORTALDOOR *door = world->portal_doors;
    if (door == NULL) {
        return;
    }

    for (i32 i = 0; i < world->portal_door_count; i++, door++) {
        nuinstanim_s *anim = NuSpecialGetInstAnim(&door->special);
        if (anim == NULL) {
            continue;
        }
        f32 end_frame = NuAnimEndFrameOld(door->special.scene->instance_animation_data[anim->anim_ix]);
        u16 flags = door->flags;
        bool closed;
        if (flags & 1) {
            closed = !(anim->ltime >= end_frame);
        } else {
            closed = !(anim->ltime > 1.0f);
        }
        if (!closed) {
            if (!(flags & 2)) {
                NuPortalSetActive((NUGSCN_s *)world->scn140, door->portal_id, 1);
                door->flags = (door->flags & ~4) | 2;
            }
        } else if ((flags & 2) || !(flags & 4)) {
            NuPortalSetActive((NUGSCN_s *)world->scn140, door->portal_id, 0);
            door->flags = (door->flags & ~2) | 4;
        }
    }
}
