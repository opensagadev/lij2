// from lij1 legoapi/gizrandom.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZMOPICKUP;
struct GIZSPECIAL_s;
struct GIZSPINNER_s;
struct GIZTURRET_s;
struct LEDGE_s;
struct SHARD_s;
struct SIGNAL_s;
struct TUBE;
struct gizforce_s;
struct pushblock_s;
struct techno_s;
struct zipup_s;
struct gizobstacle_s;

typedef struct gizobstacle_s {
    u8 pad00[0xcc];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)
extern "C" const f64 PlayerRandomScale;
i32 qrand(void);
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

typedef struct gizrandom_s {
    u8 pad00[0x88];
    i32 output_count;      // 0x88
    i32 output_weights[8]; // 0x8c
    i32 selected_output;   // 0xac
    u8 padb0[0x78];
    u8 flags; // 0x128
    u8 pad129[0x3];
} GIZRANDOM;

extern "C" void GizRandom_Activate(GIZMO *gizmo, i32 active);

typedef struct level_script_process_s {
    u8 pad00[0xdc];
} LEVEL_SCRIPT_PROCESS;

void GizRandom_Activate(GIZMO *gizmo, i32 active) {
    GIZRANDOM *random = (GIZRANDOM *)gizmo->object;
    i32 roll;
    i32 cumulative_weight = 0;
    i32 i;
    if (active != 0) {
        random->flags |= 1;
        random->selected_output = -1;
        roll = 1 - (i32)((f64)qrand() * PlayerRandomScale * -100.0);
        for (i = 0; i < random->output_count; ++i) {
            if (roll >= cumulative_weight && roll <= cumulative_weight + random->output_weights[i]) {
                random->selected_output = i;
                break;
            }
            cumulative_weight += random->output_weights[i];
        }
    } else {
        random->flags &= (u8)~1;
    }
}
