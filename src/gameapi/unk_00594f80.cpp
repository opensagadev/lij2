// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct AIGROUP_s;
struct AILOCATOR_s;
struct AIPATHCNX_s;
struct AIPATH_s;
struct AISYS_s;
struct APIDEBRISENTRY_s;
struct AREADATA_s;
struct AddPartLightData;
struct BlowupTarget_s;
struct CABLE_s;
struct CONTEXTOPPONENT_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct GIZTORPMACHINESYS_s;
struct GravityLevel;
struct JBolt;
struct JCreature;
struct JNearest;
struct JPull;
struct JTube;
struct MoveCharConfig;
struct MoveGlowPart;
struct MoveThrowForce;
struct NUDISPLAYSPECIAL;
struct NetCharView;
struct NuDynamicLight;
struct Obj005dfb50;
struct Unk0042f410Obj;
struct Unk43d5b0;
struct Unk4cd9a0Area;
struct Unk4cd9a0Sys;
struct Unk_CharAnimConfig;
struct Unk_GameObject1144;
struct Unk_GameObject50_0c;
struct Unk_WorldInfo5220;
struct nudisplay_list_s;
struct nugobject_s;
struct nugspline_s;
struct nuinstance_s;
struct nuinstanim_s;
struct numtl_s;
struct nupad_s;
struct CONTEXTOPPONENT_s;
typedef struct nugscn_instance_bounds_s NUGSCN_INSTANCE_BOUNDS;
typedef struct nulistlnk_s NULISTLNK;
struct NetCharView;
struct Obj005dfb50;
typedef struct SOCK_s SOCK;
struct Unk0042f410Obj;
struct Unk43d5b0;
struct nupad_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

typedef struct nuvisibilityresult_s {                   // size 0x2c
    i32 instance_count;                                 // 0x00
    struct nuvisioctree_s *octree;                      // 0x04
    struct nugscn_s *source_scene;                      // 0x08
    struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
    u8 unknown_10[4];                                   // 0x10
    struct visibility_instance_tree_s *instance_tree;   // 0x14
    void *portal_marker;                                // 0x18
    u8 *portal_bits;                                    // 0x1c
    u8 *clip_results;                                   // 0x20
    u8 *instance_tree_bits;                             // 0x24
    u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

typedef struct nugscn_s {                                      // size 0x20c
    i32 *texture_ids;                                          // 0x000
    i32 texture_count;                                         // 0x004
    struct nutexdim_s **textures;                              // 0x008
    struct numtl_s **materials;                                // 0x00c
    i32 material_count;                                        // 0x010
    i32 num_objects;                                           // 0x014
    struct nugobject_s **objects;                              // 0x018, indexed by nuinstance_s::object_index
    i32 num_instances;                                         // 0x01c
    struct nuinstance_s *instances;                            // 0x020
    i32 special_count;                                         // 0x024
    struct nuspecial_s *specials;                              // 0x028
    u32 unknown_002c;                                          // 0x02c
    i32 spline_count;                                          // 0x030
    struct nugspline_s *splines;                               // 0x034
    u32 unknown_0038[2];                                       // 0x038
    struct nugscn_s **additional_scenes;                       // 0x040
    i32 frame_reset_marker;                                    // 0x044
    i16 num_instance_animations;                               // 0x048
    i16 num_instance_animation_data;                           // 0x04a
    struct nuinstanim_s *instance_animations;                  // 0x04c, 0x60 each (EvalAnim2)
    struct numtx_s *instance_animation_matrices;               // 0x050, parallel to 0x04c
    void **instance_animation_data;                            // 0x054
    i32 num_instance_ids;                                      // 0x058
    void *instance_ids;                                        // 0x05c
    i32 num_texture_anims;                                     // 0x060
    struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x064
    u16 *texture_anim_ids;                                     // 0x068
    i32 max_portals;                                           // 0x06c
    struct NUPORTAL *portals;                                  // 0x070
    i32 num_rooms;                                             // 0x074
    struct NUGSCNROOM_s *rooms;                                // 0x078
    u32 unknown_007c[8];                                       // 0x07c
    struct NUPORTAL_FRUSTUM *portal_frusta[16];                // 0x09c
    i32 num_portal_frusta;                                     // 0x0dc
    i32 camera_room;                                           // 0x0e0
    i32 portal_depth;                                          // 0x0e4
    u32 unknown_e8[2];                                         // 0x0e8
    i32 sphere_count;                                          // 0x0f0
    i32 portal_instance_count;                                 // 0x0f4
    struct NUPORTALSPHERE *portal_spheres;                     // 0x0f8
    NUGSCN_INSTANCE_BOUNDS *portal_boxes;                      // 0x0fc
    u32 unknown_100[4];                                        // 0x100
    struct nudisplay_list_s *display_list;                     // 0x110, set once specials became display specials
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

struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_s {
    struct nugscn_s *scene;
    struct nuspecial_s *special;
    struct NUDISPLAYSPECIAL *display_special;
};

struct nuspecial_s {
    unsigned char pad0[0x30];
    struct nuvec_s pos; // 0x30
    unsigned char pad1[0x40 - 0x3c];
    struct nuinstance_s *instance; // 0x40
    char *name;                    // 0x44
    unsigned int flags;            // 0x48, 0x200 = collision
    void *app_data;                // 0x4c
};

struct GameObject_s;
struct PART_s;
typedef void (*PART_ACTION)(PART_s *part);
typedef void (*PART_MOVE)(PART_s *part, f32 elapsed);
typedef i32 (*PART_DRAW)(PART_s *part);
typedef void (*PART_KILL)(PART_s *part, i32 mode);

struct AddPartParams {               // size 0xd8
    NUMTX *matrix;                   // 0x00
    NUVEC *position;                 // 0x04
    NUVEC *velocity;                 // 0x08
    struct GameObject_s *owner;      // 0x0c
    struct GameObject_s *recipient;  // 0x10
    f32 start_radius;                // 0x14
    f32 end_radius;                  // 0x18
    f32 gravity;                     // 0x1c
    f32 bounce;                      // 0x20
    nuhspecial_s *special;           // 0x24
    i32 part_id;                     // 0x28
    u32 flags;                       // 0x2c
    PART_ACTION callback_30;         // 0x30
    PART_MOVE move_fn;               // 0x34
    PART_ACTION deflect_fn;          // 0x38
    PART_ACTION impact_fn;           // 0x3c
    PART_ACTION collision_fn;        // 0x40
    PART_KILL kill_fn;               // 0x44
    PART_ACTION unknown_fn_48;       // 0x48
    PART_ACTION update_fn;           // 0x4c
    PART_ACTION stop_fn;             // 0x50
    PART_ACTION destroy_fn;          // 0x54
    PART_DRAW draw_fn;               // 0x58
    i32 effect_id_5c;                // 0x5c
    i32 *debris_handle;              // 0x60
    i32 trail_effect_a;              // 0x64
    i32 trail_effect_b;              // 0x68
    f32 trail_rate_a;                // 0x6c
    f32 trail_rate_b;                // 0x70
    i32 impact_effect;               // 0x74
    i32 impact_part;                 // 0x78
    i32 kill_effect;                 // 0x7c
    f32 effect_scale;                // 0x80
    i32 word_84;                     // 0x84
    i32 word_88;                     // 0x88
    f32 float_8c;                    // 0x8c
    i32 *lighting_handle;            // 0x90
    i32 lighting_id;                 // 0x94
    f32 lifetime;                    // 0x98
    f32 time_step;                   // 0x9c
    u32 hostility_group;             // 0xa0
    AddPartLightData *lighting_data; // 0xa4
    f32 lighting_scale_x;            // 0xa8
    f32 lighting_scale_y;            // 0xac
    f32 lighting_scale_z;            // 0xb0
    f32 fade_time;                   // 0xb4
    u32 rotation_parameters[6];      // 0xb8
    f32 model_scale;                 // 0xd0
    u8 flicker_flags;                // 0xd4
};

typedef struct nulisthdr_s {
    NULISTLNK *head;
    NULISTLNK *tail;
} NULISTHDR;

typedef struct SOCKROT_s {
    u16 x;
    u16 y;
} SOCKROT;

typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

typedef struct AIPATHINFO_s {
    AIPATH_s *path;
    AIPATHCNX_s *connection;
    u8 direction;
    u8 path_index;

    u16 game_flags;
    u16 next_check;

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        u8 flags;
    };

    f32 distance;
    f32 width;
    u32 unk_0x18; // Batman only: copied as 7 dwords (rep movsd), role unknown
} AIPATHINFO;

typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
    NUVEC position;                          // 0x00
    u16 x_rotation;                          // 0x0c
    u16 z_rotation;                          // 0x0e
    f32 opacity;                             // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

typedef struct CHARACTER_SHADOW_PACKET {    // size 0x64
    CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

struct SPLINEPOS_s {            // size 0x20
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_s position;           // 0x10
    f32 along;                  // 0x1c
};

struct GAMEPAD_s;

struct Unk_GameObject50 {
    u8 pad0[8];
    Unk_CharAnimConfig **animation_configs; // 0x08, indexed by animation

    union {
        Unk_GameObject50_0c *p0c; // 0x0c
        i32 *animations;          // 0x0c, indexed by animation, 0 = none
    };

    u8 pad10[4];
    void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
    u8 pad0[0x14 - 0x0];
    u32 special14[3]; // 0x14
    f32 min_x;        // 0x20
    f32 min_z;        // 0x24
    f32 max_x;        // 0x28
    f32 max_z;        // 0x2c
    u8 pad30[0xa0 - 0x30];
    f32 stop_speed;        // 0xa0
    f32 idle_speed;        // 0xa4
    f32 tiptoe_speed;      // 0xa8
    f32 walk_speed;        // 0xac
    f32 run_speed;         // 0xb0
    f32 backwards_factor;  // 0xb4
    f32 gravity;           // 0xb8
    f32 fbc;               // 0xbc, GameShadow: 0 = ignore hover layer
    f32 jump_speed;        // 0xc0
    f32 jump_duration;     // 0xc4
    f32 jump_height;       // 0xc8
    f32 second_jump_speed; // 0xcc
    u8 pad0d0[0xd4 - 0xd0];
    f32 second_jump_height; // 0xd4
    f32 velocity_seek_rate; // 0xd8
    f32 jump_hold_duration; // 0xdc
    f32 collision_radius;   // 0xe0, GameObjectDimensions (times f152c)
    f32 head_yaw_limit;     // 0xe4
    f32 head_pitch_limit;   // 0xe8
    f32 head_turn_rate;     // 0xec
    f32 lean_max;           // 0xf0
    f32 lean_min;           // 0xf4
    u8 padf8[0x108 - 0xf8];
    f32 turn_rate;             // 0x108
    f32 high_speed_turn_rate;  // 0x10c
    f32 acceleration_time;     // 0x110
    f32 deceleration_time;     // 0x114
    f32 jump_move_speed_scale; // 0x118
    f32 f11c;                  // 0x11c
    f32 shadow_radius;         // 0x120
    u8 pad124[0x128 - 0x124];
    f32 f128; // 0x128
    u8 pad12c[0x130 - 0x12c];
    f32 lean_factor;        // 0x130
    f32 second_lean_factor; // 0x134
    u8 pad138[0x13c - 0x138];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    };

    u8 pad140[0x144 - 0x140];

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    };

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    };

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 21;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    };

    u8 b150; // 0x150, bit 1: Player_HasFastBuild
    u8 pad151[0x164 - 0x151];
    i32 layer_mask_dead; // 0x164
    u32 mask168;         // 0x168
    u8 pad16c[0x174 - 0x16c];
    i32 shadow_locators; // 0x174
    u8 pad178[0x180 - 0x178];
    f32 update_distance[4]; // 0x180
    u8 update_interval[4];  // 0x190
    u8 pad194[0x1a0 - 0x194];
    i16 sfx_die;    // 0x1a0
    i16 sfx_hurt;   // 0x1a2
    i16 sfx_doomed; // 0x1a4
    i16 sfx_grunt;  // 0x1a6
    i16 s1a8;       // 0x1a8
    i16 sfx_shoot;  // 0x1aa
    u16 sfx1ac;     // 0x1ac
    u8 pad1ae[0x1b4 - 0x1ae];
    u16 sfx1b4; // 0x1b4
    u8 pad1b6[0x1ba - 0x1b6];
    i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
    i16 s1bc; // 0x1bc
    i16 s1be; // 0x1be
    i16 s1c0; // 0x1c0
    i16 s1c2; // 0x1c2
    u8 pad1c4[0x1ca - 0x1c4];
    i16 s1ca; // 0x1ca
    u8 pad1cc[0x1d6 - 0x1cc];
    i16 s1d6;             // 0x1d6
    u16 coin_value;       // 0x1d8
    u8 blob_shadow_alpha; // 0x1da
    u8 pad1db[0x1dc - 0x1db];
    u8 b1dc[1]; // 0x1dc
    u8 pad1dd[0x1ec - 0x1dd];
    i8 weapon_joints[4];       // 0x1ec
    i8 weapon_shoot_joints[4]; // 0x1f0
    u8 pad1f4[0x1f8 - 0x1f4];
    i8 locators1f8[2]; // 0x1f8, FUN_005cfc30: start and end point, -1 = none
    u8 pad1fa[0x200 - 0x1fa];
    u8 streak_time; // 0x200
    u8 pad201[0x208 - 0x201];
    i8 b208; // 0x208
    u8 pad209[0x212 - 0x209];
    i8 rocket_locator;       // 0x212
    i8 collision_locator;    // 0x213, GameObjectDimensions: -1 = none
    i8 head_locator;         // 0x214
    i8 model_origin_locator; // 0x215, GameObjectOrigin: -1 = none (saga
                             // model_origin_joint)
    u8 pad216[0x217 - 0x216];
    i8 hat_locator2; // 0x217, LoseHat fallback locator
    i8 hat_locator;  // 0x218
    u8 pad219[0x21a - 0x219];
    i8 ride_locator; // 0x21a
    i8 poo_locator;  // 0x21b
    u8 pad21c[0x21d - 0x21c];
    i8 head_joint;    // 0x21d
    i8 cloak_joint;   // 0x21e
    i8 cloak_joint_2; // 0x21f
    u8 pad220[0x222 - 0x220];
    i8 platform_locator; // 0x222
    u8 pad223[0x226 - 0x223];
    u8 b226;             // 0x226, Action_SetHitPoints default hit points
    u8 shield_hitpoints; // 0x227
    i8 b228;             // 0x228
    i8 b229;             // 0x229
    i8 b22a;             // 0x22a

    union {
        u8 hover_fall_mode; // 0x22b
        i8 b22b;
    };

    i8 b22c; // 0x22c
    i8 b22d; // 0x22d
    i8 b22e; // 0x22e
    i8 b22f; // 0x22f
    u8 pad230[0x236 - 0x230];
    i8 b236; // 0x236
    u8 b237; // 0x237
};

struct Unk_GameObject54 {
    i32 name_id; // 0x00, GameObj_GetName (saga character_data->name_id)

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
        };
    };

    u8 pad8[0xc - 8];
    char *file; // 0x0c
    u8 pad10[0x18 - 0x10];
    void *move_fn; // 0x18
    u8 pad1c[0x24 - 0x1c];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x2c - 0x28];
    f32 radius2c;         // 0x2c, ScaleGameObject: radius before scaling
    f32 collision_radius; // 0x30
    f32 bottom34;         // 0x34, GetTopBot
    f32 top38;            // 0x38, GetTopBot
    f32 model_scale;      // 0x3c
};

struct GameObjectLight_s {
    NuDynamicLight *light;
    u8 pad4[0x2c - 4];
};

struct PLAYERSUSPENSION {
    f32 height;   // 0x0
    f32 velocity; // 0x4
};

struct GameObject_s {
    GameObject_s *objptr;       // 0x00, AddGameObject: itself
    struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    };

    i16 blend_target_animation; // 0x3c
    i16 animation_index;        // 0x3e
    i16 previous_animation;     // 0x40
    i16 requested_anim;         // 0x42, anim packet: animation to play
    u8 blend_source_reversed;   // 0x44
    u8 blend_target_reversed;   // 0x45
    u8 current_reversed;        // 0x46
    u8 pad47[0x48 - 0x47];
    u8 b48; // 0x48
    u8 pad49[0x4a - 0x49];
    i16 overlay_animation;      // 0x4a, -1 = none
    f32 f4c;                    // 0x4c
    Unk_GameObject50 *p50;      // 0x50
    Unk_GameObject54 *p54;      // 0x54
    u16 facing_angle;           // 0x58, Action_SetCurrentSpeed rotates velocity by it
    u16 movement_facing_angle;  // 0x5a
    nuvec_s position;           // 0x5c
    nuvec_s velocity;           // 0x68
    nuvec_s previous_velocity;  // 0x74, GameObjectOrigin: times FRAMETIME
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c, SnapToOrigin: copy of collision_position
    nuvec_s v98;                // 0x98, SnapToOrigin: copy of position
    f32 scaled_radius;          // 0xa4, ScaleGameObject
    f32 scale;                  // 0xa8
    f32 collision_radius;       // 0xac, ScaleGameObject
    f32 collision_height;       // 0xb0, ScaleGameObject
    f32 scaled_height;          // 0xb4, ScaleGameObject
    u8 pad2[0x178 - 0xb8];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;      // 0x178
    nuvec_s collision_max;      // 0x184
    nuvec_s upper_position;     // 0x190
    nuvec_s lower_position;     // 0x19c
    nuvec_s collision_origin;   // 0x1a8
    nuvec_s last_safe_position; // 0x1b4, SetToLastSafePos
    nuvec_s v1c0;               // 0x1c0, UpdateLastSafePosition: copy of position
    nuvec_s respawn_position;   // 0x1cc, SnapCreaturePos (saga respawn_position)
    f32 respawn_timer;          // 0x1d8
    f32 radius;                 // 0x1dc, PartyMemberInWay: sphere radius - 0.125
    f32 height;                 // 0x1e0, GameObjectDimensions
    u8 pad1e4[0x1e8 - 0x1e4];
    unsigned __int64 collide_mask; // 0x1e8, CollidingWithObject: what I am
    unsigned __int64 collide_with; // 0x1f0, CollidingWithObject: what I touch

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    nuvec_s v200; // 0x200, Doors_Check: movement
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height;         // 0x218
    f32 f21c;                          // 0x21c, AddGameObject: 2000000
    f32 water_height;                  // 0x220, AddGameObject: 2000000
    f32 f224;                          // 0x224, AddGameObject: 2000000
    f32 velocity_magnitude;            // 0x228, APIObjectVelocities
    f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
    f32 view_distance;                 // 0x230
    f32 hear_distance;                 // 0x234
    f32 max_view_height;               // 0x238
    f32 min_view_height;               // 0x23c
    f32 ai_visibility_extension;       // 0x240
    u16 pitch_angle;                   // 0x244
    u16 movement_angle;                // 0x246, MovingBackwards: facing compared with pad input
    u16 roll_angle;                    // 0x248
    i16 supporting_platform_id;        // 0x24a, UpdateLastSafePosition (saga name)
    char b24c;                         // 0x24c
    i8 ground_flags;                   // 0x24d, AISysGetCharacterPathPos last argument
    u8 previous_ground_flags;          // 0x24e
    i8 ground_layer;                   // 0x24f, 9 = in swamp (Condition_InSwamp)
    i8 b250;                           // 0x250, AddGameObject: -1
    i8 surface;                        // 0x251, SurfaceTypes index (Hub_CanStartMenu)
    u8 is_underwater;                  // 0x252
    u8 intersects_water;               // 0x253
    u8 b254;                           // 0x254, Action_FollowDirection: drawn (fire only if set)
    u8 effect_flags;                   // 0x255
    u8 pad256[0x257 - 0x256];
    char b257; // 0x257
    u8 b258;   // 0x258, GameObjectDimensions
    u8 b259;   // 0x259, object index (bit in collide_mask)
    u8 pad25a[0x25e - 0x25a];
    i16 collision_priority;          // 0x25e
    i16 resolved_collision_priority; // 0x260
    u8 pad262[0x268 - 0x262];
    unsigned __int64 collision_exclusion_bits; // 0x268

    union {
        unsigned __int64 mask270; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness;      // 0x270
            i32 seen_opponents; // 0x274
        };
    };

    unsigned __int64 area_mask; // 0x278, bit per AI trigger area
    u8 pad280[0x290 - 0x280];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u32 u290;          // 0x290
            u8 *script294;     // 0x294
            void *ai_state;    // 0x298
            void *action_node; // 0x29c
            void *next_state;  // 0x2a0
            f32 f2a4;          // 0x2a4
            u8 pad2a8[0x2b4 - 0x2a8];
            f32 script_timer; // 0x2b4
            u8 pad2b8[0x2e4 - 0x2b8];
            u32 active_refs[4];                      // 0x2e4
            u32 u2f4;                                // 0x2f4
            u8 action_data_1;                        // 0x2f8
            u8 action_data_2;                        // 0x2f9
            u16 action_data_6;                       // 0x2fa
            void *action_data_3;                     // 0x2fc
            f32 action_data_4;                       // 0x300
            f32 action_data_5;                       // 0x304
            nuvec_s script_action_position;          // 0x308
            AIPATHINFO script_destination_path_info; // 0x314
            f32 action_timer;                        // 0x330
            i32 ai_area;                             // 0x334
            void *ai_locator;                        // 0x338
            void *locator_set;                       // 0x33c
            u8 pad340[0x344 - 0x340];
            u8 creature_set; // 0x344
            u8 pad345[0x358 - 0x345];
            void *takeover_script_link;         // 0x358
            void *alternate_processor;          // 0x35c
            GameObject_s *ai_owner;             // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;             // 0x364
            f32 nearest_opponent_metric;        // 0x368
            void *pending_nearest_opponent;     // 0x36c
            f32 pending_nearest_metric;         // 0x370
            void *ai_opponent;                  // 0x374
            f32 ai_opponent_metric;             // 0x378
            void *pending_opponent;             // 0x37c
            f32 pending_opponent_metric;        // 0x380
            GameObject_s *dont_avoid_character; // 0x384
            nuvec_s creature_origin;            // 0x388
            nuvec_s movement_destination;       // 0x394
            f32 movement_stopping_distance;     // 0x3a0
            nuvec_s movement_position;          // 0x3a4
            f32 mover_height;                   // 0x3b0
            i16 s3b4;                           // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                           // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                           // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            unsigned __int64 route_mask; // 0x3c0
        };
    };

    u8 b3c8; // 0x3c8
    u8 pad6[0x3cc - 0x3c9];
    u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
    u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
    u8 b3ce;               // 0x3ce
    u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
    u8 control_rotational; // 0x3d0, Action_SetControlSystem
    u8 pad3d1[0x3d4 - 0x3d1];
    struct AIGROUP_s *group; // 0x3d4
    u8 group_member_index;   // 0x3d8
    u8 group_column;         // 0x3d9
    u8 group_row;            // 0x3da
    u8 pad3db[0x3dc - 0x3db];
    nuvec_s v3dc; // 0x3dc

    union {
        struct {
            struct AIPATH_s *path;               // 0x3e8
            struct AIPATHCNX_s *path_connection; // 0x3ec
            u8 path_direction;                   // 0x3f0
            u8 pad3f1[0x3f6 - 0x3f1];
            u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        };

        AIPATHINFO path_info; // 0x3e8
    };

    nuvec_s last_path_position;         // 0x404
    void *current_path_node;            // 0x410
    f32 movement_instruction_parameter; // 0x414
    u32 path_target;                    // 0x418, ResetPlayerAI: 0
    void *movement_target;              // 0x41c
    f32 antinode_timer;                 // 0x420
    void *p424;                         // 0x424, ResetPlayerAI: NULL
    void *p428;                         // 0x428, ResetPlayerAI: NULL
    nuvec_s right_diversion;            // 0x42c
    nuvec_s left_diversion;             // 0x438
    void *respawn_locator;              // 0x444
    nuvec_s fallback_destination;       // 0x448
    f32 fallback_stopping_distance;     // 0x454
    f32 movement_parameter;             // 0x458
    u8 pad45c[0x460 - 0x45c];
    AIPATHINFO fallback_path_info; // 0x460
    nuvec_s *look_target;          // 0x47c, AI look target (process290 + 0x1ec)

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad7a[0x488 - 0x484];
    f32 move_range;    // 0x488
    u32 capabilities;  // 0x48c, Action_SetCapability
    u32 u490;          // 0x490, ResetPlayerAI: 0
    i32 respawn_count; // 0x494
    f32 spawn_delay;   // 0x498
    u8 pad49c[0x4a0 - 0x49c];
    f32 time_off_path; // 0x4a0
    f32 turn_x;        // 0x4a4
    f32 turn_z;        // 0x4a8
    i32 route_count;   // 0x4ac
    u8 pad4b0[0x530 - 0x4b0];
    u8 lighting_packet; // 0x530
    u8 pad531[0x5e0 - 0x531];
    nuvec_s light_intensity[3]; // 0x5e0
    nuvec_s light_direction[3]; // 0x604
    nuvec_s light_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_s old_light_ambient;       // 0x81c
    nuvec_s old_light_intensity[3];  // 0x828
    nuvec_s old_light_direction[3];  // 0x84c
    SOCKPOSITION_s sock_position;    // 0x870, ComplexSockPosition out
    nuvec_s contact_position;        // 0x8a8
    nuvec_s contact_normal;          // 0x8b4
    i8 contact_material[4];          // 0x8c0
    i32 contact_platform;            // 0x8c4, TerrainPlatId
    CHARACTER_SHADOW_PACKET shadows; // 0x8c8
    PLAYERSUSPENSION suspension[4];  // 0x92c

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_s external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_s launch_origin;
            nuvec_s v964; // 0x964
        };

        nuvec_s carry_basis[3]; // 0x94c, the held character's axes
    };

    union {
        nuvec_s attach_offset; // 0x970, on a ledge or a zip line

        struct {
            u8 pad970[8];
            f32 jump_press_timer; // 0x978
        };
    };

    u8 pad97c[0x988 - 0x97c];
    f32 f988;             // 0x988
    f32 context_timer;    // 0x98c
    f32 f990;             // 0x990
    f32 f994;             // 0x994
    f32 context_duration; // 0x998
    u8 pad99c[0x9a0 - 0x99c];
    f32 airborne_action_timer;     // 0x9a0
    f32 jump_start_height;         // 0x9a4
    GameObject_s *force_target;    // 0x9a8
    BlowupTarget_s *blowup_target; // 0x9ac
    void *p9b0;                    // 0x9b0, Action_ThrowDetonator clears
    void *p9b4;                    // 0x9b4
    void *p9b8;                    // 0x9b8

    union {
        void *context_object;          // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;   // 0x9bc
        struct GIZPANEL_s *gizpanel;   // 0x9bc
        struct GRAPPLE_s *grapple;     // 0x9bc
        struct LEDGE_s *ledge;         // 0x9bc
        struct LEVER_s *lever;         // 0x9bc
        struct SIGNAL_s *signal;       // 0x9bc
        struct TECHNO_s *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope; // 0x9bc
        struct TUBE_s *tube;           // 0x9bc
        struct ZIPUP_s *zipup;         // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    i32 i9c0;        // 0x9c0
    void *p9c4;      // 0x9c4
    u16 saved_pitch; // 0x9c8
    u16 start_angle; // 0x9ca
    u16 saved_roll;  // 0x9cc
    u8 pad9ce[0x9d0 - 0x9ce];
    i16 context_animation; // 0x9d0
    i16 s9d2;              // 0x9d2
    u8 b9d4;               // 0x9d4
    u8 turn_direction;     // 0x9d5
    u8 pad9d6[0x9d7 - 0x9d6];
    u8 landing_followup;      // 0x9d7
    u8 b9d8;                  // 0x9d8
    u8 context_phase;         // 0x9d9
    u8 big_jump_animation;    // 0x9da
    char character_context;   // 0x9db
    u8 b9dc;                  // 0x9dc
    u8 b9dd;                  // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use
                              // launch_origin
    char special_move;        // 0x9de, -1 = none
    u8 action_movement_state; // 0x9df
    u8 jump_sequence;         // 0x9e0
    u8 b9e1;                  // 0x9e1
    u8 hit_variant;           // 0x9e2
    u8 b9e3;                  // 0x9e3

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    f32 f9e8;  // 0x9e8
    char b9ec; // 0x9ec

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    };

    u8 pad9ee[0x9ef - 0x9ee];
    u8 b9ef;                              // 0x9ef
    GameObject_s *pending_tag_target;     // 0x9f0
    SOCKROT_s sock_angles;                // 0x9f4, ComplexSockAngles out
    char mini_anim_packet[0xb18 - 0x9f8]; // 0x9f8
    nulisthdr_s items;                    // 0xb18
    void *current_item;                   // 0xb20
    void *item_aim_target;                // 0xb24
    u8 item_aim_type;                     // 0xb28
    u8 padb29[0xb2c - 0xb29];
    nuvec_s hand_position;               // 0xb2c
    unsigned __int64 carried_item_flags; // 0xb38, PlayerItems_GetAllCarriedItemFlags
    u8 pad12b[0xb48 - 0xb40];

    union {
        unsigned __int64 ub48; // 0xb48, Condition_GotGun

        struct {
            u32 ub48_lo; // 0xb48
            u32 ub48_hi; // 0xb4c
        };
    };

    u8 padb50[0xb54 - 0xb50];
    i16 sb54;          // 0xb54
    u8 bb56;           // 0xb56
    u8 bb57;           // 0xb57
    nuvec_s vb58;      // 0xb58
    void *queued_glow; // 0xb64
    i32 ib68;          // 0xb68
    f32 target_timer;  // 0xb6c
    u8 padb70[0xb78 - 0xb70];
    f32 fb78; // 0xb78
    u8 padb7c[0xb82 - 0xb7c];
    u8 queued_type;                   // 0xb82
    u8 glow_pending_kind;             // 0xb83
    f32 fb84;                         // 0xb84
    struct COINPACKET_s *coin_packet; // 0xb88
    void *los_info;                   // 0xb8c
    u8 padb90[0xb94 - 0xb90];
    void *pb94;                   // 0xb94
    numtx_s locator_matrices[20]; // 0xb98
    numtx_s vehicle_orientation;  // 0x1098
    f32 f10d8;                    // 0x10d8
    f32 f10dc;                    // 0x10dc
    f32 f10e0;                    // 0x10e0
    u8 pad10e4[0x10f0 - 0x10e4];
    nuvec_s camera_screen_position;    // 0x10f0
    nuvec_s last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
    nuvec_s attack_target_position;    // 0x1108
    nuvec_s attack_target_velocity;    // 0x1114
    nuvec_s suspension_normal;         // 0x1120
    GAMEPAD_s *p112c;                  // 0x112c
    void *p1130;                       // 0x1130
    u8 pad1134[0x1138 - 0x1134];
    void *incoming_part;              // 0x1138
    void *blocked_part;               // 0x113c
    struct PART_s *force_throw_part;  // 0x1140
    struct Unk_GameObject1144 *p1144; // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
    void *p1148;                      // 0x1148
    struct TORPEDOPACKET_s *torpedo;  // 0x114c
    GameObject_s *target1150;         // 0x1150, TargetGameObject: kept only as fallback
    u8 pad1154[0x1158 - 0x1154];
    GameObject_s *p1158;           // 0x1158
    GameObject_s *last_takeover;   // 0x115c, Action_TakeOver "last"
    GameObject_s *coupled_trailer; // 0x1160, Action_UncoupleVehicles
    i32 i1164;                     // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
    u8 pad1168[0x117c - 0x1168];
    void *streaks[4][2];              // 0x117c, a sabre's start and end
    GameObject_s *block_attacker;     // 0x119c
    GameObject_s *incoming_melee;     // 0x11a0
    GameObject_s *incoming_special;   // 0x11a4
    void *incoming_bolt;              // 0x11a8
    void *blocked_bolt;               // 0x11ac
    i32 i11b0;                        // 0x11b0
    GameObject_s *force_throw_target; // 0x11b4
    void *airborne_collision_target;  // 0x11b8
    i32 i11bc;                        // 0x11bc
    f32 ground_contact_grace_timer;   // 0x11c0
    f32 jump_reentry_timer;           // 0x11c4
    f32 airborne_input_timer;         // 0x11c8
    f32 f11cc;                        // 0x11cc
    f32 f11d0;                        // 0x11d0
    f32 communicate_blend;            // 0x11d4
    f32 weapon_scale;                 // 0x11d8
    f32 weapon_scale_rate;            // 0x11dc
    f32 sabre_collision_radius;       // 0x11e0
    f32 delayed_turn_timer;           // 0x11e4
    f32 combo_input_timer;            // 0x11e8
    u8 pad11ec[0x11f0 - 0x11ec];
    f32 f11f0; // 0x11f0

    union {
        f32 hit_cooldown[5]; // 0x11f4

        struct {
            f32 f11f4;             // 0x11f4
            f32 f11f8;             // 0x11f8
            f32 f11fc;             // 0x11fc
            f32 f1200;             // 0x1200
            f32 quick_shoot_timer; // 0x1204
        };
    };

    f32 f1208;              // 0x1208
    f32 f120c;              // 0x120c, PauseGame clears
    f32 jump_variant_timer; // 0x1210
    f32 jump_chain_timer;   // 0x1214
    u8 pad1218[0x1220 - 0x1218];
    f32 directional_seek_multiplier; // 0x1220
    f32 terrain_origin_floor_offset; // 0x1224, GameObjectOrigin (saga name)
    f32 f1228;                       // 0x1228
    f32 fall_recovery_timer;         // 0x122c, UpdateLastSafePosition (saga name)
    f32 nearby_floor_distance;       // 0x1230
    f32 f1234;                       // 0x1234, PauseGame sets the toggle hold time
    f32 f1238;                       // 0x1238, UpdateLastSafePosition: camera copy needs <= 0
    f32 fall_animation_timer;        // 0x123c
    f32 panel_delay;                 // 0x1240
    f32 fall_hover_height;           // 0x1244, UpdateLastSafePosition (saga name)
    u8 pad1248[0x1250 - 0x1248];
    f32 f1250;                     // 0x1250
    f32 f1254;                     // 0x1254, Action_SetCurrentSpeed sets 1 for RUN
    f32 thrust_effect_scale;       // 0x1258
    f32 takeover_timer;            // 0x125c
    f32 f1260;                     // 0x1260
    f32 f1264;                     // 0x1264
    f32 boundary_turn_timer;       // 0x1268
    f32 f126c;                     // 0x126c
    f32 f1270;                     // 0x1270
    f32 f1274;                     // 0x1274
    f32 powerup_time;              // 0x1278, > 0 grants every Player_Has* power
    f32 f127c;                     // 0x127c
    f32 f1280;                     // 0x1280
    f32 f1284;                     // 0x1284
    f32 f1288;                     // 0x1288
    nuvec_s reset_velocity;        // 0x128c, SnapCreaturePos: v000, then velocity
    i32 dynamic_light_id;          // 0x1298
    GameObjectLight_s lights[2];   // 0x129c
    u16 delayed_turn_target_angle; // 0x12f4
    u16 force_heading;             // 0x12f6
    u16 current_input_angle;       // 0x12f8
    u16 previous_boundary_angle;   // 0x12fa
    i16 s12fc;                     // 0x12fc
    i16 alternate_animation;       // 0x12fe
    i16 s1300;                     // 0x1300
    i16 s1302;                     // 0x1302
    u16 movement_lean_angle;       // 0x1304
    u16 secondary_lean_angle;      // 0x1306
    u16 tertiary_lean_angle;       // 0x1308
    u16 looping_sfx;               // 0x130a

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1314[0x1318 - 0x1314];
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 shot_flags;           // 0x131b
    u8 jump_variant_state;   // 0x131c
    u8 weapon_scale_state;   // 0x131d
    u8 sabre_flags;          // 0x131e
    u8 sabre_damage;         // 0x131f
    u8 pad1320[0x1321 - 0x1320];
    u8 shield_hitpoints; // 0x1321
    u8 shield_state;     // 0x1322, ResetAIOverrideCharacter: 4
    u8 pad1323;
    u8 action_suppressed; // 0x1324
    u8 in_narrow_socket;  // 0x1325
    u8 pad1326[0x1327 - 0x1326];
    u8 attack_locator; // 0x1327
    u8 b1328;          // 0x1328
    u8 b1329;          // 0x1329
    u8 slam_effect;    // 0x132a
    u8 b132b;          // 0x132b
    u8 pad132c[0x132e - 0x132c];
    u16 lean_angle_132e; // 0x132e
    u8 pad1330[0x1334 - 0x1330];
    i8 blade; // 0x1334
    u8 pad1335[0x133c - 0x1335];
    f32 seek_scale133c; // 0x133c
    f32 turn_seek;      // 0x1340
    u8 pad1344[0x134c - 0x1344];
    char *p134c; // 0x134c
    void *p1350; // 0x1350
    u8 pad1354[0x135c - 0x1354];
    f32 f135c; // 0x135c
    u8 pad1360[0x1364 - 0x1360];
    nuvec_s aim_target;                      // 0x1364, EngageBlowup
    nuvec_s previous_script_target_position; // 0x1370

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    };

    nuvec_s movement_spline_offset;    // 0x139c
    f32 movement_spline_lateral_speed; // 0x13a8
    u8 pad13ac[0x13b8 - 0x13ac];
    GameObject_s *fire_target13b8;    // 0x13b8, Action_FollowDirection
    GameObject_s *takeover_target;    // 0x13bc
    void *tag_callback;               // 0x13c0
    nuvec_s *context_target_position; // 0x13c4

    union {
        unsigned __int64 mask13c8; // 0x13c8, bit per object (RemoveGameObject)

        struct {
            u32 mask13c8_lo; // 0x13c8
            u32 mask13c8_hi; // 0x13cc
        };
    };

    union {
        unsigned __int64 mask13d0; // 0x13d0, bit per object (RemoveGameObject)

        struct {
            u32 mask13d0_lo; // 0x13d0
            u32 mask13d0_hi; // 0x13d4
        };
    };

    GameObject_s *alert_target; // 0x13d8, Action_SetSide clears
    f32 alert_target_timer;     // 0x13dc
    f32 current_speed_mul;      // 0x13e0
    f32 f13e4;                  // 0x13e4
    u8 pad13e8[0x13ec - 0x13e8];
    f32 run_speed_override;  // 0x13ec, Action_SetRunSpeed (1e9 = none)
    f32 walk_speed_override; // 0x13f0
    u8 pad13f4[0x13fc - 0x13f4];
    f32 f13fc;               // 0x13fc
    f32 f1400;               // 0x1400, PauseGame clears
    f32 max_y_rot_seek;      // 0x1404
    u32 ignore_trigger_sets; // 0x1408, bit per trigger set 1..31

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    };

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    union {
        u32 u1424;                // 0x1424, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
    };

    u32 u1428;                                 // 0x1428
    u32 invulnerable_except;                   // 0x142c, Action_SetInvulnerable hit-type mask
    u32 flags1430;                             // 0x1430
    f32 big_jump_height;                       // 0x1434
    f32 offscreen_time;                        // 0x1438
    struct AILOCATOR_s *doomed_escape_locator; // 0x143c
    nuvec_s target_velocity;                   // 0x1440
    nuvec_s surface_normal;                    // 0x144c
    u8 pad1458[0x1464 - 0x1458];
    nuvec_s facing_direction; // 0x1464
    u8 pad1470[0x150c - 0x1470];
    nuvec_s *p150c;            // 0x150c
    nuvec_s v1510;             // 0x1510
    f32 f151c;                 // 0x151c
    f32 f1520;                 // 0x1520
    f32 bottom1524;            // 0x1524, GetTopBot
    f32 top1528;               // 0x1528, GetTopBot
    f32 f152c;                 // 0x152c, AddGameObject: 1
    f32 f1530;                 // 0x1530
    f32 f1534;                 // 0x1534
    f32 collision_y_scale;     // 0x1538, GetTopBot
    f32 f153c;                 // 0x153c, ResetAIOverrideCharacter: 0
    f32 death_delay;           // 0x1540
    f32 f1544;                 // 0x1544, ResetAIOverrideCharacter: 0
    f32 f1548;                 // 0x1548, AddGameObject: 2000000
    f32 flicker_time;          // 0x154c
    f32 camera_distance;       // 0x1550, GameObjectToCameraDistances
    f32 shadow_opacity;        // 0x1554
    f32 shadow_radius;         // 0x1558
    f32 hover_height_override; // 0x155c
    f32 scale_override;        // 0x1560
    f32 terrain_impact_speed;  // 0x1564
    f32 anim_speed_mul;        // 0x1568
    u8 pad156c[0x1570 - 0x156c];
    f32 fall_acceleration_timer; // 0x1570
    void *hat;                   // 0x1574, LoseHat clears it
    void *p1578;                 // 0x1578
    CABLE_s *cable157c;          // 0x157c

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    };

    u32 u1584; // 0x1584, AddGameObject: 1
    u8 pad1588[0x1590 - 0x1588];
    u8 b1590;              // 0x1590
    u8 b1591;              // 0x1591
    u8 route_start_index;  // 0x1592
    u8 b1593;              // 0x1593, counts up to g_unk0093ae6c
    i32 shadow_joint_mask; // 0x1594
    u8 pad1598[0x159c - 0x1598];

    union {
        i16 terrain_contact_mask; // 0x159c
        u8 terrain_contact[2];    // 0x159c, NewTerrainScaleYMask's hit flags
    };

    u16 shadow_pitch;            // 0x159e
    u16 shadow_roll;             // 0x15a0
    u16 surface_pitch;           // 0x15a2
    u16 surface_roll;            // 0x15a4
    u16 tilt_target_pitch;       // 0x15a6
    u16 tilt_target_roll;        // 0x15a8
    u16 previous_movement_angle; // 0x15aa
    i16 s15ac;                   // 0x15ac
    u8 b15ae;                    // 0x15ae
    u8 b15af;                    // 0x15af
    i16 character_id;            // 0x15b0
    i16 route_character_id;      // 0x15b2
    i16 route_item_index;        // 0x15b4
    i16 room;                    // 0x15b6, PortalGameObject
    i16 s15b8;                   // 0x15b8, platform id compared with LevSafePlatID
    i16 excluded_platform_id;    // 0x15ba
    i16 platform_id;             // 0x15bc, -1 = none (PlatOnOff index)

    union {
        u8 ai_frame_event; // 0x15be

        struct {
            u8 b15be_0 : 1; // 0x15be bit 0
            u8 b15be_1 : 1; // 0x15be bit 1
        };
    };

    u8 dont_draw_frames;   // 0x15bf
    u8 contact_count;      // 0x15c0
    u8 b15c1;              // 0x15c1, GameObjectDimensions
    u8 b15c2;              // 0x15c2, AddGameObject: 2
    u8 reflection_enabled; // 0x15c3
    u8 reflection_active;  // 0x15c4
    u8 b15c5;              // 0x15c5
    u8 hitpoints;          // 0x15c6, max
    i8 current_hp;         // 0x15c7
    u8 b15c8;              // 0x15c8
    u8 attack_override;    // 0x15c9, Action_AttackOpponent
    u8 b15ca;              // 0x15ca, ResetPlayerAI: 0
    u8 b15cb;              // 0x15cb
    u8 b15cc;              // 0x15cc
    u8 route_search_index; // 0x15cd
    i16 safe_platform_id;  // 0x15ce, SetToLastSafePos: -1 = none
    u32 u15d0;             // 0x15d0
    f32 f15d4;             // 0x15d4
    u8 pad15d8[0x15e8 - 0x15d8];
    GameObject_s *opponent;      // 0x15e8, Action_SetOpponent
    GameObject_s *last_attacker; // 0x15ec, Condition_BeenHitBy
    u8 pad15f0[0x15f4 - 0x15f0];
    void *p15f4; // 0x15f4
    u8 pad15f8[0x15fc - 0x15f8];
    void *p15fc;   // 0x15fc
    i16 bolt_type; // 0x1600
    u8 pad1602[0x1604 - 0x1602];
    f32 ai_elapsed_time;                // 0x1604
    nuvec_s saved_position;             // 0x1608
    f32 f1614;                          // 0x1614
    struct GIZFORCE_s *gizforce_target; // 0x1618
    struct GIZDIG_s *dig;               // 0x161c
    u8 pad1620[0x1624 - 0x1620];
    void *gizforce_target_object;              // 0x1624
    struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
    i16 s162c;                                 // 0x162c
    u8 pad162e[0x1634 - 0x162e];
    i16 weapon_anim; // 0x1634
    u8 pad1636[0x1638 - 0x1636];
    i16 shoot_anim; // 0x1638
    u8 pad163a[0x1640 - 0x163a];
    i16 jump_animation; // 0x1640
    i16 land_animation; // 0x1642
    u8 pad1644[0x1648 - 0x1644];
};

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    numtx_s previous_transform; // 0x40
    nuvec_s velocity;           // 0x80
    nuvec_s collision_min;      // 0x8c
    nuvec_s collision_max;      // 0x98
    nuvec_s impact_position;    // 0xa4
    nuvec_s impact_normal;      // 0xb0
    nuvec_s guided_target;      // 0xbc
    nuvec_s previous_position;  // 0xc8
    GameObject_s *owner;        // 0xd4
    GameObject_s *recipient;    // 0xd8
    f32 radius;                 // 0xdc
    f32 glow_radius;            // 0xe0
    f32 collision_radius;       // 0xe4
    f32 gravity;                // 0xe8
    f32 bounce;                 // 0xec
    f32 cutoff_height;          // 0xf0
    f32 time_of_impact;         // 0xf4
    f32 time_step;              // 0xf8
    f32 scale_time;             // 0xfc
    f32 time_remaining;         // 0x100, ThermalDetonator: beep while in (0, 1)
    f32 initial_time;           // 0x104
    u8 pad108[0x10c - 0x108];
    u32 flags10c;     // 0x10c, KillPart: 0x20000 = owns debris
    i32 pickup_data;  // 0x110
    i32 pickup_flags; // 0x114
    u8 pad118[0x13e - 0x118];
    u16 rotation_y; // 0x13e
    u8 pad140[0x142 - 0x140];
    i16 type; // 0x142
    u8 pad144[0x148 - 0x144];

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte
    };
    struct nuhspecial_s *source_special; // 0x14c

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0x1b8 - 0x15c];
    void (*deflect_callback)(struct PART_s *part); // 0x1b8
    u8 pad1bc[0x1c4 - 0x1bc];
    void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
    u8 pad1c8[0x1d0 - 0x1c8];
    void (*stop_callback)(struct PART_s *part); // 0x1d0
    u8 pad1d4[0x1e0 - 0x1d4];
    void *debris_key;       // 0x1e0
    i32 *lighting_template; // 0x1e4
    u8 pad1e8[0x1fc - 0x1e8];
    i32 kill_effect; // 0x1fc
    u8 pad200[0x20c - 0x200];
    f32 kill_effect_scale; // 0x20c
    u8 pad210[0x214 - 0x210];
    u16 damage;           // 0x214
    i8 force_player_mask; // 0x216
    i8 hostility;         // 0x217
    u8 pad218[0x219 - 0x218];
    u8 surface219; // 0x219, terrain surface hit (0x1c = kill)
    u8 b21a;       // 0x21a, PartDraw_Flickerer: bits 0 and 1
    u8 pad21b[0x228 - 0x21b];
    i32 force_flags; // 0x228

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    };

    u8 pad230[0x250 - 0x230];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    };

    union {
        f32 previous_time;
        f32 field_0x04;
    };

    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    };

    union {
        f32 blend_target_time;
        f32 time2;
    };

    u32 pad_0x18[(0x20 - 0x18) / 4];

    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20

    u32 pad_0x24[(0x30 - 0x24) / 4];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    };

    union {
        i16 requested_animation;
        i16 field_0x3a;
    };

    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f;
    u8 event_mask; // 0x40
    u8 pad_0x41;

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    f32 field_0x44; // 0x44
};

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00
    u8 flags;     // 0x02
    u8 pad03;
    struct NUHGOBJ *hierarchy; // 0x04
    void **model_data_a;       // 0x08
    void **model_data_b;       // 0x0c
    u8 pad10[0x6c - 0x10];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

typedef struct CHEAT_s {
    char *name;
    i16 *text_id; // the menu name
    unsigned __int64 flags;
} CHEAT_s;

enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

typedef struct FRAME_PAD {        // size 0xa4
    i32 device;                   // 0x00
    i32 slot;                     // 0x04
    i32 stage;                    // 0x08
    i32 id;                       // 0x0c
    i32 digital_left_x;           // 0x10
    i32 digital_left_y;           // 0x14
    i32 digital_right_x;          // 0x18
    i32 digital_right_y;          // 0x1c
    f32 left_x_normal;            // 0x20
    f32 left_y_normal;            // 0x24
    f32 left_x_unknown;           // 0x28
    f32 left_y_unknown;           // 0x2c
    f32 left_x_unknown2;          // 0x30
    f32 left_y_unknown2;          // 0x34
    f32 right_x_normal;           // 0x38
    f32 right_y_normal;           // 0x3c
    f32 right_x_unknown;          // 0x40
    f32 right_y_unknown;          // 0x44
    f32 right_x_unknown2;         // 0x48
    f32 right_y_unknown2;         // 0x4c
    u8 reserved_50[0x20];         // 0x50
    u32 digital_buttons;          // 0x70
    u32 digital_buttons_prev;     // 0x74
    u32 digital_buttons_pressed;  // 0x78
    u32 digital_buttons_released; // 0x7c

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 reserved_84[4];        // 0x84
    u8 deadzone;              // 0x88
    u8 deadzone_max;          // 0x89
    u8 button_threshold;      // 0x8a
    u8 reserved_8b[5];        // 0x8b
    u8 analog_right_x;        // 0x90
    u8 analog_right_y;        // 0x91
    u8 analog_left_x;         // 0x92
    u8 analog_left_y;         // 0x93
    u8 analog_left_pad_right; // 0x94
    u8 analog_left_pad_left;  // 0x95
    u8 analog_left_pad_up;    // 0x96
    u8 analog_left_pad_down;  // 0x97
    u8 analog_triangle;       // 0x98
    u8 analog_circle;         // 0x99
    u8 analog_cross;          // 0x9a
    u8 analog_square;         // 0x9b
    u8 analog_l1;             // 0x9c
    u8 analog_r1;             // 0x9d
    u8 analog_l2;             // 0x9e
    u8 analog_r2;             // 0x9f
    u8 extra_axis_x;          // 0xa0
    u8 extra_axis_y;          // 0xa1
    u8 reserved_a2[2];        // 0xa2
} FRAME_PAD;

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct APIDEBRISSYS_s {
    i32 named_count;           // 0x00
    i32 capacity;              // 0x04
    APIDEBRISENTRY_s *entries; // 0x08
};

typedef struct COINPACKET_s {
    u32 coins;              // 0x00
    f32 scale;              // 0x04
    u16 lastcoin;           // 0x08
    u8 active;              // 0x0a
    u8 field_0xb;           // 0x0b
    f32 double_score_timer; // 0x0c
} COINPACKET;

struct Unk5e7600Ent {
    i32 a;
    u32 mask;
};

struct Unk5e7600Obj {
    char pad0[0xc];
    i32 *flags;
};

struct vufnt_s;

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];
    unsigned __int64 flags; // 0x08, 0x10: the context owns the animation
} CHARCONTEXTINFO;

typedef struct GAMECAMERA_s {         // size 0x240
    SOCKPOSITION sock_position;       // 0x000
    NUMTX mtx;                        // 0x038
    NUMTX target_mtx;                 // 0x078
    NUMTX render_mtx;                 // 0x0b8
    NUVEC shaken_right;               // 0x0f8
    NUVEC shaken_up;                  // 0x104
    NUVEC dir;                        // 0x110
    NUVEC position;                   // 0x11c
    NUVEC target;                     // 0x128
    NUVEC blend_start_position;       // 0x134
    NUVEC desired_position;           // 0x140
    NUVEC blend_end_position;         // 0x14c
    NUVEC blend_destination_position; // 0x158
    NUVEC blend_start_target;         // 0x164
    u8 unknown_170[0xc];              // 0x170
    NUVEC blend_end_target;           // 0x17c
    NUVEC blend_destination_target;   // 0x188
    NUVEC shake_offset;               // 0x194
    NUVEC shake_direction;            // 0x1a0
    NUVEC shake_target;               // 0x1ac
    i32 seek_override;                // 0x1b8
    f32 blend_time;                   // 0x1bc
    f32 blend_duration;               // 0x1c0
    f32 blend_curve;                  // 0x1c4
    f32 judder_time;                  // 0x1c8
    f32 judder_duration;              // 0x1cc
    f32 shake_amplitude;              // 0x1d0
    f32 shake_intensity;              // 0x1d4
    f32 shake_decay;                  // 0x1d8
    f32 shake_freq;                   // 0x1dc
    f32 position_seek;                // 0x1e0
    f32 angle_seek;                   // 0x1e4
    f32 pullback_target;              // 0x1e8
    f32 pullback;                     // 0x1ec
    f32 lateral_target;               // 0x1f0
    f32 lateral;                      // 0x1f4
    i32 pitch;                        // 0x1f8

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    i32 roll;                  // 0x200
    u16 blend_start_pitch;     // 0x204
    u16 desired_pitch;         // 0x206
    u16 blend_start_yaw;       // 0x208
    u16 desired_yaw;           // 0x20a
    u16 blend_start_roll;      // 0x20c
    u16 desired_roll;          // 0x20e
    u8 judder_reverse;         // 0x210
    u8 judder_axis;            // 0x211
    u8 reset_blend;            // 0x212
    u8 blend_mode;             // 0x213
    i8 mode;                   // 0x214
    i8 previous_mode;          // 0x215
    i8 previous_camera_mode;   // 0x216
    u8 unknown_217;            // 0x217
    f32 unknown_218[4];        // 0x218, reset to 0, 0, 0, 1
    f32 look_pitch_target;     // 0x228
    f32 look_yaw_target;       // 0x22c
    f32 look_pitch;            // 0x230
    f32 look_yaw;              // 0x234
    f32 adjusted_pitch_offset; // 0x238
    f32 adjusted_yaw_offset;   // 0x23c
} GAMECAMERA;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s { // size 0x60

    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c

    RUMBLE_PACKET_RESOURCE rumble; // 0x40

    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
    u8 pad_5e[2];              // 0x5e
};

typedef struct SOCKSYS_s {
    SOCK *socks; // 0x00
    i32 count;   // 0x04
} SOCKSYS;

static f32 NuSinApprox(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

extern "C" struct numtx_s vumtx_identity;

static void NuMtxSetRotationXInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = NuSinApprox(a);
    m[0] = id[0];
    m[1] = id[1];
    m[2] = id[2];
    m[3] = id[3];
    m[4] = 0.0f;
    m[5] = c;
    m[6] = s;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = -s;
    m[10] = c;
    m[11] = 0.0f;
    m[12] = id[12];
    m[13] = id[13];
    m[14] = id[14];
    m[15] = id[15];
}

static void NuMtxRotateYInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

static void NuMtxRotateZInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
int qrand(void);
i32 NuAtan2D(f32 dx, f32 dy);
extern CHEAT_s lb1_var_00936f10[71];
extern i32 lb1_var_009c5a04;

typedef struct LEVELDATA_s {
    char dir[0x40];                  // 0x00
    char name[0x20];                 // 0x40
    i16 name_id;                     // 0x60
    i16 index;                       // 0x62
    u32 flags;                       // 0x64
    void (*fns[10])(void);           // 0x68; per-level callbacks set by Levels_FixUp
    f32 farclip_hack;                // 0x90
    f32 nearclip;                    // 0x94
    i16 farclip;                     // 0x98
    u8 backr_top;                    // 0x9a
    u8 backr_bottom;                 // 0x9b
    u8 backg_top;                    // 0x9c
    u8 backg_bottom;                 // 0x9d
    u8 backb_top;                    // 0x9e
    u8 backb_bottom;                 // 0x9f
    i16 sfx_ambient;                 // 0xa0
    u16 max_ter_platforms;           // 0xa2
    u16 max_ter_groups;              // 0xa4
    i16 music_other_index;           // 0xa6
    u8 mipmapmode;                   // 0xa8
    u8 blobshadow_alpha;             // 0xa9
    char dfs_mode;                   // 0xaa
    i8 area_index;                   // 0xab
    f32 cam_tilt;                    // 0xac
    f32 hover_height;                // 0xb0
    u8 waterripple_startcol_r;       // 0xb4
    u8 waterripple_startcol_g;       // 0xb5
    u8 waterripple_startcol_b;       // 0xb6
    u8 waterripple_startcol_a;       // 0xb7
    u8 waterripple_endcol_r;         // 0xb8
    u8 waterripple_endcol_g;         // 0xb9
    u8 waterripple_endcol_b;         // 0xba
    u8 waterripple_endcol_a;         // 0xbb
    f32 waterripple_life;            // 0xbc
    f32 cam_pullback_dist;           // 0xc0
    f32 cam_lateral_dist;            // 0xc4
    f32 cam_look_rot_mul_x;          // 0xc8
    f32 cam_look_rot_mul_y;          // 0xcc
    f32 reflect_y;                   // 0xd0
    i32 shadowtype;                  // 0xd4
    i8 area_level_index;             // 0xd8
    u8 blob_shadow_fade_near;        // 0xd9
    u8 blob_shadow_fade_far;         // 0xda
    u8 campos_seek;                  // 0xdb
    u8 camang_seek;                  // 0xdc
    u8 reflect_range;                // 0xdd
    u8 raycaststep;                  // 0xde
    u8 plat_scan_dist;               // 0xdf
    f32 conveyor_x_speed;            // 0xe0
    f32 conveyor_z_speed;            // 0xe4
    f32 char_clip_dist;              // 0xe8
    i16 max_gameantinodes;           // 0xec
    u16 max_gizmoblowups;            // 0xee
    u16 max_gizmoblowuptypes;        // 0xf0
    i16 max_pickups;                 // 0xf2
    i16 max_obstacle_objects;        // 0xf4
    i16 max_buildit_objects;         // 0xf6
    i16 max_force_objects;           // 0xf8
    i16 max_bombgen_objects;         // 0xfa
    u8 max_tightropes;               // 0xfc
    u8 max_timers;                   // 0xfd
    u8 max_signals;                  // 0xfe
    u8 max_levers;                   // 0xff
    u8 max_technos;                  // 0x100
    u8 max_zipups;                   // 0x101
    u8 max_grapples;                 // 0x102
    u8 max_obstacles;                // 0x103
    u8 max_buildits;                 // 0x104
    u8 max_shards;                   // 0x105
    u8 max_spinners;                 // 0x106
    u8 max_minicuts;                 // 0x107
    u8 max_minicutParts;             // 0x108
    u8 max_gizspecials;              // 0x109
    u8 max_attractos;                // 0x10a
    u8 max_climb_objects;            // 0x10b
    u8 max_ledges;                   // 0x10c
    u8 max_securitydoors;            // 0x10d
    u8 max_tubes;                    // 0x10e
    u8 max_gizpanels;                // 0x10f
    u8 max_force;                    // 0x110
    u8 max_pushblocks;               // 0x111
    u8 max_pushblock_endpos;         // 0x112
    u8 max_doors;                    // 0x113
    u8 max_teleports;                // 0x114
    u8 max_gizrandoms;               // 0x115
    u8 max_torpmachines;             // 0x116
    u8 max_spinneranim_objs;         // 0x117
    u8 max_turrets;                  // 0x118
    u8 max_bombgens;                 // 0x119
    u8 max_plugs;                    // 0x11a
    u8 max_railcreatures;            // 0x11b
    i16 max_flock_creatures;         // 0x11c
    u8 max_flocks;                   // 0x11e
    u8 max_flock_antinodes;          // 0x11f
    i16 max_dynamic_flock_creatures; // 0x120
    u8 max_dynamic_flocks;           // 0x122
    u8 max_dynamic_flock_antinodes;  // 0x123
    u8 max_whippers;                 // 0x124
    u8 maxdig_objects;               // 0x125
    u8 maxdig;                       // 0x126
    u8 max_puzzles;                  // 0x127
    f32 wind_speed;                  // 0x128
    f32 wind_size;                   // 0x12c
    i32 music_tracks[3][2];          // 0x130
    f32 slide_speed;                 // 0x148
    f32 lateral_slide_speed;         // 0x14c
} LEVELDATA;

struct LEVELSFXENTRY_s {
    nuvec_s position; // 0x00
    i16 id;           // 0x0c
    u8 references;    // 0x0e
    u8 pad0f;
};

struct GAMECAMERA_s;

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c, saga name
    u8 active;            // 0x0e, nonzero: the level has this object
    u8 pad0f;
};

struct WORLDINFO_s {
    u8 pad0[0x80];
    char config_file[0x80]; // 0x80
    variptr_u buffer_start; // 0x100
    variptr_u buffer_ptr;   // 0x104
    variptr_u buffer_end;   // 0x108
    i32 config_count;       // 0x10c
    u8 pad1[0x114 - 0x110];
    i32 loaded;      // 0x114, nonzero: Game_Exit dumps this world
    i32 initialized; // 0x118
    u8 reset_flags;  // 0x11c, bit 0 kill bombs on reset
    i32 level_idx;   // 0x120
    i32 area_index;  // 0x124, SuperCounter_AreaCheck area
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level;      // 0x12c
    struct AREADATA_s *area;                // 0x130
    struct LEVELPROGRESS_s *level_progress; // 0x134
    struct APIDEBRISSYS_s *debris_sys;      // 0x138
    void *part_debris_sys;                  // 0x13c
    nugscn_s *current_gscn;                 // 0x140
    u8 pad3[0x148 - 0x144];
    nugscn_s *scn148; // 0x148
    u8 pad4[0x164 - 0x14c];
    u8 scene_progress[0x2800];           // 0x164
    void *terrain;                       // 0x2964
    struct GAMEANIMSYS_s *game_anim_sys; // 0x2968
    u8 pad296c[0x2974 - 0x296c];
    i32 i2974;         // 0x2974
    void *icons_scene; // 0x2978
    u8 pad5[0x29cc - 0x297c];
    struct SOCKSYS_s *sock_sys;                // 0x29cc
    struct Unk_WorldApiObjSys *api_object_sys; // 0x29d0, APIOBJECTSYS_s
    u8 room_visibility_flag;                   // 0x29d4
    u8 rooms_visible[0x100];                   // 0x29d5
    u8 pad5x[3];
    u8 *rooms_visible_ptr; // 0x2ad8, one byte per portal room (GizObstacles_Draw)
    i32 page_pp;           // 0x2adc
    i32 page_part;         // 0x2ae0
    i32 page_anim;         // 0x2ae4
    i32 page_grass;        // 0x2ae8
    void *burnset;         // 0x2aec
    void *cutscene_sys;    // 0x2af0
    void *rtl_set;         // 0x2af4
    u8 pad5c[0x2b04 - 0x2af8];
    LEVEL_OBJECT_RUNTIME_s *lev_objs;    // 0x2b04, saga name
    struct nugspline_s **camera_splines; // 0x2b08
    GIZMOSYS_s *gizmo_sys;               // 0x2b0c
    void *p2b10;                         // 0x2b10
    u8 pad7[0x2b20 - 0x2b14];
    u16 sfx_bits[100]; // 0x2b20
    u8 pad2be8[0x2bec - 0x2be8];
    struct CHARPLATFORMSYS_s *char_platform_sys; // 0x2bec
    u8 pad7b[0x2bf8 - 0x2bf0];
    AISYS_s *aisys;                               // 0x2bf8
    i32 processor_count;                          // 0x2bfc
    u8 processors[0x4780 - 0x2c00];               // 0x2c00, 0xdc-byte LEVELSCRIPTPROCESS
    void *ai_path_cnx_control_sys;                // 0x4780
    void *ai_path_cnx_helper_sys;                 // 0x4784
    struct AITRIGGERSETSYS_s *ai_trigger_set_sys; // 0x4788
    u8 pad478c[0x4790 - 0x478c];
    struct TELEPORT_s *teleports;                      // 0x4790
    i32 teleport_count;                                // 0x4794
    struct ZIPUP_s *zipups;                            // 0x4798
    i32 zipup_count;                                   // 0x479c
    struct TUBE_s *tubes;                              // 0x47a0
    i32 tube_count;                                    // 0x47a4
    struct DOOR_s *doors;                              // 0x47a8
    i32 door_count;                                    // 0x47ac
    struct DOOR_s *start_door;                         // 0x47b0
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;         // 0x47b4
    struct GIZBUILDITSYS_s *giz_buildit_sys;           // 0x47b8
    struct GIZFORCESYS_s *giz_force_sys;               // 0x47bc
    struct GIZDIGSYS_s *giz_dig_sys;                   // 0x47c0
    struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x47c4
    i32 equivalent_group_count;                        // 0x47c8
    u8 pad47cc[0x47d0 - 0x47cc];
    struct PUSHBLOCK_s *pushblocks; // 0x47d0
    i32 pushblock_count;            // 0x47d4
    u8 pad47d8[0x47f4 - 0x47d8];
    struct SPINNER_s *spinners;       // 0x47f4
    i32 spinner_count;                // 0x47f8
    void *spinner_pool;               // 0x47fc
    struct GRABBERSYS_s *grabber_sys; // 0x4800
    u8 pad4804[0x4808 - 0x4804];
    struct RIPPLEEFFECT_s *ripple_effects; // 0x4808
    i32 ripple_effect_count;               // 0x480c
    i32 ripple_effect_indices[2];          // 0x4810
    struct sGizFlockSys *gizflock_sys;     // 0x4818
    struct SpecialObj0065e720 *splines;    // 0x481c
    i32 spline_count;                      // 0x4820
    LEVELSFXENTRY_s level_sfx[64];         // 0x4824
    i32 level_sfx_count;                   // 0x4c24
    u8 pad8b1[0x51a8 - 0x4c28];
    struct FADER_s *faders; // 0x51a8
    i32 fader_count;        // 0x51ac
    u8 pad8b2[0x51bc - 0x51b0];
    struct PORTALDOOR_s *portal_doors; // 0x51bc
    i32 portal_door_count;             // 0x51c0
    u8 pad51c4[0x51cc - 0x51c4];
    struct TIGHTROPE_s *tightropes;     // 0x51cc
    i32 tightrope_count;                // 0x51d0
    struct SIGNAL_s *signals;           // 0x51d4
    i32 signal_count;                   // 0x51d8
    struct LEVER_s *levers;             // 0x51dc
    i32 lever_count;                    // 0x51e0
    struct GIZPANELSYS_s *gizpanel_sys; // 0x51e4
    u8 pad51e8[0x51ec - 0x51e8];
    struct TECHNO_s *technos;                     // 0x51ec
    i32 techno_count;                             // 0x51f0
    struct GRAPPLE_s *grapples;                   // 0x51f4
    i32 grapple_count;                            // 0x51f8
    struct SHARD_s *shards;                       // 0x51fc
    i32 shard_count;                              // 0x5200
    struct WHIPPER_s *whippers;                   // 0x5204
    i32 whipper_count;                            // 0x5208
    struct ATTRACTO_s *attractos;                 // 0x520c
    i32 attracto_count;                           // 0x5210
    struct LEDGE_s *ledges;                       // 0x5214
    i32 ledge_count;                              // 0x5218
    struct SECURITYDOORSYS_s *securitydoor_sys;   // 0x521c
    Unk_WorldInfo5220 *p5220;                     // 0x5220
    i32 gizmo_blowup_type_count;                  // 0x5224
    i32 gizmo_blowup_count;                       // 0x5228
    struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x522c
    GIZMOBLOWUP_s *gizmo_blowups;                 // 0x5230
    u8 pad5234[0x5250 - 0x5234];
    struct numtx_s *gizmo_blowup_mtx_buffer; // 0x5250
    u8 pad5254[0x5258 - 0x5254];
    i32 gizmo_blowup_extra_types;                     // 0x5258
    f32 f525c;                                        // 0x525c
    struct MINICUT_s *minicuts;                       // 0x5260
    struct MINICUTPART_s *minicut_parts;              // 0x5264
    i32 minicut_count;                                // 0x5268
    struct GIZTIMER_s *giz_timers;                    // 0x526c
    i32 giz_timer_count;                              // 0x5270
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys; // 0x5274, saga name
    struct GIZRANDOMSYS_s *giz_randoms;               // 0x5278
    struct GIZSPECIALSYS_s *giz_special_sys;          // 0x527c
    struct GAMEANTINODESYS_s *game_antinode_sys;      // 0x5280
    struct EDGIZSHADOW_s *shadow_editor;              // 0x5284
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;          // 0x5288
    u8 pad528c[0x52f8 - 0x528c];
    struct PLUGSYS_s *plug_sys;     // 0x52f8
    struct PUZZLESYS_s *puzzle_sys; // 0x52fc
    u8 pad5300[0x5304 - 0x5300];
    i32 belt_active; // 0x5304
    u32 ripple_mtls; // 0x5308
    u8 pad530c[0x53ac - 0x530c];
    struct vufnt_s *font;        // 0x53ac
    void *shop;                  // 0x53b0, shop_unk.cpp
    void *lightning;             // 0x53b4
    u8 pad53b8[0x53c8 - 0x53b8]; // WorldInfo[] stride is 0x53c8
};

extern unsigned int g_unk00ec63c8;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void PlaySfx(char *name, nuvec_s *pos);
void PlaySfxAndSetVolume(char *name, nuvec_s *pos, f32 volume);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

struct SGO_Action_s {
    char *name;
    u32 flags;
};

extern CHARCONTEXTINFO *CInfo;
extern i16 lb1_var_00941770[4][8];
struct SGO_Action_s;
extern SGO_Action_s *lb1_var_00942cb0;
extern i32 lb1_var_9cb06c;
extern nuvec_s poopos[2];
extern i32 lb1_var_009cb0e4;
struct ANIMPACKET_s;
struct WORLDINFO_s;
extern i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
struct JPad;
struct JModelData;
struct JModel;
struct JGameChar;
struct JCharData;
struct SOCKSYS_s;
struct JObj;

struct JPad {
    u32 pad0[1];
    u32 buttons_held; // 0x4
    u32 pad8[8];
    f32 input_magnitude; // 0x28
    u32 pad2c[4];
    f32 waggle_magnitude; // 0x3c
    u32 pad40[5];
    nuvec_s *operator_data; // 0x54
};

struct JModelData {
    u32 pad0[26];
    void *anim68; // 0x68
    void *anim6c; // 0x6c
    void *anim70; // 0x70
    u32 pad74[36];
    void *anim104; // 0x104
    u32 pad108[7];
    void *anim124; // 0x124
};

struct JModel {
    u32 pad0[3];
    JModelData *model_data_b; // 0xc
    u32 pad10[1];
    void *poi[0x40]; // 0x14
};

struct JGameChar {
    u32 pad0[41];
    f32 idle_speed;   // 0xa4
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u32 padb4[2];
    f32 unknown_bc;    // 0xbc
    f32 jump_speed;    // 0xc0
    f32 jump_duration; // 0xc4
    u32 padc8[1];
    f32 second_jump_speed; // 0xcc
    u32 padd0[2];
    f32 velocity_seek_rate; // 0xd8
    u32 paddc[11];
    f32 turn_rate;            // 0x108
    f32 high_speed_turn_rate; // 0x10c
    f32 acceleration_time;    // 0x110
    f32 deceleration_time;    // 0x114
    u32 pad118[6];
    f32 lean_factor;        // 0x130
    f32 second_lean_factor; // 0x134
    u32 pad138[1];
    u32 flags_13c; // 0x13c
    u32 pad140[1];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    u32 flags_14c; // 0x14c
    u32 pad150[42];
    i8 streak_joints[0x20][2]; // 0x1f8
};

struct JCharData {
    u32 pad0[1];
    u32 model_flags; // 0x4
    u32 pad8[7];
    JGameChar *game_character; // 0x24
    u32 pad28[2];
    f32 collision_radius; // 0x30
    u32 pad34[2];
    f32 model_scale; // 0x3c
};

struct JObj {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e;
    u8 floor_surface; // 0x24f
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects; // 0x253
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870;
    i8 sock_index; // 0x871
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898;
    u8 pad899;
    u8 candidate_count; // 0x89a
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u32 pad97c[3];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u32 pad990[2];
    f32 context_duration; // 0x998
    u32 pad99c[3];
    JObj *force_target; // 0x9a8
    u32 blowup_target;  // 0x9ac
    u32 b9b0;           // 0x9b0
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9bc
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation; // 0x9d0
    u8 pad9d2;
    u8 pad9d3;
    u8 pad9d4;
    u8 turn_direction; // 0x9d5
    u8 pad9d6;
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da;
    u8 character_context; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de;
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags; // 0x9e4
    u32 pad9e8[96];
    u32 glow_pending; // 0xb68
    u32 padb6c[3];
    f32 glow_radius; // 0xb78
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind; // 0xb83
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 pad10e0[19];
    JPad *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObj *takeover_source; // 0x1158
    u32 pad115c[16];
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
    u32 pad11b0[2];
    u32 p11b8; // 0x11b8
    u32 pad11bc[3];
    f32 f11c8; // 0x11c8
    u32 pad11cc[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 pad125c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[35];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;          // 0x130c
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b;
    u8 b131c; // 0x131c
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket; // 0x1325
    u8 pad1326;
    u8 pad1327;
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e; // 0x132e
    u32 pad1330[4];
    f32 turn_seek; // 0x1340
    u32 pad1344[42];
    f32 run_speed_override; // 0x13ec
    u32 pad13f0[7];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u32 pad141c[1];
    u8 use_action; // 0x1420
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x1440
    u32 pad144c[68];
    f32 hover_height_override; // 0x155c
    u32 pad1560[15];
    u16 w159c; // 0x159c
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle; // 0x15aa
    u32 pad15ac[1];
    i16 id; // 0x15b0
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1;
    u8 movement_mode; // 0x15c2
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull; // 0x15fc
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1608
    u32 pad1614[11];
    u16 jump_anim; // 0x1640
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuMtxSetRotationXInline(f32 *m, i32 a);
static void NuMtxRotateYInline(f32 *m, i32 a);
static void NuMtxRotateZInline(f32 *m, i32 a);
void SetWeaponIn(GameObject_s *object);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);

struct Unk4c3920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern GameObject_s *player;
extern f32 FRAMETIME;
i32 qrand(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern u32 lb1_var_0095f72c;
extern u32 lb1_var_0095f728;

i32 Techno_FindOperator(void *target, GAMEPAD_s **pad, GameObject_s **operator_object);

f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 FUN_004880b0(WORLDINFO_s *w, GameObject_s *o);
#define OF(T, off) (*(T *)(o + (off)))
u16 GamePad_InputAngle(struct GameObject_s *object, struct GAMEPAD_s *pad);

struct Unk4bd420Bits {
    u32 bits0 : 9;
    u32 bit9 : 1;
    u32 bits10 : 22;
};

struct JHeld {
    u32 pad0[5];
    u32 flags_14; // 0x14
};

f32 AnimDuration(i32, i32, f32, f32, i32);
extern i32 Cheat_IsOn(CHEAT_s *cheat);

extern void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel, f32 f1, i32 d, f32 f2, f32 f3, GameObject_s *obj, i32 e,
                       i32 f);

void FUN_005805e0(GameObject_s *obj);
i32 lb1_fn_0042f410(Unk0042f410Obj *o);
i32 CannotKill(struct Obj005dfb50 *obj);

static u32 FUN_004bf140(GameObject_s *go, GameObject_s *owner) {
    JObj *target = (JObj *)go;
    i8 context;
    JGameChar *data;
    if ((target->flags_1fc & 1) == 0 || (target->flags_1fc & 0x1000) == 0 || target->dead != 0 || target->b24d == 0 ||
        (owner != NULL && go == owner) || target->player_index != 0xff || (target->flags_140c & 0x80000000) != 0 ||
        CannotKill((Obj005dfb50 *)target) != 0 || target->character_model->model_data_b->anim104 == NULL) {
        return 0;
    }
    context = target->character_context;
    if (context == 0x39 || context == 0x3c || context == 0x3b || context == 0x17 || context == 0x41 || context == 0xf || context == 0x68 ||
        context == 0x47 || context == 0x46 || context == 0x6b || context == 0x6c || (target->character_data->model_flags & 0x10) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_13c & 0x8000) != 0 || (((CInfoEntry *)CInfo)[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_144 & 0x200000) == 0;
}

static i32 Unk_004bf280(GameObject_s *go, GameObject_s *owner) {
    JObj *target = (JObj *)go;
    i8 context;
    u32 flags;
    if (!lb1_fn_0042f410((Unk0042f410Obj *)target) || (owner != NULL && go == owner) || target->player_index != 0xff ||
        (target->flags_140c & 0x80000000) != 0 || CannotKill((Obj005dfb50 *)target) != 0) {
        return 0;
    }
    flags = target->character_data->game_character->flags_13c;
    if ((flags & 0x40) != 0) {
        return 0;
    }
    context = target->character_context;
    if (context == 0x3c || context == 0xf || context == 0x68 || context == 0x47 || context == 0x46 || context == 0x6b || context == 0x6c) {
        return 0;
    }
    return (flags & 0x8000) == 0;
}

i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void lb1_fn_0043d5b0(Unk43d5b0 *p);

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void PlaySfx(char *name, struct nuvec_s *position);
void GameCam_HitJudder(void);
extern i32 lb1_var_00aca580;
extern f32 lb1_var_009612e4;

static void FUN_00580e50(JObj *object) {
    if (object->character_context == 0x41) {
        if (AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8), object->context_animation, 1, 0) == 0) {
            return;
        }
        object->context_duration += FRAMETIME;
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
            object->character_context = 0xff;
        }
        return;
    }
    if (*(u32 *)((u8 *)object + 0x1580) & 0x10) {
        if (object->takeover_source == 0 && !(object->flags_1fc & 0x80) && Techno_FindOperator(object, 0, 0) == 0) {
            if (object->character_context != 0x3e && object->character_context != 0x2b && object->character_context != 0x4b) {
                if (object->character_context == 0x17) {
                    object->context_timer = 1000000000.0f;
                } else {
                    DeactivatePlayer((GameObject_s *)object, 1000000000.0f, 0);
                }
            }
        } else if (object->character_context == 0x17) {
            lb1_fn_0043d5b0((Unk43d5b0 *)object);
        }
    }
    if (object->character_context != 0x17) {
        return;
    }
    f32 *playing = 0;
    if (((void **)object->character_model->model_data_b)[object->context_animation] != 0) {
        playing = AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8), object->context_animation, 1, 0);
        if (playing == 0) {
            return;
        }
    }
    object->context_duration += FRAMETIME;
    if (playing != 0) {
        if (object->context_animation == 0x81) {
            f64 elapsed = object->context_duration;
            if (AnimDuration(object->id, 0x81, 0.0f, 0.0f, 1) <= elapsed) {
                if (object->character_model->model_data_b->anim104 == 0) {
                    lb1_fn_0043d5b0((Unk43d5b0 *)object);
                    return;
                }
                object->context_animation = 0x41;
                if (object->context_timer != 1000000000.0) {
                    object->context_timer -= object->context_duration;
                }
                object->context_duration = 0.0f;
            }
        } else if (!((*(u8 ***)((u8 *)object->character_model + 8))[object->context_animation][4] & 2)) {
            f64 elapsed = object->context_duration;
            if (AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 1) <= elapsed && lb1_var_00aca580 == 0) {
                lb1_fn_0043d5b0((Unk43d5b0 *)object);
                return;
            }
        }
    }
    if (object->context_timer != 1000000000.0 && object->context_duration > object->context_timer) {
        lb1_fn_0043d5b0((Unk43d5b0 *)object);
    }
    if (!(object->f988 > 0.0f)) {
        return;
    }
    object->f988 -= FRAMETIME;
    if (!(object->f988 <= 0.0f)) {
        return;
    }
    f32 range;
    f32 duration;
    i32 kind;
    if (object->b9df == 2) {
        kind = 2;
        range = 3.0f;
        duration = lb1_var_009612e4;
    } else {
        if (lb1_var_009cb0e4 == 0 || object->b9df != 1) {
            return;
        }
        kind = 1;
        range = 1.0f;
        duration = 5.0f;
    }
    range *= range;
    i32 count = 0;
    JObj *targets[10];
    JObj *candidate = (JObj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT && count < 10; ++i, ++candidate) {
        if (kind == 1) {
            if (!FUN_004bf140((GameObject_s *)candidate, (GameObject_s *)object)) {
                continue;
            }
        } else if (kind == 2) {
            if (!Unk_004bf280((GameObject_s *)candidate, (GameObject_s *)object)) {
                continue;
            }
        } else {
            continue;
        }
        if (NuVecDistSqr(&candidate->collision_position, &object->collision_position, 0) < range) {
            targets[count++] = candidate;
        }
    }
    i32 selected;
    if (count > 1) {
        selected = qrand() / (0xffff / count + 1);
    } else if (count == 1) {
        selected = 0;
    } else {
        selected = -1;
    }
    if (selected == -1) {
        return;
    }
    JObj *target = targets[selected];
    if (DeactivatePlayer((GameObject_s *)target, duration, 0)) {
        target->b9df = (u8)kind;
        ((Unk4bd420Bits *)&target->context_flags)->bit9 = ((Unk4bd420Bits *)&object->context_flags)->bit9;
        if (target->b9df == 2) {
            PlaySfx("R2Zap", &object->collision_position);
            AddGameDebris((APIDEBRISSYS_s *)(((Unk4c3920World *)(*(WORLDINFO_s **)&g_unk00ec63c8))->p138),
                          ((i16(*)[8]) & lb1_var_00941770[0][2])[((Unk4bd420Bits *)&target->context_flags)->bit9 ? 0 : 2][0],
                          &target->collision_position);
            GameCam_HitJudder();
        }
        target->f988 = (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
    }
}

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
extern i32 lb1_var_00ac7454;

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b, i32 c, i32 d);

static void FUN_004bfa00(GameObject_s *go) {
    char *o = (char *)go;
    f32 previous;
    f32 time;
    char *target;
    i16 animation;
    if (*(u8 *)(o + 0x9db) != 0x38) {
        return;
    }
    previous = *(f32 *)(o + 0x98c);
    time = *(f32 *)(o + 0x98c) + FRAMETIME;
    *(f32 *)(o + 0x98c) = time;
    if (*(f32 *)(o + 0x998) <= time || ((animation = *(i16 *)(o + 0x9d0)) != 0x1f && *(char **)(o + 0x9a8) == NULL)) {
        goto clear;
    }
    target = *(char **)(o + 0x9a8);
    if (target == NULL || (*(u8 *)(o + 0x9e4) & 0x40) != 0) {
        return;
    }
    if (((void **)*(char **)(*(char **)(o + 0x50) + 0xc))[animation] != NULL) {
        f32 *frame = AnimPlaying((ANIMPACKET_s *)(o + 8), animation, 1, 0);
        f32 start;
        f32 end;
        if (frame == NULL) {
            return;
        }
        start = AnimListFrame((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9d0), 1);
        if (!(start >= 1.0f)) {
            return;
        }
        if (!(*frame >= start)) {
            return;
        }
        end = AnimListFrame((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9d0), 2);
        if (!(end >= 1.0f)) {
            return;
        }
        if (!(*frame <= end)) {
            return;
        }
    } else {
        f32 halfway = (f32)(*(f32 *)(o + 0x998) * 0.5);
        if (!(previous < halfway)) {
            return;
        }
        if (!(halfway <= time)) {
            return;
        }
    }
    i32 joint = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x1ec);
    if (*(u8 *)(o + 0x258) != 0 && joint != -1 && *(void **)(*(char **)(o + 0x50) + 0x14 + joint * 4) != NULL &&
        NuVecDistSqr((nuvec_s *)(o + 0xbc8 + joint * 0x40), (nuvec_s *)(target + 0x80), NULL) > (f64)(0.7f * 0.7f)) {
        return;
    }
    if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0x13c) & 0x8000) == 0) {
        *(u32 *)(o + 0x9e4) |= 0x40;
        GameAudio_PlaySfx(0x6d, (nuvec_s *)(target + 0x80), 0, 0);
        lb1_var_00ac7454 = 1;
        ObjHitObj(go, (GameObject_s *)target, 2, 0, 0, 1);
        u16 angle = (u16)NuAtan2D(*(f32 *)(target + 0x80) - *(f32 *)(o + 0x80), *(f32 *)(target + 0x88) - *(f32 *)(o + 0x88));
        nuvec_s direction;
        time = *(f32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0xac);
        direction.x = NuSinApprox(angle);
        direction.z = NuCosApprox(angle);
        *(f32 *)(target + 0x68) = direction.x * time + *(f32 *)(target + 0x68);
        *(f32 *)(target + 0x70) = time * direction.z + *(f32 *)(target + 0x70);
    }
    return;
clear:
    *(u8 *)(o + 0x9db) = 0xff;
}

static void BeastCrushCode(JObj *object) {
    f32 *frame;
    f32 event;
    if (object->character_context != 0x3f) {
        return;
    }
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
        object->character_context = 0xff;
        if ((object->context_flags & 0x40) != 0) {
            return;
        }
    } else {
        frame = AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8), object->context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        event = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->context_animation, 0);
        if (!(event >= 1.0f && *frame >= event)) {
            return;
        }
    }
    if (object->force_target != NULL) {
        KillGameObject((GameObject_s *)object->force_target, 2, 0);
    }
    object->flags_1310 &= ~4;
    object->context_flags |= 0x40;
}

void FastWeaponOut(GameObject_s *object, i32 force_sound);
struct AddPartParams;
extern AddPartParams Default_ADDPART;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *object);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void lb1_fn_0063a620(char *obj);

struct SpdView {
    char pad0[0x54];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x13c];
            u32 f13c;
        } *p24;
    } *p54;

    char pad58[0x15b0 - 0x58];
    u16 s15b0;
};

extern u16 id_TREX;
extern u16 id_RIDECROC;
extern u16 id_RAPTOR;
extern i16 id_POISONBATTRAP;
extern f32 PUNCHGAP;
extern f32 lb1_var_00965608;

static void Jump_GetSpeeds(SpdView *o, f32 *pc, f32 *pa) {
    if (o->p54->p24->f13c & 0x1000) {
        u16 s = o->s15b0;
        if (s == id_TREX) {
            *pa = *pc = 1.5f;
        } else if (s == id_RIDECROC) {
            *pa = *pc = 1.2f;
        } else if (s == id_RAPTOR || s == (u16)id_POISONBATTRAP) {
            *pa = *pc = 1.0f;
        } else {
            *pa = *pc = 0.6f;
        }
    } else {
        *pc = PUNCHGAP;
        *pa = lb1_var_00965608;
    }
}

extern f32 lb1_var_00965614;
extern f32 lb1_var_0096560c;
extern u16 lb1_var_961b28;
extern u16 lb1_var_961b2c;
extern i32 lb1_var_009605b0;
extern i32 lb1_var_009604bc;
extern i32 lb1_var_00960534;
extern i32 lb1_var_00936e34;
extern i32 lb1_var_009c34f8;
extern i32 lb1_var_00ace094;
extern i32 lb1_var_00ac7380;

struct J2340Opp {
    i32 a, b, c, d;
};

i32 Unk_AnimState(struct Unk5e7900Obj *c, f32 *out);

i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask, i16 *out, i32 max);

i32 lb1_fn_005e7660(i16 *list, i32 n, i32 exclude);
i32 lb1_fn_00607140(struct Unk00607140Obj *obj, i32 flag);
i32 Rail_GetRailId(struct List006326a0 *list, struct Big006326e0 *e);

i32 lb1_fn_0063acd0(struct Unk63acd0Obj *obj, i32 idx, Unk5e7600Ent *ents, i32 n, i16 *out, i32 max);

nuvec_s *lb1_fn_0063a750(struct Unk63a750Obj *attacker, struct Unk63a750Obj *target, f32 unused, f32 gap);

i32 NetCharMatches(struct NetCharView *p, i32 v);
i32 lb1_fn_0040f840(struct Unk40f840Obj *obj);
void lb1_fn_005a0200(char *obj);
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 a, f32 b, i32 c);

void SelectOpponent(GameObject_s *obj, f32 range, f32 angle, i32 a, i32 b, CONTEXTOPPONENT_s *out, u32 flags);

void SetWeaponOut(GameObject_s *object);

struct PunchRail {
    char pad0[0xa70 - 0x0];
    f32 side; // 0xa70
    char pada74[0xa84 - 0xa74];
};

struct PunchRails {
    PunchRail *rails; // 0x0
    char pad4[0x6 - 0x4];
    i16 count; // 0x6
};

struct PunchWorld {
    char pad0[0x528c - 0x0];
    PunchRails *rails; // 0x528c
};

struct PunchType {
    char pad0[0x13c - 0x0];
    u32 flags13c; // 0x13c
    char pad140[0x148 - 0x140];

    union {
        u32 flags148;

        struct {
            u32 : 29;
            u32 rail_fighter : 1;
        };
    };

    u32 flags14c; // 0x14c
};

struct PunchData {
    char pad0[0x24 - 0x0];
    PunchType *type; // 0x24
};

struct PunchModel {
    char pad0[0xc - 0x0];
    void **anims; // 0xc
};

struct PunchPad {
    char pad0[0x26 - 0x0];
    u16 input_angle; // 0x26
    f32 magnitude;   // 0x28
};

struct PunchMove {
    char pad0[0x40 - 0x0];
    f32 timer; // 0x40
    char pad44[0x4c - 0x44];
    f32 duration; // 0x4c
    char pad50[0x5c - 0x50];
    i32 target;   // 0x5c
    i32 blowup;   // 0x60
    i32 target_c; // 0x64
    i32 target_d; // 0x68
    char pad6c[0x70 - 0x6c];
    i32 target_b; // 0x70
    char pad74[0x84 - 0x74];
    i16 animation; // 0x84
    i16 queued;    // 0x86
    u8 branch;     // 0x88
    char pad89[0x8a - 0x89];
    u8 input_latched; // 0x8a
    char pad8b[0x8c - 0x8b];
    u8 stage; // 0x8c
    u8 b8d;   // 0x8d
    u8 b8e;   // 0x8e
    char pad8f[0x92 - 0x8f];
    u8 b92;  // 0x92
    u8 kind; // 0x93
    char pad94[0x98 - 0x94];

    union {
        u32 flags;

        struct {
            u32 combo : 1;
            u32 : 5;
            u32 event_done : 1;
            u32 behind : 1;
            u32 : 22;
            u32 hit_done : 1;
        };
    };
};

struct PunchObj {
    char pad0[0x8 - 0x0];
    u8 anim_packet[0x39 - 8]; // 0x08
    u8 anim_blending;         // 0x39
    char pad3a[0x50 - 0x3a];
    PunchModel *model; // 0x50
    PunchData *data;   // 0x54
    char pad58[0x5a - 0x58];
    u16 movement_angle; // 0x5a
    char pad5c[0x1fc - 0x5c];

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 player : 1;
        };
    };

    char pad200[0x24d - 0x200];
    u8 ground_flags; // 0x24d
    char pad24e[0x254 - 0x24e];
    u8 draw_result; // 0x254
    char pad255[0x94c - 0x255];

    union {
        PunchMove move; // 0x94c

        struct {
            char pad94c[0x9db - 0x94c];
            i8 context; // 0x9db
        };
    };

    char pad9e8[0x10f8 - 0x9e8];
    f32 f10f8; // 0x10f8
    char pad10fc[0x112c - 0x10fc];
    PunchPad *pad; // 0x112c
    char pad1130[0x1148 - 0x1130];
    char *p1148; // 0x1148
    char pad114c[0x11f0 - 0x114c];
    f32 quick_shoot_timer; // 0x11f0
    char pad11f4[0x130c - 0x11f4];
    u32 flags130c; // 0x130c

    union {
        u32 flags1310;

        struct {
            u32 weapon_out : 1;
        };
    };

    char pad1314[0x131d - 0x1314];
    u8 b131d; // 0x131d
    char pad131e[0x132b - 0x131e];
    i8 combo_style; // 0x132b
    char pad132c[0x1418 - 0x132c];
    u32 flags1418; // 0x1418
    char pad141c[0x1420 - 0x141c];
    u8 use_action; // 0x1420
    char pad1421[0x15b0 - 0x1421];
    i16 character; // 0x15b0
    char pad15b2[0x15c1 - 0x15b2];
    u8 b15c1; // 0x15c1
    char pad15c2[0x15c9 - 0x15c2];
    u8 attack_override; // 0x15c9
};

static void FUN_00583460(GameObject_s *obj, i32 pressed, i32 held, i32 require_target, i32 suppress_combo, f32 cooldown) {
    PunchObj *object = (PunchObj *)obj;
    i32 rail_fighter = object->data->type->rail_fighter;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (object->quick_shoot_timer > 0.0f) {
        object->quick_shoot_timer -= FRAMETIME;
    }
    f32 punch_gap;
    f32 punch_charge_gap;
    f32 opponent_range = lb1_var_00965614;
    Jump_GetSpeeds((SpdView *)object, &punch_gap, &punch_charge_gap);
    if (require_target != 0) {
        require_target = lb1_var_009c5a04 != 0 && object->use_action != 5 ? 2 : 1;
    }
    if (object->attack_override == 7) {
        return;
    }
    if (object->use_action == 5) {
        pressed = 1;
    }
    i32 switched = 0;
    J2340Opp opponent;
    i16 list[64];
    f32 duration;
    if (object->player && (object->context == 0x26 || object->context == 0x76) &&
        (object->move.kind == 0 || (object->move.kind == 1 && object->move.input_latched == 0)) && object->move.event_done &&
        (((object->move.animation == 0x56 || object->move.animation == 0x111) && (object->pad->magnitude > 0.0f || pressed != 0)) ||
         (object->move.kind == 1 && object->pad->magnitude > 0.0f && (lb1_var_009c34f8 == 0 || held == 0))) &&
        Unk_AnimState((struct Unk5e7900Obj *)object, 0)) {
        object->context = -1;
        switched = 1;
    }

    if (object->context == 0x26 || object->context == 0x76) {
        f32 *frame = AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->move.animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        if ((object->move.input_latched == 0 && pressed != 0) || object->context == 0x76) {
            if (object->player) {
                if (!object->move.event_done && !(object->move.timer <= object->move.duration)) {
                    object->move.input_latched = 1;
                } else {
                    object->move.input_latched = 2;
                }
            } else {
                object->move.input_latched = qrand() / 0x8000 + 1;
            }
        }
        f32 end_frame;
        if (!object->move.hit_done) {
            end_frame = AnimListFrame((CHARACTERMODEL_s *)object->model, object->move.animation, 3);
            if (end_frame >= 1.0f && *frame >= end_frame) {
                object->move.hit_done = 1;
            }
        }
        if (object->move.kind == 1 && object->move.input_latched != 0 &&
            (end_frame = AnimListFrame((CHARACTERMODEL_s *)object->model, object->move.animation, 3)) >= 1.0f && *frame >= end_frame) {
            object->move.timer = 0.0f;
        } else if (object->move.input_latched != 0 && object->move.timer <= object->move.duration) {
            object->move.timer = 0.0f;
        } else {
            object->move.timer -= FRAMETIME;
        }
        if (object->move.timer <= 0.0f) {
            if (object->context != lb1_var_009605b0) {
                object->context = -1;
            }
            if (!object->move.event_done) {
                lb1_fn_0063a750((struct Unk63a750Obj *)object, (struct Unk63a750Obj *)object->move.target, punch_gap, punch_charge_gap);
            }
            if (lb1_var_009c34f8 != 0 && object->context == -1 && object->move.input_latched == 0 && held != 0 && object->player &&
                object->ground_flags != 0 && (object->data->type->flags13c & 0x20000000) != 0 && object->p1148 != NULL &&
                object->p1148[0x189] == 0 && object->b15c1 > 0 && (object->flags1310 & 0x20) != 0 && object->draw_result != 0 &&
                object->f10f8 > 0.0f) {
                if (lb1_fn_0040f840((struct Unk40f840Obj *)object)) {
                    object->flags130c |= 0x1000000;
                }
            } else if (suppress_combo == 0 && !object->move.behind && object->move.stage < 2 && object->move.input_latched != 0 &&
                       object->attack_override != 6) {
                SelectOpponent((GameObject_s *)object, opponent_range, punch_charge_gap, 1, 0, (CONTEXTOPPONENT_s *)&opponent, 3);
                if (require_target == 0 || opponent.a != 0 || opponent.b != 0) {
                    i32 reset = 1;
                    object->move.stage++;
                    if (object->move.kind == 1) {
                        i32 count = lb1_fn_0063acd0((struct Unk63acd0Obj *)object, object->move.animation,
                                                    (Unk5e7600Ent *)((i32)lb1_var_00942cb0), 0x1a3, list, 0x40);
                        if (count > 0) {
                            object->move.animation = lb1_fn_005e7660(list, count, object->move.animation);
                            object->move.stage = 1;
                            if (object->move.b8d < 0xff) {
                                object->move.b8d++;
                            }
                            if (object->anim_blending == 0) {
                                reset = 0;
                            }
                        } else {
                            object->context = -1;
                        }
                    } else if (object->move.combo) {
                        i32 alternates[4];
                        alternates[1] = -1;
                        alternates[2] = -1;
                        alternates[3] = -1;
                        if (object->move.stage == 1) {
                            if (object->move.input_latched == 2) {
                                object->move.branch = 2;
                                alternates[0] = 1;
                            } else {
                                object->move.branch = 1;
                                alternates[0] = 2;
                            }
                        } else {
                            if (object->move.branch == 2) {
                                object->move.branch = (object->move.input_latched == 2) + 5;
                            } else {
                                object->move.branch = (object->move.input_latched == 2) + 3;
                            }
                            alternates[0] = 6;
                            alternates[1] = 5;
                            alternates[2] = 4;
                            alternates[3] = 3;
                        }
                        object->move.animation = object->move.queued + object->move.branch;
                        if (object->model->anims[object->move.animation] == NULL) {
                            for (i32 i = 0; i < 4 && alternates[0] != -1; ++i) {
                                i32 animation = object->move.queued + alternates[i];
                                if (object->model->anims[animation] != NULL) {
                                    object->move.animation = animation;
                                    break;
                                }
                            }
                        }
                    } else if (object->move.stage == 1) {
                        object->move.animation = object->move.animation == 0x10f ? 0x110 : 0x55;
                    } else {
                        object->move.animation = object->move.animation == 0x110 ? 0x111 : 0x56;
                    }
                    if (object->model->anims[object->move.animation] != NULL) {
                        duration = AnimDuration(object->character, object->move.animation, 0.0f, 0.0f, 0);
                        if ((object->flags1418 & 0x20000) != 0) {
                            duration = 1.0f / lb1_var_0096560c * duration;
                        }
                        if (duration > 0.0f) {
                            object->move.timer = duration;
                            object->context = 0x26;
                            object->move.target = opponent.a;
                            object->move.blowup = opponent.b;
                            object->move.target_c = opponent.c;
                            if (object->move.combo && object->move.stage < 2) {
                                object->move.duration = 0.2f;
                            } else {
                                object->move.duration = 0.0f;
                            }
                            object->move.event_done = 0;
                            object->move.timer += object->move.duration;
                            object->move.input_latched = 0;
                            if (reset != 0) {
                                ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                            }
                            if ((object->data->type->flags148 & 0x20000) == 0) {
                                lb1_fn_005a0200((char *)object);
                            }
                            if (object->move.target == 0 && object->move.blowup == 0) {
                                object->movement_angle = GamePad_InputAngle((GameObject_s *)object, (GAMEPAD_s *)object->pad);
                            }
                        }
                    }
                }
            }
            if (lb1_var_00936e34 == 0 && object->context == -1) {
                if ((object->flags1310 & 1) != 0) {
                    FastWeaponOut((GameObject_s *)object, 1);
                }
                if (cooldown != 0.0f) {
                    object->quick_shoot_timer = cooldown;
                }
            }
        } else if (!object->move.event_done) {
            f32 hit_frame = AnimListFrame((CHARACTERMODEL_s *)object->model, object->move.animation, 0);
            if (hit_frame > 0.0f && *frame >= hit_frame) {
                lb1_fn_0063a750((struct Unk63a750Obj *)object, (struct Unk63a750Obj *)object->move.target, punch_gap, punch_charge_gap);
            }
        }
        return;
    }

    if (cooldown != 0.0f && object->quick_shoot_timer > 0.0f) {
        object->quick_shoot_timer -= FRAMETIME;
        return;
    }
    if (object->ground_flags == 0 && !rail_fighter) {
        return;
    }
    if (object->context != -1 && object->context != lb1_var_009605b0 && object->context != lb1_var_009604bc &&
        !(object->player && lb1_var_00960534 != -1 && object->context == lb1_var_00960534 &&
          lb1_fn_00607140((struct Unk00607140Obj *)object, 0)) &&
        !NetCharMatches((struct NetCharView *)object, 0x26)) {
        return;
    }
    if (lb1_var_00ace094 != 0 && require_target == 0 && (object->data->type->flags13c & 0x20000000) != 0 &&
        (lb1_var_009c34f8 == 0 || !(object->pad->magnitude > 0.0f))) {
        if (!((object->player && (object->flags1310 & 0x200) != 0) || (!object->player && pressed != 0))) {
            return;
        }
    } else if (pressed == 0) {
        return;
    }

    i32 toggle_style = 0;
    i32 previous_style = -1;
    SelectOpponent((GameObject_s *)object, opponent_range, punch_charge_gap, 1, object->use_action == 5, (CONTEXTOPPONENT_s *)&opponent, 3);
    if (lb1_var_00960534 != -1 && object->context == lb1_var_00960534) {
        if (opponent.a == 0 && opponent.b == 0 && opponent.c == 0 && opponent.d == 0) {
            return;
        }
        if (opponent.a == object->move.target || opponent.b == object->move.target_b) {
            return;
        }
    }
    if (opponent.a == 0 && !object->player && object->attack_override == 0 && object->use_action != 5) {
        return;
    }
    PunchMove move = object->move;
    move.b92 = 0xff;
    move.b8e = 0;
    if (opponent.b != 0 && (*(u8 *)(opponent.b + 0x122) & 0x10) != 0) {
        move.animation = 3;
    } else {
        i32 count = CollectMatching((Unk5e7600Obj *)object->model, (Unk5e7600Ent *)((i32)lb1_var_00942cb0), 0x1a3, 0x10, list, 0x40);
        if (count > 0) {
            move.animation = lb1_fn_005e7660(list, count, -1);
            move.kind = 1;
            move.b8d = 1;
            move.behind = 0;
            move.stage = 0;
        } else if (rail_fighter) {
            i32 rail = Rail_GetRailId((struct List006326a0 *)(((PunchWorld *)world)->rails), (struct Big006326e0 *)object);
            if (rail < 0 || rail >= ((PunchWorld *)world)->rails->count) {
                return;
            }
            if (object->pad->input_angle > 0x9555 && object->pad->input_angle < 0xeaaa) {
                if (!(((PunchWorld *)world)->rails->rails[rail].side < -0.01f)) {
                    return;
                }
                move.animation = lb1_var_961b28;
                move.behind = lb1_var_9cb06c;
                move.stage = 2;
                move.kind = 0;
            } else if (object->pad->input_angle > 0x1555 && object->pad->input_angle < 0x6aaa) {
                if (!(((PunchWorld *)world)->rails->rails[rail].side > 0.01f)) {
                    return;
                }
                move.animation = lb1_var_961b2c;
                move.behind = lb1_var_9cb06c;
                move.stage = 2;
                move.kind = 0;
            } else {
                return;
            }
        } else if (opponent.a != 0 && lb1_var_9cb06c != 0) {
            move.behind = 1;
            move.animation = 0x94;
            move.kind = 0;
            move.stage = 0;
        } else if (opponent.b != 0 && lb1_var_00ac7380 != 0) {
            move.behind = 1;
            move.animation = 0x94;
            move.kind = 0;
            move.stage = 0;
        } else if (object->attack_override != 0) {
            switch (object->attack_override) {
                case 1:
                    move.animation = 0x51;
                    move.behind = 0;
                    move.stage = 2;
                    move.kind = 0;
                    break;
                case 2:
                    move.animation = 0x55;
                    move.behind = 0;
                    move.stage = 2;
                    move.kind = 0;
                    break;
                case 3:
                    move.animation = 0x56;
                    move.behind = 0;
                    move.stage = 2;
                    move.kind = 0;
                    break;
                case 4:
                    move.behind = 1;
                    move.animation = 0x94;
                    move.kind = 0;
                    move.stage = 0;
                    break;
                case 5:
                    move.animation = 0x64;
                    move.kind = 0;
                    break;
                case 6:
                    lb1_fn_0063a620((char *)object);
                    return;
                case 7:
                    return;
                default:
                    move.kind = 0;
                    move.animation = 0x51;
                    move.behind = 0;
                    move.stage = 0;
                    break;
            }
        } else {
            move.animation = 0x51;
            move.kind = 0;
            move.behind = 0;
            move.stage = 0;
            toggle_style = 1;
            previous_style = object->combo_style;
        }
    }

    move.combo = 0;
    if (lb1_var_00936e34 != 0 && (move.animation == 0x51 || move.animation == 0x10f) && move.stage == 0) {
        PunchModel *model = object->model;
        i32 has_first = model->anims[0x2e] != NULL;
        i32 has_second = model->anims[0x35] != NULL;
        if (has_first && has_second) {
            object->combo_style = object->combo_style == 0;
        } else if (has_first) {
            object->combo_style = 0;
        } else if (has_second) {
            object->combo_style = 1;
        } else {
            object->combo_style = -1;
        }
        if (object->combo_style != -1) {
            i32 selected = object->combo_style != 0 ? 0x35 : 0x2e;
            if (model->anims[selected] != NULL) {
                move.combo = 1;
                move.queued = selected;
                move.branch = 0;
                move.animation = selected;
                goto selected_animation;
            }
        }
    }
    if (toggle_style != 0) {
        object->combo_style = previous_style == 0;
        if (object->combo_style == 1 && object->model->anims[0x10f] != NULL) {
            move.animation = 0x10f;
        }
    }
selected_animation:
    if (require_target == 2 && opponent.a == 0 && opponent.b != 0) {
        return;
    }
    if (object->model->anims[move.animation] == NULL) {
        return;
    }
    if (require_target != 0 && opponent.a == 0 && opponent.b == 0) {
        return;
    }

    duration = AnimDuration(object->character, move.animation, 0.0f, 0.0f, 0);
    if ((object->flags1418 & 0x20000) != 0) {
        duration = 1.0f / lb1_var_0096560c * duration;
    }
    if (duration > 0.0f) {
        if (object->context == 0x59) {
            GameCam_Blend(NULL, 0.5f, 0.0f, 1);
        }
        object->move = move;
        object->move.timer = duration;
        object->context = 0x26;
        *(J2340Opp *)&object->move.target = opponent;
        object->move.event_done = 0;
        object->move.hit_done = 0;
        object->move.input_latched = 0;
        f32 extra = object->move.combo ? 0.2f : 0.0f;
        object->move.duration = extra;
        if (!object->move.behind) {
            object->move.timer = duration + extra;
        }
        if (switched == 0 && (object->data->type->flags14c & 0x80) == 0) {
            ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
        }
        if ((object->data->type->flags148 & 0x20000) == 0) {
            lb1_fn_005a0200((char *)object);
        }
        if ((object->data->type->flags13c & 0x20) != 0) {
            object->flags1310 |= 1;
            SetWeaponOut((GameObject_s *)object);
        } else {
            object->weapon_out = (object->flags130c & 0x80000) != 0 || object->b131d == 1;
            SetWeaponIn((GameObject_s *)object);
        }
    }
}

struct APIDEBRISSYS_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
#undef OF
#define OF(T, off) (*(T *)((char *)object + (off)))

struct MoveCharData {
    union {
        i32 anims[1]; // 0x00, indexed by animation
        char pad0[0x14];
    };

    i32 i14; // 0x14
    char pad18[0xac - 0x18];
    i32 i0ac; // 0xac
    char pad0b0[0x104 - 0xb0];
    i32 i104; // 0x104
    char pad108[0x14c - 0x108];
    i32 i14c; // 0x14c
    i32 i150; // 0x150
    char pad154[0x164 - 0x154];
    i32 i164; // 0x164
    char pad168[0x1ac - 0x168];
    i32 i1ac; // 0x1ac
    char pad1b0[0x2d8 - 0x1b0];
    i32 i2d8; // 0x2d8
    char pad2dc[0x2e4 - 0x2dc];
    i32 i2e4; // 0x2e4
};

struct MoveCharacter {
    char pad0[4];
    u32 model_flags; // 4
    char pad8[0x24 - 8];
    MoveCharConfig *config; // 0x24
};

struct MoveModel {
    char pad0[0xc];
    MoveCharData *data; // 0xc
    char pad10[4];
    void *points_of_interest[1]; // 0x14
};

struct MovePad {
    nupad_s *bound_pad; // 0x00
    char pad4[8 - 4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    char pad2c[0x5a - 0x2c];

    union {
        u8 runtime_flags; // 0x5a

        struct {
            u8 low_flags : 4;
            u8 forced_flag : 1;
        } bits;

        struct {
            u16 low_flags : 4;
            u16 forced_flag : 1;
        } wbits;
    };
};

struct MoveObj;

struct MoveGlow {
    nuvec_s glow_position; // +0xb58
    void *glow_object;     // +0xb64
    void *glow_pending;    // +0xb68
    f32 glow_alpha;        // +0xb6c
    f32 glow_target;       // +0xb70
    f32 glow_recovery;     // +0xb74
    f32 glow_radius;       // +0xb78
    f32 glow_hold;         // +0xb7c
    i16 glow_model;        // +0xb80
    u8 glow_kind;          // +0xb82
    u8 glow_pending_kind;  // +0xb83
};

struct MoveAnimPacket {
    i32 pad[12];
};

struct MoveObj {
    char pad0[0x8];
    MoveAnimPacket anim_packet; // 0x08
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    char pad3a[0x3e - 0x3a];
    u16 animation_index; // 0x3e
    char pad40[0x42 - 0x40];
    i16 requested_animation; // 0x42
    char pad44[0x50 - 0x44];
    MoveModel *model;              // 0x50
    MoveCharacter *character_data; // 0x54
    u16 facing_angle;              // 0x58
    u16 move_angle;                // 0x5a
    nuvec_s position;              // 0x5c
    f32 velocity_x;                // 0x68
    f32 velocity_y;                // 0x6c
    f32 velocity_z;                // 0x70
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    char pad180[0x188 - 0x180];
    f32 f188; // 0x188
    char pad18c[0x194 - 0x18c];
    f32 upper_y; // 0x194
    char pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    char pad1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0

    union {
        u8 flags_1f8; // 0x1f8
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc; // 0x1fc

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1; // 0x80
            u32 mid : 4;
            u32 character : 1; // 0x1000
        } b1fc;
    };

    char pad200[0x24c - 0x200];
    i8 player_index;          // 0x24c
    u8 ground_flags;          // 0x24d
    u8 previous_ground_flags; // 0x24e
    char pad24f[0x254 - 0x24f];
    u8 model_draw_result; // 0x254
    char pad255[2];
    u8 dead; // 0x257
    char pad258[1];
    u8 object_id; // 0x259
    char pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y; // 0x8b8
    char pad8bc[0x94c - 0x8bc];
    f32 external_force_x; // 0x94c
    f32 external_force_y; // 0x950
    f32 external_force_z; // 0x954
    char pad958[0x988 - 0x958];
    f32 context_hover_target_y; // 0x988
    f32 context_timer;          // 0x98c
    char pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    char pad99c[0x9a8 - 0x99c];
    MoveObj *force_target; // 0x9a8
    char pad9ac[0x9bc - 0x9ac];
    MoveGlowPart *force_throw_part; // 0x9bc
    char pad9c0[0x9d0 - 0x9c0];
    i16 context_animation; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    char pad9da[0x9db - 0x9da];

    union {
        u8 character_context; // 0x9db
        i8 context_id;
    };

    char pad9dc[0x9df - 0x9dc];
    u8 action_movement_state; // 0x9df
    char pad9e0[0x9e2 - 0x9e0];
    i8 hit_variant; // 0x9e2
    char pad9e3;

    union {
        u32 context_variant_flags; // 0x9e4

        struct {
            u32 low : 9;
            u32 b9 : 1; // 0x200
        } v9e4;
    };

    char pad9e8[0xb58 - 0x9e8];
    MoveGlow glow; // 0xb58
    char padb84[0x1108 - 0xb84];
    nuvec_s attack_target_position; // 0x1108
    u32 attack_target_velocity[3];  // 0x1114
    char pad1120[0x112c - 0x1120];
    MovePad *pad; // 0x112c
    char pad1130[0x1160 - 0x1130];
    MoveObj *parent_object; // 0x1160
    i32 parent_mode;        // 0x1164
    char pad1168[0x11b4 - 0x1168];
    MoveObj *force_throw_target; // 0x11b4
    char pad11b8[4];
    MoveObj *force_action_target; // 0x11bc

    f32 ground_contact_grace_timer; // 0x11c0
    char pad11c4[0x11c8 - 0x11c4];
    f32 airborne_input_timer; // 0x11c8
    char pad11cc[0x11d4 - 0x11cc];
    f32 communicate_blend; // 0x11d4
    char pad11d8[0x1204 - 0x11d8];
    f32 quick_shoot_timer; // 0x1204
    char pad1208[0x120c - 0x1208];
    f32 hud_icon_timer; // 0x120c
    char pad1210[0x1230 - 0x1210];
    f32 nearby_floor_distance; // 0x1230
    char pad1234[0x123c - 0x1234];
    f32 fall_animation_timer; // 0x123c
    char pad1240[0x127c - 0x1240];
    f32 f127c; // 0x127c
    char pad1280[0x12f6 - 0x1280];
    u16 force_heading; // 0x12f6
    char pad12f8[0x130c - 0x12f8];

    union {
        u32 flags_e20; // 0x130c

        struct {
            u32 low : 7;
            u32 choke : 1;          // 0x80
            u32 lightning : 1;      // 0x100
            u32 take_over : 1;      // 0x200
            u32 highlight_only : 1; // 0x400
            u32 mid : 9;
            u32 glowing : 1; // 0x100000
        } e20;
    };

    u32 flags_e24; // 0x1310
    char pad1314[0x131b - 0x1314];
    char rocket_shot_fired; // 0x131b
    u8 jump_variant_state;  // 0x131c
    char pad131d[0x1323 - 0x131d];
    u8 bolt_fire_phase; // 0x1323
    char pad1324[0x140c - 0x1324];
    u32 portal_flags; // 0x140c
    u32 flags_1410;   // 0x1410
    u32 flags_ef0;    // 0x1414
    char pad1418[0x1440 - 0x1418];
    f32 target_velocity_x; // 0x1440
    char pad1444[4];
    f32 target_velocity_z; // 0x1448
    char pad144c[0x1464 - 0x144c];
    f32 facing_x; // 0x1464
    char pad1468[4];
    f32 facing_z; // 0x146c
    char pad1470[0x1548 - 0x1470];
    f32 reflection_height; // 0x1548
    char pad154c[0x15b0 - 0x154c];
    i16 character_id; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1;
    u8 movement_mode;      // 0x15c2
    u8 reflection_enabled; // 0x15c3
    u8 reflection_active;  // 0x15c4
    char pad15c5;
    u8 max_hitpoints; // 0x15c6
    i8 current_hp;    // 0x15c7
    char pad15c8[0x1618 - 0x15c8];
    MoveThrowForce *gizforce_target; // 0x1618
    char pad161c[0x1624 - 0x161c];
    void *gizforce_target_object; // 0x1624
    char pad1628[0x162c - 0x1628];
    u16 default_idle; // 0x162c
};

i32 CannotKill(Obj005dfb50 *obj);

void FUN_007cb4e0(struct GameObject_s *object_);

struct nuhspecial_s;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);
extern u32 lb1_var_0095f734;
void PlaySfx(char *name, nuvec_s *position);

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 a);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 ignored);

void FUN_007cb4e0(struct GameObject_s *);
typedef void (*FUN_007cb4e0_fn)(MoveObj *object);

i32 CannotKill(GameObject_s *obj);

static void UpdateFallAnimationTimer(MoveObj *object) {
    i16 animation = object->requested_animation;
    if (animation == 5 ||
        ((object->character_data->model_flags & 0x20) != 0 && (animation == 0x28 || animation == 0x4b || animation == 0x4c))) {
        object->fall_animation_timer += FRAMETIME;
    } else {
        object->fall_animation_timer = 0.0f;
    }
}

i32 lb1_fn_005cfe60(struct MoveObj *obj_, i32 action);

static void BeastStartFallCode(MoveObj *object) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        UpdateFallAnimationTimer(0);
    }
    if (object->character_context == 0xff && object->jump_variant_state == 0 && object->ground_flags != 0 &&
        object->previous_ground_flags == 0 && object->f127c <= 0.0f) {
        if ((object->fall_animation_timer >= 0.2f || (object->flags_e24 & 0x2000) != 0) &&
            ((object->flags_e24 & 0x2000) != 0 || object->pad->input_magnitude == 0.0f ||
             ((object->flags_1fc & 0x80) == 0 && object->model->data->i164 != 0))) {
            lb1_fn_005cfe60(object, -1);
        }
    }
    if (object->ground_flags != 0) {
        object->flags_e24 &= ~0x2000;
    }
}

void KeepWeaponOut(GameObject_s *object);
void PartStop_Poo(PART_s *part);

struct PooLevObj {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 pad0f;
};

struct Unk4cd9a0World {
    char pad0[0x12c];
    GravityLevel *level; // 0x12c
    Unk4cd9a0Area *area; // 0x130
    char pad134[4];
    Unk4cd9a0Sys *sys;
    char pad13c[0x2b04 - 0x13c];
    PooLevObj *lev_objs; // 0x2b04
};

extern u32 lb1_var_0095f730;

struct PooAddPart {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity; // 0x08
    void *owner;       // 0x0c
    u32 pad10;
    f32 radius;  // 0x14
    f32 radius2; // 0x18
    f32 gravity; // 0x1c
    u32 pad20;
    nuhspecial_s *special; // 0x24
    i32 id;                // 0x28
    u32 flags;             // 0x2c
    u32 pad30[8];
    void (*stop_fn)(PART_s *part); // 0x50
    u32 pad54;
    i32 (*draw_fn)(PART_s *part); // 0x58
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step; // 0x9c
    u32 pada0[(0xb4 - 0xa0) / 4];
    f32 fb4; // 0xb4
    u32 padb8[(0xd4 - 0xb8) / 4];
    u8 fd4; // 0xd4
    u8 padd5;
    u16 padd6;
};

extern i32 lb1_var_00963240;
PART_s *AddPart(AddPartParams *params);
PART_s *FindPart(nuvec_s *position, i32 player, void *owner);
i32 PartDraw_Flickerer(PART_s *part);

void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel, f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

static void FUN_0057a650(GameObject_s *object) {
    if (lb1_var_00963240 != -1 && ((Unk4cd9a0World *)(*(WORLDINFO_s **)&g_unk00ec63c8))->lev_objs[lb1_var_00963240].active != 0) {
        nuvec_s position;
        i32 locator = object->p54->p24->poo_locator;
        if (locator != -1 && object->p50->locator_present[locator] != 0) {
            position = *(nuvec_s *)((f32 *)&object->locator_matrices[locator] + 12);
        } else {
            i32 angle = object->movement_angle;
            position.x = object->collision_position.x - NuSinApprox(angle) * object->radius;
            position.y = object->collision_position.y;
            position.z = object->collision_position.z - NuCosApprox(angle) * object->radius;
        }

        if (object->character_context == 0x37) {
            f32 previous = object->context_timer;
            object->context_timer = object->context_timer + FRAMETIME;
            if (object->context_timer >= object->context_duration) {
                object->character_context = -1;
            } else {
                f32 half = object->context_duration * 0.5;
                if (previous < half && object->context_timer >= half) {
                    PlaySfx("Lego_Poo", &position);
                    nuvec_s velocity;
                    velocity.x = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5 - NuSinApprox(object->movement_angle);
                    velocity.y = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5;
                    velocity.z = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5 - NuCosApprox(object->movement_angle);
                    if (Cheat_IsOn(&lb1_var_00936f10[CHEAT_POOMONEY])) {
                        nuvec_s direction;
                        NuVecNorm(&direction, &velocity);
                        f32 random = (f32)qrand() * (f64)(1.0f / 65535.0f);
                        i32 count = random < (f64)0.2f ? 1000 : random < (f64)0.8f ? 100 : 10;
                        AddPickups(count, 0, 0, 0, &position, &direction, 0.0f, -1, 1.0f, 2000000.0f, 0, 0, 0);
                    }
                    if (Cheat_IsOn(&lb1_var_00936f10[CHEAT_POO])) {
                        PooAddPart params = (*(PooAddPart *)&Default_ADDPART);
                        nuvec_s center;
                        numtx_s matrix;
                        NuMtxSetRotationXInline((f32 *)&matrix, qrand());
                        NuMtxRotateYInline((f32 *)&matrix, qrand());
                        NuMtxRotateZInline((f32 *)&matrix, qrand());
                        NuMtxTranslate(&matrix, &position);
                        params.matrix = &matrix;
                        params.velocity = &velocity;
                        NuSpecialGetRadius(
                            (nuhspecial_s *)(&((Unk4cd9a0World *)(*(WORLDINFO_s **)&g_unk00ec63c8))->lev_objs[lb1_var_00963240].special),
                            &center, &params.radius);
                        params.radius2 = params.radius;
                        params.gravity = -6.0f;
                        params.id = lb1_var_00963240;
                        params.special = &((Unk4cd9a0World *)(*(WORLDINFO_s **)&g_unk00ec63c8))->lev_objs[lb1_var_00963240].special;
                        params.time_step = FRAMETIME;
                        params.fb4 = 5.0f;
                        params.flags = 0x390;
                        params.owner = object;
                        params.stop_fn = PartStop_Poo;
                        params.draw_fn = PartDraw_Flickerer;
                        PART_s *part = AddPart((AddPartParams *)&params);
                        if (part != 0) {
                            *(GameObject_s **)((u8 *)part + 0xd4) = object;
                            *(i32 *)((u8 *)part + 0x228) = ObjHitObj_Flags((GameObject_s *)object);
                        }
                    }
                }
            }
        } else if ((object->p112c->buttons_pressed & lb1_var_0095f730) != 0 && (object->p54->p24->flags148 & 0x800) != 0 &&
                   object->character_context == -1 && object->ground_flags != 0 && (object->b1fc & 0x80) != 0 &&
                   (Cheat_IsOn(&lb1_var_00936f10[CHEAT_POO]) || Cheat_IsOn(&lb1_var_00936f10[CHEAT_POOMONEY]))) {
            object->context_timer = 0.0f;
            object->character_context = 0x37;
            object->context_animation = object->s162c;
            object->context_duration = 0.6f;
        }

        if (object->b24c != 0 && object->b24c != 1) {
            object->f1228 = 0.0f;
            return;
        }
        PART_s *part = FindPart(0, -1, object);
        object->f1228 = SeekLinearF(object->f1228, part != 0 ? 1.0f : 0.0f, FRAMETIME);
        if (object->f1228 > 0.0f) {
            poopos[object->b24c] = position;
            PlaySfxAndSetVolume("FliesLp", &poopos[object->b24c], object->f1228);
        }
    }
}

int ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);

f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

f32 NuSinApprox(i32 angle);

void ApplyGravity(void *obj, f32 *gravity, f32 hover_height, f32 seek_rate, f32 *ground_height);

struct DragWorld {
    char pad0[0x130];
    char *area;
};

void DropInOutCode(struct Unk42de40 *o);
void ApplyGravity(void *o, f32 *a, f32 b, f32 c, f32 *d);
struct CHARACTERMODEL_s;

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 loop);

void SetWeaponIn(GameObject_s *o);
#undef OF
#define OF(T, off) (*(T *)(object + (off)))
PART_s *AddPart(AddPartParams *parameters);

struct PlayerPad {
    u32 pad0;
    u32 lo;
    u32 hi;
};

i32 Techno_FindOperator(void *object, GAMEPAD_s **pad, GameObject_s **out);
void KeepWeaponOut(GameObject_s *o);
void FUN_00921520(char *o);
void FUN_008df520(GameObject_s *o, f32 dt);
void FUN_0092a9a0(GameObject_s *o, i32 a, i32 b, i32 c);

void EngineNoiseCode(struct GameObject_s *, int, int);
typedef void (*EngineNoiseCode_fn)(struct Unk59f6d0Obj *obj, i32 flag, i32 amount);

void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume);
void FUN_0088ae90(char *obj);
void FUN_00791af0(GameObject_s *o);
void JumpCode(GameObject_s *o, i32 a, i32 b, u32 c, i32 d, i32 e, i32 f);
void FUN_007b3af0(WORLDINFO_s *world, GameObject_s *object);
void FUN_00796ad0(char *object, i32 flag);
i32 NuAtan2D(f32 x, f32 z);
extern i32 lb1_var_00965498;

void FUN_007ca100(struct GameObject_s *);
typedef void (*FUN_007ca100_fn)(MoveObj *object);

void Move_BEAST(GameObject_s *go) {
    char *object = (char *)go;
    DropInOutCode((struct Unk42de40 *)go);
    if (!(OF(u8, 0x130c) & 0x20)) {
        if (OF(u8, 0x9db) == 0x73) {
            f32 time = OF(f32, 0x98c) - FRAMETIME;
            OF(f32, 0x98c) = time;
            if (time <= 0.0f) {
                OF(u8, 0x9db) = 0xff;
            }
        }
        ApplyGravity((void *)go, 0, 0.0f, 8.0f, 0);
        KeepWeaponOut(go);
        FUN_005805e0(go);
        FUN_00921520((char *)go);
        FUN_0088ae90((char *)go);
        FUN_00791af0(go);
        ((FUN_007cb4e0_fn)FUN_007cb4e0)((MoveObj *)go);
        ((FUN_007ca100_fn)FUN_007ca100)((MoveObj *)go);
        if (lb1_var_00965498 != 0) {
            FUN_00796ad0(object, OF(PlayerPad *, 0x112c)->hi & lb1_var_0095f728);
        } else {
            FUN_00796ad0(object, OF(PlayerPad *, 0x112c)->hi & lb1_var_0095f734);
        }
        FUN_00580e50((JObj *)go);
        FUN_008df520(go, FRAMETIME);
        BeastStartFallCode((MoveObj *)go);
        BeastCrushCode((JObj *)go);
        FUN_004bfa00(go);
        f32 time = (OF(u8, 0x1fc) & 0x80) ? 1.0f : 2.0f;
        FUN_00583460(go, OF(PlayerPad *, 0x112c)->hi & lb1_var_0095f72c, 0, 0, 1, time);
        FUN_0057a650((GameObject_s *)go);
        FUN_0092a9a0(go, 0, 0, 0);
        ((EngineNoiseCode_fn)EngineNoiseCode)((struct Unk59f6d0Obj *)go, OF(u8, 0x9db) == 0x17, (i32) * (f32 *)(OF(char *, 0x112c) + 0x28));
        FUN_007b3af0((WORLDINFO_s *)(((DragWorld *)(*(WORLDINFO_s **)&g_unk00ec63c8))), go);
        PlayerPad *pad = OF(PlayerPad *, 0x112c);
        JumpCode(go, pad->hi & lb1_var_0095f728, pad->lo & lb1_var_0095f728, 0x80, 0, 0, -1);
        FUN_004880b0((*(WORLDINFO_s **)&g_unk00ec63c8), go);
    }
}

struct LEVELDATA_s;
