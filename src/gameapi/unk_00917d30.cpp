// from lij1 legoapi/pulses.cpp

#include "../nu2api/nucore/common.h"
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
struct AISYS;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZMOPICKUP;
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
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;
extern "C" void Pulses_Reset(LEVEL_SFX_PULSE *);
struct numtx_s;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct WORLDINFO_s;
struct gizmosys_s;

typedef struct level_script_process_s {
    u8 pad00[0xdc];
} LEVEL_SCRIPT_PROCESS;

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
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

typedef struct gizmosys_s {
    u8 pad00[0xc];
} GIZMOSYS;

struct GIZMO_s *GizmoFindByName(struct GIZMOSYS_s *, int, char *);
typedef GIZMO *(*GizmoFindByName_fn)(GIZMOSYS *gizmo_sys, i32 type_id, char *name);

struct gizobstacle_s;
typedef struct GIZSPECIAL_s GIZSPECIAL_s;

typedef struct gizobstacle_s {
    u8 pad00[0xcc];
} GIZOBSTACLE;

struct GIZSPECIAL_s {
    u8 pad00[0x28];
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_s {
    u8 pad00[0x2ad8];
    struct gizmosys_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x2854];
} WORLDINFO;

extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *, i32);

typedef struct PULSE {
    // size 0x34
    nuhspecial_s special;
    u8 pad0c[0x8];
    f32 timer;      // 0x14
    f32 start_wait; // 0x18
    u16 active;     // 0x1c
    u16 disabled;   // 0x1e
    u8 pad20[0x4];
    char gizmo_name[16]; // 0x24
    u8 pad34[0x10];
    void *gizmo; // 0x44
    u8 pad48[0x8];
} PULSE;

struct level_sfx_pulse_prefix_s {
    // size 0x20
    PULSE *pulses;
    u16 pulse_count; // 0x4
    u8 pad06[0x1a];
};

void Pulses_Reset(LEVEL_SFX_PULSE *system) {
    i32 i;
    if (system == NULL) {
        return;
    }
    for (i = 0; i < system->pulse_count; ++i) {
        NuSpecialSetVisibility(&system->pulses[i].special, 0);
        system->pulses[i].disabled = 0;
        system->pulses[i].active = 0;
        system->pulses[i].timer = system->pulses[i].start_wait;
        if (system->pulses[i].gizmo_name[0] != '\0') {
            system->pulses[i].gizmo =
                ((GizmoFindByName_fn)GizmoFindByName)(WorldInfo_CurrentlyActive()->gizmo_sys, -1, system->pulses[i].gizmo_name);
        }
    }
}
