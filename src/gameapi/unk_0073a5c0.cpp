// from lij1 legoapi/surfaces.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x4];
    f32 water_height; // 0x4
    u8 pad08[0x67];
    i8 ground_layer; // 0x6f
    u8 pad70[0x1f80];
    NUVEC collision_position; // 0x1ff0
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

i32 UnderWater(GAMEOBJECT *object) {
    return (object->ground_layer == 1 || object->ground_layer == 9) && object->collision_position.y <= object->water_height;
}
