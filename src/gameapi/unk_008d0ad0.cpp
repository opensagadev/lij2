// from saga-pc legoapi/gizbuildit.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct DETONATOR_s;
struct GIZFORCEANIMDATA_s;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct techno_s;
struct zipup_s;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuhspecial_s;
struct WORLDINFO_s;
struct gameobject_s;
struct level_data_s;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

struct nuquat_s;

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

extern "C" void saga_fn_NuMtxToQuat(NUMTX *matrix, struct nuquat_s *out);
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;
struct gizobstacle_s;

typedef struct nuquat_s { // size 0x10
    f32 x;                // 0x0
    f32 y;                // 0x4
    f32 z;                // 0x8
    f32 w;                // 0xc
} NUQUAT;

extern "C" void saga_fn_NuQuatSlerp(NUQUAT *, NUQUAT *, NUQUAT *, f32);

void NuMtxToQuat(struct numtx_s *, struct nuquat_s *);
typedef void (*NuMtxToQuat_fn)(NUQUAT *quat, struct numtx_s *out);

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *, NUMTX *);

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
    }; // 0x0d4

    u8 padd8[0x6b0];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x714];
    PLAYERPACKET player; // 0x734
    u8 padebc[0xf98];
    f32 reflection_height; // 0x1e54
    u8 pad1e58[0x8b];
    u8 reflection_enabled; // 0x1ee3
    u8 pad1ee4[0x118];
    NUVEC start_position; // 0x1ffc
    u8 pad2008[0x124];
    f32 bounds_radius; // 0x212c
} GAMEOBJECT;

typedef struct gameanimset_s GAMEANIMSET;
typedef struct GIZBUILDITANIMDATA_s GIZBUILDITANIMDATA_s;

struct GIZBUILDITANIMDATA_s {
    // size 0xc8
    NUMTX start_mtx;
    NUMTX end_mtx;  // 0x40
    NUMTX draw_mtx; // 0x80
    u8 padc0[0x8];
};

typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {
    u8 pad00[0x4];
    nuhspecial_s special; // 0x4
    u8 pad10[0x14];

    /* The owning gizmo type's data for this object. */
    union { // size 0x4
        void *object_data;
        struct GIZFORCEANIMDATA_s *force_data;
        struct GIZBUILDITANIMDATA_s *buildit_data;
        struct TURRET_ANIM_DATA *turret_data;
    }; // 0x24
};

struct gameanimset_s {
    u8 pad00[0x1c];
};

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0x18];
    GAMEANIMSET *anim_set; // 0x34
    u8 pad38[0x68];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDIT;
struct PLAYERPACKET;

typedef struct WORLDINFO_s {
    u8 pad00[0x128];
    struct level_data_s *current_level; // 0x128
    u8 pad12c[0x5080];
} WORLDINFO;

extern WORLDINFO *WORLD;
struct gameanimobj_s;

struct gameanimset_s;

typedef struct GIZBUILDIT {
    u8 pad00[0x10];
    struct gameanimset_s *anim_set;      // 0x10
    struct gameanimobj_s **anim_objects; // 0x14
    struct GIZBUILDIT *linked_buildit;   // 0x18
    u8 pad1c[0xc];
    NUVEC start_position; // 0x28
    NUVEC position;       // 0x34
    f32 bounds_radius;    // 0x40
    f32 step_timer;       // 0x44
    f32 step_duration;    // 0x48
    u8 pad4c[0x4];
    f32 reflection_height; // 0x50
    u8 pad54[0x18];
    u8 anim_object_count;  // 0x6c
    u8 build_state;        // 0x6d
    u8 builders_active;    // 0x6e
    u8 built_object_count; // 0x6f
    u8 batch_size;         // 0x70
    u8 progress;           // 0x71
    u8 pad72[0xa];
} GIZBUILDIT;

extern "C" void GizDrawBuildItPiece(struct gameobject_s *, i32);
i32 MatrixReflection(NUMTX *, i32, f32, f32, NUMTX *);

typedef struct level_data_s {
    u8 pad00[0x62];
    i16 index; // 0x62
    u8 pad64[0x5c];
    f32 reflection_y; // 0xc0
    u8 padc4[0x6c];
} LEVELDATA;

extern "C" GAMEOBJECT *player;
void FUN_00644990(i32);
void FUN_006449c0(void);
extern "C" f32 NuTrigTable[32768];
#define NU_SIN_LUT(ang) NuTrigTable[(i32)(ang) >> 1 & 0x7fff]

extern "C" void GizDrawBuildItPiece(GAMEOBJECT *object, i32 draw_reflection) {
    GIZBUILDIT *buildit;
    PLAYERPACKET *player = &object->player;
    GAMEANIMOBJ *piece;
    GIZBUILDITANIMDATA_s *data;
    f32 progress;
    NUMTX matrix;
    NUMTX from;
    NUMTX to;
    NUMTX result;
    NUMTX reflected;
    NUQUAT from_rotation;
    NUQUAT to_rotation;
    NUQUAT rotation;
    NUVEC to_position;
    if (player->buildit == NULL || player->buildit->builders_active == 0 || player->buildit->build_state != 0 ||
        player->buildit->anim_object_count == 0) {
        return;
    }
    buildit = object->player.buildit;
    progress = 1.0f - buildit->step_timer / buildit->step_duration;
    piece = buildit->anim_objects[buildit->built_object_count];
    data = piece->buildit_data;
    matrix = data->start_mtx;
    if (progress > 0.0f) {
        from = matrix;
        from.m30 = from.m31 = from.m32 = 0.0f;
        to = data->end_mtx;
        to.m30 = to.m31 = to.m32 = 0.0f;
        saga_fn_NuMtxToQuat(&from, &from_rotation);
        saga_fn_NuMtxToQuat(&to, &to_rotation);
        saga_fn_NuQuatSlerp(&rotation, &from_rotation, &to_rotation, progress);
        ((NuMtxToQuat_fn)NuMtxToQuat)(&rotation, &result);
        to_position = data->end_mtx.translation;
        result.m30 = (to_position.x - matrix.m30) * progress + matrix.m30;
        result.m31 = (to_position.y - matrix.m31) * progress + matrix.m31 + NU_SIN_LUT(progress * 32768.0) * 0.1f;
        result.m32 = (to_position.z - matrix.m32) * progress + matrix.m32;
        matrix = result;
    }
    if (buildit->linked_buildit != NULL) {
        data->draw_mtx = matrix;
        return;
    }
    ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&piece->special, &matrix);
    if (draw_reflection != 0) {
        if (MatrixReflection(&matrix, object->reflection_enabled, object->reflection_height, WORLD->current_level->reflection_y,
                             &reflected) != 0) {
            FUN_00644990(0);
            ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&piece->special, &reflected);
            FUN_006449c0();
        }
    }
}
