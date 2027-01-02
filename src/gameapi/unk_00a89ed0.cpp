// from saga-pc gameapi/aisysall.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AILOCATORSET;
struct AIPATHNODE;
struct AIREFSCRIPT;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecXZDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
f32 NuVecDot(NUVEC *a, NUVEC *b);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *dist);
f32 NuVecXZDist(NUVEC *, NUVEC *, NUVEC *);
struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nulistlnk_s {
    u8 pad00[0x8];
} NULISTLNK;

typedef struct AIPATHINFO {
    u8 pad00[0xe];

    union { // size 0x2

        struct {        // size 0x2
            u8 flags;   // 0x0e
            u8 padding; // 0x0f
        };

        struct {                   // size 0x2
            u16 on_path : 1;       // 0x0e:0
            u16 was_on_path : 1;   // 0x0e:1
            u16 route_checked : 1; // 0x0e:2
            u16 narrow_path : 1;   // 0x0e:3
        };

        u16 flags_word;
    }; // 0x0e

    f32 distance; // 0x10
    u8 pad14[0x4];
} AIPATHINFO;

typedef struct AILOCATOR {
    u8 pad00[0x10];
    NUVEC position; // 0x10

    union { // size 0x4
        i32 rotation;
        u32 flags;
    }; // 0x1c

    AIPATHINFO path_info; // 0x20
    u8 pad38[0x4];
} AILOCATOR;

typedef struct AISCRIPT AISCRIPT;
typedef struct AISTATE AISTATE;
typedef struct AISCRIPTPROCESS AISCRIPTPROCESS;

typedef struct AISCRIPTPROCESSSTACK {
    u8 pad00[0x14];
} AISCRIPTPROCESSSTACK;

struct AISCRIPTPROCESS {
    u8 pad00[0x4];
    AISCRIPT *script; // 0x4
    AISTATE *state;   // 0x8
    u8 pad0c[0x44];

    union { // size 0x4
        u32 flags;

        struct {                 // size 0x4
            u32 new_action : 1;  // 0x50:0
            u32 inactive : 1;    // 0x50:1
            u32 flags_high : 30; // 0x50:2
        };
    }; // 0x50

    u8 pad54[0x30];
    AIPATHINFO path_info; // 0x84
    u8 pad9c[0x8];
    struct AILOCATOR *locator; // 0xa4
    u8 pada8[0x20];
};

struct AISTATE {
    u8 pad00[0x24];
};

struct AISCRIPT {
    u8 pad00[0x58];
};

struct AIPACKET;
struct AISYS;
struct APIOBJECT;
typedef i32 (*AI_RESPAWN_ON_PATH)(struct APIOBJECT *);
struct AISCRIPTPROCESS;
struct AISCRIPT;
struct AISTATE;
typedef struct AISYS AISYS;

typedef struct AICREATURE {
    u8 pad00[0x20];
    NUVEC position; // 0x20
    u8 pad2c[0x4];
    AIPATHINFO path_info; // 0x30
    i32 flags;            // 0x48
    u8 pad4c[0x30];
    void *locator; // 0x7c
    u8 pad80[0x24];
} AICREATURE;

struct AISYS {
    u8 pad00[0x18];
    AICREATURE *creatures; // 0x18
    u8 pad1c[0x137c];
};

void AIScriptProcess(struct AISYS_s *, struct GameObject_s *, struct AIPACKET_s *, struct AISCRIPTPROCESS_s *, float);
typedef void (*AIScriptProcess_fn)(AISYS *, struct APIOBJECT *, struct AIPACKET *, struct AISCRIPTPROCESS *, f32);

extern "C" void AISysProcessCharacter(AISYS *, struct APIOBJECT *, struct AIPACKET *, i32, f32, i32, i32);
#define AIMOVE_TO_DESTINATION 1
extern "C" void AIMoveInstruction(struct AIPACKET *, NUVEC *, f32, AIPATHINFO *, i32, f32);
void FUN_00a01cc0(AISYS *, struct APIOBJECT *, struct AIPACKET *, i32, f32);
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);

struct AISTATE_s *AIStateFind(char *, struct AISCRIPT_s *);
typedef struct AISTATE *(*AIStateFind_fn)(const char *, struct AISCRIPT *);

void FUN_006b9720(struct BugPitScriptOwner *, char *);
typedef void (*FUN_006b9720_fn)(struct AISCRIPTPROCESS *, struct AISTATE *);

extern void(__cdecl *ScriptProcessFirstTimeActionFn)(struct AISYS_s *, struct AIPACKET_s *, struct AISCRIPTPROCESS_s *);
struct nuvec_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef struct AIPACKET AIPACKET;
#define AIPACKET_RANGE_SHIFT 26
#define AIPACKET_OUT_OF_RANGE 0x10000000
#define AIRANGE_NONE 0
#define AIRANGE_CREATURE 1
#define AIRANGE_LOCATOR 2
#define AIPACKET_NAV_SPECIAL_CONNECTION 0x1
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

    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    NUVEC movement_position;        // 0x114
    f32 mover_height;               // 0x120
    u8 pad124[0x14];

    union { // size 0x1
        u8 unknown_138;
        u8 creature_index;
    }; // 0x138

    union { // size 0x1
        u8 path_update_flag;
        u8 path_connection_state;
    }; // 0x139

    u8 pad13a[0x1e];
    AIPATHINFO path_info; // 0x158
    u8 pad170[0x24];

    union { // size 0x4
        void *path_target;
        struct AIPATHNODE *special_move_node;
    }; // 0x184

    u8 pad198[0x60];
    NUVEC *movement_look_target; // 0x1f8
    u8 pad1fc[0x8];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u8 flags_low;       // 0x1e8
            u8 selection_flags; // 0x1e9
            u8 route_flags;     // 0x1ea
            u8 priority_flags;  // 0x1eb
        };

        struct {                        // size 0x4
            u32 : 9;                    // 0x1e8:0
            u32 circle_clockwise : 1;   // 0x1e8:9
            u32 : 5;                    // 0x1e8:10
            u32 antinode_clockwise : 1; // 0x1e8:15
            u32 : 16;                   // 0x1e8:16
        };
    }; // 0x1e8

    u32 navigation_flags;       // 0x208
    f32 movement_target_radius; // 0x20c
    u8 pad210[0x4];
    i32 frame_state; // 0x214
};

typedef struct APIOBJECT {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x18];
    nuhspecial_s collision_special; // 0x38
    u8 pad44[0x4];
    u32 motion_flags; // 0x48

    union { // size 0x4
        u32 flags_low;

        struct {                       // size 0x4
            u32 : 7;                   // 0x1fc:0
            u32 player_controlled : 1; // 0x1fc:7
            u32 : 9;                   // 0x1fc:8
            u32 ignore_antinodes : 1;  // 0x1fc:17
            u32 : 14;                  // 0x1fc:18
        };
    }; // 0x1fc

    u8 pad50[0x268];
} APIOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

#pragma pack(push, 1)
#pragma pack(pop)

void NuSpecialClear(nuhspecial_s *special);

static f32 AIPathSafeDivide(f32 numerator, f32 denominator) {
    if (numerator == 0.0f || denominator == 0.0f) {
        return 0.0f;
    }
    return numerator / denominator;
}

extern "C" void AIMoveInstruction(AIPACKET *packet, NUVEC *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

void AISysCharacterMovement(AISYS *system, AIPACKET *packet, APIOBJECT *object, i32 checks);

void AISysProcessCharacter(AISYS *system, APIOBJECT *object, AIPACKET *packet, i32 ground, f32 elapsed, i32 use_three_dimensions,
                           i32 process_ai) {
    AISCRIPTPROCESS *primary = &packet->script_processor;
    AISCRIPTPROCESS *processor = packet->alternate_processor;
    f32 clearance;
    NUVEC delta;
    f32 distance;
    f32 stopping_clearance;
    f32 scale;
    if (processor == NULL) {
        processor = primary;
    }
    if ((packet->route_flags & 1) == 0) {
        AISTATE *saved_state = primary->state;
        AISTATE *initial_state = primary->script == NULL ? NULL : ((AIStateFind_fn)AIStateFind)("Initialise", primary->script);
        if (initial_state != NULL) {
            ((FUN_006b9720_fn)FUN_006b9720)(primary, initial_state);
            ((AIScriptProcess_fn)AIScriptProcess)(system, object, packet, primary, 0.0f);
            ((FUN_006b9720_fn)FUN_006b9720)(primary, saved_state);
        }
        packet->flags |= 0x00010000u;
    }
    if (process_ai != 0) {
        FUN_00a01cc0(system, object, packet, ground, elapsed);
        packet->flags &= 0xfff7fbf7u;
        packet->movement_look_target = NULL;
        if ((object->flags_low & 0x80u) != 0 && (object->flags_low & 0x100u) == 0) {
            packet->path_update_flag = 0;
            packet->path_target = NULL;
            packet->movement_destination = object->position;
            packet->flags &= 0x3f0fffffu;
            packet->navigation_flags &= ~AIPACKET_NAV_SPECIAL_CONNECTION;
        } else {
            u32 source;
            if ((*(AI_RESPAWN_ON_PATH *)&ScriptProcessFirstTimeActionFn) != NULL &&
                (*(AI_RESPAWN_ON_PATH *)&ScriptProcessFirstTimeActionFn)(object) != 0) {
                return;
            }
            NuSpecialClear(&object->collision_special);
            object->flags_low &= ~0x00040000u;
            if (system != NULL && processor->script != NULL) {
                ((AIScriptProcess_fn)AIScriptProcess)(system, object, packet, processor, elapsed);
            }
            packet->flags &= 0x3f0fffffu;
            packet->navigation_flags &= ~AIPACKET_NAV_SPECIAL_CONNECTION;
            packet->frame_state = 0;
            if ((packet->flags & AIPACKET_OUT_OF_RANGE) != 0) {
                switch ((packet->flags >> AIPACKET_RANGE_SHIFT) & 3) {
                    case AIRANGE_CREATURE:
                        if (packet->creature_index != AIPACKET_NO_CREATURE) {
                            AICREATURE *creature = &system->creatures[packet->creature_index];
                            AIMoveInstruction(packet, &creature->position, 0.0f, &creature->path_info, AIMOVE_TO_DESTINATION, 0.0f);
                        }
                        break;
                    case AIRANGE_LOCATOR:
                        if (packet->locator != NULL) {
                            AIMoveInstruction(packet, &packet->locator->position, 0.0f, &packet->locator->path_info, AIMOVE_TO_DESTINATION,
                                              0.0f);
                        }
                        break;
                    default:
                        packet->flags &= ~AIPACKET_OUT_OF_RANGE;
                        break;
                }
            }
            AISysCharacterMovement(system, packet, object, ground);
            source = (packet->flags >> AIPACKET_RANGE_SHIFT) & 3;
            if (source != AIRANGE_NONE && packet->path_target == NULL && packet->movement_target_radius > 0.0f &&
                (object->motion_flags & 0x400u) != 0) {
                NUVEC *source_position = NULL;
                switch (source) {
                    case AIRANGE_CREATURE:
                        if (packet->creature_index != AIPACKET_NO_CREATURE) {
                            source_position = &system->creatures[packet->creature_index].position;
                        }
                        break;
                    case AIRANGE_LOCATOR:
                        if (packet->locator != NULL) {
                            source_position = &packet->locator->position;
                        }
                        break;
                }
                if (source_position != NULL) {
                    f32 distance_squared = NuVecXZDistSqr(source_position, &object->position, &delta);
                    if ((packet->flags & AIPACKET_OUT_OF_RANGE) != 0) {
                        if (distance_squared < packet->movement_target_radius * packet->movement_target_radius) {
                            packet->flags &= ~AIPACKET_OUT_OF_RANGE;
                        }
                    } else if (distance_squared > packet->movement_target_radius * packet->movement_target_radius) {
                        if (distance_squared > (packet->movement_target_radius + 0.5) * (packet->movement_target_radius + 0.5)) {
                            packet->flags |= AIPACKET_OUT_OF_RANGE;
                        } else {
                            NUVEC movement_delta;
                            f32 object_x = object->position.x;
                            movement_delta.x = packet->movement_destination.x - object_x;
                            movement_delta.y = 0.0f;
                            movement_delta.z = packet->movement_destination.z - object->position.z;
                            if (NuVecDot(&movement_delta, &delta) < 0.0f) {
                                packet->movement_destination = object->position;
                                packet->movement_stopping_distance = 0.0f;
                            }
                        }
                    }
                }
            }
        }
    }
    clearance = packet->movement_stopping_distance != 0.0f ? packet->mover_height : 0.0f;
    if (use_three_dimensions != 0) {
        distance = NuVecDist(&packet->movement_destination, &object->position, &delta);
        if (distance > packet->mover_height + clearance + packet->movement_stopping_distance) {
            scale = AIPathSafeDivide(packet->mover_height, distance);
            NuVecScale(&delta, &delta, scale);
            ((NuVecAdd_fn)NuVecAdd)(&packet->movement_position, &object->position, &delta);
        } else {
            stopping_clearance = clearance + packet->movement_stopping_distance;
            scale = AIPathSafeDivide(stopping_clearance, distance);
            NuVecScale(&delta, &delta, scale);
            NuVecSub(&packet->movement_position, &packet->movement_destination, &delta);
        }
    } else {
        distance = NuVecXZDist(&packet->movement_destination, &object->position, &delta);
        if (distance > packet->mover_height + clearance + packet->movement_stopping_distance) {
            scale = AIPathSafeDivide(packet->mover_height, distance);
            NuVecScale(&delta, &delta, scale);
            ((NuVecAdd_fn)NuVecAdd)(&packet->movement_position, &object->position, &delta);
        } else {
            stopping_clearance = clearance + packet->movement_stopping_distance;
            scale = AIPathSafeDivide(stopping_clearance, distance);
            NuVecScale(&delta, &delta, scale);
            NuVecSub(&packet->movement_position, &packet->movement_destination, &delta);
        }
    }
}
