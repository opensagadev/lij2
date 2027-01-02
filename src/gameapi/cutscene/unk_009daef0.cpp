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

typedef struct instnugcutscene_s {
    // size 0x104
    struct instnugcutscene_s *next;
    // 0x00
    struct instnugcutscene_s *previous;
    // 0x04
    char name[16];
    // 0x08
    NUMTX matrix;
    // 0x18
    CUT_SCENE_LOAD *scene;
    // 0x58
    CUT_SCENE_LOAD *saved_scene;
    // 0x5c
    NUVEC center;
    // 0x60
    NUVEC bounds_min;
    // 0x6c
    NUVEC bounds_max;
    // 0x78
    f32 radius_squared;

    // 0x84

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

    f32 current_frame;
    u8 pad94[0x98 - 0x94];
    // 0x90
    f32 render_frame;
    // 0x94
    f32 rate;
    u8 pada0[0xa8 - 0xa0];
    // 0x98
    CUT_LOAD_CAMERA_INSTANCE *camera_instance;
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;
    // 0xac
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;
    // 0xb0
    struct cut_load_locator_instance_system_s *locator_instance;
    // 0xb4
    CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;
    // 0xb8
    struct instnugcutscene_s *chained_instance;
    // 0xbc
    void (*end_callback)(struct instnugcutscene_s *);
    // 0xc0
    u32 unknown_b8;

    // 0xc4

    union { // size 0x8

        struct {                   // size 0x8
            void *stream_buffer_0; // 0xbc
            void *stream_buffer_1; // 0xc0
        };

        void *stream_buffers[2];
    };
    struct nugscn_s *scene_owner;
    // 0xd0
    CUT_LOAD_TRIGGER_OWNER *extra_scene_owner;
    // 0xd4
    u8 unknown_cc[12];
    // 0xd8
    u16 skip_countdown;
    // 0xe4
    u8 unknown_da[5];
    // 0xe6
    u8 stream_index;
    // 0xeb
    f32 accumulated_duration;
    // 0xec
    f32 elapsed;
    // 0xf0
    f32 alpha;
    // 0xf4
    volatile VARIPTR pending_stream;
    // 0xf8
    u32 allocation_size;
    // 0xfc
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

// from lb1 gameapi/cutscene/gcutscn.cpp
#include <xmmintrin.h>
#include <float.h>
typedef struct cut_load_character_instance_system_sLb1 CUT_LOAD_CHARACTER_INSTANCE_SYSTEMLb1;
typedef struct cut_load_character_system_sLb1 CUT_LOAD_CHARACTER_SYSTEMLb1;
typedef struct cut_load_locator_system_sLb1 CUT_LOAD_LOCATOR_SYSTEMLb1;
struct GCutscene;
struct SwCharSys;
struct SwLocSys;
struct Unk006c9a80Obj;
struct numtl_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct numtx_s;

typedef struct nugscn_sLb1 {
    u8 pad00[0x8];
    struct nutexdim_s **textures; // 0x8
    struct numtl_s **materials;   // 0xc
    u8 pad10[0x1fc];
} NUGSCNLb1;

struct nugscn_sLb1;

struct nuvec_sLb1;

void NuVecMtxTransform(struct nuvec_sLb1 *out, struct nuvec_sLb1 *v, struct numtx_s *m);

void NuVecMtxTransform(NUVECLb1 *out, NUVECLb1 *v, NUMTX *m);
typedef struct nuvec_sLb1 NUVECLb1;
typedef struct nugscn_sLb1 NUGSCNLb1;
typedef struct cut_scene_load_sLb1 CUT_SCENE_LOADLb1;

typedef struct instnugcutscene_sLb1 {
    u8 pad00[0x8];
    char name[16]; // 0x8
    u8 pad18[0x40];
    CUT_SCENE_LOADLb1 *scene;       // 0x58
    CUT_SCENE_LOADLb1 *saved_scene; // 0x5c
    u8 pad60[0x28];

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

    union { // size 0x4
        u32 flags_8c;

        struct {                        // size 0x4
            i32 skip_frames : 4;        // 0x8c:0
            u32 flags_8c_bits_4_12 : 9; // 0x8c:4
            i32 flags_8c_bit_13 : 1;    // 0x8c:13
            u32 flags_8c_bit_14 : 1;    // 0x8c:14
        };
    }; // 0x8c

    f32 current_frame; // 0x90
    u8 pad94[0x8];
    f32 rate; // 0x98
    u8 pad9c[0x4];
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEMLb1 *character_instance; // 0xa4
    u8 pada8[0x20];

    union { // size 0x8

        struct {                   // size 0x8
            void *stream_buffer_0; // 0xbc
            void *stream_buffer_1; // 0xc0
        };

        void *stream_buffers[2];
    }; // 0xbc

    u8 padd0[0x1b];
    u8 stream_index; // 0xeb
    u8 padec[0x4];
    f32 elapsed; // 0xf0
    u8 padf4[0x4];
    volatile VARIPTR pending_stream; // 0xf8
    u8 padfc[0x8];
} INSTNUGCUTSCENELb1;

struct cut_scene_load_sLb1 {
    u8 pad00[0x8];
    f32 duration; // 0x8
    u8 pad0c[0xc];
    CUT_LOAD_CHARACTER_SYSTEMLb1 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMLb1 *locator_system;     // 0x1c
    u8 pad20[0xc];
    char *filename;         // 0x2c
    void *stream_buffer_0;  // 0x30
    void *stream_buffer_1;  // 0x34
    u32 flags;              // 0x38
    i32 stream_buffer_size; // 0x3c
    u8 last_stream;         // 0x40
    u8 pad41[0x3];
    struct nugscn_sLb1 *scene; // 0x44
    u8 pad48[0x14];
};

extern i32 g_unk00ed33a0;
extern struct instnugcutscene_s volatile *g_cutSceneLoadingInstance;

static void Unk_006c8d50Lb1(...) {
}

struct instnugcutscene_sLb1;

struct SwScene {
    u8 pad00[0x18];
    SwCharSys *character_system; // 0x18
    SwLocSys *locator_system;    // 0x1c
    u8 pad20[0xc];
    u32 filename;        // 0x2c
    u32 stream_buffer_0; // 0x30
    u32 stream_buffer_1; // 0x34
    u32 flags;           // 0x38
};

struct SwInstance {
    u8 pad00[0x58];
    SwScene *scene;       // 0x58
    SwScene *saved_scene; // 0x5c
    u8 pad60[0x28];
    i32 pad_bits : 28;            // 0x88
    i32 active_stream_buffer : 1; // 0x88
    u8 pad8c[0x30];
    SwScene *stream_buffers[2]; // 0xbc
};

void CutSceneSwapStreamAsset(SwInstance *instance);
void copyAnims(struct cut_scene_load_s *, struct cut_scene_load_s *);
typedef void (*copyAnims_fn)(CUT_SCENE_LOADLb1 *target, CUT_SCENE_LOADLb1 *source);
i32 instNuGCutSceneSwapBuffersLb1(Unk006c9a80Obj *o, i32 arg);
void instNuGCutSceneStart(struct instnugcutscene_s *);
typedef void (*instNuGCutSceneStart_fn)(INSTNUGCUTSCENELb1 *);
i32 instNuGCutSceneSwapBuffersLb1(Unk006c9a80Obj *instance, i32 force);
void CutSceneSwapStreamAsset(struct SwInstance *instance);

static inline i32 instNuGCutSceneSwapBuffersLb1(INSTNUGCUTSCENELb1 *instance, i32 force) {
    if ((instance->flags_8c & 0x80) != 0 && force == 0) {
        Unk_006c8d50Lb1(instance->scene->filename);
        return 0;
    }
    if (instance->pending_stream.void_ptr != 0) {
        Unk_006c8d50Lb1(instance->scene->filename);
        return 0;
    }
    if ((instance->flags_88 & 0x10000000) != 0) {
        instance->flags_88 &= ~0x10000000;
        instance->pending_stream.void_ptr = instance->stream_buffer_1;
    } else {
        instance->flags_88 |= 0x10000000;
        instance->pending_stream.void_ptr = instance->stream_buffer_0;
    }
    Unk_006c8d50Lb1(instance->scene->filename);
    return 1;
}

void FUN_009db590(INSTNUGCUTSCENELb1 *instance, f32 elapsed) {
    if (instance->stream_index == instance->saved_scene->last_stream) {
        instance->current_frame = (f32)(instance->scene->duration - 1.0);
    }
    instance->current_frame -= instance->rate * elapsed;
    if ((*(INSTNUGCUTSCENELb1 **)&g_cutSceneLoadingInstance) != 0) {
        return;
    }
    if (instance->stream_index == instance->saved_scene->last_stream - 1) {
        instNuGCutSceneSwapBuffersLb1(instance, 0);
        if (g_unk00ed33a0 < 2) {
            ((copyAnims_fn)copyAnims)(instance->scene, (CUT_SCENE_LOADLb1 *)instance->stream_buffers[instance->active_stream_buffer & 1]);
        } else {
            CutSceneSwapStreamAsset((struct SwInstance *)instance);
        }
        instance->stream_index = instance->scene->last_stream;
        ((instNuGCutSceneStart_fn)instNuGCutSceneStart)(instance);
        instance->current_frame = (f32)(instance->scene->duration - 1.0);
    } else {
        instance->stream_index = (u8)(instance->scene->last_stream - 1);
        if ((instance->flags_88 & 0x10000000) != 0) {
            instance->pending_stream.void_ptr = instance->stream_buffer_0;
        } else {
            instance->pending_stream.void_ptr = instance->stream_buffer_1;
        }
        (*(INSTNUGCUTSCENELb1 **)&g_cutSceneLoadingInstance) = instance;
    }
}

struct SwInstance;

// from lb1 gameapi/cutscene/gcutscn.cpp
typedef struct cut_load_character_system_sLb1_9dbd70 CUT_LOAD_CHARACTER_SYSTEMLb1_9dbd70;
struct GCutscene;
struct numtl_s;

typedef struct nuvec_sLb1_9dbd70 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_9dbd70;

struct numtx_s;

typedef struct nugscn_sLb1_9dbd70 {
    u8 pad00[0x8];
    struct nutexdim_s **textures; // 0x8
    struct numtl_s **materials;   // 0xc
    u8 pad10[0x1fc];
} NUGSCNLb1_9dbd70;

struct nugscn_sLb1_9dbd70;
i32 NuStrICmp(const char *a, const char *b);

struct nuvec_sLb1_9dbd70;

void NuVecMtxTransform(struct nuvec_sLb1_9dbd70 *out, struct nuvec_sLb1_9dbd70 *v, struct numtx_s *m);

void NuVecMtxTransform(NUVECLb1_9dbd70 *out, NUVECLb1_9dbd70 *v, NUMTX *m);
typedef struct nuvec_sLb1_9dbd70 NUVECLb1_9dbd70;
typedef struct nugscn_sLb1_9dbd70 NUGSCNLb1_9dbd70;

typedef struct cut_load_locator_type_sLb1_9dbd70 {
    // size 0xc
    char *name;
    u8 flags; // 0x4
    u8 pad05;
    u16 function_index; // 0x6
    u8 pad08[0x4];
} CUT_LOAD_LOCATOR_TYPELb1_9dbd70;

typedef struct cut_load_locator_system_sLb1_9dbd70 {
    u8 pad00[0x4];
    CUT_LOAD_LOCATOR_TYPELb1_9dbd70 *types; // 0x4
    u8 pad08;
    u8 type_count; // 0x9
    u8 pad0a[0x2];
} CUT_LOAD_LOCATOR_SYSTEMLb1_9dbd70;

typedef struct cut_scene_load_sLb1_9dbd70 CUT_SCENE_LOADLb1_9dbd70;

struct cut_locator_function_entry_s {
    // size 0x14
    char *name;
    u8 pad04[0x10];
};

typedef struct cut_locator_function_entry_s CUT_LOCATOR_FUNCTION_ENTRY;

struct cut_scene_load_sLb1_9dbd70 {
    u8 pad00[0x8];
    f32 duration; // 0x8
    u8 pad0c[0xc];
    CUT_LOAD_CHARACTER_SYSTEMLb1_9dbd70 *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMLb1_9dbd70 *locator_system;     // 0x1c
    u8 pad20[0xc];
    char *filename;         // 0x2c
    void *stream_buffer_0;  // 0x30
    void *stream_buffer_1;  // 0x34
    u32 flags;              // 0x38
    i32 stream_buffer_size; // 0x3c
    u8 last_stream;         // 0x40
    u8 pad41[0x3];
    struct nugscn_sLb1_9dbd70 *scene; // 0x44
    u8 pad48[0x14];
};

extern i32 (*LookupLocatorVfxFn)(char *);
extern i32 CutSceneLookupAllDebrisPages;
extern u16 (*NuCutSceneRequestSFX)(char *);
extern CUT_LOCATOR_FUNCTION_ENTRY *CutSceneLocatorFunctions;

static void Unk_006c8d40(...) {
}

struct cut_locator_function_entry_s;
extern cut_locator_function_entry_s *CutSceneLocatorFunctions;
extern int NuStrICmp(const char *a, const char *b);

#define CUTLOCATOR_DEBRISLb1_9dbd70 0x1 /* a debris effect by name (LookupDebrisEffectPage) */

#define CUTLOCATOR_FUNCTION 0x2 /* a locator function by name (CutFindLocatorFunction) */

#define CUTLOCATOR_SFX 0x4 /* a sound (NuCutSceneRequestSFX, NuCutSceneSFXUpdate) */

#define CUTSCENE_HAS_SFX 0x4 /* a locator type requested a sound */

static i32 CutFindLocatorFunction(char *name) {
    i32 i = 0;
    if (CutSceneLocatorFunctions != NULL) {
        for (; CutSceneLocatorFunctions[i].name != NULL; ++i) {
            if (NuStrICmp(name, CutSceneLocatorFunctions[i].name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

i32 LookupDebrisEffectPage(char *name, i32 page);
int LookupDebrisEffect(char *);
typedef i32 (*LookupDebrisEffect_fn)(char *name, char page);
char *NuStrRChr(char *s, char c);

void CutSceneLocatorFixUp(struct cut_scene_load_s *scene_, i32 page) {
    CUT_SCENE_LOADLb1_9dbd70 *scene = (CUT_SCENE_LOADLb1_9dbd70 *)scene_;
    CUT_LOAD_LOCATOR_SYSTEMLb1_9dbd70 *system = scene->locator_system;
    u32 i;
    for (i = 0; i < system->type_count; ++i) {
        CUT_LOAD_LOCATOR_TYPELb1_9dbd70 *type = &system->types[i];
        if ((type->flags & CUTLOCATOR_DEBRISLb1_9dbd70) != 0) {
            if (CutSceneLookupAllDebrisPages != 0) {
                type->function_index = (u16)LookupDebrisEffectPage(type->name, page);
            } else {
                type->function_index = (u16)((LookupDebrisEffect_fn)LookupDebrisEffect)(type->name, page);
            }
        } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
            type->function_index = (u16)CutFindLocatorFunction(type->name);
        } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
            if (LookupLocatorVfxFn != NULL) {
                char *underscore = NuStrRChr(type->name, '_');
                if (underscore != NULL && underscore[1] >= '0' && underscore[1] <= '9') {
                    *underscore = 0;
                }
                type->function_index = (u16)LookupLocatorVfxFn(type->name);
            } else {
                type->function_index = 65535;
            }
        } else if ((type->flags & CUTLOCATOR_SFX) != 0 && NuCutSceneRequestSFX != NULL) {
            type->function_index = (u16)NuCutSceneRequestSFX(type->name);
            if (type->function_index != 65535) {
                scene->flags |= CUTSCENE_HAS_SFX;
            }
        }
        if (type->function_index == 65535) {
            Unk_006c8d40(type->name);
        }
    }
}

void CutSceneLocatorFixUp(struct cut_scene_load_s *, int);

// from saga-pc nu2api/cutscene_include.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <stdio.h>
typedef struct cut_load_camera_system_sTcs CUT_LOAD_CAMERA_SYSTEMTcs;
typedef struct cut_load_locator_system_sTcs CUT_LOAD_LOCATOR_SYSTEMTcs;
typedef struct cut_load_rigid_system_sTcs CUT_LOAD_RIGID_SYSTEMTcs;
typedef struct cut_load_trigger_system_sTcs CUT_LOAD_TRIGGER_SYSTEMTcs;
struct NUANIM_TIME2;
struct NUHGOBJ_JOINT_OVERRIDE;
typedef struct cut_load_focus_target_sTcs CUT_LOAD_FOCUS_TARGETTcs;
typedef struct cut_load_sound_state_sTcs CUT_LOAD_SOUND_STATETcs;
struct numtx_sTcs;
typedef f32 (*NuVecNorm_fn_9dbe60)(NUVEC *out, NUVEC *input);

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

typedef void (*NuVec4MtxRotateVU0_fn_9dbe60)(struct nuvec4_s *, struct nuvec4_s *, struct numtx_s *);
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);
typedef void (*NuVec4MtxRotateVU0_fn)(NUVEC4Tcs *, NUVEC4Tcs *, struct numtx_sTcs *);
struct numtl_s;
struct NUGSCN_s;
struct NUVEC4Tcs;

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

typedef void (*NuMtxMulVU0_fn_9dbe60)(struct numtx_s *, struct numtx_s *, struct numtx_s *);
typedef void (*NuMtxMulVU0_fn)(NUMTXTcs *result, NUMTXTcs *left, NUMTXTcs *right);
typedef void (*NuMtxMul_fn_9dbe60)(struct numtx_s *, struct numtx_s *, struct numtx_s *);
typedef void (*NuMtxMul_fn)(NUMTXTcs *matrix, NUMTXTcs *left, NUMTXTcs *right);
typedef void (*NuMtxPreTranslate_fn_9dbe60)(struct numtx_s *, struct nuvec_s *);
typedef void (*NuMtxPreTranslate_fn)(NUMTXTcs *matrix, NUVEC *translation);
typedef void (*NuMtxTranspose_fn_9dbe60)(struct numtx_s *, struct numtx_s *);
typedef void (*NuMtxTranspose_fn)(NUMTXTcs *out, NUMTXTcs *source);

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct NUANIMDATA2Tcs {
    // size 0x14
    DWA_FRAME_HEADER header;
    u8 pad04[0x10];
} NUANIMDATA2Tcs;

struct ANI3_HEADERTcs;
struct CUT_LOOKAT_STATETcs;
struct NUANIMDATA2_SKELETALTcs;
struct NUHGOBJ_EVALTcs;
struct cut_load_locator_instance_sTcs;
struct instnugcutscene_sTcs;
typedef struct cut_scene_load_sTcs CUT_SCENE_LOADTcs;
typedef struct cut_load_character_sTcs CUT_LOAD_CHARACTERTcs;
typedef struct cut_load_character_instance_sTcs CUT_LOAD_CHARACTER_INSTANCETcs;
typedef struct cut_load_locator_sTcs CUT_LOAD_LOCATORTcs;
typedef void (*instGetLookAtLocatorInfo_fn_9dbe60)(struct LkInstance *, struct LkState *);
void instGetLookAtLocatorInfo(LkInstance *instance, LkState *state);
typedef void (*instGetLookAtLocatorInfo_fn)(struct instnugcutscene_sTcs *, struct CUT_LOOKAT_STATETcs *);
typedef void (*CutGetJointOverrideMatrix_fn_9dbe60)(struct HgObjView *, int, struct numtx_s *);
void CutGetJointOverrideMatrix(HgObjView *hierarchy, i32 index, NUMTX *matrix);
typedef void (*CutGetJointOverrideMatrix_fn)(struct NUHGOBJ_EVALTcs *, i32, NUMTXTcs *);
#define CUTLOC_PIVOTTcs 0x4

typedef struct cut_load_locator_sTcs {
    u8 pad00[0x40];
    NUVEC pivot; // 0x40
    u8 pad4c[0x4];
    struct NUANIMDATA2_SKELETALTcs *animation; // 0x50
    u8 pad54[0x4];
    u8 flags; // 0x58
    u8 pad59[0xb];
} CUT_LOAD_LOCATORTcs;

struct cut_load_character_sTcs {
    u8 pad00[0x44];
    struct NUANIMDATA2_SKELETALTcs *animation; // 0x44
    struct ANI3_HEADERTcs *face_animation;     // 0x48
    struct NUANIMDATA2Tcs *extra_animation;    // 0x4c
    u8 pad50[0x4];

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATORTcs *pointer;
    } locator; // 0x54

    f32 animation_rate; // 0x58
    u8 flags;           // 0x5c
    u8 animation_index; // 0x5d
    u8 pad5e[0x6];
};

struct cut_load_character_instance_sTcs {
    u8 pad00[0x1f88];
    f32 frame_a; // 0x1f88
    u8 pad1f8c[0x4];
    u8 flags; // 0x1f90
    u8 pad1f91[0x3];
};

typedef struct cut_load_character_system_sTcs {
    CUT_LOAD_CHARACTERTcs *characters; // 0x0
    u16 count;                         // 0x4
    u8 pad06[0x2];
} CUT_LOAD_CHARACTER_SYSTEMTcs;

struct cut_scene_load_sTcs {
    // size 0x5c
    i32 version;
    u8 pad04[0x4];
    f32 duration; // 0x8
    u8 pad0c[0x4];
    CUT_LOAD_CAMERA_SYSTEMTcs *camera_system;       // 0x10
    CUT_LOAD_RIGID_SYSTEMTcs *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEMTcs *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEMTcs *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEMTcs *trigger_system; // 0x24
    u8 pad28[0x4];
    char *filename; // 0x2c
    u8 pad30[0x4];
    void *stream_buffer_1;   // 0x34
    u32 streamed : 1;        // 0x38
    u32 double_buffered : 1; // 0x38
    u32 has_sfx : 1;         // 0x38
    u32 stream_pending : 1;  // 0x38
    i32 stream_buffer_size;  // 0x3c
    u8 pad40[0x4];
    struct NUGSCN_s *scene; // 0x44
    u8 pad48[0x14];
};

typedef struct cut_load_character_instance_system_sTcs {
    CUT_LOAD_CHARACTER_INSTANCETcs *characters;
} CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs;

typedef struct cut_load_locator_instance_sTcs {
    // size 0x8
    f32 frame;

    union { // size 0x4
        i32 index;
        CUT_LOAD_FOCUS_TARGETTcs *focus;
        CUT_LOAD_SOUND_STATETcs *sound;
    } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCETcs;

struct nutexdim_s;

typedef struct NUGSCN_s {
    u8 pad00[0x8];
    struct nutexdim_s **textures; // 0x8
    struct numtl_s **materials;   // 0xc
    u8 pad10[0x1fc];
} NUGSCNTcs;

typedef struct numtl_s {
    // size 0x2c4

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

    u8 pad02[0x72];
    i16 texture_id; // 0x74
    u8 pad76[0xa];
    f32 delta_u; // 0x80
    f32 delta_v; // 0x84
    u8 pad88[0x238];
    u16 version; // 0x2c0
    u8 pad2c2[0x2];
} NUMTLTcs;

typedef void (*NuMtlUpdate_fn_9dbe60)(NUMTLTcs *);
void NuMtlUpdate(numtl_s *mtl);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct ANI3_HEADERTcs {
    // size 0x3c
    i32 magic;
    u8 pad04[0x6];
    u16 frame_count; // 0xa
    u8 pad0c[0x30];
} ANI3_HEADERTcs;

typedef struct nutexdim_s {
    u8 pad00[0x28];
} NUTEXDIM;

typedef struct NUANIMDATA2_SKELETALTcs {
    // size 0x18
    NUANIMDATA2Tcs prefix;
    u8 pad14[0x4];
} NUANIMDATA2_SKELETALTcs;

typedef struct NUHGOBJ_TEXTURE_ANIMTcs {
    u8 pad00[0x8];
    i16 *frames;     // 0x8
    i16 frame_count; // 0xc
    u8 pad0e[0x2];
    struct numtl_s *material; // 0x10
    u8 pad14[0xc];
} NUHGOBJ_TEXTURE_ANIMTcs;

typedef struct NUHGOBJ_EVALTcs {
    u8 pad00[0x14];
    struct numtl_s **materials; // 0x14
    u8 pad18[0x54];
    NUHGOBJ_TEXTURE_ANIMTcs *textures; // 0x6c
    u8 pad70[0x154];
} NUHGOBJ_EVALTcs;

typedef struct instnugcutscene_sTcs {
    u8 pad00[0x5c];
    CUT_SCENE_LOADTcs *scene; // 0x5c
    u8 pad60[0x2c];
    i32 advancing : 1;            // 0x8c
    i32 playing : 1;              // 0x8c
    i32 paused : 1;               // 0x8c
    i32 loop : 1;                 // 0x8c
    i32 ping_pong : 1;            // 0x8c
    i32 hold_first_frame : 1;     // 0x8c
    i32 auto_start : 1;           // 0x8c
    i32 own_matrix : 1;           // 0x8c
    i32 clip_bounds : 1;          // 0x8c
    i32 clip_radius : 1;          // 0x8c
    i32 visible : 1;              // 0x8c
    i32 suspended : 1;            // 0x8c
    i32 ended : 1;                // 0x8c
    i32 repeat_count : 5;         // 0x8c
    i32 reversed : 1;             // 0x8c
    i32 synchro : 8;              // 0x8c
    i32 next_stream_ready : 1;    // 0x8c
    i32 active_stream_buffer : 1; // 0x8c
    i32 streamed : 1;             // 0x8c
    i32 skipping : 1;             // 0x8c
    i32 skip_frames : 4;          // 0x90
    i32 skippable : 1;            // 0x90
    i32 sfx_fixup : 1;            // 0x90
    i32 hold_last_frame : 1;      // 0x90
    i32 stream_loading : 1;       // 0x90
    i32 disable_loading : 1;      // 0x90
    i32 lock_player : 1;          // 0x90
    i32 stream_skip : 1;          // 0x90
    i32 release_sound : 1;        // 0x90
    i32 camera_changed : 1;       // 0x90
    u8 pad94[0x1c];
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEMTcs *character_instance; // 0xb0
    u8 padb4[0x14];

    union { // size 0x8

        struct {                   // size 0x8
            void *stream_buffer_0; // 0xbc
            void *stream_buffer_1; // 0xc0
        };

        void *stream_buffers[2];
    }; // 0xbc

    u8 padd0[0xc];
    f32 elapsed; // 0xdc
    u8 pade0[0xb];
    u8 stream_index; // 0xeb
    u8 padec[0xc];
    volatile VARIPTR load_buffer; // 0xf8
} INSTNUGCUTSCENETcs;

typedef float *(*NuGCutLocatorCalcMtx_fn_9dbe60)(struct cut_load_locator_s *, float, struct numtx_s *, struct NUANIM_TIME2 *);
f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time);
typedef f32 *(*NuGCutLocatorCalcMtx_fn)(struct cut_load_locator_sTcs *, f32, NUMTXTcs *, struct NUANIM_TIME2 *);
void NuGCutCharAnimProcess(struct cut_load_character_s *, float, struct numtx_s *, int *, unsigned int *, float *, float *, float *, int *);
typedef void (*NuGCutCharAnimProcess_fn)(struct cut_load_character_sTcs *, f32, NUMTXTcs *, i32 *, u32 *, f32 *, f32 *, f32 *, i32 *);
#pragma pack(push, 1)
#pragma pack(pop)

#define NU_FABS_STORE(destination, source)                                                                                                 \
    do {                                                                                                                                   \
        union {                                                                                                                            \
            f32 value;                                                                                                                     \
            u32 bits;                                                                                                                      \
        } storage;                                                                                                                         \
        u32 bits;                                                                                                                          \
        storage.value = (source);                                                                                                          \
        bits = storage.bits;                                                                                                               \
        bits &= 0x7fffffff;                                                                                                                \
        storage.bits = bits;                                                                                                               \
        (destination) = storage.value;                                                                                                     \
    } while (0)

struct NUANIMDATA2Tcs;
void NuHGobjEvalAnim2(struct NUHGOBJ_EVAL *, struct ANI3_HEADER *, float, int, struct NUHGOBJ_JOINT_OVERRIDE *, struct numtx_s *);
typedef void (*NuHGobjEvalAnim2_fn)(NUHGOBJ_EVALTcs *, ANI3_HEADERTcs *, f32, i32, NUHGOBJ_JOINT_OVERRIDE *, struct numtx_sTcs *);
extern "C" f32 NuTrigTable[32768];

typedef struct CUT_LOOKAT_LOCATOR_INFO {
    u8 pad00[0x5c];
    u8 joint;              // 0x5c
    u8 material;           // 0x5d
    u8 secondary_material; // 0x5e
    u8 pad5f;
} CUT_LOOKAT_LOCATOR_INFO;

typedef struct CUT_LOOKAT_STATETcs {
    // size 0x18
    NUHGOBJ_EVALTcs *hierarchy;
    f32 blend;              // 0x4
    u16 character;          // 0x8
    u16 material;           // 0xa
    u16 texture;            // 0xc
    u16 secondary_material; // 0xe
    u8 pad10[0x2];
    u16 joint;                        // 0x12
    CUT_LOOKAT_LOCATOR_INFO *locator; // 0x14
} CUT_LOOKAT_STATETcs;

extern "C" void CutSceneLocatorLookAtUpdate(CUT_LOAD_LOCATOR_INSTANCETcs *instance, CUT_LOAD_LOCATORTcs *locator, f32 frame,
                                            NUMTXTcs *parent, INSTNUGCUTSCENETcs *owner) {
    CUT_LOOKAT_STATETcs *state;
    NUHGOBJ_EVALTcs *hierarchy;
    NUMTLTcs *eye_material;
    CUT_LOAD_CHARACTERTcs *character;
    CUT_LOAD_CHARACTER_INSTANCETcs *character_instance;
    NUMTLTcs *material;
    NUMTXTcs character_matrix;
    NUMTXTcs joint_offset;
    NUMTXTcs joint_world;
    NUMTXTcs inverse;
    NUMTXTcs matrices[256];
    NUVEC4Tcs direction;
    NUVEC4Tcs local_direction;
    f32 *values;
    NUVEC4Tcs position;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 amount;
    f32 limit;
    f32 dx;
    f32 dy;
    i32 visible;
    i32 first;
    i32 second;
    i32 minimum_frame = 0;
    i32 selected_frame;
    u32 animation_index;
    f32 animation_rate;
    f32 blend;
    f32 start;
    i32 layers;
    if (locator->animation->prefix.header.magic < 0x414e4934 || locator->animation->prefix.header.magic > 0x414e4935) {
        return;
    }
    state = (CUT_LOOKAT_STATETcs *)instance->effect.index;
    ((instGetLookAtLocatorInfo_fn)((instGetLookAtLocatorInfo_fn_9dbe60)instGetLookAtLocatorInfo))(owner, state);
    if (state->character == 0 || state->hierarchy == NULL) {
        return;
    }
    hierarchy = state->hierarchy;
    values = ((NuGCutLocatorCalcMtx_fn)((NuGCutLocatorCalcMtx_fn_9dbe60)NuGCutLocatorCalcMtx))(locator, frame, matrices, NULL);
    if ((locator->flags & CUTLOC_PIVOTTcs) != 0) {
        ((NuMtxPreTranslate_fn)((NuMtxPreTranslate_fn_9dbe60)NuMtxPreTranslate))(matrices, &locator->pivot);
    }
    if (parent != NULL) {
        ((NuMtxMul_fn)((NuMtxMul_fn_9dbe60)NuMtxMul))(matrices, matrices, parent);
    }
    position.x = matrices[0].m30;
    position.y = matrices[0].m31;
    position.z = matrices[0].m32;
    // rounds half away from zero.
    first = values[3] < 0.0f ? (i32)((f64)values[3] - 0.5) : (i32)((f64)values[3] + 0.5);
    // rounds half away from zero.
    second = values[4] < 0.0f ? (i32)((f64)values[4] - 0.5) : (i32)((f64)values[4] + 0.5);
    if (state->secondary_material != 0) {
        if (first != 0) {
            character = &owner->scene->character_system->characters[state->character - 1];
            character_instance = &owner->character_instance->characters[state->character - 1];
            ((NuGCutCharAnimProcess_fn)NuGCutCharAnimProcess)(character, character_instance->frame_a, &character_matrix, &visible,
                                                              &animation_index, &animation_rate, &blend, &start, &layers);
            if (visible == 0) {
                return;
            }
            ((NuHGobjEvalAnim2_fn)NuHGobjEvalAnim2)(hierarchy, character->face_animation, character_instance->frame_a, 0, NULL, matrices);
            ((CutGetJointOverrideMatrix_fn)((CutGetJointOverrideMatrix_fn_9dbe60)CutGetJointOverrideMatrix))(hierarchy, state->joint - 1,
                                                                                                             &joint_offset);
            ((NuMtxMulVU0_fn)((NuMtxMulVU0_fn_9dbe60)NuMtxMulVU0))(&joint_world, &joint_offset, &matrices[state->joint - 1]);
            ((NuMtxMulVU0_fn)((NuMtxMulVU0_fn_9dbe60)NuMtxMulVU0))(&joint_world, &joint_world, &character_matrix);
            direction.x = joint_world.m30 - position.x;
            direction.y = joint_world.m31 - position.y;
            direction.z = joint_world.m32 - position.z;
            direction.w = 0.0f;
            ((NuMtxTranspose_fn)((NuMtxTranspose_fn_9dbe60)NuMtxTranspose))(&inverse, &joint_world);
            ((NuVec4MtxRotateVU0_fn)((NuVec4MtxRotateVU0_fn_9dbe60)NuVec4MtxRotateVU0))(&local_direction, &direction, &inverse);
            ((NuVecNorm_fn_9dbe60)NuVecNorm)(&local_direction.xyz, &local_direction.xyz);
            if ((f64)local_direction.z > 0.10000000149011612) {
                x = local_direction.x * 0.5;
                y = local_direction.y * 0.5;
            } else {
                y = 0.0f;
                x = 0.0f;
            }
        }
        eye_material = hierarchy->materials[state->secondary_material - 1];
        if ((f64)x > 0.23999999463558197) {
            x = 0.24f;
        }
        if ((f64)x < -0.23999999463558197) {
            x = -0.24f;
        }
        NU_FABS_STORE(amount, x);
        selected_frame = (i32)(((f64)amount / -0.23999999463558197) * 8192.0);
        limit = (f32)(((f64)NuTrigTable[((0x4000 - selected_frame) >> 1) & 0x7fff] - 0.699999988079071) * 0.18000000715255737 /
                      0.30000001192092896);
        if (y > limit) {
            y = limit;
        }
        if (y < -limit) {
            y = -limit;
        }
        dx = (f32)(((f64)x - eye_material->delta_u) * 0.125);
        eye_material->delta_u += dx;
        dy = (f32)((-(f64)y - eye_material->delta_v) * 0.125);
        eye_material->delta_v += dy;
        if (eye_material->delta_v < -0.15f) {
            minimum_frame = 1;
        }
    }
    if (state->texture == 0) {
        return;
    }
    if (second != 0) {
        state->blend = owner->elapsed * 30.0 + state->blend;
        if (state->blend > 3.0f) {
            state->blend = 3.0f;
        }
    } else {
        state->blend = state->blend - owner->elapsed * 10.0;
        if (state->blend < 0.0f) {
            state->blend = 0.0f;
        }
    }
    // rounds the blend to the nearest frame.
    selected_frame = (i32)((f64)state->blend + 0.5);
    if (selected_frame < minimum_frame) {
        selected_frame = minimum_frame;
    }
    material = hierarchy->materials[state->material - 1];
    if (selected_frame < hierarchy->textures[state->texture - 1].frame_count) {
        material->texture_id = hierarchy->textures[state->texture - 1].frames[selected_frame];
        ((NuMtlUpdate_fn_9dbe60)NuMtlUpdate)(material);
    }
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
        memcpy(scene, source, source->loaded_size);
        NuGCutSceneFixPtrs((CutSceneFixView *)scene, delta, 1);
    }
    buffer->addr += scene->loaded_size;
    return scene;
}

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

struct LkInstance {
    char pad0[0x58];
    LkScene *scene;
};

extern i32 g_unk0099f174;

extern u8 CutSceneCameraCTRL;

extern volatile INSTNUGCUTSCENE *g_cutSceneLoadingInstance;

extern i32 NuCutSceneCharacterRelease;

extern GCutsceneCallback g_cutsceneCallback_ad75a4;

struct Unk006c9a80Obj;

static f32 NuCosApprox(i32 angle);

struct NUHGOBJ_EVAL;

typedef struct NUHGOBJ_EVAL NUHGOBJ_EVAL;

struct CUT_LOOKAT_STATE;

struct NUHGOBJ_EVAL;

struct numtl_s;

/* cut_load_locator_s.flags */
#define CUTLOC_PIVOT 0x4 /* the matrix is moved by the locator's pivot */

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

struct Unk006ca670Row {
    unsigned char pad[4];
    unsigned char flags;
    unsigned char pad2[7];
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

f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time);

void instGetLookAtLocatorInfo(LkInstance *instance, LkState *state);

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

void CutSceneLocatorSysReset(INSTNUGCUTSCENE *instance);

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

void CutGetJointOverrideMatrix(HgObjView *hierarchy, i32 index, NUMTX *matrix);

extern "C" void NuSpecialSetVisibility(void *special, i32 visible);

void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);

static __forceinline void CutSceneRigidSysReset(CUT_LOAD_RIGID_INSTANCE_SYSTEM *states, CUT_LOAD_RIGID_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_RIGID *rigid = &system->rigids[i];
        CUT_LOAD_RIGID_INSTANCE *state = &states->rigids[i];
        state->state_index = 0;
        if ((rigid->flags & CUTRIGID_FOUND) != 0) {
            if ((rigid->flags & CUTRIGID_INSTANCED) != 0) {
                state->visible = rigid->flags & CUTRIGID_VISIBLE;
            } else {
                if ((rigid->flags & CUTRIGID_VISIBLE) != 0) {
                    NuSpecialSetVisibility(&state->special, 1);
                } else {
                    NuSpecialSetVisibility(&state->special, 0);
                }
                NuSpecialSetDrawMtx(&state->special, &rigid->matrix);
            }
        }
    }
}

static void FUN_006cb840(INSTNUGCUTSCENE *instance) {
    // The dead aligned local reproduces the original's and-esp,-16 frame.
    __declspec(align(16)) i32 pad;
    pad = 0;
    CutSceneRigidSysReset(instance->rigid_instance, instance->scene->rigid_system);
}

static void CutSceneRigidSysStart(CUT_LOAD_RIGID_INSTANCE_SYSTEM *states, CUT_LOAD_RIGID_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_RIGID *rigid = &system->rigids[i];
        CUT_LOAD_RIGID_INSTANCE *state = &states->rigids[i];
        state->state_index = 0;
        if ((rigid->flags & CUTRIGID_FOUND) != 0 && (rigid->flags & CUTRIGID_INSTANCED) != 0) {
            state->visible = rigid->flags & CUTRIGID_VISIBLE;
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
    u8 pad00[0x58 - 0x0];
    CutScnView *scene;
    u8 pad5c[0x88 - 0x5c];
    u32 flags_88;
    u8 pad8c[0x1c];
    CutCamView *camera_instance;
    u8 pada0[0x4];
    CutCharInstSys *character_instance;
};

static void CutSceneReleaseInstanceCharacters(InstCutView *instance) {
    CutCharSys *system = instance->scene->character_system;
    CutCharInstSys *states = instance->character_instance;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        char *state = &states->characters[i * 0x18];
        if (*(void **)state != 0 && (*(void (*(*))(void *, void *)) & NuCutSceneCharacterRelease) != 0) {
            (*(void (*(*))(void *, void *)) & NuCutSceneCharacterRelease)(state, &system->characters[i * 0x64]);
        }
    }
}

void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index, f32 *animation_rate,
                           f32 *blend_time, f32 *start_frame, i32 *layer_mask);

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

static void CutTriggerSysStart(TfInstance *instance) {
    TfInst *states = instance->trigger_instance;
    TfSys *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        states->states[i * 4] = 0;
    }
}

static void CutSceneTriggerSysReset(TfInstance *instance) {
    TfInst *states = instance->trigger_instance;
    TfSys *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        TfEvent *event = &system->events[i];
        u8 value;
        u8 *state = &states->states[i * 4];
        *state = 0;
        if (StateAnimEvaluate(*(TfAnim **)((char *)event + 8), state, &value, 1.0f) != 0) {
            if (value != 0) {
                states->owner->trigger_states[event->index * 4 + 2] |= 1;
            } else {
                states->owner->trigger_states[event->index * 4 + 2] &= ~1;
            }
        }
    }
}

void instNuGCutSceneStop(instnugcutscene_s *owner_) {
    InstCutView *owner = (InstCutView *)owner_;
    InstCutView *instance = owner;
    instance->flags_88 &= ~0x1006U;
    if (instance->character_instance != 0) {
        CutSceneReleaseInstanceCharacters(instance);
    }
    if (instance->camera_instance != 0 && instance->camera_instance->camera_index >= 0) {
        CutSceneCameraCTRL = 0;
    }
}

void instNuGCutSceneStart(INSTNUGCUTSCENE *);

struct Unk6cf0c0Hdr {
    char pad0[9];
    char f9;
};

struct Unk6cf0c0 {
    u8 pad00[0x58 - 0x0];
    i32 f58;
    i32 f5c;
    u8 pad60[0x88 - 0x60];
    u32 f88;
    u32 f8c;
    f32 f90;
    u8 pad94[0x98 - 0x94];
    f32 f94;
    f32 f98;
    u8 pada0[0xa8 - 0xa0];
    Unk6cf0c0Hdr *f9c;
    i32 fa0;
    i32 fa4;
    i32 fa8;
    i32 fac;
    i32 fb0;
    i32 fb4;
};

void Unk_009dafc0(instnugcutscene_s *cutscene) {
    Unk6cf0c0 *p = (Unk6cf0c0 *)cutscene;
    if (p) {
        p->f88 &= 0xffffeff8;
        p->f8c &= 0xffff6fbf;
        p->f90 = 1.0f;
        p->f94 = 1.0f;
        p->fb0 = 0;
        p->fb4 = 0;
        if (p->f98 < 0.0f) {
            p->f98 = -p->f98;
        }
        p->f58 = p->f5c;
        if (p->fa0) {
            FUN_006cb840((INSTNUGCUTSCENE *)p);
        }
        if (p->fa8) {
            CutSceneLocatorSysReset((INSTNUGCUTSCENE *)p);
        }
        if (p->fac) {
            CutSceneTriggerSysReset((TfInstance *)p);
        }
        if (p->fa4 && g_cutsceneCallback_ad75a4) {
            g_cutsceneCallback_ad75a4(p);
        }
        Unk6cf0c0Hdr *h = p->f9c;
        if (h && h->f9 >= 0) {
            CutSceneCameraCTRL = 0;
        }
    }
}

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

static void CutTriggerSysStart(INSTNUGCUTSCENE *instance) {
    CUT_LOAD_TRIGGER_INSTANCE *states = instance->trigger_instance;
    CUT_LOAD_TRIGGER_SYSTEM *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        states->states[i].state_index = 0;
    }
}

void instNuGCutSceneStart(INSTNUGCUTSCENE *instance) {
    instance->current_frame = 1.0f;
    instance->render_frame = 1.0f;
    instance->flags_8c &= ~0x1000;
    instance->flags_88 = (instance->flags_88 & ~0x1001U) | 2;
    if (instance->rate < 0.0f) {
        instance->rate = -instance->rate;
    }
    if (instance->camera_instance != NULL) {
        CutCameraSysStart(instance->camera_instance, instance->scene->camera_system);
    }
    if (instance->rigid_instance != NULL) {
        CutSceneRigidSysStart(instance->rigid_instance, instance->scene->rigid_system);
    }
    if (instance->locator_instance != NULL) {
        CutSceneLocatorSysStart((Unk0098f620 *)instance->scene->locator_system, (Unk006ca670Out *)instance->locator_instance);
    }
    if (instance->trigger_instance != NULL) {
        CutTriggerSysStart(instance);
    }
    if (instance->skip_countdown != 0 && instance->stream_index == 0) {
        instance->flags_88 |= 0x40000000;
        instance->flags_8c = (instance->flags_8c & ~5U) | 0xa;
    }
}

void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward) {
    if ((instance->flags_88 & 2) != 0) {
        if (forward != 0) {
            if (instance->rate < 0.0f) {
                instance->rate = -instance->rate;
            }
        } else if (instance->rate > 0.0f) {
            instance->rate = -instance->rate;
        }
    } else if ((instance->flags_88 & 0x1000) != 0) {
        if (forward == 0) {
            instance->flags_88 = (instance->flags_88 & ~0x1000) | 2;
            instance->current_frame = (f32)(instance->scene->duration - 1.0);
            if (instance->rate > 0.0f) {
                instance->rate = -instance->rate;
            }
        }
    } else if (forward != 0) {
        if (instance->rate < 0.0f) {
            instance->rate = -instance->rate;
        }
        instNuGCutSceneStart(instance);
    }
}

void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward);

i32 instNuGCutSceneSwapBuffers(Unk006c9a80Obj *instance, i32 force);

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

static void Unk_009db590(INSTNUGCUTSCENE *instance, f32 elapsed) {
    if (instance->stream_index == instance->saved_scene->last_stream) {
        instance->current_frame = (f32)(instance->scene->duration - 1.0);
    }
    instance->current_frame -= instance->rate * elapsed;
    if (g_cutSceneLoadingInstance != 0) {
        return;
    }
    if (instance->stream_index == instance->saved_scene->last_stream - 1) {
        instNuGCutSceneSwapBuffers(instance, 0);
        if (g_unk0099f174 < 2) {
            copyAnims(instance->scene, (CUT_SCENE_LOAD *)instance->stream_buffers[instance->active_stream_buffer & 1]);
        } else {
            CutSceneSwapStreamAsset((struct SwInstance *)instance);
        }
        instance->stream_index = instance->scene->last_stream;
        instNuGCutSceneStart(instance);
        instance->current_frame = (f32)(instance->scene->duration - 1.0);
    } else {
        instance->stream_index = (u8)(instance->scene->last_stream - 1);
        if ((instance->flags_88 & 0x10000000) != 0) {
            instance->pending_stream.void_ptr = instance->stream_buffer_0;
        } else {
            instance->pending_stream.void_ptr = instance->stream_buffer_1;
        }
        g_cutSceneLoadingInstance = instance;
    }
}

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

static void CutSceneLocatorLookAtUpdate(CUT_LOAD_LOCATOR_INSTANCE *instance, CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent,
                                        INSTNUGCUTSCENE *owner);

i32 StateAnimEvaluate(struct TfAnim *animation, u8 *idx, u8 *out, f32 t);

extern "C" void NuSpecialSetVisibility(void *special, int visible);

void NuSpecialSetDrawMtx(nuhspecial_s *special, numtx_s *matrix);

void FUN_006d0ce0(void *inst_p, f32 frame, i32 paused);

static __declspec(noinline) void FUN_006d0e90(void *inst, f32 frame) {
    FUN_006d0ce0(inst, frame, 0);
}

void FUN_006d0ce0(void *inst, f32 t, i32 a);

struct SwInstance;

void instNuGCutSceneStart(instnugcutscene_s *instance);

void Unk_006c8d50(i32 unused);

void copyAnims(cut_scene_load_s *target, cut_scene_load_s *source);

void CutSceneSwapStreamAsset(SwInstance *instance);
