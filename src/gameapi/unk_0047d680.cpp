// from lb1 batman/unk_00431950.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct AILOCATOR_s;
struct AIPATHCNX_s;
struct AIPATH_s;
struct AISYS_s;
struct APIDEBRISSYS_s;
struct AddPartParams;
struct BOLT_s;
struct BlowupTarget_s;
struct CABLE_s;
struct DOOR_s;
struct FRAME_PAD;
struct GIZMOBLOWUP;
struct GIZMOBLOWUPTYPE_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct GIZTORPMACHINESYS_s;
struct GIZTURRET_s;
struct LEVELDATA_s;
struct LEVEL_OBJECT_RUNTIME_s;
struct NUDISPLAYSPECIAL;
struct NuDynamicLight;
struct Obj005dfb50;
struct PowerObjView;
struct Unk0048dd90Obj;
struct Unk004fc450Obj;
struct Unk5f04d0Obj;
struct Unk63a200Obj;
struct Unk_GameObject1144;
struct Unk_GameObject50;
struct Unk_WorldInfo5220;
struct gizobstacle_s;
struct nudisplay_list_s;
struct nugobject_s;
struct nugspline_s;
struct nuinstance_s;
struct nuinstanim_s;
struct numtl_s;
struct nupad_s;
struct AddPartParams;
typedef struct GAMEANIMOBJ_s GAMEANIMOBJ;
typedef struct GAMEANIMOBJPOOL_s GAMEANIMOBJPOOL;
typedef struct nugscn_instance_bounds_s NUGSCN_INSTANCE_BOUNDS;
struct Obj005dfb50;
struct Unk0048dd90Obj;
struct Unk004fc450Obj;
struct Unk5f04d0Obj;
struct Unk63a200Obj;
struct nupad_s;
struct nugscn_s;

typedef struct AREADATA_s {
    char dir[0x40];           // 0x00
    char file[0x20];          // 0x40
    i16 levels[0xe];          // 0x60, level ids into LDataList
    u32 flags;                // 0x7c, bit 0x40: keep area models in cutscenes
    f32 object_scale;         // 0x80, ScaleGameObject's radius multiplier
    u8 index;                 // 0x84
    u8 level_count;           // 0x85
    u8 pad86[0x8c - 0x86];    // 0x86
    u16 challenge_trial_time; // 0x8c
    u8 episode_index;         // 0x8e, set by InitGameAfterConfig
    u8 area_index;            // 0x8f, its place in that episode
    u8 pad90[0x92 - 0x90];    // 0x90
    i16 minikit_id;           // 0x92
    u8 pad94[0x98 - 0x94];    // 0x94
    i32 true_hero_targets[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
    u8 pada0[0xbc - 0xa0];    // 0xa0
} AREADATA;

struct numtx_s;
struct nuvec_s;
struct vufnt_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;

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

typedef struct numtx_s NUMTX;

typedef struct nulistlnk_s {
    struct nulistlnk_s *next;
    struct nulistlnk_s *prev;
} NULISTLNK;

typedef struct nulisthdr_s {
    NULISTLNK *head;
    NULISTLNK *tail;
} NULISTHDR;

typedef struct COINPACKET_s {
    u32 coins;              // 0x00
    f32 scale;              // 0x04
    u16 lastcoin;           // 0x08
    u8 active;              // 0x0a
    u8 field_0xb;           // 0x0b
    f32 double_score_timer; // 0x0c
} COINPACKET;

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];
    u64 flags; // 0x08, 0x10: the context owns the animation
} CHARCONTEXTINFO;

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

extern GAMECAMERA_s *GameCam;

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
    i16 overlay_animation;     // 0x4a, -1 = none
    f32 f4c;                   // 0x4c
    Unk_GameObject50 *p50;     // 0x50
    Unk_GameObject54 *p54;     // 0x54
    u16 facing_angle;          // 0x58, Action_SetCurrentSpeed rotates velocity by it
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    u8 pad_velocity[0x1f70];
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
    u64 collide_mask; // 0x1e8, CollidingWithObject: what I am
    u64 collide_with; // 0x1f0, CollidingWithObject: what I touch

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
    u64 collision_exclusion_bits; // 0x268

    union {
        u64 mask270; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness;      // 0x270
            i32 seen_opponents; // 0x274
        };
    };

    u64 area_mask; // 0x278, bit per AI trigger area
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
            u64 route_mask; // 0x3c0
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
    nuvec_s hand_position;  // 0xb2c
    u64 carried_item_flags; // 0xb38, PlayerItems_GetAllCarriedItemFlags
    u8 pad12b[0xb48 - 0xb40];

    union {
        u64 ub48; // 0xb48, Condition_GotGun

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
        u64 mask13c8; // 0x13c8, bit per object (RemoveGameObject)

        struct {
            u32 mask13c8_lo; // 0x13c8
            u32 mask13c8_hi; // 0x13cc
        };
    };

    union {
        u64 mask13d0; // 0x13d0, bit per object (RemoveGameObject)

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
    u8 pad108[0x14];
    u32 flags10c;     // 0x10c, KillPart: 0x20000 = owns debris
    i32 pickup_data;  // 0x110
    i32 pickup_flags; // 0x114
    u8 pad_pad118[0x10];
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

struct GAMEANIMSET_s;

typedef struct GAMEANIMSYS_s {
    NULISTHDR active;            // 0x00
    NULISTHDR stopped;           // 0x08
    i32 set_count;               // 0x10
    struct GAMEANIMSET_s **sets; // 0x14
} GAMEANIMSYS;

typedef struct GAMEANIMSET_s {
    NULISTLNK links;   // 0x00
    u8 object_count;   // 0x08
    u8 animated_count; // 0x09

    union {
        u16 flags;    // 0x0a: 1, 2 stop requested, 4 active, 8 stopped
        u8 flags_low; // 0x0a

        struct {
            u16 playing : 1;
            u16 stopped : 1;
            u16 in_active_list : 1;
        };
    };

    f32 fc;                // 0x0c
    f32 min_frame;         // 0x10
    f32 max_frame;         // 0x14
    i32 state;             // 0x18
    GAMEANIMOBJPOOL *pool; // 0x1c
    GAMEANIMSYS *system;   // 0x20
    GAMEANIMOBJ *objects;  // 0x24
} GAMEANIMSET;

typedef struct GIZOBSTACLE_s {
    char name[0x10];        // 0x00
    nuvec_s position;       // 0x10
    nuvec_s position2;      // 0x1c
    nuvec_s v28;            // 0x28
    GAMEANIMSET *parts;     // 0x34
    GameObject_s *pusher;   // 0x38
    GameObject_s *object3c; // 0x3c, the object named name40
    char name40[0x10];      // 0x40
    f32 f50;                // 0x50
    f32 f54;                // 0x54
    f32 trigger_radius;     // 0x58
    f32 control;            // 0x5c
    f32 f60;                // 0x60
    f32 f64;                // 0x64
    f32 f68;                // 0x68
    f32 f6c;                // 0x6c
    f32 f70;                // 0x70
    f32 f74;                // 0x74
    f32 f78;                // 0x78
    f32 f7c;                // 0x7c
    f32 f80;                // 0x80
    nuvec_s v84;            // 0x84
    u32 flags90;            // 0x90
    i32 i94;                // 0x94
    u8 pad98[0x9c - 0x98];
    u32 i9c;     // 0x9c
    u32 ia0;     // 0xa0
    nuvec_s va4; // 0xa4
    f32 fb0;     // 0xb0
    i16 sb4;     // 0xb4
    i16 sb6;     // 0xb6
    i16 sb8;     // 0xb8
    i16 sba;     // 0xba
    i16 sbc;     // 0xbc, resolved in PostLoad when flags bit 12 is set
    i16 sbe;     // 0xbe
    u8 pad_sfx[0x90];
    i16 sfx[2]; // 0xc0
    u8 bc4;     // 0xc4
    u8 pad_mode[0x8];
    u8 mode; // 0xc5
    u8 bc6;  // 0xc6
    u8 padc7[0xc8 - 0xc7];

    union {
        u32 flags; // 0xc8

        struct {
            u32 active : 1;            // bit 0
            u32 visible : 1;           // bit 1
            u32 techno_controlled : 1; // bit 2
            u32 push_controlled : 1;   // bit 3
            u32 b4 : 7;
            u32 b11 : 1; // bit 11
            u32 b12 : 1;
            u32 stay_open : 1; // bit 13
            u32 stay_shut : 1; // bit 14
            u32 b15 : 1;       // bit 15
            u32 b16 : 1;       // bit 16
            u32 b17 : 1;       // bit 17
            u32 b18 : 1;       // bit 18
            u32 b19 : 1;       // bit 19
            u32 b20 : 1;       // bit 20
            u32 b21 : 1;
            u32 b22 : 1; // bit 22
        };
    };
} GIZOBSTACLE;

static f32 FUN_0047ba40(i32 angle) {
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
    return FUN_0047ba40(angle + 0x4000);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

int qrand(void);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

typedef struct ATTRACTO_s {
    numtx_s transform;       // 0x00
    char name[0x10];         // 0x40
    nuvec_s pos;             // 0x50
    u16 angle;               // 0x5c
    u8 capacity;             // 0x5e
    u8 collected_count;      // 0x5f
    i16 platform_id;         // 0x60
    i8 f62;                  // 0x62
    u8 active : 1;           // 0x63
    u8 visible : 1;          // 0x63 bit 1
    u8 filled : 1;           // 0x63 bit 2
    u8 drawn : 1;            // 0x63 bit 3
    nuvec_s active_position; // 0x64
    f32 scale;               // 0x70
    f32 timer;               // 0x74
    u16 ground_angle_z;      // 0x78
    u16 ground_angle_x;      // 0x7a
} ATTRACTO;

struct TORPEDOPACKET_s {         // size 0x88
    u8 count;                    // 0x00
    u8 flags;                    // 0x01
    u8 ricochet_count;           // 0x02
    u8 pickup_state;             // 0x03
    u8 target_type;              // 0x04
    u8 unknown_05[3];            // 0x05
    f32 pickup_timer;            // 0x08
    f32 ricochet_time;           // 0x0c
    f32 steal_timer;             // 0x10
    u32 pickup_data[5];          // 0x14
    u32 pickup_flags[5];         // 0x28
    nuvec_s pickup_positions[5]; // 0x3c
    nuvec_s ricochet_position;   // 0x78

    union { // size 0x4 by target_type (TORPEDO_TARGET_*)
        void *target;
        struct GIZMOBLOWUP *target_blowup;
        struct GIZTURRET_s *target_turret;
        struct gizobstacle_s *target_obstacle;
    }; // 0x84
};

struct LEVELSFXENTRY_s {
    nuvec_s position; // 0x00
    i16 id;           // 0x0c
    u8 references;    // 0x0e
    u8 pad0f;
};

struct GAMECAMERA_s;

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

struct AREADATA_s;
static f32 FUN_0047ba40(i32 angle);
static f32 NuCosApprox(i32 angle);

struct EpisodeCheckGame {
    char pad0[0x7bd4];
    u16 v;
    u8 gold_bricks; // 0x7bd6
    char pad1[0x7be1 - 0x7bd7];
    u8 flag;
};

struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
struct SOCKPOSITION_s;
extern f32 FRAMETIME;
extern i16 lb1_var_00941770[4][8];
extern WORLDINFO_s *WORLD;
extern i32 VehicleArea;
extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
extern "C" void ReCalculateCompletionPoints();
struct WORLDINFO_s;
struct GAMEANIMSYS_s;
struct nuhspecial_s;
struct PART_s;

struct ADDPART_s {
    NUMTX *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity;   // 0x08
    GameObject_s *owner; // 0x0c
    u32 pad10;
    f32 startRadius; // 0x14
    f32 pad18;
    f32 gravity; // 0x1c
    u32 pad20;
    nuhspecial_s *special; // 0x24
    i32 partId;            // 0x28
    u32 flags;             // 0x2c
    u8 pad_pad30[0x7];
    u32 pad30[4];
    void (*collisionFn)(PART_s *part); // 0x40
    u32 pad44[(0x9c - 0x44) / 4];
    f32 timeStep; // 0x9c
    u8 pad_pada0[0x17];
    u32 pada0[(0xd8 - 0xa0) / 4];
};

extern struct MagicPartIndy g_unk00ed5a10;
void KillPart(PART_s *part, i32 reason);

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *parameters);

void FUN_008fa8f0(PART_s *part);

void FUN_007c7b40(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel, f32 spd, f32 grav);

i32 ObjHitObj_Flags(GameObject_s *object);
i32 NewBlockAction(Unk63a200Obj *obj);
void NewRumble(struct nupad_s *pad, float strength, i32);

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);

void FUN_00578700(char *p);
i32 getMaxTorpedos(Unk004fc450Obj *obj);

// from saga-pc legogame/game.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
struct WORLDINFO_sTcs;
struct gameobject_s;
struct level_data_s;
struct area_data_s;
extern "C" void InitGameMode(void);

typedef struct GIZMO_PICKUP_TYPE {
    u8 pad00[0x15];
    u8 random_model_count; // 0x15
    u8 pad16[0x1f74];
    u8 flags; // 0x1f8a
    u8 pad1f8b;
    i16 first_model_id; // 0x1f8c
    u8 pad1f8e[0x2];
} GIZMO_PICKUP_TYPE;

extern i32 NewMode;
void MenuReset(void);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define APIOBJECT_FLAG_IN_USE 0x1
#define APIOBJECT_FLAG_CHARACTER 0x1000
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x138];
    struct player_coin_packet_s *coin_packet; // 0x138
    u8 pad13c[0x64c];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x4c];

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

    u8 pad50[0x874];
    PLAYERPACKET player; // 0x8c4
    u8 pad104c[0xcac];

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
} GAMEOBJECT;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x128];
    struct level_data_s *current_level; // 0x128
    struct area_data_s *area;           // 0x12c
    u8 pad130[0x507c];
} WORLDINFO;

extern int g_unk0105d0a4;

typedef struct player_coin_packet_s {
    u8 pad00[0xc];
    i16 last_coin; // 0xc
    u8 pad0e[0x6];
} PLAYER_COIN_PACKET;

extern struct GameObject_s *g_unk01056a98[];
void SetPlayer(void);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct area_data_s {
    u8 pad00[0x7a];
    u16 flags; // 0x7a
    u8 pad7c[0x20];
} AREA_DATA;

struct PLAYERPACKET;
extern "C" f32 VehicleAreaRememberSpeed;
extern "C" void AveragePlayerCurrentSpeedMul(void);
extern "C" f32 GetVehicleAreaRememberSpeed(void);

enum LEVEL_FLAGS {
    LEVEL_CONFIG_LOADED = 0x1,                   /* set once the level's config file has been read */
    LEVEL_GAMEPLAY = 0x2,                        /* a playable level: AI and gizmos load (status_level clears it) */
    LEVEL_TERRAIN = 0x8,                         /* the level has terrain (status_level clears it) */
    LEVEL_FLAT_TERRAIN = 0x10,                   /* flat_terrain */
    LEVEL_INTRO = 0x20,                          /* intro_level */
    LEVEL_MIDTRO = 0x40,                         /* midtro_level, cutscene_level */
    LEVEL_OUTRO = 0x80,                          /* outro_level */
    LEVEL_FIX_STROBING_ANIMS = 0x100,            /* fix_strobing_anims */
    LEVEL_TEST = 0x200,                          /* test_level */
    LEVEL_STATUS = 0x400,                        /* status_level */
    LEVEL_DOUBLE_SCORE = 0x800,                  /* double_score */
    LEVEL_METAL = 0x1000,                        /* metal */
    LEVEL_SHOW_COIN_TOTAL = 0x2000,              /* story levels of an episode: Super Story draws the coin total */
    LEVEL_CAMERA_RAIN = 0x4000,                  /* camera_rain */
    LEVEL_TERRAIN_RAIN = 0x8000,                 /* terrain_rain */
    LEVEL_NEWGAME = 0x10000,                     /* newgame_level */
    LEVEL_LOADGAME = 0x20000,                    /* loadgame_level */
    LEVEL_IN_SPACE = 0x40000,                    /* in_space */
    LEVEL_PICKUPS_TO_PANEL = 0x80000,            /* pickups_to_panel */
    LEVEL_FORGET_TAKEOVERS = 0x100000,           /* forget_takeovers */
    LEVEL_NARROW_SOCKS = 0x200000,               /* narrow_socks */
    LEVEL_OVERRIDE_NO_PICKUP_GRAVITY = 0x400000, /* override_nopickupgravity */
    LEVEL_HIDE_ICONS = 0x800000                  /* hidden_icons off */
};

typedef struct level_data_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xc8];
} LEVELDATA;

extern struct LEVELDATA_s *NewLData;
void ConfigureComplexShadow(struct UnkShadowObj *);
typedef void (*ConfigureComplexShadow_fn)(GAMEOBJECT *object);
void ResetPlayer(char *, int, struct nuvec_s *, int);
typedef void (*ResetPlayer_fn)(struct gameobject_s *arg0, i32 arg1, struct nuvec_s *arg2, i32 arg3);
struct GIZMO_PICKUP_TYPE;
struct player_coin_packet_s;
extern "C" GIZMO_PICKUP_TYPE GizmoPickupType[10];
extern "C" i32 GetRandomCoinType(void);
extern "C" void GameFog_Reset(void);
struct nuvec_s;

typedef struct area_globals_s {
    u8 pad00[0xc];
    i32 area_phase; // 0xc
    u8 pad10[0x4];
    i32 progress_flags; // 0x14
    u8 pad18[0x4];
    i32 challenge_minikits;       // 0x1c
    i32 challenge_minikits_shown; // 0x20
    u8 pad24[0x10];
} AREA_GLOBALS;

extern "C" AREA_GLOBALS g_unk0105d07c;
extern "C" GAMEOBJECT *player;

extern "C" void InitGameMode(void) {
    i32 i;
    GIZMO_PICKUP_TYPE *type;
    f32 speed;
    GAMEOBJECT *object;
    GAMEOBJECT **players = (GAMEOBJECT **)((struct gameobject_s **)&g_unk01056a98);
    if (((*(WORLDINFO **)&g_unk0105d0a4)->current_level->flags & LEVEL_GAMEPLAY) != 0) {
        MenuReset();
    }
    for (i = 0; i < 8; ++i) {
        if (players[i] != NULL && (players[i]->flags_ef3 & 1) == 0) {
            ((ResetPlayer_fn)ResetPlayer)(players[i], 1, NULL, 1);
        }
    }
    speed = GetVehicleAreaRememberSpeed();
    if (speed > VehicleAreaRememberSpeed) {
        VehicleAreaRememberSpeed = speed;
    }
    AveragePlayerCurrentSpeedMul();
    SetPlayer();
    g_unk0105d07c.progress_flags = (*(WORLDINFO **)&g_unk0105d0a4)->area != NULL ? g_unk0105d07c.area_phase : 0;
    g_unk0105d07c.challenge_minikits_shown = g_unk0105d07c.challenge_minikits;
    (*(LEVELDATA **)&NewLData) = NULL;
    NewMode = 0;
    for (i = 0; i < 2; ++i) {
        if (players[i] != NULL && players[i]->player.coin_packet != NULL) {
            type = &GizmoPickupType[GetRandomCoinType()];
            players[i]->player.coin_packet->last_coin = type->first_model_id;
            if (type->random_model_count > 0) {
                players[i]->player.coin_packet->last_coin += (i16)(qrand() / (0xffff / type->random_model_count + 1));
            }
        }
    }
    object = (*(GAMEOBJECT **)&Obj);
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0 && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) != 0) {
            object->flags_ef0 |= 0x80;
        }
    }
    GameFog_Reset();
    ((ConfigureComplexShadow_fn)ConfigureComplexShadow)(NULL);
}

void DeflectPart(PART_s *part, GameObject_s *object, f32 speed, f32 gravity, i32 deflect, i32 debris) {
    NUMTX matrix = part->transform;
    u32 flags = part->flags10c;
    i32 type = part->type;
    GameObject_s *owner = part->owner;
    nuhspecial_s *special = part->source_special;
    f32 radius = part->collision_radius;
    nuvec_s velocity;
    ADDPART_s params;
    KillPart(part, 0);
    if (deflect != 0 && owner != 0) {
        if ((object->flags1fc & 0x80) != 0 && owner->b24c == -1) {
            FUN_007c7b40((nuvec_s *)&velocity, (nuvec_s *)&matrix.m30, (nuvec_s *)&owner->collision_position, (nuvec_s *)&owner->velocity,
                         speed, gravity);
        } else {
            velocity.x = velocity.y = 0.0f;
            velocity.z = 2.0f;
            NuVecRotateX(&velocity, &velocity, (i32)(qrand() * (1.0f / 65535.0f) * -5461.0f));
            NuVecRotateY((nuvec_s *)&velocity, (nuvec_s *)&velocity,
                         (i32)(qrand() * (1.0f / 65535.0f) * 10922.0f + (object->movement_facing_angle - 0x1555)));
        }
        params = (*(ADDPART_s *)&(*(AddPartParams *)&g_unk00ed5a10));
        params.matrix = &matrix;
        params.velocity = &velocity;
        params.startRadius = radius;
        params.gravity = gravity;
        params.partId = type;
        params.special = special;
        params.flags = flags;
        params.owner = (GameObject_s *)object;
        params.collisionFn = FUN_008fa8f0;
        params.timeStep = FRAMETIME;
        PART_s *deflected = ((FUN_00a830b0_fn)FUN_00a830b0)((AddPartParams *)&params);
        if (deflected != 0) {
            deflected->force_flags = ObjHitObj_Flags((GameObject_s *)object);
            if (part->deflect_callback != 0) {
                part->deflect_callback(deflected);
            }
        }
    }
    if (object != 0) {
        if (object->character_context == 0x18) {
            NewBlockAction((Unk63a200Obj *)object);
        }
        NewRumble((struct nupad_s *)(object->p112c->pad), 0.75f, 0);
        GameCam_Judder((GAMECAMERA_s *)GameCam, -0.2f, 0, 0);
        if (debris != -1) {
            FUN_00578700((char *)object);
        }
    }
}

struct Pickup00436170 {
    char pad0[0x16];
    u8 variant; // 0x16
    char pad17[0x25 - 0x17];
    u8 type; // 0x25
    char pad26[0x2c - 0x26];
};

extern PART_s *Part;
extern f32 g_unk00ec757c;
extern f32 g_unk00ec7580;
extern CHARCONTEXTINFO *CInfo;
u32 ObjBlocking(GameObject_s *object);
i32 FUN_0091fb60(Unk5f04d0Obj *p, i32 v);
void FUN_0091e810(char *p);
void FUN_0091c350(GameObject_s *object);
extern "C" i32 CannotKill(Obj005dfb50 *obj);
void ReleaseBuildIt(GameObject_s *player, i32 blend);

void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage, BOLT_s *bolt);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);

i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float y_radius_a, nuvec_s *position_b, float radius_b, float y_radius_b);

i32 FUN_0047b860(f32 dx, f32 dy);
void FUN_008bb690(PowerObjView *obj, nuvec_s *pos);
void FUN_00871310(char *object, nuvec_s *position, u16 rotation, i32);
void lb1_fn_0048dd90(i32 id, Unk0048dd90Obj *o);

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position, i32 type_index, i32 model_variant, GameObject_s *object, i32 ignored);

void PartCollide(PART_s *part, i32 threeDimensional) {
    i32 i;
    i32 slot;
    i32 count;
    nuvec_s minimum;
    nuvec_s maximum;
    nuvec_s direction;
    Pickup00436170 pickup;
    GameObject_s *object;
    GameObject_s *api;
    struct TORPEDOPACKET_s *torpedo;
    i8 context;
    i32 effect;
    f32 speed;
    u16 angle;

    minimum.x = part->position.x - part->collision_radius;
    maximum.x = part->collision_radius + part->position.x;
    minimum.y = part->position.y - part->collision_radius;
    maximum.y = part->collision_radius + part->position.y;
    minimum.z = part->position.z - part->collision_radius;
    maximum.z = part->collision_radius + part->position.z;
    object = (GameObject_s *)Obj;
    api = (GameObject_s *)Obj;
    slot = (i32)(((u8 *)part - (u8 *)Part) / sizeof(PART_s));
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object, ++api) {
        if ((api->flags1fc & 1) == 0 || (api->flags1fc & 0x1000) == 0 || api->b257 != 0) {
            continue;
        }
        context = object->character_context;
        if ((CInfo[context].flags & 0x8000) != 0 || (object->b130c & 0x20) != 0) {
            continue;
        }
        if (part->force_player_mask == 0 || (part->b21a & 4) != 0) {
            if (object == (GameObject_s *)part->owner) {
                if (part->scale_time < 0.5f) {
                    continue;
                }
            } else if (api->b24c != -1 && part->scale_time < 0.25f) {
                continue;
            }
        } else if ((part->flags10c & 0x8000) == 0 && (GameObject_s *)part->owner == object) {
            continue;
        }
        if (context == 0x3b || context == 0x39 || context == 0x3c) {
            continue;
        }
        if ((part->flags10c & 0x4000) != 0 && part->hostility == api->b259) {
            continue;
        }
        if ((part->flags10c & 4) != 0 && (api->flags1fc & 0x80) == 0) {
            continue;
        }
        if (minimum.x > api->collision_max.x || maximum.x < api->collision_min.x || minimum.z > api->collision_max.z ||
            maximum.z < api->collision_min.z) {
            continue;
        }
        if (threeDimensional != 0) {
            if ((api->p54->model_flags & 0x2000) == 0 || (part->flags10c & 0x40) == 0) {
                if (minimum.y > api->collision_max.y || maximum.y < api->collision_min.y) {
                    continue;
                }
            }
        }
        if ((part->b21a & 4) != 0) {
            FUN_0091fb60((Unk5f04d0Obj *)part, (i32)object);
            continue;
        }
        if ((part->b21a & 0x20) != 0) {
            ((void (*)(PART_s *, GameObject_s *))FUN_0091e810)(part, object);
            continue;
        }
        if ((part->flags10c & 0x40) == 0) {
            if ((api->p54->p24->flags13c & 0x8000) != 0) {
                continue;
            }
            if (!SphereSphereOverlapScaleY(&part->position, part->collision_radius, part->collision_radius, &api->collision_position,
                                           api->collision_radius, api->height)) {
                continue;
            }
            if (!((part->b148 & 2) != 0 && (part->flags10c & 0x1000008) == 0x1000008)) {
                KillPart(part, 1);
            }
            if ((part->flags10c & 8) != 0 && !((part->flags10c & 0x1000000) != 0 && (part->b148 & 2) != 0) &&
                ((api->flags1fc & 0x80) != 0 || (part->flags10c & 0x800000) == 0)) {
                if (ObjBlocking((GameObject_s *)object)) {
                    effect = object->blade != -1 ? (&lb1_var_00941770[0][2])[object->blade * 8] : -1;
                    DeflectPart(part, (GameObject_s *)object, g_unk00ec757c, g_unk00ec7580, 0, effect);
                } else {
                    GameCam_Judder((GAMECAMERA_s *)GameCam, 0.2f, 0, 0);
                    ReleaseBuildIt((GameObject_s *)object, 0);
                    FUN_0091c350((GameObject_s *)object);
                    if (object->f11cc >= 1.0f) {
                        ObjHitShield(part->owner, (GameObject_s *)object, object->shield_hitpoints, 0);
                    } else if (CannotKill((Obj005dfb50 *)object)) {
                        NewRumble((nupad_s *)(((GameObject_s *)part->owner)->p112c->pad), 0.5f, 0);
                        NewRumble((nupad_s *)(object->p112c->pad), 0.5f, 0);
                    } else {
                        ((i32(*)(GameObject_s *, GameObject_s *, i32, i32, i32, i32))ObjHitObj)(
                            (part->flags10c & 0x10000) != 0 ? 0 : part->owner, (GameObject_s *)object, part->damage, part->force_flags, 0,
                            1);
                    }
                }
            }
            if (api->b257 != 0 || (api->flags1fc & 2) != 0) {
                continue;
            }
            if ((part->b148 & 1) == 0) {
                speed = api->p54->p24->run_speed;
                if (api->scaled_radius > 1.0f) {
                    speed /= api->scaled_radius;
                }
                NuVecNorm(&direction, &part->velocity);
                api->velocity.x += direction.x * speed;
                api->velocity.z += direction.z * speed;
            }
            if ((part->flags10c & 0x2000000) != 0 && ((part->flags10c & 0x4000000) == 0 || (part->b148 & 2) != 0)) {
                angle = FUN_0047b860(api->position.x - part->position.x, api->position.z - part->position.z);
                api->v200.x = FUN_0047ba40(angle) * api->p54->p24->run_speed;
                api->v200.z = NuCosApprox(angle) * api->p54->p24->run_speed;
            }
        } else {
            if ((part->b148 & 2) == 0) {
                if (part->type != 0xaa || !(part->scale_time >= 0.5f) ||
                    (VehicleArea == 0 && (object->current_hp <= 0 || object->current_hp >= object->hitpoints))) {
                    if (part->type == 0xaa) {
                        continue;
                    }
                    if (!(part->scale_time >= (f64)(slot % 11) * (f64)0.05f + 0.75)) {
                        continue;
                    }
                }
            }
            if ((api->flags1f8 & 0x40000) != 0) {
                KillPart(part, 2);
                continue;
            }
            if (part->type == 0xaa) {
                ((void (*)(GameObject_s *, nuvec_s *, i32))FUN_008bb690)(object, &part->position, 1);
                KillPart(part, 2);
            } else if (part->type == 0xb2) {
                ((void (*)(GameObject_s *, nuvec_s *, u16, i32))FUN_00871310)(object, &part->position, part->rotation_y, 1);
                KillPart(part, 2);
            } else if (part->force_player_mask == 3) {
                if ((api->p54->model_flags & 0x2000) == 0) {
                    continue;
                }
                if (object->torpedo == 0) {
                    continue;
                }
                count = object->torpedo->count;
                torpedo = object->torpedo;
                if (count < getMaxTorpedos((Unk004fc450Obj *)object)) {
                    torpedo->pickup_positions[count] = part->position;
                    object->torpedo->pickup_data[object->torpedo->count] = part->pickup_data;
                    object->torpedo->pickup_flags[object->torpedo->count] = part->pickup_flags;
                    ++object->torpedo->count;
                    object->torpedo->pickup_timer = 0.0f;
                    object->torpedo->pickup_state = 0;
                    KillPart(part, 2);
                }
            } else {
                lb1_fn_0048dd90(part->type, (Unk0048dd90Obj *)&pickup);
                GizmoPickup_CollectCoin((WORLDINFO_s *)WORLD, &part->position, pickup.type, pickup.variant, (GameObject_s *)object, 1);
                KillPart(part, 2);
            }
        }
    }
}

void FUN_00521ab0(void);

void Areas_OpenAll(i32 flag) {
    i32 i;
    for (i = 0; i < AREACOUNT; i++) {
        if (flag == 0 || *(u16 *)(((char *)ADataList) + i * 0x828 + 0xd0) != 0) {
            ((char *)(*(EpisodeCheckGame **)&Game_))[i * 0x1c + 0x77da] = 1;
            ((char *)(*(EpisodeCheckGame **)&Game_))[i * 0x1c + 0x77db] = 1;
            u16 n = *(u16 *)(((char *)ADataList) + i * 0x828 + 0xd0);
            if (n > 0) {
                *(f32 *)((char *)(*(EpisodeCheckGame **)&Game_) + i * 0x1c + 0x77e0) = (f32)((f64)n - 0.5);
            }
            if (flag != 0) {
                ((char *)(*(EpisodeCheckGame **)&Game_))[i * 0x1c + 0x77df] |= 2;
            }
        }
    }
    ((char *)(*(EpisodeCheckGame **)&Game_))[3] = 1;
    if (((char *)WORLD) != 0 && *(i32 *)(((char *)WORLD) + 0x12c) != 0 &&
        (*(u32 *)(*(char **)(((char *)WORLD) + 0x12c) + 0x64) & 0x1000000) != 0) {
        ((void (*)(char *))FUN_00521ab0)(((char *)WORLD));
    }
    ReCalculateCompletionPoints();
}

i32 lb1_fn_GetSfxId(const char *name);

void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle) {
    if (obstacle->mode == 2 && obstacle->trigger_radius < 0.25f) {
        obstacle->sfx[0] = (i16)lb1_fn_GetSfxId("SwPPad");
    }
}

extern AREADATA *ADataList;
union variptr_u;
