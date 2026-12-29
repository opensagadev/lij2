// from lij1 gameapi/unk_005c6510.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct climb_slot_s {
    u8 pad00[0x14];
    struct AIPATHCNX *connection; // 0x14
    u8 pad18[0x4];
    u32 flags; // 0x1c
} CLIMB_SLOT;

typedef struct climb_system_s {
    // size 0x8
    struct climb_slot_s *objects;
    u16 count; // 0x4
    u8 pad06[0x2];
} CLIMB_SYSTEM;

void ClimbObject_FindNormal(CLIMB_SLOT *object);
void ClimbObject_FindNormal(char *p);

CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX *connection) {
    i32 index;
    CLIMB_SLOT *object;
    if (system != NULL) {
        object = system->objects;
        for (index = 0; index < system->count; ++index, ++object) {
            if (object->connection != connection) {
                continue;
            }
            if (object->flags & 2) {
                return NULL;
            }
            if (object->flags & 1) {
                return object;
            }
            ClimbObject_FindNormal(object);
            if (object->flags & 1) {
                return object;
            }
            object->flags |= 2;
        }
    }
    return NULL;
}
