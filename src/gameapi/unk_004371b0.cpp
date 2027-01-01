// from lij1 legogame/gameaiscript_0045d3f0.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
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

typedef struct AIPATHINFO {
    u8 pad00[0x1c];
} AIPATHINFO;

typedef struct nulistlnk_s {
    u8 pad00[0x8];
} NULISTLNK;

typedef struct AISCRIPTPROCESS AISCRIPTPROCESS;

typedef struct AISCRIPTPROCESSSTACK {
    u8 pad00[0x14];
} AISCRIPTPROCESSSTACK;

struct AISCRIPTPROCESS {
    u8 pad00[0x14];
    f32 params[4]; // 0x14
    u8 pad24[0xa4];
};

struct AIPACKET;
struct AISYS;
struct gameobject_s;
struct AISCRIPTPROCESS;
typedef struct AISYS AISYS;

struct AISYS {
    u8 pad00[0x16a4];
};

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
struct CHARACTER_MODEL_LAYERS;

typedef struct animpacket_s {
    u8 pad00[0x44];
} ANIMPACKET;

struct bolt_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef struct AIPACKET AIPACKET;

struct AIPACKET {
    // size 0x214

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
            f32 action_timer;                        // 0x0a0
            void *area;                              // 0x0a4 (the creature's area)
            struct AILOCATOR *locator;               // 0x0a8
            struct AILOCATORSET *locator_set;        // 0x0ac
            u8 unknown_b0[0x4];                      // 0x0b0
            u8 creature_set;                         // 0x0b4
            u8 unknown_0b5[0x13];                    // 0x0b5

            union { // size 0x4
                u8 unknown_0c8[4];
                void *takeover_script_link;
            }; // 0x0c8

            AISCRIPTPROCESS *alternate_processor; // 0x0cc
        };
    }; // 0x000

    u8 padd0[0x1f00];
    struct gameobject_s *owner; // 0x1fd0
    u8 pad1fd4[0x140];
};

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0x6c];
} CHARACTER_MODEL_LAYERS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    // size 0x15b0

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad4c[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x50
    u8 pad54[0x155c];
} GAMEOBJECT;

extern "C" i32 FUN_004371b0(struct AISYS *, struct AISCRIPTPROCESS *, struct AIPACKET *, char **, i32, i32, f32);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void SetAnimTimeRandom(CHARACTER_MODEL_LAYERS *, ANIMPACKET *);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

typedef struct bolt_s {
    u8 pad00[0x4];
    struct gameobject_s *owner; // 0x4
    u8 pad08[0x138];
} BOLT;

struct animpacket_s;

i32 FUN_004371b0(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time, f32 delta) {
    GAMEOBJECT *object;
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
        SetAnimTimeRandom(object->character_model, &object->anim_packet);
    }
    return 1;
}
