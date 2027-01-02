// from lij1 gameapi/apiobject_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct nufpar_s;
struct nufpar_s;
extern "C" f32 FUN_007aa990(f32 f);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
float NuRandFloat(void);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
struct nuvec_s;

struct CHARACTERANIM_s {
    char *name; // 0x0
    u32 flags;  // 0x4
    u8 pad08[0x20];
};

struct CHARACTERDATA {
    i32 name_id;                 // 0x0
    u32 model_flags;             // 0x4
    char *dir;                   // 0x8
    char *name;                  // 0xc
    CHARACTERANIM_s *animations; // 0x10
    i16 animation_count;         // 0x14
    i16 icon_model;              // 0x16
    void *move_fn;               // 0x18
    void *animate_fn;            // 0x1c
    u8 pad20[0x4];
    void *post_animate_fn;    // 0x24
    void *game_character;     // 0x28
    void *effects;            // 0x2c
    f32 scaled_radius;        // 0x30
    f32 collision_radius;     // 0x34
    f32 bottom;               // 0x38
    f32 top;                  // 0x3c
    f32 model_scale;          // 0x40
    u32 ai_path_capabilities; // 0x44
    u32 extra_flags;          // 0x48
};

struct APICHARACTERSYS_s {
    u8 pad00[0x8];
    i32 model_id_capacity; // 0x8
    u8 pad0c[0x18];
    void *animations; // 0x24
    u8 pad28[0x10];
};

extern struct APICHARSYS_s *apicharsys;

struct GameObject_s {
    u8 pad00[0x48];
    u32 flags1f8; // 0x48

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad50[0xc];
    nuvec_s position; // 0x5c
    u8 pad68[0x1f70];
    nuvec_s velocity;          // 0x1fd8
    nuvec_s previous_velocity; // 0x1fe4
    u8 pad1ff0[0x18];
    nuvec_s v98;       // 0x2008
    f32 scaled_radius; // 0x2014
    u8 pad2018[0x4];
    f32 collision_radius; // 0x201c
    u8 pad2020[0x120];
    u64 collide_with; // 0x2140
    u8 pad2148[0x4];
    f32 radius; // 0x214c
    u8 pad2150[0x8];
    u64 collide_mask; // 0x2158
    u8 pad2160[0x270];

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1; // 0x480 bit 18
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1; // Action_SetSide clears it on a side change
        };
    };

    u8 pad23d4[0x560];

    union {
        u32 flags9e4; // 0x9e4

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9e4 bit 7, ObjOpponentStillThere
        };
    };

    u8 pad2938[0xa24];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 26;
            u32 portal_enabled : 1;     // 0x140c bit 26, PortalGameObject
            u32 portal_update_room : 1; // 0x140c bit 27, PortalGameObject
        };

        struct {
            u32 flags140c_lo : 24;
            u32 respawnable : 1;       // 0x140c bit 24
            u32 respawn_at_origin : 1; // 0x140c bit 25
        };

        struct {
            u32 : 21;
            u32 predictive_aim : 1; // 0x140c bit 21, EngageBlowup "predictive"
        };

        struct {
            u32 : 29;
            u32 catch_up_forbidden : 1; // 0x140c bit 29
        };

        struct {
            u32 : 30;
            u32 cannot_drop_in : 1; // 0x140c bit 30
        };

        struct {
            u32 : 8;
            u32 keep_weapon_out : 1; // 0x140c bit 8
        };

        struct {
            u32 : 13;
            u32 can_attack : 1; // 0x140c bit 13
        };
    };

    union {
        u32 flags1410; // 0x1410

        struct {
            u32 flags1410_lo : 15;
            u32 doomed_take_damage : 1; // 0x1410 bit 15
            u32 flags1410_hi : 16;
        };

        struct {
            u32 : 9;
            u32 dont_set_stopped : 1; // 0x1410 bit 9
        };

        struct {
            u32 : 28;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 : 25;
            u32 b1410_25 : 1; // 0x1410 bit 25, ResetPlayerAI clears it
        };

        struct {
            u32 : 8;
            u32 dont_move : 1; // 0x1410 bit 8
        };

        struct {
            u32 : 16;
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 9;
            u32 invulnerable : 1; // 0x1410 bit 26
        };
    };

    union {
        u32 flags1414; // 0x1414

        struct {
            u32 flags1414_lo : 25;
            u32 item_ignore_los : 1; // 0x1414 bit 25
        };

        struct {
            u32 : 15;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
        };

        struct {
            u32 : 13;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
        };

        struct {
            u32 : 10;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
        };

        struct {
            u32 : 27;
            u32 no_idle_speed : 1; // 0x1414 bit 27
        };

        struct {
            u32 : 8;
            u32 no_time_based_update : 1; // 0x1414 bit 8
        };

        struct {
            u32 : 4;
            u32 can_be_carried : 1; // 0x1414 bit 4
        };

        struct {
            u32 : 26;
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
        };

        struct {
            u32 : 16;
            u32 use_one_at_once : 1; // 0x1414 bit 16
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 flags1418_lo : 13;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
        };

        struct {
            u32 : 22;
            u32 whip_disabled : 1; // 0x1418 bit 22
        };

        struct {
            u32 : 8;
            u32 ignore_phobia : 1; // 0x1418 bit 8
        };

        struct {
            u32 : 7;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
        };

        struct {
            u32 : 10;
            u32 deflect_bolts : 1; // 0x1418 bit 10
        };

        struct {
            u32 : 3;
            u32 process_when_deactivated : 1; // 0x1418 bit 3
        };

        struct {
            u32 : 17;
            u32 woozy : 1; // 0x1418 bit 17
        };

        struct {
            u32 : 9;
            u32 can_be_targetted_by_cable : 1; // 0x1418 bit 9
        };
    };

    u8 pad336c[0x22c];
};

extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags);
static f32 FUN_007aa950(f32 a, f32 b);

i32 QuickNewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags, f32 max_distance, f32 step) {
    f32 distance;
    i32 hit;
    NUVEC direction;
    NUVEC travelled;
    NUVEC current;
    NUVEC segment;
    if (step > 0.0f) {
        distance = movement->x * movement->x + movement->y * movement->y + movement->z * movement->z;
        if (distance > max_distance * max_distance) {
            return 0;
        }
        if (distance < step * step) {
            return NewRayCastScaleYMask(position, movement, radius, scan_flags);
        }
        distance = FUN_007aa990(distance);
        NuVecScale(&direction, movement, FUN_007aa950(1.0f, distance));
        travelled.z = travelled.y = travelled.x = 0.0f;
        current = *position;
        while (distance > 0.0f) {
            if (distance >= step) {
                NuVecScale(&segment, &direction, step);
                distance -= step;
            } else {
                NuVecScale(&segment, &direction, distance);
                distance = 0.0f;
            }
            hit = NewRayCastScaleYMask(&current, &segment, radius, scan_flags);
            if (hit != 0) {
                NuVecAdd(movement, &travelled, &segment);
                return hit;
            }
            NuVecAdd(&current, &current, &segment);
            NuVecAdd(&travelled, &travelled, &segment);
        }
        return 0;
    } else {
        return NewRayCastScaleYMask(position, movement, radius, scan_flags);
    }
}

extern f32 MINFORCEAPART;
extern f32 MAXFORCEAPART;
#define U64_PAIR(x) (x)
static f32 FUN_007aada0(i32 angle);

struct Unk58ce30Obj {
    u8 pad00[0x1fc];
    u32 bit0 : 1; // 0x1fc
    u32 bit1 : 1; // 0x1fc
    u8 pad200[0x1dd8];
    f32 f68; // 0x1fd8
    u8 pad1fdc[0x4];
    f32 f70; // 0x1fe0
    u8 pad1fe4[0x168];
    f32 f200; // 0x214c
    u8 pad2150[0x4];
    f32 f208; // 0x2154
};

// from saga-pc gameapi/apiobject.c
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <float.h>
typedef struct AIACTION AIACTION;
typedef struct AIAREA AIAREA;
typedef struct AIGROUP AIGROUP;
typedef struct AILOCATOR AILOCATOR;
typedef struct AILOCATORSET AILOCATORSET;
typedef struct AIPATH AIPATH;
typedef struct AIPATHCNX AIPATHCNX;
typedef struct AIPATHNODE AIPATHNODE;
typedef struct AIREFSCRIPT AIREFSCRIPT;
typedef struct AISCRIPT AISCRIPT;
typedef struct AISTATE AISTATE;
typedef struct AISYS AISYS;
typedef struct AITRIGGERSET_s AITRIGGERSET_s;
typedef struct CABLE_s CABLE_s;
typedef struct CHARACTERANIM_CONFIG CHARACTERANIM_CONFIG;
typedef struct CHARACTER_EFFECT_CONFIG CHARACTER_EFFECT_CONFIG;
typedef struct CHARACTER_MODEL_LAYERS CHARACTER_MODEL_LAYERS;
typedef struct DETONATOR_s DETONATOR_s;
typedef struct GAMEPAD GAMEPAD;
struct GIZBUILDIT;
typedef struct GIZBUILDITANIMDATA_s GIZBUILDITANIMDATA_s;
typedef struct GIZFORCEANIMDATA_s GIZFORCEANIMDATA_s;
typedef struct GIZMOBLOWUP GIZMOBLOWUP;
typedef struct GIZSPINNER_s GIZSPINNER_s;
typedef struct nugscn_instance_bounds_s NUGSCN_INSTANCE_BOUNDS;
typedef union nuplane_s NUPLANE;
struct NUPORTAL;
struct NUPORTALSPHERE;
typedef struct NUPORTAL_FRUSTUM NUPORTAL_FRUSTUM;
typedef struct PART PART;
typedef struct pc_display_clip_object_s PC_DISPLAY_CLIP_OBJECT;
typedef struct PC_MATERIAL_ANIM_SET PC_MATERIAL_ANIM_SET;
typedef struct PLAYERCHARACTERCONFIG PLAYERCHARACTERCONFIG;
typedef struct RTL_LIGHT RTL_LIGHT;
struct SIGNAL_s;
struct SUIT_INITIALIZER_RECORD;
typedef struct TORPEDOPACKET TORPEDOPACKET;
struct TUBE;
typedef struct vehicle_weapon_item_s VEHICLE_WEAPON_ITEM;
struct ai_helper_slot_s;
struct climb_slot_s;
typedef struct gizforce_s gizforce_s;
struct guideline_record_s;
struct techno_s;
struct zipup_s;
struct numtx_s;
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);

typedef struct OBJECT_LIGHT_STATE_GAME {
    NUVEC ambient;
    NUVEC intensity[3];
    NUVEC direction[3];
} OBJECT_LIGHT_STATE_GAME;

typedef struct AIPATHINFO {       // size 0x18
    struct AIPATH *path;          // 0x00
    struct AIPATHCNX *connection; // 0x04
    u8 direction;                 // 0x08
    u8 path_index;                // 0x09
    u16 game_flags;               // 0x0a
    u16 next_check;               // 0x0c

    union { // size 0x2

        struct {        // size 0x2
            u8 flags;   // 0x0e
            u8 padding; // 0x0f
        };

        struct {                   // size 0x2
            u16 on_path : 1;       // 0x0e:0
            u16 was_on_path : 1;   // 0x0e:1
            u16 route_checked : 1; // 0x0e:2
            u16 narrow_path : 1;   // 0x0e:3
        };

        u16 flags_word;
    }; // 0x0e

    f32 distance; // 0x10
    f32 width;    // 0x14
} AIPATHINFO;

typedef struct nulistlnk_s {  // size 0x8
    struct nulistlnk_s *next; // 0x0
    struct nulistlnk_s *prev; // 0x4
} NULISTLNK;

typedef struct nulisthdr_s { // size 0x8
    NULISTLNK *head;         // 0x0
    NULISTLNK *tail;         // 0x4
} NULISTHDR;

typedef struct AISCRIPTPROCESS AISCRIPTPROCESS;

typedef struct AISCRIPTPROCESSSTACK { // size 0x14
    f32 complex_params[4];            // 0x00
    u8 is_first_time_state;           // 0x10
    u8 force_complex_eval;            // 0x11
    u8 unknown_12[2];                 // 0x12
} AISCRIPTPROCESSSTACK;

struct AISCRIPTPROCESS {                 // size 0xc8
    AISCRIPT *base_script;               // 0x00
    AISCRIPT *script;                    // 0x04
    AISTATE *state;                      // 0x08
    AIACTION *action_node;               // 0x0c
    AISTATE *next_state;                 // 0x10
    f32 params[4];                       // 0x14
    f32 script_timer;                    // 0x24
    AISCRIPTPROCESSSTACK param_stack[2]; // 0x28

    union { // size 0x4
        u32 flags;

        struct {                 // size 0x4
            u32 new_action : 1;  // 0x50:0
            u32 inactive : 1;    // 0x50:1
            u32 flags_high : 30; // 0x50:2
        };
    }; // 0x50

    AIREFSCRIPT *active_refs[4];      // 0x54
    i32 active_ref_count;             // 0x64
    u8 action_data_1;                 // 0x68
    u8 action_data_2;                 // 0x69
    u16 action_data_6;                // 0x6a
    void *action_data_3;              // 0x6c
    f32 action_data_4;                // 0x70
    f32 action_data_5;                // 0x74
    NUVEC action_pos;                 // 0x78
    AIPATHINFO path_info;             // 0x84
    f32 action_timer;                 // 0x9c
    struct AIAREA *trigger_area;      // 0xa0
    struct AILOCATOR *locator;        // 0xa4
    struct AILOCATORSET *locator_set; // 0xa8

    struct nugspline_s *myspline; // 0xac

    u8 creature_set;           // 0xb0
    u8 unknown_b1;             // 0xb1
    u16 blocked_message_count; // 0xb2
    u8 interrupt_priority;     // 0xb4
    u8 interrupt_id;           // 0xb5
    u16 action_data_7;         // 0xb6
    f32 interrupt_timer;       // 0xb8
    AISTATE *interrupt_state;  // 0xbc
    AISTATE *return_to_state;  // 0xc0
    void *local_messages;      // 0xc4
};

struct AIPACKET;
struct APIOBJECT;
struct gameobject_s;
extern "C" f32 alert_timer;

typedef struct NUVEC4 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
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

struct nuhspecial_s {                            // size 0xc
    struct NUGSCN_s *scene;                      // 0x0
    NUMTX *special;                              // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

struct AISCRIPTPROCESS;
struct NUGSCN_s;
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);

typedef struct animpacket_s {   // size 0x44
    f32 current_time;           // 0x00
    f32 previous_time;          // 0x04
    f32 blend_elapsed;          // 0x08
    f32 blend_duration;         // 0x0c
    f32 blend_source_time;      // 0x10
    f32 blend_target_time;      // 0x14
    u32 unknown_18[6];          // 0x18
    u8 flags;                   // 0x30
    u8 blending;                // 0x31
    i16 blend_source_animation; // 0x32
    i16 blend_target_animation; // 0x34
    i16 animation_index;        // 0x36
    i16 previous_animation;     // 0x38
    i16 requested_animation;    // 0x3a
    u8 reversed_3c;             // 0x3c
    u8 reversed_3d;             // 0x3d
    u8 reversed_3e;             // 0x3e
    u8 unknown_3f;              // 0x3f
    u8 unknown_40;              // 0x40
    u8 unknown_41;              // 0x41
    i16 overlay_animation;      // 0x42
} ANIMPACKET;

typedef struct minianimpacket_s { // size 0x24
    f32 current_time;             // 0x00
    f32 previous_time;            // 0x04
    f32 blend_elapsed;            // 0x08
    f32 blend_duration;           // 0x0c
    f32 blend_source_time;        // 0x10
    f32 blend_target_time;        // 0x14
    u8 flags;                     // 0x18
    u8 blending;                  // 0x19
    i16 blend_source_animation;   // 0x1a
    i16 blend_target_animation;   // 0x1c
    i16 animation_index;          // 0x1e
    i16 previous_animation;       // 0x20
    i16 requested_animation;      // 0x22
} MINIANIMPACKET;

struct numtl_s;

typedef struct RTL_DATA {                    // size 0x144
    struct RTL_LIGHT *directional_lights[3]; // 0x000
    f32 directional_strengths[3];            // 0x00c
    struct RTL_LIGHT *ambient_lights[3];     // 0x018
    f32 ambient_strengths[3];                // 0x024
    struct RTL_LIGHT *anti_lights[3];        // 0x030
    f32 anti_strengths[3];                   // 0x03c
    i32 anti_light_count;                    // 0x048
    struct RTL_LIGHT *cached_light;          // 0x04c
    NUVEC shadow_direction;                  // 0x050
    f32 cached_value;                        // 0x05c
    NUVEC previous_shadow_direction;         // 0x060
    f32 previous_shadow_value;               // 0x06c
    f32 shadow_blend;                        // 0x070
    u16 cached_light_uid;                    // 0x074
    u16 unknown_76;                          // 0x076
    NUVEC intensity_vectors[3];              // 0x078
    NUVEC direction[3];                      // 0x09c
    NUVEC ambient;                           // 0x0c0
    u32 unknown_cc[0x15];                    // 0x0cc
    f32 light_scale;                         // 0x120
    NUVEC blended_shadow_direction;          // 0x124
    f32 blended_shadow_value;                // 0x130
    NUVEC specular_direction;                // 0x134
    f32 specular_value;                      // 0x140
} RTL_DATA;

struct RTL_DATA;
struct NUVEC4;
struct nugspline_s;

typedef struct SPLINEPOS_s {    // size 0x20
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06

    union { // size 0x1
        u8 reached_end;
        u8 finished;
    }; // 0x07

    union { // size 0x4
        f32 segment_distance;
        f32 distance;
    }; // 0x08

    f32 segment_length; // 0x0c
    NUVEC position;     // 0x10

    union { // size 0x4
        f32 along;
        f32 normalized_position;
    }; // 0x1c
} SPLINEPOS;

struct bolt_s;
struct gizobstacle_s;

typedef struct sockrot_s { // size 0x4
    u16 x;                 // 0x0
    u16 y;                 // 0x2
} SOCKROT;

typedef struct sockposition_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20

    union { // size 0x4
        SOCKROT midpoint_rotation;

        struct {                // size 0x4
            u16 midpoint_pitch; // 0x24
            u16 heading;        // 0x26
        };
    }; // 0x24

    i16 next_segment;        // 0x28
    i8 candidate_count;      // 0x2a
    u8 flags;                // 0x2b
    f32 distance;            // 0x2c
    f32 normalized_distance; // 0x30
    u32 candidate_mask;      // 0x34
} SOCKPOSITION;

typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
    NUVEC position;                          // 0x00
    u16 x_rotation;                          // 0x0c
    u16 z_rotation;                          // 0x0e
    f32 opacity;                             // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

struct BOLTTYPE_s;
typedef struct gameanimsys_s GAMEANIMSYS;
typedef struct gameanimset_s GAMEANIMSET;

typedef struct nuinstanim_s { // size 0x60
    NUMTX matrix;             // 0x00
    f32 tfactor;              // 0x40
    f32 first_frame;          // 0x44
    f32 interval;             // 0x48
    f32 ltime;                // 0x4c

    union { // size 0x4
        u32 flags;

        struct {               // size 0x4
            u32 playing : 1;   // 0x50:0
            u32 backwards : 1; // 0x50:1
            u32 waiting : 1;   // 0x50:2
            u32 repeating : 1; // 0x50:3
            u32 oscillate : 1; // 0x50:4
            u32 unused : 27;   // 0x50:5
        };
    }; // 0x50

    f32 fparam1;         // 0x54
    f32 prev_eval_time;  // 0x58
    u16 animation_index; // 0x5c
    u16 instance_index;  // 0x5e
} NUINSTANIM;

typedef struct gameanimobjpool_s GAMEANIMOBJPOOL;
typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {              // size 0x28
    GAMEANIMOBJ *next;              // 0x00
    nuhspecial_s special;           // 0x04
    NUINSTANIM *instance_animation; // 0x10
    void *animation;                // 0x14
    f32 start_frame;                // 0x18
    f32 end_frame;                  // 0x1c

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    /* The owning gizmo type's data for this object. */
    union { // size 0x4
        void *object_data;
        struct GIZFORCEANIMDATA_s *force_data;
        struct GIZBUILDITANIMDATA_s *buildit_data;
        struct TURRET_ANIM_DATA *turret_data;
    }; // 0x24
};

struct gameanimobjpool_s {     // size 0x14
    u16 object_data_size;      // 0x00
    u16 active_count;          // 0x02
    u16 capacity;              // 0x04
    u16 unknown_06;            // 0x06
    GAMEANIMOBJ *objects;      // 0x08
    GAMEANIMOBJ *free_objects; // 0x0c
    void *object_data;         // 0x10
};

struct gameanimset_s {        // size 0x1c
    NULISTLNK links;          // 0x00
    u8 object_count;          // 0x08
    u8 animated_object_count; // 0x09

    union { // size 0x2
        u16 flags;

        struct {                    // size 0x2
            u16 playing : 1;        // 0x0a:0
            u16 stopped : 1;        // 0x0a:1
            u16 in_active_list : 1; // 0x0a:2
            u16 unused : 13;        // 0x0a:3
        };
    }; // 0x0a

    i32 state;                    // 0x0c
    GAMEANIMOBJPOOL *object_pool; // 0x10
    GAMEANIMSYS *system;          // 0x14
    GAMEANIMOBJ *objects;         // 0x18
};

struct gameanimsys_s {     // size 0x10
    NULISTHDR active_sets; // 0x0
    i32 set_count;         // 0x8
    GAMEANIMSET **sets;    // 0xc
};

typedef struct gizobstacle_s {              // size 0xa0
    char name[16];                          // 0x00
    NUVEC position;                         // 0x10
    NUVEC secondary_position;               // 0x1c
    NUVEC evaluated_position;               // 0x28
    GAMEANIMSET *anim_set;                  // 0x34
    struct gameobject_s *triggering_object; // 0x38
    f32 auto_return_delay;                  // 0x3c
    f32 auto_return_timer;                  // 0x40
    f32 trigger_radius;                     // 0x44
    f32 animation_speed;                    // 0x48
    f32 forward_speed_factor;               // 0x4c
    f32 backward_speed_factor;              // 0x50
    f32 reflection_alpha;                   // 0x54
    f32 evaluated_radius;                   // 0x58
    NUVEC trigger_box_half_extents;         // 0x5c
    u32 config_flags;                       // 0x68
    u32 exclude_flags;                      // 0x6c
    NUVEC pickup_offset;                    // 0x70
    f32 pickup_scatter_height;              // 0x7c
    i16 pickup_direction_x;                 // 0x80
    i16 pickup_direction_y;                 // 0x82
    i16 trigger_box_yaw;                    // 0x84
    i16 room_id;                            // 0x86
    i16 blowup_type;                        // 0x88

    union { // size 0x2
        i16 pickup_count;
        u16 completion_score;
    }; // 0x8a

    i16 start_sfx_id;  // 0x8c
    i16 stop_sfx_id;   // 0x8e
    u8 playback_state; // 0x90
    u8 mode;           // 0x91
    u8 trigger_mode;   // 0x92
    u8 unknown_093;    // 0x93

    union { // size 0x4
        u32 progress_flags;

        struct {              // size 0x4
            u32 active : 1;   // 0x94:0
            u32 visible : 1;  // 0x94:1
            u32 unknown : 30; // 0x94:2
        } progress_bits;
    }; // 0x94

    i32 proximity_output; // 0x98

    union { // size 0x4
        u32 runtime_flags;

        struct {                         // size 0x4
            u32 pickups_spawned : 1;     // 0x9c:0
            u32 pending_blowup_type : 1; // 0x9c:1
            u32 ai_active : 1;           // 0x9c:2
            u32 blocked : 1;             // 0x9c:3
            u32 has_platform : 1;        // 0x9c:4
            u32 anim_object_bit_1 : 1;   // 0x9c:5
            u32 trigger_latched : 1;     // 0x9c:6
            u32 destroyed : 1;           // 0x9c:7
            u32 unknown : 24;            // 0x9c:8
        } runtime_bits;
    }; // 0x9c
} GIZOBSTACLE;

typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

typedef struct weapon_ammo_s { // size 0x8
    VEHICLE_WEAPON_ITEM *type; // 0x0
    u8 ammo;                   // 0x4
    u8 reserve_ammo;           // 0x5
} WEAPON_AMMO;

struct nudisplay_list_s;
struct nurndrlibstate_s;

typedef struct nudisplaylistitem_s { // size 0x10
    u8 type;                         // 0x0
    u8 id;                           // 0x1
    u8 unknown_02[2];                // 0x2
    void *next;                      // 0x4
    u32 data[2];                     // 0x8
} NUDISPLAYLISTITEM;

typedef struct nudisplaylist_s {         // size 0x44
    struct nudisplay_list_s *scene;      // 0x00
    i32 material_id;                     // 0x04
    struct nurndrlibstate_s *state;      // 0x08
    NUDISPLAYLISTITEM *mtl_item;         // 0x0c
    NUDISPLAYLISTITEM *first;            // 0x10
    NUDISPLAYLISTITEM *mtl_last;         // 0x14
    NUDISPLAYLISTITEM *dynamic_geometry; // 0x18
    u32 texture_slots;                   // 0x1c
    u32 bitfield;                        // 0x20
    NUDISPLAYLISTITEM *items;            // 0x24
    NUDISPLAYLISTITEM *scene_first[2];   // 0x28
    NUDISPLAYLISTITEM *scene_next;       // 0x30
    i32 scene_buffer;                    // 0x34
    i32 scene_item_count;                // 0x38
    u8 unknown_003c[8];                  // 0x3c
} NUDISPLAYLIST;

typedef struct nusortpri_s {      // size 0x24
    i32 sort_pri;                 // 0x00
    NUDISPLAYLISTITEM *items;     // 0x04
    struct nusortpri_s *sys_next; // 0x08
    u8 opaque_0c_10[0x4];         // 0x0c
    struct nusortpri_s *self;     // 0x10
    u32 flags;                    // 0x14
    u32 sort_flags;               // 0x18

    struct nudisplay_list_s *display_scene; // 0x1c

    u16 nmtls;     // 0x20
    u16 mtl_first; // 0x22
} NUSORTPRI;

struct NUGSCNROOM_s;
struct nuinstance_s;
struct nuspecial_legacy_s;
struct nutexdim_s;

typedef struct nuvisibilityresult_s {                   // size 0x2c
    i32 instance_count;                                 // 0x00
    struct nuvisioctree_s *octree;                      // 0x04
    struct NUGSCN_s *source_scene;                      // 0x08
    struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
    u32 unknown_10;                                     // 0x10
    struct visibility_instance_tree_s *instance_tree;   // 0x14
    void *portal_marker;                                // 0x18
    u8 *portal_bits;                                    // 0x1c
    u8 *clip_results;                                   // 0x20
    u8 *instance_tree_bits;                             // 0x24
    u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

typedef struct NUPORTALINFO {                   // size 0x80
    i32 max_portals;                            // 0x00
    struct NUPORTAL *portals;                   // 0x04
    i32 num_rooms;                              // 0x08
    struct NUGSCNROOM_s *rooms;                 // 0x0c
    u32 unknown_10[8];                          // 0x10
    struct NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x30
    i32 num_portal_frusta;                      // 0x70
    i32 camera_room;                            // 0x74
    i32 portal_depth;                           // 0x78
    u32 unknown_7c;                             // 0x7c
} NUPORTALINFO;

typedef struct NUGSCN_s {                                      // size 0x20c
    i32 *texture_ids;                                          // 0x000
    i32 texture_count;                                         // 0x004
    struct nutexdim_s **textures;                              // 0x008
    struct numtl_s **materials;                                // 0x00c
    i32 material_count;                                        // 0x010
    i32 num_objects;                                           // 0x014
    struct nugobj_s **objects;                                 // 0x018
    i32 num_instances;                                         // 0x01c
    struct nuinstance_s *instances;                            // 0x020
    i32 special_count;                                         // 0x024
    struct nuspecial_legacy_s *specials;                       // 0x028
    u32 unknown_002c;                                          // 0x02c
    i32 spline_count;                                          // 0x030
    struct nugspline_s *splines;                               // 0x034
    u32 unknown_0038[2];                                       // 0x038
    struct NUGSCN_s **additional_scenes;                       // 0x040
    i32 frame_reset_marker;                                    // 0x044
    i16 num_instance_animations;                               // 0x048
    i16 num_instance_animation_data;                           // 0x04a
    struct nuinstanim_s *instance_animations;                  // 0x04c
    struct numtx_s *instance_animation_matrices;               // 0x050
    void **instance_animation_data;                            // 0x054
    i32 num_instance_ids;                                      // 0x058
    void *instance_ids;                                        // 0x05c
    i32 num_texture_anims;                                     // 0x060
    struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
    u16 *texture_anim_ids;                                     // 0x068
    NUPORTALINFO portal_info;                                  // 0x06c
    u32 unknown_ec;                                            // 0x0ec
    i32 sphere_count;                                          // 0x0f0
    i32 portal_instance_count;                                 // 0x0f4
    struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
    NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
    u32 unknown_100[4];                                        // 0x100
    struct nudisplay_list_s *display_list;                     // 0x110
    u32 unknown_0114[3];                                       // 0x114
    NUVISIBILITYRESULT visibility;                             // 0x120
    u32 unknown_014c[3];                                       // 0x14c
    i32 shader_texture_animation_enabled;                      // 0x158
    u32 unknown_015c[3];                                       // 0x15c
    i32 character_version_selector;                            // 0x168
    u32 unknown_016c[0x19];                                    // 0x16c
    struct SCENE_FIXUP_NATIVE *native_scene;                   // 0x1d0

    struct {                                       // size 0xc
        u8 *data;                                  // 0x1d4
        u32 size;                                  // 0x1d8
        u32 unknown_08;                            // 0x1dc
    } ingest;                                      // 0x1d4
    struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
    u32 unknown_01e4[4];                           // 0x1e4
    u32 legacy_format;                             // 0x1f4
    u32 unknown_01f8[5];                           // 0x1f8
} NUGSCN;

struct nudisplaylist_s;
struct PC_TEXTURE_RESOURCE;

typedef struct numtluvanim_s { // size 0x14
    u8 u_mode;                 // 0x00
    u8 v_mode;                 // 0x01
    u8 reserved02[2];          // 0x02
    f32 u_amplitude;           // 0x04
    f32 v_amplitude;           // 0x08
    f32 u_frequency;           // 0x0c
    f32 v_frequency;           // 0x10
} NUMTLUVANIM;

struct NUVERTEXDESCRIPTOR { // size 0x4

    union { // size 0x4
        u32 flags;

        struct {                         // size 0x4
            u32 has_position : 1;        // 0x0:0
            u32 unknown_0_2 : 1;         // 0x0:1
            u32 has_normal : 1;          // 0x0:2
            u32 has_packed_normal : 1;   // 0x0:3
            u32 has_tangent : 1;         // 0x0:4
            u32 has_packed_tangent : 1;  // 0x0:5
            u32 has_binormal : 1;        // 0x0:6
            u32 has_packed_binormal : 1; // 0x0:7
            u32 has_diffuse : 1;         // 0x0:8
            u32 tex_coord_sets : 2;      // 0x0:9
            u32 tex_coord_mode : 3;      // 0x0:11
            u32 unknown_1_64 : 1;        // 0x0:14
            u32 unknown_1_128 : 1;       // 0x0:15
            u32 unknown_2_1 : 1;         // 0x0:16
            u32 unknown_2_2 : 1;         // 0x0:17
            u32 has_no_transform : 1;    // 0x0:18
            u32 unknown_2_8 : 1;         // 0x0:19
            u32 unknown_2_16 : 1;        // 0x0:20
            u32 unknown_2_32 : 1;        // 0x0:21
            u32 unknown_2_64 : 1;        // 0x0:22
            u32 unknown_2_128 : 1;       // 0x0:23
            u32 has_water_amplitude : 1; // 0x0:24
            u32 has_plant : 1;           // 0x0:25
            u32 unknown_3_4 : 1;         // 0x0:26
            u32 has_half_uvs : 1;        // 0x0:27
            u32 unused : 4;              // 0x0:28
        };
    }; // 0x0
};

typedef struct nushadermtldesc_s { // size 0x208
    u32 flags;                     // 0x000
    i32 diffuse_map_ids[4];        // 0x004
    u32 diffuse_colours[4];        // 0x014
    f32 default_scale;             // 0x024
    f32 parameter_028;             // 0x028
    f32 parameter_02c;             // 0x02c
    f32 parameter_030;             // 0x030
    i32 lightmap_tids[2];          // 0x034
    f32 texture_lerp;              // 0x03c
    u32 reflection_colour;         // 0x040
    u8 blend_ops[3];               // 0x044 per-layer combine ops (0xff: layer off)
    u8 flip_sign;                  // 0x047
    i32 specular_map_tid;          // 0x048
    i32 normal_map_tid;            // 0x04c
    i32 envmap_cubic_tid;          // 0x050
    i32 shine_map_tid;             // 0x054
    i32 vtf_height_map_tid;        // 0x058
    i32 vtf_normal_map_tid;        // 0x05c
    f32 parameter_060;             // 0x060
    f32 parameter_064;             // 0x064
    u32 diffuse_colour;            // 0x068
    u32 specular_colour;           // 0x06c
    u32 tint_colour;               // 0x070
    u32 shadow_colour;             // 0x074
    f32 parameter_078;             // 0x078
    f32 parameter_07c;             // 0x07c
    f32 parameter_080;             // 0x080
    f32 parameter_084;             // 0x084
    f32 shininess;                 // 0x088
    f32 parameter_08c;             // 0x08c
    f32 parameter_090;             // 0x090
    f32 parameter_094;             // 0x094
    f32 parameter_098;             // 0x098
    f32 parameter_09c;             // 0x09c
    f32 parameter_0a0;             // 0x0a0
    f32 parameter_0a4;             // 0x0a4
    u8 texture_unit_count;         // 0x0a8
    u8 sampler_indices[6];         // 0x0a9
    u8 unknown_0af[0x29];          // 0x0af
    f32 texture_bias[6];           // 0x0d8
    u8 unknown_0f0[4];             // 0x0f0
    f32 parameter_0f4;             // 0x0f4
    f32 parameter_0f8;             // 0x0f8
    f32 parameter_0fc;             // 0x0fc
    f32 parameter_100;             // 0x100
    f32 parameter_104;             // 0x104
    f32 parameter_108;             // 0x108
    i32 animation_ids[4];          // 0x10c -1: layer not animated
    f32 animation_offsets[4][2];   // 0x11c

    union { // size 0x4
        u32 vertex_format;
        struct NUVERTEXDESCRIPTOR vertex_descriptor;
    }; // 0x13c

    i16 shader_handles[2];        // 0x140 base shader, shadow/variant shader
    NUMTLUVANIM uv_animations[4]; // 0x144
    f32 parameter_194;            // 0x194
    i32 clamp_map_tid;            // 0x198
    u32 palette_colours[4];       // 0x19c
    f32 parameter_1ac;            // 0x1ac
    f32 parameter_1b0;            // 0x1b0
    u8 shadow_set;                // 0x1b4
    u8 unknown_1b5[3];            // 0x1b5

    union {              // size 0x4
        u32 layer_flags; /* PC_SHADER_LAYER_* */

        struct {                         // size 0x4
            u32 normal_map : 1;          // 0x1b8:0
            u32 parallax_map : 1;        // 0x1b8:1
            u32 fresnel : 1;             // 0x1b8:2
            u32 phong : 1;               // 0x1b8:3
            u32 aniso : 1;               // 0x1b8:4
            u32 envmap_cube : 1;         // 0x1b8:5
            u32 layer1 : 1;              // 0x1b8:6
            u32 layer2 : 1;              // 0x1b8:7
            u32 layer3 : 1;              // 0x1b8:8
            u32 water : 1;               // 0x1b8:9
            u32 refraction : 1;          // 0x1b8:10
            u32 layer_bit_11 : 1;        // 0x1b8:11
            u32 variant : 1;             // 0x1b8:12
            u32 vertex_displacement : 1; // 0x1b8:13
            u32 vtf_normal_map : 1;      // 0x1b8:14
            u32 shinemap : 1;            // 0x1b8:15
            u32 glow : 1;                // 0x1b8:16
            u32 gooch : 1;               // 0x1b8:17
            u32 layer_bit_18 : 1;        // 0x1b8:18
            u32 envmap_lighting : 1;     // 0x1b8:19
            u32 reflectivity2 : 1;       // 0x1b8:20
            u32 dapple : 1;              // 0x1b8:21
            u32 wind : 1;                // 0x1b8:22
            u32 layer_bit_23 : 1;        // 0x1b8:23
            u32 layer_bit_24 : 1;        // 0x1b8:24
            u32 aniso_flip : 1;          // 0x1b8:25
            u32 layer_bit_26 : 1;        // 0x1b8:26
            u32 edge_lighting : 1;       // 0x1b8:27
            u32 fractal : 1;             // 0x1b8:28
            u32 refracted_glass : 1;     // 0x1b8:29
            u32 lego : 1;                // 0x1b8:30
            u32 prelight_fx : 1;         // 0x1b8:31
        } layer;
    }; // 0x1b8

    union { // size 0x4
        u32 selectors;

        struct {                      // size 0x4
            u32 plant_wind : 1;       // 0x1bc:0
            u32 wind_only : 1;        // 0x1bc:1
            u32 lightmap_uv_set : 2;  // 0x1bc:2
            u32 selector_unused : 28; // 0x1bc:4
        } selector;
    }; // 0x1bc

    f32 parameter_1c0;       // 0x1c0
    f32 parameter_1c4;       // 0x1c4
    f32 parameter_1c8;       // 0x1c8
    f32 parameter_1cc;       // 0x1cc
    f32 parameter_1d0;       // 0x1d0
    f32 parameter_1d4;       // 0x1d4
    f32 parameter_1d8;       // 0x1d8
    f32 parameter_1dc;       // 0x1dc
    f32 parameter_1e0;       // 0x1e0
    i32 extra_texture;       // 0x1e4
    i32 environment_texture; // 0x1e8
    u8 unknown_1ec[0x1c];    // 0x1ec
} NUSHADERMTLDESC;

typedef struct numtlattrib_s { // size 0x8

    union { // size 0x4

        struct {                   // size 0x4
            u32 alpha_mode : 4;    // 0x0:0
            u32 filter_mode : 2;   // 0x0:4
            u32 mip_mode : 2;      // 0x0:6
            u32 u_address : 2;     // 0x0:8
            u32 v_address : 2;     // 0x0:10
            u32 cull_mode : 2;     // 0x0:12
            u32 z_mode : 2;        // 0x0:14
            u32 lighting : 2;      // 0x0:16
            u32 vertex_colour : 1; // 0x0:18
            u32 alpha_write : 1;   // 0x0:19
            u32 alpha_test : 3;    // 0x0:20
            u32 alpha_ref : 8;     // 0x0:23 alpha test reference
        };

        u32 word;
    }; // 0x0

    union { // size 0x4

        struct {                         // size 0x4
            u32 alpha_fail : 2;          // 0x4:0
            u32 disable_depth_write : 1; // 0x4:2
            u32 unknown_0044_3_4 : 2;    // 0x4:3
            u32 object_flag_a : 1;       // 0x4:5
            u32 object_flag_b : 1;       // 0x4:6
            u32 unknown_0044_7_13 : 7;   // 0x4:7
            u32 skip_mask : 8;           // 0x4:14 the scene's render flag bits 5-12 that leave this material out
            u32 unknown_0044_22_31 : 10; // 0x4:22
        };

        u32 word2;
    }; // 0x4
} NUMTLATTRIB;

typedef struct nuqfntstream_s { // size 0x24
    u32 words[9];               // 0x00
} NUQFNTSTREAM;

typedef struct numtl_s { // size 0x2c4

    union { // size 0x2
        u16 flags;

        struct {                // size 0x2
            i16 in_use : 1;     // 0x000:0 pool slot taken
            i16 flag_02 : 1;    // 0x000:1
            i16 flag_04 : 1;    // 0x000:2
            i16 flag_08 : 1;    // 0x000:3
            i16 sort_layer : 8; // 0x000:4 major display sort key
        };
    }; // 0x000

    u16 unknown_002;                      // 0x002
    NUQFNTSTREAM print_stream;            // 0x004 the font print stream NuQFntMove hands on
    u32 retained_28;                      // 0x028
    u32 retained_2c;                      // 0x02c
    struct numtl_s *next;                 // 0x030
    u32 unknown_034;                      // 0x034
    u32 unknown_038;                      // 0x038
    struct nudisplaylist_s *display_list; // 0x03c
    NUMTLATTRIB attribs;                  // 0x040

    u8 unknown_048[0xc]; // 0x048

    union { // size 0xc

        struct {           // size 0xc
            f32 diffuse_r; // 0x054
            f32 diffuse_g; // 0x058
            f32 diffuse_b; // 0x05c
        };

        NUVEC diffuse;
    }; // 0x054

    f32 transform_scale;                            // 0x060
    f32 effect_scale;                               // 0x064
    f32 effect_factor;                              // 0x068
    f32 amplitude;                                  // 0x06c
    f32 opacity;                                    // 0x070
    i16 texture_id;                                 // 0x074
    i16 sort_priority;                              // 0x076
    u8 unknown_078[0x3];                            // 0x078
    u8 disable_u_animation;                         // 0x07b
    u8 disable_v_animation;                         // 0x07c
    u8 unknown_07d[0x3];                            // 0x07d
    f32 delta_u;                                    // 0x080
    f32 delta_v;                                    // 0x084
    u8 unknown_088[0x11];                           // 0x088
    u8 material_kind;                               // 0x099 0x97 glass, 0x90 streak, 0x81/0x85 transformed
    u8 override_slot;                               // 0x09a
    u8 unknown_09b[0x19];                           // 0x09b
    NUSHADERMTLDESC shader;                         // 0x0b4
    struct PC_TEXTURE_RESOURCE *vertex_declaration; // 0x2bc
    u16 version;                                    // 0x2c0
    u8 unknown_2c2[0x2];                            // 0x2c2
} NUMTL;

#pragma pack(push, 4)
#pragma pack(pop)
typedef struct PC_TEXTURE_RESOURCE PC_TEXTURE_RESOURCE;

typedef struct NUGSCNROOM_s { // size 0x18
    i16 *instance_indices;    // 0x00
    NUPLANE *planes;          // 0x04
    i16 *portal_indices;      // 0x08
    i16 instance_count;       // 0x0c
    u8 plane_count;           // 0x0e
    u8 portal_count;          // 0x0f

    union { // size 0x4
        u8 visibility_flags;
        u32 flags; // NUGSCNROOM_VISITED
    }; // 0x10

    u8 priority;      // 0x14
    u8 unknown_15[3]; // 0x15
} NUGSCNROOM;

typedef struct nugscn_anim_lookup_s { // size 0xc
    u16 count;                        // 0x0
    u16 end_frame;                    // 0x2
    f32 *times;                       // 0x4
    u8 *values;                       // 0x8
} NUGSCN_ANIM_LOOKUP;

typedef struct NUHGOBJ_JOINT_OVERRIDE { // size 0x34
    NUVEC rotation;                     // 0x00
    NUVEC translation;                  // 0x0c
    NUVEC scale;                        // 0x18
    i16 rotation_max[3];                // 0x24
    i16 rotation_min[3];                // 0x2a
    u8 joint_index;                     // 0x30
    u8 flags;                           // 0x31
    u8 unknown_32[2];                   // 0x32
} NUHGOBJ_JOINT_OVERRIDE;

typedef struct nurndrlibstate_s { // size 0x34
    u32 unknown_00[2];            // 0x00
    struct numtl_s *mtl;          // 0x08
    u32 unknown_0c[2];            // 0x0c
    i32 tex_id;                   // 0x14
    u16 unknown_18;               // 0x18
    u16 unknown_1a;               // 0x1a
    u16 unknown_1c;               // 0x1c
    i16 konst_id;                 // 0x1e
    i32 global_id;                // 0x20
    i16 lights_id;                // 0x24
    u16 unknown_26;               // 0x26
    u16 unknown_28;               // 0x28
    u16 unknown_2a;               // 0x2a
    i16 camera_id;                // 0x2c
    i16 fog_id;                   // 0x2e
    i16 vertex_groups_id;         // 0x30
    i16 reflection_id;            // 0x32
} NURNDRLIBSTATE;

typedef struct NUTEXCHECKSUM { // size 0x10
    u8 bytes[0x10];            // 0x0
} NUTEXCHECKSUM;

typedef struct nutexdim_s {        // size 0x28
    i32 width;                     // 0x00
    i32 height;                    // 0x04
    NUTEXCHECKSUM checksum;        // 0x08
    i32 ref_count;                 // 0x18
    void *image_data;              // 0x1c
    u32 image_size;                // 0x20
    PC_TEXTURE_RESOURCE *resource; // 0x24
} NUTEXDIM;

typedef struct nuspecial_legacy_s { // size 0x4c
    NUMTX matrix;                   // 0x00
    struct nuinstance_s *instance;  // 0x40
    char *name;                     // 0x44
    u32 flags;                      // 0x48
} NUSPECIAL_LEGACY;

typedef struct nudisplay_special_s {      // size 0xd0
    NUMTX instance_matrix;                // 0x00
    NUMTX draw_matrix;                    // 0x40
    NUVEC4 bounds_min;                    // 0x80
    NUVEC4 bounds_max;                    // 0x90
    NUVEC center;                         // 0xa0
    f32 radius;                           // 0xac
    PC_DISPLAY_CLIP_OBJECT *clip_objects; // 0xb0
    char *name;                           // 0xb4
    u32 flags;                            // 0xb8
    f32 *clip_range;                      // 0xbc
    i32 instance_ix;                      // 0xc0

    union { // size 0x4
        struct nuinstanim_s *instance_animation;
        NUMTX *draw_matrix_override; /* -1 or NULL: draw with draw_matrix */
    }; // 0xc4

    i16 wind_speed;     // 0xc8
    i16 wind_scale;     // 0xca
    u8 unknown_00cc[4]; // 0xcc
} NUDISPLAY_SPECIAL;

typedef struct nuinstance_s { // size 0x50
    NUMTX matrix;             // 0x00
    i16 object_index;         // 0x40
    u16 pad_42;               // 0x42

    union { // size 0x4
        u32 flags;

        struct {                        // size 0x4
            u32 visible : 1;            // 0x44:0
            u32 flags_low : 2;          // 0x44:1
            u32 no_visibility_test : 1; // 0x44:3
            u32 flags_high : 28;        // 0x44:4
        };
    }; // 0x44
    struct nuinstanim_s *animation; // 0x48
    u32 pad_4c;                     // 0x4c
} NUINSTANCE;

typedef struct nudisplay_list_s {            // size 0x90
    const char *name;                        // 0x00
    i32 item_count;                          // 0x04
    struct nudisplaylistitem_s *items;       // 0x08
    f32 *fade_ranges;                        // 0x0c
    i32 clip_count;                          // 0x10
    PC_DISPLAY_CLIP_OBJECT *clip_objects;    // 0x14
    u16 *clip_counts;                        // 0x18
    u8 unknown_001c[0xc];                    // 0x1c
    f32 *fade_levels;                        // 0x28
    f32 *far_clip_ranges;                    // 0x2c
    u8 *clip_used[2];                        // 0x30
    u8 unknown_0038[0xc];                    // 0x38
    NUVEC4 *clip_bounds;                     // 0x44
    i8 *visibility_flags;                    // 0x48
    u32 material_count;                      // 0x4c
    NUMTL **display_materials;               // 0x50
    struct nudisplaylist_s **material_lists; // 0x54
    u8 *material_used[2];                    // 0x58
    i32 sort_count;                          // 0x60
    struct nusortpri_s *sort_pris;           // 0x64
    f32 *alpha_values;                       // 0x68
    i32 special_count;                       // 0x6c
    NUDISPLAY_SPECIAL *specials;             // 0x70

    union { // size 0x4
        u32 render_flags;

        struct {                               // size 0x4
            u32 used_this_frame : 1;           // 0x74:0
            u32 dynamic_used_this_frame : 1;   // 0x74:1 a material of the scene was given dynamic geometry
            u32 scene_used_this_frame : 1;     // 0x74:2 the visible instances were clipped this frame
            u32 sorted_this_frame : 1;         // 0x74:3
            u32 scene_supports_instancing : 1; // 0x74:4
            u32 material_layer_mask : 8;       // 0x74:5
            u32 is_a_clone : 1;                // 0x74:13
            u32 center_extent_bounds : 1;      // 0x74:14 portal boxes hold centre and half extent, not minimum and maximum
            u32 buffer : 1;                    // 0x74:15 index of the material_used and clip_used pair in use
            u32 scene_specials : 1;            // 0x74:16 the specials are not drawn with the scene
        };
    }; // 0x74
    struct NUGSCN_s *gscene;                          // 0x78
    u32 *native_word;                                 // 0x7c
    struct nuglobalrndrstate_s *local_state;          // 0x80
    u8 unknown_84[0x4];                               // 0x84
    u8 *portal_visibility_overrides;                  // 0x88
    struct PC_MATERIAL_ANIM_SET *material_animations; // 0x8c
} NUDISPLAY_LIST;

struct characterdata_s;
struct player_force_los_slot_s;
typedef struct AIPACKET AIPACKET;

typedef struct APIOBJECTSYS {     // size 0x218
    u32 object_size;              // 0x000
    struct gameobject_s *objects; // 0x004
    u64 line_of_sight[64];        // 0x008
    i32 los_cursor_208;           // 0x208
    i32 los_cursor_20c;           // 0x20c

    union { // size 0x8

        struct {                   // size 0x8
            u8 flags;              // 0x210
            u8 state_211[3];       // 0x211
            u8 unknown_214_b[0x4]; // 0x214
        };

        struct {            // size 0x4
            u32 flags_word; // 0x210
        };
    }; // 0x210
} APIOBJECTSYS;

struct AIPACKET { // size 0x20c

    union { // size 0xd0
        AISCRIPTPROCESS script_processor;

        struct {                                     // size 0xd0
            struct AISCRIPT *base_script;            // 0x000
            struct AISCRIPT *script;                 // 0x004
            struct AISTATE *state;                   // 0x008
            struct nulistlnk_s *action_node;         // 0x00c
            struct AISTATE *next_state;              // 0x010
            f32 params[4];                           // 0x014
            f32 script_timer;                        // 0x024
            AISCRIPTPROCESSSTACK param_stack[2];     // 0x028
            u8 unknown_50[0x4];                      // 0x050
            struct AIREFSCRIPT *active_refs[4];      // 0x054
            i32 active_ref_count;                    // 0x064
            u8 action_data_1;                        // 0x068
            u8 action_data_2;                        // 0x069
            u16 action_data_6;                       // 0x06a
            void *action_data_3;                     // 0x06c
            f32 action_data_4;                       // 0x070
            f32 action_data_5;                       // 0x074
            NUVEC script_action_position;            // 0x078
            AIPATHINFO script_destination_path_info; // 0x084
            f32 action_timer;                        // 0x09c
            void *area;                              // 0x0a0 (the creature's area)
            struct AILOCATOR *locator;               // 0x0a4
            struct AILOCATORSET *locator_set;        // 0x0a8
            u8 unknown_ac[0x4];                      // 0x0ac
            u8 creature_set;                         // 0x0b0
            u8 unknown_0b1[0x17];                    // 0x0b1

            union { // size 0x4
                u8 unknown_0c8[4];
                void *takeover_script_link;
            }; // 0x0c8

            AISCRIPTPROCESS *alternate_processor; // 0x0cc
        };
    }; // 0x000
    struct gameobject_s *owner;                 // 0x0d0
    struct APIOBJECT *nearest_opponent;         // 0x0d4
    f32 nearest_opponent_metric;                // 0x0d8
    struct APIOBJECT *pending_nearest_opponent; // 0x0dc
    f32 pending_nearest_metric;                 // 0x0e0
    struct APIOBJECT *opponent;                 // 0x0e4
    f32 opponent_metric;                        // 0x0e8
    struct APIOBJECT *pending_opponent;         // 0x0ec
    f32 pending_opponent_metric;                // 0x0f0
    struct gameobject_s *dont_avoid_character;  // 0x0f4
    NUVEC creature_origin;                      // 0x0f8
    NUVEC movement_destination;                 // 0x104
    f32 movement_stopping_distance;             // 0x110
    NUVEC movement_position;                    // 0x114
    f32 mover_height;                           // 0x120

    i16 inside_path_node; // 0x124

    i16 animation_override_from; // 0x126
    i16 animation_override_to;   // 0x128
    u8 unknown_12a[0x6];         // 0x12a
    u32 route_mask_low;          // 0x130
    u32 route_mask_high;         // 0x134

    union { // size 0x1
        u8 unknown_138;
        u8 creature_index;
    }; // 0x138

    union { // size 0x1
        u8 path_update_flag;
        u8 path_connection_state;
    }; // 0x139

    u16 available_routes;         // 0x13a
    u8 current_route;             // 0x13c
    u8 next_route;                // 0x13d
    u8 reset_mode;                // 0x13e
    u8 goal_speed_mode;           // 0x13f
    u8 movement_stopped;          // 0x140
    u8 unknown_141;               // 0x141
    u8 divert_search_index;       // 0x142
    u8 divert_node_index;         // 0x143
    struct AIGROUP *group;        // 0x144
    u8 group_member_index;        // 0x148
    u8 group_column;              // 0x149
    u8 group_row;                 // 0x14a
    u8 movement_target_direction; // 0x14b
    NUVEC terrain_origin;         // 0x14c
    AIPATHINFO path_info;         // 0x158
    NUVEC last_path_position;     // 0x170

    union { // size 0x4
        void *current_path_node;
        struct AIPATHNODE *goal_path_node;
    }; // 0x17c

    f32 movement_instruction_parameter; // 0x180

    union { // size 0x4
        void *path_target;
        struct AIPATHNODE *special_move_node;
    }; // 0x184

    struct AIPATHCNX *movement_target;                // 0x188
    f32 antinode_timer;                               // 0x18c
    struct AIPATHCNX *intersection_connection;        // 0x190
    struct AIPATHCNX *intersection_target_connection; // 0x194
    NUVEC right_diversion;                            // 0x198
    NUVEC left_diversion;                             // 0x1a4

    union { // size 0x4
        u8 unknown_1b0[4];
        struct AILOCATOR *respawn_locator;
    }; // 0x1b0

    NUVEC fallback_destination;     // 0x1b4
    f32 fallback_stopping_distance; // 0x1c0
    f32 movement_parameter;         // 0x1c4
    u8 unknown_1c8[4];              // 0x1c8
    AIPATHINFO fallback_path_info;  // 0x1cc
    NUVEC *movement_look_target;    // 0x1e4

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u8 flags_low;       // 0x1e8
            u8 selection_flags; // 0x1e9
            u8 route_flags;     // 0x1ea
            u8 priority_flags;  // 0x1eb
        };

        struct {                        // size 0x4
            u32 : 9;                    // 0x1e8:0
            u32 circle_clockwise : 1;   // 0x1e8:9
            u32 : 5;                    // 0x1e8:10
            u32 antinode_clockwise : 1; // 0x1e8:15
            u32 : 16;                   // 0x1e8:16
        };
    }; // 0x1e8

    u32 navigation_flags;       // 0x1ec
    f32 movement_target_radius; // 0x1f0
    u32 capabilities;           // 0x1f4
    i32 frame_state;            // 0x1f8
    u32 respawn_count;          // 0x1fc
    f32 spawn_delay;            // 0x200
    u8 unknown_204[4];          // 0x204
    f32 time_off_path;          // 0x208
};

typedef struct APIOBJECT {                          // size 0x2b8
    struct gameobject_s *owner;                     // 0x000
    AIPACKET *ai;                                   // 0x004
    u8 unknown_008[0x48];                           // 0x008
    struct CHARACTER_MODEL_LAYERS *character_model; // 0x050
    struct characterdata_s *character_data;         // 0x054
    u16 facing_angle;                               // 0x058
    u16 movement_facing_angle;                      // 0x05a
    NUVEC position;                                 // 0x05c
    NUVEC velocity;                                 // 0x068
    NUVEC previous_velocity;                        // 0x074
    NUVEC collision_position;                       // 0x080
    NUVEC start_position;                           // 0x08c
    NUVEC initial_position;                         // 0x098
    f32 scaled_radius;                              // 0x0a4
    u8 unknown_a8[0x4];                             // 0x0a8
    f32 collision_radius;                           // 0x0ac

    u8 unknown_0b0[0xc8];           // 0x0b0
    NUVEC collision_min;            // 0x178
    NUVEC collision_max;            // 0x184
    u8 unknown_190[0x24];           // 0x190
    NUVEC last_safe_position;       // 0x1b4
    NUVEC previous_position;        // 0x1c0
    NUVEC respawn_position;         // 0x1cc
    f32 respawn_timer;              // 0x1d8
    f32 bounds_radius;              // 0x1dc
    f32 bounds_half_height;         // 0x1e0
    u8 unknown_1e4[0x4];            // 0x1e4
    u32 collision_identity_mask[2]; // 0x1e8
    u32 collision_contact_mask[2];  // 0x1f0

    u32 motion_flags; // 0x1f8

    union { // size 0x4
        u32 flags_low;

        struct {                       // size 0x4
            u32 : 7;                   // 0x1fc:0
            u32 player_controlled : 1; // 0x1fc:7
            u32 : 9;                   // 0x1fc:8
            u32 ignore_antinodes : 1;  // 0x1fc:17
            u32 : 14;                  // 0x1fc:18
        };
    }; // 0x1fc

    u8 unknown_200[0xc];                                          // 0x200
    nuhspecial_s collision_special;                               // 0x20c
    u8 unknown_218_b[0x8];                                        // 0x218
    f32 water_height;                                             // 0x220
    u8 unknown_224[0x4];                                          // 0x224
    f32 velocity_magnitude;                                       // 0x228
    f32 horizontal_velocity_magnitude;                            // 0x22c
    f32 view_distance;                                            // 0x230
    f32 hear_distance;                                            // 0x234
    f32 max_view_height;                                          // 0x238
    f32 min_view_height;                                          // 0x23c
    f32 ai_visibility_extension;                                  // 0x240
    u8 unknown_244[0x18];                                         // 0x244
    f32 previous_animation_root_time;                             // 0x25c
    f32 previous_blend_target_root_time;                          // 0x260
    struct CHARACTERANIM_CONFIG *previous_animation_root_info;    // 0x264
    struct CHARACTERANIM_CONFIG *previous_blend_target_root_info; // 0x268
    u8 unknown_26c[0xc];                                          // 0x26c
    u16 pitch_angle;                                              // 0x278
    u8 unknown_27a[0x2];                                          // 0x27a
    u16 roll_angle;                                               // 0x27c
    i16 supporting_platform_id;                                   // 0x27e
    i8 locator_name_index;                                        // 0x280
    u8 grounded;                                                  // 0x281
    u8 unknown_282[9];                                            // 0x282
    u8 dead;                                                      // 0x28b
    u8 unknown_28c;                                               // 0x28c
    u8 object_id;                                                 // 0x28d
    u8 unknown_28e[0x4];                                          // 0x28e
    u16 ai_collision_priority;                                    // 0x292
    u16 ai_resolved_collision_priority;                           // 0x294
    u8 unknown_296[0x2];                                          // 0x296
    struct APIOBJECT *collision_link;                             // 0x298
    u8 unknown_29c[0x4];                                          // 0x29c
    u32 collision_exclusion_mask[2];                              // 0x2a0
    u64 awareness;                                                // 0x2a8
    u32 ai_area_mask[2];                                          // 0x2b0
} APIOBJECT;

extern "C" void APIObjectLOSChecks(APIOBJECTSYS *, i32, i32, APIOBJECT **, i32, APIOBJECT **, f32);
#pragma pack(push, 1)

typedef struct INDY_GUIDELINE_STATE {     // size 0x6
    u8 movement_direction;                // 0x0
    i8 endpoint;                          // 0x1
    struct guideline_record_s *guideline; // 0x2
} INDY_GUIDELINE_STATE;

#pragma pack(pop)

typedef struct PLAYERSUSPENSION { // size 0x8
    f32 height;                   // 0x0
    f32 velocity;                 // 0x4
} PLAYERSUSPENSION;

typedef struct PLAYERPACKET {        // size 0x788
    CHARACTER_SHADOW_PACKET shadows; // 0x000

    PLAYERSUSPENSION suspension[4]; // 0x064

    union { // size 0x30

        struct {                           // size 0x30
            NUVEC external_force;          // 0x084
            NUVEC launch_origin;           // 0x090
            NUVEC context_position_offset; // 0x09c
            f32 context_animation_timer;   // 0x0a8
            f32 unknown_770;               // 0x0ac
            u8 unknown_774[0x4];           // 0x0b0
        };

        struct {           // size 0x30
            NUVEC entry;   // 0x084
            NUVEC start;   // 0x090
            NUVEC swing;   // 0x09c
            NUVEC landing; // 0x0a8
        } zipup;           /* the zip-up context: the path from where the player grabbed on to the landing */

        struct {                 // size 0x30
            NUVEC basis[3];      // 0x084
            NUVEC drop_position; // 0x0a8
        } supercarry;            /* the super carry context: the carried blowup's offset basis and where it is put down */

        struct {                // size 0x24
            u8 pad_84[0x20];    // 0x084
            f32 obstacle_timer; // 0x0a4
        } push;                 /* the push context: the time left before the push may restart */
    }; // 0x084

    f32 context_hover_target_y;        // 0x0b4
    f32 context_timer;                 // 0x0b8
    f32 last_countdown_second;         // 0x0bc
    f32 context_duration;              // 0x0c0
    f32 airborne_action_timer;         // 0x0c4
    f32 jump_start_height;             // 0x0c8
    struct gameobject_s *force_target; // 0x0cc
    struct GIZMOBLOWUP *blowup_target; // 0x0d0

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

    i32 panel_use_request; // 0x0d8

    union { // size 0x4
        void *panel_request_data;
        void *net_wait_info; /* the network wait request of a lever, teleport or hat machine */

        struct {                 // size 0x4
            u8 unknown_7a0[0x4]; // 0x0dc
        };
    }; // 0x0dc

    u16 saved_pitch;              // 0x0e0
    u16 takeover_start_angle;     // 0x0e2
    u16 saved_roll;               // 0x0e4
    i16 context_animation;        // 0x0e6
    i16 queued_context_animation; // 0x0e8
    u8 combo_branch;              // 0x0ea
    u8 takeover_turn_direction;   // 0x0eb
    u8 combo_input_latched;       // 0x0ec

    union { // size 0x1
        u8 unknown_07b1;
        u8 landing_followup;
    }; // 0x0ed

    u8 combo_stage;           // 0x0ee
    u8 context_phase;         // 0x0ef
    u8 big_jump_animation;    // 0x0f0
    i8 character_context;     // 0x0f1
    u8 context_variant;       // 0x0f2
    i8 special_move;          // 0x0f3
    u8 action_movement_state; // 0x0f4
    u8 jump_sequence;         // 0x0f5
    i8 whip_action;           // 0x0f6

    union { // size 0x1
        i8 hit_variant;
        i8 attacker_slot; /* ObjHitObj: the player index of the last player attacker, -1 for none */
    }; // 0x0f7

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x0f8
            i8 context_variant_bits; // 0x0f9
            u8 jump_flags;           // 0x0fa
            u8 unknown_7bf[0x1];     // 0x0fb
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x0f8:0
            u32 r2q5_zapped : 1;          // 0x0f8:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x0f8:9
            u32 teleport_reverse : 1;     // 0x0f8:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x0f8:11
            u32 context_invulnerable : 1; // 0x0f8:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x0f8:18
        };
    }; // 0x0f8

    f32 tag_cooldown;                        // 0x0fc
    i8 tag_player_index;                     // 0x100
    u8 tag_flags;                            // 0x101
    u8 unknown_07c6[2];                      // 0x102
    struct gameobject_s *pending_tag_target; // 0x104

    union { // size 0x4
        SOCKROT sock_angles;

        struct {                   // size 0x4
            u16 sock_body_pitch;   // 0x108
            u16 sock_body_heading; // 0x10a
        };
    }; // 0x108

    MINIANIMPACKET mini_anim_packet; // 0x10c

    union { // size 0x8
        /* A vehicle's weapon and its ammo; the weapon item starts with the model it draws. */
        WEAPON_AMMO weapon;

        struct {                          // size 0x8
            i16 *weapon_model_override;   // 0x130
            u8 weapon_ammo_reserved[0x4]; // 0x134
        };
    }; // 0x130
    struct player_coin_packet_s *coin_packet;          // 0x138
    struct player_force_los_slot_s *gizforce_los_info; // 0x13c
    NUMTX locator_matrices[16];                        // 0x140
    NUMTX vehicle_orientation;                         // 0x540
    f32 current_speed_mul;                             // 0x580
    f32 current_speed_bias;                            // 0x584
    f32 socket_current_speed;                          // 0x588

    union { // size 0x24
        NUVEC weapon_trail_offset;

        struct {                           // size 0x24
            u8 targeting_reserved_c50[12]; // 0x58c
            NUVEC camera_screen_position;  // 0x598
            NUVEC glow_position;           // 0x5a4
        };

        /* The force push target's attention: where its head turns and for how long. */
        struct {                            // size 0x24
            u8 attention_reserved_c50[12];  // 0x58c
            f32 head_facing;                // 0x598
            f32 attention_reserved_c60;     // 0x59c
            f32 attention_timer;            // 0x5a0
            u8 attention_reserved_c68[0xc]; // 0x5a4
        };
    }; // 0x58c

    NUVEC camera_saved_position; // 0x5b0

    NUVEC attack_target_position; // 0x5bc
    NUVEC attack_target_velocity; // 0x5c8

    NUVEC suspension_normal;              // 0x5d4
    struct GAMEPAD *pad;                  // 0x5e0
    SOCKPOSITION *previous_sock_position; // 0x5e4
    u32 directional_input_state;          // 0x5e8
    struct PART *incoming_part;           // 0x5ec
    struct PART *blocked_part;            // 0x5f0
    struct PART *force_part;              // 0x5f4
    struct SUIT_INITIALIZER_RECORD *suit; // 0x5f8

    union { // size 0x4
        struct gameobject_s *unknown_cc0;
        struct player_batarang_slot_s *batarang;
    }; // 0x5fc
    struct TORPEDOPACKET *torpedo;         // 0x600
    struct gameobject_s *collision_target; // 0x604
    u8 unknown_0ccc[4];                    // 0x608

    union { // size 0x4
        struct gameobject_s *takeover_source;
        struct gameobject_s *rider;
    }; // 0x60c
    struct gameobject_s *takeover_owner;   // 0x610
    void *sabre_streaks[4][2];             // 0x614
    struct gameobject_s *block_attacker;   // 0x634
    struct gameobject_s *incoming_melee;   // 0x638
    struct gameobject_s *incoming_special; // 0x63c
    struct bolt_s *incoming_bolt;          // 0x640
    struct bolt_s *blocked_bolt;           // 0x644

    i32 spawn_state;                         // 0x648
    struct gameobject_s *force_throw_target; // 0x64c

    void *glow_object; // 0x650

    union {                                          // size 0x4
        void *glow_pending;                          /* what glow_pending_kind says it is */
        struct gameobject_s *glow_pending_character; /* glow_pending_kind 2 */
    }; // 0x654
    struct gameobject_s *airborne_collision_target; // 0x658
    u32 force_action_target;                        // 0x65c
    f32 ground_contact_grace_timer;                 // 0x660
    f32 jump_reentry_timer;                         // 0x664
    f32 airborne_input_timer;                       // 0x668
    /* the shield paraphernalia (1: fully up) */
    f32 shield_scale;                     // 0x66c
    f32 shield_timer;                     // 0x670
    f32 communicate_blend;                // 0x674
    f32 weapon_scale;                     // 0x678
    f32 weapon_scale_rate;                // 0x67c
    f32 sabre_collision_radius;           // 0x680
    f32 delayed_turn_timer;               // 0x684
    f32 combo_input_timer;                // 0x688
    f32 ai_combo_cooldown;                // 0x68c
    f32 hit_cooldown;                     // 0x690
    f32 quick_shoot_timer;                // 0x694
    f32 torpedo_fire_cooldown;            // 0x698
    f32 hud_icon_timer;                   // 0x69c
    f32 jump_variant_timer;               // 0x6a0
    f32 jump_chain_timer;                 // 0x6a4
    f32 surface_flag8_scale;              // 0x6a8
    f32 movement_animation_hold_timer;    // 0x6ac
    f32 movement_animation_release_timer; // 0x6b0
    f32 directional_seek_multiplier;      // 0x6b4
    f32 terrain_origin_floor_offset;      // 0x6b8

    union { // size 0x4
        f32 glow_alpha;
        f32 torpedo_target_timer; /* vehicles: the fade of the torpedo target marker */
    }; // 0x6bc

    f32 glow_target;   // 0x6c0
    f32 glow_recovery; // 0x6c4
    f32 glow_radius;   // 0x6c8
    f32 glow_hold;     // 0x6cc

    union { // size 0x4
        f32 engine_level;
        f32 force_use_volume;
    }; // 0x6d0

    f32 turn_braking;                // 0x6d4
    f32 fall_recovery_timer;         // 0x6d8
    f32 nearby_floor_distance;       // 0x6dc
    f32 input_toggle_hold_time;      // 0x6e0
    f32 keep_time;                   // 0x6e4
    f32 fall_animation_timer;        // 0x6e8
    f32 use_cooldown;                // 0x6ec
    f32 fall_hover_height;           // 0x6f0
    f32 pre_reset_hover_height;      // 0x6f4
    f32 hover_blend;                 // 0x6f8
    f32 sabre_contact_sfx_timer;     // 0x6fc
    f32 platform_push_timer;         // 0x700
    f32 speed_boost;                 // 0x704
    f32 thrust_effect_scale;         // 0x708
    f32 takeover_timer;              // 0x70c
    f32 arrow_blend;                 // 0x710
    f32 block_cooldown;              // 0x714
    f32 boundary_turn_timer;         // 0x718
    f32 detonator_hold_time;         // 0x71c
    f32 hold_timer;                  // 0x720
    f32 ai_hop_timer;                // 0x724
    f32 powerup_time;                // 0x728
    f32 pre_terrain_speed;           // 0x72c
    f32 post_terrain_speed;          // 0x730
    NUVEC reset_velocity;            // 0x734
    i32 dynamic_light_id;            // 0x740
    u16 delayed_turn_target_angle;   // 0x744
    u16 force_heading;               // 0x746
    u16 current_input_angle;         // 0x748
    u16 previous_boundary_angle;     // 0x74a
    i16 previous_block_animation;    // 0x74c
    i16 alternate_animation;         // 0x74e
    i16 held_movement_animation;     // 0x750
    i16 released_movement_animation; // 0x752
    i16 movement_lean_angle;         // 0x754
    i16 secondary_lean_angle;        // 0x756
    i16 tertiary_lean_angle;         // 0x758
    i16 glow_model;                  // 0x75a

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    union { // size 0x4
        u32 flags_e24;

        struct {                                                                            // size 0x4
            u32 : 3;                                                                        // 0x760:0
            u32 origin_hold : 1; /* tightrope: hold position taken from the model origin */ // 0x760:3
            u32 : 12;                                                                       // 0x760:4
            u32 hit_side : 3; /* 3 = hit from behind, 4 = from the front */                 // 0x760:16
            u32 : 13;                                                                       // 0x760:19
        };

        struct {                      // size 0x4
            u32 : 3;                  // 0x760:0
            u32 locators_updated : 1; // 0x760:3 (DrawGameObjects: the drawn model's locators are current)
        };
    }; // 0x760

    u8 effect_noise[4];      // 0x764
    u8 glow_kind;            // 0x768
    u8 glow_pending_kind;    // 0x769
    u8 blocked_attack_stage; // 0x76a
    u8 block_latch;          // 0x76b
    u8 quick_shoot_flags;    // 0x76c
    u8 shot_latched;         // 0x76d
    u8 jump_variant_state;   // 0x76e
    u8 weapon_draw_state;    // 0x76f
    u8 sabre_flags;          // 0x770
    u8 sabre_damage;         // 0x771
    u8 unknown_0e36;         // 0x772
    u8 wall_run_state;       // 0x773
    u8 shield_hitpoints;     // 0x774

    union { // size 0x1
        u8 saved_hitpoints;
        u8 vehicle_secondary_hp;
        u8 protocol_interface_action;
    }; // 0x775

    u8 bolt_fire_phase;     // 0x776
    u8 action_suppressed;   // 0x777
    u8 in_narrow_socket;    // 0x778
    u8 batarang_release;    // 0x779
    i8 debris_joint;        // 0x77a
    i8 quick_shoot_bolt_id; // 0x77b
    i8 slam_effect;         // 0x77c
    u8 combo_style;         // 0x77d
    u8 raw_surface_id;      // 0x77e
    i8 blade_index;         // 0x77f
    i8 blade_states[4];     // 0x780
    f32 creature_timer;     // 0x784
} PLAYERPACKET;

typedef struct gameobject_s { // size 0x10d8

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    /* the weight of anim_packet.overlay_animation */
    f32 anim_overlay_weight;                 // 0x004c
    CHARACTER_MODEL_LAYERS *character_model; // 0x0050
    struct characterdata_s *character_data;  // 0x0054
    u16 facing_angle;                        // 0x0058
    u16 movement_facing_angle;               // 0x005a
    NUVEC position;                          // 0x005c
    NUVEC velocity;                          // 0x0068
    NUVEC previous_velocity;                 // 0x0074
    NUVEC collision_position;                // 0x0080
    NUVEC start_position;                    // 0x008c
    NUVEC initial_position;                  // 0x0098
    f32 scaled_radius;                       // 0x00a4
    f32 origin_scale;                        // 0x00a8
    f32 collision_radius;                    // 0x00ac
    /* collision_radius scaled by collision_y_scale */
    f32 collision_half_height;      // 0x00b0
    f32 scaled_height;              // 0x00b4
    NUMTX transform;                // 0x00b8
    NUMTX draw_secondary_mtx;       // 0x00f8
    NUMTX draw_tertiary_mtx;        // 0x0138
    NUVEC collision_min;            // 0x0178
    NUVEC collision_max;            // 0x0184
    NUVEC upper_position;           // 0x0190
    NUVEC lower_position;           // 0x019c
    NUVEC collision_origin;         // 0x01a8
    NUVEC last_safe_position;       // 0x01b4
    NUVEC previous_position;        // 0x01c0
    NUVEC respawn_position;         // 0x01cc
    f32 respawn_timer;              // 0x01d8
    f32 bounds_radius;              // 0x01dc
    f32 bounds_half_height;         // 0x01e0
    u8 unknown_01e4[4];             // 0x01e4
    u32 collision_identity_mask[2]; // 0x01e8
    u32 collision_contact_mask[2];  // 0x01f0

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    union { // size 0xc
        NUVEC movement_direction;

        struct {                      // size 0xc
            f32 movement_direction_x; // 0x0200
            u8 unknown_0204[4];       // 0x0204
            f32 movement_direction_z; // 0x0208
        };
    }; // 0x0200

    u8 unknown_020c[0xc];      // 0x020c
    f32 previous_floor_height; // 0x0218
    f32 floor_height;          // 0x021c
    f32 water_height;          // 0x0220

    union { // size 0x4
        u8 unknown_0224[4];
        f32 roof_height;
    }; // 0x0224

    f32 velocity_magnitude;                                       // 0x0228
    f32 horizontal_velocity_magnitude;                            // 0x022c
    f32 view_distance;                                            // 0x0230
    f32 hear_distance;                                            // 0x0234
    f32 max_view_height;                                          // 0x0238
    f32 min_view_height;                                          // 0x023c
    f32 ai_visibility_extension;                                  // 0x0240
    NUVEC previous_animation_root;                                // 0x0244
    NUVEC previous_blend_target_root;                             // 0x0250
    f32 previous_animation_root_time;                             // 0x025c
    f32 previous_blend_target_root_time;                          // 0x0260
    struct CHARACTERANIM_CONFIG *previous_animation_root_info;    // 0x0264
    struct CHARACTERANIM_CONFIG *previous_blend_target_root_info; // 0x0268
    NUVEC animation_root_delta;                                   // 0x026c
    u16 pitch_angle;                                              // 0x0278
    u16 movement_angle;                                           // 0x027a
    u16 roll_angle;                                               // 0x027c
    i16 supporting_platform_id;                                   // 0x027e

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 ground_flags;          // 0x0281
    u8 previous_ground_flags; // 0x0282
    i8 ground_layer;          // 0x0283

    union { // size 0x1
        u8 unknown_0284;
        i8 roof_surface_id;
    }; // 0x0284

    union { // size 0x1
        u8 jump_animation_state;
        i8 floor_surface; /* LightGameObject: the TerSurface entry under the object */
    }; // 0x0285

    union { // size 0x1
        u8 in_water;
        u8 is_underwater;
    }; // 0x0286

    u8 water_intersects;  // 0x0287
    u8 model_draw_result; // 0x0288

    union { // size 0x2
        u8 unknown_0289[2];

        struct {             // size 0x2
            u8 effect_flags; // 0x0289
            u8 unknown_028a; // 0x028a
        };
    }; // 0x0289

    u8 dead;               // 0x028b
    u8 origin_joint_ready; // 0x028c
    /* slot index in the object system (APIObjectCreate) */
    u8 object_id; // 0x028d

    union { // size 0xa
        u8 unknown_028e[0xa];

        struct {                                // size 0xa
            u16 surface_effect_count;           // 0x028e
            u16 surface_effect_id;              // 0x0290
            u16 ai_collision_priority;          // 0x0292
            u16 ai_resolved_collision_priority; // 0x0294
            u8 ai_priority_reserved_296[0x2];   // 0x0296
        };
    }; // 0x028e
    struct APIOBJECT *collision_link; // 0x0298
    u8 unknown_29c[0x4];              // 0x029c

    union { // size 0x8 one bit per object id this object does not collide with
        u32 collision_exclusion_mask[2];
        u64 collision_exclusion_bits;
    }; // 0x02a0

    u64 awareness; // 0x02a8

    u32 ai_area_mask[2];         // 0x02b0
    f32 idle_total_time;         // 0x02b8
    f32 idle_animation_time;     // 0x02bc
    f32 idle_animation_limit;    // 0x02c0
    i16 idle_animation;          // 0x02c4
    i16 previous_idle_animation; // 0x02c6

    union { // size 0x20c
        AIPACKET ai_packet;

        struct {                     // size 0x158
            u8 unknown_02c8[0x14c];  // 0x02c8
            NUVEC ai_terrain_origin; // 0x0414
        };
    }; // 0x02c8

    u8 unknown_4d4[0x4];      // 0x04d4
    RTL_DATA lighting_packet; // 0x04d8

    union { // size 0x54
        /* LightGameObject and SetCreatureLights: the lights the object was drawn with */
        OBJECT_LIGHT_STATE_GAME lighting_state;

        struct {                 // size 0x54
            u8 unknown_61c[0xc]; // 0x061c
            /* the speeder chase bike riders are lit full white */
            NUVEC light_intensity[2]; // 0x0628
            u8 unknown_640[0x22];     // 0x0640
            i16 sock_segment;         // 0x0662
            u8 unknown_664[0xc];      // 0x0664
        };
    }; // 0x061c

    union { // size 0x38
        SOCKPOSITION sock_position;

        struct {                  // size 0x30
            u8 unknown_0670;      // 0x0670
            i8 sock_index;        // 0x0671
            u8 unknown_672[0x14]; // 0x0672
            u16 yrot;             // 0x0686
            u8 unknown_688[0x4];  // 0x0688
            f32 unknown_68c;      // 0x068c
            u8 unknown_690[0x6];  // 0x0690
            u16 sock_heading;     // 0x0696
            u8 unknown_0698[8];   // 0x0698
        };
    }; // 0x0670

    NUVEC contact_position; // 0x06a8
    NUVEC contact_normal;   // 0x06b4

    union { // size 0x4
        u32 contact_material_word;
        u8 contact_material[4];
    }; // 0x06c0

    PLAYERPACKET player; // 0x06c4
    /* the AI script's fire target */
    NUVEC script_target_position;          // 0x0e4c
    NUVEC previous_script_target_position; // 0x0e58
    SPLINEPOS movement_spline_position;    // 0x0e64
    NUVEC movement_spline_offset;          // 0x0e84
    f32 movement_spline_lateral_speed;     // 0x0e90
    NUVEC render_offset;                   // 0x0e94

    union { // size 0xc
        NUVEC unknown_ea0;
        struct gameobject_s *aim_target;

        struct {                                     // size 0xc
            struct gameobject_s *script_fire_target; // 0x0ea0

            union { // size 0x4
                struct gameobject_s *reciprocal_target;
                struct gameobject_s *takeover_target;
            }; // 0x0ea4

            void (*tag_object_callback)(struct gameobject_s *); // 0x0ea8
        };
    }; // 0x0ea0

    NUVEC *context_target_position;    // 0x0eac
    u64 seen_opponents;                // 0x0eb0
    u64 excluded_opponents;            // 0x0eb8
    struct gameobject_s *alert_target; // 0x0ec0
    f32 alert_timer;                   // 0x0ec4
    f32 movement_speed_scale;          // 0x0ec8
    f32 timer_ecc;                     // 0x0ecc

    union { // size 0x4
        f32 alert_target_timer;
        f32 ai_jump_destination_distance;
    }; // 0x0ed0

    f32 run_speed_override;        // 0x0ed4
    f32 walk_speed_override;       // 0x0ed8
    f32 jump_destination_distance; // 0x0edc
    f32 unknown_ee0;               // 0x0ee0
    f32 tag_reset_timer;           // 0x0ee4
    f32 pause_context_state;       // 0x0ee8

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    union { // size 0x4
        u32 flags_ef8_word;

        struct {            // size 0x4
            u8 ai_flags;    // 0x0ef8
            u8 unknown_ef9; // 0x0ef9
            u8 field_efa;   // 0x0efa
            u8 field_efb;   // 0x0efb
        };
    }; // 0x0ef8

    void *can_use_object; // 0x0efc

    union { // size 0x4

        struct { // size 0x4
            /* what can_use_object is used for (GameObjectSetCanUse) */
            u8 use_action;        // 0x0f00
            u8 use_action_frames; // 0x0f01
            u8 unknown_f02[0x2];  // 0x0f02
        };

        u32 use_action_word;
    }; // 0x0f00

    union { // size 0x4
        f32 use_action_parameter;
        u32 use_action_parameter_word;
    }; // 0x0f04

    i32 route_frame_state; // 0x0f08
    f32 big_jump_height;   // 0x0f0c
    f32 offscreen_time;    // 0x0f10

    union { // size 0x4
        u32 unknown_f14;
        AILOCATOR *doomed_escape_locator;
    }; // 0x0f14

    NUVEC target_velocity;                     // 0x0f18
    NUVEC surface_normal;                      // 0x0f24
    NUVEC facing_direction;                    // 0x0f30
    NUHGOBJ_JOINT_OVERRIDE joint_overrides[3]; // 0x0f3c
    NUVEC *head_target;                        // 0x0fd8
    NUVEC head_target_position;                // 0x0fdc
    f32 head_target_timer;                     // 0x0fe8
    f32 head_target_delay;                     // 0x0fec
    f32 character_bottom;                      // 0x0ff0
    f32 character_top;                         // 0x0ff4
    f32 collision_scale;                       // 0x0ff8
    f32 collision_radius_unscaled;             // 0x0ffc
    f32 spawn_protection_timer;                // 0x1000
    f32 collision_y_scale;                     // 0x1004
    f32 death_timer;                           // 0x1008
    f32 death_delay;                           // 0x100c
    f32 invulnerable_timer;                    // 0x1010
    f32 reflection_height;                     // 0x1014
    f32 vehicle_hit_timer;                     // 0x1018
    f32 ai_update_distance;                    // 0x101c
    f32 shadow_opacity;                        // 0x1020
    f32 shadow_radius;                         // 0x1024
    f32 hover_height_override;                 // 0x1028
    f32 collision_scale_override;              // 0x102c
    f32 terrain_impact_speed;                  // 0x1030
    f32 animation_speed_multiplier;            // 0x1034
    f32 pod_boost_timer;                       // 0x1038
    f32 fall_acceleration_timer;               // 0x103c
    struct CABLE_s *cable;                     // 0x1040
    u32 flags_1044;                            // 0x1044
    u32 layer_mask;                            // 0x1048
    u32 extra_layer_mask;                      // 0x104c

    union { // size 0x2
        i16 terrain_contact_mask;
        u16 lift_clear_state;
    }; // 0x1050

    u16 shadow_pitch;            // 0x1052
    u16 shadow_roll;             // 0x1054
    u16 surface_pitch;           // 0x1056
    u16 surface_roll;            // 0x1058
    u16 shadow_joint_mask;       // 0x105a
    u16 tilt_target_pitch;       // 0x105c
    u16 tilt_target_roll;        // 0x105e
    u16 previous_movement_angle; // 0x1060
    u16 attract_count;           // 0x1062
    i16 id;                      // 0x1064
    i16 route_character_id;      // 0x1066

    union { // size 0x2
        u16 reflection_x;
        i16 route_suit_index;
    }; // 0x1068

    union { // size 0x2
        i16 portal_room;
        u16 reflection_z;
    }; // 0x106a

    i16 terrain_platform_id;  // 0x106c
    i16 excluded_platform_id; // 0x106e
    i16 level_object_index;   // 0x1070

    union { // size 0x6
        u8 unknown_1072[6];
        u8 ai_frame_event;
        u8 input_flags; /* also the AI grapple trigger: 1 toward the ground position, 2 away */
        INDY_GUIDELINE_STATE indy_guideline_state;
    }; // 0x1072

    u8 contact_count;    // 0x1078
    u8 use_model_origin; // 0x1079

    i8 movement_mode; // 0x107a

    u8 reflection_enabled; // 0x107b

    u8 reflection_active;    // 0x107c
    u8 joint_override_count; // 0x107d

    u8 max_hitpoints;        // 0x107e
    i8 current_hp;           // 0x107f
    i8 head_target_priority; // 0x1080
    u8 route_start_index;    // 0x1081
    u8 helmet;               // 0x1082
    /* hits this attacker has landed (ObjHitObj) */
    u8 attack_count;       // 0x1083
    u8 one_at_once_player; // 0x1084
    u8 attack_override;    // 0x1085
    u8 helper_type;        // 0x1086
    u8 helper_wait;        // 0x1087
    u8 helper_retry_delay; // 0x1088
    u8 route_search_index; // 0x1089
    u8 unknown_108a[2];    // 0x108a

    union { // size 0x4

        struct {                // size 0x4
            u8 unknown_108c[4]; // 0x108c
        };

        u32 creature_flags;
        struct ai_helper_slot_s *indy_connection_helper;
    }; // 0x108c

    union { // size 0x4

        struct {                // size 0x4
            u8 unknown_1090[2]; // 0x1090
            u8 unknown_1092;    // 0x1092
            u8 unknown_1093;    // 0x1093
        };

        f32 special_move_timer;
    }; // 0x1090

    union { // size 0x4

        struct {                // size 0x4
            u8 unknown_1094;    // 0x1094
            u8 unknown_1095;    // 0x1095
            u8 unknown_1096[2]; // 0x1096
        };

        struct AIPATHNODE *special_move_source;
    }; // 0x1094

    union { // size 0xc

        struct {                  // size 0xc
            u32 unknown_1098;     // 0x1098
            u32 unknown_109c;     // 0x109c
            u8 unknown_10a0[0x4]; // 0x10a0
        };

        NUVEC special_move_look_position;
    }; // 0x1098
    struct gameobject_s *opponent;                // 0x10a4
    struct gameobject_s *last_attacker;           // 0x10a8
    struct snake_body_s *snake_body;              // 0x10ac
    void (*move_override)(struct gameobject_s *); // 0x10b0

    union { // size 0x4
        u8 unknown_10b4[4];
        struct climb_slot_s *indy_climb;
    }; // 0x10b4

    f32 ai_elapsed_time;                          // 0x10b8
    NUVEC ai_update_position;                     // 0x10bc
    f32 ai_vertical_velocity;                     // 0x10c8
    struct gizforce_s *gizforce_target;           // 0x10cc
    struct gameanimobj_s *gizforce_target_object; // 0x10d0
    struct AITRIGGERSET_s *active_trigger_set;    // 0x10d4
} GAMEOBJECT;

i32 QuickNewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags, f32 max_distance, f32 step);

typedef struct player_coin_packet_s { // size 0x10
    u32 coins;                        // 0x0
    f32 scale;                        // 0x4
    i16 last_coin;                    // 0x8
    u8 multiplier;                    // 0xa
    u8 unknown_0b;                    // 0xb
    f32 multiplier_time;              // 0xc
} PLAYER_COIN_PACKET;

typedef struct player_force_los_slot_s { // size 0x630
    u32 clear_bits[12];                  // 0x000
    u32 queried_at[384];                 // 0x030
} PLAYER_FORCE_LOS_SLOT;

typedef struct BATARANG_TARGET_s { // size 0x14
    void *object;                  // 0x00
    u8 type;                       // 0x04
    u8 lost;                       // 0x05
    u16 reserved_06_word;          // 0x06

    union { // size 0xc
        u8 reserved_08[12];
        NUVEC fallback_position;
    }; // 0x08
} BATARANG_TARGET_s;

#pragma pack(push, 1)

typedef struct BATARANG_FLIGHT_STATE { // size 0x7
    u8 in_flight;                      // 0x0
    u8 current_target;                 // 0x1
    u8 reserved_7f;                    // 0x2
    f32 flight_time;                   // 0x3
} BATARANG_FLIGHT_STATE;

typedef struct BATARANG_RICOCHET_STATE { // size 0x6
    i8 count;                            // 0x0
    u8 flags;                            // 0x1
    f32 timer;                           // 0x2
} BATARANG_RICOCHET_STATE;

#pragma pack(pop)

typedef struct player_batarang_slot_s { // size 0xb4

    union { // size 0xb4
        u8 unknown_00[0xb4];

        struct { // size 0xb4

            union { // size 0x7c
                u8 targeting_reserved_00[0x7c];

                struct {                          // size 0x7c
                    BATARANG_TARGET_s targets[5]; // 0x00
                    NUVEC position;               // 0x64
                    NUVEC velocity;               // 0x70
                };
            }; // 0x00

            u8 active; // 0x7c

            union { // size 0x7
                u8 targeting_reserved_7d[7];
                BATARANG_FLIGHT_STATE flight_state;
            }; // 0x7d

            struct gameobject_s *owner; // 0x84
            NUVEC sight_position;       // 0x88
            NUVEC sight_velocity;       // 0x94

            union { // size 0xc
                u8 targeting_reserved_a0[12];
                NUVEC ricochet_normal;
            }; // 0xa0

            i16 cooldown; // 0xac

            union { // size 0x6
                u8 targeting_reserved_ae[6];
                BATARANG_RICOCHET_STATE ricochet_state;
            }; // 0xae
        };
    }; // 0x00
} PLAYER_BATARANG_SLOT;

struct PLAYERPACKET;
struct NUHGOBJ_JOINT_OVERRIDE;
struct animpacket_s;

typedef struct characterdata_s {                    // size 0x4c
    i32 name_id;                                    // 0x00
    u32 model_flags;                                // 0x04
    char *dir;                                      // 0x08
    char *name;                                     // 0x0c
    struct CHARACTERANIM_CONFIG *animations;        // 0x10
    u16 animation_count;                            // 0x14
    u8 field6_0x16;                                 // 0x16
    u8 field7_0x17;                                 // 0x17
    void (*move_fn)(struct gameobject_s *);         // 0x18
    void (*animate_fn)(struct gameobject_s *);      // 0x1c
    void (*post_animate_fn)(struct gameobject_s *); // 0x20
    PLAYERCHARACTERCONFIG *game_character;          // 0x24
    struct CHARACTER_EFFECT_CONFIG *effects;        // 0x28
    f32 scaled_radius;                              // 0x2c
    f32 collision_radius;                           // 0x30
    f32 bottom;                                     // 0x34
    f32 top;                                        // 0x38
    f32 model_scale;                                // 0x3c
    u8 flags;                                       // 0x40
    u8 unknown_0041;                                // 0x41
    i16 icon_model;                                 // 0x42
    /* APICHARACTERDATA.ai_path_capabilities */
    u32 ai_path_capabilities; // 0x44
    /* cleared by ConfigureCharacterList, otherwise unused */
    u32 extra_flags; // 0x48
} CHARACTERDATATcs;

typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

struct gameanimobj_s;
struct gameanimobjpool_s;

typedef struct bolt_s {         // size 0x138
    struct BOLTTYPE_s *type;    // 0x000
    struct gameobject_s *owner; // 0x004
    NUMTX orientation;          // 0x008
    NUMTX effect_orientation;   // 0x048
    NUVEC position;             // 0x088
    NUVEC previous_position;    // 0x094
    NUVEC velocity;             // 0x0a0
    NUVEC direction;            // 0x0ac
    NUVEC ray_end;              // 0x0b8
    f32 scale;                  // 0x0c4
    f32 time;                   // 0x0c8
    f32 speed;                  // 0x0cc
    f32 lifetime;               // 0x0d0
    f32 radius;                 // 0x0d4
    f32 collision_radius;       // 0x0d8
    f32 ray_time;               // 0x0dc
    f32 ray_radius;             // 0x0e0
    f32 floor_height;           // 0x0e4
    f32 reflection_height;      // 0x0e8
    f32 acceleration_y;         // 0x0ec

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u32 : 9;                // 0x0f0:0
            u32 single_point : 1;   // 0x0f0:9 the collision points are the position alone, not a line along the bolt
            u32 : 2;                // 0x0f0:10
            u32 faces_velocity : 1; // 0x0f0:12 turned along the velocity whenever it changes
        };
    }; // 0x0f0

    u16 surface_x_rotation; // 0x0f4
    u16 surface_z_rotation; // 0x0f6
    u16 hit_flags;          // 0x0f8

    union { // size 0x2
        i16 hit_platform;
        u16 hit_platform_id;
    }; // 0x0fa

    i16 hit_debris;              // 0x0fc
    i16 hit_part_debris;         // 0x0fe
    u8 active;                   // 0x100
    u8 type_id;                  // 0x101
    u8 drawn;                    // 0x102
    u8 index;                    // 0x103
    i8 impact_surface;           // 0x104
    i8 owner_surface;            // 0x105
    NUVEC bounds_min;            // 0x108
    NUVEC bounds_max;            // 0x114
    NUVEC hit_normal;            // 0x120
    NUVEC dogfight_hit_position; // 0x12c
} BOLT;

struct APIOBJECTSYS;
struct gameanimsys_s;

typedef struct BOLTTYPE_s { // size 0xa4
    char name[16];          // 0x00
    f32 speed;              // 0x10
    f32 lifetime;           // 0x14
    f32 acceleration_y;     // 0x18
    f32 radius;             // 0x1c
    f32 scale;              // 0x20
    f32 grow_time;          // 0x24

    union { // size 0x10

        struct {                   // size 0x10
            i32 unknown_28;        // 0x28
            i32 hit_debris_packed; // 0x2c
            i32 unknown_30;        // 0x30
            i32 unknown_34;        // 0x34
        };

        struct {                         // size 0x10
            i16 object_ids[3];           // 0x28
            i16 debris_id;               // 0x2e
            i16 moving_debris[2];        // 0x30
            u16 moving_debris_counts[2]; // 0x34
        };
    }; // 0x28

    i16 hit_part_debris;                                           // 0x38
    i16 unknown_3a;                                                // 0x3a
    u8 damage;                                                     // 0x3c
    i8 reflect_type;                                               // 0x3d
    u16 unknown_3e;                                                // 0x3e
    i32 spread;                                                    // 0x40
    void (*init_callback)(struct bolt_s *bolt);                    // 0x44
    void (*update_callback)(struct bolt_s *bolt);                  // 0x48
    void (*end_callback)(struct bolt_s *bolt);                     // 0x4c
    void (*ricochet_callback)(struct bolt_s *bolt, NUVEC *normal); // 0x50
    f32 (*scale_callback)(struct bolt_s *bolt);                    // 0x54

    union { // size 0x4
        const char *shoot_sound;
        void *unknown_58;
    }; // 0x58

    union { // size 0x4
        const char *hit_sound;
        void *unknown_5c;
    }; // 0x5c

    u32 flags_60; // 0x60

    union { // size 0x2
        i16 shoot_sfx;
        i16 shoot_sound_id;
    }; // 0x64

    union { // size 0x2
        i16 fly_sfx;
        i16 hit_sound_id;
    }; // 0x66

    struct nuhspecial_s object_special;           // 0x68
    struct nuhspecial_s glow_special;             // 0x74
    struct nuhspecial_s reference_object_special; // 0x80
    struct nuhspecial_s reference_glow_special;   // 0x8c
    struct nuhspecial_s shadow_special;           // 0x98
} BOLTTYPE;

extern "C" void APIObjectLOSChecks(APIOBJECTSYS *system, i32 checks, i32 source_count, APIOBJECT **sources, i32 target_count,
                                   APIOBJECT **targets, f32 ray_step) {
    i32 source_visible;
    i32 target_visible;
    i32 initial_target;
    i32 initial_source;
    APIOBJECT *target;
    APIOBJECT *source;
    i32 target_index;
    i32 source_index;
    NUVEC difference;
    f32 distance_squared;
    f32 source_range;
    f32 target_range;
    if (system == NULL || checks == 0 || source_count == 0 || target_count == 0) {
        goto done;
    }
    if (system->los_cursor_208 >= source_count) {
        system->los_cursor_208 = 0;
        ++system->los_cursor_20c;
    }
    if (system->los_cursor_20c >= target_count) {
        system->los_cursor_20c = 0;
    }
    initial_target = system->los_cursor_20c;
    initial_source = system->los_cursor_208;
    do {
        target = targets[system->los_cursor_20c];
        target_index = target->object_id;
        do {
            source = sources[system->los_cursor_208];
            source_index = source->object_id;
            NuVecSub(&difference, &target->collision_position, &source->collision_position);
            distance_squared = difference.z * difference.z + (difference.x * difference.x + difference.y * difference.y);
            source_range = source->view_distance + target->ai_visibility_extension;
            target_range = target->view_distance + source->ai_visibility_extension;
            if ((source->flags_low & 0x200)) {
                source_visible = 1;
            } else if (((source->flags_low & 0x8000) || (target->flags_low & 0x8000)) &&
                       (system->line_of_sight[source_index] & ((u64)1 << target->object_id)) != 0 &&
                       distance_squared < source_range * source_range) {
                source_visible = 1;
            } else if (distance_squared < source_range * source_range &&
                       difference.y - target->bounds_half_height < source->max_view_height &&
                       difference.y + target->bounds_half_height > source->min_view_height) {
                source_visible = 1;
            } else {
                source_visible = 0;
            }
            if ((target->flags_low & 0x200)) {
                target_visible = 1;
            } else if (((target->flags_low & 0x8000) || (source->flags_low & 0x8000)) &&
                       (system->line_of_sight[target_index] & ((u64)1 << source->object_id)) != 0 &&
                       distance_squared < target_range * target_range) {
                target_visible = 1;
            } else if (distance_squared < target_range * target_range &&
                       -difference.y - source->bounds_half_height < target->max_view_height &&
                       source->bounds_half_height - difference.y > target->min_view_height) {
                target_visible = 1;
            } else {
                target_visible = 0;
            }
            if ((source_visible | target_visible) != 0) {
                if ((system->flags & 1) || (target->flags_low & 0x400) || (source->flags_low & 0x400)) {
                    if (source_visible != 0) {
                        system->line_of_sight[source_index] |= (u64)1 << target_index;
                    } else {
                        system->line_of_sight[source_index] &= ~((u64)1 << target_index);
                    }
                    if (target_visible != 0) {
                        system->line_of_sight[target_index] |= (u64)1 << source_index;
                    } else {
                        system->line_of_sight[target_index] &= ~((u64)1 << source_index);
                    }
                } else if (QuickNewRayCast(&source->collision_position, &difference, 0.0f, 0, 100.0f, ray_step) == 0) {
                    if (source_visible != 0) {
                        system->line_of_sight[source_index] |= (u64)1 << target_index;
                    } else {
                        system->line_of_sight[source_index] &= ~((u64)1 << target_index);
                    }
                    if (target_visible != 0) {
                        system->line_of_sight[target_index] |= (u64)1 << source_index;
                    } else {
                        system->line_of_sight[target_index] &= ~((u64)1 << source_index);
                    }
                } else {
                    if (source_visible != 0 && (source->flags_low & 0x400)) {
                        system->line_of_sight[source_index] |= (u64)1 << target_index;
                    } else {
                        system->line_of_sight[source_index] &= ~((u64)1 << target_index);
                    }
                    if (target_visible != 0 && (target->flags_low & 0x400)) {
                        system->line_of_sight[target_index] |= (u64)1 << source_index;
                    } else {
                        system->line_of_sight[target_index] &= ~((u64)1 << source_index);
                    }
                }
            } else {
                system->line_of_sight[target_index] &= ~((u64)1 << source_index);
                system->line_of_sight[source_index] &= ~((u64)1 << target_index);
            }
            ++system->los_cursor_208;
            --checks;
            if (checks == 0) {
                goto done;
            }
            if (initial_source == system->los_cursor_208 && initial_target == system->los_cursor_20c) {
                goto done;
            }
        } while (system->los_cursor_208 < source_count);
        system->los_cursor_208 = 0;
        ++system->los_cursor_20c;
        if (system->los_cursor_20c >= target_count) {
            system->los_cursor_20c = 0;
        }
        if (system->los_cursor_208 == initial_source && initial_target == system->los_cursor_20c) {
            goto done;
        }
    } while (checks != 0);
done:;
}

static void FUN_007ac1a0(Unk58ce30Obj *a, Unk58ce30Obj *b) {
    // The equal-speed case uses the pair the other way round (stack slots).
    f32 u;
    f32 v;
    u16 angle = (u16)(i32)(NuRandFloat() * 65536.0);
    if (a->bit1 && !b->bit1) {
        u = FUN_007aada0(angle) * 4.0;
        b->f68 = u;
        v = FUN_007aada0(angle + 0x4000) * 4.0;
        b->f70 = v;
        b->f200 = u;
        b->f208 = v;
        a->f200 = a->f68;
        a->f208 = a->f70;
    } else if (!a->bit1 && b->bit1) {
        u = FUN_007aada0(angle) * 4.0;
        a->f68 = u;
        v = FUN_007aada0(angle + 0x4000) * 4.0;
        a->f70 = v;
        a->f200 = u;
        a->f208 = v;
        b->f200 = b->f68;
        b->f208 = b->f70;
    } else {
        v = FUN_007aada0(angle) * 2.0f;
        a->f68 = v;
        u = FUN_007aada0(angle + 0x4000) * 2.0f;
        a->f70 = u;
        a->f200 = v;
        a->f208 = u;
        b->f68 = -v;
        b->f70 = -a->f70;
        b->f200 = b->f68;
        b->f208 = b->f70;
    }
}

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_007aa950(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static f32 FUN_007aada0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

struct APIOBJECT_s;
extern i32 g_unk00ec683c;
extern f32 (*g_unk01059808)(f32, f32, f32);

i32 FUN_007ac320(APIOBJECT_s *first_api, APIOBJECT_s *second_api) {
    GameObject_s *second = (GameObject_s *)second_api;
    f32 value;
    f32 distance = 0.0f;
    i32 already_touching;
    GameObject_s *first = (GameObject_s *)first_api;
    f32 first_weight = 0.0f;
    NUVEC *first_position = &first->v98;
    NUVEC *second_position = &second->v98;
    f32 first_dot;
    f32 second_dot;
    NUVEC normal;
    NUVEC first_component;
    NUVEC second_component;
    NUVEC average;
    f32 second_speed;
    f32 first_speed;
    f32 second_weight;
    if ((U64_PAIR(first->collide_with) & U64_PAIR(second->collide_mask)) != 0 ||
        (U64_PAIR(second->collide_with) & U64_PAIR(first->collide_mask)) != 0) {
        already_touching = 1;
    } else {
        already_touching = 0;
    }
    U64_PAIR(first->collide_with) |= U64_PAIR(second->collide_mask);
    U64_PAIR(second->collide_with) |= U64_PAIR(first->collide_mask);
    value = first->scaled_radius + second->scaled_radius;
    if (value > 0.0f) {
        first_weight = first->scaled_radius / value * 2.0f;
        second_weight = 2.0f - first_weight;
    } else {
        first_weight = second_weight = 1.0f;
    }
    if (g_unk00ec683c > distance && ((first->flags1f8 & 0x100000) != 0 || (second->flags1f8 & 0x100000) != 0) && g_unk01059808 != 0) {
        f32 dx = second->position.x - first->position.x;
        f32 dz = second->position.z - first->position.z;
        u16 angle = (u16)(i32)((dx == 0.0f && dz == 0.0f) ? NuRandFloat() * 65536.0 : NuAtan2D(dx, dz));
        NUVEC push;
        push.x = FUN_007aada0(angle) * 1.5;
        push.z = FUN_007aada0(angle + 0x4000) * 1.5;
        if (!second->dont_push) {
            second->velocity.x = g_unk01059808(second->velocity.x, push.x, 10.0f);
            second->velocity.z = g_unk01059808(second->velocity.z, push.z, 10.0f);
            ((Unk58ce30Obj *)second)->f200 = second->velocity.x;
            ((Unk58ce30Obj *)second)->f208 = second->velocity.z;
        }
        if (!first->dont_push) {
            first->velocity.x = g_unk01059808(first->velocity.x, -push.x, 10.0f);
            first->velocity.z = g_unk01059808(first->velocity.z, -push.z, 10.0f);
            ((Unk58ce30Obj *)first)->f200 = first->velocity.x;
            ((Unk58ce30Obj *)first)->f208 = first->velocity.z;
        }
        return already_touching ? 1 : 2;
    }
    if (already_touching == 0) {
        if ((first->flags1f8 & 0x80) != 0) {
            return 2;
        }
        if ((second->flags1f8 & 0x80) != 0) {
            return 2;
        }
        if (NuFabs(second_position->x - first_position->x) < (f64)0.0001f &&
            NuFabs(second_position->z - first_position->z) < (f64)0.0001f && NuFabs(first->previous_velocity.x) < (f64)0.0001f &&
            NuFabs(first->previous_velocity.z) < (f64)0.0001f && NuFabs(second->previous_velocity.x) < (f64)0.0001f &&
            NuFabs(second->previous_velocity.z) < (f64)0.0001f) {
            FUN_007ac1a0((Unk58ce30Obj *)first, (Unk58ce30Obj *)second);
            return 2;
        }
        normal.x = second_position->x - first_position->x;
        normal.z = second_position->z - first_position->z;
        distance = FUN_007aa990(normal.x * normal.x + normal.z * normal.z);
        if (distance == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / distance;
        }
        normal.x *= value;
        normal.z *= value;
        first_speed =
            FUN_007aa990(first->previous_velocity.x * first->previous_velocity.x + first->previous_velocity.z * first->previous_velocity.z);
        if (first_speed == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / first_speed;
        }
        first_component.x = first->previous_velocity.x * value;
        first_component.z = first->previous_velocity.z * value;
        second_speed = FUN_007aa990(second->previous_velocity.x * second->previous_velocity.x +
                                    second->previous_velocity.z * second->previous_velocity.z);
        if (second_speed == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / second_speed;
        }
        second_component.x = second->previous_velocity.x * value;
        second_component.z = second->previous_velocity.z * value;
        first_dot = first_component.x * normal.x + first_component.z * normal.z;
        second_dot = second_component.x * normal.x + second_component.z * normal.z;
        value = first_dot * first_speed;
        first_component.x = normal.x * value;
        first_component.z = normal.z * value;
        value = second_dot * second_speed;
        second_component.x = normal.x * value;
        second_component.z = normal.z * value;
        if (first->dont_push && !second->dont_push) {
            second->velocity.x += (first_component.x - second_component.x) * first_weight * 2.0;
            second->velocity.z += (first_component.z - second_component.z) * first_weight * 2.0;
        } else if (!first->dont_push && second->dont_push) {
            first->velocity.x += (second_component.x - first_component.x) * second_weight * 2.0;
            first->velocity.z += (second_component.z - first_component.z) * second_weight * 2.0;
        } else {
            first->velocity.x += (second_component.x - first_component.x) * second_weight;
            first->velocity.z += (second_component.z - first_component.z) * second_weight;
            second->velocity.x += (first_component.x - second_component.x) * first_weight;
            second->velocity.z += (first_component.z - second_component.z) * first_weight;
        }
        ((Unk58ce30Obj *)first)->f200 = first->velocity.x;
        ((Unk58ce30Obj *)first)->f208 = first->velocity.z;
        ((Unk58ce30Obj *)second)->f200 = second->velocity.x;
        ((Unk58ce30Obj *)second)->f208 = second->velocity.z;
        return 2;
    }
    if ((first->flags1f8 & 0x80) != 0) {
        return 1;
    }
    if ((second->flags1f8 & 0x80) != 0) {
        return 1;
    }
    if (NuFabs(second_position->x - first_position->x) < (f64)0.0001f && NuFabs(second_position->z - first_position->z) < (f64)0.0001f &&
        NuFabs(first->previous_velocity.x) < (f64)0.0001f && NuFabs(first->previous_velocity.z) < (f64)0.0001f &&
        NuFabs(second->previous_velocity.x) < (f64)0.0001f && NuFabs(second->previous_velocity.z) < (f64)0.0001f) {
        FUN_007ac1a0((Unk58ce30Obj *)first, (Unk58ce30Obj *)second);
        return 1;
    }
    average.x = 0.5 * (first->previous_velocity.x + second->previous_velocity.x);
    average.z = 0.5 * (first->previous_velocity.z + second->previous_velocity.z);
    if (first_position->x != second_position->x || first_position->z != second_position->z) {
        normal.x = second_position->x - first_position->x;
        normal.z = second_position->z - first_position->z;
        value = FUN_007aa950(1.0f, FUN_007aa990(normal.x * normal.x + normal.z * normal.z));
        normal.x *= value;
        normal.z *= value;
        if (normal.x == 0.0f && normal.z == 0.0f) {
            FUN_007ac1a0((Unk58ce30Obj *)first, (Unk58ce30Obj *)second);
            return 1;
        }
        value = FUN_007aa990(average.x * average.x + average.z * average.z);
        if (value < MINFORCEAPART) {
            value = MINFORCEAPART;
        } else if (value > MAXFORCEAPART) {
            value = MAXFORCEAPART;
        }
        value = value * (3.0 / 2.1f);
        normal.x *= value;
        normal.z *= value;
        if (first->dont_push && !second->dont_push) {
            second->velocity.x = average.x + normal.x * 2.0;
            second->velocity.z = average.z + normal.z * 2.0;
        } else if (!first->dont_push && second->dont_push) {
            first->velocity.x = average.x - normal.x * 2.0;
            first->velocity.z = average.z - normal.z * 2.0;
        } else {
            first->velocity.x = average.x - normal.x;
            first->velocity.z = average.z - normal.z;
            second->velocity.x = average.x + normal.x;
            second->velocity.z = average.z + normal.z;
        }
        ((Unk58ce30Obj *)first)->f200 = first->velocity.x;
        ((Unk58ce30Obj *)first)->f208 = first->velocity.z;
        ((Unk58ce30Obj *)second)->f200 = second->velocity.x;
        ((Unk58ce30Obj *)second)->f208 = second->velocity.z;
    }
    return 1;
}

i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *str);
void lij1_fn_0058bda0(...);

struct ACTIONINFO_s {
    char *name; // 0x0
    u32 flags;  // 0x4
};

extern ACTIONINFO_s *APIActionInfo;

struct EXTRAACTIONDATA_s {
    char *name; // 0x0
    i32 action; // 0x4
};

extern EXTRAACTIONDATA_s *APIExtraActionData;

i32 ActionFromName(const char *name) {
    i32 action;
    EXTRAACTIONDATA_s *extra;

    if ((*(APICHARACTERSYS_s **)&apicharsys) == NULL) {
        return -1;
    }
    if (APIActionInfo != NULL) {
        for (action = 0; action < (*(APICHARACTERSYS_s **)&apicharsys)->model_id_capacity; ++action) {
            if (NuStrICmp(APIActionInfo[action].name, name) == 0) {
                return action;
            }
        }
    }
    if (APIExtraActionData != NULL) {
        for (extra = APIExtraActionData; extra->name != NULL; ++extra) {
            if (NuStrICmp(extra->name, name) == 0) {
                return extra->action;
            }
        }
    }
    return -1;
}

struct NUFPAR {
    u8 pad00[0x910];
    char *word_buffer_ptr; // 0x910
};

nufpar_s *NuFParCreate(char *filename);
i32 NuFParGetLine(nufpar_s *parser);
i32 NuFParGetWord(nufpar_s *parser);
void NuFParDestroy(nufpar_s *parser);

CHARACTERDATA *ConfigureCharacterList(char *file, VARIPTR *buffer_start, VARIPTR *buffer_end, i32 maximum, i32 *count_out, i32 game_stride,
                                      void **game_data_out) {
    NUFPAR *parser;
    CHARACTERDATA *first;
    CHARACTERDATA *current;
    i16 directory_offsets[500];
    i16 filename_offsets[500];
    char strings[10000];
    i32 count;
    i32 offset;
    i32 inside;
    i32 index;
    i32 length;
    parser = (NUFPAR *)NuFParCreate(file);
    if (parser == NULL) {
        lij1_fn_0058bda0(file);
    }
    if (maximum > 500) {
        maximum = 500;
    }
    buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
    first = (CHARACTERDATA *)buffer_start->void_ptr;
    current = first;
    count = 0;
    memset(strings, 0, sizeof(strings));
    strings[0] = 0;
    offset = 0;
    inside = 0;
    while (NuFParGetLine((nufpar_s *)parser) != 0) {
        NuFParGetWord((nufpar_s *)parser);
        if (*parser->word_buffer_ptr == 0) {
            continue;
        }
        if (inside != 0) {
            if (NuStrICmp(parser->word_buffer_ptr, "char_end") == 0) {
                inside = 0;
                if (directory_offsets[count] != -1 && filename_offsets[count] != -1) {
                    ++count;
                    ++current;
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "dir") == 0) {
                if (NuFParGetWord((nufpar_s *)parser) != 0) {
                    length = NuStrLen(parser->word_buffer_ptr);
                    if (offset + length + 1 < 10000) {
                        NuStrICmp(strings + offset, parser->word_buffer_ptr);
                        directory_offsets[count] = (i16)offset;
                        offset += length + 1;
                    }
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "file") == 0) {
                if (NuFParGetWord((nufpar_s *)parser) != 0) {
                    length = NuStrLen(parser->word_buffer_ptr);
                    if (offset + length + 1 < 10000) {
                        NuStrICmp(strings + offset, parser->word_buffer_ptr);
                        filename_offsets[count] = (i16)offset;
                        offset += length + 1;
                    }
                }
            }
        } else if (NuStrICmp(parser->word_buffer_ptr, "char_start") == 0 && count < maximum) {
            inside = 1;
            directory_offsets[count] = filename_offsets[count] = -1;
            current->name_id = -1;
            current->model_flags = 0;
            current->dir = NULL;
            current->name = NULL;
            current->animations = NULL;
            current->animation_count = 0;
            current->move_fn = NULL;
            current->animate_fn = NULL;
            current->post_animate_fn = NULL;
            current->game_character = NULL;
            current->effects = NULL;
            current->scaled_radius = 1.0f;
            current->collision_radius = 0.5f;
            current->bottom = -0.5f;
            current->top = 0.5f;
            current->model_scale = 1.0f;
            current->icon_model = -1;
            current->ai_path_capabilities = 0;
            current->extra_flags = 0;
        }
    }
    NuFParDestroy((nufpar_s *)parser);
    if (count > 0) {
        buffer_start->void_ptr = current;
        memcpy(buffer_start->void_ptr, strings, (u32)offset);
        for (index = 0; index < count; ++index) {
            first[index].dir = (char *)buffer_start->void_ptr + directory_offsets[index];
            first[index].name = (char *)buffer_start->void_ptr + filename_offsets[index];
        }
        buffer_start->addr = (buffer_start->addr + offset + 3u) & ~3u;
        if (game_stride > 0) {
            if (game_data_out != NULL) {
                *game_data_out = buffer_start->void_ptr;
            }
            for (index = 0; index < count; ++index) {
                first[index].game_character = buffer_start->void_ptr;
                buffer_start->addr += game_stride;
            }
        }
        buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
        if (count_out != NULL) {
            *count_out = count;
        }
        return first;
    }
    lij1_fn_0058bda0(file);
    return NULL;
}
