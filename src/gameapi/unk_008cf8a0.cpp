// from saga-pc legoapi/gizbuildit.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct DETONATOR_s;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct techno_s;
struct zipup_s;
struct gameobject_s;
struct gizobstacle_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xd4];

    union { // size 0x4
        void *grapple;
        struct GRAPPLE_MOTION *grapple_motion;
        struct GIZBUILDIT *buildit;
        struct GIZMOBLOWUP *carried_blowup;
        struct GIZSPINNER_s *pushed_spinner;
        struct PART *force_throw_part;
        struct techno_s *techno;
        struct gizobstacle_s *push_obstacle;
        struct zipup_s *attached_zipup;
        struct TUBE *attached_tube;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct security_door_record_s *security_door;
        struct attracto_s *attracto;
        struct SIGNAL_s *signal;
        struct TELEPORT_CONFIG *teleport;
        struct TIGHTROPE_s *tightrope;
        struct HATMACHINE *hat_machine;
        struct DETONATOR_s *detonator;
    }; // 0x0d4

    u8 padd8[0x19];
    i8 character_context; // 0xf1
    u8 padf2[0x696];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x1fc];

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

    u8 pad200[0x4c4];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0x28c];
} GAMEOBJECT;

extern struct GameObject_s *g_unk01056a98[];

typedef struct gizobstacle_s {
    u8 pad00[0xa0];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDIT;
struct PLAYERPACKET;
extern "C" i32 LEGOCONTEXT_BUILDIT;

typedef struct GIZBUILDIT {
    u8 pad00[0x7c];
} GIZBUILDIT;

extern "C" GAMEOBJECT *player;

extern "C" GAMEOBJECT *BuildItFindActiveBuilder(GIZBUILDIT *buildit) {
    i32 index;
    if (LEGOCONTEXT_BUILDIT == -1) {
        return NULL;
    }
    for (index = 0; index < 8; ++index) {
        GAMEOBJECT *player = ((struct gameobject_s **)&g_unk01056a98)[index];
        if (player != NULL && (player->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
            player->player.character_context == LEGOCONTEXT_BUILDIT && player->player.grapple == buildit) {
            return player;
        }
    }
    return NULL;
}
