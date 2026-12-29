// from lij1 legoapi/grapples.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stdio.h>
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
struct DETONATOR_s;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct techno_s;
struct zipup_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xb4];
    f32 context_hover_target_y; // 0xb4
    u8 padb8[0x28];

    union { // size 0x4
        void *grapple;
        struct GRAPPLE_MOTION *grapple_motion;
        struct GIZBUILDIT *buildit;
        struct GIZMOBLOWUP *carried_blowup;
        struct GIZSPINNER_s *pushed_spinner;
        struct PART *force_throw_part;
        struct techno_s *techno;
        struct gizobstacle_s *push_obstacle;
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
    }; // 0x0e0

    u8 pade4[0x924];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x6e8];
    PLAYERPACKET player; // 0x750
    u8 pad1158[0x2e0];
} GAMEOBJECT;

struct gizobstacle_s;

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0xb0];
} GIZOBSTACLE;

typedef struct GRAPPLE_MOTION {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0x80];
    NUVEC hook_position; // 0x9c
    u8 pada8[0x160];
} GRAPPLE_MOTION;

extern "C" i32 Grapple_LookAtPos(GAMEOBJECT *object, NUVEC *position);
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 Grapple_LookAtPos(GAMEOBJECT *object, NUVEC *position) {
    position->x = object->player.grapple_motion->hook_position.x;
    position->y = object->player.grapple_motion->hook_position.y - object->player.context_hover_target_y;
    position->z = object->player.grapple_motion->hook_position.z;
    return 1;
}
