// from lb1 gameapi/cutscene/gcutscn.cpp
#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/nu3d/nuspecial.h"
#include <xmmintrin.h>
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/nufile/nufpar.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numath_types.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_api.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec4.h"
#include "../emptystring_unk.h"
#include "cutscene_types.h"
#include <stddef.h>
#include <string.h>

typedef void (*GCutsceneCallback)(void *);

typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    void *encoded;
} DWA_CURVE_CELL;

typedef union DWA_FRAME_HEADER {
    f32 duration;
    i32 magic;
} DWA_FRAME_HEADER;

typedef union DWA_NODE_COUNT {
    i16 legacy;
    u16 modern;
} DWA_NODE_COUNT;

typedef struct NUANIMDATA2 {   // size 0x14
    DWA_FRAME_HEADER header;   // 0x00
    DWA_NODE_COUNT node_count; // 0x04
    i16 curve_count;           // 0x06
    i16 chunk_count;           // 0x08
    u16 modern_frame_count;    // 0x0a
    DWA_CURVE_CELL *curves;    // 0x0c
    i8 *curve_types;           // 0x10
} NUANIMDATA2;

typedef struct NUANIMDATA2_SKELETAL { // size 0x18
    NUANIMDATA2 prefix;               // 0x00
    i8 *node_flags;                   // 0x14
} NUANIMDATA2_SKELETAL;

typedef struct ANI3_HEADER {  // size 0x3c
    i32 magic;                // 0x00
    u16 node_count;           // 0x04
    u16 key_count;            // 0x06
    u16 key_stride;           // 0x08
    u16 frame_count;          // 0x0a
    u16 curve_count;          // 0x0c
    u16 first_frame;          // 0x0e
    u8 end_frame;             // 0x10
    u8 constant_index;        // 0x11
    u8 fixed_up;              // 0x12
    u8 format_flags;          // 0x13
    u16 next_block;           // 0x14
    u16 declared_end_frame;   // 0x16
    u8 pad_18[4];             // 0x18
    f32 minimum;              // 0x1c
    f32 scale;                // 0x20
    ANI3_SCALEMIN *scale_min; // 0x24
    i16 *constants;           // 0x28
    u16 *curve_types;         // 0x2c
    u8 *keys;                 // 0x30
    u8 *node_flags;           // 0x34
    void *extra_data;         // 0x38
} ANI3_HEADER;
typedef struct nugscn_s NUGSCN;

typedef struct state_anim_s { // size 0xc
    u16 count;
    u16 unknown_0002;
    f32 *times;
    u8 *values;
} STATE_ANIM;

typedef struct cut_load_bounds_s { // size 0x18
    NUVEC min;
    NUVEC max;
} CUT_LOAD_BOUNDS;
typedef struct cut_scene_load_s CUT_SCENE_LOAD;
typedef struct cut_load_character_s CUT_LOAD_CHARACTER;
typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;
typedef struct cut_locator_function_entry_s CUT_LOCATOR_FUNCTION_ENTRY;

typedef struct cut_load_locator_s {         // size 0x64
    NUMTX matrix;                           // 0x00
    NUVEC pivot;                            // 0x40
    f32 scale;                              // 0x4c
    struct NUANIMDATA2_SKELETAL *animation; // 0x50
    u32 unknown_54;                         // 0x54
    u8 flags;                               // 0x58
    u8 type_index;                          // 0x59
    u8 joint_index;                         // 0x5a
    u8 tracks_self;                         // 0x5b
    u8 unknown_5c[8];                       // 0x5c
} CUT_LOAD_LOCATOR;

typedef struct cut_load_locator_type_s { // size 0xc
    char *name;                          // 0x0
    u8 flags;                            // 0x4
    u8 unknown_05;                       // 0x5
    u16 function_index;                  // 0x6
    u32 unknown_08;                      // 0x8
} CUT_LOAD_LOCATOR_TYPE;

typedef struct cut_load_locator_system_s { // size 0xc
    CUT_LOAD_LOCATOR *locators;            // 0x0
    CUT_LOAD_LOCATOR_TYPE *types;          // 0x4
    u8 count;                              // 0x8
    u8 type_count;                         // 0x9
    u8 unknown_0a[2];                      // 0xa
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_load_rigid_s {           // size 0x5c
    NUMTX matrix;                           // 0x00
    char *name;                             // 0x40
    struct nugscn_s *scene;                 // 0x44
    void *special;                          // 0x48
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIM *state_animation;            // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 unknown_5b;    // 0x5b
} CUT_LOAD_RIGID;

typedef struct cut_load_rigid_system_s {
    CUT_LOAD_RIGID *rigids;
    u16 count;
    u16 unused;
} CUT_LOAD_RIGID_SYSTEM;

struct cut_load_character_s {               // size 0x64
    NUMTX matrix;                           // 0x00
    char *name;                             // 0x40
    struct NUANIMDATA2_SKELETAL *animation; // 0x44
    struct ANI3_HEADER *face_animation;     // 0x48
    struct NUANIMDATA2 *extra_animation;    // 0x4c
    void *model;                            // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    f32 animation_rate; // 0x58
    u8 flags;           // 0x5c
    u8 animation_index; // 0x5d
    u8 locator_count;   // 0x5e
    u8 unknown_5f;      // 0x5f
    u8 locator_index;   // 0x60
    u8 blend_time;      // 0x61
    u8 unknown_62;      // 0x62
    i8 start_frame;     // 0x63
};

/* A character's per-instance animation state; the draw blends from animation_a
 * to animation_b. */
struct cut_load_character_instance_s { // size 0x18
    void *model;                       // 0x00
    f32 blend_progress;                // 0x04
    u8 unknown_08[4];                  // 0x08
    f32 frame_a;                       // 0x0c
    f32 frame_b;                       // 0x10
    u8 flags;                          // 0x14
    u8 current_animation;              // 0x15
    u8 animation_a;                    // 0x16
    u8 animation_b;                    // 0x17
};

typedef struct cut_load_character_system_s {
    CUT_LOAD_CHARACTER *characters;
    u16 count;
} CUT_LOAD_CHARACTER_SYSTEM;

typedef struct cut_load_camera_s { // size 0x50
    NUMTX matrix;                  // 0x00
    u8 flags;                      // 0x40
    u8 unknown_41;                 // 0x41
    u8 animation_node;             // 0x42
    u8 focus_flags;                // 0x43
    f32 focal_length;              // 0x44
    f32 f_stop;                    // 0x48
    u8 unknown_4c[4];              // 0x4c
} CUT_LOAD_CAMERA;

typedef struct cut_load_camera_system_s { // size 0x24
    i32 count;                            // 0x00
    CUT_LOAD_CAMERA *cameras;             // 0x04
    void *animation;                      // 0x08
    STATE_ANIM *state_animation;          // 0x0c
    i8 starting_camera;                   // 0x10
    i8 target_camera_map[11];             // 0x11
    void *focus_animation;                // 0x1c
    STATE_ANIM *focus_state_animation;    // 0x20
} CUT_LOAD_CAMERA_SYSTEM;

typedef struct cut_load_trigger_event_s { // size 0xc
    i16 index;                            // 0x0
    u16 unknown_02;                       // 0x2
    char *name;                           // 0x4
    STATE_ANIM *state_animation;          // 0x8
} CUT_LOAD_TRIGGER_EVENT;

typedef struct cut_load_trigger_system_s {
    i32 count;
    CUT_LOAD_TRIGGER_EVENT *events;
} CUT_LOAD_TRIGGER_SYSTEM;

struct cut_scene_load_s {                                        // size 0x5c
    i32 version;                                                 // 0x00
    i32 string_delta;                                            // 0x04
    f32 duration;                                                // 0x08
    char *strings;                                               // 0x0c
    CUT_LOAD_CAMERA_SYSTEM *camera_system;                       // 0x10
    CUT_LOAD_RIGID_SYSTEM *rigid_system;                         // 0x14
    CUT_LOAD_CHARACTER_SYSTEM *character_system;                 // 0x18
    CUT_LOAD_LOCATOR_SYSTEM *locator_system;                     // 0x1c
    CUT_LOAD_BOUNDS *bounds;                                     // 0x20
    CUT_LOAD_TRIGGER_SYSTEM *trigger_system;                     // 0x24
    i32 relocation_delta;                                        // 0x28
    char *filename;                                              // 0x2c
    void *stream_buffer_0;                                       // 0x30
    void *stream_buffer_1;                                       // 0x34
    u32 flags;                                                   // 0x38
    i32 stream_buffer_size;                                      // 0x3c
    u8 last_stream;                                              // 0x40
    u8 unknown_41;                                               // 0x41
    u16 total_stream_frames;                                     // 0x42
    struct nugscn_s *scene;                                      // 0x44
    void *extra_scene;                                           // 0x48
    u32 stream_buffer_offset;                                    // 0x4c
    struct cut_load_character_animation_s *character_animations; // 0x50
    u16 *focus_indices;                                          // 0x54
    i32 loaded_size;                                             // 0x58
};

typedef struct cut_load_camera_target_s { // size 0x10
    NUVEC *target;                        // 0x0
    f32 start_frame;                      // 0x4
    f32 duration;                         // 0x8
    i8 target_index;                      // 0xc
    u8 unknown_0d[3];                     // 0xd
} CUT_LOAD_CAMERA_TARGET;

typedef struct cut_load_camera_state_s { // size 0x4
    u8 flags;                            // 0x0
    u8 event_index;                      // 0x1
    u8 unknown_02[2];                    // 0x2
} CUT_LOAD_CAMERA_STATE;

typedef struct cut_load_camera_instance_s { // size 0x10
    CUT_LOAD_CAMERA_TARGET *targets;        // 0x0
    CUT_LOAD_CAMERA_STATE *states;          // 0x4
    u8 state_index;                         // 0x8
    i8 camera_index;                        // 0x9
    u8 next_target_index;                   // 0xa
    u8 target_capacity;                     // 0xb
    u8 target_count;                        // 0xc
    u8 focus_state_index;                   // 0xd
    i8 focus_index;                         // 0xe
    u8 unknown_0f;                          // 0xf
} CUT_LOAD_CAMERA_INSTANCE;

typedef struct cut_load_rigid_instance_s { // size 0x14
    nuhspecial_s special;                  // 0x0
    u8 state_index;                        // 0xc
    u8 visible;                            // 0xd
    u8 unknown_0e[6];                      // 0xe
} CUT_LOAD_RIGID_INSTANCE;

typedef struct cut_load_rigid_instance_system_s {
    CUT_LOAD_RIGID_INSTANCE *rigids;
} CUT_LOAD_RIGID_INSTANCE_SYSTEM;

typedef struct cut_load_character_instance_system_s {
    CUT_LOAD_CHARACTER_INSTANCE *characters;
} CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;

typedef struct cut_load_focus_target_s { // size 0x18
    u32 unknown_00[5];                   // 0x00
    CUT_LOAD_LOCATOR *self;              // 0x14
} CUT_LOAD_FOCUS_TARGET;

typedef struct cut_load_sound_state_s {
    u32 unknown_00[4];
} CUT_LOAD_SOUND_STATE;

typedef struct cut_load_locator_instance_s { // size 0x8
    f32 frame;                               // 0x0

    union { // size 0x4
        i32 index;
        CUT_LOAD_FOCUS_TARGET *focus;
        CUT_LOAD_SOUND_STATE *sound;
    } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;

typedef struct cut_load_locator_instance_system_s {
    CUT_LOAD_LOCATOR_INSTANCE *locators;
} CUT_LOAD_LOCATOR_INSTANCE_SYSTEM;

typedef struct cut_load_trigger_entry_s { // size 0x34
    char *name;                           // 0x00
    u8 unknown_04[0x30];                  // 0x04
} CUT_LOAD_TRIGGER_ENTRY;

typedef struct cut_load_trigger_flag_s { // size 0x4
    u16 unknown_00;                      // 0x0
    u8 flags;                            // 0x2
    u8 unknown_03;                       // 0x3
} CUT_LOAD_TRIGGER_FLAG;

typedef struct cut_load_trigger_owner_s { // size 0x10
    u8 unknown_00[8];                     // 0x0
    i32 count;                            // 0x8

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRY *entries;
        CUT_LOAD_TRIGGER_FLAG *trigger_states;
    }; // 0xc
} CUT_LOAD_TRIGGER_OWNER;

typedef struct cut_load_trigger_state_s { // size 0x4
    u8 state_index;                       // 0x0
    u8 unknown_01[3];                     // 0x1
} CUT_LOAD_TRIGGER_STATE;

typedef struct cut_load_trigger_instance_s {
    CUT_LOAD_TRIGGER_OWNER *owner;
    CUT_LOAD_TRIGGER_STATE *states;
} CUT_LOAD_TRIGGER_INSTANCE;

/* A locator function by name (CutFindLocatorFunction): reset when its scene
 * restarts, update every frame. */
struct cut_locator_function_entry_s { // size 0x14
    char *name;                       // 0x00
    u32 unknown_04;                   // 0x04
    void (*reset)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                  CUT_LOAD_LOCATOR *); // 0x08
    u32 unknown_0c;                    // 0x0c
    void (*update)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *, CUT_LOAD_LOCATOR *, f32, NUMTX *,
                   i32); // 0x10
};
typedef struct cut_script_node_s CUT_SCRIPT_NODE;
typedef struct cut_script_s CUT_SCRIPT;

typedef struct cut_trigger_shape_s { // size 0x8
    i32 type;                        // 0x0
    void *data;                      // 0x4
} CUT_TRIGGER_SHAPE;

typedef struct cut_trigger_entry_s { // size 0x34
    char *name;                      // 0x00
    i32 kind;                        // 0x04
    i16 threshold;                   // 0x08
    u8 initial_state;                // 0x0a
    u8 unknown_0b;                   // 0x0b
    u8 flags;                        // 0x0c
    u8 unknown_0d[3];                // 0x0d
    f32 radius;                      // 0x10
    NUVEC min;                       // 0x14
    NUVEC max;                       // 0x20
    i16 shape_count;                 // 0x2c
    i16 scene_instance;              // 0x2e
    CUT_TRIGGER_SHAPE *shapes;       // 0x30
} CUT_TRIGGER_ENTRY;

typedef struct cut_trigger_file_s {
    i32 version;
    i32 delta;
    i32 count;
    CUT_TRIGGER_ENTRY *entries;
} CUT_TRIGGER_FILE;

typedef struct cut_trigger_state_s { // size 0x4
    i16 count;                       // 0x0
    u8 state;                        // 0x2
    u8 pulled;                       // 0x3
} CUT_TRIGGER_STATE;
typedef struct cut_trigger_set_s CUT_TRIGGER_SET;

struct cut_script_node_s { // size 0x18
    CUT_SCRIPT_NODE *next; // 0x00
    i32 type;              // 0x04

    union { // size 0x4
        char *name;
        i32 param;
        u8 bytes[4];
    } a; // 0x08

    union { // size 0x4
        char *name;
        i32 value;
        CUT_SCRIPT_NODE *block;
    } b; // 0x0c

    CUT_SCRIPT_NODE *c; // 0x10
    CUT_SCRIPT_NODE *d; // 0x14
};

struct cut_script_s {       // size 0xc
    CUT_SCRIPT *next;       // 0x0
    char *name;             // 0x4
    CUT_SCRIPT_NODE *nodes; // 0x8
};

struct cut_trigger_set_s {     // size 0x3c
    CUT_TRIGGER_SET *next;     // 0x00
    CUT_TRIGGER_SET *prev;     // 0x04
    CUT_TRIGGER_FILE *file;    // 0x08
    CUT_TRIGGER_STATE *states; // 0x0c
    NUGSCN *scene;             // 0x10
    CUT_SCRIPT *scripts;       // 0x14
    i8 params[32];             // 0x18
    u32 flags;                 // 0x38
};

typedef struct instnugcutscene_s {      // size 0x104
    struct instnugcutscene_s *next;     // 0x00
    struct instnugcutscene_s *previous; // 0x04
    char name[16];                      // 0x08
    NUMTX matrix;                       // 0x18
    CUT_SCENE_LOAD *scene;              // 0x58
    CUT_SCENE_LOAD *saved_scene;        // 0x5c
    NUVEC center;                       // 0x60
    NUVEC bounds_min;                   // 0x6c
    NUVEC bounds_max;                   // 0x78
    f32 radius_squared;                 // 0x84

    union { // size 0x4
        u32 flags_88;

        struct {                          // size 0x4
            u32 flags_88_bits_0_1 : 2;    // 0x88:0
            u32 paused : 1;               // 0x88:2
            u32 flags_88_bits_3_12 : 10;  // 0x88:3
            i32 repeat_count : 5;         // 0x88:13
            u32 flags_88_bit_18 : 1;      // 0x88:18
            u32 synchro : 8;              // 0x88:19
            u32 flags_88_bit_27 : 1;      // 0x88:27
            i32 active_stream_buffer : 1; // 0x88:28
            u32 flags_88_bit_29 : 1;      // 0x88:29
        };
    };

    union { // size 0x4
        u32 flags_8c;

        struct {                        // size 0x4
            i32 skip_frames : 4;        // 0x8c:0
            u32 flags_8c_bits_4_12 : 9; // 0x8c:4
            i32 flags_8c_bit_13 : 1;    // 0x8c:13
            u32 flags_8c_bit_14 : 1;    // 0x8c:14
        };
    };

    f32 current_frame;                         // 0x90
    f32 render_frame;                          // 0x94
    f32 rate;                                  // 0x98
    CUT_LOAD_CAMERA_INSTANCE *camera_instance; // 0x9c
    u8 pada0[0xac - 0xa0];
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;              // 0xac
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;      // 0xb0
    struct cut_load_locator_instance_system_s *locator_instance; // 0xb4
    CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;                 // 0xb8
    struct instnugcutscene_s *chained_instance;                  // 0xbc
    void (*end_callback)(struct instnugcutscene_s *);            // 0xc0
    u32 unknown_b8;                                              // 0xc4

    union { // size 0x8

        struct {                   // size 0x8
            void *stream_buffer_0; // 0xbc
            void *stream_buffer_1; // 0xc0
        };

        void *stream_buffers[2];
    };

    struct nugscn_s *scene_owner;                     // 0xd0
    CUT_LOAD_TRIGGER_OWNER *extra_scene_owner;        // 0xd4
    u8 unknown_cc[12];                                // 0xd8
    u16 skip_countdown;                               // 0xe4
    u8 unknown_da[5];                                 // 0xe6
    u8 stream_index;                                  // 0xeb
    f32 accumulated_duration;                         // 0xec
    f32 elapsed;                                      // 0xf0
    f32 alpha;                                        // 0xf4
    volatile VARIPTR pending_stream;                  // 0xf8
    u32 allocation_size;                              // 0xfc
    struct instnugcutscene_s *queued_stream_instance; // 0x100
} INSTNUGCUTSCENE;

/* A cut scene the defragmenter tracks (instNuGCutSceneAddCleanUpItem). */
typedef struct cut_cleanup_entry_s { // size 0x10
    void *handle;                    // 0x0
    CUT_SCENE_LOAD *scene;           // 0x4
    f32 accumulated_duration;        // 0x8
    u8 flags;                        // 0xc
    u8 unknown_0d[3];                // 0xd
} CUT_CLEANUP_ENTRY;

struct LkAnim {
    u8 character_id;
    char pad[0xf];
};

struct LkCharSys {
    char pad0[4];
    u16 count;
};

struct LkScene {
    char pad0[0x18];
    LkCharSys *character_system;
    char pad1c[0x50 - 0x1c];
    LkAnim *character_animations;
};

struct LkHier {
    u8 pad00[0x10 - 0x0];
    i32 *materials; // 0x10
    u8 pad14[0x180 - 0x14];
    i32 joint_override_map_count; // 0x180
    u8 *joint_override_map;       // 0x184
};

struct LkInstance {
    char pad0[0x58];
    LkScene *scene;
};

struct ChainOwnerB {
    char *Alloc(i32 size, i32 clear, i32 file, i32 line);
    void Release(struct ChainNodeB *node, i32 size, char keep);
};

typedef struct cut_load_character_animation_s { // size 0x10
    u32 character_id;                           // 0x0
    void *animation;                            // 0x4
    u8 unknown_08[8];                           // 0x8
} CUT_LOAD_CHARACTER_ANIMATION;

struct CsAppCommand {
    char *name;
    void (*fn)(char *);
};
struct ChainNodeB;

i32 g_unk0099f174 = 2;
i32 g_unk0099f178 = 1;
i32 g_unk0099f17c = 1;
i32 g_unk0099f180 = 1;
i32 g_unk0099f184 = 1;
char CutLocatorSfxFilter[4] = {3, -1, -1, 0x7f};
char CutLocatorFilter[4] = {6, 7, -1, 0x7f};
char CutLocatorScaleFilter[4] = {6, 7, 8, -1};
__declspec(align(16)) numtx_s cutscenecammtx = {0};
static CUT_TRIGGER_SET *g_unk01075ba0 = 0;
INSTNUGCUTSCENE *(*g_Defrag_ad74f8)(void *, CUT_SCENE_LOAD *, VARIPTR *) = 0;
i32 UpdateLocatorVfxFn = 0;
CUT_CLEANUP_ENTRY *g_Defrag_ad7500 = 0;
i32 (*TriggerLocatorVfxFn)(i32, NUMTX *) = 0;
void *g_Defrag_ad7508 = 0;
i32 ReleaseLocatorVfxFn = 0;
nuvec_s cutscenecam_focusloc = {0};
static CUT_TRIGGER_SET *g_unk01082dc8 = 0;
i32 (*LookupLocatorVfxFn)(char *) = 0;
void *g_Defrag_ad7524 = 0;
void *g_Defrag_ad7528 = 0;
void *g_Defrag_ad752c = 0;
INSTNUGCUTSCENE *(*g_Defrag_ad7530)(void *) = 0;
CUT_CLEANUP_ENTRY *g_Defrag_ad7538 = 0;
void (*g_Defrag_ad753c)(void *) = 0;
i32 g_cutAnyFlagged_ad7540 = 0;
i32 CutSceneLookupAllDebrisPages = 0;
static i32 g_cutCounter_ad754c = 0;
u8 set_cutscenecammtx = 0;
u8 CutSceneCameraCTRL = 0;
u8 cutscenecam_usefocusloc = 0;
i32 cutscenecamchange = 0;
f32 cutscenecam_focalLength = 0.0f;
f32 cutscenecam_focusDistance = 0.0f;
f32 cutscenecam_fstop = 0.0f;
i32 g_cut_ad756c = 0;
i32 g_cut_ad7570 = 0;
i32 g_cut_ad7574 = 0;
volatile INSTNUGCUTSCENE *g_cutSceneLoadingInstance = 0;
i32 g_cut_ad757c = 0;
i32 g_unk00ad7580 = 0;
ChainOwnerB *g_unk00ad7584 = 0;
LkHier *(*NuCutSceneGetHGObj)(LkInstance *, i32) = 0;
i32 NuCutSceneCharacterRelease = 0;
GCutsceneCallback g_cutsceneCallback_ad7598 = {0};
GCutsceneCallback g_cutsceneCallback_ad759c = {0};
GCutsceneCallback g_cutsceneCallback_ad75a0 = {0};
GCutsceneCallback g_cutsceneCallback_ad75a4 = {0};
GCutsceneCallback g_cutsceneCallback_ad75a8 = {0};
i32 NuCutSceneCharacterDestroyData = 0;
i32 g_unk00ad75b0 = 0;
GCutsceneCallback g_cutsceneCallback_ad75b4 = {0};
u16 (*NuCutSceneRequestSFX)(char *) = 0;
void (*NuCutSceneSFXUpdate)(CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR_INSTANCE *instance, CUT_LOAD_LOCATOR *locator, f32 frame,
                            NUMTX *parent, i32 paused) = 0;
i32 g_unk00ad75c0 = 0;
CUT_LOCATOR_FUNCTION_ENTRY *CutSceneLocatorFunctions = 0;
i32 g_unk00ad75cc = 0;
f32 CutSceneDebrisAxisSize = 0;
i32 CutSceneDebrisProcessMode = 0;
i32 g_Defrag_ad75d8 = 0;
CsAppCommand *g_unk00ad75dc = 0;
__declspec(align(16)) numtx_s g_unk00ad75f0 = {0};
extern "C" int num_extensions = 0;

instnugcutscene_s *active_cutscene_instances = 0;

struct Unk006c9a80Obj;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

static void Nu3dIncludesMtxFlipZ(numtx_s *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

// Keeps Nu3dIncludesMtxFlipZ alive and static until its caller is in this
// file.
void Unk_InlineUser_006c8e70(numtx_s *matrix) {
    Nu3dIncludesMtxFlipZ(matrix);
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);

static void NuPrim2DAddCLR(u32 c);
// gameapi/cutscene/gcutscn.cpp: certain range 0x006c9ca0..0x006ceef0.

struct GCutscene;
typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);

// Case-insensitive string compare (lives in the nupad_gen.cpp range).
extern int NuStrICmp(const char *a, const char *b);

GCutsceneItemCallback g_cutsceneCallback_ad7590;

extern unsigned char g_unk_029f400c;
extern unsigned char g_unk_029f400d;

// Sequence header: items pointer, then a 16-bit count.
struct GCutsceneSeq {
    void *items;
    u16 count;
};

struct GCutsceneData {
    unsigned char pad[0x18];
    GCutsceneSeq *seq18;
};

struct GCutscene {
    unsigned char pad[0x18];
    int field_18;
    unsigned char pad2[0x58 - 0x1c];
    GCutsceneData *data;
};

// Named table entries, stride 0x34: name pointer first, a byte at +0xa.
struct Unk006ce710Item {
    const char *name;
    unsigned char pad[6];
    unsigned char value_a;
    unsigned char pad2[0x34 - 0xb];
};

struct Unk006ce710Table {
    unsigned char pad[8];
    int count;
    Unk006ce710Item *items;
};

// Per-item 4-byte state, flags in bytes 2 and 3.
struct Unk006ce710Entry {
    unsigned char pad[2];
    unsigned char flags2;
    unsigned char flags3;
};

struct Unk009931d0 {
    unsigned char pad[8];
    Unk006ce710Table *table;
    Unk006ce710Entry *entries;
};

// Element of the +0x64 array in Unk0098f4f0, stride 0x20.
struct Unk006ca3c0Entry {
    unsigned char pad[0x10];
    int id;
    unsigned char pad2[0x20 - 0x14];
};

struct Unk0098f4f0 {
    u8 pad00[0x68 - 0x0];
    int entryCount;            // 0x68
    Unk006ca3c0Entry *entries; // 0x6c
};

struct Unk006ca380Item {
    u8 pad00[0x4d1 - 0x0];
    unsigned char type; // 0x4d1
};

struct Unk0098f4b0 {
    unsigned char pad[0x10];
    Unk006ca380Item **items;
    int itemCount;
};

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);
void NuAnimData2CalcTime(NUANIMDATA2 *, f32, NUANIM_TIME2 *);

struct nugscn_s;
struct NUHGOBJ_EVAL;
typedef struct NUHGOBJ_EVAL NUHGOBJ_EVAL;

struct nugscn_s;
struct cut_load_character_animation_s;
struct cut_load_locator_instance_system_s;

struct ANI3_HEADER;
struct CUT_LOOKAT_STATE;
struct NUHGOBJ_EVAL;
struct cut_load_locator_instance_s;
struct instnugcutscene_s;
struct numtl_s;
struct nuhspecial_s;

typedef struct CUT_LOCATOR_ANIMATION { // size 0x54
    NUMTX base_matrix;                 // 0x00
    NUVEC pivot;                       // 0x40
    f32 locator_scale;                 // 0x4c
    struct ANI3_HEADER *animation;     // 0x50
} CUT_LOCATOR_ANIMATION;

typedef struct CUT_CHARACTER_ANIMATION { // size 0x64
    NUMTX base_matrix;                   // 0x00
    u8 unknown_40[4];                    // 0x40
    struct ANI3_HEADER *animation;       // 0x44
    struct NUANIMDATA2 *face_animation;  // 0x48
    struct NUANIMDATA2 *extra_animation; // 0x4c
    u8 unknown_50[0x4];                  // 0x50
    void *locator;                       // 0x54
    f32 animation_rate;                  // 0x58
    u8 flags;                            // 0x5c
    u8 animation_index;                  // 0x5d
    u8 has_locator;                      // 0x5e
    u8 unknown_5f;                       // 0x5f
    u8 locator_index;                    // 0x60
    u8 blend_time;                       // 0x61
    u8 unknown_62;                       // 0x62
    i8 start_frame;                      // 0x63
} CUT_CHARACTER_ANIMATION;
#ifdef __cplusplus
#endif

typedef struct CUT_RIGID_ANIMATION { // size 0x50
    NUMTX base_matrix;               // 0x00
    char *name;                      // 0x40
    struct nugscn_s *scene;          // 0x44
    void *special_object;            // 0x48
    struct ANI3_HEADER *animation;   // 0x4c
} CUT_RIGID_ANIMATION;

#ifdef __cplusplus
#endif

/* cut_load_character_s.flags */

#ifdef __cplusplus
#endif

/* cut_load_locator_s.flags */
#define CUTLOC_PIVOT 0x4   /* the matrix is moved by the locator's pivot */
#define CUTLOC_VISIBLE 0x8 /* shown when its animation has no visibility curve */
#define CUTLOC_PERSISTENT                                                                                                                  \
    0x20 /* its debris effect is one instance that follows the locator                                                                     \
            (AddDebrisEffect) */

/* cut_load_locator_type_s.flags: what drives the locators of the type, from
 * CutSceneLocatorFixUp and the locator update, which take the first bit set in
 * this order: DEBRIS, FUNCTION, VFX, SFX, LOOK_AT. */
#define CUTLOCATOR_DEBRIS 0x1   /* a debris effect by name (LookupDebrisEffectPage) */
#define CUTLOCATOR_FUNCTION 0x2 /* a locator function by name (CutFindLocatorFunction) */
#define CUTLOCATOR_LOOK_AT 0x8  /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10     /* a visual effect (LookupLocatorVfxFn) */

/* CUT_LOAD_RIGID.flags */
#define CUTRIGID_VISIBLE 0x1   /* the state animation's visibility when it is instanced and found */
#define CUTRIGID_INSTANCED 0x2 /* NuGCutRigidForceInstanced */
#define CUTRIGID_FOUND 0x4     /* the fix-up found its special in the scene */

/* cut_scene_load_s.flags, from the cut scene loader and the stream code; 0x2
 * (kept over a reload) is not named yet. */

/* cut_script_node_s.type: the cut scene script command each node holds
 * (NuScriptLoadCommands keywords). */
#define CUTSCRIPT_START 0              /* STARTCUTSCENEINST */
#define CUTSCRIPT_PLAY 1               /* PLAYCUTSCENEINST forward|backward */
#define CUTSCRIPT_CHAIN 2              /* CHAINCUTSCENEINST */
#define CUTSCRIPT_REPEAT 3             /* REPEATCUTSCENEINST */
#define CUTSCRIPT_RESET 4              /* RESETCUTSCENEINST */
#define CUTSCRIPT_SET_TRIGGER_FLAG 5   /* SETTRIGGERFLAG */
#define CUTSCRIPT_RESET_TRIGGER 6      /* RESETTRIGGER */
#define CUTSCRIPT_SET_VISIBILITY 7     /* SETVISIBILITY */
#define CUTSCRIPT_IF_PARAM 8           /* IFPARAM ... ELSE ... ENDIF */
#define CUTSCRIPT_SET_PARAM 9          /* SETPARAM */
#define CUTSCRIPT_IF_TRIGGER_PULLED 10 /* IFTRIGGERPULLED, IFTRIGGERNOTPULLED (branches swapped) */
#define CUTSCRIPT_ENABLE_TRIGGER 11    /* ENABLETRIGGER */
#define CUTSCRIPT_PAUSE 12             /* PAUSECUTSCENEINST */
#define CUTSCRIPT_UNPAUSE 13           /* UNPAUSECUTSCENEINST */
#define CUTSCRIPT_APP_COMMAND 14       /* APPCOMMAND */

typedef struct CUT_LOOKAT_LOCATOR_INFO { // size 0x60
    u8 unknown_00[0x5b];                 // 0x00
    u8 character_id;                     // 0x5b
    u8 joint;                            // 0x5c
    u8 material;                         // 0x5d
    u8 secondary_material;               // 0x5e
    u8 tertiary_material;                // 0x5f
} CUT_LOOKAT_LOCATOR_INFO;

typedef struct CUT_LOOKAT_STATE {     // size 0x18
    NUHGOBJ_EVAL *hierarchy;          // 0x00
    f32 blend;                        // 0x04
    u16 character;                    // 0x08
    u16 material;                     // 0x0a
    u16 texture;                      // 0x0c
    u16 secondary_material;           // 0x0e
    u16 tertiary_material;            // 0x10
    u16 joint;                        // 0x12
    CUT_LOOKAT_LOCATOR_INFO *locator; // 0x14
} CUT_LOOKAT_STATE;

typedef struct cut_sound_voice_lifecycle_s { // size 0x88
    u8 unknown_00[0x80];                     // 0x00
    f32 first;                               // 0x80
    f32 second;                              // 0x84
} CUT_SOUND_VOICE_LIFECYCLE;

typedef struct cut_sound_owner_lifecycle_s { // size 0x10
    u8 unknown_00[0xc];                      // 0x0
    CUT_SOUND_VOICE_LIFECYCLE **voices;      // 0xc
} CUT_SOUND_OWNER_LIFECYCLE;

typedef struct cut_sound_handle_lifecycle_s { // size 0x14
    CUT_SOUND_OWNER_LIFECYCLE *owner;         // 0x00
    u8 unknown_04[4];                         // 0x04
    i16 active;                               // 0x08
    u16 third_voice;                          // 0x0a
    u8 unknown_0c[2];                         // 0x0c
    u16 first_voice;                          // 0x0e
    u16 second_voice;                         // 0x10
} CUT_SOUND_HANDLE_LIFECYCLE;

typedef struct cut_trigger_sphere_s {
    NUVEC centre;
    f32 radius;
} CUT_TRIGGER_SPHERE;

typedef struct cut_trigger_box_s { // size 0x58
    NUMTX matrix;                  // 0x00
    NUVEC min;                     // 0x40
    NUVEC max;                     // 0x4c
} CUT_TRIGGER_BOX;

typedef struct cut_trigger_cylinder_s { // size 0x14
    NUVEC base;                         // 0x00
    f32 height;                         // 0x0c
    f32 radius;                         // 0x10
} CUT_TRIGGER_CYLINDER;

typedef struct cut_app_command_s { // size 0x8
    char *name;                    // 0x0
    void (*fn)(char *);            // 0x4
} CUT_APP_COMMAND;

struct Unk006ca670Row {
    unsigned char pad[4];
    unsigned char flags;
    unsigned char pad2[7];
};

struct Unk006ca670Item {
    unsigned char pad[0x59];
    unsigned char rowIndex;
    unsigned char pad2[0x64 - 0x5a];
};

struct Unk0098f620 {
    unsigned char (*items2)[0x64];
    Unk006ca670Row *rows;
    unsigned char count;
};

struct Unk006ca670Entry {
    float value;
    int mark;
};

struct Unk006ca670Out {
    Unk006ca670Entry *entries;
};

struct LkLocator {
    char pad0[0x5b];
    u8 character_id;
    u8 joint;
    u8 material;
    u8 secondary_material;
    u8 tertiary_material;
};

struct LkState {
    void *hierarchy;
    char pad4[4];
    u16 character;
    u16 material;
    u16 texture;
    u16 secondary_material;
    u16 tertiary_material;
    u16 joint;
    LkLocator *locator_slot_dummy;
};

int FindUnk006ca380Item(Unk0098f4b0 *o, int type);
int FindUnk006ca3c0Entry(Unk0098f4f0 *o, int id);

struct CutLocAnim;

struct CutLocEntry {
    char pad0[0x50];
    CutLocAnim *animation;
    char pad54[0x64 - 0x54];
};

struct CutLocType {
    char *name;
    char pad4[8];
};

struct CutLocSys {
    CutLocEntry *locators;
    CutLocType *types;
    u8 count;
    u8 type_count;
};

struct CutLocScene {
    char pad0[0xc];
    char *strings;
    char pad10[0xc];
    CutLocSys *locator_system;
};
struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *data, u32 delta, i32 external_delta, u32 flags);

static void CutLocatorFixPtrs(CutLocScene *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CutLocSys *system;
    i32 i;
    u32 old = (u32)scene->locator_system;
    if (old != 0) {
        system = (CutLocSys *)(old + string_delta);
        scene->locator_system = system;
        system->locators = system->locators ? (CutLocEntry *)((u32)system->locators + string_delta) : 0;
        if (system->locators != 0 && relocation_delta != 0) {
            for (i = 0; i < system->count; ++i) {
                CutLocEntry *locator = &system->locators[i];
                if (locator->animation != 0) {
                    locator->animation =
                        (CutLocAnim *)FUN_0072c390((struct AnimFixHdr0072c390 *)locator->animation, relocation_delta, mode, 0);
                }
            }
        }
        system->types = system->types ? (CutLocType *)((u32)system->types + string_delta) : 0;
        if (system->types != 0) {
            for (i = 0; i < system->type_count; ++i) {
                CutLocType *type = &system->types[i];
                if (type->name != 0) {
                    if (mode == 0) {
                        type->name = scene->strings + (u32)type->name - 1;
                    } else {
                        type->name = (char *)((u32)type->name + string_delta);
                    }
                }
            }
        }
    }
}

struct CutLocAni3View {
    char pad0[0x34];
    u8 *node_flags;
};

struct CutLocAni3Loc {
    char pad0[0x30];
    nuvec_s translation;
};

struct CutLocAni3Ref {
    char pad0[0x50];
    CutLocAni3View *animation;
};

struct CutAngVec3 {
    i32 x, y, z;
};

f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame, char *curve_mask, f32 *values);
void NuMtxSetRotateXYZUnk(numtx_s *m, CutAngVec3 *a);

f32 *PCCutLocatorAni3(CutLocAni3Ref *locator, numtx_s *matrix, f32 frame) {
    f32 *values = NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, 0, 0);
    nuvec_s translation;
    nuvec_s rotation;
    if (locator->animation->node_flags[0] & 1) {
        CutAngVec3 angle;
        rotation.x = values[3];
        rotation.y = values[4];
        rotation.z = values[5];
        angle.x = (i32)(rotation.x * (f64)10430.378f);
        angle.y = (i32)(rotation.y * (f64)10430.378f);
        angle.z = (i32)(rotation.z * (f64)10430.378f);
        NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
        NuMtxSetIdentity(matrix);
    }
    translation.x = values[0];
    translation.y = values[1];
    translation.z = values[2];
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, &((CutLocAni3Loc *)locator)->translation);
    return values;
}

struct CutLoadLocatorView {
    char pad0[0x50];

    struct {
        char pad0[0xc];
        u16 curve_count;
    } *animation;
};

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time) {
    DWA_CURVE_CELL *curves;
    i8 *types;
    NUVEC translation;
    NUVEC rotation;
    if (locator->animation != NULL) {
        if ((locator->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
            return PCCutLocatorAni3((CutLocAni3Ref *)locator, matrix, frame);
        }
        curves = locator->animation->prefix.curves;
        types = locator->animation->prefix.curve_types;
        if (locator->animation->node_flags[0] & 1) {
            CutAngVec3 angle;
            rotation.x = types[3] == 0 ? curves[3].constant : NuAnimCurve2CalcValEx(&curves[3], time, (types)[3]);
            rotation.y = types[4] == 0 ? curves[4].constant : NuAnimCurve2CalcValEx(&curves[4], time, (types)[4]);
            rotation.z = types[5] == 0 ? curves[5].constant : NuAnimCurve2CalcValEx(&curves[5], time, (types)[5]);
            angle.x = (i32)(rotation.x * (f64)10430.378f);
            angle.y = (i32)(rotation.y * (f64)10430.378f);
            angle.z = (i32)(rotation.z * (f64)10430.378f);
            NuMtxSetRotateXYZUnk(matrix, &angle);
        } else {
            NuMtxSetIdentity(matrix);
        }
        translation.x = types[0] == 0 ? curves[0].constant : NuAnimCurve2CalcValEx(&curves[0], time, (types)[0]);
        translation.y = types[1] == 0 ? curves[1].constant : NuAnimCurve2CalcValEx(&curves[1], time, (types)[1]);
        translation.z = types[2] == 0 ? curves[2].constant : NuAnimCurve2CalcValEx(&curves[2], time, (types)[2]);
        NuMtxTranslate(matrix, &translation);
        matrix->m02 = -matrix->m02;
        matrix->m12 = -matrix->m12;
        matrix->m20 = -matrix->m20;
        matrix->m21 = -matrix->m21;
        matrix->m23 = -matrix->m23;
        matrix->m32 = -matrix->m32;
        NuMtxTranslate(matrix, (NUVEC *)&locator->matrix.m30);
    } else {
        *matrix = locator->matrix;
    }
    return NULL;
}

f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame, char *curve_mask, f32 *values);

i32 NuGCutLocatorIsVisble_3(CutLoadLocatorView *locator, f32 frame, f32 *scale, f32 *rate) {
    char *filter;
    f32 *values;
    i32 result;
    if (locator->animation->curve_count == 4) {
        filter = CutLocatorSfxFilter;
    } else if (locator->animation->curve_count == 8) {
        filter = CutLocatorFilter;
    } else {
        filter = CutLocatorScaleFilter;
    }
    values = NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, filter, 0);
    if (locator->animation->curve_count == 4) {
        // rounds half away from zero.
        return values[3] < 0.0f ? (i32)((f64)values[3] - 0.5) : (i32)((f64)values[3] + 0.5);
    }
    result = (i32)(values[7] < 0.0f ? (f64)values[7] - 0.5 : (f64)values[7] + 0.5);
    if (result != 0 && scale != 0) {
        *scale = values[6];
    }
    if (rate != 0) {
        if (locator->animation->curve_count <= 8) {
            *rate = 1.0f;
        } else {
            *rate = values[8];
        }
    }
    return result;
}

struct CutLocView2 {
    char pad0[0x4c];
    f32 f4c;
    char pad1[0x50 - 0x50 + 0];
};

struct CutLocAnimHdr {
    u32 magic;
    char pad0[2];
    u16 type;
    char pad1[4];
    f32 *values;
    char *flags;
};

struct CutLocView3 {
    char pad0[0x4c];
    f32 f4c;
    CutLocAnimHdr *anim;
    char pad1[4];
    u8 flags;
};

f32 NuAnimCurve2CalcValEx(f32 *v, i32 t, i32 mode);
i32 FUN_0073c990(f32 v);

i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame, NUANIM_TIME2 *time, f32 *scale, f32 *rate) {
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 visible;
    f32 evaluated;
    if (locator->animation != NULL) {
        if ((((NUANIMDATA2 *)locator->animation)->header.magic & 0xffffff00) == 0x414e4900) {
            return NuGCutLocatorIsVisble_3((CutLoadLocatorView *)locator, frame, scale, rate);
        }
        if (rate != NULL) {
            *rate = 1.0f;
        }
        curves = ((NUANIMDATA2 *)locator->animation)->curves;
        types = ((NUANIMDATA2 *)locator->animation)->curve_types;
        if (((NUANIMDATA2 *)locator->animation)->curve_count == 4) {
            if (types[3] == 0) {
                evaluated = curves[3].constant;
            } else {
                evaluated = NuAnimCurve2CalcValEx(&curves[3], time, types[3]);
            }
            visible = (i32)evaluated;
        } else {
            if (types[7] == 0) {
                evaluated = curves[7].constant;
            } else {
                evaluated = NuAnimCurve2CalcValEx(&curves[7], time, types[7]);
            }
            visible = (i32)evaluated;
            if (visible != 0 && scale != NULL) {
                if (types[6] == 0) {
                    evaluated = curves[6].constant;
                } else {
                    evaluated = NuAnimCurve2CalcValEx(&curves[6], time, types[6]);
                }
                *scale = evaluated;
            }
        }
    } else {
        visible = locator->flags & CUTLOC_VISIBLE;
        if (visible != 0 && scale != NULL) {
            *scale = locator->scale;
        }
    }
    return visible;
}

// from lsw2 nu2api/gamelib/gcutscn.c
#include <math.h>
#include <float.h>
#include <stdio.h>
typedef struct NUGCUTCHAR_s NUGCUTCHAR;
typedef struct NUGCUTSCENE_s NUGCUTSCENE;
typedef struct instNUGCUTCHAR_s instNUGCUTCHAR;
typedef struct NUGCUTLOCATOR_s NUGCUTLOCATOR;
typedef struct NUGCUTLOCATORSYS_s NUGCUTLOCATORSYS;
typedef struct NUTRIGGER_s NUTRIGGER;
typedef struct instNUGCUTCAMSYS_s instNUGCUTCAMSYS;
typedef struct instNUGCUTLOCATOR_s instNUGCUTLOCATOR;
typedef struct instNUGCUTRIGID_s instNUGCUTRIGID;
typedef struct instNUGCUTTRIGGER_s instNUGCUTTRIGGER;
typedef struct instNUTRIGGER_s instNUTRIGGER;
typedef struct nugscn_sLsw2 nugscn_sLsw2;

typedef struct nuvec_sLsw2 {
    float x;
    float y;
    float z;
} NUVECLsw2;

typedef struct numtx_sLsw2 {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTXLsw2;

typedef int (*NuStrICmp_fn)(char *a, char *b);
typedef struct rndrstream_s RNDRSTREAM;
typedef void nurndrburst_fn(RNDRSTREAM *rs, NUMTXLsw2 *mtx, int outcode);

typedef struct instNUGCUTLOCATORSYS_s {
    instNUGCUTLOCATOR *ilocators;
} instNUGCUTLOCATORSYS;

typedef struct instNUGCUTRIGIDSYS_s {
    instNUGCUTRIGID *irigids;
} instNUGCUTRIGIDSYS;

typedef struct instNUGCUTCHARSYS_s {
    instNUGCUTCHAR *ichars;
} instNUGCUTCHARSYS;

typedef struct instNUTRIGGERSYS_s {
    struct instNUTRIGGERSYS_s *next;
    struct instNUTRIGGERSYS_s *prev;
    struct NUTRIGGERSYS_s *triggersys;
    instNUTRIGGER *itriggers;
} instNUTRIGGERSYS;

typedef struct instNUGCUTTRIGGERSYS_s {
    struct instNUTRIGGERSYS_s *itriggersys;
    instNUGCUTTRIGGER *itriggers;
} instNUGCUTTRIGGERSYS;

typedef struct NUTRIGGERSYS_s {
    int version;
    int address_offset;
    int ntriggers;
    NUTRIGGER *triggers;
} NUTRIGGERSYS;

typedef void NUGCUTLOC_INITFN();

typedef void NUGCUTLOC_RESETFN(struct instNUGCUTSCENE_s *icutscene, NUGCUTLOCATORSYS *locatorsys, instNUGCUTLOCATOR *ilocator,
                               NUGCUTLOCATOR *locator);

typedef void NUGCUTLOC_DESTROYFN();

typedef void NUGCUTLOC_UPDATEFN(struct instNUGCUTSCENE_s *icutscene, NUGCUTLOCATORSYS *locatorsys, instNUGCUTLOCATOR *ilocator,
                                NUGCUTLOCATOR *locator, float current_frame, NUMTXLsw2 *wm, int paused);

typedef struct NUGCUTLOCFNDATA_s {
    char *name;
    NUGCUTLOC_INITFN *initfn;
    NUGCUTLOC_RESETFN *resetfn;
    NUGCUTLOC_DESTROYFN *destroyfn;
    NUGCUTLOC_UPDATEFN *updatefn;
} NUGCUTLOCFNDATA;

typedef void NUCUTSCENEFINISHEDCALLBACKFN(struct instNUGCUTSCENE_s *icutscene);

typedef struct instNUGCUTSCENE_s {
    struct instNUGCUTSCENE_s *next;
    struct instNUGCUTSCENE_s *prev;
    char name[16];
    NUMTXLsw2 mtx;
    NUGCUTSCENE *cutscene;
    NUGCUTSCENE *Firstcutscene;
    NUVECLsw2 centre;
    NUVECLsw2 sboxmin;
    NUVECLsw2 sboxmax;
    float maxdistsqr;
    int played_first_frame : 1;
    int is_playing : 1;
    int is_paused : 1;
    int looping : 1;
    int oscillate : 1;
    int dont_stop_at_start : 1;
    int autostart : 1;
    int has_mtx : 1;
    int checkbboxclip : 1;
    int checkmaxdist : 1;
    int is_visible : 1;
    int is_disabled : 1;
    int is_finished : 1;
    int repeat : 5;
    int inverted : 1;
    int synchro_counter : 8;
    int next_loaded : 1;
    int doublebuff : 1;
    int is_streaming : 1;
    int waitsoundstream : 1;
    int waitsoundtimer : 4;
    int can_quit : 1;
    int got_soundbox : 1;
    int wait_at_end : 1;
    int load_in_progress : 1;
    int disable_loading : 1;
    int lock_player : 1;
    int is_quitting : 1;
    int release_sound : 1;
    int camera_change : 1;
    float cframe;
    float eval_frame;
    float rate;
    instNUGCUTCAMSYS *icameras;
    struct instNUGCUTRIGIDSYS_s *irigids;
    struct instNUGCUTCHARSYS_s *ichars;
    struct instNUGCUTLOCATORSYS_s *ilocators;
    struct instNUGCUTTRIGGERSYS_s *itriggersys;
    struct instNUGCUTSCENE_s *next_to_play;
    NUCUTSCENEFINISHEDCALLBACKFN *endfn;
    char *next_file;
    VARIPTR streambuff[2];
    struct nugscn_sLsw2 *gscene;
    struct instNUTRIGGERSYS_s *triggersys;
    char *SoundName;
    char *SoundNameR;
    i16 SoundPitch;
    i16 SoundFlags;
    i16 SoundStreamId;
    i16 SoundStreamIdR;
    i16 pads;
    char SoundStream;
    unsigned char chain_index;
    float gframe;
    float FrameTime;
    float alpha;
    VARIPTR load_buffer;
    int MemSize;
    struct instNUGCUTSCENE_s *next_preload;
} instNUGCUTSCENE;

typedef void NUCUTSCENECHARACTERRENDER(instNUGCUTSCENE *icutscene, NUGCUTSCENE *cutscene, instNUGCUTCHAR *icutchar, NUGCUTCHAR *cutchar,
                                       float current_frame, int paused);

typedef void NUCUTSCENESFXUPDATE(NUGCUTLOCATORSYS *locatorsys, instNUGCUTLOCATOR *ilocator, NUGCUTLOCATOR *locator, float current_frame,
                                 NUMTXLsw2 *wm, int paused);

extern "C" int FindLocatorFn(char *name) {
    int i;

    i = 0;
    if ((*(NUGCUTLOCFNDATA **)&CutSceneLocatorFunctions) != NULL && (*(NUGCUTLOCFNDATA **)&CutSceneLocatorFunctions)[0].name != NULL) {
        do {
            if (((NuStrICmp_fn)NuStrICmp)(name, (*(NUGCUTLOCFNDATA **)&CutSceneLocatorFunctions)[i].name) == 0) {
                return i;
            }
            i++;
        } while ((*(NUGCUTLOCFNDATA **)&CutSceneLocatorFunctions)[i].name != NULL);
    }
    return -1;
}

// Returns 1-based index of the item with the given type byte, 0 if none.
int FindUnk006ca380Item(Unk0098f4b0 *o, int type) {
    int i = 0;
    if (o->itemCount > 0) {
        Unk006ca380Item **p = o->items;
        do {
            i++;
            if ((*p)->type == type) {
                return i;
            }
            p++;
        } while (i < o->itemCount);
    }
    return 0;
}

// Returns 1-based index of the entry with the given id, 0 if none.
int FindUnk006ca3c0Entry(Unk0098f4f0 *o, int id) {
    int i = 0;
    if (o->entryCount > 0) {
        Unk006ca3c0Entry *e = o->entries;
        do {
            i++;
            if (e->id == id) {
                return i;
            }
            e++;
        } while (i < o->entryCount);
    }
    return 0;
}

void instGetLookAtLocatorInfo(LkInstance *instance, LkState *state) {
    LkLocator *locator = *(LkLocator **)((char *)state + 0x14);
    LkScene *scene;
    LkAnim *animations;
    LkHier *hierarchy;
    i32 i;
    i32 character_id;
    i32 joint;
    if (locator == 0 || NuCutSceneGetHGObj == 0) {
        return;
    }
    character_id = locator->character_id;
    *(LkLocator **)((char *)state + 0x14) = 0;
    scene = instance->scene;
    animations = scene->character_animations;
    for (i = 0; i < scene->character_system->count; ++i) {
        if ((u8)animations[i].character_id == character_id) {
            state->character = (u16)(i + 1);
            break;
        }
    }
    if (state->character == 0) {
        return;
    }
    hierarchy = NuCutSceneGetHGObj(instance, state->character - 1);
    state->hierarchy = hierarchy;
    if (hierarchy == 0) {
        return;
    }
    joint = locator->joint;
    if (joint >= 0 && joint < hierarchy->joint_override_map_count) {
        state->joint = (u16)(hierarchy->joint_override_map[joint] + 1);
    }
    state->material = (u16)FindUnk006ca380Item((Unk0098f4b0 *)hierarchy, locator->material);
    if (state->material != 0) {
        state->texture = (u16)FindUnk006ca3c0Entry((Unk0098f4f0 *)hierarchy, hierarchy->materials[state->material - 1]);
    }
    state->secondary_material = (u16)FindUnk006ca380Item((Unk0098f4b0 *)hierarchy, locator->secondary_material);
    state->tertiary_material = (u16)FindUnk006ca380Item((Unk0098f4b0 *)hierarchy, locator->tertiary_material);
}

#define CUT_SOURCE_FILE (i32) SOURCE_DIR "\\gameapi\\cutscene\\gcutscn.cpp"

static void CutSceneLocatorSysStart(Unk0098f620 *sys, Unk006ca670Out *out) {
    Unk006ca670Out *out_local = out;

    int temp3;
    unsigned char temp5;
    Unk0098f620 *sys_local = sys;
    unsigned int i;
    i = 0;
    while (i < sys_local->count) {
        Unk006ca670Entry *e;
        Unk006ca670Entry *temp;

        temp = out_local->entries;
        e = &temp[i];
        e->value = 0.0f;
        temp5 = sys_local->items2[i][0x59];
        temp3 = sys_local->rows[temp5].flags & 0x10;
        if (temp3) {
            e->mark = -1;
        }
        i++;
    }
}

void Unk006ca670User(Unk0098f620 *sys, Unk006ca670Out *out) {
    CutSceneLocatorSysStart(sys, out);
}

void CutSceneLocatorSysReset(INSTNUGCUTSCENE *instance) {
    CUT_LOAD_LOCATOR_SYSTEM *system = instance->scene->locator_system;
    CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *states = (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)instance->locator_instance;
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_LOCATOR_INSTANCE *state = &states->locators[i];
        CUT_LOAD_LOCATOR *locator = &system->locators[i];
        CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
        if ((type->flags & CUTLOCATOR_FUNCTION) != 0 && type->function_index != 0xffff &&
            CutSceneLocatorFunctions[type->function_index].reset != 0) {
            CutSceneLocatorFunctions[type->function_index].reset(instance, system, state, locator);
        }
        if ((type->flags & CUTLOCATOR_VFX) != 0 && type->function_index != 0xffff) {
            state->effect.index = -1;
        }
    }
}

i32 LookupDebrisEffectPage(char *name, i32 page);
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
char *NuStrRChr(char *s, char c);
void Unk_006c8d40(char *name);
void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page);

void DebFreeInstantly(i32 *p);

static void CutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance, CUT_LOAD_LOCATOR_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_LOCATOR_INSTANCE *state = &instance->locators[i];
        CUT_LOAD_LOCATOR *locator;
        CUT_LOAD_LOCATOR_TYPE *type;
        state->frame = 0.0f;
        locator = &system->locators[i];
        type = &system->types[locator->type_index];
        if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
            CUT_SOUND_HANDLE_LIFECYCLE *sound = (CUT_SOUND_HANDLE_LIFECYCLE *)state->effect.sound;
            CUT_SOUND_OWNER_LIFECYCLE *owner;
            if (sound->active != 0 && (owner = sound->owner) != NULL) {
                CUT_SOUND_VOICE_LIFECYCLE *voice;
                if (sound->first_voice != 0) {
                    voice = owner->voices[sound->first_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->second_voice != 0) {
                    voice = owner->voices[sound->second_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->third_voice != 0) {
                    voice = owner->voices[sound->third_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
            }
        } else if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
            if ((locator->flags & CUTLOC_PERSISTENT) != 0 && state->effect.index > -1) {
                DebFreeInstantly(&state->effect.index);
            }
        } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
            if ((*(void (*(*))(i32)) & ReleaseLocatorVfxFn) != NULL) {
                (*(void (*(*))(i32)) & ReleaseLocatorVfxFn)(state->effect.index);
            }
            state->effect.index = -1;
            state->frame = 0.0f;
        }
    }
}

// Keeps the static above alive; its callers sit in other files.
void Unk_KeepCutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance, CUT_LOAD_LOCATOR_SYSTEM *system) {
    CutSceneEndLocatorsPC(instance, system);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/cutscene_include.cpp
void CalculateLocatorDirection(i32 direction, NUMTX *matrix, NUVEC *out) {
    switch (direction) {
        case 0:
        case 1:
            out->z = 0.0f;
            out->x = 0.0f;
            out->y = 1.0f;
            return;
        case 2:
            out->z = 0.0f;
            out->x = 0.0f;
            out->y = -1.0f;
            return;
        case 3:
            out->x = -1.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            break;
        case 4:
            out->x = 1.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            break;
        case 5:
            out->x = 0.0f;
            out->y = -1.0f;
            out->z = 0.0f;
            break;
        case 6:
            out->x = 0.0f;
            out->y = 1.0f;
            out->z = 0.0f;
            break;
        case 7:
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 1.0f;
            break;
        case 8:
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = -1.0f;
            break;
        default:
            return;
    }
    NuVecMtxRotate(out, out, matrix);
}

struct HgJointView {
    numtx_s bind_matrix;
    char pad40[0x10];
    u8 parent_index;
    char pad[0x60 - 0x51];
};

struct HgObjView {
    u8 pad00[0x174 - 0x0];
    HgJointView *joints; // 0x174
};

void NuMtxTransposeR(numtx_s *m, numtx_s *m0);

void CutGetJointOverrideMatrix(HgObjView *hierarchy, i32 index, NUMTX *matrix) {
    HgJointView *joint = &hierarchy->joints[index];
    *matrix = numtx_identity;
    for (;;) {
        if (joint->bind_matrix.m00 != 1.0f || joint->bind_matrix.m11 != 1.0f || joint->bind_matrix.m22 != 1.0f) {
            NuMtxMulVU0(matrix, &joint->bind_matrix, matrix);
        }
        if (joint->parent_index == 0xff) {
            break;
        }
        joint = &hierarchy->joints[joint->parent_index];
    }
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTransposeR(matrix, matrix);
}

void Unk_006c8d20(char *name);

typedef struct CutDebrisType { // only the fields used here
    u8 unknown_00[0x16];       // 0x00
    i16 frequency;             // 0x16
} CutDebrisType;
typedef struct debris_info_s DEBRIS_INFO;
extern debris_info_s **debtab;
extern f32 g_debrisSetterF32;
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position, NUVEC *orientation, NUVEC *momentum, i32 count, f32 scale);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void AddDebrisEffect(i32 *key, i32 effect, f32 x, f32 y, f32 z);
void FUN_0057dd70(i32 handle, f32 value);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisOrientationMtx(i32 handle, NUMTX *source);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material);
void DebFreeInstantly(i32 *handle);
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count, f32 time, NUMTX *emitter, NUMTX *particle, f32 scale);

STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta);

static void CutRigidFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CUT_LOAD_RIGID_SYSTEM *system;
    i32 i;
    if (scene->rigid_system != NULL) {
        system = (CUT_LOAD_RIGID_SYSTEM *)((u32)scene->rigid_system + string_delta);
        scene->rigid_system = system;
        system->rigids = system->rigids ? (CUT_LOAD_RIGID *)((u32)system->rigids + string_delta) : NULL;
        if (system->rigids != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_RIGID *rigid = &system->rigids[i];
                if (rigid->name != NULL) {
                    rigid->name = mode == 0 ? scene->strings + (u32)rigid->name - 1 : (char *)((u32)rigid->name + string_delta);
                }
                if (relocation_delta != 0) {
                    if (rigid->animation != NULL) {
                        rigid->animation =
                            (NUANIMDATA2_SKELETAL *)FUN_0072c390((struct AnimFixHdr0072c390 *)rigid->animation, relocation_delta, mode, 0);
                    }
                    rigid->state_animation = StateAnimFixPtrs(rigid->state_animation, relocation_delta);
                }
            }
        }
    }
}

struct RfHandle {
    void *scene;
    void *special;
    void *display_special;
};

struct RfRigid {
    char pad0[0x40];
    char *name;
    void *scene;
    void *special;
    char pad4c[8];
    i32 locator;
    u8 flags;
    u8 uses_locator;
    u8 locator_index;
    char pad5b;
};

struct RfSys {
    RfRigid *rigids;
    u16 count;
};

struct RfLocSys {
    char *locators;
};

struct RfScene {
    char pad0[0x14];
    RfSys *rigid_system;
    char pad18[4];
    RfLocSys *locator_system;
};

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused);
void Unk_006c8d40(char *name);

static void CutSceneRigidFixUp(RfScene *scene, void *gscene);

static void CutSceneRigidFixUpExtra(void *gscene, CUT_SCENE_LOAD *scene);

struct CutSysView {
    char *items;
    u16 count;
};

struct CutObjView {
    char pad0[0x14];
    CutSysView *sys;
};

// Stand-ins for 0x006c9030 and 0x006c8d40 (live elsewhere, a bare ret): let
// FUN_006cb1e0 keep values in caller-saved registers across the calls.
static void FUN_006c9030(...) {
}

static void FUN_006c8d40(...) {
}

void Unk_HookUser_006c9030(void *p) {
    FUN_006c9030(p);
    FUN_006c8d40(p);
}

static int FUN_006cb1e0(CutObjView *obj, int dir) {
    CutSysView *sys = obj->sys;
    int n = 0;
    for (int i = 0; i < sys->count; i++) {
        char *e = sys->items + i * 0x5c;
        if ((e[0x58] & 4) == 0) {
            int v = *(int *)(e + 0x40);
            if (dir >= 0) {
                FUN_006c9030(v);
            } else {
                FUN_006c8d40(v);
            }
            n++;
        }
    }
    return n;
}

int Unk_KeepFUN_006cb1e0(CutObjView *obj, int dir) {
    return FUN_006cb1e0(obj, dir);
}

// from saga-pc nu2api/cutscene_include.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <stdio.h>
#include <float.h>
struct AISYS;
typedef struct cut_load_character_system_sTcs CUT_LOAD_CHARACTER_SYSTEMTcs;
typedef struct cut_load_locator_type_sTcs CUT_LOAD_LOCATOR_TYPETcs;
typedef struct cut_load_trigger_system_sTcs CUT_LOAD_TRIGGER_SYSTEMTcs;
struct NUANIMDATA2_SKELETAL;
typedef struct state_anim_sTcs STATE_ANIMTcs;
struct numtx_sTcs;

typedef struct NUVEC4Tcs {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs;

struct NUGSCN_s;
struct NUVEC4Tcs;
struct nuhspecial_sTcs;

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

        NUVEC4Tcs rows[4];
    }; // 0x00
} NUMTXTcs;

typedef struct nuhspecial_sTcs nuhspecial_sTcs;

struct nuhspecial_sTcs {
    // size 0xc
    struct NUGSCN_s *scene;
    NUMTXTcs *special;                           // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

#pragma pack(push, 1)
#pragma pack(pop)
struct cut_load_character_animation_sTcs;
typedef struct cut_scene_load_sTcs CUT_SCENE_LOADTcs;
typedef struct cut_load_locator_sTcs CUT_LOAD_LOCATORTcs;
typedef struct cut_load_locator_system_sTcs CUT_LOAD_LOCATOR_SYSTEMTcs;
struct cut_load_rigid_sTcs;

typedef struct cut_load_locator_sTcs {
    // size 0x64
    NUMTXTcs matrix;
    NUVEC pivot;                            // 0x40
    f32 scale;                              // 0x4c
    struct NUANIMDATA2_SKELETAL *animation; // 0x50
    u8 pad54[0x4];
    u8 flags;      // 0x58
    u8 type_index; // 0x59
    u8 pad5a[0xa];
} CUT_LOAD_LOCATORTcs;

typedef struct cut_load_locator_system_sTcs {
    // size 0xc
    CUT_LOAD_LOCATORTcs *locators;
    CUT_LOAD_LOCATOR_TYPETcs *types; // 0x4
    u8 count;                        // 0x8
    u8 pad09[0x3];
} CUT_LOAD_LOCATOR_SYSTEMTcs;

typedef struct cut_load_rigid_sTcs {
    // size 0x5c
    NUMTXTcs matrix;
    char *name;                             // 0x40
    struct NUGSCN_s *scene;                 // 0x44
    void *special;                          // 0x48
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIMTcs *state_animation;         // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATORTcs *pointer;
    } locator; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 pad5b;
} CUT_LOAD_RIGIDTcs;

typedef struct cut_load_rigid_system_sTcs {
    CUT_LOAD_RIGIDTcs *rigids; // 0x0
    u16 count;                 // 0x4
    u8 pad06[0x2];
} CUT_LOAD_RIGID_SYSTEMTcs;

struct cut_scene_load_sTcs {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings; // 0xc
    u8 pad10[0x4];
    CUT_LOAD_RIGID_SYSTEMTcs *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMTcs *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMTcs *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMTcs *trigger_system; // 0x24
    i32 relocation_delta;                       // 0x28
    u8 pad2c[0x18];
    struct NUGSCN_s *scene; // 0x44
    u8 pad48[0x8];
    struct cut_load_character_animation_sTcs *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCNTcs;

typedef int (*NuSpecialFind_fn_98fbd0)(struct nugscn_s *, struct nuhspecial_s *, char *, int);
typedef i32 (*NuSpecialFind_fn)(NUGSCNTcs *scene, struct nuhspecial_sTcs *handle, char *name, i32 report_missing);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct nudisplay_special_s {
    u8 pad00[0xb4];
    char *name; // 0xb4
    u32 flags;  // 0xb8
    u8 padbc[0x14];
} NUDISPLAY_SPECIAL;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct cut_load_character_animation_sTcs {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATIONTcs;

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_sTcs *special);
extern "C" void CutSceneMissingObjectDiagnostic(char *format, ...);

// from lsw2 nu2api/gamelib/gcutscn.c
typedef struct nuanimcurve2_s NUANIMCURVE2;
typedef struct NUGCUTBBOX_s NUGCUTBBOX;
typedef struct NUGCUTCAMSYS_s NUGCUTCAMSYS;
typedef struct NUGCUTRIGIDSYS_s NUGCUTRIGIDSYS;
typedef struct NUGCUTTRIGGERSYS_s NUGCUTTRIGGERSYS;
typedef struct nugscn_sLsw2_98fa90 nugscn_sLsw2_98fa90;

typedef struct nuvec_sLsw2_98fa90 {
    float x;
    float y;
    float z;
} NUVECLsw2_98fa90;

typedef struct numtx_sLsw2_98fa90 {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTXLsw2_98fa90;

typedef void nurndrburst_fnLsw2_98fa90(RNDRSTREAM *rsLsw2_98fa90, NUMTXLsw2_98fa90 *mtxLsw2_98fa90, int outcode);

typedef struct nuanimdata2_s {
    float _endframe;
    i16 _nnodes;
    i16 ncurves;
    i16 nchunks;
    i16 pad;
    NUANIMCURVE2 *curves;
    char *curveflags;
    char *curvesetflags;
} NUANIMDATA2Lsw2_98fa90;

extern "C" NUANIMDATA2Lsw2_98fa90 *NuAnimData2FixPtrs(NUANIMDATA2Lsw2_98fa90 *animdata, int address_offset, int RelocateFlag);

typedef struct NUGCUTCHAR_sLsw2_98fa90 {
    NUMTXLsw2_98fa90 mtxLsw2_98fa90;
    char *name;
    NUANIMDATA2Lsw2_98fa90 *char_anim;
    NUANIMDATA2Lsw2_98fa90 *joint_anim;
    NUANIMDATA2Lsw2_98fa90 *face_anim;
    void *character;
    NUGCUTLOCATOR *locators;
    float animrate;
    unsigned char flags;
    unsigned char animix;
    unsigned char nlocators;
    unsigned char type;
    unsigned char first_locator;
    unsigned char blendframes;
    char ownerix;
    char startframe;
} NUGCUTCHARLsw2_98fa90;

typedef struct NUGCUTCHARSYS_s {
    NUGCUTCHARLsw2_98fa90 *chars;
    u16 nchars;
    char pad[2];
} NUGCUTCHARSYS;

typedef void NUGCUTLOC_UPDATEFNLsw2_98fa90(struct instNUGCUTSCENE_sLsw2_98fa90 *icutsceneLsw2_98fa90,
                                           NUGCUTLOCATORSYS *locatorsysLsw2_98fa90, instNUGCUTLOCATOR *ilocatorLsw2_98fa90,
                                           NUGCUTLOCATOR *locatorLsw2_98fa90, float current_frameLsw2_98fa90,
                                           NUMTXLsw2_98fa90 *wmLsw2_98fa90, int paused);

typedef struct NUGCUTCHAR_EXTRA_s {
    unsigned char CharId;
    unsigned char Pad1;
    unsigned char Pad2;
    unsigned char Pad3;
    int Unused1;
    int Unused2;
    int Unused3;
} NUGCUTCHAR_EXTRA;

typedef struct NUGCUTSCENE_sLsw2_98fa90 {
    int version;
    int address_offset;
    float nframes;
    char *name_table;
    NUGCUTCAMSYS *cameras;
    NUGCUTRIGIDSYS *rigids;
    NUGCUTCHARSYS *chars;
    NUGCUTLOCATORSYS *locators;
    NUGCUTBBOX *bbox;
    NUGCUTTRIGGERSYS *triggersys;
    int anim_address_offset;
    char *filename;
    unsigned char *streambuff[2];
    unsigned int is_streaming : 1;
    unsigned int doublebuff : 1;
    unsigned int hassfx : 1;
    unsigned int preload : 1;
    unsigned int bitpad : 28;
    unsigned int buffer_size;
    unsigned char nchunks;
    unsigned char pad;
    u16 NumFramesRemaining;
    struct nugscn_sLsw2_98fa90 *gscene;
    NUTRIGGERSYS *nutriggersys;
    int header_size;
    NUGCUTCHAR_EXTRA *chars_extra;
    i16 *FocusRemapTable;
    int FileSize;
    int Unused2;
    int Unused3;
    int Unused4;
    int Unused5;
    int Unused6;
} NUGCUTSCENELsw2_98fa90;

typedef void NUCUTSCENEFINISHEDCALLBACKFNLsw2_98fa90(struct instNUGCUTSCENE_sLsw2_98fa90 *icutsceneLsw2_98fa90);

typedef struct instNUGCUTSCENE_sLsw2_98fa90 {
    struct instNUGCUTSCENE_sLsw2_98fa90 *next;
    struct instNUGCUTSCENE_sLsw2_98fa90 *prev;
    char name[16];
    NUMTXLsw2_98fa90 mtxLsw2_98fa90;
    NUGCUTSCENELsw2_98fa90 *cutsceneLsw2_98fa90;
    NUGCUTSCENELsw2_98fa90 *Firstcutscene;
    NUVECLsw2_98fa90 centre;
    NUVECLsw2_98fa90 sboxmin;
    NUVECLsw2_98fa90 sboxmax;
    float maxdistsqr;
    int played_first_frame : 1;
    int is_playing : 1;
    int is_paused : 1;
    int looping : 1;
    int oscillate : 1;
    int dont_stop_at_start : 1;
    int autostart : 1;
    int has_mtx : 1;
    int checkbboxclip : 1;
    int checkmaxdist : 1;
    int is_visible : 1;
    int is_disabled : 1;
    int is_finished : 1;
    int repeat : 5;
    int inverted : 1;
    int synchro_counter : 8;
    int next_loaded : 1;
    int doublebuff : 1;
    int is_streaming : 1;
    int waitsoundstream : 1;
    int waitsoundtimer : 4;
    int can_quit : 1;
    int got_soundbox : 1;
    int wait_at_end : 1;
    int load_in_progress : 1;
    int disable_loading : 1;
    int lock_player : 1;
    int is_quitting : 1;
    int release_sound : 1;
    int camera_change : 1;
    float cframe;
    float eval_frame;
    float rate;
    instNUGCUTCAMSYS *icameras;
    struct instNUGCUTRIGIDSYS_s *irigids;
    struct instNUGCUTCHARSYS_s *ichars;
    struct instNUGCUTLOCATORSYS_s *ilocators;
    struct instNUGCUTTRIGGERSYS_s *itriggersys;
    struct instNUGCUTSCENE_sLsw2_98fa90 *next_to_play;
    NUCUTSCENEFINISHEDCALLBACKFNLsw2_98fa90 *endfn;
    char *next_file;
    VARIPTR streambuff[2];
    struct nugscn_sLsw2_98fa90 *gscene;
    struct instNUTRIGGERSYS_s *triggersys;
    char *SoundName;
    char *SoundNameR;
    i16 SoundPitch;
    i16 SoundFlags;
    i16 SoundStreamId;
    i16 SoundStreamIdR;
    i16 pads;
    char SoundStream;
    unsigned char chain_index;
    float gframe;
    float FrameTime;
    float alpha;
    VARIPTR load_buffer;
    int MemSize;
    struct instNUGCUTSCENE_sLsw2_98fa90 *next_preload;
} instNUGCUTSCENELsw2_98fa90;

typedef void NUCUTSCENECHARACTERRENDERLsw2_98fa90(instNUGCUTSCENELsw2_98fa90 *icutsceneLsw2_98fa90,
                                                  NUGCUTSCENELsw2_98fa90 *cutsceneLsw2_98fa90, instNUGCUTCHAR *icutcharLsw2_98fa90,
                                                  NUGCUTCHARLsw2_98fa90 *cutcharLsw2_98fa90, float current_frameLsw2_98fa90, int paused);

typedef void NUCUTSCENECHARACTEREVAL(instNUGCUTSCENELsw2_98fa90 *icutsceneLsw2_98fa90, NUGCUTSCENELsw2_98fa90 *cutsceneLsw2_98fa90,
                                     instNUGCUTCHAR *icutcharLsw2_98fa90, NUGCUTCHARLsw2_98fa90 *cutcharLsw2_98fa90,
                                     float current_frameLsw2_98fa90);

typedef void NUCUTSCENECHARACTERCREATEDATA(NUGCUTCHARLsw2_98fa90 *cutcharLsw2_98fa90, instNUGCUTCHAR *icutcharLsw2_98fa90, VARIPTR *buff);
typedef void NUCUTSCENECHARACTERDESTROYDATA(NUGCUTCHARLsw2_98fa90 *cutcharLsw2_98fa90, instNUGCUTCHAR *icutcharLsw2_98fa90);

typedef void NUCUTSCENESFXUPDATELsw2_98fa90(NUGCUTLOCATORSYS *locatorsysLsw2_98fa90, instNUGCUTLOCATOR *ilocatorLsw2_98fa90,
                                            NUGCUTLOCATOR *locatorLsw2_98fa90, float current_frameLsw2_98fa90,
                                            NUMTXLsw2_98fa90 *wmLsw2_98fa90, int paused);

extern "C" void NuGCutCharSysFixPtrs(NUGCUTSCENELsw2_98fa90 *cutsceneLsw2_98fa90, int address_offset, int anim_address_offset,
                                     int RelocateFlag) {
    NUGCUTCHARSYS *charsys;
    NUGCUTCHARLsw2_98fa90 *cutcharLsw2_98fa90;
    int i;

    if (cutsceneLsw2_98fa90->chars != NULL) {
        cutsceneLsw2_98fa90->chars = (NUGCUTCHARSYS *)((int)cutsceneLsw2_98fa90->chars + address_offset);
        if ((cutsceneLsw2_98fa90->version & 0xff) >= 4) {
            cutsceneLsw2_98fa90->chars_extra = cutsceneLsw2_98fa90->chars_extra != NULL
                                                   ? (NUGCUTCHAR_EXTRA *)((int)cutsceneLsw2_98fa90->chars_extra + address_offset)
                                                   : NULL;
        }
        charsys = cutsceneLsw2_98fa90->chars;
        charsys->chars = charsys->chars != NULL ? (NUGCUTCHARLsw2_98fa90 *)((int)charsys->chars + address_offset) : NULL;
        if (charsys->chars != NULL) {
            for (i = 0; i < charsys->nchars; i++) {
                cutcharLsw2_98fa90 = &charsys->chars[i];
                if (cutcharLsw2_98fa90->name != NULL) {
                    if (RelocateFlag == 0) {
                        cutcharLsw2_98fa90->name = cutsceneLsw2_98fa90->name_table + (int)cutcharLsw2_98fa90->name - 1;
                    } else {
                        cutcharLsw2_98fa90->name += address_offset;
                    }
                }
                if (anim_address_offset != 0) {
                    if (cutcharLsw2_98fa90->char_anim != NULL) {
                        cutcharLsw2_98fa90->char_anim =
                            NuAnimData2FixPtrs(cutcharLsw2_98fa90->char_anim, anim_address_offset, RelocateFlag);
                    }
                    if (cutcharLsw2_98fa90->joint_anim != NULL) {
                        cutcharLsw2_98fa90->joint_anim =
                            NuAnimData2FixPtrs(cutcharLsw2_98fa90->joint_anim, anim_address_offset, RelocateFlag);
                    }
                    if (cutcharLsw2_98fa90->face_anim != NULL) {
                        cutcharLsw2_98fa90->face_anim =
                            NuAnimData2FixPtrs(cutcharLsw2_98fa90->face_anim, anim_address_offset, RelocateFlag);
                    }
                }
            }
        }
    }
}

extern "C" void CutSceneRigidFixUp(CUT_SCENE_LOADTcs *scene, NUGSCNTcs *gscene) {
    CUT_LOAD_RIGID_SYSTEMTcs *system = scene->rigid_system;
    CUT_LOAD_LOCATOR_SYSTEMTcs *locators = scene->locator_system;
    nuhspecial_sTcs handle;
    i32 i;
    if (gscene != NULL) {
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_RIGIDTcs *rigid = &system->rigids[i];
            if (((NuSpecialFind_fn)((NuSpecialFind_fn_98fbd0)NuSpecialFind))(gscene, &handle, rigid->name, 1) != 0) {
                rigid->flags |= CUTRIGID_FOUND;
                rigid->scene = handle.scene;
                if (handle.display_special != NULL) {
                    rigid->special = handle.display_special;
                } else {
                    rigid->special = handle.special;
                }
            } else {
                CutSceneMissingObjectDiagnostic(rigid->name);
            }
            if (rigid->uses_locator != 0 && rigid->locator.index < 255) {
                rigid->locator_index = (u8)rigid->locator.index;
                rigid->locator.pointer = &locators->locators[rigid->locator.index];
            } else {
                rigid->locator_index = 255;
            }
        }
    }
}

// from saga-pc nu2api/cutscene_include.cpp
struct AISYS;
typedef struct cut_load_character_system_sTcs_98fc80 CUT_LOAD_CHARACTER_SYSTEMTcs_98fc80;
typedef struct cut_load_locator_sTcs_98fc80 CUT_LOAD_LOCATORTcs_98fc80;
typedef struct cut_load_locator_system_sTcs_98fc80 CUT_LOAD_LOCATOR_SYSTEMTcs_98fc80;
typedef struct cut_load_trigger_system_sTcs_98fc80 CUT_LOAD_TRIGGER_SYSTEMTcs_98fc80;
struct NUANIMDATA2_SKELETAL;
typedef struct state_anim_sTcs_98fc80 STATE_ANIMTcs_98fc80;
struct numtx_sTcs_98fc80;

typedef struct NUVEC4Tcs_98fc80 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs_98fc80;

struct NUGSCN_sTcs_98fc80;
struct NUVEC4Tcs_98fc80;
struct nuhspecial_sTcs_98fc80;

typedef struct numtx_sTcs_98fc80 { // size 0x40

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

        NUVEC4Tcs_98fc80 rows[4];
    }; // 0x00
} NUMTXTcs_98fc80;

typedef struct nuhspecial_sTcs_98fc80 nuhspecial_sTcs_98fc80;

struct nuhspecial_sTcs_98fc80 {
    // size 0xc
    struct NUGSCN_sTcs_98fc80 *scene;
    NUMTXTcs_98fc80 *special;                    // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

#pragma pack(push, 1)
#pragma pack(pop)
struct cut_load_character_animation_sTcs_98fc80;
typedef struct cut_scene_load_sTcs_98fc80 CUT_SCENE_LOADTcs_98fc80;
struct cut_load_rigid_sTcs_98fc80;

typedef struct cut_load_rigid_sTcs_98fc80 {
    // size 0x5c
    NUMTXTcs_98fc80 matrix;
    char *name;                             // 0x40
    struct NUGSCN_sTcs_98fc80 *scene;       // 0x44
    void *special;                          // 0x48
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIMTcs_98fc80 *state_animation;  // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATORTcs_98fc80 *pointer;
    } locator; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 pad5b;
} CUT_LOAD_RIGIDTcs_98fc80;

typedef struct cut_load_rigid_system_sTcs_98fc80 {
    CUT_LOAD_RIGIDTcs_98fc80 *rigids; // 0x0
    u16 count;                        // 0x4
    u8 pad06[0x2];
} CUT_LOAD_RIGID_SYSTEMTcs_98fc80;

struct cut_scene_load_sTcs_98fc80 {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings; // 0xc
    u8 pad10[0x4];
    CUT_LOAD_RIGID_SYSTEMTcs_98fc80 *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMTcs_98fc80 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMTcs_98fc80 *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMTcs_98fc80 *trigger_system; // 0x24
    i32 relocation_delta;                              // 0x28
    u8 pad2c[0x18];
    struct NUGSCN_sTcs_98fc80 *scene; // 0x44
    u8 pad48[0x8];
    struct cut_load_character_animation_sTcs_98fc80 *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct NUGSCN_sTcs_98fc80 {
    u8 pad00[0x20c];
} NUGSCNTcs_98fc80;

typedef i32 (*NuSpecialFind_fn_98fc80)(NUGSCNTcs_98fc80 *scene, struct nuhspecial_sTcs_98fc80 *handle, char *name, i32 report_missing);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct cut_load_character_animation_sTcs_98fc80 {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATIONTcs_98fc80;

typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_98fc80(AISYS *systemTcs_98fc80, struct nuhspecial_sTcs_98fc80 *special);

extern "C" void CutSceneRigidFixUpExtra(CUT_SCENE_LOADTcs_98fc80 *scene, NUGSCNTcs_98fc80 *gscene) {
    CUT_LOAD_RIGID_SYSTEMTcs_98fc80 *systemTcs_98fc80 = scene->rigid_system;
    nuhspecial_sTcs_98fc80 handle;
    i32 i;
    if (gscene != NULL) {
        for (i = 0; i < systemTcs_98fc80->count; ++i) {
            CUT_LOAD_RIGIDTcs_98fc80 *rigid = &systemTcs_98fc80->rigids[i];
            if ((rigid->flags & CUTRIGID_FOUND) == 0) {
                if (((NuSpecialFind_fn_98fc80)NuSpecialFind)(gscene, &handle, rigid->name, 1) != 0) {
                    rigid->flags |= CUTRIGID_FOUND;
                    rigid->scene = handle.scene;
                    if (handle.display_special != NULL) {
                        rigid->special = handle.display_special;
                    } else {
                        rigid->special = handle.special;
                    }
                } else {
                    CutSceneMissingObjectDiagnostic(rigid->name);
                }
            }
        }
    }
}

void NuGCutRigidForceInstanced(CUT_SCENE_LOAD *scene) {
    CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
    if (system != NULL) {
        for (i32 i = 0; i < system->count; i++) {
            CUT_LOAD_RIGID *rigid = &system->rigids[i];
            rigid->flags |= CUTRIGID_INSTANCED;
        }
    }
}

struct CutRigAni3Ref {
    char pad0[0x30];
    nuvec_s translation;
    char pad1[0x10];
    CutLocAni3View *animation;
};

// Stand-in for 0x006c8d20 (lives elsewhere, a bare ret).
static void FUN_006c8d20(...) {
}

void Unk_HookUser_006c8d20(void *p) {
    FUN_006c8d20(p);
}

void PCCutRigidAni3(CutRigAni3Ref *rigid, f32 frame, numtx_s *matrix) {
    f32 *values = NuAnimCurveExtractAllNodeCurves_3(rigid->animation, 0, frame, 0, 0);
    u32 flags = rigid->animation->node_flags[0];
    nuvec_s translation;
    nuvec_s scale;
    nuvec_s rotation;
    if (flags & 1) {
        CutAngVec3 angle;
        rotation.x = values[3];
        rotation.y = values[4];
        rotation.z = values[5];
        angle.x = (i32)(rotation.x * (f64)10430.378f);
        angle.y = (i32)(rotation.y * (f64)10430.378f);
        angle.z = (i32)(rotation.z * (f64)10430.378f);
        NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
        NuMtxSetIdentity(matrix);
    }
    if (flags & 8) {
        scale.x = values[6];
        scale.y = values[7];
        scale.z = values[8];
        NuMtxPreScale(matrix, &scale);
    }
    translation.x = values[0];
    translation.y = values[1];
    translation.z = values[2];
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, &rigid->translation);
}

void NuGCutRigidCalcMtx(CUT_LOAD_RIGID *rigid, f32 frame, NUMTX *matrix);

extern "C" void NuSpecialSetVisibility(void *special, i32 visible);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);

i32 instNuGCutSceneHasInstancedRigids(INSTNUGCUTSCENE *instance) {
    CUT_LOAD_RIGID_SYSTEM *system = instance->scene->rigid_system;
    i32 count = system->count;
    i32 i;
    for (i = 0; i < count; ++i) {
        if ((system->rigids[i].flags & CUTRIGID_FOUND) != 0 && (system->rigids[i].flags & CUTRIGID_INSTANCED) != 0) {
            return 1;
        }
    }
    return 0;
}

static void CutCharacterFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CUT_LOAD_CHARACTER_SYSTEM *system;
    i32 i;
    if (scene->character_system != NULL) {
        system = (CUT_LOAD_CHARACTER_SYSTEM *)((u32)scene->character_system + string_delta);
        scene->character_system = system;
        system->characters = system->characters ? (CUT_LOAD_CHARACTER *)((u32)system->characters + string_delta) : NULL;
        if (system->characters != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_CHARACTER *character = &system->characters[i];
                if (character->name != NULL) {
                    if (mode == 0) {
                        character->name = scene->strings + (u32)character->name - 1;
                    } else {
                        character->name = (char *)((u32)character->name + string_delta);
                    }
                }
                if (relocation_delta != 0) {
                    if (character->animation != NULL) {
                        character->animation = (NUANIMDATA2_SKELETAL *)FUN_0072c390((struct AnimFixHdr0072c390 *)character->animation,
                                                                                    relocation_delta, mode, 0);
                    }
                    if (character->face_animation != NULL) {
                        character->face_animation =
                            (ANI3_HEADER *)FUN_0072c390((struct AnimFixHdr0072c390 *)character->face_animation, relocation_delta, mode, 0);
                    }
                    if (character->extra_animation != NULL) {
                        character->extra_animation =
                            (NUANIMDATA2 *)FUN_0072c390((struct AnimFixHdr0072c390 *)character->extra_animation, relocation_delta, mode, 0);
                    }
                }
            }
        }
        if ((scene->version & 0xff) >= 4) {
            scene->character_animations =
                scene->character_animations ? (CUT_LOAD_CHARACTER_ANIMATION *)((u32)scene->character_animations + string_delta) : NULL;
            if (system->characters != NULL && scene->character_animations != NULL) {
                for (i = 0; i < system->count; ++i) {
                    if (scene->character_animations[i].animation != NULL) {
                        scene->character_animations[i].animation = (CutLocAnim *)FUN_0072c390(
                            (struct AnimFixHdr0072c390 *)scene->character_animations[i].animation, relocation_delta, mode, 0);
                    }
                }
            }
        }
    }
}

struct CutCamView {
    char pad0[9];
    signed char camera_index;
};

struct CutCharSys {
    char *characters;
    u16 count;
};

struct CutScnView {
    char pad0[0x18];
    CutCharSys *character_system;
};

struct CutCharInstSys {
    char *characters;
};

struct InstCutView {
    char pad0[0x58];
    CutScnView *scene;
    char pad1[0x88 - 0x5c];
    u32 flags_88;
    char pad2[0x9c - 0x8c];
    CutCamView *camera_instance;
    char pad3[0xa4 - 0xa0];
    CutCharInstSys *character_instance;
};

struct EndCharSource {
    char pad0[0x5c];
    u8 flags;
    char pad1[0x64 - 0x5d];
};

struct EndCharState {
    void *model;
    char pad[0x20 - 4];
};

struct EndCharSys {
    EndCharSource *characters;
    u16 count;
};

struct EndCharScene {
    char pad0[0x18];
    EndCharSys *character_system;
};

struct EndCharInstSys {
    EndCharState *characters;
};

struct EndCharInstance {
    u8 pad00[0x58 - 0x0];
    EndCharScene *scene; // 0x58
    u8 pad5c[0xb0 - 0x5c];
    EndCharInstSys *character_instance; // 0xb0
};

typedef void (*EndCharEvalFn)(void *, void *, void *, void *, f32);
extern int nu_current_thread_id;

GCutsceneItemCallback g_cutsceneCallback_ad758c;

typedef void (*CutCharacterCreateFn)(CUT_LOAD_CHARACTER *, CUT_LOAD_CHARACTER_INSTANCE *, VARIPTR *);

// from lb1 gameapi/cutscene/gcutscn.cpp
#include <float.h>
typedef struct cut_load_character_instance_system_sLb1 CUT_LOAD_CHARACTER_INSTANCE_SYSTEMLb1;
typedef struct cut_load_character_system_sLb1 CUT_LOAD_CHARACTER_SYSTEMLb1;
typedef struct cut_load_locator_sLb1 CUT_LOAD_LOCATORLb1;
typedef struct cut_load_locator_system_sLb1 CUT_LOAD_LOCATOR_SYSTEMLb1;
typedef struct cut_load_trigger_instance_sLb1 CUT_LOAD_TRIGGER_INSTANCELb1;
typedef struct cut_load_trigger_system_sLb1 CUT_LOAD_TRIGGER_SYSTEMLb1;
struct GCutscene;
struct NUANIMDATA2_SKELETAL;
struct NUDISPLAYSPECIAL;
typedef struct state_anim_sLb1 STATE_ANIMLb1;
struct nuinstanim_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct numtx_s;

typedef struct nugscn_sLb1 {
    u8 pad00[0x1d4];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCNLb1;

struct nugscn_sLb1;
struct nuspecial_sLb1;

struct nuhspecial_sLb1 {
    struct nugscn_sLb1 *scene;                // 0x0
    struct nuspecial_sLb1 *special;           // 0x4
    struct NUDISPLAYSPECIAL *display_special; // 0x8
};

struct nuinstance_sLb1 {
    u8 pad00[0x44];

    union {
        unsigned int flags; // 0x44, bit 0 = visible

        struct {
            unsigned int visible : 1;            // bit 0
            unsigned int on_screen : 1;          // bit 1
            unsigned int bit2 : 1;               // bit 2
            unsigned int no_visibility_test : 1; // bit 3
        };
    };
    struct nuinstanim_s *animation; // 0x48
    u8 pad4c[0x4];
};

struct nuspecial_sLb1 {
    u8 pad00[0x40];
    struct nuinstance_sLb1 *instance; // 0x40
    char *name;                       // 0x44
    unsigned int flags;               // 0x48
    u8 pad4c[0x4];
};

struct nuvec_sLb1;

void NuVecMtxTransform(struct nuvec_sLb1 *out, struct nuvec_sLb1 *v, struct numtx_s *m);

void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuVecMtxTransform(NUVECLb1 *out, NUVECLb1 *v, NUMTX *m);
typedef struct nuvec_sLb1 NUVECLb1;
typedef struct nugscn_sLb1 NUGSCNLb1;
typedef struct cut_scene_load_sLb1 CUT_SCENE_LOADLb1;
struct nuhspecial_sLb1;

typedef struct cut_load_rigid_instance_sLb1 {
    // size 0x10
    nuhspecial_sLb1 special;
    u8 state_index; // 0xc
    u8 visible;     // 0xd
    u8 pad0e[0x6];
} CUT_LOAD_RIGID_INSTANCELb1;

typedef struct cut_load_rigid_instance_system_sLb1 {
    CUT_LOAD_RIGID_INSTANCELb1 *rigids;
} CUT_LOAD_RIGID_INSTANCE_SYSTEMLb1;

typedef struct instnugcutscene_sLb1 {
    u8 pad00[0x8];
    char name[16];            // 0x8
    NUMTX matrix;             // 0x18
    CUT_SCENE_LOADLb1 *scene; // 0x58
    u8 pad5c[0x2c];

    union { // size 0x4
        u32 flags_88;

        struct {                          // size 0x4
            u32 flags_88_bits_0_1 : 2;    // 0x88:0
            u32 paused : 1;               // 0x88:2
            u32 flags_88_bits_3_12 : 10;  // 0x88:3
            i32 repeat_count : 5;         // 0x88:13
            u32 flags_88_bit_18 : 1;      // 0x88:18
            u32 synchro : 8;              // 0x88:19
            u32 flags_88_bit_27 : 1;      // 0x88:27
            i32 active_stream_buffer : 1; // 0x88:28
            u32 flags_88_bit_29 : 1;      // 0x88:29
        };
    }; // 0x88

    u8 pad8c[0x20];
    CUT_LOAD_RIGID_INSTANCE_SYSTEMLb1 *rigid_instance;         // 0xa0
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEMLb1 *character_instance; // 0xa4
    u8 pada8[0x4];
    CUT_LOAD_TRIGGER_INSTANCELb1 *trigger_instance; // 0xac
    u8 padb0[0x34];
    u32 allocation_size; // 0xf0
    u8 padf4[0x4];
} INSTNUGCUTSCENELb1;

typedef struct cut_load_rigid_sLb1 {
    u8 pad00[0x8];
    // size 0x5c
    NUMTX matrix;
    char *name;                             // 0x48
    struct nugscn_sLb1 *scene;              // 0x4c
    void *special;                          // 0x50
    struct NUANIMDATA2_SKELETAL *animation; // 0x54
    STATE_ANIMLb1 *state_animation;         // 0x58

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATORLb1 *pointer;
    } locator; // 0x54

    u8 flags;         // 0x60
    u8 uses_locator;  // 0x61
    u8 locator_index; // 0x62
    u8 pad63;
} CUT_LOAD_RIGIDLb1;

typedef struct cut_load_rigid_system_sLb1 {
    CUT_LOAD_RIGIDLb1 *rigids; // 0x0
    u16 count;                 // 0x4
    u8 pad06[0x2];
} CUT_LOAD_RIGID_SYSTEMLb1;

struct cut_scene_load_sLb1 {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings; // 0xc
    u8 pad10[0x4];
    CUT_LOAD_RIGID_SYSTEMLb1 *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMLb1 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMLb1 *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMLb1 *trigger_system; // 0x24
    i32 relocation_delta;                       // 0x28
    u8 pad2c[0xc];
    u32 flags; // 0x38
    u8 pad3c[0x8];
    struct nugscn_sLb1 *scene; // 0x44
    u8 pad48[0x8];
    struct cut_load_character_animation_sLb1 *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct cut_load_character_animation_sLb1 {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATIONLb1;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuMtxCopyInline(f32 *dst, f32 *src);
struct instnugcutscene_sLb1;
struct cut_load_character_animation_sLb1;
void NuGCutRigidCalcMtx(CUT_LOAD_RIGIDLb1 *rigid, f32 frame, NUMTX *matrix);

// from saga-pc nu2api/cutscene_include.cpp
struct AISYS;
typedef struct cut_load_locator_sTcs_9903e0 CUT_LOAD_LOCATORTcs_9903e0;
struct NUANIMDATA2_SKELETAL;
typedef struct state_anim_sTcs_9903e0 STATE_ANIMTcs_9903e0;
struct numtx_sTcs_9903e0;

typedef struct NUVEC4Tcs_9903e0 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs_9903e0;

struct NUGSCN_sTcs_9903e0;
struct NUVEC4Tcs_9903e0;
struct nuhspecial_sTcs_9903e0;

typedef struct numtx_sTcs_9903e0 { // size 0x40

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

        NUVEC4Tcs_9903e0 rows[4];
    }; // 0x00
} NUMTXTcs_9903e0;

typedef struct nuhspecial_sTcs_9903e0 nuhspecial_sTcs_9903e0;

struct nuhspecial_sTcs_9903e0 {
    // size 0xc
    struct NUGSCN_sTcs_9903e0 *scene;
    NUMTXTcs_9903e0 *special;                    // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

#pragma pack(push, 1)
#pragma pack(pop)
struct cut_load_rigid_sTcs_9903e0;

typedef struct cut_load_rigid_sTcs_9903e0 {
    // size 0x5c
    NUMTXTcs_9903e0 matrix;
    char *name;                             // 0x40
    struct NUGSCN_sTcs_9903e0 *scene;       // 0x44
    void *special;                          // 0x48
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIMTcs_9903e0 *state_animation;  // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATORTcs_9903e0 *pointer;
    } locator; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 pad5b;
} CUT_LOAD_RIGIDTcs_9903e0;

typedef struct cut_load_rigid_system_sTcs_9903e0 {
    CUT_LOAD_RIGIDTcs_9903e0 *rigids; // 0x0
    u16 count;                        // 0x4
    u8 pad06[0x2];
} CUT_LOAD_RIGID_SYSTEMTcs_9903e0;

typedef struct cut_load_rigid_instance_sTcs_9903e0 {
    // size 0x10
    nuhspecial_sTcs_9903e0 special;
    u8 state_index; // 0xc
    u8 visible;     // 0xd
    u8 pad0e[0x2];
} CUT_LOAD_RIGID_INSTANCETcs_9903e0;

typedef struct cut_load_rigid_instance_system_sTcs_9903e0 {
    CUT_LOAD_RIGID_INSTANCETcs_9903e0 *rigids;
} CUT_LOAD_RIGID_INSTANCE_SYSTEMTcs_9903e0;

typedef struct NUGSCN_sTcs_9903e0 {
    u8 pad00[0x20c];
} NUGSCNTcs_9903e0;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef void (*NuSpecialSetDrawMtx_fn_9903e0)(nuhspecial_sTcs_9903e0 *special, NUMTXTcs_9903e0 *matrix);
#pragma pack(push, 1)
#pragma pack(pop)
typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_9903e0(AISYS *systemTcs_9903e0, struct nuhspecial_sTcs_9903e0 *special);
typedef void (*NuSpecialSetVisibility_fn_9903e0)(nuhspecial_sTcs_9903e0 *, i32);

extern "C" void CutSceneRigidSysReset(CUT_LOAD_RIGID_INSTANCE_SYSTEMTcs_9903e0 *states, CUT_LOAD_RIGID_SYSTEMTcs_9903e0 *systemTcs_9903e0) {
    u32 i;
    for (i = 0; i < systemTcs_9903e0->count; ++i) {
        CUT_LOAD_RIGIDTcs_9903e0 *rigid = &systemTcs_9903e0->rigids[i];
        CUT_LOAD_RIGID_INSTANCETcs_9903e0 *state = &states->rigids[i];
        state->state_index = 0;
        if ((rigid->flags & CUTRIGID_FOUND) != 0) {
            if ((rigid->flags & CUTRIGID_INSTANCED) != 0) {
                state->visible = rigid->flags & CUTRIGID_VISIBLE;
            } else {
                if ((rigid->flags & CUTRIGID_VISIBLE) != 0) {
                    ((NuSpecialSetVisibility_fn_9903e0)NuSpecialSetVisibility)(&state->special, 1);
                } else {
                    ((NuSpecialSetVisibility_fn_9903e0)NuSpecialSetVisibility)(&state->special, 0);
                }
                ((NuSpecialSetDrawMtx_fn_9903e0)NuSpecialSetDrawMtx)(&state->special, &rigid->matrix);
            }
        }
    }
}

i32 instNuGCutGetNextRigidInfo(INSTNUGCUTSCENELb1 *instance, f32 frame, i32 index, NUMTX *matrix, nuhspecial_sLb1 *special) {
    CUT_LOAD_RIGID_SYSTEMLb1 *system = instance->scene->rigid_system;
    CUT_LOAD_RIGIDLb1 *rigid;
    CUT_LOAD_RIGID_INSTANCELb1 *object;
    if (system == NULL) {
        return 0;
    }
    if (index >= system->count) {
        return 0;
    }
    rigid = &system->rigids[index];
    object = &instance->rigid_instance->rigids[index];
    if ((rigid->flags & (CUTRIGID_INSTANCED | CUTRIGID_FOUND)) != 0) {
        NuGCutRigidCalcMtx(rigid, frame, matrix);
        if ((instance->flags_88 & 0x80) != 0) {
            NuMtxMul(matrix, matrix, &instance->matrix);
        }
        *special = object->special;
    }
    return index + 1;
}

void NuGCutRigidCalcMtx(struct cut_load_rigid_sLb1 *rigid, f32 frame, NUMTX *matrix);

void __fastcall Unk_00990650(void *cs) {
    if (g_cutsceneCallback_ad759c != 0) {
        g_cutsceneCallback_ad759c(cs);
    }
}

void __fastcall Unk_00990660(void *cs) {
    if (g_cutsceneCallback_ad75a0 != 0) {
        g_cutsceneCallback_ad75a0(cs);
    }
}

struct CutDestroyChar_s {
    char pad0[0x5c];
    u32 flags;
};

struct CutDestroySys_s {
    char *characters;
    u16 count;
};

struct CutDestroyScene_s {
    char pad0[0x18];
    CutDestroySys_s *character_system;
};

struct CutDestroyInst_s {
    char pad0[0x58];
    CutDestroyScene_s *scene;
    char pad5c[0xa4 - 0x5c];
    char **character_instance;
};

static void GCutsceneFireItemCallback2(GCutscene *cs, float t, void *user) {
    GCutscene *c = cs;
    void *u = user;
    if (g_cutsceneCallback_ad758c) {
        GCutsceneSeq *seq = c->data->seq18;
        for (int i = 0; i < seq->count; i++) {
            g_cutsceneCallback_ad758c(i, c, t, u);
        }
    }
}

// Original hoists the ebx/ebp arg loads above the g_cb test; every shape
// tried sinks them below it. Static twin with cs in ebx: 0x009906e0 (its
// callers past 0x006d1000 prove gcutscn.cpp extends at least that far).
static void GCutsceneFireItemCallback(GCutscene *cs, float t, void *user) {
    if (g_cutsceneCallback_ad7590) {
        GCutsceneSeq *seq = cs->data->seq18;
        for (int i = 0; i < seq->count; i++) {
            g_cutsceneCallback_ad7590(i, cs, t, user);
        }
    }
}

// from lsw2 nu2api/gamelib/gcutscn.c
typedef struct nuanimdata2_sLsw2_990670 NUANIMDATA2Lsw2_990670;
typedef struct NUGCUTCHAR_EXTRA_sLsw2_990670 NUGCUTCHAR_EXTRALsw2_990670;
typedef struct nudisplaylist_sLsw2_990670 NUDISPLAYLIST;
typedef struct nujointdata_s NUJOINTDATA;
typedef struct nulayerdata_s NULAYERDATA;
typedef struct numtlgeomref_s NUMTLGEOMREF;
typedef struct nupointofinterest_s NUPOINTOFINTEREST;
typedef struct nurndritem_s NURNDRITEM;
typedef struct nutexanimenv_s NUTEXANIMENV;
typedef struct nugscn_sLsw2_990670 nugscn_sLsw2_990670;

typedef struct nuvec_sLsw2_990670 {
    float x;
    float y;
    float z;
} NUVECLsw2_990670;

typedef struct numtx_sLsw2_990670 {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTXLsw2_990670;

typedef struct numtl_s NUMTLLsw2_990670;

typedef struct nucolour3_s {
    float r;
    float g;
    float b;
} NUCOLOUR3;

typedef struct numtlattrib_s {
    unsigned int alpha : 4;
    unsigned int filter : 2;
    unsigned int fx : 2;
    unsigned int utc : 2;
    unsigned int vtc : 2;
    unsigned int cull : 2;
    unsigned int zmode : 2;
    unsigned int lighting : 2;
    unsigned int colour : 1;
    unsigned int fill : 1;
    unsigned int atst : 3;
    unsigned int aref : 8;
    unsigned int afail : 2;
    unsigned int uvmode : 1;
    unsigned int ot : 1;
    unsigned int shade : 1;
    unsigned int date : 1;
    unsigned int datm : 1;
    unsigned int trackskin : 1;
    unsigned int only2d : 1;
    unsigned int fastblend : 1;
    unsigned int sortpri : 1;
    unsigned int stencil_shadows : 2;
    unsigned int sticky : 1;
    unsigned int mtl_layers : 8;
    unsigned int unknown_54 : 1;
    unsigned int pad : 9;
} NUMTLATTRIB;

struct numtl_s {
    i16 used : 1;
    i16 fromblock : 1;
    i16 intalloc : 1;
    i16 zupd : 1;
    i16 renderplane : 8;
    i16 pad : 4;
    i16 unknown_02;
    NURNDRITEM *rsLsw2_990670;
    NUMTLGEOMREF *unknown_08;
    NUMTLGEOMREF *unknown_0c;
    NUMTLGEOMREF *unknown_10; /* a list of them */
    int unknown_14[(0x24 - 0x14) / 4];
    unsigned char unknown_24; /* copied to render items (NuMtlAddRndrItemEx) */
    unsigned char unknown_25;
    i16 unknown_26;
    struct numtl_s *snext;
    struct numtl_s *slast;
    struct numtl_s *next; /* the next pass of a multi-pass material */
    int unknown_34[2];
    NUDISPLAYLIST *dlist_mtl; /* the material's list in a dynamic scene */
    NUMTLATTRIB attrib;
    NUCOLOUR3 ambient;
    NUCOLOUR3 diffuse;
    float power;

    union {
        int unknown_64;
        float unknown_64f;
    };

    float unknown_68; /* scaled for "misc/things.nup" (NuGScnLoadFix) */
    float unknown_6c;
    void **anim_textures;
    float alpha;
    i16 tid;
    i16 sort_pri;
    i16 K;
    unsigned char L;
    unsigned char uanmmode;
    unsigned char vanmmode;
    unsigned char unknown_81[3];
    float du;
    float dv;
    float su;
    float sv;
    int unknown_94[(0x9c - 0x94) / 4];
    char context;
    unsigned char fxid;       /* the shader effect: 0x81 and 0x85 are specular */
    unsigned char special_id; /* index into nurndr_forced_mtl_table */
    unsigned char unknown_9f;
    unsigned int fb_mask;
    int unknown_a4[(0xac - 0xa4) / 4];
    float uoffset;
    float voffset;
};

typedef struct nuhgobj_s NUHGOBJ;
typedef void nurndrburst_fnLsw2_990670(RNDRSTREAM *rsLsw2_990670, NUMTXLsw2_990670 *mtxLsw2_990670, int outcode);

struct nuhgobj_s {
    i16 *tids;
    int numtid;
    struct numtl_s **mtls;
    int nummtl;
    int loadtype;
    NUJOINTDATA *joints;
    NUMTXLsw2_990670 *T;
    NUMTXLsw2_990670 *INV_WT;
    unsigned char *joint_ixs;
    NULAYERDATA *layers;
    NUPOINTOFINTEREST *points_of_interest;
    unsigned char *poi_ixs;
    char *string_table;
    int string_table_size;
    float tbrdist;
    void *shadow_data;
    float sphere_radius;
    float sphere_yoff;
    NUVECLsw2_990670 min;
    NUVECLsw2_990670 max;
    float cylinder_yoff;
    float cylinder_height;
    float cylinder_radius;
    void *collision_data;
    int numtexanims;
    struct nutexanim_s *texanims;
    i16 *texanim_tids;
    unsigned char num_joints;
    unsigned char num_joint_ixs;
    unsigned char num_layers;
    unsigned char num_points_of_interest;
    unsigned char num_poi_ixs;
    unsigned char shadowoff;
    void *display_scene;
    void *specials;
    VARIPTR data_start;
    VARIPTR data_end;
    int nshadow_data;
    void *ps;
    void **d3d_textures;    /* 0x9c: released with the object */
    void **vertex_buffers;  /* 0xa0 */
    void *index_buffer;     /* 0xa4 */
    int num_vertex_buffers; /* 0xa8 */
    int num_d3d_textures;   /* 0xac */
    int nshadow_data_pc;
    void *display_scene_pc; /* 0xb4 */
};

typedef struct NUGCUTCHAR_sLsw2_990670 {
    NUMTXLsw2_990670 mtxLsw2_990670;
    char *name;
    NUANIMDATA2Lsw2_990670 *char_anim;
    NUANIMDATA2Lsw2_990670 *joint_anim;
    NUANIMDATA2Lsw2_990670 *face_anim;
    void *character;
    NUGCUTLOCATOR *locators;
    float animrate;
    unsigned char flags;
    unsigned char animix;
    unsigned char nlocators;
    unsigned char type;
    unsigned char first_locator;
    unsigned char blendframes;
    char ownerix;
    char startframe;
} NUGCUTCHARLsw2_990670;

typedef struct NUGCUTCHARSYS_sLsw2_990670 {
    NUGCUTCHARLsw2_990670 *chars;
    u16 nchars;
    char pad[2];
} NUGCUTCHARSYSLsw2_990670;

typedef struct instNUGCUTCHAR_sLsw2_990670 {
    void *character;
    float blend;
    float mtxblend;
    float frame1;
    float frame2;
    char flags;
    unsigned char prev_animix;
    unsigned char current_animix;
    unsigned char blendto_animix;
} instNUGCUTCHARLsw2_990670;

typedef struct instNUGCUTCHARSYS_sLsw2_990670 {
    instNUGCUTCHARLsw2_990670 *ichars;
} instNUGCUTCHARSYSLsw2_990670;

typedef void NUGCUTLOC_RESETFNLsw2_990670(struct instNUGCUTSCENE_sLsw2_990670 *icutsceneLsw2_990670,
                                          NUGCUTLOCATORSYS *locatorsysLsw2_990670, instNUGCUTLOCATOR *ilocatorLsw2_990670,
                                          NUGCUTLOCATOR *locatorLsw2_990670);

typedef void NUGCUTLOC_UPDATEFNLsw2_990670(struct instNUGCUTSCENE_sLsw2_990670 *icutsceneLsw2_990670,
                                           NUGCUTLOCATORSYS *locatorsysLsw2_990670, instNUGCUTLOCATOR *ilocatorLsw2_990670,
                                           NUGCUTLOCATOR *locatorLsw2_990670, float current_frameLsw2_990670,
                                           NUMTXLsw2_990670 *wmLsw2_990670, int paused);

typedef struct NUGCUTSCENE_sLsw2_990670 {
    int version;
    int address_offset;
    float nframes;
    char *name_table;
    NUGCUTCAMSYS *cameras;
    NUGCUTRIGIDSYS *rigids;
    NUGCUTCHARSYSLsw2_990670 *chars;
    NUGCUTLOCATORSYS *locators;
    NUGCUTBBOX *bbox;
    NUGCUTTRIGGERSYS *triggersys;
    int anim_address_offset;
    char *filename;
    unsigned char *streambuff[2];
    unsigned int is_streaming : 1;
    unsigned int doublebuff : 1;
    unsigned int hassfx : 1;
    unsigned int preload : 1;
    unsigned int bitpad : 28;
    unsigned int buffer_size;
    unsigned char nchunks;
    unsigned char pad;
    u16 NumFramesRemaining;
    struct nugscn_sLsw2_990670 *gscene;
    NUTRIGGERSYS *nutriggersys;
    int header_size;
    NUGCUTCHAR_EXTRALsw2_990670 *chars_extra;
    i16 *FocusRemapTable;
    int FileSize;
    int Unused2;
    int Unused3;
    int Unused4;
    int Unused5;
    int Unused6;
} NUGCUTSCENELsw2_990670;

typedef void NUCUTSCENEFINISHEDCALLBACKFNLsw2_990670(struct instNUGCUTSCENE_sLsw2_990670 *icutsceneLsw2_990670);

typedef struct instNUGCUTSCENE_sLsw2_990670 {
    struct instNUGCUTSCENE_sLsw2_990670 *next;
    struct instNUGCUTSCENE_sLsw2_990670 *prev;
    char name[16];
    NUMTXLsw2_990670 mtxLsw2_990670;
    NUGCUTSCENELsw2_990670 *cutsceneLsw2_990670;
    NUGCUTSCENELsw2_990670 *Firstcutscene;
    NUVECLsw2_990670 centre;
    NUVECLsw2_990670 sboxmin;
    NUVECLsw2_990670 sboxmax;
    float maxdistsqr;
    int played_first_frame : 1;
    int is_playing : 1;
    int is_paused : 1;
    int looping : 1;
    int oscillate : 1;
    int dont_stop_at_start : 1;
    int autostart : 1;
    int has_mtx : 1;
    int checkbboxclip : 1;
    int checkmaxdist : 1;
    int is_visible : 1;
    int is_disabled : 1;
    int is_finished : 1;
    int repeat : 5;
    int inverted : 1;
    int synchro_counter : 8;
    int next_loaded : 1;
    int doublebuff : 1;
    int is_streaming : 1;
    int waitsoundstream : 1;
    int waitsoundtimer : 4;
    int can_quit : 1;
    int got_soundbox : 1;
    int wait_at_end : 1;
    int load_in_progress : 1;
    int disable_loading : 1;
    int lock_player : 1;
    int is_quitting : 1;
    int release_sound : 1;
    int camera_change : 1;
    float cframe;
    float eval_frame;
    float rate;
    instNUGCUTCAMSYS *icameras;
    struct instNUGCUTRIGIDSYS_s *irigids;
    struct instNUGCUTCHARSYS_sLsw2_990670 *ichars;
    struct instNUGCUTLOCATORSYS_s *ilocators;
    struct instNUGCUTTRIGGERSYS_s *itriggersys;
    struct instNUGCUTSCENE_sLsw2_990670 *next_to_play;
    NUCUTSCENEFINISHEDCALLBACKFNLsw2_990670 *endfn;
    char *next_file;
    VARIPTR streambuff[2];
    struct nugscn_sLsw2_990670 *gscene;
    struct instNUTRIGGERSYS_s *triggersys;
    char *SoundName;
    char *SoundNameR;
    i16 SoundPitch;
    i16 SoundFlags;
    i16 SoundStreamId;
    i16 SoundStreamIdR;
    i16 pads;
    char SoundStream;
    unsigned char chain_index;
    float gframe;
    float FrameTime;
    float alpha;
    VARIPTR load_buffer;
    int MemSize;
    struct instNUGCUTSCENE_sLsw2_990670 *next_preload;
} instNUGCUTSCENELsw2_990670;

typedef NUHGOBJ *NUCUTSCENEGETHGOBJ(instNUGCUTSCENELsw2_990670 *icutsceneLsw2_990670, int ix);

typedef void NUCUTSCENECHARACTERRENDERLsw2_990670(instNUGCUTSCENELsw2_990670 *icutsceneLsw2_990670,
                                                  NUGCUTSCENELsw2_990670 *cutsceneLsw2_990670,
                                                  instNUGCUTCHARLsw2_990670 *icutcharLsw2_990670, NUGCUTCHARLsw2_990670 *cutcharLsw2_990670,
                                                  float current_frameLsw2_990670, int paused);

typedef void NUCUTSCENECHARACTERRELEASE(instNUGCUTCHARLsw2_990670 *icutcharLsw2_990670, NUGCUTCHARLsw2_990670 *cutcharLsw2_990670);

typedef void NUCUTSCENECHARACTEREVALLsw2_990670(instNUGCUTSCENELsw2_990670 *icutsceneLsw2_990670,
                                                NUGCUTSCENELsw2_990670 *cutsceneLsw2_990670, instNUGCUTCHARLsw2_990670 *icutcharLsw2_990670,
                                                NUGCUTCHARLsw2_990670 *cutcharLsw2_990670, float current_frameLsw2_990670);

typedef void NUCUTSCENECHARACTERCREATEDATALsw2_990670(NUGCUTCHARLsw2_990670 *cutcharLsw2_990670,
                                                      instNUGCUTCHARLsw2_990670 *icutcharLsw2_990670, VARIPTR *buff);
typedef void NUCUTSCENECHARACTERDESTROYDATALsw2_990670(NUGCUTCHARLsw2_990670 *cutcharLsw2_990670,
                                                       instNUGCUTCHARLsw2_990670 *icutcharLsw2_990670);

typedef void NUCUTSCENESFXUPDATELsw2_990670(NUGCUTLOCATORSYS *locatorsysLsw2_990670, instNUGCUTLOCATOR *ilocatorLsw2_990670,
                                            NUGCUTLOCATOR *locatorLsw2_990670, float current_frameLsw2_990670,
                                            NUMTXLsw2_990670 *wmLsw2_990670, int paused);

typedef struct nutexanim_s {
    struct nutexanim_s *succ;
    struct nutexanim_s *prev;
    i16 *tids;
    i16 numtids;
    unsigned char dynalloc;
    unsigned char layer;
    NUMTLLsw2_990670 *mtl;
    NUTEXANIMENV *env;
    char *ntaname;
    char *scriptname;
} NUTEXANIM;

extern "C" void instNuCGutCharSysDestroy(instNUGCUTSCENELsw2_990670 *icutsceneLsw2_990670) {
    NUGCUTSCENELsw2_990670 *cutsceneLsw2_990670;
    NUGCUTCHARSYSLsw2_990670 *chars;
    instNUGCUTCHARSYSLsw2_990670 *ichars;
    NUGCUTCHARLsw2_990670 *cutcharLsw2_990670;
    instNUGCUTCHARLsw2_990670 *icutcharLsw2_990670;
    int i;

    cutsceneLsw2_990670 = icutsceneLsw2_990670->cutsceneLsw2_990670;
    chars = cutsceneLsw2_990670->chars;
    ichars = icutsceneLsw2_990670->ichars;
    if (chars != NULL && chars->nchars != 0) {
        for (i = 0; i < chars->nchars; i++) {
            cutcharLsw2_990670 = &chars->chars[i];
            if ((cutcharLsw2_990670->flags & 2) &&
                (*(NUCUTSCENECHARACTERDESTROYDATALsw2_990670 **)&(*(int *)&NuCutSceneCharacterDestroyData)) != NULL) {
                icutcharLsw2_990670 = &ichars->ichars[i];
                (*(NUCUTSCENECHARACTERDESTROYDATALsw2_990670 **)&(*(int *)&NuCutSceneCharacterDestroyData))(cutcharLsw2_990670,
                                                                                                            icutcharLsw2_990670);
            }
        }
    }
}

void CutSceneEndCharactersPC(EndCharInstance *owner, f32 frame) {
    EndCharInstance *instance = owner;
    EndCharScene *scene = instance->scene;
    EndCharSys *system = scene->character_system;
    EndCharInstSys *characters = instance->character_instance;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        EndCharSource *source = &system->characters[i];
        EndCharState *character = &characters->characters[i];
        if (character->model != 0) {
            if ((source->flags & 2) == 0 && (EndCharEvalFn)g_cutsceneCallback_ad7598 != 0) {
                ((EndCharEvalFn)g_cutsceneCallback_ad7598)(owner, scene, character, source, frame);
            }
            if (nu_current_thread_id == 0 && (*(void (*(*))(void *, void *)) & NuCutSceneCharacterRelease) != 0) {
                (*(void (*(*))(void *, void *)) & NuCutSceneCharacterRelease)(character, source);
            }
        }
    }
}

struct Ani3CurveView {
    char pad0[0x2c];
    i16 *curve_types;
};

i32 PCCutAni3CurveInteger(Ani3CurveView *animation, f32 *values, i32 index) {
    if (animation->curve_types[index] != 10) {
        return (i32)(values[index] < 0.0f ? values[index] - 0.5 : values[index] + 0.5);
    }
    i32 raw;
    memcpy(&raw, &values[index], sizeof(raw));
    return raw;
}

void NuMtxPreScaleVU0(numtx_s *m, nuvec_s *s);

void PCCutCharacterAni3(CUT_CHARACTER_ANIMATION *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index,
                        f32 *animation_rate, f32 *blend_time, f32 *start_frame, i32 *layer_mask) {
    ANI3_HEADER *animation = character->animation;
    f32 *values = NuAnimCurveExtractAllNodeCurves_3(animation, 0, frame, NULL, NULL);
    u32 flags = animation->node_flags[0];
    NUVEC scale;
    CutAngVec3 angle;
    if (animation->curve_count > 6) {
        *visible = (i32)(values[6] < 0.0f ? values[6] - 0.5 : values[6] + 0.5);
    } else {
        *visible = character->flags & 1;
    }
    if (animation_index != NULL) {
        if (animation->curve_count > 7) {
            *(i32 *)animation_index = (i32)(values[7] < 0.0f ? values[7] - 0.5 : values[7] + 0.5);
        } else {
            *animation_index = character->animation_index;
        }
        if (start_frame != NULL) {
            if (*animation_index != 0 && *animation_index != 255) {
                if (animation->curve_count > 10) {
                    *start_frame = values[10];
                } else {
                    *start_frame = character->start_frame;
                }
            } else {
                *start_frame = 0.0f;
            }
        }
    } else if (start_frame != NULL) {
        *start_frame = 0.0f;
    }
    if (*visible == 0) {
        return;
    }
    if (layer_mask != NULL) {
        if (animation->curve_count > 11) {
            *layer_mask = PCCutAni3CurveInteger((Ani3CurveView *)animation, values, 11);
        } else {
            *layer_mask = -1;
        }
    }
    if (flags & 1) {
        angle.x = (i32)(values[3] * (f64)10430.378f);
        angle.y = (i32)(values[4] * (f64)10430.378f);
        angle.z = (i32)(values[5] * (f64)10430.378f);
        NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
        NuMtxSetIdentity(matrix);
    }
    scale = NuMtxGetScale(&character->base_matrix);
    NuMtxPreScaleVU0(matrix, &scale);
    NuMtxTranslate(matrix, (NUVEC *)values);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    if (animation_rate != NULL) {
        if (animation->curve_count > 9) {
            *animation_rate = values[9];
        } else {
            *animation_rate = character->animation_rate;
        }
    }
    if (blend_time != NULL) {
        if (animation->curve_count > 8) {
            *blend_time = values[8];
        } else {
            *blend_time = character->blend_time;
        }
    }
}

void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index, f32 *animation_rate,
                           f32 *blend_time, f32 *start_frame, i32 *layer_mask) {
    NUANIM_TIME2 time;
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 flags;
    nuvec_s scale;
    NUVEC translation;
    CutAngVec3 angle;
    if (character->animation != NULL) {
        if ((character->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
            PCCutCharacterAni3((CUT_CHARACTER_ANIMATION *)character, frame, matrix, visible, animation_index, animation_rate, blend_time,
                               start_frame, layer_mask);
            return;
        }
        NuAnimData2CalcTime(&character->animation->prefix, frame, &time);
        curves = character->animation->prefix.curves;
        types = character->animation->prefix.curve_types;
        flags = character->animation->node_flags[0];
        if (character->animation->prefix.curve_count > 6) {
            f32 value = types[6] == 0 ? curves[6].constant : NuAnimCurve2CalcValEx(&curves[6], &time, (types)[6]);
            *visible = (i32)value;
        } else {
            *visible = character->flags & 1;
        }
        if (animation_index != NULL) {
            if (character->animation->prefix.curve_count > 7) {
                f32 value = types[7] == 0 ? curves[7].constant : NuAnimCurve2CalcValEx(&curves[7], &time, (types)[7]);
                if (value < 0.0f) {
                    *animation_index = 255;
                } else {
                    *animation_index = (i32)value;
                }
            } else {
                *animation_index = character->animation_index;
            }
            if (start_frame != NULL) {
                if (*animation_index == 0 || *animation_index == 255) {
                    *start_frame = 0.0f;
                } else if (character->animation->prefix.curve_count > 10) {
                    f32 value = types[10] == 0 ? curves[10].constant : NuAnimCurve2CalcValEx(&curves[10], &time, (types)[10]);
                    *start_frame = value;
                } else {
                    *start_frame = character->start_frame;
                }
            }
        } else if (start_frame != NULL) {
            *start_frame = 0.0f;
        }
        if (*visible == 0) {
            return;
        }
        if (layer_mask != NULL) {
            if (character->animation->prefix.curve_count > 11) {
                f32 value = types[11] == 0 ? curves[11].constant : NuAnimCurve2CalcValEx(&curves[11], &time, (types)[11]);
                *layer_mask = (i32)value;
            } else {
                *layer_mask = -1;
            }
        }
        if (flags & 1) {
            NUVEC rotation;
            rotation.x = types[3] == 0 ? curves[3].constant : NuAnimCurve2CalcValEx(&curves[3], &time, (types)[3]);
            rotation.y = types[4] == 0 ? curves[4].constant : NuAnimCurve2CalcValEx(&curves[4], &time, (types)[4]);
            rotation.z = types[5] == 0 ? curves[5].constant : NuAnimCurve2CalcValEx(&curves[5], &time, (types)[5]);
            angle.x = (i32)(rotation.x * (f64)10430.378f);
            angle.y = (i32)(rotation.y * (f64)10430.378f);
            angle.z = (i32)(rotation.z * (f64)10430.378f);
            NuMtxSetRotateXYZUnk(matrix, &angle);
        } else {
            NuMtxSetIdentity(matrix);
        }
        translation.x = types[0] == 0 ? curves[0].constant : NuAnimCurve2CalcValEx(&curves[0], &time, (types)[0]);
        translation.y = types[1] == 0 ? curves[1].constant : NuAnimCurve2CalcValEx(&curves[1], &time, (types)[1]);
        translation.z = types[2] == 0 ? curves[2].constant : NuAnimCurve2CalcValEx(&curves[2], &time, (types)[2]);
        NuMtxTranslate(matrix, &translation);
        matrix->m02 = -matrix->m02;
        matrix->m12 = -matrix->m12;
        matrix->m20 = -matrix->m20;
        matrix->m21 = -matrix->m21;
        matrix->m23 = -matrix->m23;
        matrix->m32 = -matrix->m32;
        scale = NuMtxGetScale(&character->matrix);
        NuMtxPreScale(matrix, &scale);
        if (animation_rate != NULL) {
            if (character->animation->prefix.curve_count > 9) {
                f32 value = types[9] == 0 ? curves[9].constant : NuAnimCurve2CalcValEx(&curves[9], &time, (types)[9]);
                *animation_rate = value;
            } else {
                *animation_rate = character->animation_rate;
            }
        }
        if (blend_time != NULL) {
            if (character->animation->prefix.curve_count > 8) {
                f32 value = types[8] == 0 ? curves[8].constant : NuAnimCurve2CalcValEx(&curves[8], &time, (types)[8]);
                *blend_time = value;
            } else {
                *blend_time = character->blend_time;
            }
        }
    } else {
        *visible = character->flags & 1;
        if (animation_index != NULL) {
            *animation_index = character->animation_index;
        }
        *matrix = character->matrix;
        if (animation_rate != NULL) {
            *animation_rate = character->animation_rate;
        }
        if (blend_time != NULL) {
            *blend_time = character->blend_time;
        }
    }
}

void Unk_00991030(i32 value) {
    (*(i32 *)&NuCutSceneGetHGObj) = value;
}

void Unk_00991040(i32 value) {
    (*(i32 *)&g_cutsceneCallback_ad758c) = value;
}

void GCutsceneSetCallback_ad7590(GCutsceneItemCallback fn) {
    g_cutsceneCallback_ad7590 = fn;
}

void GCutsceneSetCallback_ad7598(GCutsceneCallback fn) {
    g_cutsceneCallback_ad7598 = fn;
}

void Unk_00991070(i32 value) {
    (*(i32 *)&NuCutSceneCharacterRelease) = value;
}

void GCutsceneSetCallback_ad759c(GCutsceneCallback fn) {
    g_cutsceneCallback_ad759c = fn;
}

void GCutsceneSetCallback_ad75a0(GCutsceneCallback fn) {
    g_cutsceneCallback_ad75a0 = fn;
}

void GCutsceneSetCallback_ad75a4(GCutsceneCallback fn) {
    g_cutsceneCallback_ad75a4 = fn;
}

void GCutsceneSetCallback_ad75a8(GCutsceneCallback fn) {
    g_cutsceneCallback_ad75a8 = fn;
}

void Unk_009910c0(i32 value) {
    NuCutSceneCharacterDestroyData = value;
}

void Unk_009910d0(i32 value) {
    g_unk00ad75b0 = value;
}

void Unk_009910e0(i32 value) {
    (*(i32 *)&NuCutSceneRequestSFX) = value;
}

void Unk_009910f0(void (*update)(CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *, CUT_LOAD_LOCATOR *, f32, NUMTX *, i32)) {
    NuCutSceneSFXUpdate = update;
}

void Unk_00991100(i32 value) {
    g_unk00ad75c0 = value;
}

void GCutsceneSetCallback_ad75b4(GCutsceneCallback fn) {
    g_cutsceneCallback_ad75b4 = fn;
}

static void CutTriggerFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta) {
    CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
    i32 i;
    if (system != NULL) {
        system = (CUT_LOAD_TRIGGER_SYSTEM *)((u32)system + string_delta);
        scene->trigger_system = system;
        system->events = system->events ? (CUT_LOAD_TRIGGER_EVENT *)((u32)system->events + string_delta) : NULL;
        if (system->events != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
                event->name = event->name ? (char *)((u32)event->name + string_delta) : NULL;
                event->state_animation = StateAnimFixPtrs(event->state_animation, string_delta);
            }
        }
    }
}

struct TfEvent {
    i16 index;
    i16 pad2;
    char *name;
    i32 pad8;
};

struct TfSys {
    i32 count;
    TfEvent *events;
};

struct TfScene {
    char pad0[0x24];
    TfSys *trigger_system;
};

struct TfEntry {
    char *name;
    char pad[0x30];
};

struct TfOwner {
    char pad0[8];
    i32 count;
    TfEntry *entries;
};

struct TfOwnerStates {
    char pad0[0xc];
    char *trigger_states;
};

struct TfInst {
    TfOwnerStates *owner;
    u8 *states;
};

struct TfInstance {
    char pad0[0x58];
    TfScene *scene;
    char pad1[0xac - 0x5c];
    TfInst *trigger_instance;
};
struct TfAnim;
i32 StateAnimEvaluate(TfAnim *a, u8 *idx, u8 *value, f32 t);

struct Unk006cc7f0Cnt {
    char pad0[0x24];
    i32 *count;
};

struct Unk006cc7f0Out {
    i32 a;
    void *b;
};

static Unk006cc7f0Out *Unk006cc7f0(Unk006cc7f0Cnt *self, u8 **arena, i32 a) {
    i32 n = *self->count;
    Unk006cc7f0Out *o;
    if (arena) {
        o = (Unk006cc7f0Out *)(((u32)*arena + 0xf) & 0xfffffff0);
        *arena = (u8 *)o + 8;
        memset(o, 0, sizeof(*o));
        o->a = a;
        o->b = *arena;
        *arena += n * 4;
        memset(o->b, 0, n * 4);
        return o;
    }
    o = (Unk006cc7f0Out *)g_unk00ad7584->Alloc(8, 1, CUT_SOURCE_FILE, 0x18e3);
    o->a = a;
    o->b = g_unk00ad7584->Alloc(n * 4, 1, CUT_SOURCE_FILE, 0x18e5);
    return o;
}

Unk006cc7f0Out *Unk_KeepUnk006cc7f0(Unk006cc7f0Cnt *self, u8 **arena, i32 a) {
    return Unk006cc7f0(self, arena, a);
}

static void CutTriggerSysStart(TfInstance *instance);

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc nu2api/cutscene_include.cpp
struct AISYS;
typedef struct cut_load_character_system_sTcs_991210 CUT_LOAD_CHARACTER_SYSTEMTcs_991210;
typedef struct cut_load_locator_system_sTcs_991210 CUT_LOAD_LOCATOR_SYSTEMTcs_991210;
typedef struct cut_load_rigid_system_sTcs_991210 CUT_LOAD_RIGID_SYSTEMTcs_991210;
typedef struct cut_load_trigger_flag_sTcs_991210 CUT_LOAD_TRIGGER_FLAGTcs_991210;
typedef struct state_anim_sTcs_991210 STATE_ANIMTcs_991210;
struct nuhspecial_s;
struct NUGSCN_sTcs_991210;
#pragma pack(push, 1)
#pragma pack(pop)
struct cut_load_character_animation_sTcs_991210;
typedef struct cut_scene_load_sTcs_991210 CUT_SCENE_LOADTcs_991210;

typedef struct cut_load_trigger_event_sTcs_991210 {
    // size 0xc
    i16 index;
    u8 pad02[0x2];
    char *name;                            // 0x4
    STATE_ANIMTcs_991210 *state_animation; // 0x8
} CUT_LOAD_TRIGGER_EVENTTcs_991210;

typedef struct cut_load_trigger_system_sTcs_991210 {
    i32 count;                                // 0x0
    CUT_LOAD_TRIGGER_EVENTTcs_991210 *events; // 0x4
} CUT_LOAD_TRIGGER_SYSTEMTcs_991210;

struct cut_scene_load_sTcs_991210 {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings; // 0xc
    u8 pad10[0x4];
    CUT_LOAD_RIGID_SYSTEMTcs_991210 *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMTcs_991210 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMTcs_991210 *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMTcs_991210 *trigger_system; // 0x24
    i32 relocation_delta;                              // 0x28
    u8 pad2c[0x18];
    struct NUGSCN_sTcs_991210 *scene; // 0x44
    u8 pad48[0x8];
    struct cut_load_character_animation_sTcs_991210 *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct cut_load_trigger_entry_sTcs_991210 {
    // size 0x34
    char *name;
    u8 pad04[0x30];
} CUT_LOAD_TRIGGER_ENTRYTcs_991210;

typedef struct cut_load_trigger_owner_sTcs_991210 {
    u8 pad00[0x8];
    i32 count; // 0x8

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRYTcs_991210 *entries;
        CUT_LOAD_TRIGGER_FLAGTcs_991210 *trigger_states;
    }; // 0xc
} CUT_LOAD_TRIGGER_OWNERTcs_991210;

typedef struct NUGSCN_sTcs_991210 {
    u8 pad00[0x20c];
} NUGSCNTcs_991210;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct cut_load_character_animation_sTcs_991210 {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATIONTcs_991210;

typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_991210(AISYS *systemTcs_991210, struct nuhspecial_s *special);

extern "C" void CutSceneLoadDiagnostic(void *unused, ...);
i32 NuStrICmp(const char *a, const char *b);

extern "C" void CutSceneTriggerFixUp(CUT_SCENE_LOADTcs_991210 *scene, CUT_LOAD_TRIGGER_OWNERTcs_991210 *owner) {
    CUT_LOAD_TRIGGER_SYSTEMTcs_991210 *systemTcs_991210 = scene->trigger_system;
    i32 i;
    i32 j;
    for (i = 0; i < systemTcs_991210->count; ++i) {
        CUT_LOAD_TRIGGER_EVENTTcs_991210 *event = &systemTcs_991210->events[i];
        for (j = 0; j < owner->count; ++j) {
            event->index = -1;
            if (NuStrICmp(event->name, owner->entries[j].name) == 0) {
                event->index = (i16)j;
                break;
            }
        }
        if (event->index == -1) {
            CutSceneLoadDiagnostic(event->name);
        }
    }
}

// from saga-pc nu2api/cutscene_include.cpp
struct AISYS;
typedef struct cut_load_character_instance_system_sTcs_991290 CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs_991290;
typedef struct cut_load_character_system_sTcs_991290 CUT_LOAD_CHARACTER_SYSTEMTcs_991290;
typedef struct cut_load_locator_system_sTcs_991290 CUT_LOAD_LOCATOR_SYSTEMTcs_991290;
typedef struct cut_load_rigid_system_sTcs_991290 CUT_LOAD_RIGID_SYSTEMTcs_991290;
typedef struct cut_load_trigger_entry_sTcs_991290 CUT_LOAD_TRIGGER_ENTRYTcs_991290;
struct nuhspecial_s;
struct numtx_sTcs_991290;

typedef struct NUVEC4Tcs_991290 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs_991290;

struct NUGSCN_sTcs_991290;
struct NUVEC4Tcs_991290;

typedef struct numtx_sTcs_991290 { // size 0x40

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

        NUVEC4Tcs_991290 rows[4];
    }; // 0x00
} NUMTXTcs_991290;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct state_anim_sTcs_991290 {
    // size 0xc
    u16 count;
    u8 pad02[0xa];
} STATE_ANIMTcs_991290;

struct cut_load_character_animation_sTcs_991290;
struct instnugcutscene_sTcs_991290;
typedef struct cut_scene_load_sTcs_991290 CUT_SCENE_LOADTcs_991290;

typedef struct cut_load_trigger_event_sTcs_991290 {
    // size 0xc
    i16 index;
    u8 pad02[0x2];
    char *name;                            // 0x4
    STATE_ANIMTcs_991290 *state_animation; // 0x8
} CUT_LOAD_TRIGGER_EVENTTcs_991290;

typedef struct cut_load_trigger_system_sTcs_991290 {
    i32 count;                                // 0x0
    CUT_LOAD_TRIGGER_EVENTTcs_991290 *events; // 0x4
} CUT_LOAD_TRIGGER_SYSTEMTcs_991290;

struct cut_scene_load_sTcs_991290 {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings; // 0xc
    u8 pad10[0x4];
    CUT_LOAD_RIGID_SYSTEMTcs_991290 *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMTcs_991290 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMTcs_991290 *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMTcs_991290 *trigger_system; // 0x24
    i32 relocation_delta;                              // 0x28
    u8 pad2c[0x18];
    struct NUGSCN_sTcs_991290 *scene; // 0x44
    u8 pad48[0x8];
    struct cut_load_character_animation_sTcs_991290 *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct cut_load_trigger_flag_sTcs_991290 {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03;
} CUT_LOAD_TRIGGER_FLAGTcs_991290;

typedef struct cut_load_trigger_owner_sTcs_991290 {
    u8 pad00[0x8];
    i32 count; // 0x8

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRYTcs_991290 *entries;
        CUT_LOAD_TRIGGER_FLAGTcs_991290 *trigger_states;
    }; // 0xc
} CUT_LOAD_TRIGGER_OWNERTcs_991290;

typedef struct cut_load_trigger_state_sTcs_991290 {
    // size 0x4
    u8 state_index;
    u8 pad01[0x3];
} CUT_LOAD_TRIGGER_STATETcs_991290;

typedef struct cut_load_trigger_instance_sTcs_991290 {
    CUT_LOAD_TRIGGER_OWNERTcs_991290 *ownerTcs_991290; // 0x0
    CUT_LOAD_TRIGGER_STATETcs_991290 *states;          // 0x4
} CUT_LOAD_TRIGGER_INSTANCETcs_991290;

typedef struct NUGSCN_sTcs_991290 {
    u8 pad00[0x20c];
} NUGSCNTcs_991290;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef int (*StateAnimEvaluate_fn_991290)(struct TfAnim *, unsigned char *, unsigned char *, float);
typedef i32 (*StateAnimEvaluate_fn)(STATE_ANIMTcs_991290 *state, u8 *index, u8 *value, f32 frame);

typedef struct instnugcutscene_sTcs_991290 {
    u8 pad00[0x8];
    char name[16];                   // 0x8
    NUMTXTcs_991290 matrix;          // 0x18
    CUT_SCENE_LOADTcs_991290 *scene; // 0x58
    u8 pad5c[0x2c];
    i32 advancing : 1;            // 0x88
    i32 playing : 1;              // 0x88
    i32 paused : 1;               // 0x88
    i32 loop : 1;                 // 0x88
    i32 ping_pong : 1;            // 0x88
    i32 hold_first_frame : 1;     // 0x88
    i32 auto_start : 1;           // 0x88
    i32 own_matrix : 1;           // 0x88
    i32 clip_bounds : 1;          // 0x88
    i32 clip_radius : 1;          // 0x88
    i32 visible : 1;              // 0x88
    i32 suspended : 1;            // 0x88
    i32 ended : 1;                // 0x88
    i32 repeat_count : 5;         // 0x88
    i32 reversed : 1;             // 0x88
    i32 synchro : 8;              // 0x88
    i32 next_stream_ready : 1;    // 0x88
    i32 active_stream_buffer : 1; // 0x88
    i32 streamed : 1;             // 0x88
    i32 skipping : 1;             // 0x88
    u8 pad8c[0x18];
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs_991290 *character_instance; // 0xa4
    u8 pada8[0x4];
    CUT_LOAD_TRIGGER_INSTANCETcs_991290 *trigger_instance; // 0xac
    u8 padb0[0x40];
    u32 allocation_size; // 0xf0
    u8 padf4[0x4];
} INSTNUGCUTSCENETcs_991290;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct cut_load_character_animation_sTcs_991290 {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATIONTcs_991290;

typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_991290(AISYS *systemTcs_991290, struct nuhspecial_s *special);

extern "C" void CutSceneTriggerSysUpdate(INSTNUGCUTSCENETcs_991290 *instance, f32 frame) {
    CUT_LOAD_TRIGGER_INSTANCETcs_991290 *states = instance->trigger_instance;
    CUT_LOAD_TRIGGER_SYSTEMTcs_991290 *systemTcs_991290 = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < systemTcs_991290->count; ++i) {
        CUT_LOAD_TRIGGER_EVENTTcs_991290 *event = &systemTcs_991290->events[i];
        u8 value;
        if (event->state_animation != NULL) {
            CUT_LOAD_TRIGGER_STATETcs_991290 *state = &states->states[i];
            if (((StateAnimEvaluate_fn)((StateAnimEvaluate_fn_991290)StateAnimEvaluate))(event->state_animation, &state->state_index,
                                                                                         &value, frame) != 0) {
                if (value != 0) {
                    states->ownerTcs_991290->trigger_states[event->index].flags |= 1;
                } else {
                    states->ownerTcs_991290->trigger_states[event->index].flags &= ~1;
                }
            }
        }
    }
}

// from saga-pc nu2api/cutscene_include.cpp
struct AISYS;
typedef struct cut_load_character_instance_system_sTcs_991310 CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs_991310;
typedef struct cut_load_character_system_sTcs_991310 CUT_LOAD_CHARACTER_SYSTEMTcs_991310;
typedef struct cut_load_locator_system_sTcs_991310 CUT_LOAD_LOCATOR_SYSTEMTcs_991310;
typedef struct cut_load_rigid_system_sTcs_991310 CUT_LOAD_RIGID_SYSTEMTcs_991310;
typedef struct cut_load_trigger_event_sTcs_991310 CUT_LOAD_TRIGGER_EVENTTcs_991310;
typedef struct cut_load_trigger_owner_sTcs_991310 CUT_LOAD_TRIGGER_OWNERTcs_991310;
struct nuhspecial_s;
struct numtx_sTcs_991310;

typedef struct NUVEC4Tcs_991310 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs_991310;

struct NUGSCN_sTcs_991310;
struct NUVEC4Tcs_991310;

typedef struct numtx_sTcs_991310 { // size 0x40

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

        NUVEC4Tcs_991310 rows[4];
    }; // 0x00
} NUMTXTcs_991310;

#pragma pack(push, 1)
#pragma pack(pop)
struct cut_load_character_animation_sTcs_991310;
struct instnugcutscene_sTcs_991310;
typedef struct cut_scene_load_sTcs_991310 CUT_SCENE_LOADTcs_991310;

typedef struct cut_load_trigger_system_sTcs_991310 {
    i32 count;                                // 0x0
    CUT_LOAD_TRIGGER_EVENTTcs_991310 *events; // 0x4
} CUT_LOAD_TRIGGER_SYSTEMTcs_991310;

struct cut_scene_load_sTcs_991310 {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings; // 0xc
    u8 pad10[0x4];
    CUT_LOAD_RIGID_SYSTEMTcs_991310 *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMTcs_991310 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMTcs_991310 *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMTcs_991310 *trigger_system; // 0x24
    i32 relocation_delta;                              // 0x28
    u8 pad2c[0x18];
    struct NUGSCN_sTcs_991310 *scene; // 0x44
    u8 pad48[0x8];
    struct cut_load_character_animation_sTcs_991310 *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct cut_load_trigger_state_sTcs_991310 {
    // size 0x4
    u8 state_index;
    u8 pad01[0x3];
} CUT_LOAD_TRIGGER_STATETcs_991310;

typedef struct cut_load_trigger_instance_sTcs_991310 {
    CUT_LOAD_TRIGGER_OWNERTcs_991310 *owner;  // 0x0
    CUT_LOAD_TRIGGER_STATETcs_991310 *states; // 0x4
} CUT_LOAD_TRIGGER_INSTANCETcs_991310;

typedef struct NUGSCN_sTcs_991310 {
    u8 pad00[0x20c];
} NUGSCNTcs_991310;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct instnugcutscene_sTcs_991310 {
    u8 pad00[0x8];
    char name[16];                   // 0x8
    NUMTXTcs_991310 matrix;          // 0x18
    CUT_SCENE_LOADTcs_991310 *scene; // 0x58
    u8 pad5c[0x2c];
    i32 advancing : 1;            // 0x88
    i32 playing : 1;              // 0x88
    i32 paused : 1;               // 0x88
    i32 loop : 1;                 // 0x88
    i32 ping_pong : 1;            // 0x88
    i32 hold_first_frame : 1;     // 0x88
    i32 auto_start : 1;           // 0x88
    i32 own_matrix : 1;           // 0x88
    i32 clip_bounds : 1;          // 0x88
    i32 clip_radius : 1;          // 0x88
    i32 visible : 1;              // 0x88
    i32 suspended : 1;            // 0x88
    i32 ended : 1;                // 0x88
    i32 repeat_count : 5;         // 0x88
    i32 reversed : 1;             // 0x88
    i32 synchro : 8;              // 0x88
    i32 next_stream_ready : 1;    // 0x88
    i32 active_stream_buffer : 1; // 0x88
    i32 streamed : 1;             // 0x88
    i32 skipping : 1;             // 0x88
    u8 pad8c[0x18];
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs_991310 *character_instance; // 0xa4
    u8 pada8[0x4];
    CUT_LOAD_TRIGGER_INSTANCETcs_991310 *trigger_instance; // 0xac
    u8 padb0[0x40];
    u32 allocation_size; // 0xf0
    u8 padf4[0x4];
} INSTNUGCUTSCENETcs_991310;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct cut_load_character_animation_sTcs_991310 {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATIONTcs_991310;

typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_991310(AISYS *systemTcs_991310, struct nuhspecial_s *special);

extern "C" void CutTriggerSysStart(INSTNUGCUTSCENETcs_991310 *instance) {
    CUT_LOAD_TRIGGER_INSTANCETcs_991310 *states = instance->trigger_instance;
    CUT_LOAD_TRIGGER_SYSTEMTcs_991310 *systemTcs_991310 = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < systemTcs_991310->count; ++i) {
        states->states[i].state_index = 0;
    }
}

// from saga-pc nu2api/cutscene_include.cpp
struct AISYS;
typedef struct cut_load_character_instance_system_sTcs_991340 CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs_991340;
typedef struct cut_load_character_system_sTcs_991340 CUT_LOAD_CHARACTER_SYSTEMTcs_991340;
typedef struct cut_load_locator_system_sTcs_991340 CUT_LOAD_LOCATOR_SYSTEMTcs_991340;
typedef struct cut_load_rigid_system_sTcs_991340 CUT_LOAD_RIGID_SYSTEMTcs_991340;
typedef struct cut_load_trigger_entry_sTcs_991340 CUT_LOAD_TRIGGER_ENTRYTcs_991340;
struct nuhspecial_s;
struct numtx_sTcs_991340;

typedef struct NUVEC4Tcs_991340 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs_991340;

struct NUGSCN_sTcs_991340;
struct NUVEC4Tcs_991340;

typedef struct numtx_sTcs_991340 { // size 0x40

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

        NUVEC4Tcs_991340 rows[4];
    }; // 0x00
} NUMTXTcs_991340;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct state_anim_sTcs_991340 {
    // size 0xc
    u16 count;
    u8 pad02[0xa];
} STATE_ANIMTcs_991340;

struct cut_load_character_animation_sTcs_991340;
struct instnugcutscene_sTcs_991340;
typedef struct cut_scene_load_sTcs_991340 CUT_SCENE_LOADTcs_991340;

typedef struct cut_load_trigger_event_sTcs_991340 {
    // size 0xc
    i16 index;
    u8 pad02[0x2];
    char *name;                            // 0x4
    STATE_ANIMTcs_991340 *state_animation; // 0x8
} CUT_LOAD_TRIGGER_EVENTTcs_991340;

typedef struct cut_load_trigger_system_sTcs_991340 {
    i32 count;                                // 0x0
    CUT_LOAD_TRIGGER_EVENTTcs_991340 *events; // 0x4
} CUT_LOAD_TRIGGER_SYSTEMTcs_991340;

struct cut_scene_load_sTcs_991340 {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings; // 0xc
    u8 pad10[0x4];
    CUT_LOAD_RIGID_SYSTEMTcs_991340 *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMTcs_991340 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMTcs_991340 *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMTcs_991340 *trigger_system; // 0x24
    i32 relocation_delta;                              // 0x28
    u8 pad2c[0x18];
    struct NUGSCN_sTcs_991340 *scene; // 0x44
    u8 pad48[0x8];
    struct cut_load_character_animation_sTcs_991340 *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct cut_load_trigger_flag_sTcs_991340 {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03;
} CUT_LOAD_TRIGGER_FLAGTcs_991340;

typedef struct cut_load_trigger_owner_sTcs_991340 {
    u8 pad00[0x8];
    i32 count; // 0x8

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRYTcs_991340 *entries;
        CUT_LOAD_TRIGGER_FLAGTcs_991340 *trigger_states;
    }; // 0xc
} CUT_LOAD_TRIGGER_OWNERTcs_991340;

typedef struct cut_load_trigger_state_sTcs_991340 {
    // size 0x4
    u8 state_index;
    u8 pad01[0x3];
} CUT_LOAD_TRIGGER_STATETcs_991340;

typedef struct cut_load_trigger_instance_sTcs_991340 {
    CUT_LOAD_TRIGGER_OWNERTcs_991340 *ownerTcs_991340; // 0x0
    CUT_LOAD_TRIGGER_STATETcs_991340 *states;          // 0x4
} CUT_LOAD_TRIGGER_INSTANCETcs_991340;

typedef struct NUGSCN_sTcs_991340 {
    u8 pad00[0x20c];
} NUGSCNTcs_991340;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef i32 (*StateAnimEvaluate_fn_991340)(STATE_ANIMTcs_991340 *state, u8 *index, u8 *value, f32 frame);

typedef struct instnugcutscene_sTcs_991340 {
    u8 pad00[0x8];
    char name[16];                   // 0x8
    NUMTXTcs_991340 matrix;          // 0x18
    CUT_SCENE_LOADTcs_991340 *scene; // 0x58
    u8 pad5c[0x2c];
    i32 advancing : 1;            // 0x88
    i32 playing : 1;              // 0x88
    i32 paused : 1;               // 0x88
    i32 loop : 1;                 // 0x88
    i32 ping_pong : 1;            // 0x88
    i32 hold_first_frame : 1;     // 0x88
    i32 auto_start : 1;           // 0x88
    i32 own_matrix : 1;           // 0x88
    i32 clip_bounds : 1;          // 0x88
    i32 clip_radius : 1;          // 0x88
    i32 visible : 1;              // 0x88
    i32 suspended : 1;            // 0x88
    i32 ended : 1;                // 0x88
    i32 repeat_count : 5;         // 0x88
    i32 reversed : 1;             // 0x88
    i32 synchro : 8;              // 0x88
    i32 next_stream_ready : 1;    // 0x88
    i32 active_stream_buffer : 1; // 0x88
    i32 streamed : 1;             // 0x88
    i32 skipping : 1;             // 0x88
    u8 pad8c[0x18];
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs_991340 *character_instance; // 0xa4
    u8 pada8[0x4];
    CUT_LOAD_TRIGGER_INSTANCETcs_991340 *trigger_instance; // 0xac
    u8 padb0[0x40];
    u32 allocation_size; // 0xf0
    u8 padf4[0x4];
} INSTNUGCUTSCENETcs_991340;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct cut_load_character_animation_sTcs_991340 {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATIONTcs_991340;

typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_991340(AISYS *systemTcs_991340, struct nuhspecial_s *special);

extern "C" void CutSceneTriggerSysReset(INSTNUGCUTSCENETcs_991340 *instance) {
    CUT_LOAD_TRIGGER_INSTANCETcs_991340 *states = instance->trigger_instance;
    CUT_LOAD_TRIGGER_SYSTEMTcs_991340 *systemTcs_991340 = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < systemTcs_991340->count; ++i) {
        CUT_LOAD_TRIGGER_EVENTTcs_991340 *event = &systemTcs_991340->events[i];
        u8 value;
        CUT_LOAD_TRIGGER_STATETcs_991340 *state = &states->states[i];
        state->state_index = 0;
        if (((StateAnimEvaluate_fn_991340)StateAnimEvaluate)(event->state_animation, &state->state_index, &value, 1.0f) != 0) {
            if (value != 0) {
                states->ownerTcs_991340->trigger_states[event->index].flags |= 1;
            } else {
                states->ownerTcs_991340->trigger_states[event->index].flags &= ~1;
            }
        }
    }
}

// from saga-pc nu2api/cutscene_include.cpp
void instNuGCutSceneCalculateAverageCentre(INSTNUGCUTSCENE *instance, NUMTX *matrix, NUVEC *out) {
    f32 count = 0.0f;
    i32 i;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (instance == NULL || instance->scene == NULL || instance->scene->rigid_system == NULL || instance->rigid_instance->rigids == NULL) {
        return;
    }
    for (i = 0; i < instance->scene->rigid_system->count; ++i) {
        if (NuSpecialExistsFn(&instance->rigid_instance->rigids[i].special) != 0) {
            NUVEC *position = NuSpecialGetPos(&instance->rigid_instance->rigids[i].special);
            out->x += position->x;
            out->y += position->y;
            out->z += position->z;
            count += 1.0;
        }
    }
    if (count > 0.0f) {
        count = 1.0f / count;
        out->x *= count;
        out->y *= count;
        out->z *= count;
    }
    if (matrix != NULL) {
        NuVecMtxTransform(&instance->center, &instance->center, matrix);
    }
}

void instNuGCutSceneAddCleanUpItem(void *handle, i32 enabled) {
    INSTNUGCUTSCENE *instance = g_Defrag_ad7530(handle);
    CUT_CLEANUP_ENTRY *entry;
    entry = g_Defrag_ad7538++;
    entry->handle = handle;
    entry->scene = instance->scene;
    entry->accumulated_duration = instance->accumulated_duration;
    entry->flags = enabled ? 7 : 0;
    ++g_Defrag_ad75d8;
}

struct PrimMtl;
void FUN_006f5b20(u32 a, u32 b, PrimMtl *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

struct Unk006cd140Trigger {
    u8 pad0;
    u8 character; // 0x1
    u8 pad2[0x10 - 2];
};

struct Unk006cd140Node {
    u8 pad0[0x41];
    u8 b41; // 0x41
    u8 pad42[0x50 - 0x42];
    Unk006cd140Trigger *triggers; // 0x50
};

struct Unk006cd140Scene {
    u8 pad00[0x170 - 0x0];
    i32 count;
    u8 pad174[0x184 - 0x174];
    u8 *remap; // 0x17c
};

void SetUnk029f400c(unsigned char a, unsigned char b) {
    g_unk_029f400c = a;
    g_unk_029f400d = b;
}

struct Unk006ce780Trigger {
    const char *name;
    unsigned char pad[0x34 - 4];
};

struct Unk006ce780Defs {
    unsigned char pad[8];
    int count;
    Unk006ce780Trigger *triggers;
};

struct Unk006ce780State {
    unsigned char b0, b1, b2, b3;
};

struct Unk00993240 {
    unsigned char pad[8];
    Unk006ce780Defs *defs;
    Unk006ce780State *states;
};

static f32 CutTriggerFabs(f32 f) {
    u32 b = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&b;
}

union CutVariPtr {
    u32 addr;
    char *char_ptr;
    void *void_ptr;
};

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
extern "C" int sprintf(char *, const char *, ...);

static CUT_SCRIPT_NODE *CutScriptNodeAlloc(i32 type, CutVariPtr *buffer, CUT_SCRIPT_NODE *prev, CUT_SCRIPT_NODE **head) {
    CUT_SCRIPT_NODE *node = NULL;
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    switch (type) {
        case CUTSCRIPT_START:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_PLAY:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_CHAIN:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_REPEAT:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_RESET:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_SET_TRIGGER_FLAG:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_RESET_TRIGGER:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_SET_VISIBILITY:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_IF_PARAM:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x18;
            memset(node, 0, 0x18);
            break;
        case CUTSCRIPT_SET_PARAM:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_IF_TRIGGER_PULLED:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x14;
            memset(node, 0, 0x14);
            break;
        case CUTSCRIPT_ENABLE_TRIGGER:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_PAUSE:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_UNPAUSE:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_APP_COMMAND:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
    }
    node->type = type;
    if (prev != NULL) {
        prev->next = node;
    } else {
        *head = node;
    }
    return node;
}

CUT_SCRIPT_NODE *NuScriptLoadCommands(NUFPAR *fp, CutVariPtr *buffer, i32 unused) {
    CUT_SCRIPT_NODE *head = NULL;
    CUT_SCRIPT_NODE *prev = NULL;
    CUT_SCRIPT_NODE *node;
    while (NuFParGetLine(fp) != 0) {
        NuFParGetWord(fp);
        if (NuStrICmp(fp->word_buf, "ENDSCRIPT") == 0) {
            break;
        }
        if (NuStrICmp(fp->word_buf, "STARTCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_START, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "PLAYCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_PLAY, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            NuFParGetWord(fp);
            if (NuStrICmp(fp->word_buf, "forward") == 0) {
                node->b.value = 1;
            } else if (NuStrICmp(fp->word_buf, "backward") == 0) {
                node->b.value = 0;
            } else {
                ((void (*)(void))Unk_006c8d40)();
            }
        } else if (NuStrICmp(fp->word_buf, "CHAINCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_CHAIN, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "REPEATCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_REPEAT, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            node->b.value = NuFParGetInt(fp);
        } else if (NuStrICmp(fp->word_buf, "RESETCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_RESET, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "PAUSECUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_PAUSE, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "UNPAUSECUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_UNPAUSE, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "SETTRIGGERFLAG") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_SET_TRIGGER_FLAG, buffer, prev, &head);
            prev = node;
            node->a.bytes[0] = (u8)NuFParGetInt(fp);
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
            NuFParGetWord(fp);
            node->a.bytes[1] = NuStrICmp(fp->word_buf, "ON") == 0;
        } else if (NuStrICmp(fp->word_buf, "RESETTRIGGER") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_RESET_TRIGGER, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "SETVISIBILITY") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_SET_VISIBILITY, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
            NuFParGetWord(fp);
            node->a.bytes[0] = NuStrICmp(fp->word_buf, "ON") == 0;
        } else if (NuStrICmp(fp->word_buf, "IFPARAM") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_IF_PARAM, buffer, prev, &head);
            prev = node;
            node->a.param = NuFParGetInt(fp);
            node->b.value = NuFParGetInt(fp);
            node->c = NuScriptLoadCommands(fp, buffer, unused);
            if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
                node->d = NuScriptLoadCommands(fp, buffer, unused);
            }
        } else if (NuStrICmp(fp->word_buf, "SETPARAM") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_SET_PARAM, buffer, prev, &head);
            prev = node;
            node->a.param = NuFParGetInt(fp);
            node->b.value = NuFParGetInt(fp);
        } else if (NuStrICmp(fp->word_buf, "IFTRIGGERPULLED") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            node->b.block = NuScriptLoadCommands(fp, buffer, unused);
            if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
                node->c = NuScriptLoadCommands(fp, buffer, unused);
            }
        } else if (NuStrICmp(fp->word_buf, "IFTRIGGERNOTPULLED") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            node->c = NuScriptLoadCommands(fp, buffer, unused);
            if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
                node->b.block = NuScriptLoadCommands(fp, buffer, unused);
            }
        } else if (NuStrICmp(fp->word_buf, "ENABLETRIGGER") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_ENABLE_TRIGGER, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
            break;
        } else if (NuStrICmp(fp->word_buf, "ENDIF") == 0) {
            break;
        } else if (NuStrICmp(fp->word_buf, "APPCOMMAND") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_APP_COMMAND, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
        }
    }
    return head;
}

i32 NuFParGetWord(NUFPAR *parser);

static CUT_SCRIPT *CutScriptRead(NUFPAR *fp, CutVariPtr *buffer, i32 unused) {
    CUT_SCRIPT *script;
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    script = (CUT_SCRIPT *)buffer->void_ptr;
    buffer->addr += sizeof(CUT_SCRIPT);
    memset(script, 0, sizeof(CUT_SCRIPT));
    NuFParGetWord(fp);
    script->name = buffer->char_ptr;
    buffer->addr += strlen(fp->word_buf) + 1;
    sprintf(script->name, fp->word_buf);
    script->nodes = NuScriptLoadCommands(fp, buffer, unused);
    return script;
}

NUFPAR *NuFParCreate(char *filename);
void NuFParDestroy(NUFPAR *parser);

CUT_SCRIPT *NuScriptSetLoadBuff(char *file, CutVariPtr *buffer, i32 unused) {
    CUT_SCRIPT *head = NULL;
    CUT_SCRIPT *prev = NULL;
    CUT_SCRIPT *script;
    NUFPAR *fp = NuFParCreate(file);
    if (fp != NULL) {
        NuFParGetWord(fp);
        while (NuFParGetLine(fp) != 0) {
            NuFParGetWord(fp);
            if (NuStrICmp(fp->word_buf, "SCRIPT") != 0) {
                continue;
            }
            script = CutScriptRead(fp, buffer, unused);
            if (script == NULL) {
                continue;
            }
            if (prev != NULL) {
                prev->next = script;
                prev = script;
            } else {
                head = script;
                prev = script;
            }
        }
        NuFParDestroy(fp);
        buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    }
    return head;
}

struct CsAppCommand;

void Unk_00992880(CsAppCommand *commands) {
    g_unk00ad75dc = commands;
}

void Unk_00992890(void) {
    g_unk01082dc8 = 0;
}

void Unk_009928a0(void) {
    g_unk01082dc8 = 0;
    g_unk01075ba0 = 0;
}

// Moves the pending trigger sets onto the active list.
void CutTriggerActivatePending(void) {
    while (g_unk01082dc8 != NULL) {
        CUT_TRIGGER_SET *set = g_unk01082dc8;
        g_unk01082dc8 = set->next;
        set->next = g_unk01075ba0;
        if (g_unk01075ba0 != NULL) {
            g_unk01075ba0->prev = set;
        }
        set->prev = NULL;
        g_unk01075ba0 = set;
    }
}

// from saga-pc nu2api/cutscene_include.cpp
CUT_TRIGGER_SET *CutTriggerSetCreate(CUT_TRIGGER_FILE *file, NUGSCN *scene, CUT_SCRIPT *scripts, VARIPTR *buffer, VARIPTR *end,
                                     i32 pending) {
    CUT_TRIGGER_SET *set = NULL;
    CUT_TRIGGER_SET *list;
    i32 i;
    if (file != NULL && scene != NULL && scripts != NULL) {
        buffer->addr = (buffer->addr + 0xf) & ~0xfU;
        set = (CUT_TRIGGER_SET *)buffer->void_ptr;
        buffer->addr += sizeof(CUT_TRIGGER_SET);
        memset(set, 0, sizeof(CUT_TRIGGER_SET));
        if (pending != 0) {
            set->prev = NULL;
            list = g_unk01082dc8;
            set->next = list;
            if (list != NULL) {
                list->prev = set;
            }
            g_unk01082dc8 = set;
        } else {
            set->prev = NULL;
            list = g_unk01075ba0;
            set->next = list;
            if (list != NULL) {
                list->prev = set;
            }
            g_unk01075ba0 = set;
        }
        set->scene = scene;
        set->file = file;
        set->scripts = scripts;
        set->states = (CUT_TRIGGER_STATE *)buffer->void_ptr;
        buffer->addr += file->count * sizeof(CUT_TRIGGER_STATE);
        memset(set->states, 0, file->count * sizeof(CUT_TRIGGER_STATE));
        for (i = 0; i < file->count; ++i) {
            set->states[i].state = file->entries[i].initial_state;
        }
    }
    return set;
}

void CutTriggerSetUnlink(CUT_TRIGGER_SET *set) {
    if (set->next != NULL) {
        set->next->prev = set->prev;
    }
    if (set->prev != NULL) {
        set->prev->next = set->next;
    } else {
        g_unk01075ba0 = set->next;
    }
}

void CutTriggerSetEnable(CUT_TRIGGER_SET *set) {
    set->flags &= ~1;
}

void CutTriggerSetDisable(CUT_TRIGGER_SET *set) {
    set->flags |= 1;
}

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

// from saga-pc nu2api/cutscene_include.cpp
CUT_TRIGGER_FILE *CutTriggerFileLoad(char *path, VARIPTR *buffer, VARIPTR *end) {
    CUT_TRIGGER_FILE *file;
    CUT_TRIGGER_ENTRY *entry;
    CUT_TRIGGER_SHAPE *shape;
    i32 size;
    i32 i;
    i32 j;
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    size = NuFileLoadBuffer(path, buffer->void_ptr, end->addr - buffer->addr);
    if (size == 0) {
        return NULL;
    }
    file = (CUT_TRIGGER_FILE *)buffer->void_ptr;
    buffer->addr += size;
    if (file->version != 1) {
        FUN_006c8d20(path, file->version);
    }
    file->delta = (i32)file - file->delta;
    file->entries = file->entries != NULL ? (CUT_TRIGGER_ENTRY *)((u32)file->entries + file->delta) : NULL;
    if (file->entries != NULL) {
        for (i = 0; i < file->count; ++i) {
            entry = &file->entries[i];
            entry->name = entry->name != NULL ? (char *)((u32)entry->name + file->delta) : NULL;
            entry->shapes = entry->shapes != NULL ? (CUT_TRIGGER_SHAPE *)((u32)entry->shapes + file->delta) : NULL;
            if (entry->shapes != NULL) {
                for (j = 0; j < entry->shape_count; ++j) {
                    shape = &entry->shapes[j];
                    shape->data = shape->data != NULL ? (void *)((u32)shape->data + file->delta) : NULL;
                }
            }
        }
    }
    return file;
}

// from saga-pc nu2api/cutscene_include.cpp
i32 CutTriggerEntryTestMtx(CUT_TRIGGER_ENTRY *entry, NUMTX *mtx, NUVEC *pos, f32 radius) {
    NUMTX inverse;
    NUVEC delta;
    NUVEC local_pos;
    NUVEC extent;
    NUVEC centre;
    NUVEC box_pos;
    NUVEC box_extent;
    NUVEC base;
    CUT_TRIGGER_SHAPE *shape;
    CUT_TRIGGER_SPHERE *sphere;
    CUT_TRIGGER_BOX *box;
    CUT_TRIGGER_CYLINDER *cylinder;
    f32 dist;
    i32 i;
    delta.x = pos->x - mtx->m30;
    delta.y = pos->y - mtx->m31;
    delta.z = pos->z - mtx->m32;
    if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > (entry->radius + radius) * (entry->radius + radius)) {
        return 0;
    }
    if ((entry->flags & 1) != 0) {
        NuMtxInvH(&inverse, mtx);
        NuVecMtxTransform(&local_pos, pos, &inverse);
        extent.x = extent.y = extent.z = radius;
        NuVecMtxTransform(&extent, &extent, &inverse);
        NuVecSub(&extent, &extent, &*(NUVEC *)&inverse.m30);
        extent.x = CutTriggerFabs(extent.x);
        extent.y = CutTriggerFabs(extent.y);
        extent.z = CutTriggerFabs(extent.z);
    }
    for (i = 0; i < entry->shape_count; ++i) {
        shape = &entry->shapes[i];
        switch (shape->type) {
            case 1:
                sphere = (CUT_TRIGGER_SPHERE *)shape->data;
                NuVecMtxTransform(&centre, &sphere->centre, mtx);
                dist = NuVecDistSqr(pos, &centre, &delta);
                if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
                    return 1;
                }
                break;
            case 2:
                box = (CUT_TRIGGER_BOX *)shape->data;
                NuVecMtxTransform(&box_pos, &local_pos, &box->matrix);
                NuVecMtxTransform(&box_extent, &extent, &box->matrix);
                NuVecSub(&box_extent, &box_extent, &*(NUVEC *)&box->matrix.m30);
                box_extent.x = CutTriggerFabs(box_extent.x);
                box_extent.y = CutTriggerFabs(box_extent.y);
                box_extent.z = CutTriggerFabs(box_extent.z);
                if (box_pos.x - box_extent.x > box->max.x || box_pos.x + box_extent.x < box->min.x ||
                    box_pos.y - box_extent.y > box->max.y || box_pos.y + box_extent.y < box->min.y ||
                    box_pos.z - box_extent.z > box->max.z || box_pos.z + box_extent.z < box->min.z) {
                    break;
                }
                return 1;
            case 3:
                cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
                NuVecMtxTransform(&base, &cylinder->base, mtx);
                if (pos->y < base.y - radius || pos->y > base.y + cylinder->height + radius) {
                    break;
                }
                dist = (pos->x - base.x) * (pos->x - base.x) + (pos->z - base.z) * (pos->z - base.z);
                if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

i32 CutTriggerEntryTest(CUT_TRIGGER_ENTRY *entry, NUVEC *pos_in, f32 radius) {
    NUVEC extent;
    CUT_TRIGGER_SPHERE *sphere;
    NUVEC box_extent;
    NUVEC delta;
    NUVEC *pos = pos_in;
    NUVEC local_pos;
    CUT_TRIGGER_SHAPE *shape;
    CUT_TRIGGER_BOX *box;
    CUT_TRIGGER_CYLINDER *cylinder;
    f32 dist;
    i32 i;
    if (pos->x - radius > entry->max.x) {
        return 0;
    }
    if (pos->x + radius < entry->min.x) {
        return 0;
    }
    if (pos->y - radius > entry->max.y) {
        return 0;
    }
    if (pos->y + radius < entry->min.y) {
        return 0;
    }
    if (pos->z - radius > entry->max.z) {
        return 0;
    }
    if (pos->z + radius < entry->min.z) {
        return 0;
    }
    extent.x = extent.y = extent.z = radius;
    for (i = 0; i < entry->shape_count; ++i) {
        shape = &entry->shapes[i];
        switch (shape->type) {
            case 1:
                sphere = (CUT_TRIGGER_SPHERE *)shape->data;
                dist = NuVecDistSqr(pos, &sphere->centre, &delta);
                if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
                    return 1;
                }
                break;
            case 2:
                box = (CUT_TRIGGER_BOX *)shape->data;
                NuVecMtxTransform(&local_pos, pos, &box->matrix);
                NuVecMtxTransform(&box_extent, &extent, &box->matrix);
                NuVecSub(&box_extent, &box_extent, (NUVEC *)&box->matrix.m30);
                box_extent.x = CutTriggerFabs(box_extent.x);
                box_extent.y = CutTriggerFabs(box_extent.y);
                box_extent.z = CutTriggerFabs(box_extent.z);
                if (local_pos.x - box_extent.x > box->max.x || local_pos.x + box_extent.x < box->min.x ||
                    local_pos.y - box_extent.y > box->max.y || local_pos.y + box_extent.y < box->min.y ||
                    local_pos.z - box_extent.z > box->max.z || local_pos.z + box_extent.z < box->min.z) {
                    break;
                }
                return 1;
            case 3:
                cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
                if (pos->y < cylinder->base.y - radius || pos->y > cylinder->height + cylinder->base.y + radius) {
                    break;
                }
                dist =
                    (pos->x - cylinder->base.x) * (pos->x - cylinder->base.x) + (pos->z - cylinder->base.z) * (pos->z - cylinder->base.z);
                if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

// from saga-pc nu2api/cutscene_include.cpp
i32 CutTriggerSetTest(CUT_TRIGGER_SET *set, char *name, NUVEC *pos, f32 radius, i32 include_hidden) {
    CUT_TRIGGER_FILE *file = set->file;
    NUGSCN *gscene;
    CUT_TRIGGER_ENTRY *entry;
    nuinstance_s *instance;
    i32 i;
    for (i = 0; i < file->count; ++i) {
        if (NuStrICmp(file->entries[i].name, name) == 0) {
            entry = &file->entries[i];
            gscene = set->scene;
            switch (entry->kind) {
                case 1:
                    if ((entry->flags & 8) != 0 && include_hidden == 0) {
                        break;
                    }
                    if (entry->scene_instance >= 0) {
                        instance = &gscene->instances[entry->scene_instance];
                        if ((instance->flags & 1) == 0) {
                            break;
                        }
                        if (instance->animation != NULL) {
                            if (CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos, radius) != 0) {
                                return 1;
                            }
                        } else if (CutTriggerEntryTestMtx(entry, &instance->mtx, pos, radius) != 0) {
                            return 1;
                        }
                    } else if (CutTriggerEntryTest(entry, pos, radius) != 0) {
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}

void Unk_009931c0(void) {
}

// Sets or clears bit (bit - 1) of flags2 on the entry whose item is named key.
void SetUnk006ce710Flag(Unk009931d0 *o, const char *key, int bit, int set) {
    Unk006ce710Table *t = o->table;
    for (int i = 0; i < t->count; i++) {
        if (NuStrICmp(t->items[i].name, key) == 0) {
            unsigned char m = (unsigned char)(1 << (bit - 1));
            if (set) {
                o->entries[i].flags2 |= m;
            } else {
                o->entries[i].flags2 &= ~m;
            }
            return;
        }
    }
}

void CutTriggerEnable(Unk00993240 *cs, const char *name) {
    Unk006ce780Defs *d = cs->defs;
    int i;
    for (i = 0; i < d->count; i++) {
        if (NuStrICmp(d->triggers[i].name, name) == 0) {
            cs->states[i].b2 = 0xff;
            return;
        }
    }
}

int CutTriggerIsPulled(Unk00993240 *cs, const char *name) {
    Unk006ce780Defs *d = cs->defs;
    int i;
    for (i = 0; i < d->count; i++) {
        if (NuStrICmp(d->triggers[i].name, name) == 0) {
            return cs->states[i].b3 & 1;
        }
    }
    return 0;
}

void CutTriggerPull(Unk00993240 *cs, const char *name) {
    Unk006ce780Defs *d = cs->defs;
    int i;
    for (i = 0; i < d->count; i++) {
        if (NuStrICmp(d->triggers[i].name, name) == 0) {
            cs->states[i].b3 |= 1;
            return;
        }
    }
}

struct CutSceneFixView {
    i32 version;
    i32 string_delta;
    char pad8[4];
    char *strings;
    void *camera_system;
    void *rigid_system;
    void *character_system;
    void *locator_system;
    char *bounds;
    void *trigger_system;
};
struct CutCamFixAnim;
struct CutCamFixState;

struct CutCamFixSys {
    char pad0[4];
    void *cameras;
    CutCamFixAnim *animation;
    CutCamFixState *state_animation;
    char pad10[0x1c - 0x10];
    CutCamFixAnim *focus_animation;
    CutCamFixState *focus_state_animation;
};

static void CutCameraFixPtrs(CutSceneFixView *scene, i32 string_delta, i32 relocation_delta, i32 mode);
extern "C" int NuFileExtConvert(char *dest, char *path, int size);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
bool IsUnk0094c0bbSet(void);
void NuStrSubstituteString(char *dst, char *src, char *search, char *replacement);

static void CutCameraFixPtrs(CutSceneFixView *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CutCamFixSys *system;
    if (scene->camera_system != NULL) {
        system = (CutCamFixSys *)((u32)scene->camera_system + string_delta);
        scene->camera_system = system;
        system->cameras = system->cameras ? (void *)((u32)system->cameras + string_delta) : NULL;
        if (relocation_delta != 0) {
            if ((scene->version & 0xff) >= 5) {
                if (system->focus_animation != NULL) {
                    system->focus_animation =
                        (CutCamFixAnim *)FUN_0072c390((struct AnimFixHdr0072c390 *)system->focus_animation, relocation_delta, mode, 0);
                }
                system->focus_state_animation =
                    (CutCamFixState *)StateAnimFixPtrs((STATE_ANIM *)system->focus_state_animation, relocation_delta);
            }
            if (system->animation != NULL) {
                system->animation =
                    (CutCamFixAnim *)FUN_0072c390((struct AnimFixHdr0072c390 *)system->animation, relocation_delta, mode, 0);
            }
            system->state_animation = (CutCamFixState *)StateAnimFixPtrs((STATE_ANIM *)system->state_animation, relocation_delta);
        }
    }
}

// Returns a pointer to flags3 of the matched entry; falls off the end if none.
unsigned char *ResetUnk006ce710Entry(Unk009931d0 *o, const char *key) {
    if (o) {
        Unk006ce710Table *t = o->table;
        for (int i = 0; i < t->count; i++) {
            if (NuStrICmp(t->items[i].name, key) == 0) {
                o->entries[i].flags2 = t->items[i].value_a;
                unsigned char *p = &o->entries[i].flags3;
                *p &= ~1;
                return p;
            }
        }
    }
    // NOLINTNEXTLINE(clang-diagnostic-return-type)
}

static void NuGCutSceneFixPtrs(CutSceneFixView *scene, i32 relocation_delta, i32 mode) {
    scene->strings = scene->strings ? (char *)((u32)scene->strings + scene->string_delta) : 0;
    if (scene->camera_system != 0) {
        CutCameraFixPtrs(scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->locator_system != 0) {
        CutLocatorFixPtrs((CutLocScene *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->rigid_system != 0) {
        CutRigidFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->character_system != 0) {
        CutCharacterFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->trigger_system != 0) {
        CutTriggerFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta);
    }
    scene->bounds = scene->bounds ? (char *)((u32)scene->bounds + scene->string_delta) : 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gcutscn(f32 *v, f32 a, i32 i) {
    v[2] = NuFabs(a);
    v[3] = NuFdiv(a, v[4]);
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Set(v, a, a, a, a);
}

struct CutSceneView_ced80 {
    char pad0[0x14];
    void *rigid_system;
};

void CutSceneRigidFixUpExtra(void *scene, void *gscene);

struct CutFixView {
    i32 version;
    char pad4[0x10];
    void *rigid_system;
    void *character_system;
    void *locator_system;
    char pad20[4];
    TfSys *trigger_system;
    char pad28[0x1c];
    void *scene;
    void *extra_scene;
};

// (CutSceneRigidFixUp defined above)
void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page);

struct Unk006c9ca0Out {
    u32 w0;
    u32 data;
    u32 w8;
    u32 wc;
};

// Stand-in for 0x006c9ca0 (lives in unk_006c8f30.cpp): gives FUN_006cedc0 its
// register convention.
static Unk006c9ca0Out *Unk_006c9ca0(i32 *count, u32 *arena) {
    Unk006c9ca0Out *out = 0;
    if (count != 0 && *count != 0) {
        if (arena != 0) {
            out = (Unk006c9ca0Out *)((*arena + 0xf) & 0xfffffff0);
            *arena = (u32)(out + 1);
            out->w0 = 0;
            out->data = 0;
            out->w8 = 0;
            out->wc = 0;
            *arena = (*arena + 0xf) & 0xfffffff0;
            out->data = *arena;
            *arena += *count * 4;
            memset((void *)out->data, 0, *count * 4);
        } else {
            out = (Unk006c9ca0Out *)g_unk00ad7584->Alloc(0x10, 1, CUT_SOURCE_FILE, 0xbb4);
            out->data = (u32)g_unk00ad7584->Alloc(*count * 4, 1, CUT_SOURCE_FILE, 0xbb5);
        }
    }
    return out;
}

INSTNUGCUTSCENE *g_unk00ad74d0;

void instNuGCutSceneStart(INSTNUGCUTSCENE *);

struct Unk6cf0c0Hdr {
    char pad0[9];
    char f9;
};

struct Unk6cf0c0 {
    char pad0[0x58];
    i32 f58;
    i32 f5c;
    char pad1[0x88 - 0x60];
    u32 f88;
    u32 f8c;
    f32 f90;
    f32 f94;
    f32 f98;
    Unk6cf0c0Hdr *f9c;
    i32 fa0;
    i32 fa4;
    i32 fa8;
    i32 fac;
    i32 fb0;
    i32 fb4;
};

static void CutCameraSysStart(CUT_LOAD_CAMERA_INSTANCE *state, CUT_LOAD_CAMERA_SYSTEM *system) {
    u32 i;
    state->state_index = 0;
    state->camera_index = system->starting_camera;
    state->next_target_index = 0;
    for (i = 0; i < (u32)system->count; ++i) {
        CUT_LOAD_CAMERA_STATE *camera_state = &state->states[i];
        camera_state->flags &= ~2;
        camera_state->event_index = 0;
    }
}

static void CutTriggerSysStart(INSTNUGCUTSCENE *instance);

void instNuGCutSceneStart(INSTNUGCUTSCENE *instance);

void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward);

// Stand-in for 0x006c9c40 (lives in unk_006c8f30.cpp): gives the
// instNuGCutScene matrix setters its register convention.
static void NuGCutSceneUpdateMtx(INSTNUGCUTSCENE *instance, NUMTX *matrix) {
    CUT_SCENE_LOAD *scene = instance->scene;
    if (scene->bounds != NULL) {
        instance->center.x = (f32)((scene->bounds->max.x + scene->bounds->min.x) * 0.5);
        instance->center.y = (f32)((scene->bounds->max.y + scene->bounds->min.y) * 0.5);
        instance->center.z = (f32)((scene->bounds->max.z + scene->bounds->min.z) * 0.5);
    } else {
        instance->center.x = 0.0f;
        instance->center.y = 0.0f;
        instance->center.z = 0.0f;
    }
    if (matrix != NULL) {
        NuVecMtxTransform(&instance->center, &instance->center, matrix);
    }
}

struct CsNode;

struct CsNode {
    CsNode *next;
    i32 type;

    union {
        char *name;
        i8 bytes[2];
        i32 param;
    } a;

    union {
        char *name;
        i32 value;
        CsNode *block;
    } b;

    CsNode *c;
    CsNode *d;
};

struct CsSet {
    char pad0[0x18];
    i8 params[32];
};

struct CsInstance {
    char pad0[0x58];
    void *scene;
    char pad5c[0x88 - 0x5c];

    union {
        u32 flags_88;

        struct {
            u32 flags_88_low : 13;
            i32 repeat_count : 5;
        };
    };

    char pad8c[0xb0 - 0x8c];
    CsInstance *chained_instance;
};

struct CsSpecialInst {
    char pad0[0x44];
    u32 flags;
};

struct CsSpecial {
    char pad0[0x40];
    CsSpecialInst *instance;
};

struct CsHandle {
    void *scene;
    CsSpecial *special;
    void *display_special;
};
struct ActInst *instNuGCutSceneFindActive(char *name);
void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward);
i32 instNuGCutSceneSwapBuffers(Unk006c9a80Obj *instance, i32 force);
char *NuStrStr(char *haystack, const char *needle);

// Stand-in for 0x006c8d50 (lives elsewhere, a bare ret): lets
// instNuGCutSceneServiceLoad keep values in caller-saved registers across it.
static void Unk_006c8d50(...) {
}

void copyAnims(CUT_SCENE_LOAD *target, CUT_SCENE_LOAD *source);
void CutSceneSwapStreamAsset(struct SwInstance *instance);

// Queues the other stream buffer for loading; inlined in the original.
static inline i32 instNuGCutSceneSwapBuffers(INSTNUGCUTSCENE *instance, i32 force) {
    if ((instance->flags_8c & 0x80) != 0 && force == 0) {
        Unk_006c8d50(instance->scene->filename);
        return 0;
    }
    if (instance->pending_stream.void_ptr != 0) {
        Unk_006c8d50(instance->scene->filename);
        return 0;
    }
    if ((instance->flags_88 & 0x10000000) != 0) {
        instance->flags_88 &= ~0x10000000;
        instance->pending_stream.void_ptr = instance->stream_buffer_1;
    } else {
        instance->flags_88 |= 0x10000000;
        instance->pending_stream.void_ptr = instance->stream_buffer_0;
    }
    Unk_006c8d50(instance->scene->filename);
    return 1;
}

// The extern "C" NuFsign (0x00688fe0): this TU already has the header's static
// copy at global scope.
namespace CutGlobal {
    extern "C" f32 NuFsign(f32 value);
}

void NuMtxToQuat(NUMTX *m, NUQUAT *out);
void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
int NuAnimNumNodes(void *animation);
struct Unk0072d640Anim;
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix);

void FUN_006cf820(INSTNUGCUTSCENE *instance, f32 frame);

struct CutNUMTL {
    char pad0[0x74];
    i16 texture_id; // 0x74
    char pad76[0xa];
    f32 delta_u; // 0x80
    f32 delta_v; // 0x84
};
typedef struct CutNUMTL NUMTL;

typedef struct nuhgobj_texture_anim_s { // size 0x20
    char *name;                         // 0x00
    u32 unknown_04;                     // 0x04
    i16 *frames;                        // 0x08
    i16 frame_count;                    // 0x0c
    i16 unknown_0e;                     // 0x0e
    NUMTL *material;                    // 0x10
    u8 unknown_14[12];                  // 0x14
} CUT_HGOBJ_TEXTURE_ANIM;

struct NUHGOBJ_EVAL {
    u8 unknown_0[0xc];                // 0x00
    NUMTL **materials;                // 0x0c
    u8 unknown_10[0x64 - 0x10];       // 0x10
    CUT_HGOBJ_TEXTURE_ANIM *textures; // 0x64
};

void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices);
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);
void NuMtlUpdate(numtl_s *mtl);

int NuStrNICmp(const char *a, const char *b, int n);

void FUN_006d0ba0(INSTNUGCUTSCENE *owner, struct CutDrawLocatorSys *sys, struct CutDrawLocatorInst *state, struct CutDrawLocator *loc,
                  f32 frame, NUMTX *parent, i32 paused);

struct CutLocType_s {
    char *name;         // 0x0
    u8 flags;           // 0x4
    u8 pad5;            // 0x5
    u16 function_index; // 0x6
    u32 pad8;           // 0x8
};

struct CutLocSys_s {
    char *locators;      // 0x0
    CutLocType_s *types; // 0x4
    u8 count;            // 0x8
};

struct CutLocScene_s {
    char pad0[0x1c];
    CutLocSys_s *locator_system;
};

struct CutLocStates_s {
    char *locators;
};

struct INSTNUGCUTSCENE_V {
    char pad0[0x18];
    char matrix[0x40];
    CutLocScene_s *scene; // 0x58
    char pad5c[0x88 - 0x5c];
    u32 flags_88;
    char pad8c[0xa8 - 0x8c];
    CutLocStates_s *locator_instance;
};

void FUN_006d0ba0(INSTNUGCUTSCENE *owner, struct CutDrawLocatorSys *sys, struct CutDrawLocatorInst *state, struct CutDrawLocator *loc,
                  f32 frame, NUMTX *parent, i32 paused);

struct CutLocLocator_s {
    char matrix[0x40];
    nuvec_s pivot; // 0x40
    char pad4c[4];
    void *animation; // 0x50
    u32 pad54;
    u8 flags;      // 0x58
    u8 type_index; // 0x59
    char pad5a[0xa];
};

struct CutLocState_s {
    f32 frame; // 0x0
    i32 index; // 0x4
};

struct CutRigidAnim_s;

struct CutRigid_s {
    char pad0[0x50];
    void *state_animation; // 0x50
    u32 pad54;
    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 pad5b;
};

struct CutRigidSys_s {
    CutRigid_s *rigids; // 0x0
    u16 count;          // 0x4
};

struct CutRigidObject_s {
    nuhspecial_s special; // 0x0
    u8 state_index;       // 0xc
    u8 visible;           // 0xd
    u8 pade[2];
};

struct CutRigidObjects_s {
    CutRigidObject_s *rigids;
};

struct CutRigidScene_s {
    char pad0[0x14];
    CutRigidSys_s *rigid_system; // 0x14
    u32 pad18;
    CutLocSys_s *locator_system; // 0x1c
};

struct CutLocStateList_s {
    CutLocState_s *locators;
};

struct CutRigidInst_s {
    char pad0[0x18];
    numtx_s matrix;         // 0x18
    CutRigidScene_s *scene; // 0x58
    char pad5c[0x88 - 0x5c];
    u32 flags_88;
    u32 flags_8c;
    char pad90[0xa0 - 0x90];
    CutRigidObjects_s *rigid_instance; // 0xa0
    u32 pada4;
    CutLocStateList_s *locator_instance; // 0xa8
    char padac[0xe8 - 0xac];
    f32 alpha; // 0xe8
};

i32 StateAnimEvaluate(struct TfAnim *animation, u8 *idx, u8 *out, f32 t);
extern "C" void NuSpecialSetVisibility(void *special, int visible);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void NuGCutRigidCalcMtx(struct cut_load_rigid_s *rigid, f32 frame, NUMTX *matrix);
void NuSpecialSetDrawMtx(nuhspecial_s *special, numtx_s *matrix);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

void FUN_006d0ce0(void *inst_p, f32 frame, i32 paused);

static __declspec(noinline) void FUN_006d0e90(void *inst, f32 frame) {
    FUN_006d0ce0(inst, frame, 0);
}

// Keeps FUN_006d0e90 alive and static until its caller is matched.
void Unk_InlineUser_006d0e90(void *inst, f32 frame) {
    FUN_006d0e90(inst, frame);
}

struct CutEndScene_s {
    char pad0[8];
    f32 f8;
    char padc[0x14 - 0xc];
    i32 i14;
    char pad18[4];
    void *i1c;
};

struct CutEndInst_s {
    char pad0[0x58];
    CutEndScene_s *scene;
    char pad5c[0x88 - 0x5c];
    u32 flags_88;
    u32 flags_8c;
    f32 f90;
    f32 f94;
    char pad98[4];
    u8 *p9c;
    char pada0[4];
    i32 ia4;
    void *ia8;
};

void FUN_006d0ce0(void *inst, f32 t, i32 a);
void CutSceneEndCharactersPC(struct EndCharInstance *owner, f32 frame);

extern u8 ForcePlayEndFrame;
void instNuGCutSceneEndButNotSystems(struct Unk006c93b0CutScene *cs);

struct StEndVoice_s {
    u8 unknown_00[0x80];
    f32 first;
    f32 second;
};

struct StEndOwner_s {
    u8 unknown_00[0xc];
    StEndVoice_s **voices;
};

struct StEndSound_s {
    StEndOwner_s *owner;
    u8 unknown_04[4];
    i16 active;
    u16 third_voice;
    u8 unknown_0c[2];
    u16 first_voice;
    u16 second_voice;
};

struct StEndLoc_s {
    u8 unknown_00[0x58];
    u8 flags;
    u8 type_index;
    u8 unknown_5a[0xa];
};

struct StEndType_s {
    char *name;
    u8 flags;
    u8 unknown_05;
    u16 function_index;
    u32 unknown_08;
};

struct StEndSys_s {
    StEndLoc_s *locators;
    StEndType_s *types;
    u8 count;
};

struct StEndState_s {
    f32 frame;

    union {
        i32 index;
        StEndSound_s *sound;
    } effect;
};

struct StEndStates_s {
    StEndState_s *locators;
};

// Stand-in for 0x006ca890 (lives in gcutscn.cpp): gives FUN_006d1200 its
// register convention (system in edi).
static void FUN_006ca890(StEndStates_s *instance, StEndSys_s *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        StEndState_s *state = &instance->locators[i];
        StEndLoc_s *locator;
        StEndType_s *type;
        state->frame = 0.0f;
        locator = &system->locators[i];
        type = &system->types[locator->type_index];
        if ((type->flags & 0x8) != 0) {
            StEndSound_s *sound = state->effect.sound;
            StEndOwner_s *owner;
            if (sound->active != 0 && (owner = sound->owner) != NULL) {
                StEndVoice_s *voice;
                if (sound->first_voice != 0) {
                    voice = owner->voices[sound->first_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->second_voice != 0) {
                    voice = owner->voices[sound->second_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->third_voice != 0) {
                    voice = owner->voices[sound->third_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
            }
        } else if ((type->flags & 0x1) != 0) {
            if ((locator->flags & 0x20) != 0 && state->effect.index > -1) {
                DebFreeInstantly(&state->effect.index);
            }
        } else if ((type->flags & 0x10) != 0) {
            if ((*(void (*(*))(i32)) & ReleaseLocatorVfxFn) != NULL) {
                (*(void (*(*))(i32)) & ReleaseLocatorVfxFn)(state->effect.index);
            }
            state->effect.index = -1;
            state->frame = 0.0f;
        }
    }
}
struct CutUpdateInst_s;

void FUN_006cf820(instnugcutscene_s *instance, f32 frame);

struct CutDrawScene_s {
    char pad0[8];
    f32 duration;
};

struct CutDrawInst_s {
    char pad0[0x58];
    CutDrawScene_s *scene; // 0x58
    char pad5c[0x88 - 0x5c];
    u32 flags_88;
    u32 flags_8c;
    f32 current_frame; // 0x90
    f32 render_frame;  // 0x94
    char pad98[4];
    void *camera_instance;    // 0x9c
    void *rigid_instance;     // 0xa0
    void *character_instance; // 0xa4
    void *locator_instance;   // 0xa8
    void *trigger_instance;   // 0xac
};

// The cutscene instance and its scene as the per-frame update sees them.
struct CutTrigEvent_s {
    i16 index; // 0x0
    u8 pad2[6];
    void *state_animation; // 0x8
};

struct CutTrigSystem_s {
    i32 count;
    CutTrigEvent_s *events;
};

struct CutTrigState_s {
    u8 state_index;
};

struct CutTrigFlag_s {
    u16 pad0;
    u8 flags; // 0x2
    u8 pad3;
};

struct CutTrigOwner_s {
    u8 pad0[0xc];
    CutTrigFlag_s *trigger_states; // 0xc
};

struct CutTrigInst_s {
    CutTrigState_s *states; // 0x0
    CutTrigOwner_s *owner;  // 0x4
};

struct CutUpdateScene_s {
    i32 version; // 0x00
    u8 pad4[4];
    f32 duration; // 0x08
    u8 padc[0x24 - 0xc];
    CutTrigSystem_s *trigger_system; // 0x24
    u8 pad28[4];
    char *filename; // 0x2c
    u8 pad30[0x38 - 0x30];
    u32 flags; // 0x38, 1 = streamed, 4 = has sfx, 8 = stream pending
    u8 pad3c[4];
    u8 last_stream; // 0x40
};

enum CutInstFlag_e {
    CUT_INST_ADVANCING = 0x1,
    CUT_INST_PLAYING = 0x2,
    CUT_INST_PAUSED = 0x4,
    CUT_INST_LOOP = 0x8,
    CUT_INST_PING_PONG = 0x10,
    CUT_INST_HOLD_FIRST_FRAME = 0x20,
    CUT_INST_AUTO_START = 0x40,
    CUT_INST_VISIBLE = 0x400,
    CUT_INST_SUSPENDED = 0x800,
    CUT_INST_ENDED = 0x1000,
    CUT_INST_REVERSE = 0x40000,
    CUT_INST_NEXT_STREAM_READY = 0x8000000,
    CUT_INST_STREAM_BUFFER_1 = 0x10000000,
    CUT_INST_STREAMED = 0x20000000,
    CUT_INST_SKIPPING = 0x40000000
};

enum CutPlayFlag_e {
    CUT_PLAY_SKIPPABLE = 0x10,
    CUT_PLAY_SFX_FIXUP = 0x20,
    CUT_PLAY_HOLD_LAST_FRAME = 0x40,
    CUT_PLAY_STREAM_LOADING = 0x80,
    CUT_PLAY_LOCK_PLAYER = 0x200,
    CUT_PLAY_STREAM_SKIP = 0x400,
    CUT_PLAY_CAMERA_CHANGED = 0x1000
};

struct CutUpdateInst_s {
    CutUpdateInst_s *next; // 0x00
    u8 pad4[0x18 - 4];
    f32 matrix[16];                // 0x18
    CutUpdateScene_s *scene;       // 0x58
    CutUpdateScene_s *saved_scene; // 0x5c
    f32 center[3];                 // 0x60
    f32 bounds_min[3];             // 0x6c
    f32 bounds_max[3];             // 0x78
    f32 radius_squared;            // 0x84

    union {
        u32 flags_88; // CutInstFlag_e

        struct {
            u32 advancing : 1;        // 0x1
            u32 playing : 1;          // 0x2
            u32 paused_flag : 1;      // 0x4
            u32 loop : 1;             // 0x8
            u32 ping_pong : 1;        // 0x10
            u32 hold_first_frame : 1; // 0x20
            u32 auto_start : 1;       // 0x40
            u32 flags_88_bits_7_9 : 3;
            u32 visible : 1;              // 0x400
            u32 suspended : 1;            // 0x800
            u32 ended : 1;                // 0x1000
            i32 repeat_count : 5;         // 0x88:13
            u32 reverse : 1;              // 0x40000
            u32 synchro : 8;              // 0x88:19
            u32 next_stream_ready : 1;    // 0x8000000
            i32 active_stream_buffer : 1; // 0x88:28
            u32 streamed : 1;             // 0x20000000
            u32 skipping : 1;             // 0x40000000
            u32 flags_88_bit_31 : 1;
        };
    };

    union {
        u32 flags_8c; // CutPlayFlag_e

        struct {
            i32 skip_frames : 4;
            u32 skippable : 1;       // 0x10
            u32 sfx_fixup : 1;       // 0x20
            u32 hold_last_frame : 1; // 0x40
            u32 stream_loading : 1;  // 0x80
            u32 flags_8c_bit_8 : 1;
            u32 lock_player : 1; // 0x200
            u32 stream_skip : 1; // 0x400
            u32 flags_8c_bit_11 : 1;
            u32 camera_changed : 1; // 0x1000
        };
    };

    f32 current_frame;                       // 0x90
    f32 render_frame;                        // 0x94
    f32 rate;                                // 0x98
    void *camera_instance;                   // 0x9c
    void *rigid_instance;                    // 0xa0
    void *character_instance;                // 0xa4
    void *locator_instance;                  // 0xa8
    CutTrigInst_s *trigger_instance;         // 0xac
    CutUpdateInst_s *chained_instance;       // 0xb0
    void (*end_callback)(CutUpdateInst_s *); // 0xb4
    u32 pad_b8;
    void *stream_buffers[2]; // 0xbc
    u8 padc4[0xd8 - 0xc4];
    u16 skip_countdown; // 0xd8
    u8 padda[5];
    u8 stream_index;               // 0xdf
    f32 accumulated_duration;      // 0xe0
    f32 elapsed;                   // 0xe4
    f32 alpha;                     // 0xe8
    void *volatile pending_stream; // 0xec, volatile in saga-pc's header too
    u8 padf0[4];
    CutUpdateInst_s *queued_stream_instance; // 0xf4
};

struct SwInstance;

struct HoldInst {
    void Hold();
};

numtx_s *NuCameraGetMtx(void);
void instNuGCutSceneStart(instnugcutscene_s *instance);
void Unk_006c8d50(i32 unused);
void copyAnims(cut_scene_load_s *target, cut_scene_load_s *source);
void CutSceneSwapStreamAsset(SwInstance *instance);

void FUN_006cf820(instnugcutscene_s *instance, f32 frame);

struct SwBounds {
    f32 min[3];
};

struct SwClipScene {
    u8 pad0[0x20];
    SwBounds *bounds;
};

struct SwClipInstance {
    u8 pad0[0x18];
    f32 matrix[16];
    SwClipScene *scene;
    u8 pad5c[4];
    f32 center[3];
    u8 pad6c[0x84 - 0x6c];
    f32 radius_squared;
    u32 flags;
};

f32 DistSqrToUnk716a80(nuvec_s *a);
i32 NuCameraClipTestExtents(nuvec_s *b, nuvec_s *min, numtx_s *mtx, f32 r, i32 z);

// Stand-in for 0x0098e7f0 (lives in unk_006c8f30.cpp): gives FUN_006d14e0 its
// register convention (instance in esi).
static void instNuGCutSceneClipTest(SwClipInstance *instance) {
    SwClipScene *scene = instance->scene;
    instance->flags |= 0x400;
    if (scene->bounds == NULL) {
        return;
    }
    if ((instance->flags & 0x200) != 0) {
        f32 distance = DistSqrToUnk716a80((nuvec_s *)instance->center);
        if (distance > instance->radius_squared) {
            instance->flags &= ~0x400;
            return;
        }
    }
    if ((instance->flags & 0x100) != 0) {
        if ((instance->flags & 0x80) != 0) {
            if (NuCameraClipTestExtents((nuvec_s *)scene->bounds, (nuvec_s *)scene->bounds->min, (numtx_s *)instance->matrix, 0.0f, 0) ==
                0) {
                instance->flags &= ~0x400;
            }
        } else if (NuCameraClipTestExtents((nuvec_s *)scene->bounds, (nuvec_s *)scene->bounds->min, (numtx_s *)&numtx_identity, 0.0f, 0) ==
                   0) {
            instance->flags &= ~0x400;
        }
    }
}

// Queues the other stream buffer for loading; 0 if a load is still pending.
static inline i32 CutSceneSwapStreamBuffers(CutUpdateInst_s *instance, i32 force) {
    if ((instance->flags_8c & CUT_PLAY_STREAM_LOADING) != 0 && force == 0) {
        Unk_006c8d50((i32)instance->scene->filename);
        return 0;
    }
    if (instance->pending_stream != NULL) {
        Unk_006c8d50((i32)instance->scene->filename);
        return 0;
    }
    if ((instance->flags_88 & CUT_INST_STREAM_BUFFER_1) != 0) {
        instance->flags_88 &= ~CUT_INST_STREAM_BUFFER_1;
        instance->pending_stream = instance->stream_buffers[1];
    } else {
        instance->flags_88 |= CUT_INST_STREAM_BUFFER_1;
        instance->pending_stream = instance->stream_buffers[0];
    }
    Unk_006c8d50((i32)instance->scene->filename);
    return 1;
}

i32 AnyNodeFlagged(void);

struct CutDtorNode_s {
    CutDtorNode_s *next; // 0x0
    CutDtorNode_s *prev; // 0x4
};

struct CutDtorSub_s {
    char pad0[0x10];
    i32 *p10;
    u16 *p14;
    u16 *p18;
    u8 *p1c;
    char pad20[4];
    i32 *p24;
};

struct CutDtorInst_s {
    CutDtorNode_s link;
    char pad8[0x58 - 8];
    CutDtorSub_s *sub58;
    CutDtorSub_s *sub5c;
    char pad60[0x88 - 0x60];
    u32 flags88;
    u32 flags8c;
    char pad90[0x9c - 0x90];
    i32 *p9c;
    i32 **pa0;
    i32 **pa4;
    i32 **pa8;
    i32 *pac;
};

struct CutRenderScene_s {
    char pad0[8];
    f32 f8;
};

struct CutRenderInst_s {
    char pad0[0x58];
    CutRenderScene_s *scene;
    char pad5c[0x88 - 0x5c];
    u32 flags_88;
    u32 flags_8c;
    f32 f90;
    f32 f94;
    char pad98[8];
    i32 ia0;
    i32 ia4;
    i32 ia8;
};

struct CutCleanupScene_s {
    u32 magic;        // 0x00
    i32 string_delta; // 0x04
    u8 pad8[0x18 - 8];
    i32 i18; // 0x18
    u8 pad1c[0x28 - 0x1c];
    i32 relocation_delta; // 0x28
    u8 pad2c[0x58 - 0x2c];
    u32 loaded_size; // 0x58
};

struct CutCleanupInst_s {
    u8 pad0[0xe0];
    f32 accumulated_duration; // 0xe0
};

static __forceinline CutCleanupScene_s *CutSceneRelocate(CutCleanupScene_s *source, u32 *cursor) {
    *cursor = (*cursor + 3) & ~3;
    CutCleanupScene_s *relocated = (CutCleanupScene_s *)*cursor;
    i32 delta = (i32)relocated - (i32)source;
    if (delta != 0) {
        source->string_delta = delta;
        source->relocation_delta = delta;
        NuMemCpy(relocated, source, source->loaded_size);
        NuGCutSceneFixPtrs((CutSceneFixView *)relocated, delta, 1);
    }
    *cursor += relocated->loaded_size;
    return relocated;
}

extern unsigned char g_unk_029f400c;

extern unsigned char g_unk_029f400d;

/* cut_load_locator_type_s.flags: what drives the locators of the type, from
 * CutSceneLocatorFixUp and the locator update, which take the first bit set in
 * this order: DEBRIS, FUNCTION, VFX, SFX, LOOK_AT. */
#define CUTLOCATOR_DEBRIS 0x1  /* a debris effect by name (LookupDebrisEffectPage) */
#define CUTLOCATOR_LOOK_AT 0x8 /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10    /* a visual effect (LookupLocatorVfxFn) */

/* CUT_LOAD_RIGID.flags */
#define CUTRIGID_VISIBLE 0x1   /* the state animation's visibility when it is instanced and found */
#define CUTRIGID_INSTANCED 0x2 /* NuGCutRigidForceInstanced */
#define CUTRIGID_FOUND 0x4     /* the fix-up found its special in the scene */

/* cut_scene_load_s.flags, from the cut scene loader and the stream code; 0x2
 * (kept over a reload) is not named yet. */

/* cut_script_node_s.type: the cut scene script command each node holds
 * (NuScriptLoadCommands keywords). */

struct CUT_LOOKAT_LOCATOR_INFO;

void FUN_00991be0(Unk006cd140Scene *scene, Unk006cd140Node *node, i32 index) {
    g_unk_029f400c = node->b41;
    if (g_unk_029f400c != 0) {
        g_unk_029f400d = 0;
        i32 character = node->triggers[index].character;
        if ((u32)character <= 0xfe) {
            i32 id = scene->remap[character];
            if (id >= 0 && id < scene->count) {
                g_unk_029f400d = (u8)id;
            }
        }
    }
}
