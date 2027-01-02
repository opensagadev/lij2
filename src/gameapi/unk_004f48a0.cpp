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

struct techno_s;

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

// from saga-pc legogame/gizactions.cpp
struct DETONATOR_s;
struct GAMEPAD;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZMOPICKUP;
struct GIZSPECIAL_s;
struct GIZSPINNER_s;
struct GIZTURRET_s;
struct LEDGE_s;
struct NUPORTAL;
struct PART;
struct SHARD_s;
struct SIGNAL_s;
struct TUBE;
struct gizforce_s;
struct nuhspecial_s;
struct pushblock_s;
struct zipup_s;
struct gameobject_sTcs;
struct gizmosys_s;

typedef struct level_script_process_sTcs {
    u8 pad00[0xdc];
} LEVEL_SCRIPT_PROCESSTcs;

struct WORLDINFO_s;
struct gizobstacle_sTcs;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct techno_sTcs;
#define CHARACTER_CONTEXT_NONE (-1)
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
        struct techno_sTcs *techno;
        struct gizobstacle_sTcs *push_obstacle;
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

typedef struct gameobject_sTcs {
    u8 pad00[0x6c4];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0x28c];
} GAMEOBJECTTcs;

struct FLOWBOXTcs;
struct GIZFLOW;

typedef struct gamecamera_s {
    u8 pad00[0x230];
} GAMECAMERA;

typedef struct gizobstacle_sTcs {
    u8 pad00[0xa0];
} GIZOBSTACLETcs;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
void GameCam_Blend(struct GAMECAMERA_s *, float, float, int);
typedef void (*GameCam_Blend_fn)(GAMECAMERA *, f32, f32, i32);
struct gizmo_sTcs;

typedef struct gizmo_sTcs {
    // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_sTcs *techno;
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
        struct gizobstacle_sTcs *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_sTcs *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_sTcs *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    u8 pad04[0x4];
} GIZMOTcs;

struct GIZMO_s *FUN_007e0a60(struct GIZMOSYS_s *, int, char *);
typedef GIZMOTcs *(*FUN_007e0a60_fn_4f4a80)(GIZMOSYS *gizmo_sys, i32 type_id, char *name);
extern "C" i32 FUN_00859260(void *, char *);
typedef struct FLOWBOXTcs FLOWBOXTcs;

struct FLOWBOXTcs {
    u8 pad00[0x20];
};

typedef struct gizaimessage_sTcs {
    u8 pad00[0x28];
    f32 value; // 0x28
    u8 pad2c[0xc];
} GIZAIMESSAGETcs;

typedef struct WORLDINFO_s {
    u8 pad00[0x2ac8];
    struct gizmosys_s *gizmo_sys; // 0x2ac8
    u8 pad2acc[0x26e0];
} WORLDINFO;

extern WORLDINFO *WORLD;
#define TECHNO_MOVE_WAGGLE 0x1
#define TECHNO_MOVE_SPIN 0x2
#define TECHNO_MOVE_VERTICAL 0x4
#define TECHNO_MOVE_HORIZONTAL 0x8

typedef struct techno_sTcs {
    u8 pad00[0x104];
    u8 movement;    // 0x104
    u8 target_mode; // 0x105
    u8 pad106[0x4];

    union { // size 0x1
        u8 flags;

        struct {                    // size 0x1
            u8 active : 1;          // 0x3c:0
            u8 visible : 1;         // 0x3c:1
            u8 used_this_frame : 1; // 0x3c:2
            u8 complete : 1;        // 0x3c:3
            u8 reserved_flags : 4;  // 0x3c:4
        };
    }; // 0x3c

    u8 pad10b[0x5];
    char target_name[16]; // 0x110
    u8 pad120[0x3c];

    union { // size 0x4
        void *controlled_object;
        struct gameobject_sTcs *controlled_player;
        struct nuhspecial_s *controlled_special;
        struct gizmo_sTcs *controlled_gizmo;
    }; // 0x6c
} TECHNOTcs;

int Techno_FindOperator(void *, struct GAMEPAD_s **, struct GameObject_s **);
typedef i32 (*Techno_FindOperator_fn)(void *, struct GAMEPAD **, struct gameobject_sTcs **);
void *Technos_FindTgt(struct TechnoTarget_s *);
typedef void *(*Technos_FindTgt_fn)(TECHNOTcs *techno);
extern "C" GAMEOBJECTTcs *player;
extern struct GAMECAMERA_s *GameCam;
i32 NuStrLen(const char *text);
i32 NuStrICmp(const char *a, const char *b);
char *NuStrIStr(char *text, char *substring);
i32 NuStrCpy(char *dst, const char *src);
i32 NuStrNCpy(char *dst, const char *src, i32 n);

extern "C" void FUN_004f4a80(GIZFLOW *unused0, FLOWBOXTcs *unused1, char **params, i32 count) {
    char old_name[16];
    void *old_controlled;
    i32 old_complete;
    i32 index;
    GIZMOTcs *gizmo;
    TECHNOTcs *techno;
    GAMEOBJECTTcs *operator_object;
    char *target_name = NULL;
    char *techno_name = NULL;
    i32 target_kind = 0;
    u8 movement = 0xff;
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "techno=");
        if (value != NULL) {
            techno_name = value + NuStrLen("techno=");
        } else if ((value = NuStrIStr(params[index], "target=")) != NULL) {
            target_name = value + NuStrLen("target=");
        } else if (NuStrICmp(value, "Move_Waggle") == 0) {
            movement = TECHNO_MOVE_WAGGLE;
        } else if (NuStrICmp(value, "Move_Spin") == 0) {
            movement = TECHNO_MOVE_SPIN;
        } else if (NuStrICmp(value, "Move_Horizontal") == 0) {
            movement = TECHNO_MOVE_HORIZONTAL;
        } else if (NuStrICmp(value, "Move_Vertical") == 0) {
            movement = TECHNO_MOVE_VERTICAL;
        } else if (NuStrICmp(params[index], "GIZMO") == 0) {
            target_kind = 3;
        } else if (NuStrICmp(params[index], "HSPECIAL") == 0) {
            target_kind = 2;
        } else if (NuStrICmp(params[index], "CREATURE") == 0) {
            target_kind = 1;
        } else if (NuStrICmp(params[index], "NO_TARGET") == 0) {
            target_kind = -1;
        }
    }
    if (techno_name == NULL || (target_name == NULL && target_kind != -1)) {
        return;
    }
    gizmo = ((FUN_007e0a60_fn_4f4a80)FUN_007e0a60)(WORLD->gizmo_sys, FUN_00859260(WORLD->gizmo_sys, "Techno"), techno_name);
    techno = (TECHNOTcs *)(gizmo != NULL ? gizmo->object : NULL);
    if (techno == NULL) {
        return;
    }
    if (movement != 0xff) {
        techno->movement = movement;
    }
    if (target_kind == -1) {
        ((Techno_FindOperator_fn)Techno_FindOperator)(techno->controlled_object, NULL, &operator_object);
        techno->controlled_object = NULL;
        NuStrCpy(techno->target_name, "");
        techno->complete = 0;
        techno->target_mode = 0;
        if (operator_object != NULL) {
            operator_object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
    }
    old_controlled = techno->controlled_object;
    NuStrCpy(old_name, techno->target_name);
    old_complete = techno->complete;
    techno->controlled_object = NULL;
    NuStrNCpy(techno->target_name, target_name, sizeof(techno->target_name));
    techno->target_mode = (u8)target_kind;
    techno->complete = 0;
    ((GameCam_Blend_fn)GameCam_Blend)((*(GAMECAMERA **)&GameCam), 0.5f, 0.0f, 1);
    if (((Technos_FindTgt_fn)Technos_FindTgt)(techno) == NULL) {
        techno->target_mode = 0;
        if (((Technos_FindTgt_fn)Technos_FindTgt)(techno) == NULL) {
            NuStrCpy(techno->target_name, old_name);
            techno->complete = old_complete;
            techno->target_mode = (u8)target_kind;
            techno->controlled_object = old_controlled;
        }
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
