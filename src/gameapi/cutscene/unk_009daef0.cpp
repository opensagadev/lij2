// from lb1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/nu3d/nuspecial.h"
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

typedef struct cut_load_rigid_instance_s { // size 0x10
    nuhspecial_s special;                  // 0x0
    u8 state_index;                        // 0xc
    u8 visible;                            // 0xd
    u8 unknown_0e[2];                      // 0xe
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

typedef struct cut_script_node_s CUT_SCRIPT_NODE;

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

typedef struct cut_load_character_animation_s { // size 0x10
    u32 character_id;                           // 0x0
    void *animation;                            // 0x4
    u8 unknown_08[8];                           // 0x8
} CUT_LOAD_CHARACTER_ANIMATION;

extern i32 (*LookupLocatorVfxFn)(char *);

extern GCutsceneCallback g_cutsceneCallback_ad75a0;
struct GCutscene;
typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);

// Sequence header: items pointer, then a 16-bit count.
struct GCutsceneSeq {
    void *items;
    unsigned short count;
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

struct nugscn_s;
struct nugscn_s;
struct cut_load_character_animation_s;
struct cut_load_locator_instance_system_s;
struct ANI3_HEADER;
struct cut_load_locator_instance_s;
struct instnugcutscene_s;
struct nuhspecial_s;
#ifdef __cplusplus

#endif

#ifdef __cplusplus

#endif

#ifdef __cplusplus

#endif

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

i32 LookupDebrisEffectPage(char *name, i32 page);

void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page);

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

typedef void (*EndCharEvalFn)(void *, void *, void *, void *, f32);

typedef void (*CutCharacterCreateFn)(CUT_LOAD_CHARACTER *, CUT_LOAD_CHARACTER_INSTANCE *, VARIPTR *);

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

// Tail-calls the callback (jmp) with the argument written back to the slot.
void NuGCutSceneDestroy(GCutscene *cs) {
    if (cs->field_18 != 0 && g_cutsceneCallback_ad75a0 != 0) {
        g_cutsceneCallback_ad75a0(cs);
    }
}

// (CutSceneRigidFixUp defined above)
void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page);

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

void instNuGCutSceneSetTranslation(INSTNUGCUTSCENE *instance, nuvec_s *translation) {
    instance->flags_88 |= 0x80;
    NuMtxSetTranslation(&instance->matrix, translation);
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}

void instNuGCutSceneTranslate(INSTNUGCUTSCENE *instance, nuvec_s *translation) {
    if ((instance->flags_88 & 0x80) == 0) {
        instance->flags_88 |= 0x80;
        NuMtxSetIdentity(&instance->matrix);
    }
    NuMtxTranslate(&instance->matrix, translation);
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}

void instNuGCutSceneSetMtx(INSTNUGCUTSCENE *instance, NUMTX *mtx) {
    instance->flags_88 |= 0x80;
    instance->matrix = *mtx;
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}

void instNuGCutSceneRotateY(INSTNUGCUTSCENE *instance, i32 angle) {
    instance->flags_88 |= 0x80;
    NuMtxRotateY(&instance->matrix, angle);
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}

// The extern "C" NuFsign (0x00688fe0): this TU already has the header's static
// copy at global scope.
namespace CutGlobal {
    extern "C" f32 NuFsign(f32 value);
}

CUT_SCENE_LOAD *RelocateCutScene(CUT_SCENE_LOAD *source, VARIPTR *buffer) {
    CUT_SCENE_LOAD *scene;
    i32 delta;
    buffer->addr = (buffer->addr + 3) & ~3;
    scene = (CUT_SCENE_LOAD *)buffer->void_ptr;
    delta = (i32)scene - (i32)source;
    if (delta != 0) {
        source->string_delta = delta;
        source->relocation_delta = delta;
        NuMemCpy(scene, source, source->loaded_size);
        NuGCutSceneFixPtrs((CutSceneFixView *)scene, delta, 1);
    }
    buffer->addr += scene->loaded_size;
    return scene;
}
