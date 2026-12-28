// from lb1 gameapi/unk_00674d10.cpp

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "emptystring_unk.h"
#include <stddef.h>

struct IdEntry16 {
    char pad0[6];
    short id;
    char pad8[0x24 - 8];
};

struct IdListOwner {
    u8 pad00[0x2024 - 0x0];
    int count;
    IdEntry16 *entries;
    u8 pad202c[0x47f0 - 0x202c];
};

struct SpecialSfxEvent { // size 0x10
    f32 previous_frame;  // 0x00

    union {
        u8 flags; // 0x04

        struct {
            u8 playing : 1;
            u8 looping : 1;
            u8 forward : 1;
            u8 backward : 1;
            u8 on_visible : 1;
        };
    };

    char pad5;
    i16 sfx_id;            // 0x06
    f32 trigger_frame;     // 0x08
    SpecialSfxEvent *next; // 0x0c
};

struct SpecialSfxEntry { // size 0x14
    u8 type : 4;         // 0x00
    char pad1;
    i8 event_count;          // 0x02
    u8 animation_playing;    // 0x03
    nuhspecial_s special;    // 0x04
    SpecialSfxEvent *events; // 0x10
};

struct SpecialSfxWorld {
    char pad0[0x140];
    nugscn_s *current_gscn; // 0x140
    char pad144[0x47e0 - 0x144];
    i32 count;                // 0x47e0
    SpecialSfxEntry *entries; // 0x47e4
    i32 event_count;          // 0x47e8
    SpecialSfxEvent *events;  // 0x47ec
};

struct nuinstanim_s;
typedef struct nuinstanim_s NUINSTANIM;

struct SpecialSfxInstAnim {
    char pad0[0x4c];
    f32 ltime;      // 0x4c
    u8 playing : 1; // 0x50
    char pad51[0x5c - 0x51];
    u16 animation_index; // 0x5c
};

struct SpecialSfxScene {
    char pad0[0x54];
    void **instance_animation_data; // 0x54
};

int NuSpecialExistsFn(nuhspecial_s *sp);

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

i32 GetAnimDirection(NUINSTANIM *animation);

extern "C" float NuAnimEndFrameOld(void *animation_data);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);

void UpdateSpecialSfx(SpecialSfxWorld *world) {
    i32 i;
    i32 j;
    i32 direction;
    i32 play;
    SpecialSfxEntry *entry;
    SpecialSfxEvent *event;
    SpecialSfxInstAnim *animation;
    nuvec_s *position = NULL;
    f32 end_frame;
    f32 frame;

    for (i = 0; i < world->count; ++i) {
        entry = &world->entries[i];
        event = entry->events;
        if (NuSpecialExistsFn(&entry->special) == 0) {
            continue;
        }
        animation = (SpecialSfxInstAnim *)NuSpecialGetInstAnim(&entry->special);
        if (animation == NULL) {
            position = NuSpecialGetDrawPos(&entry->special);
            i32 visible = NuSpecialGetVisibilityFn(&entry->special);
            for (j = 0; j < entry->event_count; ++j) {
                if (event != NULL) {
                    if (event->on_visible) {
                        if (!visible) {
                            goto next;
                        }
                    } else if (visible) {
                        goto next;
                    }
                    GameAudio_PlaySfxById(event->sfx_id, position, 0, 0);
                }
            next:
                event = event->next;
            }
            continue;
        }
        if (((SpecialSfxScene *)entry->special.scene)->instance_animation_data[animation->animation_index] == NULL) {
            continue;
        }
        if (NuSpecialGetVisibilityFn(&entry->special) == 0) {
            continue;
        }
        end_frame = NuAnimEndFrameOld(((SpecialSfxScene *)entry->special.scene)->instance_animation_data[animation->animation_index]);
        frame = animation->ltime;
        if (!animation->playing && entry->animation_playing == 0) {
            for (j = 0; j < entry->event_count; ++j) {
                if (event != NULL) {
                    event->playing = 0;
                    if (!event->looping && frame < end_frame) {
                        event->previous_frame = 0.0f;
                    }
                }
                event = event->next;
            }
            entry->animation_playing = 0;
            continue;
        }
        position = NuSpecialGetDrawPos(&entry->special);
        direction = GetAnimDirection((NUINSTANIM *)animation);
        for (j = 0; j < entry->event_count; ++j) {
            if (event != NULL) {
                play = 0;
                if (event->looping) {
                    if ((direction == 0 && event->forward) || (direction == 1 && event->backward) || (event->forward && event->backward)) {
                        if (event->trigger_frame <= frame && frame <= event->previous_frame) {
                            play = 1;
                        }
                    }
                } else if (event->forward && event->backward) {
                    if ((event->previous_frame < event->trigger_frame && event->trigger_frame <= frame) ||
                        (event->previous_frame > event->trigger_frame && frame <= event->trigger_frame)) {
                        play = 1;
                    }
                } else if (event->forward) {
                    if ((event->previous_frame < event->trigger_frame && event->trigger_frame <= frame) ||
                        (event->previous_frame == 0.0f && event->trigger_frame == 1.0f)) {
                        play = 1;
                    }
                } else if (event->backward) {
                    if ((event->previous_frame > event->trigger_frame && frame <= event->trigger_frame) ||
                        (event->previous_frame == end_frame && event->trigger_frame == end_frame)) {
                        play = 1;
                    }
                }
                if (play != 0) {
                    GameAudio_PlaySfxById(event->sfx_id, position, 0, 0);
                }
                if (!event->looping) {
                    event->previous_frame = frame;
                }
            }
            event = event->next;
        }
        entry->animation_playing = animation->playing;
    }
}

void Unk_CollectEntryIds(int *out, int *out_count, IdListOwner *owner) {
    if (owner != 0 && owner->count > 0) {
        for (int i = 0; i < owner->count; i++) {
            int id = owner->entries[i].id;
            if (id != -1) {
                out[*out_count] = id;
                (*out_count)++;
            }
        }
    }
}
