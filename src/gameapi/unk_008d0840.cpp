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

extern "C" NUVEC v000;

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
struct nuhspecial_s;
struct gameobject_s;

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

typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;
struct gizobstacle_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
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

void SetHeadTarget(struct HeadObj *, struct nuvec_s *, signed char, float, float, float);
typedef void (*SetHeadTarget_fn)(GAMEOBJECT *, NUVEC *, i8, f32, f32, f32);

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

extern "C" void GizGetBuildItPlayerPos(GAMEOBJECT *, NUVEC *, NUVEC *);
extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *, GAMEOBJECT *);
extern "C" GAMEOBJECT *player;
extern "C" f32 NuFsqrt(f32 f);

extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *buildit, GAMEOBJECT *player) {
    if (buildit->anim_object_count != 0) {
        i32 index = buildit->built_object_count;
        if (index >= buildit->anim_object_count) {
            index = buildit->anim_object_count - 1;
        }
        GIZBUILDITANIMDATA_s *data = buildit->anim_objects[index]->buildit_data;
        ((SetHeadTarget_fn)SetHeadTarget)(player, &data->start_mtx.translation, 0, 2.0f, 1.0f, 2.0f);
    }
}

extern "C" void GizGetBuildItPlayerPos(GAMEOBJECT *player, NUVEC *position, NUVEC *target) {
    GIZBUILDITANIMDATA_s *data;
    i32 count;
    i32 index;
    i32 batch_count;
    i32 end;
    NUVEC total;
    NUVEC *end_position;
    f32 dx;
    f32 dz;
    f32 inverse_distance;
    if (player->player.buildit == NULL || player->player.buildit->anim_set == NULL || player->player.buildit->anim_object_count == 0) {
        return;
    }
    count = player->player.buildit->anim_object_count;
    index = player->player.buildit->built_object_count;
    if (index >= count) {
        index = count - 1;
    }
    if (position != NULL) {
        index = (index / player->player.buildit->batch_size) * player->player.buildit->batch_size;
        batch_count = 0;
        end = index;
        while (batch_count < player->player.buildit->batch_size && end < count) {
            ++batch_count;
            ++end;
        }
        total = v000;
        for (; index < end; ++index) {
            data = player->player.buildit->anim_objects[index]->buildit_data;
            ((NuVecAdd_fn)NuVecAdd)(&total, &total, &data->start_mtx.translation);
        }
        if (batch_count > 1) {
            NuVecScale(position, &total, 1.0f / batch_count);
        } else {
            *position = total;
        }
        position->x = (player->player.buildit->start_position.x + position->x) * 0.5;
        position->z = (player->player.buildit->start_position.z + position->z) * 0.5;
        data = player->player.buildit->anim_objects[player->player.buildit->built_object_count]->buildit_data;
        end_position = &data->end_mtx.translation;
        dx = position->x - end_position->x;
        dz = position->z - end_position->z;
        inverse_distance = 1.0f / NuFsqrt(dx * dx + dz * dz);
        position->x += inverse_distance * dx * player->bounds_radius;
        position->z += inverse_distance * dz * player->bounds_radius;
    }
    if (target != NULL) {
        data = player->player.buildit->anim_objects[index]->buildit_data;
        *target = data->end_mtx.translation;
    }
}
