// from saga-pc nu2api/nubridge.c

#include "../nu2api/nucore/common.h"
struct NUPORTAL;
struct NUPORTALSPHERE;
typedef struct nugscn_instance_bounds_s NUGSCN_INSTANCE_BOUNDS;
typedef union nuplane_s NUPLANE;
typedef struct NUPORTAL_FRUSTUM NUPORTAL_FRUSTUM;
typedef struct pc_display_clip_object_s PC_DISPLAY_CLIP_OBJECT;
typedef struct PC_MATERIAL_ANIM_SET PC_MATERIAL_ANIM_SET;
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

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

extern "C" void NuVec4MtxTransformVU0(NUVEC4 *, NUVEC4 *, struct numtx_s *);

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

void NuMtxSetRotationY(NUMTX *matrix, NUANG angle);
void NuMtxPreRotateX(NUMTX *, NUANG);
void NuMtxPreRotateZ(NUMTX *, NUANG);
struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {                            // size 0xc
    struct NUGSCN_s *scene;                      // 0x0
    NUMTX *special;                              // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

struct nucamera_s;
struct NUGSCN_s;
struct numtl_s;
extern "C" i32 PlatInstGetHit(i32);

typedef struct nucamera_s {  // size 0x78
    NUMTX mtx;               // 0x00
    f32 fov;                 // 0x40
    f32 aspect;              // 0x44
    f32 near_clip;           // 0x48
    f32 far_clip;            // 0x4c
    f32 projection_offset_x; // 0x50
    f32 projection_offset_y; // 0x54
    f32 projection_scale_x;  // 0x58
    f32 projection_scale_y;  // 0x5c
    f32 near_clip_override;  // 0x60
    f32 far_clip_override;   // 0x64
    f32 portal_nearclip;     // 0x68
    NUVEC scale;             // 0x6c
} NUCAMERA;

extern "C" NUCAMERA global_camera;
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

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *, NUMTX *);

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

extern "C" void NuBrdigeDrawRope(NUMTL *, NUVEC *, NUVEC *, i32, i32 *, i32);
i32 NuSpecialExistsFn(nuhspecial_s *special);

typedef struct nubridge_s {      // size 0xb0c
    u8 active;                   // 0x000
    u8 unknown_01;               // 0x001
    i16 idle_frames;             // 0x002
    NUGSCN *scene;               // 0x004
    void *terrain;               // 0x008
    NUVEC edge_positions[24][2]; // 0x00c
    NUVEC edge_motion[24][2];    // 0x24c
    NUMTX platform_matrices[24]; // 0x48c
    nuhspecial_s special;        // 0xa8c
    nuhspecial_s second_special; // 0xa98
    NUVEC centre;                // 0xaa4
    f32 cull_radius_squared;     // 0xab0
    i16 platforms[24];           // 0xab4
    u8 in_range;                 // 0xae4
    u8 was_drawn;                // 0xae5
    i8 platform_count;           // 0xae6
    u8 special_spacing;          // 0xae7
    u32 colour;                  // 0xae8
    i16 contact_frames;          // 0xaec
    i16 rotation_y;              // 0xaee
    f32 width;                   // 0xaf0
    f32 spring_strength;         // 0xaf4
    f32 gravity;                 // 0xaf8
    f32 damping;                 // 0xafc
    f32 load_multiplier;         // 0xb00
    f32 half_width;              // 0xb04
    f32 height_offset;           // 0xb08
} NUBRIDGE;

extern "C" NUBRIDGE Bridges[8];
extern "C" i32 NuBridgeProc;
extern "C" void NuBridgeUpdate(NUVEC *);
extern "C" void NuBridgeDraw(NUMTL *);
extern "C" f32 NuFsqrt(f32 f);
extern "C" NUANG NuAtan2D(f32 dx, f32 dy);
extern "C" void NuBrdigeDrawRope(NUMTL *material, NUVEC *first, NUVEC *second, i32 count, i32 *boundaries, i32 colour);

extern "C" void NuBridgeDraw(NUMTL *material) {
    i32 b;
    i32 i;
    NUBRIDGE *bridge;
    i32 n;
    i32 group;
    NUVEC4 point;
    NUVEC first[512];
    NUVEC second[512];
    NUMTX matrix;
    i32 boundaries[8]; /* boundaries[group + 1] can write one past the end with all 8 bridges */
    NUVEC4 offsets[2];
    if (NuBridgeProc) {
        bridge = Bridges;
        n = 0;
        group = 0;
        boundaries[group] = 0;
        for (b = 0; b < 8; ++b, ++bridge) {
            if (bridge->active && bridge->in_range) {
                bridge->was_drawn = 0;
                NuMtxSetRotationY(&matrix, bridge->rotation_y);
                offsets[0].x = 0.0f;
                offsets[0].y = 0.0f;
                offsets[0].z = -bridge->half_width;
                offsets[0].w = 1.0f;
                offsets[1].x = 0.0f;
                offsets[1].y = 0.0f;
                offsets[1].z = bridge->half_width;
                offsets[1].w = 1.0f;
                for (i = 0; i < bridge->platform_count; ++i) {
                    if (NuSpecialExistsFn(&bridge->special)) {
                        if (((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&bridge->special, &bridge->platform_matrices[i])) {
                            bridge->was_drawn = 1;
                        }
                    }
                    if (i % (i8)bridge->special_spacing == 0 && NuSpecialExistsFn(&bridge->second_special)) {
                        NuVec4MtxTransformVU0(&point, &offsets[0], &bridge->platform_matrices[i]);
                        if (n < 512) {
                            first[n].x = point.x;
                            first[n].y = point.y + bridge->height_offset;
                            first[n].z = point.z;
                        }
                        matrix.m30 = point.x;
                        matrix.m31 = point.y;
                        matrix.m32 = point.z;
                        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&bridge->second_special, &matrix);
                        point.x = 0.0f;
                        point.y = 0.0f;
                        point.z = 1.0f;
                        point.w = 1.0f;
                        NuVec4MtxTransformVU0(&point, &offsets[1], &bridge->platform_matrices[i]);
                        if (n < 512) {
                            second[n].x = point.x;
                            second[n].y = point.y + bridge->height_offset;
                            second[n].z = point.z;
                            ++n;
                        }
                        matrix.m30 = point.x;
                        matrix.m31 = point.y;
                        matrix.m32 = point.z;
                        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&bridge->second_special, &matrix);
                    }
                }
                if (boundaries[group] != n) {
                    ++group;
                    boundaries[group] = n;
                }
            }
        }
        boundaries[group + 1] = n;
        if (n > 1) {
            NuBrdigeDrawRope(material, first, second, n, boundaries, Bridges[0].colour);
        }
    }
}

static __inline f32 NuBridgeFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    f32 result = *(f32 *)&bits;
    return result;
}

extern "C" void NuBridgeUpdate(NUVEC *position) {
    i32 b;
    i32 i;
    NUBRIDGE *bridge;
    f32 t;
    f32 side;
    f32 scale;
    i32 n;
    f32 left;
    f32 right;
    NUVEC delta;
    NUCAMERA *camera = &global_camera;
    if (NuBridgeProc) {
        bridge = Bridges;
        for (b = 0; b < 8; ++b, ++bridge) {
            if (bridge->active) {
                if ((bridge->centre.x - global_camera.mtx.m30) * (bridge->centre.x - global_camera.mtx.m30) +
                        (bridge->centre.y - global_camera.mtx.m31) * (bridge->centre.y - global_camera.mtx.m31) +
                        (bridge->centre.z - global_camera.mtx.m32) * (bridge->centre.z - global_camera.mtx.m32) <
                    camera->far_clip * camera->far_clip + bridge->cull_radius_squared) {
                    bridge->in_range = 1;
                    if (bridge->was_drawn) {
                        if (bridge->contact_frames) {
                            delta.x = (bridge->edge_positions[bridge->platform_count - 1][0].x +
                                       bridge->edge_positions[bridge->platform_count - 1][1].x - bridge->edge_positions[0][0].x -
                                       bridge->edge_positions[0][1].x) *
                                      0.5f;
                            delta.z = (bridge->edge_positions[bridge->platform_count - 1][0].z +
                                       bridge->edge_positions[bridge->platform_count - 1][1].z - bridge->edge_positions[0][0].z -
                                       bridge->edge_positions[0][1].z) *
                                      0.5f;
                            t = delta.x * (position->x - (bridge->edge_positions[0][0].x + bridge->edge_positions[0][1].x) * 0.5f) +
                                delta.z * (position->z - (bridge->edge_positions[0][0].z + bridge->edge_positions[0][1].z) * 0.5f);
                            t = t * (bridge->platform_count - 1) / (delta.x * delta.x + delta.z * delta.z);
                            if (t < 0.0f) {
                                t = 0.0f;
                            }
                            if (t > bridge->platform_count - 1.0f) {
                                t = bridge->platform_count - 1.0f;
                            }
                            n = t;
                            t -= n;
                            scale = 2.0f / (NuFsqrt(delta.x * delta.x + delta.z * delta.z) * bridge->width);
                            side = scale *
                                   (delta.z * (position->x - (bridge->edge_positions[0][0].x + bridge->edge_positions[0][1].x) * 0.5f) +
                                    delta.x * ((bridge->edge_positions[0][0].z + bridge->edge_positions[0][1].z) * 0.5f - position->z));
                            if (side > 1.0f) {
                                side = 1.0f;
                            }
                            if (side < -1.0f) {
                                side = -1.0f;
                            }
                            left = bridge->gravity * (3.0f - side) * 0.25f;
                            right = bridge->gravity * (side + 3.0f) * 0.25f;
                            if (t == 0.0f) {
                                if (n > 0 && n < bridge->platform_count - 1) {
                                    bridge->edge_motion[n][0].y += left * bridge->load_multiplier;
                                    bridge->edge_motion[n][1].y += right * bridge->load_multiplier;
                                }
                            } else {
                                if (n > 0 && n < bridge->platform_count - 1) {
                                    bridge->edge_motion[n][0].y += left * bridge->load_multiplier * (1.0f - t);
                                    bridge->edge_motion[n][1].y += right * bridge->load_multiplier * (1.0f - t);
                                }
                                if (n + 1 < bridge->platform_count - 1) {
                                    bridge->edge_motion[n + 1][0].y += left * bridge->load_multiplier * t;
                                    bridge->edge_motion[n + 1][1].y += right * bridge->load_multiplier * t;
                                }
                            }
                            --bridge->contact_frames;
                        } else {
                            left = 0.0f;
                        }
                        if (PlatInstGetHit(bridge->platforms[0])) {
                            bridge->contact_frames = 5;
                        }
                        if (PlatInstGetHit(bridge->platforms[bridge->platform_count - 1])) {
                            bridge->contact_frames = 5;
                        }
                        for (i = 1; i < bridge->platform_count - 1; ++i) {
                            if (PlatInstGetHit(bridge->platforms[i])) {
                                bridge->contact_frames = 5;
                            }
                        }
                        if (bridge->contact_frames) {
                            bridge->idle_frames = 0;
                        } else if (bridge->idle_frames < 16384) {
                            ++bridge->idle_frames;
                        }
                        if (bridge->idle_frames < 180) {
                            for (i = 1; i < bridge->platform_count - 1; ++i) {
                                bridge->edge_motion[i][0].x = bridge->edge_motion[i][0].x - bridge->edge_motion[i][0].x * bridge->damping;
                                bridge->edge_motion[i][0].y += bridge->gravity - bridge->edge_motion[i][0].y * bridge->damping;
                                bridge->edge_motion[i][0].z = bridge->edge_motion[i][0].z - bridge->edge_motion[i][0].z * bridge->damping;
                                bridge->edge_motion[i][1].x = bridge->edge_motion[i][1].x - bridge->edge_motion[i][1].x * bridge->damping;
                                bridge->edge_motion[i][1].y += bridge->gravity - bridge->edge_motion[i][1].y * bridge->damping;
                                bridge->edge_motion[i][1].z = bridge->edge_motion[i][1].z - bridge->edge_motion[i][1].z * bridge->damping;
                                bridge->edge_motion[i][0].x =
                                    NuBridgeFabs((bridge->edge_positions[i - 1][0].x - bridge->edge_positions[i][0].x)) *
                                        (bridge->edge_positions[i - 1][0].x - bridge->edge_positions[i][0].x) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i - 1][0].x - bridge->edge_positions[i][0].x) * bridge->spring_strength +
                                    bridge->edge_motion[i][0].x;
                                bridge->edge_motion[i][0].y =
                                    NuBridgeFabs((bridge->edge_positions[i - 1][0].y - bridge->edge_positions[i][0].y)) *
                                        (bridge->edge_positions[i - 1][0].y - bridge->edge_positions[i][0].y) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i - 1][0].y - bridge->edge_positions[i][0].y) * bridge->spring_strength +
                                    bridge->edge_motion[i][0].y;
                                bridge->edge_motion[i][0].z =
                                    NuBridgeFabs((bridge->edge_positions[i - 1][0].z - bridge->edge_positions[i][0].z)) *
                                        (bridge->edge_positions[i - 1][0].z - bridge->edge_positions[i][0].z) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i - 1][0].z - bridge->edge_positions[i][0].z) * bridge->spring_strength +
                                    bridge->edge_motion[i][0].z;
                                bridge->edge_motion[i][0].x =
                                    NuBridgeFabs((bridge->edge_positions[i + 1][0].x - bridge->edge_positions[i][0].x)) *
                                        (bridge->edge_positions[i + 1][0].x - bridge->edge_positions[i][0].x) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i + 1][0].x - bridge->edge_positions[i][0].x) * bridge->spring_strength +
                                    bridge->edge_motion[i][0].x;
                                bridge->edge_motion[i][0].y =
                                    NuBridgeFabs((bridge->edge_positions[i + 1][0].y - bridge->edge_positions[i][0].y)) *
                                        (bridge->edge_positions[i + 1][0].y - bridge->edge_positions[i][0].y) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i + 1][0].y - bridge->edge_positions[i][0].y) * bridge->spring_strength +
                                    bridge->edge_motion[i][0].y;
                                bridge->edge_motion[i][0].z =
                                    NuBridgeFabs((bridge->edge_positions[i + 1][0].z - bridge->edge_positions[i][0].z)) *
                                        (bridge->edge_positions[i + 1][0].z - bridge->edge_positions[i][0].z) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i + 1][0].z - bridge->edge_positions[i][0].z) * bridge->spring_strength +
                                    bridge->edge_motion[i][0].z;
                                bridge->edge_motion[i][1].x =
                                    NuBridgeFabs((bridge->edge_positions[i - 1][1].x - bridge->edge_positions[i][1].x)) *
                                        (bridge->edge_positions[i - 1][1].x - bridge->edge_positions[i][1].x) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i - 1][1].x - bridge->edge_positions[i][1].x) * bridge->spring_strength +
                                    bridge->edge_motion[i][1].x;
                                bridge->edge_motion[i][1].y =
                                    NuBridgeFabs((bridge->edge_positions[i - 1][1].y - bridge->edge_positions[i][1].y)) *
                                        (bridge->edge_positions[i - 1][1].y - bridge->edge_positions[i][1].y) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i - 1][1].y - bridge->edge_positions[i][1].y) * bridge->spring_strength +
                                    bridge->edge_motion[i][1].y;
                                bridge->edge_motion[i][1].z =
                                    NuBridgeFabs((bridge->edge_positions[i - 1][1].z - bridge->edge_positions[i][1].z)) *
                                        (bridge->edge_positions[i - 1][1].z - bridge->edge_positions[i][1].z) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i - 1][1].z - bridge->edge_positions[i][1].z) * bridge->spring_strength +
                                    bridge->edge_motion[i][1].z;
                                bridge->edge_motion[i][1].x =
                                    NuBridgeFabs((bridge->edge_positions[i + 1][1].x - bridge->edge_positions[i][1].x)) *
                                        (bridge->edge_positions[i + 1][1].x - bridge->edge_positions[i][1].x) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i + 1][1].x - bridge->edge_positions[i][1].x) * bridge->spring_strength +
                                    bridge->edge_motion[i][1].x;
                                bridge->edge_motion[i][1].y =
                                    NuBridgeFabs((bridge->edge_positions[i + 1][1].y - bridge->edge_positions[i][1].y)) *
                                        (bridge->edge_positions[i + 1][1].y - bridge->edge_positions[i][1].y) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i + 1][1].y - bridge->edge_positions[i][1].y) * bridge->spring_strength +
                                    bridge->edge_motion[i][1].y;
                                bridge->edge_motion[i][1].z =
                                    NuBridgeFabs((bridge->edge_positions[i + 1][1].z - bridge->edge_positions[i][1].z)) *
                                        (bridge->edge_positions[i + 1][1].z - bridge->edge_positions[i][1].z) * bridge->spring_strength *
                                        0.5f +
                                    (bridge->edge_positions[i + 1][1].z - bridge->edge_positions[i][1].z) * bridge->spring_strength +
                                    bridge->edge_motion[i][1].z;
                            }
                            for (i = 1; i < bridge->platform_count - 1; ++i) {
                                bridge->edge_positions[i][0].x += bridge->edge_motion[i][0].x;
                                bridge->edge_positions[i][0].y += bridge->edge_motion[i][0].y;
                                bridge->edge_positions[i][0].z += bridge->edge_motion[i][0].z;
                                bridge->edge_positions[i][1].x += bridge->edge_motion[i][1].x;
                                bridge->edge_positions[i][1].y += bridge->edge_motion[i][1].y;
                                bridge->edge_positions[i][1].z += bridge->edge_motion[i][1].z;
                                NuMtxSetRotationY(&bridge->platform_matrices[i], bridge->rotation_y);
                                left = NuFsqrt((bridge->edge_positions[i][1].x - bridge->edge_positions[i][0].x) *
                                                   (bridge->edge_positions[i][1].x - bridge->edge_positions[i][0].x) +
                                               (bridge->edge_positions[i][1].z - bridge->edge_positions[i][0].z) *
                                                   (bridge->edge_positions[i][1].z - bridge->edge_positions[i][0].z));
                                NuMtxPreRotateX(&bridge->platform_matrices[i],
                                                NuAtan2D((bridge->edge_positions[i][1].y - bridge->edge_positions[i][0].y), left));
                                left = NuFsqrt((bridge->edge_positions[i + 1][0].x + bridge->edge_positions[i + 1][1].x -
                                                bridge->edge_positions[i - 1][0].x - bridge->edge_positions[i - 1][1].x) *
                                                   (bridge->edge_positions[i + 1][0].x + bridge->edge_positions[i + 1][1].x -
                                                    bridge->edge_positions[i - 1][0].x - bridge->edge_positions[i - 1][1].x) +
                                               (bridge->edge_positions[i + 1][0].z + bridge->edge_positions[i + 1][1].z -
                                                bridge->edge_positions[i - 1][0].z - bridge->edge_positions[i - 1][1].z) *
                                                   (bridge->edge_positions[i + 1][0].z + bridge->edge_positions[i + 1][1].z -
                                                    bridge->edge_positions[i - 1][0].z - bridge->edge_positions[i - 1][1].z));
                                NuMtxPreRotateZ(&bridge->platform_matrices[i],
                                                NuAtan2D((bridge->edge_positions[i + 1][0].y + bridge->edge_positions[i + 1][1].y -
                                                          bridge->edge_positions[i - 1][0].y - bridge->edge_positions[i - 1][1].y),
                                                         left));
                                bridge->platform_matrices[i].m30 = (bridge->edge_positions[i][0].x + bridge->edge_positions[i][1].x) * 0.5f;
                                bridge->platform_matrices[i].m31 = (bridge->edge_positions[i][0].y + bridge->edge_positions[i][1].y) * 0.5f;
                                bridge->platform_matrices[i].m32 = (bridge->edge_positions[i][0].z + bridge->edge_positions[i][1].z) * 0.5f;
                            }
                            NuMtxSetRotationY(&bridge->platform_matrices[0], bridge->rotation_y);
                            left = NuFsqrt((bridge->edge_positions[0][1].x - bridge->edge_positions[0][0].x) *
                                               (bridge->edge_positions[0][1].x - bridge->edge_positions[0][0].x) +
                                           (bridge->edge_positions[0][1].z - bridge->edge_positions[0][0].z) *
                                               (bridge->edge_positions[0][1].z - bridge->edge_positions[0][0].z));
                            NuMtxPreRotateX(&bridge->platform_matrices[0],
                                            NuAtan2D((bridge->edge_positions[0][1].y - bridge->edge_positions[0][0].y), left));
                            left = NuFsqrt((bridge->edge_positions[1][0].x + bridge->edge_positions[1][1].x -
                                            bridge->edge_positions[0][0].x - bridge->edge_positions[0][1].x) *
                                               (bridge->edge_positions[1][0].x + bridge->edge_positions[1][1].x -
                                                bridge->edge_positions[0][0].x - bridge->edge_positions[0][1].x) +
                                           (bridge->edge_positions[1][0].z + bridge->edge_positions[1][1].z -
                                            bridge->edge_positions[0][0].z - bridge->edge_positions[0][1].z) *
                                               (bridge->edge_positions[1][0].z + bridge->edge_positions[1][1].z -
                                                bridge->edge_positions[0][0].z - bridge->edge_positions[0][1].z));
                            right = (bridge->edge_positions[0][0].y + bridge->edge_positions[0][1].y + bridge->edge_positions[1][0].y +
                                     bridge->edge_positions[1][1].y) *
                                    0.25f;
                            NuMtxPreRotateZ(&bridge->platform_matrices[0],
                                            NuAtan2D(bridge->edge_positions[1][0].y + bridge->edge_positions[1][1].y - right * 2.0f, left));
                            bridge->platform_matrices[0].m30 = (bridge->edge_positions[0][0].x + bridge->edge_positions[0][1].x) * 0.5f;
                            bridge->platform_matrices[0].m31 = right;
                            bridge->platform_matrices[0].m32 = (bridge->edge_positions[0][0].z + bridge->edge_positions[0][1].z) * 0.5f;
                            NuMtxSetRotationY(&bridge->platform_matrices[bridge->platform_count - 1], bridge->rotation_y);
                            left = NuFsqrt((bridge->edge_positions[bridge->platform_count - 2][1].x -
                                            bridge->edge_positions[bridge->platform_count - 2][0].x) *
                                               (bridge->edge_positions[bridge->platform_count - 2][1].x -
                                                bridge->edge_positions[bridge->platform_count - 2][0].x) +
                                           (bridge->edge_positions[bridge->platform_count - 2][1].z -
                                            bridge->edge_positions[bridge->platform_count - 2][0].z) *
                                               (bridge->edge_positions[bridge->platform_count - 2][1].z -
                                                bridge->edge_positions[bridge->platform_count - 2][0].z));
                            // The original applies the last endpoint tilt to matrix zero.
                            NuMtxPreRotateX(&bridge->platform_matrices[0],
                                            NuAtan2D((bridge->edge_positions[bridge->platform_count - 2][1].y -
                                                      bridge->edge_positions[bridge->platform_count - 2][0].y),
                                                     left));
                            left = NuFsqrt((bridge->edge_positions[bridge->platform_count - 1][0].x +
                                            bridge->edge_positions[bridge->platform_count - 1][1].x -
                                            bridge->edge_positions[bridge->platform_count - 2][0].x -
                                            bridge->edge_positions[bridge->platform_count - 2][1].x) *
                                               (bridge->edge_positions[bridge->platform_count - 1][0].x +
                                                bridge->edge_positions[bridge->platform_count - 1][1].x -
                                                bridge->edge_positions[bridge->platform_count - 2][0].x -
                                                bridge->edge_positions[bridge->platform_count - 2][1].x) +
                                           (bridge->edge_positions[bridge->platform_count - 1][0].z +
                                            bridge->edge_positions[bridge->platform_count - 1][1].z -
                                            bridge->edge_positions[bridge->platform_count - 2][0].z -
                                            bridge->edge_positions[bridge->platform_count - 2][1].z) *
                                               (bridge->edge_positions[bridge->platform_count - 1][0].z +
                                                bridge->edge_positions[bridge->platform_count - 1][1].z -
                                                bridge->edge_positions[bridge->platform_count - 2][0].z -
                                                bridge->edge_positions[bridge->platform_count - 2][1].z));
                            right = (bridge->edge_positions[bridge->platform_count - 1][0].y +
                                     bridge->edge_positions[bridge->platform_count - 1][1].y +
                                     bridge->edge_positions[bridge->platform_count - 2][0].y +
                                     bridge->edge_positions[bridge->platform_count - 2][1].y) *
                                    0.25f;
                            NuMtxPreRotateZ(&bridge->platform_matrices[bridge->platform_count - 1],
                                            NuAtan2D(bridge->edge_positions[bridge->platform_count - 1][0].y +
                                                         bridge->edge_positions[bridge->platform_count - 1][1].y - right * 2.0f,
                                                     left));
                            bridge->platform_matrices[bridge->platform_count - 1].m30 =
                                (bridge->edge_positions[bridge->platform_count - 1][0].x +
                                 bridge->edge_positions[bridge->platform_count - 1][1].x) *
                                0.5f;
                            bridge->platform_matrices[bridge->platform_count - 1].m31 = right;
                            bridge->platform_matrices[bridge->platform_count - 1].m32 =
                                (bridge->edge_positions[bridge->platform_count - 1][0].z +
                                 bridge->edge_positions[bridge->platform_count - 1][1].z) *
                                0.5f;
                        }
                    }
                } else {
                    bridge->in_range = 0;
                }
            }
        }
    }
}
