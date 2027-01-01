// from lij1 legoapi/climbing.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct gameobject_s;
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xec];
    u16 saved_pitch; // 0xec
    u8 padee[0x916];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x1ee2];
    i8 movement_mode; // 0x1ee2
    u8 pad1ee3[0x29d];
    u16 pitch_angle; // 0x2180
    u16 roll_angle;  // 0x2182
    u8 pad2184[0x678];
    PLAYERPACKET player; // 0x27fc
    u8 pad3200[0x4];
} GAMEOBJECT;

u16 SeekRot(u16, u16, f32);
extern "C" void Climb_UpdateMagnetRotation(GAMEOBJECT *);

void Climb_UpdateMagnetRotation(GAMEOBJECT *object) {
    object->movement_mode = 0;
    object->pitch_angle = SeekRot(object->pitch_angle, (u16)(0x8000 - *(u16 *)((u8 *)object + 0x840)), 6.0f);
    object->roll_angle = SeekRot(object->roll_angle, 0, 10.0f);
}

struct RotSeekView {
    u8 pad00[0x840 - 0x0];
    u16 f9b4;
    u8 pad842[0x1ee2 - 0x842];
    u8 b151e;
    u8 pad1ee3[0x2180 - 0x1ee3];
    u16 r244;
    // 0x2180
    u16 r248;
    u8 pad2184[0x345c - 0x2184];
};

void SeekRotToBack(RotSeekView *o) {
    o->b151e = 0;
    o->r244 = SeekRot(o->r244, 0xc000 - o->f9b4, 6.0f);
    o->r248 = SeekRot(o->r248, 0, 10.0f);
}
