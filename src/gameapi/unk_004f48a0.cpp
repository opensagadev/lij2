// from lij1 legogame/gizactions.cpp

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
struct NUPORTAL;
typedef struct nuvec_s NUVEC;
struct SHARD_s;
struct SIGNAL_s;
struct TUBE;
struct bolt_s;
struct gizforce_s;
struct pushblock_s;
struct zipup_s;
struct gameobject_s;
struct gizmosys_s;

typedef struct level_script_process_s {
    // size 0xdc
    char name[16];
    u8 pad10[0xcc];
} LEVEL_SCRIPT_PROCESS;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct techno_s;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x15b0];
} GAMEOBJECT;

struct gizobstacle_s;
struct FLOWBOX;
struct GIZFLOW;

typedef struct gizobstacle_s {
    // size 0xc8
    char name[16];
    u8 pad10[0x14d];
    u8 mode; // 0x15d
    u8 pad15e[0xa];
} GIZOBSTACLE;

#define OBSTACLE_TRIGGER_AUTOSTART 0
#define OBSTACLE_TRIGGER_PROXIMITY 1
#define OBSTACLE_TRIGGER_PROXIMITY_GROUND 2
#define OBSTACLE_TRIGGER_NONE 3 /* "NOTRIGGER" */
#define OBSTACLE_TRIGGER_TECHNO_ONLY 4
#define OBSTACLE_TRIGGER_IN_BOX 5
#define OBSTACLE_TRIGGER_IN_BOX_AND_GROUND 6
#define OBSTACLE_TRIGGER_PUSH_ONLY 7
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

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

typedef struct gizmosys_s {
    u8 pad00[0xc];
} GIZMOSYS;

struct GIZMO_s *FUN_007e0a60(struct GIZMOSYS_s *, int, char *);
typedef GIZMO *(*FUN_007e0a60_fn)(GIZMOSYS *gizmo_sys, i32 type_id, char *name);

typedef struct GIZFLOW {
    // size 0x10
    void *gizmo_sys;
    u8 pad04[0xc];
} GIZFLOW;

typedef struct gizaimessage_s {
    u8 pad00[0x8];
    char name[32]; // 0x8
    u8 pad28[0x8];
    f32 value; // 0x30
    u8 pad34[0xc];
} GIZAIMESSAGE;

typedef struct gizaimessagesys_s {
    // size 0x18
    i32 count;
    u8 pad04[0x14];
} GIZAIMESSAGESYS;

extern "C" GIZAIMESSAGE *CheckGizAIMessage(GIZAIMESSAGESYS *sys, const char *name, GIZAIMESSAGE *message);

typedef struct techno_s {
    // size 0xc4
    char name[16];
    u8 pad10[0xb4];
} TECHNO;

typedef struct FLOWBOX FLOWBOX;

struct FLOWBOX {
    u8 pad00[0x1c];
    char *name; // 0x1c
};

#pragma pack(push, 1)
#pragma pack(pop)
struct gizaimessagesys_s;
extern "C" struct gizaimessagesys_s *gizaimessagesys;
f32 NuAToF(char *text);
i32 NuStrLen(const char *text);
i32 NuStrICmp(const char *a, const char *b);
char *NuStrIStr(char *text, char *substring);
extern "C" i32 obstacle_gizmotype_id;

extern "C" void GizActions_ChangeObstTriggerType(GIZFLOW *flow, FLOWBOX *unused1, char **params, int count) {
    i32 index;
    struct gizmo_s *gizmo;
    i32 mode = -1;
    char *name = NULL;
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "name=");
        if (value != NULL) {
            name = value + NuStrLen("name=");
        } else if (NuStrICmp(params[index], "AUTOSTART") == 0) {
            mode = OBSTACLE_TRIGGER_AUTOSTART;
        } else if (NuStrICmp(params[index], "PROXIMITY") == 0) {
            mode = OBSTACLE_TRIGGER_PROXIMITY;
        } else if (NuStrICmp(params[index], "PROXIMITYGROUND") == 0) {
            mode = OBSTACLE_TRIGGER_PROXIMITY_GROUND;
        } else if (NuStrICmp(params[index], "NOTRIGGER") == 0) {
            mode = OBSTACLE_TRIGGER_NONE;
        } else if (NuStrICmp(params[index], "TECHNOONLY") == 0) {
            mode = OBSTACLE_TRIGGER_TECHNO_ONLY;
        } else if (NuStrICmp(params[index], "INBOXANDGROUND") == 0) {
            mode = OBSTACLE_TRIGGER_IN_BOX_AND_GROUND;
        } else if (NuStrICmp(params[index], "INBOX") == 0) {
            mode = OBSTACLE_TRIGGER_IN_BOX;
        } else if (NuStrICmp(params[index], "PUSHONLY") == 0) {
            mode = OBSTACLE_TRIGGER_PUSH_ONLY;
        }
    }
    if (name == NULL || mode == -1) {
        return;
    }
    gizmo = ((FUN_007e0a60_fn)FUN_007e0a60)((GIZMOSYS *)flow->gizmo_sys, obstacle_gizmotype_id, name);
    if (gizmo != NULL && gizmo->object != NULL) {
        gizmo->obstacle->mode = (u8)(mode);
    }
}

extern "C" void GizAction_SetAIMessage(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    i32 index;
    struct gizaimessage_s *message;
    f32 value = 0.0f;
    i32 mode = 0;
    char *name = NULL;
    for (index = 0; index < count; ++index) {
        char *argument = NuStrIStr(params[index], "Name");
        if (argument != NULL) {
            name = argument + NuStrLen("Name") + 1;
        } else if ((argument = NuStrIStr(params[index], "Val")) != NULL) {
            argument += NuStrLen("Val") + 1;
            value = NuAToF(argument);
        } else if ((argument = NuStrIStr(params[index], "increment=")) != NULL) {
            value = NuAToF(argument + 10);
            mode = 1;
        } else if ((argument = NuStrIStr(params[index], "decrement=")) != NULL) {
            value = NuAToF(argument + 10);
            mode = -1;
        }
    }
    message = CheckGizAIMessage(gizaimessagesys, name, NULL);
    switch (mode) {
        case 0:
            message->value = value;
            break;
        case 1:
            message->value = value + message->value;
            break;
        case -1:
            message->value = message->value - value;
            break;
    }
}
