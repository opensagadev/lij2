// from lb1 gameapi/unk_00584780.cpp

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "addpart_unk.h"
#include "gameobject_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "../nu2api/nu3d/nulightstate_unk.h"
u32 partseed = 0x5c0999;

char PartNullInstanceName[14] = "NULL instance";

void NuPartSetSeed(u32 seed) {
    partseed = seed;
}

i32 NuStrNCmp(const char *a, const char *b, i32 n);

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nuvisibilityresult_s {                   // size 0x2c
    i32 instance_count;                                 // 0x00
    struct nuvisioctree_s *octree;                      // 0x04
    struct NUGSCN_s *source_scene;                      // 0x08
    struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
    u8 unknown_10[4];                                   // 0x10
    struct visibility_instance_tree_s *instance_tree;   // 0x14
    void *portal_marker;                                // 0x18
    u8 *portal_bits;                                    // 0x1c
    u8 *clip_results;                                   // 0x20
    u8 *instance_tree_bits;                             // 0x24
    u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct nugscn_instance_bounds_s { // size 0x20
    NUVEC4 center;                        // 0x00
    NUVEC4 extent;                        // 0x10
} NUGSCN_INSTANCE_BOUNDS;

// TCS layout, from saga-pc nu2api/nu3d/nugscn.h
typedef struct NUGSCN_s {                                      // size 0x20c
    i32 *texture_ids;                                          // 0x000
    i32 texture_count;                                         // 0x004
    struct nutexdim_s **textures;                              // 0x008
    struct numtl_s **materials;                                // 0x00c
    i32 material_count;                                        // 0x010
    i32 num_objects;                                           // 0x014
    struct nugobj_s **objects;                                 // 0x018
    i32 num_instances;                                         // 0x01c
    struct nuinstance_s *instances;                            // 0x020
    i32 special_count;                                         // 0x024
    struct nuspecial_legacy_s *specials;                       // 0x028
    u32 unknown_002c;                                          // 0x02c
    i32 spline_count;                                          // 0x030
    struct nugspline_s *splines;                               // 0x034
    u32 unknown_0038[2];                                       // 0x038
    struct NUGSCN_s **additional_scenes;                       // 0x040
    i32 frame_reset_marker;                                    // 0x044
    i16 num_instance_animations;                               // 0x048
    i16 num_instance_animation_data;                           // 0x04a
    struct nuinstanim_s *instance_animations;                  // 0x04c
    struct numtx_s *instance_animation_matrices;               // 0x050
    void **instance_animation_data;                            // 0x054
    i32 num_instance_ids;                                      // 0x058
    void *instance_ids;                                        // 0x05c
    i32 num_texture_anims;                                     // 0x060
    struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
    u16 *texture_anim_ids;                                     // 0x068
    i32 max_portals;                                           // 0x06c
    struct NUPORTAL *portals;                                  // 0x070
    i32 num_rooms;                                             // 0x074
    struct NUGSCNROOM_s *rooms;                                // 0x078
    u32 unknown_007c[8];                                       // 0x07c
    struct NUPORTAL_FRUSTUM *portal_frusta[16];                // 0x09c
    i32 num_portal_frusta;                                     // 0x0dc
    i32 camera_room;                                           // 0x0e0
    i32 portal_depth;                                          // 0x0e4
    u32 unknown_e8[2];                                         // 0x0e8
    i32 sphere_count;                                          // 0x0f0
    i32 portal_instance_count;                                 // 0x0f4
    struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
    NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
    u32 unknown_100[4];                                        // 0x100
    struct nudisplay_list_s *display_list;                     // 0x110
    u32 unknown_0114[3];                                       // 0x114
    NUVISIBILITYRESULT visibility;                             // 0x120
    u32 unknown_014c[3];                                       // 0x14c
    i32 shader_texture_animation_enabled;                      // 0x158
    u32 unknown_015c[3];                                       // 0x15c
    i32 character_version_selector;                            // 0x168
    u32 unknown_016c[0x19];                                    // 0x16c
    struct SCENE_FIXUP_NATIVE *native_scene;                   // 0x1d0

    struct {                                       // size 0xc
        u8 *data;                                  // 0x1d4
        u32 size;                                  // 0x1d8
        u32 unknown_08;                            // 0x1dc
    } ingest;                                      // 0x1d4
    struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
    u32 unknown_01e4[4];                           // 0x1e4
    u32 legacy_format;                             // 0x1f4
    u32 unknown_01f8[5];                           // 0x1f8
} NUGSCN;

char *NuSpecialGetName(nuhspecial_s *sp);

int NuSpecialExistsFn(nuhspecial_s *sp);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);

i32 NuGScnNumSpecials(NUGSCN *);

// from saga-pc gameapi/objectsall.cpp
i32 edpartLookupObjectInScene(char *name, NUGSCN *scene) {
    nuhspecial_s special;
    i32 count;
    i32 i;
    char *special_name;
    if (name[0] == 0) {
        return -1;
    }
    if (NuStrNCmp(name, PartNullInstanceName, 16) == 0) {
        return 9999;
    }
    if (scene == NULL) {
        return -1;
    }
    count = NuGScnNumSpecials(scene);
    for (i = 0; i < count; ++i) {
        NuGScnGetSpecial(&special, scene, i);
        if (NuSpecialExistsFn(&special)) {
            special_name = NuSpecialGetName(&special);
            if (NuStrNCmp(name, special_name, 16) == 0) {
                return i;
            }
        }
    }
    return -1;
}

extern void *unk_0109a944;

// from saga-pc gameapi/objectsall.cpp
i32 edpartLookupObject(char *name) {
    if (((NUGSCN *)unk_0109a944) == NULL) {
        return -1;
    }
    return edpartLookupObjectInScene(name, ((NUGSCN *)unk_0109a944));
}

// Layouts follow saga-pc legoapi/items/objects/{game_obj,objectsall}.h with
// the offsets the LB1 disassembly uses (LB1 PART is 0x250 B, saga-pc 0x220).
struct PartX;

#define PART_IN_USE 0x1

struct PartX {
    // size 0x250

    union {
        NUMTX transform; // 0x00

        struct {
            u8 transform_prefix[0x30];
            NUVEC position; // 0x30
            f32 transform_m33;
        };
    };

    NUMTX previous_transform;
    // 0x40
    NUVEC velocity;
    // 0x80
    NUVEC collision_min;
    // 0x8c
    NUVEC collision_max;
    // 0x98
    NUVEC impact_position;
    // 0xa4
    NUVEC impact_normal;
    // 0xb0
    NUVEC guided_target;
    // 0xbc
    NUVEC previous_position;
    // 0xc8
    struct GameObject_s *owner;
    // 0xd4
    struct GameObject_s *recipient;
    // 0xd8
    f32 radius;
    // 0xdc
    f32 glow_radius;
    // 0xe0
    f32 collision_radius;
    // 0xe4
    f32 gravity;
    // 0xe8
    f32 bounce;
    // 0xec
    f32 cutoff_height;
    // 0xf0
    f32 time_of_impact;
    // 0xf4
    f32 time_step;
    // 0xf8
    f32 scale_time;
    // 0xfc
    f32 time_remaining;
    // 0x100
    f32 initial_time;
    // 0x104
    f32 float_108;
    u8 pad10c[0x11c - 0x10c];

    // 0x108

    union {
        u32 flags; // 0x10c

        struct {
            u32 : 10;
            u32 ignore_terrain : 1; // 0x10c:10
            u32 : 8;
            u32 record_platform_impact : 1; // 0x10c:19
            u32 : 12;
        };
    };

    u8 pad120[0x128 - 0x120];
    // 0x110

    i32 spin_rates[5];
    // 0x128
    u16 rotation_x;
    // 0x13c
    u16 rotation_y;
    // 0x13e
    u16 rotation_z;
    // 0x140
    i16 part_id;
    // 0x142
    u16 unknown_144;
    // 0x144
    u8 rotation_axes[2];
    u8 pad148[0x14c - 0x148];
    nuhspecial_s *source_special;
    // 0x14c
    nuhspecial_s special;

    // 0x146

    union {
        u32 active; // 0x148

        struct {
            u32 : 1;
            u32 stopped : 1;        // 0x148:1
            u32 impact_pending : 1; // 0x148:2
            u32 : 1;
            u32 impact_on_platform : 1; // 0x148:4
            u32 : 27;
        };
    };

    u8 pad160[0x1b0 - 0x160];
    // 0x15c
    PART_ACTION callback_1b0;
    // 0x1b0
    PART_MOVE move_fn;
    // 0x1b4
    PART_ACTION deflect_fn;
    // 0x1b8
    PART_ACTION impact_fn;
    // 0x1bc
    PART_ACTION collision_fn;
    // 0x1c0
    PART_KILL kill_fn;
    // 0x1c4
    PART_ACTION unknown_fn_1c8;
    // 0x1c8
    PART_ACTION update_fn;
    // 0x1cc
    PART_ACTION stop_fn;
    // 0x1d0
    PART_ACTION destroy_fn;
    // 0x1d4
    PART_DRAW draw_fn;
    // 0x1d8
    i32 inline_debris_handle;
    // 0x1dc
    i32 *debris_handle;
    // 0x1e0
    i32 *lighting_handle;
    // 0x1e4
    i32 trail_effect_a;
    // 0x1e8
    i32 trail_effect_b;
    // 0x1ec
    f32 trail_rate_a;
    // 0x1f0
    f32 trail_rate_b;
    // 0x1f4
    i32 impact_effect;
    // 0x1f8
    i32 kill_effect;
    // 0x1fc
    i32 impact_part;
    // 0x200
    i32 word_204;
    // 0x204
    i32 word_208;
    // 0x208
    f32 effect_scale;
    // 0x20c
    u32 platform_id;
    // 0x210
    i16 damage;
    // 0x214
    i8 player_mask;
    // 0x216
    u8 hostility_group;
    // 0x217
    u8 first_frame;
    // 0x218
    i8 surface_type;
    // 0x219
    u8 flicker_flags;
    // 0x21a
    i8 effect_slot;
    u8 pad21c[0x220 - 0x21c];
    u32 unk_220;
    // 0x220
    f32 particle_scale;
    // 0x224
    u32 cleared_228[10];

    union {
        u32 pickup_data[6];
        i32 rotation_parameters[6];
    };

    // 0x150
    NUVEC lighting[7]; // 0x228
};

struct PARTTYPE_s {
    // size 0x198
    char name[16];
    // 0x000
    char object_names[8][16];
    u8 pad90[0xa0 - 0x90];
    // 0x090
    i8 effect_pages[8];
    // 0x0a0
    i8 scene_indices[8];
    // 0x0a8
    i8 variant_count;
    // 0x0b0
    u8 variant_mode;
    u8 padb2[0xb3 - 0xb2];
    // 0x0b2
    u8 effect_list;
    // 0x0b3
    f32 particle_scale;
    u8 padb8[0xba - 0xb8];
    // 0x0b1
    i8 page;
    u8 padbb[0xbc - 0xbb];
    // 0x0b8
    f32 lifetime;
    // 0x0bc
    f32 lifetime_random;
    // 0x0c0
    f32 speed;
    // 0x0c4
    f32 gravity;
    // 0x0c8
    f32 emission_rate;
    // 0x0cc
    f32 bounce;
    // 0x0d0
    NUVEC position_random;
    u8 pade0[0xe4 - 0xe0];
    // 0x010
    i16 effect_ids[8];
    // 0x0b4
    f32 effect_scale;
    u8 padf8[0x104 - 0xf8];
    // 0x0e0
    f32 emission_period;
    // 0x0ec
    f32 emission_period_random;
    // 0x0f0
    f32 emission_pause;
    // 0x0f4
    f32 emission_pause_random;
    // 0x108
    u32 flags;
    // 0x114
    i32 trail_effects[2];
    // 0x118
    f32 trail_rates[2];
    // 0x120
    i32 attached_effect;
    // 0x128
    i32 impact_effect;
    // 0x12c
    i32 impact_part;
    // 0x130
    char impact_part_name[16];
    // 0x134
    i32 kill_effect;
    // 0x144
    i32 sounds[4];
    // 0x148
    u8 sound_modes[4];
    // 0x158
    f32 maximum_distance;
    // 0x15c
    NUVEC lighting_scale;
    // 0x160
    f32 last_used_time;
    // 0x16c
    f32 scale;
    // 0x170
    u32 source_type;
    // 0x174
    i32 unk178;
    // 0x178
    f32 unk17c;
    // 0x17c
    i32 debris180;
    // 0x180
    i32 part184;
    // 0x184
    char name188[16];
    // 0x0d4
    NUVEC velocity_random;
    // 0x0f8
    i32 rotation[3];
    // 0x0fc
    i32 rotation_random[3]; // 0x188
};

struct PART_EMIT {
    // size 0x6c
    NUVEC position;
    // 0x00
    i32 effect_id;
    // 0x0c
    char name[16];
    u8 pad20[0x2c - 0x20];
    // 0x28
    i16 rotation_2c;
    // 0x2c
    i16 rotation_2e;
    // 0x2e
    i16 rotation_30;
    // 0x30
    i8 page;
    // 0x32
    u8 variant;
    // 0x33
    i32 shots_remaining;
    u8 pad38[0x3c - 0x38];
    // 0x38
    u8 enabled;
    // 0x3c
    u8 state;
    // 0x3d
    u8 unknown_3e;
    // 0x3e
    u8 unknown_3f;
    // 0x3f
    f32 camera_distance;
    // 0x40
    i16 trigger_type;
    // 0x44
    i16 trigger_id;
    // 0x46
    i32 instance_id;
    u8 pad4c[0x60 - 0x4c];
    // 0x10
    f32 time_20;
    // 0x20
    f32 time_24;
    // 0x24
    f32 time_28;
    u8 pad6c[0x78 - 0x6c];
    // 0x34
    f32 time_38;
    // 0x48
    i32 trailing_state_words[8];
    u8 pad_end[0x54]; // 0x4c
};

extern i32 MAXPARTS;

extern i32 edpart_page_stop[8];

extern PARTTYPE_s part_types[128];

extern PART_s *Part;

extern PART_EMIT part_emits[40];

extern f32 partglobaltime;

extern i32 part_emits_used;

u32 NuRandIntSeeded(u32 *seed);

f32 NuRandFloatSeeded(u32 *seed);

void PartRandomizeSeedsUnk(char *p) {
    for (i32 i = 0; i < 2; i++) {
        do {
            p[i + 0x15a] = (char)(NuRandIntSeeded(&partseed) % 0xffff / 21845 + 1);
        } while (i == 1 && p[0x15b] == p[0x15a]);
        *(i32 *)(p + i * 4 + 0x148) = (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * 65536.0);
    }
}

void FUN_009ae2d0(char *p) {
    *(i32 *)(p + 0x13c) = (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x144)) + *(i32 *)(p + 0x124);
    *(i32 *)(p + 0x140) = (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x134)) + *(i32 *)(p + 0x128);
    *(i32 *)(p + 0x130) = (i32)((NuRandFloatSeeded(&partseed) * 2.0 - 1.0) * *(i32 *)(p + 0x138)) + *(i32 *)(p + 0x12c);
}

// from saga gameapi/objectsall.cpp
void PartTimeSlip(void) {
    i32 i;
    PARTTYPE_s *types = part_types;
    for (i = 0; i < 40; ++i) {
        if (part_emits[i].effect_id != -1) {
            part_emits[i].time_20 -= 800.0f;
            part_emits[i].time_24 -= 800.0f;
            part_emits[i].time_28 -= 800.0f;
        }
    }
    for (i = 0; i < 128; ++i) {
        if (types[i].effect_ids[0] != -1) {
            types[i].last_used_time -= 800.0f;
        }
    }
    partglobaltime -= 800.0f;
}

void PartsRunCallback_009ae630(f32 unused) {
    PART_s *part = Part;
    for (i32 i = 0; i < MAXPARTS; i++, part++) {
        if ((part->flags148 & 1) != 0) {
            void (*fn)(PART_s *) = *(void (**)(PART_s *))((char *)part + 0x1dc);
            if (fn != NULL) {
                fn(part);
            }
        }
    }
}

// from saga gameapi/objectsall.cpp
PART_s *HitParts(GameObject_s *excluded_owner, NUVEC *points, i32 point_count, f32 radius, NUVEC *minimum, NUVEC *maximum, u32 flags) {
    PartX *part = (PartX *)Part;
    i32 index;

    for (index = 0; index < MAXPARTS; ++index, ++part) {
        i32 point;
        if ((part->active & PART_IN_USE) == 0 || part->owner == excluded_owner || (part->flags & flags) == 0) {
            continue;
        }
        if (maximum->x < part->collision_min.x || minimum->x > part->collision_max.x || maximum->z < part->collision_min.z ||
            minimum->z > part->collision_max.z || maximum->y < part->collision_min.y || minimum->y > part->collision_max.y) {
            continue;
        }
        for (point = point_count - 1; point >= 0; --point) {
            NUVEC difference;
            f32 combined_radius;
            NuVecSub(&difference, &points[point], &part->position);
            combined_radius = radius + part->radius;
            if (difference.x * difference.x + difference.y * difference.y + difference.z * difference.z <=
                combined_radius * combined_radius) {
                return (PART_s *)part;
            }
        }
    }
    return NULL;
}

PART_s *FindPart(nuvec_s *position, i32 player, void *owner) {
    if (Part == NULL) {
        return NULL;
    }
    PART_s *result = NULL;
    f32 nearest = 1000000.0f;
    PART_s *part = Part;
    for (i32 i = 0; i < MAXPARTS; ++i, ++part) {
        if ((part->flags148 & 1) != 0 && (player == -1 || part->force_player_mask == player) && (owner == NULL || part->objd4 == owner)) {
            if (position == NULL) {
                return part;
            }
            f32 distance = NuVecDistSqr(position, &part->pos, NULL);
            if (distance < nearest) {
                nearest = distance;
                result = part;
            }
        }
    }
    return result;
}

i32 NuStrNICmp(const char *a, const char *b, i32 n);

f32 NuRandFloatSeeded(u32 *seed);

void PARTStartOffset(i32 index, f32 offset) {
    if (index == -1) {
        return;
    }
    PART_EMIT *e = &part_emits[index];
    if (e->effect_id == -1) {
        return;
    }
    PARTTYPE_s *t = &part_types[e->effect_id];
    if (t->emission_period_random == 0.0f && t->emission_pause_random == 0.0f) {
        f32 total = t->emission_pause + t->emission_period;
        f32 s = total * (i32)(partglobaltime / total);
        s = s + offset;
        e->time_24 = s;
        e->time_28 = e->time_24 + t->emission_period;
        while (e->time_24 < partglobaltime && e->time_28 < partglobaltime) {
            if (e->time_24 >= e->time_28) {
                e->time_28 = t->emission_period + e->time_24;
            } else {
                e->time_24 = t->emission_pause + e->time_28;
            }
        }
    } else {
        e->time_24 = partglobaltime;
        e->time_28 = NuRandFloatSeeded(&partseed) * t->emission_period_random + (t->emission_period + e->time_24);
    }
    f32 inv = 1.0f / t->emission_rate;
    if (e->time_28 < partglobaltime) {
        e->time_20 = e->time_24 - inv;
        e->time_38 = partglobaltime;
    } else {
        e->time_20 = inv * (i32)(partglobaltime / inv);
        e->time_38 = partglobaltime;
    }
}

i32 PARTLookupType(char *name) {
    if (name == NULL || name[0] == 0) {
        return -1;
    }
    for (i32 i = 0; i < 128; ++i) {
        if (NuStrNICmp(name, part_types[i].name, 16) == 0) {
            return i;
        }
    }
    return -1;
}

i32 PARTLookupTypePageOnly(char *name, i32 page) {
    if (name == NULL || name[0] == 0) {
        return -1;
    }
    if ((u32)(page - 1) <= 6) {
        for (i32 i = 0; i < 128; ++i) {
            if (part_types[i].page == page && NuStrNICmp(name, part_types[i].name, 16) == 0) {
                return i;
            }
        }
    }
    for (i32 i = 0; i < 128; ++i) {
        if (part_types[i].page == 0 && NuStrNCmp(name, part_types[i].name, 16) == 0) {
            return i;
        }
    }
    return -1;
}

i32 GetPartCount(void) {
    i32 count = 0;
    for (i32 i = 0; i < 40; ++i) {
        if (part_emits[i].effect_id != -1) {
            ++count;
        }
    }
    return count;
}

char *GetPartName(i32 index) {
    if (part_types[index].name[0] == 0) {
        return NULL;
    }
    return part_types[index].name;
}

f32 PARTGetTotalOnTime(i32 index) {
    if (index >= 0) {
        return part_types[index].emission_period + part_types[index].emission_period_random;
    }
    return 0.0f;
}

f32 PARTGetTotalOffTime(i32 index) {
    if (index >= 0) {
        return part_types[index].emission_pause + part_types[index].emission_pause_random;
    }
    return 0.0f;
}

f32 NuRandFloatSeeded(u32 *seed);

void PARTStartOffset(i32 index, f32 offset);

void RemovePARTEffect(i32 index) {
    if (index != -1 && index < 40 && part_emits[index].effect_id != -1) {
        --part_emits_used;
        part_emits[index].effect_id = -1;
    }
}

void PARTEmitterPos(i32 index, f32 x, f32 y, f32 z) {
    if (index != -1 && index < 40 && part_emits[index].effect_id != -1) {
        part_emits[index].position.x = x;
        part_emits[index].position.y = y;
        part_emits[index].position.z = z;
    }
}

void edpartStartPage(char page) {
    extern i32 edpart_page_stop[];
    for (i32 i = 0; i < 40; i++) {
        if (part_emits[i].effect_id != -1 && part_emits[i].page == page) {
            part_emits[i].camera_distance = 9999.9f;
        }
    }
    edpart_page_stop[page] = 1;
}

void FUN_009b02d0(i32 index, f32 scale) {
    char *p = (char *)&part_types[index];
    *(f32 *)(p + 0xbc) *= scale;
    *(f32 *)(p + 0xc0) *= scale;
    *(f32 *)(p + 0xdc) *= scale;
    *(f32 *)(p + 0xe0) *= scale;
    *(f32 *)(p + 0xe8) *= scale;
    *(f32 *)(p + 0xec) *= scale;
    *(f32 *)(p + 0xf0) *= scale;
    *(f32 *)(p + 0xf8) *= scale;
    *(f32 *)(p + 0xfc) *= scale;
    *(f32 *)(p + 0x100) *= scale;
    *(f32 *)(p + 0x178) *= scale;
}
