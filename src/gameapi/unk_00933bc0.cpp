// from saga-pc legoapi/gizspecial.cpp

#include "../nu2api/nucore/common.h"
#include <new>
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
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct NUVEC4 {
    u8 pad00[0x10];
} NUVEC4;

typedef struct numtx_s { // size 0x40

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
} NUMTX;

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct gizobstacle_s;
typedef struct gameanimset_s GAMEANIMSET;
typedef struct GIZSPECIAL_s GIZSPECIAL_s;
#define GAMEANIMSET_STATE_AT_START 0
#define GAMEANIMSET_STATE_AT_END 2
typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {
    u8 pad00[0x4];
    nuhspecial_s special; // 0x4
    u8 pad10[0x10];

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    u8 pad24[0x4];
};

struct gameanimset_s {
    u8 pad00[0x4];
    u8 object_count; // 0x4
    u8 pad05;

    union { // size 0x2
        u16 flags;

        struct {                    // size 0x2
            u16 playing : 1;        // 0x0a:0
            u16 stopped : 1;        // 0x0a:1
            u16 in_active_list : 1; // 0x0a:2
            u16 unused : 13;        // 0x0a:3
        };
    }; // 0x0a

    i32 state; // 0x8
    u8 pad0c[0x8];
    GAMEANIMOBJ *objects; // 0x14
};

#define GAMEANIMSET_IN_ACTIVE_LIST 0x4

typedef struct gizobstacle_s {
    u8 pad00[0x34];
    GAMEANIMSET *anim_set; // 0x34
    u8 pad38[0x68];
} GIZOBSTACLE;

struct GIZSPECIAL_s {
    u8 pad00[0x88];
    struct gameanimset_s *anim_set; // 0x88

    union { // size 0x1
        u8 flags;

        struct {                 // size 0x1
            u8 is_reversed : 1;  // 0x24:0
            u8 is_active : 1;    // 0x24:1
            u8 field_0x24_2 : 6; // 0x24:2
        };
    }; // 0x24

    u8 pad8d[0x3];
};

#define GIZSPECIAL_ACTIVE 0x2

void FUN_00912bd0(struct GameAnimSetIndy *);
typedef void (*FUN_00912bd0_fn)(GAMEANIMSET *set);

struct gameanimobj_s;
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

#define GIZSPECIAL_OUTPUT_AT_END 0
#define GIZSPECIAL_OUTPUT_NOT_AT_START 1

typedef struct level_script_process_s {
    u8 pad00[0xdc];
} LEVEL_SCRIPT_PROCESS;

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);

i32 GizSpecial_GetOutput(GIZMO *gizmo, i32 output, i32 include_inactive) {
    GIZSPECIAL_s *special;
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    special = (GIZSPECIAL_s *)gizmo->object;
    if (special->anim_set->object_count == 0 || !NuSpecialExistsFn(&special->anim_set->objects->special) ||
        ((special->flags & GIZSPECIAL_ACTIVE) == 0 && include_inactive == 0)) {
        return 0;
    }
    if ((special->anim_set->flags & GAMEANIMSET_IN_ACTIVE_LIST) == 0) {
        ((FUN_00912bd0_fn)FUN_00912bd0)(special->anim_set);
    }
    switch (output) {
        case GIZSPECIAL_OUTPUT_AT_END:
            return special->anim_set->state == GAMEANIMSET_STATE_AT_END;
        case GIZSPECIAL_OUTPUT_NOT_AT_START:
            return special->anim_set->state != GAMEANIMSET_STATE_AT_START;
    }
    return 0;
}
