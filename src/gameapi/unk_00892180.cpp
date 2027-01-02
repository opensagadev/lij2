// from saga-pc legogame/menu.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct gameobject_s;

typedef struct MISSION_MENU_PACKET {
    // size 0xa
    i16 player_model[2];
    u8 active_player[2];          // 0x4
    u8 customise_other_player[2]; // 0x6
    u8 selected[2];               // 0x8
} MISSION_MENU_PACKET;

void MakeMenuPacket(void);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x788];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x4c];

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad50[0x6e4];
    PLAYERPACKET player; // 0x734
    u8 padebc[0x100c];
    i16 id; // 0x1ec8
    u8 pad1eca[0x2];
} GAMEOBJECT;

extern struct GameObject_s *Player[];
#pragma pack(push, 1)
#pragma pack(pop)
extern i16 HubFreePlayModel[];
struct PLAYERPACKET;
extern "C" GAMEOBJECT *player;

void MakeMenuPacket(void) {
    i32 player;
    for (player = 0; player < 2; ++player) {
        GAMEOBJECT *object = ((struct gameobject_s **)&Player)[player];
        if (object != NULL) {
            (*(MISSION_MENU_PACKET *)&HubFreePlayModel).player_model[player] = object->id;
            (*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[player] = (u8)object->player_controlled;
        } else {
            (*(MISSION_MENU_PACKET *)&HubFreePlayModel).player_model[player] = -1;
            (*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[player] = 0;
        }
        (*(MISSION_MENU_PACKET *)&HubFreePlayModel).customise_other_player[player] = 0;
        (*(MISSION_MENU_PACKET *)&HubFreePlayModel).selected[player] = 0;
    }
}
