// from lij1 legoapi/gizbuildit.cpp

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
struct DETONATOR_s;
struct GIZFORCEANIMDATA_s;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct bolt_s;
struct techno_s;
struct zipup_s;
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

extern "C" NUVEC g_unk010598cc;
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

typedef struct numtx_s {
    // size 0x40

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
struct WORLDINFO_s;
struct gizobstacle_s;
typedef struct GIZBUILDITANIMDATA_s GIZBUILDITANIMDATA_s;

struct GIZBUILDITANIMDATA_s {
    // size 0xc8
    NUMTX start_mtx;
    NUMTX end_mtx; // 0x40
    u8 pad80[0x48];
};

typedef struct GIZBUILDITSYS_s GIZBUILDITSYS_s;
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

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0xb0];
} GIZOBSTACLE;

struct GIZBUILDITSYS_s {
    // size 0x14
    struct GIZBUILDIT *buildits;
    u16 count; // 0x4
    u8 pad06[0xa];
    struct gameanimobj_s **anim_objects; // 0x10
};

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDIT;
struct PLAYERPACKET;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xe0];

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
    u8 pad68[0x18];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x83c];
    PLAYERPACKET player; // 0x8c8
    u8 pad12d0[0x2e0];
} GAMEOBJECT;

extern "C" void PushAway(NUVEC *, float, NUVEC *, NUVEC *, GAMEOBJECT *, GAMEOBJECT *, float, u32);
struct gameanimobj_s;
typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

typedef struct GIZBUILDIT {
    u8 pad00[0x14];
    struct gameanimobj_s **anim_objects; // 0x14
    u8 pad18[0x1c];
    NUVEC position; // 0x34
    u8 pad40[0x2c];
    u8 anim_object_count; // 0x6c
    u8 pad6d[0x2];
    u8 built_object_count; // 0x6f
    u8 pad70[0x2];
    u16 state_flags; // 0x72
    u8 pad74[0x6];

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
} GIZBUILDIT;

typedef struct WORLDINFO_s {
    u8 pad00[0x4784];
    struct GIZBUILDITSYS_s *giz_buildit_sys; // 0x4784
    u8 pad4788[0xba8];
} WORLDINFO;

extern "C" WORLDINFO *WORLD;
extern "C" void GizBuildItPushAwayFromEnd(GAMEOBJECT *);
extern "C" GAMEOBJECT *player;
extern "C" void NuSpecialGetBounds(nuhspecial_s *, NUVEC *, NUVEC *);
void NuSpecialGetRadius(nuhspecial_s *special, NUVEC *centre, f32 *radius);
extern "C" f32 NuFsqrt(f32 f);

extern "C" void GizBuildItPushAwayFromEnd(GAMEOBJECT *player) {
    GIZBUILDIT *buildit;
    GIZBUILDITANIMDATA_s *data;
    NUVEC centre;
    NUVEC end_position;
    NUVEC minimum;
    NUVEC maximum;
    NUVEC radius_centre;
    NUVEC player_position;
    NUVEC position;
    GAMEANIMOBJ *object;
    f32 radius;
    f32 radius_squared = -1.0e9f;
    f32 nearest_distance;
    f32 dx;
    f32 dz;
    f32 distance;
    i32 i;
    i32 j;
    i32 nearest = 0;
    if (WORLD->giz_buildit_sys == NULL) {
        return;
    }
    player_position = player->collision_position;
    buildit = WORLD->giz_buildit_sys->buildits;
    for (i = 0; i < WORLD->giz_buildit_sys->count; ++i, ++buildit) {
        centre = g_unk010598cc;
        if ((buildit->state_flags & 8) == 0 || (buildit->availability_flags & 2) == 0 || buildit->built_object_count <= 0) {
            continue;
        }
        end_position = buildit->position;
        minimum.x = 1.0e9f;
        minimum.z = 1.0e9f;
        maximum.x = -1.0e9f;
        maximum.z = -1.0e9f;
        if ((buildit->state_flags & 0x10) != 0) {
            nearest_distance = 1.0e9f;
            for (j = 0; j < buildit->built_object_count; ++j) {
                data = buildit->anim_objects[j]->buildit_data;
                position = data->end_mtx.translation;
                dx = position.x - player_position.x;
                dz = position.z - player_position.z;
                distance = dz * dz + dx * dx;
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    centre = position;
                    nearest = j;
                }
            }
            object = buildit->anim_objects[nearest];
            NuSpecialGetBounds(&object->special, &minimum, &maximum);
            NuSpecialGetRadius(&object->special, &radius_centre, &radius);
        } else {
            centre.y = end_position.y;
            for (j = 0; j < buildit->built_object_count; ++j) {
                data = buildit->anim_objects[j]->buildit_data;
                position = data->end_mtx.translation;
                centre.x += position.x;
                centre.z += position.z;
                dx = position.x - end_position.x;
                dz = position.z - end_position.z;
                if (!(maximum.x > dx)) {
                    maximum.x = dx;
                }
                if (!(maximum.z > dz)) {
                    maximum.z = dz;
                }
                if (!(minimum.x < dx)) {
                    minimum.x = dx;
                }
                if (!(minimum.z < dz)) {
                    minimum.z = dz;
                }
                distance = dx * dx + dz * dz;
                if (distance > radius_squared) {
                    radius_squared = distance;
                }
            }
            centre.x /= buildit->built_object_count;
            centre.z /= buildit->built_object_count;
            radius = NuFsqrt(radius_squared);
        }
        maximum.x += centre.x;
        maximum.y = centre.y + 0.01f;
        maximum.z += centre.z;
        minimum.x += centre.x;
        minimum.y = centre.y;
        minimum.z += centre.z;
        PushAway(&centre, radius, &minimum, &maximum, player, NULL, 1.0f, 0);
    }
}
