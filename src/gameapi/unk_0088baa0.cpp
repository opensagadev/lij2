// from lij1 legoapi/pushblocks_005ee980.cpp

#include "../nu2api/nucore/common.h"
#include <new>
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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct gizobstacle_s;

typedef struct gizobstacle_s {
    u8 pad00[0xcc];
} GIZOBSTACLE;

typedef struct level_script_process_s {
    u8 pad00[0xdc];
} LEVEL_SCRIPT_PROCESS;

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

void NuStrCat(char *str, const char *ext);
char *NuIToA(i32, char *, i32);

typedef struct PUSHBLOCK_s {
    u8 pad00[0xee];
    u8 num_outputs; // 0xee
    u8 padef;
} PUSHBLOCK;

extern char PushBlock_OutputNameBuf[];
char *NuIToA(i32 value, char *buffer, i32 radix);

char *PushBlock_GetOutputName(GIZMO *gizmo, i32 output) {
    if (output < 0 || output > ((PUSHBLOCK *)gizmo->object)->num_outputs) {
        return NULL;
    }
    if (output == 0) {
        return "Any Complete";
    }
    NuIToA(output, PushBlock_OutputNameBuf, 10);
    NuStrCat(PushBlock_OutputNameBuf, " Complete");
    return PushBlock_OutputNameBuf;
}
