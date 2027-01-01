// from lij1 legoapi/gizmessage.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stdio.h>
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZMOPICKUP;
struct GIZSPECIAL_s;
struct GIZSPINNER_s;
struct GIZTURRET_s;
struct LEDGE_s;
struct NUPORTAL;
struct SHARD_s;
struct SIGNAL_s;
struct TUBE;
struct gizforce_s;
struct pushblock_s;
struct techno_s;
struct zipup_s;
struct gizmo_s;

typedef struct gizmo_s {
    // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s *bomb_generator;
        struct LEDGE_s *ledge;
        struct zipup_s *zipup;
        struct TIGHTROPE_s *tightrope;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct gizforce_s *force;
        struct gizobstacle_s *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_s *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_s *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    u8 pad04[0x4];
} GIZMO;

typedef struct gizaimessage_s {
    u8 pad00[0x8];
    char name[32]; // 0x8
    f32 value;     // 0x28
    u8 pad2c[0x8];
    i8 output_values[8]; // 0x34
    u8 pad3c[0x4];
} GIZAIMESSAGE;

extern "C" char *GizAIMessage_GetOutputName(GIZMO *gizmo, i32 output_index);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct gizobstacle_s;

typedef struct gizobstacle_s {
    // size 0xc8
    char name[16];
    u8 pad10[0xb4];

    union { // size 0x4
        u32 runtime_flags;

        struct {                         // size 0x4
            u32 : 11;                    // 0xc4:0
            u32 pickups_spawned : 1;     // 0xc4:11
            u32 pending_blowup_type : 1; // 0xc4:12
            u32 locked_open : 1;         // 0xc4:13
            u32 locked_shut : 1;         // 0xc4:14
            u32 has_platform : 1;        // 0xc4:15
            u32 : 1;                     // 0xc4:16
            u32 trigger_latched : 1;     // 0xc4:17
            u32 destroyed : 1;           // 0xc4:18
        } runtime_bits;
    }; // 0xc4

    u8 padc8[0x4];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct level_script_process_s {
    // size 0xdc
    char name[16];
    u8 pad10[0xcc];
} LEVEL_SCRIPT_PROCESS;

char *GizAIMessage_GetOutputName(GIZMO *gizmo, i32 output_index) {
    struct gizaimessage_s *message;
    static char returnstr[4] = {0};

    if ((gizmo == NULL) || (gizmo->object == NULL) || ((u32)output_index > 7)) {
        return NULL;
    }

    message = (GIZAIMESSAGE *)gizmo->object;
    sprintf(returnstr, "%d", message->output_values[output_index]);
    return returnstr;
}
