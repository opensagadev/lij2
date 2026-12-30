// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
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
struct BTWorld_s;
struct BlowupTarget_s;
struct CABLE_s;
struct GAMEPAD_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct GIZTORPMACHINESYS_s;
struct JCreature;
struct JNearest;
struct JPull;
struct JTube;
struct LEVEL_OBJECT_RUNTIME_s;
struct MoveGlowPart;
struct MoveModel;
struct MoveThrowForce;
struct NuDynamicLight;
struct Obj005dfb50;
struct PART_s;
struct Unk0042f410Obj;
struct Unk43d5b0;
struct Unk631c30Obj;
struct Unk_GameObject1144;
struct Unk_GameObject50;
struct Unk_GameObject54;
struct Unk_WorldInfo5220;
struct nudisplay_list_s;
struct nugobject_s;
struct nugspline_s;
struct nuinstance_s;
struct nuinstanim_s;
struct numtl_s;
struct nupad_s;
struct nuspecial_s;
struct BTWorld_s;
struct GIZMOSYS_s;
typedef struct nugscn_instance_bounds_s NUGSCN_INSTANCE_BOUNDS;
typedef struct nulistlnk_s NULISTLNK;
struct Obj005dfb50;
typedef struct SOCK_s SOCK;
struct Unk0042f410Obj;
struct Unk43d5b0;
struct Unk631c30Obj;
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
struct GameObject_s;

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

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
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

struct vufnt_s;
extern i32 BonusWinner;

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];
    unsigned __int64 flags; // 0x08, 0x10: the context owns the animation
} CHARCONTEXTINFO;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct SOCKSYS_s {
    SOCK *socks; // 0x00
    i32 count;   // 0x04
} SOCKSYS;

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
i32 NuAtan2D(f32 dx, f32 dy);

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

extern WORLDINFO_s *WORLD;
void PlaySfx(char *name, nuvec_s *pos);

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

extern CHARCONTEXTINFO *CInfo;
extern i16 lb1_var_00941770[4][8];
extern f32 g_unk00e0c09c;
extern i32 lb1_var_009cb0e4;
struct ANIMPACKET_s;
struct WORLDINFO_s;
struct JPad;
struct JModelData;
struct JModel;
struct JGameChar;
struct JCharData;
struct SOCKSYS_s;
struct JBolt;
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

struct JBolt {
    u32 pad0[1];
    void *owner; // 0x4
    u32 pad8[32];
    nuvec_s position; // 0x88
    u32 pad94[6];
    nuvec_s direction; // 0xac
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

extern i32 VehicleArea;
extern nuvec_s v001;
void SetWeaponIn(GameObject_s *object);
void PlayerItems_Consume(struct JObj *object, u8 amount);
i32 RotDiff(u16 current, u16 target);

struct Unk4c3920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern GameObject_s *player;
extern nuvec_s v000;
extern f32 FRAMETIME;
i32 qrand(void);
extern u32 lb1_var_0095f72c;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
i32 lb1_fn_00631c30(Unk631c30Obj *o);

i32 Techno_FindOperator(void *target, GAMEPAD_s **pad, GameObject_s **operator_object);

#define OF(T, off) (*(T *)(o + (off)))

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
            AddGameDebris((APIDEBRISSYS_s *)(((Unk4c3920World *)WORLD)->p138),
                          ((i16(*)[8]) & lb1_var_00941770[0][2])[((Unk4bd420Bits *)&target->context_flags)->bit9 ? 0 : 2][0],
                          &target->collision_position);
            GameCam_HitJudder();
        }
        target->f988 = (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
    }
}

static void FUN_004c0be0(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != 0xff) {
        return;
    }
    if ((object->character_data->model_flags & 0x2000) != 0) {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 1, 0);
    } else {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 2, 0);
    }
    object->b1328 = (u8)bolt_id;
    object->b131a = (u8)flags;
    object->flags_140c |= 0x8000;
    if (bolt != NULL) {
        object->b1329 = ((u8 *)bolt)[0xfe];
    }
    if (object->character_data->game_character->flags_148 & 0x4000) {
        SetWeaponIn((GameObject_s *)object);
    }
    PlayerItems_Consume(object, 1);
}

struct APIDEBRISSYS_s;
#undef OF
#define OF(T, off) (*(T *)((char *)object + (off)))

struct MoveCharConfig {
    char pad0[0xbc];
    f32 hover_height; // 0xbc
    char padc0[0x13c - 0xc0];
    u32 flags_13c; // 0x13c
    char pad140[4];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    char pad14c[0x1f0 - 0x14c];
    i8 aim_locator; // 0x1f0
    char pad1f1[0x212 - 0x1f1];
    i8 rocket_locator; // 0x212
};

struct MoveCharacter {
    char pad0[4];
    u32 model_flags; // 4
    char pad8[0x24 - 8];
    MoveCharConfig *config; // 0x24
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

static inline f32 MoveFabs(f32 value);
i32 CannotKill(Obj005dfb50 *obj);

struct Unk004cb750Src {
    char pad0[0x58];
    u32 pos[3];
};

struct Unk004cb750Obj {
    char pad0[0x1108];
    u32 pos[3];
    u32 dir[3];
    char pad1114[0x1150 - 0x1120];
    Unk004cb750Src *area;
    char pad1154[0x130c - 0x1154];
    u32 flags;
};

void PlaySfx(char *name, nuvec_s *position);

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 a);

i32 CannotKill(GameObject_s *obj);
extern "C" int abs(int);

union MoveFloatBits {
    f32 f;
    u32 u;
};

static inline f32 MoveFabs(f32 value) {
    MoveFloatBits in;
    MoveFloatBits out;
    in.f = value;
    out.u = in.u & 0x7fffffff;
    return out.f;
}

struct MoveBolt {
    char pad0[0x10];
    f32 speed;    // 0x10
    f32 duration; // 0x14
    char pad18[0x58 - 0x18];
    u64 flags; // 0x58
};

i32 lb1_fn_004cb620(char *a, char *b);
i32 lb1_fn_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src);

struct Unk004cb7e0Src {
    char pad0[0x30];
    nuvec_s mid_position;
    char pad3c[0x80 - 0x3c];
    nuvec_s dir;
};

struct Unk004cb7e0Obj {
    char pad0[0x1108];
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    char pad1114[0x1150 - 0x1120];
    void *collision_target;
    char pad1154[0x130c - 0x1154];
    u32 flags;
};

i32 lb1_fn_004cb7e0(Unk004cb7e0Obj *object, Unk004cb7e0Src *target);

struct MoveBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(MoveObj *object, nuvec_s *origin); // 0x14
    i32 (*shoot_direction)(MoveObj *object, nuvec_s *direction,
                           MoveBolt *bolt); // 0x18
};

int FUN_00860c20(struct GameObject_s *);
typedef i32 (*FUN_00860c20_fn)(GameObject_s *obj_, i32 fallback);

struct BoltTypeKw_s;

struct BoltTypeIndy *FUN_00860550(int, struct WORLDINFO_s *);
typedef BoltTypeKw_s *(*FUN_00860550_fn)(i32 id, BTWorld_s *world);

u32 Techno_GetFlag25(struct TechnoFlagView *t);

GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id, f32 min_range_squared, GameObject_s *only, i32 any_side);

i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *gizmo_sys, WORLDINFO_s *world, char *object, nuvec_s *origin, nuvec_s *direction, f32 range,
                               f32 range_squared, i32 target_mode, i32 zero, i32 bolt_id);

void *lb1_fn_005ddcd0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                      i32 planar, i32 bolt_id, i32 require);

struct Part8380 *lb1_fn_005f80c0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared,
                                 i32 directional, i32 bolt_id);

struct GizForceBoltSys;
extern GizForceBoltSys *BoltSys;
extern f32 BoltOverridePlayerSpeed;
extern f32 BoltOverridePlayerDuration;
extern i32 FireBoltCreatureMinikit;
extern i32 FireBoltCreatureDefault;
extern i32 FireBoltCreatureLarge;
extern i32 FireBoltCreatureSmall;

static void FireCode(MoveObj *object, i32 pressed, i32 held, f32 fire_delay, f32 delay_threshold);

static void FireCode(MoveObj *object, i32 pressed, i32 held, f32 fire_delay, f32 delay_threshold) {
    MoveBolt *bolt;
    MoveObj *target;
    void *blowup;
    void *part;
    nuvec_s origin;
    nuvec_s direction;
    nuvec_s lateral;
    nuvec_s position;
    f32 range;
    f32 range_squared;
    f32 lead;
    i32 bolt_id;
    i32 target_mode;
    i32 angle;
    i32 animation;

    if (object->quick_shoot_timer > 0.0f) {
        object->quick_shoot_timer -= FRAMETIME;
    }
    if (BonusWinner != -1 || object->dead != 0) {
        return;
    }
    if ((i8)object->character_context != -1 && lb1_fn_00631c30((Unk631c30Obj *)object) == 0 && object->character_context != 0x36 &&
        object->character_context != 0x3a && object->character_context != 0x4b) {
        return;
    }
    if (object->character_context == 0x36) {
        lead = 1.0f - object->context_timer / object->context_duration;
        if (lead > (f64)0.2f && lead < 0.666f) {
            return;
        }
    }
    if ((delay_threshold > 0.0f && object->quick_shoot_timer >= delay_threshold) ||
        (pressed == 0 && (held == 0 || !(object->quick_shoot_timer <= 0.0f)))) {
        return;
    }
    if ((object->character_data->model_flags & 0x4000000) != 0) {
        bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureMinikit);
    } else if ((object->character_data->model_flags & 0x2000) != 0) {
        if ((object->character_data->config->flags_148 & 0x200000) != 0) {
            bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureLarge);
        } else {
            bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureSmall);
        }
    } else {
        bolt_id = ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureDefault);
    }
    bolt = (MoveBolt *)((FUN_00860550_fn)FUN_00860550)(bolt_id, (BTWorld_s *)WORLD);
    target_mode = (bolt->flags & 0x4000) != 0 ? 0 : 1;
    if ((object->flags_1fc & 0x80) != 0 || Techno_GetFlag25((struct TechnoFlagView *)object) != 0) {
        ((MoveBoltSys *)BoltSys)->shoot_direction(object, &direction, bolt);
        range = BoltOverridePlayerSpeed != 0.0f && BoltOverridePlayerDuration != 0.0f ? BoltOverridePlayerSpeed * BoltOverridePlayerDuration
                                                                                      : bolt->speed * bolt->duration;
        animation = object->context_animation;
        object->context_animation = 2;
        range_squared = range * range;
        ((MoveBoltSys *)BoltSys)->shoot_origin(object, &origin);
        if ((bolt->flags & 0x800) == 0) {
            target = (MoveObj *)TargetGameObject((GameObject_s *)object, &origin, &direction, range, range_squared, 0, target_mode, 0,
                                                 bolt_id, 0.0f, NULL, 0);
            if (target != NULL) {
                lb1_fn_004cb620((char *)object, (char *)target);
                if (((void *)VehicleArea) != 0 && (target->character_data->model_flags & 0x2000) != 0) {
                    angle = NuAtan2D(target->velocity_x, target->velocity_z) + 0x4000;
                    NuVecRotateY(&lateral, &v001, angle);
                    lead = MoveFabs(lateral.x * direction.x + lateral.z * direction.z);
                    f64 half = lead * 0.5;
                    lead = half * bolt->duration;
                    position.x = target->collision_position.x + target->velocity_x * lead;
                    position.y = target->collision_position.y + target->velocity_y * lead;
                    position.z = target->collision_position.z + target->velocity_z * lead;
                    NuVecSub(&position, &position, &origin);
                    NuVecNorm(&position, &position);
                    NuVecScale(&position, &position, range);
                    NuVecAdd(&object->attack_target_position, &origin, &position);
                }
            } else if ((bolt->flags & 0x1000000000ull) == 0) {
                if (GizmoSys_SetBestBoltTarget(WORLD->gizmo_sys, WORLD, (char *)object, &origin, &direction, range, range_squared,
                                               target_mode, 0, bolt_id) == 0) {
                    blowup = lb1_fn_005ddcd0((GameObject_s *)object, &origin, &direction, range, range_squared, target_mode, 0, bolt_id, 0);
                    if (blowup != NULL) {
                        lb1_fn_004cb750((Unk004cb750Obj *)object, (Unk004cb750Src *)blowup);
                    } else {
                        part = (void *)lb1_fn_005f80c0((GameObject_s *)object, &origin, &direction, range, range_squared, target_mode,
                                                       bolt_id);
                        if (part != NULL) {
                            lb1_fn_004cb7e0((Unk004cb7e0Obj *)object, (Unk004cb7e0Src *)part);
                        } else if ((bolt->flags & 0x400) != 0) {
                            object->attack_target_position.x = direction.x * range + origin.x + object->velocity_x * bolt->duration;
                            object->attack_target_position.z = direction.z * range + origin.z + object->velocity_z * bolt->duration;
                            object->attack_target_position.y = object->movement_mode == 4
                                                                   ? direction.y * range + origin.y + object->velocity_y * bolt->duration
                                                                   : origin.y;
                            object->attack_target_velocity[0] = ((u32 *)&v000)[0];
                            object->attack_target_velocity[1] = ((u32 *)&v000)[1];
                            object->attack_target_velocity[2] = ((u32 *)&v000)[2];
                            object->flags_e20 |= 0x800;
                        }
                    }
                }
            }
        }
        object->context_animation = animation;
    } else if ((object->flags_e20 & 0x1000) != 0) {
        object->flags_e20 |= 0x800;
    }
    FUN_004c0be0((JObj *)object, (JBolt *)NULL, bolt_id, 3);
    object->quick_shoot_timer = fire_delay;
    object->bolt_fire_phase = object->bolt_fire_phase == 0;
}

void KeepWeaponOut(GameObject_s *object);
extern u32 g_unk00ec63c4;

f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

void ApplyGravity(void *obj, f32 *gravity, f32 hover_height, f32 seek_rate, f32 *ground_height);

struct DragWorld {
    char pad0[0x130];
    char *area;
};

void DropInOutCode(struct Unk42de40 *o);
void ApplyGravity(void *o, f32 *a, f32 b, f32 c, f32 *d);

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 loop);

void SetWeaponIn(GameObject_s *o);
#undef OF
#define OF(T, off) (*(T *)(object + (off)))

struct PlayerPad {
    u32 pad0;
    u32 lo;
    u32 hi;
};

i32 Techno_FindOperator(void *object, GAMEPAD_s **pad, GameObject_s **out);
void KeepWeaponOut(GameObject_s *o);
void FUN_008df520(GameObject_s *o, f32 dt);
void FUN_0092a9a0(GameObject_s *o, i32 a, i32 b, i32 c);
void Move_VEHICLE(GameObject_s *go);
i32 NuAtan2D(f32 x, f32 z);

void lb1_fn_00500590(struct FzWorld *world, GameObject_s *obj_, i32 flag, f32 radius);

void Move_CANNON(GameObject_s *go) {
    char *object = (char *)go;
    KeepWeaponOut(go);
    f32 hover = OF(u8, 0x9db) == 0x17 ? 0.0f : *(f32 *)(*(char **)(OF(char *, 0x1fd0) + 0x2c) + 0x17c);
    ApplyGravity(go, NULL, hover, 8.0f, NULL);
    FUN_00580e50((JObj *)go);
    FUN_008df520(go, FRAMETIME);
    lb1_fn_00500590((struct FzWorld *)(((DragWorld *)WORLD)), go, (g_unk00ec63c4 | lb1_var_0095f72c) & OF(PlayerPad *, 0x1730)->lo, 10.0f);
    if ((OF(u8, 0x140c) & 0x80) != 0) {
        char *bolt = (char *)((FUN_00860550_fn)FUN_00860550)(((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)go, FireBoltCreatureDefault),
                                                             (BTWorld_s *)WORLD);
        if (bolt != 0 && ((*(u64 *)(bolt + 0x58) & 0x80000000) != 0 || (*(u64 *)(bolt + 0x58) & 0x40000000000) != 0)) {
            FireCode((MoveObj *)go, OF(PlayerPad *, 0x1730)->hi & (g_unk00ec63c4 | lb1_var_0095f72c),
                     OF(PlayerPad *, 0x1730)->lo & (g_unk00ec63c4 | lb1_var_0095f72c), g_unk00e0c09c, g_unk00e0c09c);
        } else {
            FireCode((MoveObj *)go, OF(PlayerPad *, 0x1730)->hi & lb1_var_0095f72c, 0, 0.4f, 0.4f);
        }
    }
    FUN_0092a9a0(go, 0, 0, 0);
    if (*(f32 *)(OF(char *, 0x1730) + 0x28) > 0.0f) {
        if (abs(RotDiff(OF(u16, 0x15aa), OF(u16, 0x64))) > FRAMETIME * 910.0) {
            PlaySfx("R2Move", (nuvec_s *)(object + 0x80));
        }
    }
}

struct LEVELDATA_s;

void Move_BARMAN(GameObject_s *object) {
    DropInOutCode((struct Unk42de40 *)object);
    ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
}

struct Unk4d9290Cfg {
    char pad0[0x29c];
    i16 f1ae;
    char pad1[0x9c];
    u8 f233;
};

struct Unk4d9290A {
    char pad0[0x18];
    i32 f18;
    char pad1[0x10];
    Unk4d9290Cfg *c;
};

struct Unk4d9290 {
    char pad0[0x1fd0];
    Unk4d9290A *a;
    char pad1[0x1308 - 0x58];
    u16 f1308;
    char pad2[0x1312 - 0x130a];
    u8 f1312;
    char pad3[0x15c9 - 0x1313];
    u8 f15c9;
};

void FUN_007cb100(struct GameObject_s *, unsigned short);
typedef void (*FUN_007cb100_fn)(char *arg);

extern "C" void ChatterSfx(GameObject_s *g, i32 a, f32 b);

void FUN_00595fa0(GameObject_s *o_) {
    Unk4d9290 *o = (Unk4d9290 *)o_;
    ((FUN_007cb100_fn)FUN_007cb100)((char *)o);
    o->f15c9 = 0;
    if (o->a->c->f1ae != -1) {
        ChatterSfx((GameObject_s *)o, o->a->c->f1ae, (f32)o->a->c->f233);
    }
    if (o->a->f18 != (i32)Move_VEHICLE && o->f1308 != 0 && !(o->f1312 & 1)) {
        o->f1308 = 0;
    }
}
