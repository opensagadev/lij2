// from saga-pc legogame/creature.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AILOCATOR;
struct AILOCATORSET;
struct AIREFSCRIPT;
struct AISCRIPT;
struct AISTATE;
struct nuhspecial_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern NUVEC v000;
struct gameobject_s;

typedef struct AIPATHINFO {
    u8 pad00[0x18];
} AIPATHINFO;

typedef struct nulistlnk_s {
    u8 pad00[0x8];
} NULISTLNK;

typedef struct AISCRIPTPROCESS AISCRIPTPROCESS;

typedef struct AISCRIPTPROCESSSTACK {
    u8 pad00[0x14];
} AISCRIPTPROCESSSTACK;

struct AISCRIPTPROCESS {
    u8 pad00[0xc8];
};

struct AIPACKET;
struct AISYS;
struct APIOBJECT;
struct AISCRIPTPROCESS;
typedef struct AISYS AISYS;
extern "C" i32 AIScriptSetBaseScriptStateByName(struct AISCRIPTPROCESS *, char *);

struct AISYS {
    u8 pad00[0x1398];
};

void AISysGetCharacterPathPos(struct AISYS_s *, struct GameObject_s *, struct AIPACKET_s *, int, int);
typedef void (*AISysGetCharacterPathPos_fn)(AISYS *, struct APIOBJECT *, struct AIPACKET *, i32, i32);

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);

struct GameObject_s *GetNamedGameObject(struct AISYS_s *, char *);
typedef struct gameobject_s *(*GetNamedGameObject_fn)(void *, char *);

struct WORLDINFO_s;

typedef struct RTL_SET {
    u8 pad00[0x4f84];
} RTL_SET;

struct mission_data_s;

typedef struct mission_sys_s {
    u8 pad00[0x30];
} MISSIONSYS;

extern i32 FreePlay;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef struct AIPACKET AIPACKET;
#define APIOBJECT_FLAG_CHARACTER 0x1000
#define AIPACKET_NO_CREATURE 0xff

struct AIPACKET {
    u8 pad00[0x4];

    // size 0x20c

    union { // size 0xd0
        AISCRIPTPROCESS script_processor;

        struct {                                     // size 0xd0
            struct AISCRIPT *base_script;            // 0x000
            struct AISCRIPT *script;                 // 0x004
            struct AISTATE *state;                   // 0x008
            struct nulistlnk_s *action_node;         // 0x00c
            struct AISTATE *next_state;              // 0x010
            f32 params[4];                           // 0x014
            f32 script_timer;                        // 0x024
            AISCRIPTPROCESSSTACK param_stack[2];     // 0x028
            u8 unknown_50[0x4];                      // 0x050
            struct AIREFSCRIPT *active_refs[4];      // 0x054
            i32 active_ref_count;                    // 0x064
            u8 action_data_1;                        // 0x068
            u8 action_data_2;                        // 0x069
            u16 action_data_6;                       // 0x06a
            void *action_data_3;                     // 0x06c
            f32 action_data_4;                       // 0x070
            f32 action_data_5;                       // 0x074
            NUVEC script_action_position;            // 0x078
            AIPATHINFO script_destination_path_info; // 0x084
            f32 action_timer;                        // 0x09c
            void *area;                              // 0x0a0 (the creature's area)
            struct AILOCATOR *locator;               // 0x0a4
            struct AILOCATORSET *locator_set;        // 0x0a8
            u8 unknown_ac[0x4];                      // 0x0ac
            u8 creature_set;                         // 0x0b0
            u8 unknown_0b1[0x17];                    // 0x0b1

            union { // size 0x4
                u8 unknown_0c8[4];
                void *takeover_script_link;
            }; // 0x0c8

            AISCRIPTPROCESS *alternate_processor; // 0x0cc
        };
    }; // 0x000

    u8 padd4[0x68];

    union { // size 0x1
        u8 unknown_138;
        u8 creature_index;
    }; // 0x138

    u8 pad13d[0xcf];
};

typedef struct APIOBJECT {
    u8 pad00[0x58];
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    NUVEC position;            // 0x5c
    NUVEC velocity;            // 0x68
    u8 pad74[0xc];
    NUVEC collision_position; // 0x80
    NUVEC start_position;     // 0x8c
    NUVEC initial_position;   // 0x98
    u8 pada4[0x110];
    NUVEC last_safe_position; // 0x1b4
    u8 pad1c0[0xc];
    NUVEC respawn_position; // 0x1cc
    u8 pad1d8[0xe0];
} APIOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x734];
    NUVEC reset_velocity; // 0x734
    u8 pad740[0x48];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x12];
    u16 movement_facing_angle; // 0x12
    NUVEC position;            // 0x14
    NUVEC velocity;            // 0x20
    u8 pad2c[0x1c];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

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

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x46];

    union { // size 0x20c
        AIPACKET ai_packet;

        struct {                     // size 0x158
            u8 unknown_02c8[0x14c];  // 0x02c8
            NUVEC ai_terrain_origin; // 0x0414
        };
    }; // 0x02c8

    u8 pad2b8[0x478];
    PLAYERPACKET player; // 0x730
    u8 padeb8[0x1080];
    NUVEC ai_update_position; // 0x1f38
    u8 pad1f44[0x8c];
    u16 facing_angle; // 0x1fd0
    u8 pad1fd2[0x1a];
    NUVEC collision_position; // 0x1fec
    NUVEC start_position;     // 0x1ff8
    NUVEC initial_position;   // 0x2004
    u8 pad2010[0xf4];
    NUVEC last_safe_position; // 0x2104
    u8 pad2110[0xc];
    NUVEC respawn_position; // 0x211c
} GAMEOBJECT;

typedef struct WORLDINFO_s {
    u8 pad00[0x14];
    // size 0x51ac
    char name[0x80];
    u8 pad94[0x2a8];
    struct RTL_SET *rtl_set; // 0x33c
    u8 pad340[0x100];
    struct AISYS *ai_sys; // 0x440
    u8 pad444[0x4d68];
} WORLDINFO;

extern WORLDINFO *WORLD;
extern NUVEC plr_lastpos;
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

int SetObjOnSurface(struct GameObject_s *, int);
typedef void (*SetObjOnSurface_fn)(GAMEOBJECT *, AISYS *);

extern "C" GAMEOBJECT *ActivateCharacter(char *, NUVEC *, i32);

void LightGameObject(struct LgoObj *, void *);
typedef void (*LightGameObject_fn)(GAMEOBJECT *, void *);

void InitSurfaceInfo(struct GameObject_s *);
typedef void (*InitSurfaceInfo_fn)(GAMEOBJECT *object);

extern "C" i32 FUN_00a28700(GAMEOBJECT *object, i32 mode);
struct nuvec_s;
extern "C" GAMEOBJECT *player;
struct mission_sys_s;

struct mission_data_s {
    u8 pad00[0x18];
};

typedef struct mission_data_s MISSIONDATA;

struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *);
typedef MISSIONDATA *(*Mission_Active_fn)(struct mission_sys_s *);

GAMEOBJECT *ActivateCharacter(char *name, NUVEC *position, i32 angle) {
    GAMEOBJECT *object;
    if (((Mission_Active_fn)Mission_Active)(NULL) != NULL) {
        return NULL;
    }
    if (name != NULL && (object = ((GetNamedGameObject_fn)GetNamedGameObject)(WORLD->ai_sys, name)) != NULL &&
        (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 && (FreePlay == 0 || object->creature)) {
        if (object->ai_packet.creature_index == AIPACKET_NO_CREATURE) {
            object->flags_1fc_word |= APIOBJECT_FLAG_CHARACTER;
            AIScriptSetBaseScriptStateByName(&object->ai_packet.script_processor, "Base");
            if (position != NULL) {
                object->position = *position;
                object->movement_facing_angle = object->facing_angle = object->movement_angle = (u16)angle;
                ((AISysGetCharacterPathPos_fn)AISysGetCharacterPathPos)(WORLD->ai_sys, (APIOBJECT *)object, &object->ai_packet, 0xff, 1);
                object->initial_position = object->position;
                object->collision_position = object->position;
                plr_lastpos = object->collision_position;
                object->start_position = object->collision_position;
                object->respawn_position = object->position;
                object->last_safe_position = object->position;
                object->ai_update_position = object->position;
                object->player.reset_velocity = v000;
                object->velocity = object->player.reset_velocity;
                ((InitSurfaceInfo_fn)InitSurfaceInfo)(object);
                FUN_00a28700(object, 0);
            }
        } else {
            ((SetObjOnSurface_fn)SetObjOnSurface)(object, WORLD->ai_sys);
        }
        ((LightGameObject_fn)LightGameObject)(object, WORLD->rtl_set);
        return object;
    }
    return NULL;
}
