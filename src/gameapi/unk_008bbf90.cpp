// from saga-pc legogame/gizmopickup.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct gameobject_s;
struct PART;
#define PART_IN_USE 0x1

typedef struct PART {
    u8 pad00[0x156];
    i16 part_id; // 0x156
    u8 pad158[0x4];

    union { // size 0x4
        u32 active;

        struct {                        // size 0x4
            u32 : 1;                    // 0x144:0
            u32 stopped : 1;            // 0x144:1 it has stopped moving
            u32 impact_pending : 1;     // 0x144:2 CastPart found an impact within this step
            u32 : 1;                    // 0x144:3
            u32 impact_on_platform : 1; // 0x144:4 the pending impact is on a platform (platform_id)
            u32 scale_state : 2;        // 0x144:5 1: growing, 2: shrinking
            u32 : 1;                    // 0x144:7
            u32 below_cutoff : 1;       // 0x144:8 fell below its cutoff height
            u32 : 23;                   // 0x144:9
        };
    }; // 0x144

    u8 pad160[0x120];
} PART;

typedef struct gamesave_s {
    // size 0x7e4c

    union { // size 0x4
        u32 header_word;

        struct {          // size 0x4
            u8 header_00; // 0x0000

            union { // size 0x1
                u8 difficulty;
                u8 save_version;
            }; // 0x0001

            u8 header_02; // 0x0002
            /* set by Areas_OpenAll */
            u8 areas_opened; // 0x0003
        };
    }; // 0x0000

    u8 pad04[0x7e48];
} GAMESAVE;

extern "C" GAMESAVE Game;

typedef struct ADAPTIVEDIFFICULTY {
    // size 0xc
    i32 level;
    u8 pad04[0x8];
} ADAPTIVEDIFFICULTY;

extern "C" ADAPTIVEDIFFICULTY adaptivedifficulty;
extern i32 MAXPARTS;
extern "C" i8 (*adtab)[4];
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
    u8 pad00[0x6e];
    u8 dead; // 0x6e
    u8 pad6f[0x6c5];
    PLAYERPACKET player; // 0x734
    u8 padebc[0x102a];
    u8 max_hitpoints; // 0x1ee6
    i8 current_hp;    // 0x1ee7
} GAMEOBJECT;

extern "C" struct gameobject_s *Player[8];
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
i32 FUN_008bbf90(void);
extern struct PART_s *Part;

int Cheat_IsOn(struct CHEAT_s *);
typedef i32 (*Cheat_IsOn_fn)(i32);

i32 qrand(void);
extern "C" GAMEOBJECT *player;

i32 FUN_008bbf90(void) {
    GAMEOBJECT *player = Player[0];
    i32 missing_hitpoints = 0;
    i32 total_hitpoints = 0;
    i32 i;
    i32 hitpoints;
    i32 chance;
    i32 adjustment;
    if (player != NULL && player->dead == 0) {
        hitpoints = player->max_hitpoints;
        if (hitpoints > 0) {
            missing_hitpoints = hitpoints - player->current_hp;
            total_hitpoints = hitpoints;
        }
    }
    player = Player[1];
    if (player != NULL && player->dead == 0) {
        hitpoints = player->max_hitpoints;
        if (hitpoints > 0) {
            missing_hitpoints += hitpoints - player->current_hp;
            total_hitpoints += hitpoints;
        }
    }
    if (total_hitpoints == 0) {
        return 0;
    }
    if (missing_hitpoints > 0 && MAXPARTS > 0) {
        for (i = 0; i < MAXPARTS; ++i) {
            if (((*(PART **)&Part)[i].active & PART_IN_USE) && (*(PART **)&Part)[i].part_id == 0xcb) {
                --missing_hitpoints;
            }
        }
    }
    if (Game.difficulty <= 5) {
        missing_hitpoints += 8 - Game.difficulty;
    } else {
        missing_hitpoints += 9 - Game.difficulty;
    }
    if (missing_hitpoints > total_hitpoints) {
        missing_hitpoints = total_hitpoints;
    } else if (missing_hitpoints < 0) {
        missing_hitpoints = 0;
    }
    chance = (missing_hitpoints << 16) / total_hitpoints;
    if (((Cheat_IsOn_fn)Cheat_IsOn)(0x2c)) {
        adjustment = adtab[adaptivedifficulty.level][1];
        if (adjustment == 1) {
            chance /= 2;
        } else if (adjustment == -1) {
            chance += chance;
        }
    }
    return qrand() < chance;
}
