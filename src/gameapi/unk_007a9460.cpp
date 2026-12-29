// from lij1 gameapi/apiobject_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct nuvec_s;

struct APIOBJECT {
    u8 pad00[0x4c];
    u32 flags; // 0x4c
    u8 pad50[0x1f];
    u8 index; // 0x6f
    u8 pad70[0x4];
    APIOBJECT *collision_link; // 0x74
    u8 pad78[0x1f78];
    NUVEC collision_position; // 0x1ff0
    u8 pad1ffc[0x130];
    f32 bounds_radius;      // 0x212c
    f32 bounds_half_height; // 0x2130
    u8 pad2134[0x4];
    unsigned __int64 collision_identity_mask; // 0x2138
    unsigned __int64 collision_contact_mask;  // 0x2140
    u8 pad2148[0x70];
    unsigned __int64 collision_exclusion_mask; // 0x21b8
};

struct APIOBJECTSYS_s {
    u32 object_size;                    // 0x0
    APIOBJECT *objects;                 // 0x4
    unsigned __int64 line_of_sight[64]; // 0x8
    u8 pad208[0x10];
};

extern "C" APIOBJECT *APIObjectCreate(APIOBJECTSYS_s *system) {
    i32 index;
    APIOBJECT *object;
    if (system != 0 && system->object_size != 0) {
        object = system->objects;
        for (index = 0; index < 64; ++index, object = (APIOBJECT *)((u8 *)object + system->object_size)) {
            if ((object->flags & 1) == 0) {
                memset(object, 0, system->object_size);
                object->flags |= 1;
                object->index = index;
                return object;
            }
        }
    }
    return 0;
}

void APIObjectRemoveFromLOSTable(APIOBJECTSYS_s *system, APIOBJECT *source, APIOBJECT *target) {
    if (source != 0) {
        system->line_of_sight[source->index] &= ~((unsigned __int64)1 << target->index);
    } else {
        system->line_of_sight[target->index] = 0;
    }
}

void APIObjectCollisions(i32 count, APIOBJECT **objects, NUVEC *minimums, NUVEC *maximums, i32 (*collide)(APIOBJECT *, APIOBJECT *)) {
    i32 outer;
    i32 inner;
    APIOBJECT **first;
    APIOBJECT **second;
    NUVEC *first_min;
    NUVEC *first_max;
    NUVEC *second_min;
    NUVEC *second_max;
    NUVEC *second_position;
    NUVEC *first_position;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance_squared;
    f32 radius;
    if (collide == NULL) {
        return;
    }
    for (outer = 1, second = objects + outer, second_min = minimums + outer, second_max = maximums + outer; outer < count;
         ++outer, ++second, ++second_min, ++second_max) {
        second_position = &(*second)->collision_position;
        for (inner = 0, first = objects + inner, first_min = minimums + inner, first_max = maximums + inner; inner < outer;
             ++inner, ++first, ++first_min, ++first_max) {
            if ((*first)->collision_link == *second || (*second)->collision_link == *first) {
                goto no_collision;
            }
            if (((unsigned __int64)1 << (*second)->index) & (*first)->collision_exclusion_mask) {
                goto no_collision;
            }
            if (((unsigned __int64)1 << (*first)->index) & (*second)->collision_exclusion_mask) {
                goto no_collision;
            }
            if (first_min->x > second_max->x || first_max->x < second_min->x || first_min->z > second_max->z ||
                first_max->z < second_min->z || first_min->y > second_max->y || first_max->y < second_min->y) {
                goto no_collision;
            }
            first_position = &(*first)->collision_position;
            dx = second_position->x - first_position->x;
            dy = second_position->y - first_position->y;
            dz = second_position->z - first_position->z;
            if ((*first)->bounds_radius != (*first)->bounds_half_height || (*second)->bounds_radius != (*second)->bounds_half_height) {
                dy = ((*second)->bounds_radius + (*first)->bounds_radius) / ((*second)->bounds_half_height + (*first)->bounds_half_height) *
                     dy;
            }
            radius = (*second)->bounds_radius + (*first)->bounds_radius;
            distance_squared = dx * dx + dy * dy + dz * dz;
            if (distance_squared < radius * radius) {
                collide(*first, *second);
                continue;
            }
        no_collision:
            (*first)->collision_contact_mask &= ~(*second)->collision_identity_mask;
            (*second)->collision_contact_mask &= ~(*first)->collision_identity_mask;
        }
    }
}
