// from lb1 gameapi/unk_005caa40.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numath_types.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZBUILDIT_s {
    char name[0x10];
    // 0x00
    void *parts;
    // 0x10
    void *p14;
    // 0x14
    void *p18;
    // 0x18
    nuvec_s v1c;
    // 0x1c
    nuvec_s start_position;
    // 0x28
    nuvec_s position;
    // 0x34
    f32 bounds_radius;
    u8 pad44[0x4c - 0x44];
    // 0x48
    f32 f4c;
    // 0x4c
    f32 f50;
    // 0x50
    f32 f54;
    // 0x54
    i16 s58;
    // 0x58
    u16 completion_score;
    // 0x5a
    i16 s5c;
    // 0x5c
    i16 s5e;
    // 0x5e
    nuvec_s v60;
    // 0x60
    f32 f6c;
    // 0x6c
    u8 anim_object_count;
    // 0x70
    u8 build_state;
    // 0x71, 2 = complete
    u8 b72;
    // 0x72
    u8 built_object_count;
    // 0x73
    u8 b74;
    // 0x74
    u8 b75;

    // 0x75

    union {
        struct {
            u8 b76_0 : 1;
            u8 turn_off_when_complete : 1; // 0x76 bit 1
        };

        u16 flags76; // 0x76
    };

    i16 s78;
    // 0x78
    i16 room_index;
    // 0x7a
    i16 s7c;
    // 0x7c
    u16 active : 1;
    // 0x7e
    u16 visible : 1;
    // 0x7e bit 1
    u16 b2 : 1;
    // 0x7e bit 2
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    // 0x7e bit 7, s7c needs resolving in PostLoad
    u16 b8 : 1;
    u16 b9 : 1;
    u8 pad80[0xd0 - 0x80];
    // 0x40
    f32 step_timer;
    // 0x44
    f32 step_duration; // 0x7e bit 9
} GIZBUILDIT;

GIZBUILDIT *FUN_005cae80(WORLDINFO_s *world);

extern WORLDINFO_s *WORLD;
extern "C" {
    void NuRndrStartReflectionRender(i32 value);
    void NuRndrEndReflectionRender(void);
}

f32 GizBuildItMul(GameObject_s *player);

struct nuvec_s;

struct Unk5cc900Obj {
    u8 pad00[0x1e - 0x0];
    u8 b16;
};

i32 FUN_008d2930(Unk5cc900Obj *obj) {
    if (obj->b16 != 0) {
        return 0;
    }
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    return FUN_005cae80(WORLD) != NULL;
}

// from lij1 legoapi/unk_00610bb0.cpp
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

typedef struct level_script_process_s {
    u8 pad00[0xdc];
} LEVEL_SCRIPT_PROCESS;

struct gizobstacle_s;
#define GIZBUILDIT_BUILD_BUILT 2

typedef struct gizobstacle_s {
    u8 pad00[0xcc];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDITLb1;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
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
        struct GIZBUILDITLb1 *buildit;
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
} GIZMOLb1;

typedef struct GIZBUILDITLb1 {
    u8 pad00[0x4e];

    union { // size 0x2
        u16 availability_flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x7a:0
            u16 visible : 1;         // 0x7a:1
            u16 flag_04 : 1;         // 0x7a:2
            u16 unknown_bits_3 : 4;  // 0x7a:3
            u16 flag_80 : 1;         // 0x7a:7
            u16 unknown_bit_8 : 1;   // 0x7a:8
            u16 reward_released : 1; // 0x7a:9
        } availability;
    }; // 0x7a

    u8 pad50[0xb0];
    u8 build_state; // 0x100
    u8 pad101[0x3];
} GIZBUILDITLb1;

// from saga-pc legoapi/gizbuildit.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
struct GIZFORCEANIMDATA_s;
struct numtx_sTcs;
extern NUVEC v000;
struct nuhspecial_sTcs;

typedef struct NUVEC4 {
    u8 pad00[0x10];
} NUVEC4;

typedef struct numtx_sTcs { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXTcs;

typedef struct nuhspecial_sTcs nuhspecial_sTcs;

struct nuhspecial_sTcs {
    u8 pad00[0x4];
    NUMTXTcs *special; // 0x4
    u8 pad08[0x4];
};

struct PART;
typedef void (*PART_ACTION)(struct PART *);
struct NUVEC4;
typedef i32 (*PART_DRAW)(struct PART *);
#define PART_FLAG_KEEP_OFF_SCREEN 0x10
#define PART_FLAG_ROTATE_RANDOMLY 0x80

typedef struct PART {
    u8 pad00[0x80];
    NUVEC velocity; // 0x80
    u8 pad8c[0x5c];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x4];
    f32 time_remaining; // 0x100
    u8 pad104[0x4];

    union { // size 0x4
        u32 flags;

        struct {                       // size 0x4
            u32 : 3;                   // 0x108:0
            u32 damage_characters : 1; // 0x108:3 (PART_FLAG_DAMAGE_CHARACTERS)
            u32 : 28;                  // 0x108:4
        };
    }; // 0x108

    u8 pad10c[0x3c];
    nuhspecial_sTcs special; // 0x148
    u8 pad154[0x64];
    PART_ACTION impact_fn; // 0x1b8
    u8 pad1bc[0xc];
    PART_ACTION stop_fn; // 0x1c8
    u8 pad1cc[0x4];
    PART_DRAW draw_fn; // 0x1d0
    u8 pad1d4[0x36];
    u8 flicker_flags; // 0x20a
    u8 pad20b[0x15];
} PART;

typedef struct ADDPART {
    // size 0xc8
    struct numtx_sTcs *matrix;
    u8 pad04[0x4];
    NUVEC *velocity; // 0x8
    u8 pad0c[0x8];
    f32 start_radius; // 0x14
    f32 end_radius;   // 0x18
    f32 gravity;      // 0x1c
    u8 pad20[0x4];
    struct nuhspecial_sTcs *special; // 0x24
    u8 pad28[0x4];
    u32 flags; // 0x2c
    u8 pad30[0xc];
    PART_ACTION impact_fn; // 0x3c
    u8 pad40[0xc];
    PART_ACTION stop_fn; // 0x4c
    u8 pad50[0x4];
    PART_DRAW draw_fn; // 0x54
    u8 pad58[0x34];
    f32 time_step; // 0x8c
    u8 pad90[0x34];
    u8 flicker_flags; // 0xc4
    u8 padc5[0x3];
} ADDPART;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct GIZBUILDITANIMDATA_s GIZBUILDITANIMDATA_s;

struct GIZBUILDITANIMDATA_s {
    u8 pad00[0x4c];
    NUMTXTcs end_mtx; // 0x4c
    u8 pad8c[0x48];
};

typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {
    // size 0x28
    GAMEANIMOBJ *next;
    nuhspecial_sTcs special; // 0x4
    u8 pad10[0x10];

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    /* The owning gizmo type's dataTcs for this object. */
    union { // size 0x4
        void *object_data;
        struct GIZFORCEANIMDATA_s *force_data;
        struct GIZBUILDITANIMDATA_s *buildit_data;
        struct TURRET_ANIM_DATA *turret_data;
    }; // 0x24
};

struct gameanimset_s {
    u8 pad00[0xa];

    union { // size 0x2
        u16 flags;

        struct {                    // size 0x2
            u16 playing : 1;        // 0x0a:0
            u16 stopped : 1;        // 0x0a:1
            u16 in_active_list : 1; // 0x0a:2
            u16 unused : 13;        // 0x0a:3
        };
    }; // 0x0a

    u8 pad0c[0xc];
    GAMEANIMOBJ *objects; // 0x18
};

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDITTcs;
typedef i32 (*qrand_fn_8d2970)(void);
struct gameanimobj_s;

struct gameanimset_s;

typedef struct GIZBUILDITTcs {
    u8 pad00[0xb0];
    struct gameanimset_s *anim_set; // 0xb0
    u8 padb4[0x68];
} GIZBUILDITTcs;

extern "C" void GizBuildIt_KillParts(struct GIZBUILDITTcs *);
extern "C" void GizBuildIt_KillParts(GIZBUILDITTcs *);
extern f32 FRAMETIME;
void PartImpact_Brick(struct PART_s *);
typedef void (*PartImpact_Brick_fn)(PART *);
void PartStop_Flickerer(struct PART_s *);
typedef void (*PartStop_Flickerer_fn)(PART *);
int PartDraw_Flickerer(struct PART_s *);
typedef i32 (*PartDraw_Flickerer_fn)(PART *);
struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART *(*FUN_00a830b0_fn)(ADDPART *);
extern struct MagicPartIndy g_unk00ed5a10;

extern "C" void GizBuildIt_KillParts(GIZBUILDITTcs *buildit) {
    NUVEC velocity;
    struct gameanimobj_s *object;
    if (buildit == NULL) {
        return;
    }
    velocity = v000;
    if (buildit->anim_set == NULL) {
        return;
    }
    object = buildit->anim_set->objects;
    while (object != NULL) {
        struct PART *part;
        ADDPART params = (*(ADDPART *)&g_unk00ed5a10);
        NUMTXTcs matrix;
        GIZBUILDITANIMDATA_s *dataTcs = object->buildit_data;
        matrix = dataTcs->end_mtx;
        params.matrix = &matrix;
        params.velocity = &velocity;
        params.special = &object->special;
        params.start_radius = 0.2f;
        params.end_radius = 0.2f;
        params.gravity = -4.0f;
        params.flags = PART_FLAG_KEEP_OFF_SCREEN | PART_FLAG_ROTATE_RANDOMLY;
        params.flicker_flags = 1;
        params.stop_fn = ((PartStop_Flickerer_fn)PartStop_Flickerer);
        params.draw_fn = ((PartDraw_Flickerer_fn)PartDraw_Flickerer);
        params.impact_fn = ((PartImpact_Brick_fn)PartImpact_Brick);
        params.time_step = FRAMETIME;
        part = ((FUN_00a830b0_fn)FUN_00a830b0)(&params);
        if (part != NULL) {
            part->time_remaining = ((qrand_fn_8d2970)qrand)() * 1.5259021893143654e-05 * 2.0 + 7.0;
        }
        object = object->next;
    }
}

extern "C" i32 GizmoBuildit_GetOutput(GIZMOLb1 *gizmo, i32 output_index, i32 force_read) {
    GIZBUILDITLb1 *buildit = gizmo->buildit;
    if (((buildit->availability.visible && buildit->availability.active) || force_read != 0) &&
        buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
        return 1;
    }
    return 0;
}

void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GameObject_s *player) {
    buildit->step_duration = 0.3f;
    if (player != NULL) {
        buildit->step_duration /= GizBuildItMul(player);
    }
    buildit->step_timer = buildit->step_duration;
}
