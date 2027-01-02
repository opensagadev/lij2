// from saga-pc gameapi/gameliball.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct debris_collision_entry_s;
struct debris_info_s;
struct debris_key_s;
i32 DebrisSingleCollisionCheckScaleYFlag(i32, NUVEC *, f32, f32, u8);
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32, NUVEC *, f32, f32, u8);

int DebrisPreCheckCollisions(void *, float);

extern "C" i32 saga_var_numspherecolldata;
extern i32 numtoruscolldata;
extern int numspherecolldata;
extern struct debris_key_s *debris_keystack;
extern "C" struct debris_info_s **debtab;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct debris_key_s DEBRISKEY;

struct debris_key_s {
    u8 pad00[0x184];
    u8 finite; // 0x184
    u8 pad185[0xb];
    NUVEC position; // 0x190
    u8 pad19c[0x2c];
    DEBRISKEY *previous; // 0x1c8
    u8 pad1cc[0x15e];
    i16 allocation_index; // 0x32a
    u8 pad32c[0xe];
    i16 effect_index; // 0x33a
};

struct nuvec_s;

typedef struct debris_collision_entry_s {
    // size 0x8
    i32 key_index;
    u32 flags; // 0x4
} DEBRIS_COLLISION_ENTRY;

typedef struct debris_info_s {
    u8 pad00[0x2fa];
    u8 collision_flags; // 0x2fa
    u8 pad2fb[0x12d];
} DEBRIS_INFO;

void DebFreeInstantly(i32 *);

#pragma pack(push, 1)
#pragma pack(pop)

extern struct DebCollEntry *spherecolldata;
extern "C" DEBRIS_INFO **debtab;
extern DEBRISKEY *debris_keystack;
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, NUVEC *position, f32 radius, f32 y_scale, u8 flags);
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index, NUVEC *position, f32 radius, f32 y_scale, u8 flags);
void DebFreeInstantly(i32 *handle);

i32 DebrisPreCheckCollisions(void *position_, f32 radius) {
    NUVEC *position = (NUVEC *)position_;
    DEBRISKEY *key = debris_keystack;
    saga_var_numspherecolldata = 0;
    numtoruscolldata = 0;
    while (key != NULL) {
        i32 effect_index = key->effect_index;
        i32 key_index = key->allocation_index;
        DEBRISKEY *previous = key->previous;
        if (debtab[effect_index] == NULL) {
            DebFreeInstantly(&key_index);
            key->allocation_index = -1;
        }
        if (key->finite != 0) {
            if (DebrisSingleCollisionCheckScaleYFlag(key_index, position, radius, 1.0f, 3) != 0) {
                (*(DEBRIS_COLLISION_ENTRY **)&spherecolldata)[saga_var_numspherecolldata].key_index = key_index;
                (*(DEBRIS_COLLISION_ENTRY **)&spherecolldata)[saga_var_numspherecolldata++].flags = debtab[effect_index]->collision_flags;
            }
            if (DebrisSingleTorusCollisionCheckScaleYFlag(key_index, position, radius, 1.0f, 3) != 0) {
                (*(struct debris_collision_entry_s **)&numspherecolldata)[numtoruscolldata].key_index = key_index;
                (*(struct debris_collision_entry_s **)&numspherecolldata)[numtoruscolldata++].flags = debtab[effect_index]->collision_flags;
            }
        }
        key = previous;
    }
    return saga_var_numspherecolldata + numtoruscolldata;
}
