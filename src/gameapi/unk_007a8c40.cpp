// from lij1 gameapi/unk_005f7e50.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
int qrand(void);

typedef struct HINT {
    u8 pad00[0xc];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    f32 repeat_delay; // 0x18
    u8 pad1c[0x4];
    u8 completed; // 0x20
    u8 pad21[0x3];
    f32 cooldown; // 0x24
} HINT;

typedef struct HINTSYS {
    u8 pad00[0x8];
    HINT *active_hint; // 0x8
    u8 pad0c[0x14];
} HINTSYS;

extern HINTSYS g_unk0105867c;
HINT *Hint_FindHint(i32 id);
extern HINT *g_unk01058684;
extern "C" char **TTab;
extern u8 g_unk01058689;
extern f32 g_unk01058694;
void Hint_SaveGameState(HINT *hint);
void Hint_SetHint(HINT *, i32, i32);
extern float g_unk01058698;

struct Unk5f82b0Hint {
    u8 pad00[0xe - 0x0];
    u8 flags;
    u8 pad0f[0x18 - 0xf];
    f32 repeat_delay;
    // 0x18
    u16 count;
    // 0x1c
    u8 completed;
    u8 pad1f[0x20 - 0x1f];
    f32 cooldown; // 0x20
};

void Hint_SetHint(Unk5f82b0Hint *h, i32 force, i32 arg3) {
    if (g_unk01058684 != NULL && (Unk5f82b0Hint *)g_unk01058684 == h) {
        return;
    }
    if (h != NULL) {
        if (force == 0) {
            if (h->completed != 0 && arg3 == 0) {
                return;
            }
            if (h->cooldown > 0.0f) {
                return;
            }
        }
        g_unk01058698 = g_unk01058694 = 0.0f;
    } else {
        g_unk01058684 = NULL;
        return;
    }
    g_unk01058684 = (HINT *)h;
    if (force == 0) {
        h->count += 1;
        if (h->flags & 1) {
            h->completed = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
    i32 r;
    do {
        r = qrand() / 0x4000;
    } while (r == g_unk01058689);
    g_unk01058689 = (u8)r;
    g_unk01058698 = 0.0f;
    h->cooldown = h->repeat_delay;
}

void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
    HINT *hint;
    if (g_unk0105867c.active_hint != NULL && g_unk0105867c.active_hint->id == hint_id) {
        return;
    }
    if (hint_id < 0) {
        g_unk0105867c.active_hint = NULL;
        return;
    }
    hint = Hint_FindHint(hint_id);
    if (hint != NULL) {
        Hint_SetHint(hint, force, allow_completed);
    }
}

struct Unk005f8400View {
    u8 pad00[0x1c];
    u16 f14; // 0x1c
    u8 f16;  // 0x1e
    u8 pad1f;
};

// from saga-pc legoapi/hint.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
struct AIACTION;
struct AIAREA;
struct AILOCATOR;
struct AILOCATORSET;
struct AIPATH;
struct AIPATHCNX;
struct AIREFSCRIPT;
struct AISCRIPT;
struct AISTATE;
struct AISYS;
struct AITRIGGERSETSYS_s;
typedef struct ai_control_slot_s AI_CONTROL_SLOT;
struct APIDEBRISSYS;
struct APIOBJECTSYS;
struct BURN_SET;
struct CHARACTER_MODEL_LAYERS;
struct CHARPLATFORMSYS_s;
struct EQUIVALENT_GROUP;
struct FADER_s;
struct GIZBUILDITSYS_s;
struct GIZFLOW;
struct GIZMOBLOWUP;
struct GIZMOBLOWUPTYPE;
struct GIZMOPICKUPRUNTIMESYS_s;
struct GIZOBSTACLESYS_s;
struct GIZSPINNER_s;
struct GIZTURRETSYS_s;
struct HUBMINIKIT_s;
struct KILLPARTS_CHARSCENE;
struct LEDGE_s;
struct LEVEL_OBJECT_RUNTIME;
struct MISSION_SAVE_READER;
typedef struct nugscn_instance_bounds_s NUGSCN_INSTANCE_BOUNDS;
typedef struct nulistlnk_s NULISTLNK;
typedef union nuplane_s NUPLANE;
struct NUPORTAL;
struct NUPORTALSPHERE;
struct NUPORTAL_FRUSTUM;
typedef struct partdebrisentry_s PARTDEBRISENTRY;
typedef struct pc_display_clip_object_s PC_DISPLAY_CLIP_OBJECT;
struct PC_MATERIAL_ANIM_SET;
struct PC_TEXTURE_RESOURCE;
struct PORTALDOOR_s;
struct RTL_SET;
struct SHARD_s;
struct SIGNAL_s;
typedef struct sock_s SOCK;
struct SPECIALMINIKITSYS_s;
struct SPECIAL_RESOURCE_ENTRY;
struct SPECIAL_RESOURCE_EVENT;
struct TORPEDO_MACHINE_SYS;
struct TRAFFICANIMSYS_s;
struct TUBE;
struct ai_helper_system_s;
struct area_supercounter_s;
struct bolt_s;
struct climb_system_s;
struct cutsys_s;
struct edgizshadow_s;
struct gameanimobjpool_s;
struct gameanimsys_s;
struct gizmosys_s;
struct guideline_record_s;
struct minitrooperteam_s;
struct pushblock_s;
struct techno_s;
struct zipup_s;
union variptr_u;

typedef struct level_script_progress_s { // size 0x20
    char name[16];                       // 0x00
    f32 params[4];                       // 0x10
} LEVEL_SCRIPT_PROGRESS;

struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct WORLDINFO_s;
struct level_data_s;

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

typedef struct TIMER_s {          // size 0x10
    f32 time_elapsed;             // 0x0
    f32 last_time_elapsed;        // 0x4
    f32 time_elapsed_mod_seconds; // 0x8
    u32 update_count;             // 0xc
} TIMER;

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

struct NUGSCN_s;

typedef struct custom_accessory_resource_s {        // size 0x20
    struct NUGSCN_s *scene;                         // 0x00
    nuhspecial_s special;                           // 0x04
    i32 original_texture_id;                        // 0x10
    i32 texture_id;                                 // 0x14
    i32 material_index;                             // 0x18
    struct CHARACTER_MODEL_LAYERS *character_model; // 0x1c
} CUSTOM_ACCESSORY_RESOURCE;

typedef struct HINTTcs { // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    f32 repeat_delay; // 0x0c

    union { // size 0x4
        i32 (*update_fn)(struct HINTTcs *);
        u8 unknown_10[4];
    }; // 0x10

    u8 completed;     // 0x14
    u8 unknown_15[3]; // 0x15
    f32 cooldown;     // 0x18
} HINTTcs;

typedef struct HINTSYSTcs { // size 0x20

    union { // size 0x4
        u8 unknown_0[4];
        void (*draw_fn)(HINTTcs *, i32);
    }; // 0x00

    HINTTcs *hints;       // 0x04
    HINTTcs *active_hint; // 0x08
    u8 unknownc;          // 0x0c
    u8 state;             // 0x0d
    u8 unknowne[2];       // 0x0e
    u32 *save_bits;       // 0x10
    i32 save_word_count;  // 0x14
    f32 display_elapsed;  // 0x18
    f32 alpha;            // 0x1c
} HINTSYSTcs;

extern struct HINTSYS g_unk0105867c;
typedef void (*Hint_SetHint_fn_7a8df0)(struct Unk5f82b0Hint *, int, int);
typedef void (*Hint_SetHint_fn)(HINTTcs *, i32, i32);
extern "C" i32 (*Hub_PanelBusyFn)(void);
extern "C" f32 (*Hint_AlphaTargetFn)(void);
extern "C" void Hint_Process(f32 elapsed);
struct numtl_s;
struct NUVEC4;
struct nugspline_s;
struct mission_data_s;

typedef struct mission_sys_s {             // size 0x30
    struct mission_data_s *missions;       // 0x00
    struct mission_data_s *active_mission; // 0x04
    TIMER timer;                           // 0x08
    MISSION_SAVE_READER *save;             // 0x18
    u8 count;                              // 0x1c
    u8 state;                              // 0x1d

    union { // size 0x1
        u8 flags;

        struct {                  // size 0x1
            u8 pickups : 1;       // 0x1e:0
            u8 unknown_flags : 7; // 0x1e:1
        };
    }; // 0x1e

    u8 character_count;   // 0x1f
    i16 character_ids[8]; // 0x20
} MISSIONSYS;

struct area_data_s;
extern "C" i32 LEGOHINT_PUNCH;
struct level_progress_s;
extern i32 BonusArea;
extern i32 CUTSTOPGAME;
#define CHALLENGE_OFF 0
extern i32 ChallengeMode;

typedef struct socksys_s { // size 0x8
    SOCK *socks;           // 0x0
    i32 count;             // 0x4
} SOCKSYS;

typedef struct nulisthdr_s { // size 0x8
    NULISTLNK *head;         // 0x0
    NULISTLNK *tail;         // 0x4
} NULISTHDR;

struct BOLTTYPE_s;

enum FADETYPE_VALUE {
    FADE_TYPE_NONE = -1,
    FADE_TYPE_SCREEN = 0,
    FADE_TYPE_WIPE = 1,
    FADE_TYPE_STILL_WIPE = 2,
    FADE_TYPE_STILL = 3,
};

struct FADEINFO_s;

struct FADETYPE {        // size 0x4
    FADETYPE_VALUE type; // 0x0
};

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

class FadeBase {
  public:
    FADEINFO_s *info;

    FadeBase() : info(NULL) {
    }

    virtual ~FadeBase() {
    }

    virtual void Init(FADEINFO_s *info) = 0;
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual FADETYPE_VALUE GetFadeType() const = 0;
};

struct FADEINFO_s {              // size 0x2c
    u32 direction;               // 0x00
    f32 fade;                    // 0x04
    f32 rate;                    // 0x08
    i32 busy;                    // 0x0c
    i32 stage;                   // 0x10
    FadeBase *fades[4];          // 0x14
    FADETYPE_VALUE pending_type; // 0x24
    i32 fade_started;            // 0x28
};

class FadeSystem : public FADEINFO_s { // size 0x2c
  public:
    FadeSystem();
    ~FadeSystem();

    void SetFadeStarted(i32 started) {
        fade_started = started;
    }

    i32 GetFadeStarted() {
        return fade_started;
    }

    f32 GetFade() {
        return fade;
    }

    void SetFade(f32 value) {
        fade = value;
    }

    FADEINFO_s *GetInfo() {
        return this;
    }

    FADETYPE_VALUE GetPendingType() {
        return pending_type;
    }

    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 SetFade(FADETYPE const &type, u32 frames);
    i32 AddFade(FadeBase *fade);
};

extern i32 SuperStory;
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

struct ai_control_system_s;

typedef struct level_script_process_s { // size 0xdc
    char name[16];                      // 0x00
    AISCRIPTPROCESS processor;          // 0x10
    u8 unknown_d8[4];                   // 0xd8
} LEVEL_SCRIPT_PROCESS;

typedef struct ai_control_system_s AI_CONTROL_SYSTEM;

typedef struct ai_control_system_s { // size 0x18
    i32 capacity;                    // 0x00
    AI_CONTROL_SLOT *controllers;    // 0x04
    NULISTHDR available;             // 0x08
    NULISTHDR active;                // 0x10
} AI_CONTROL_SYSTEM;

struct AISCRIPTPROCESS;
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;

enum AREA_FLAGS {
    AREAFLAG_VEHICLE_AREA = 0x1,                                            /* vehicle_area */
    AREAFLAG_ENDING_AREA = 0x2,                                             /* ending_area */
    AREAFLAG_BONUS_AREA = 0x4,                                              /* bonus_area */
    AREAFLAG_SINGLE_BUFFER = 0x8,                                           /* single_buffer */
    AREAFLAG_MINIKIT = 0x10,                                                /* minikit */
    AREAFLAG_TEST_AREA = 0x20,                                              /* test_area */
    AREAFLAG_HUB_AREA = 0x40,                                               /* hub_area */
    AREAFLAG_NO_CHARACTER_COLLISION = 0x80,                                 /* nocharactercollision(s), no_character_collision(s) */
    AREAFLAG_SUPER_BONUS = 0x100,                                           /* the bit super_bonus_area adds to AREAFLAG_BONUS_AREA */
    AREAFLAG_SUPER_BONUS_AREA = AREAFLAG_SUPER_BONUS | AREAFLAG_BONUS_AREA, /* super_bonus_area */
    AREAFLAG_NOPICKUPGRAVITY = 0x200,                                       /* nopickupgravity */
    AREAFLAG_OVERRIDE_THINGS_SCENE = 0x400,                                 /* override_things_scene */
    AREAFLAG_NO_GOLD_BRICK = 0x800,                                         /* no_gold_brick */
    AREAFLAG_NO_FREEPLAY = 0x1000,                                          /* no_freeplay */
    AREAFLAG_NO_COMPLETION_POINTS = 0x2000                                  /* no_completion_points */
};

typedef struct area_data_s {                    // size 0x9c
    char dir[0x40];                             // 0x00
    char file[0x20];                            // 0x40
    i16 levels[12];                             // 0x60
    i16 name_id;                                // 0x78
    u16 flags;                                  // 0x7a
    u8 index;                                   // 0x7c
    u8 level_count;                             // 0x7d
    i8 cheat;                                   // 0x7e
    u8 super_counter_count;                     // 0x7f
    struct area_supercounter_s *super_counters; // 0x80
    u16 challenge_trial_time;                   // 0x84
    i8 episode_index;                           // 0x86
    i8 area_index;                              // 0x87
    i16 area_music;                             // 0x88
    i16 minikit_id;                             // 0x8a

    union { // size 0x8

        struct {                // size 0x8
            u32 story_coins;    // 0x8c
            u32 freeplay_coins; // 0x90
        };

        u32 true_hero_targets[2];
    }; // 0x8c

    i16 text_id;         // 0x94
    u8 text_id_value;    // 0x96
    u8 unknown_0097;     // 0x97
    i16 *hub_player_ids; // 0x98
} AREA_DATA;

typedef struct minikit_piece_s { // size 0x68
    nuhspecial_s special;        // 0x00
    NUMTX matrix;                // 0x0c
    u8 unknown_4c[0x18];         // 0x4c
    u8 direction;                // 0x64
    u8 unknown_65_b[0x1];        // 0x65
    u8 enabled;                  // 0x66
    u8 direction_index;          // 0x67
} MINIKIT_PIECE;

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

typedef union rgba_u { // size 0x4
    u32 value;

    struct {  // size 0x4
        u8 r; // 0x0
        u8 g; // 0x1
        u8 b; // 0x2
        u8 a; // 0x3
    };
} RGBA;

typedef struct ripple_effect_s { // size 0x28
    RGBA start_color;            // 0x00
    RGBA end_color;              // 0x04
    f32 lifetime;                // 0x08
    f32 initial_size;            // 0x0c
    f32 end_size;                // 0x10
    char texture_name[16];       // 0x14
    NUMTL *material;             // 0x24
} RIPPLE_EFFECT;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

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
    void Clear();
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

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct partdebrissys_s { // size 0xc
    i32 named_count;             // 0x0
    i32 capacity;                // 0x4
    PARTDEBRISENTRY *entries;    // 0x8
} PARTDEBRISSYS;

typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

f32 SeekLinearF(f32, f32, f32);
i32 GetMenuID(void);
extern f32 FRAMETIME;
extern "C" struct area_data_s *HUB_ADATA;

typedef struct GIZFLOWPROGRESS { // size 0x144
    i32 valid;                   // 0x000
    u32 active[16];              // 0x004
    u32 triggered[16];           // 0x044
    u32 completed[16];           // 0x084
    u32 latched[16];             // 0x0c4
    u32 output_state[16];        // 0x104
} GIZFLOWPROGRESS;

typedef struct scene_special_progress_s { // size 0x8

    union { // size 0x4
        u32 flags;

        struct {               // size 0x4
            u32 frame : 11;    // 0x0:0
            u32 visible : 1;   // 0x0:11
            u32 playing : 1;   // 0x0:12
            u32 waiting : 1;   // 0x0:13
            u32 repeating : 1; // 0x0:14
            u32 unused : 17;   // 0x0:15
        };
    }; // 0x0

    f32 tfactor; // 0x4
} SCENESPECIALPROGRESS;

typedef struct scene_progress_s {        // size 0x2800
    SCENESPECIALPROGRESS specials[1280]; // 0x0000
} SCENEPROGRESS;

typedef struct level_progress_s { // size 0x2e28
    SCENEPROGRESS scene_progress; // 0x0000

    /* bit 0 the level is complete */
    u32 flags;         // 0x2800
    u32 reserved_2804; // 0x2804

    union { // size 0x8 StoreProgressAICharacter: one bit per level AI object that is switched off
        u32 disabled_ai_object_mask[2];
        u64 disabled_ai_objects;
    }; // 0x2808

    /* Grabber_StoreProgress; y 2000000 when none is stored */
    NUVEC grabber_position;            // 0x2810
    u32 destroyed_trooper_cannon_mask; // 0x281c
    u32 progress_state;                // 0x2820
    LEVEL_SCRIPT_PROGRESS scripts[32]; // 0x2824
    GIZFLOWPROGRESS giz_flow_progress; // 0x2c24

    char disabled_effect_names[12][16]; // 0x2d68
} LEVEL_PROGRESS;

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

typedef struct level_display_s { // size 0x10
    f32 farclip_hack;            // 0x0
    f32 near_clip;               // 0x4
    i16 far_clip;                // 0x8
    u8 bg_red_top;               // 0xa
    u8 bg_red_bottom;            // 0xb
    u8 bg_green_top;             // 0xc
    u8 bg_green_bottom;          // 0xd
    u8 bg_blue_top;              // 0xe
    u8 bg_blue_bottom;           // 0xf
} LEVEL_DISPLAY;

typedef struct level_data_s { // size 0x130
    char dir[0x40];           // 0x000
    char name[0x20];          // 0x040

    i16 title_text_id; // 0x060

    i16 index; // 0x062
    u32 flags; // 0x064

    union { // size 0x1c
        void *callbacks[7];

        struct {                                                                      // size 0x1c
            void (*load)(struct WORLDINFO_s *, union variptr_u *, union variptr_u *); // 0x068
            void (*init)(struct WORLDINFO_s *);                                       // 0x06c
            void (*reset)(struct WORLDINFO_s *);                                      // 0x070
            void (*update)(struct WORLDINFO_s *);                                     // 0x074
            void (*always_update)(struct WORLDINFO_s *);                              // 0x078
            void (*draw)(struct WORLDINFO_s *);                                       // 0x07c
            void (*draw_panel)(struct WORLDINFO_s *);                                 // 0x080
        };
    }; // 0x068

    LEVEL_DISPLAY display; // 0x084
    i16 music_index;       // 0x094
    i16 sfx_ambient;       // 0x096
    i16 max_ter_platforms; // 0x098
    i16 max_ter_groups;    // 0x09a
    i16 music_other_index; // 0x09c
    i16 secondary_index;   // 0x09e
    u8 mipmap_mode;        // 0x0a0
    u8 blob_shadow_alpha;  // 0x0a1

    union { // size 0x1
        i8 dfs_mode;
        i8 episode;
    }; // 0x0a2

    i8 area_index;                 // 0x0a3
    f32 cam_tilt;                  // 0x0a4
    f32 hover_height;              // 0x0a8
    u8 water_ripple_start_rgba[4]; // 0x0ac
    u8 water_ripple_end_rgba[4];   // 0x0b0
    f32 water_ripple_life;         // 0x0b4
    f32 cam_pullback_dist;         // 0x0b8
    f32 cam_lateral_dist;          // 0x0bc
    f32 reflection_y;              // 0x0c0
    i32 shadow_type;               // 0x0c4
    i8 area_level_index;           // 0x0c8
    u8 blob_shadow_fade_near;      // 0x0c9
    u8 blob_shadow_fade_far;       // 0x0ca
    u8 cam_pos_seek;               // 0x0cb
    u8 cam_angle_seek;             // 0x0cc
    u8 reflection_range;           // 0x0cd
    u8 raycast_step;               // 0x0ce
    u8 platform_scan_distance;     // 0x0cf
    f32 conveyor_x_speed;          // 0x0d0
    f32 conveyor_z_speed;          // 0x0d4
    i16 max_gameantinodes;         // 0x0d8
    u16 max_gizmoblowups;          // 0x0da
    u16 max_gizmoblowuptypes;      // 0x0dc
    u16 max_pickups;               // 0x0de
    i16 max_obstacle_objects;      // 0x0e0
    i16 max_buildit_objects;       // 0x0e2
    i16 max_force_objects;         // 0x0e4
    i16 max_bombgen_objects;       // 0x0e6
    u8 max_tightropes;             // 0x0e8
    u8 max_timers;                 // 0x0e9
    u8 max_signals;                // 0x0ea
    u8 max_levers;                 // 0x0eb
    u8 max_technos;                // 0x0ec
    u8 max_zipups;                 // 0x0ed
    u8 max_grapples;               // 0x0ee
    u8 max_obstacles;              // 0x0ef
    u8 max_buildits;               // 0x0f0
    u8 max_shards;                 // 0x0f1
    u8 max_spinners;               // 0x0f2
    u8 max_minicuts;               // 0x0f3
    u8 max_minicut_stages;         // 0x0f4
    u8 max_gizspecials;            // 0x0f5
    u8 max_attractos;              // 0x0f6
    u8 max_climb_objects;          // 0x0f7
    u8 max_guidelines;             // 0x0f8
    u8 max_ledges;                 // 0x0f9
    u8 max_securitydoors;          // 0x0fa
    u8 max_tubes;                  // 0x0fb
    u8 max_gizpanels;              // 0x0fc
    u8 max_hatmachines;            // 0x0fd
    u8 max_force;                  // 0x0fe
    u8 max_pushblocks;             // 0x0ff
    u8 max_pushblock_endpos;       // 0x100
    u8 max_doors;                  // 0x101
    u8 max_teleports;              // 0x102
    u8 max_gizrandoms;             // 0x103
    u8 max_torpmachines;           // 0x104
    u8 max_spinneranim_objs;       // 0x105
    u8 max_turrets;                // 0x106
    u8 max_bombgens;               // 0x107
    u8 max_bridges;                // 0x108
    u8 max_plugs;                  // 0x109
    u8 unknown_010a[6];            // 0x10a
    f32 wind_speed;                // 0x110
    f32 wind_size;                 // 0x114
    i32 music_tracks[3][2];        // 0x118
} LEVELDATA;

struct minikit_piece_s;
struct partdebrissys_s;
struct socksys_s;

typedef struct level_sfx_entry_s { // size 0x10
    NUVEC position;                // 0x0
    i16 id;                        // 0xc
    u8 references;                 // 0xe
    u8 unknown_000f;               // 0xf
} LEVELSFXENTRY;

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

typedef struct minikit_s {          // size 0x18
    struct NUGSCN_s *scene;         // 0x00
    struct minikit_piece_s *pieces; // 0x04
    u8 piece_count;                 // 0x08
    i8 area_index;                  // 0x09
    i16 model_id;                   // 0x0a
    nuhspecial_s shadow;            // 0x0c
} MINIKIT;

typedef struct WORLDINFO_s { // size 0x51ac
    char name[0x80];         // 0x0000
    char config_file[0x80];  // 0x0080
    void *buffer_start;      // 0x0100
    VARIPTR giz_buffer;      // 0x0104
    VARIPTR buffer_end;      // 0x0108
    i32 config_count;        // 0x010c
    i32 loaded;              // 0x0110

    union { // size 0x8
        u32 reset_words[2];

        struct {             // size 0x8
            u32 initialized; // 0x0114
            i32 reset_flags; // 0x0118
        };
    }; // 0x0114

    i32 level_idx;                                // 0x011c
    i32 area_index;                               // 0x0120
    i32 episode_index;                            // 0x0124
    struct level_data_s *current_level;           // 0x0128
    struct area_data_s *area;                     // 0x012c
    struct level_progress_s *level_progress;      // 0x0130
    struct APIDEBRISSYS *game_debris_sys;         // 0x0134
    struct partdebrissys_s *part_debris_sys;      // 0x0138
    struct NUGSCN_s *current_gscn;                // 0x013c
    struct NUGSCN_s *secondary_gscn;              // 0x0140
    NUVEC level_min;                              // 0x0144
    NUVEC level_max;                              // 0x0150
    SCENEPROGRESS scene_progress;                 // 0x015c
    void *terrain;                                // 0x295c
    struct gameanimsys_s *game_anim_sys;          // 0x2960
    struct NUGSCN_s *icons_scene;                 // 0x2964
    MINIKIT minikit;                              // 0x2968
    struct KILLPARTS_CHARSCENE *character_scenes; // 0x2980
    MINIKIT **minikit_pieces_by_id;               // 0x2984
    struct socksys_s *sock_sys;                   // 0x2988
    struct APIOBJECTSYS *object_sys;              // 0x298c
    u8 room_visibility_flag;                      // 0x2990
    u8 rooms_visible[0x100];                      // 0x2991
    u8 unknown_2a91[3];                           // 0x2a91
    u8 *rooms_visible_ptr;                        // 0x2a94
    i32 page_pp;                                  // 0x2a98
    i32 page_part;                                // 0x2a9c
    i32 page_anim;                                // 0x2aa0
    i32 page_grass;                               // 0x2aa4
    i32 page_bridge;                              // 0x2aa8
    struct BURN_SET *burnset;                     // 0x2aac
    struct cutsys_s *cutscene_sys;                // 0x2ab0
    struct RTL_SET *rtl_set;                      // 0x2ab4
    /* the world light, -1 for none */
    i32 rtl_id;                                          // 0x2ab8
    NUVEC *light_dir;                                    // 0x2abc
    struct LEVEL_OBJECT_RUNTIME *level_objects;          // 0x2ac0
    struct nugspline_s **camera_splines;                 // 0x2ac4
    struct gizmosys_s *gizmo_sys;                        // 0x2ac8
    struct GIZFLOW *giz_flow;                            // 0x2acc
    char filler4[12];                                    // 0x2ad0
    struct CHARPLATFORMSYS_s *shadow_platform_list;      // 0x2adc
    struct HUBMINIKIT_s *hub_minikits;                   // 0x2ae0
    i32 ai_loaded;                                       // 0x2ae4
    struct AISYS *ai_sys;                                // 0x2ae8
    i32 script_processor_count;                          // 0x2aec
    LEVEL_SCRIPT_PROCESS script_processors[32];          // 0x2af0
    struct ai_control_system_s *ai_path_cnx_control_sys; // 0x4670
    struct ai_helper_system_s *ai_connection_helpers;    // 0x4674
    struct AITRIGGERSETSYS_s *ai_trigger_set;            // 0x4678
    struct climb_system_s *climb_objects;                // 0x467c
    struct TELEPORT_CONFIG *teleports;                   // 0x4680
    i32 teleport_count;                                  // 0x4684
    struct zipup_s *zipups;                              // 0x4688
    i32 zipup_count;                                     // 0x468c
    struct TUBE *tubes;                                  // 0x4690
    i32 tube_count;                                      // 0x4694
    struct DOOR_s *doors;                                // 0x4698
    i32 door_count;                                      // 0x469c
    struct DOOR_s *start_door;                           // 0x46a0
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;           // 0x46a4
    struct GIZBUILDITSYS_s *giz_buildit_sys;             // 0x46a8
    struct gizforcesys_s *giz_force_sys;                 // 0x46ac
    struct EQUIVALENT_GROUP *equivalent_groups;          // 0x46b0
    i32 equivalent_group_count;                          // 0x46b4
    struct GIZTURRETSYS_s *giz_turret_sys;               // 0x46b8
    struct pushblock_s *push_blocks;                     // 0x46bc
    i32 push_block_count;                                // 0x46c0
    struct nuvec_s *push_block_positions;                // 0x46c4
    i32 push_block_position_count;                       // 0x46c8
    i32 special_sfx_count;                               // 0x46cc
    struct SPECIAL_RESOURCE_ENTRY *special_sfx;          // 0x46d0
    i32 special_sfx_event_count;                         // 0x46d4
    struct SPECIAL_RESOURCE_EVENT *special_sfx_events;   // 0x46d8
    char pad_7c[4];                                      // 0x46dc
    struct GIZSPINNER_s *spinners;                       // 0x46e0
    i32 spinner_count;                                   // 0x46e4
    struct gameanimobjpool_s *spinner_anim_pool;         // 0x46e8
    struct grabber_s *grabber;                           // 0x46ec
    u8 unknown_46f0[0x4];                                // 0x46f0
    struct ripple_effect_s *ripple_effects;              // 0x46f4
    i32 ripple_effect_count;                             // 0x46f8

    union { // size 0x8

        struct {                     // size 0x8
            i32 water_ripple_effect; // 0x46fc
            i32 sabre_ripple_effect; // 0x4700
        };

        i32 ripple_effect_of_type[2]; /* indexed by LookupRippleEffectIndex */
    }; // 0x46fc

    u8 unknown_4704[0xc];                               // 0x4704
    LEVELSFXENTRY level_sfx[64];                        // 0x4710
    i32 level_sfx_count;                                // 0x4b10
    BOLTTYPE bolt_types[8];                             // 0x4b14
    struct FADER_s *faders;                             // 0x5034
    i32 fader_count;                                    // 0x5038
    void *mini_trooper_packets;                         // 0x503c
    struct minitrooperteam_s *mini_trooper_teams;       // 0x5040
    struct numtx_s *mini_trooper_storage;               // 0x5044
    struct PORTALDOOR_s *portal_doors;                  // 0x5048
    i32 portal_door_count;                              // 0x504c
    struct level_sfx_pulse_prefix_s *pulses_sys;        // 0x5050
    struct SPECIALMINIKITSYS_s *special_minikits;       // 0x5054
    struct TIGHTROPE_s *tightropes;                     // 0x5058
    i32 tightrope_count;                                // 0x505c
    struct SIGNAL_s *signals;                           // 0x5060
    i32 signal_count;                                   // 0x5064
    struct GIZMO_LEVER *levers;                         // 0x5068
    i32 nlevers;                                        // 0x506c
    struct panel_load_system_s *giz_panel_sys;          // 0x5070
    struct HATMACHINE_SYS *hat_machine_sys;             // 0x5074
    struct techno_s *technos;                           // 0x5078
    i32 techno_count;                                   // 0x507c
    struct GRAPPLE_MOTION *grapples;                    // 0x5080
    i32 grapple_count;                                  // 0x5084
    u8 unknown_5088[0x8];                               // 0x5088
    struct SHARD_s *shards;                             // 0x5090
    i32 shard_count;                                    // 0x5094
    struct attracto_s *attractos;                       // 0x5098
    i32 attracto_count;                                 // 0x509c
    struct guideline_record_s *guidelines;              // 0x50a0
    i32 guideline_count;                                // 0x50a4
    struct LEDGE_s *ledges;                             // 0x50a8
    i32 ledge_count;                                    // 0x50ac
    struct security_door_record_s *security_doors;      // 0x50b0
    i32 security_door_count;                            // 0x50b4
    struct GIZMOPICKUPRUNTIMESYS_s *pickup_runtime_sys; // 0x50b8
    i32 gizmo_blowup_type_count;                        // 0x50bc
    i32 gizmo_blowup_count;                             // 0x50c0
    struct GIZMOBLOWUPTYPE *gizmo_blowup_types;         // 0x50c4
    struct GIZMOBLOWUP *gizmo_blowups;                  // 0x50c8
    i32 blowup_target_count;                            // 0x50cc
    struct GIZMOBLOWUP **blowup_targets;                // 0x50d0
    char pad_12a[20];                                   // 0x50d4
    struct numtx_s *gizmo_blowup_mtx_buffer;            // 0x50e8
    struct minicut_s *minicuts;                         // 0x50ec
    struct minicut_part_s *minicut_parts;               // 0x50f0
    i32 minicut_count;                                  // 0x50f4
    struct giztimer_s *giz_timers;                      // 0x50f8
    i32 giz_timers_count;                               // 0x50fc
    struct TORPEDO_MACHINE_SYS *torpedo_machine_sys;    // 0x5100
    struct gizrandomsys_s *giz_randoms;                 // 0x5104
    struct gizspecialsys_s *giz_special_sys;            // 0x5108
    void *game_antinode_sys;                            // 0x510c
    struct edgizshadow_s *shadow_editor;                // 0x5110
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;            // 0x5114
    i32 has_level_specific_data;                        // 0x5118

    union { // size 0x4 the level's own state, from ChrisAllocLevelStuff
        void *level_specific_data;
        struct DOGFIGHT_SPACE *dogfight_space; /* the space levels (chris.cpp) */
        struct podrace_resource_s *podrace;    /* the pod race (episodeI.c) */
    }; // 0x511c

    struct custom_accessory_resource_s *customiser_resources[9]; // 0x5120
    struct NUGSCN_s *customiser_shared_scenes[9];                // 0x5144
    struct TRAFFICANIMSYS_s *trafficanim_sys;                    // 0x5168
    struct carry_plug_sys_s *plug_sys;                           // 0x516c
    u32 belt_active;                                             // 0x5170
    char pad_15[56];                                             // 0x5174
} WORLDINFO;

WORLDINFO *WorldInfo_CurrentlyActive(void);
extern "C" FadeSystem g_unk0105b4cc;
extern i32 MiniCutCam;
struct mission_sys_s;

struct mission_data_s {   // size 0x18
    i16 find_character;   // 0x00
    i16 level;            // 0x02
    i16 name_id;          // 0x04
    i16 text_id;          // 0x06
    i32 bounty;           // 0x08
    i32 alternate_bounty; // 0x0c
    u16 time;             // 0x10
    i8 index;             // 0x12
    u8 unknown_13[5];     // 0x13
};

typedef struct mission_data_s MISSIONDATA;
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *);
typedef MISSIONDATA *(*Mission_Active_fn)(struct mission_sys_s *);
extern i32 LEGOHINT_PUNCH;
extern f32 (*Hint_AlphaTargetFn)(void);

void Hint_Process(f32 elapsed) {
    i32 available = 1;
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    HINTTcs *hint;
    f32 target;
    f32 step;
    if ((*(HINTSYSTcs *)&g_unk0105867c).hints == NULL) {
        return;
    }

    if (LEGOHINT_PUNCH == 0 || CUTSTOPGAME != 0 || MiniCutCam == 1 || MiniCutCam == 2 || MiniCutCam == 3 || SuperStory != 0 ||
        BonusArea != 0 || (world->current_level->flags & LEVEL_TEST) != 0 ||
        (world->area != NULL && (world->area->flags & (AREAFLAG_BONUS_AREA | AREAFLAG_TEST_AREA | AREAFLAG_SUPER_BONUS)) != 0) ||
        GetMenuID() != -1 || g_unk0105b4cc.fade != 0.0f ||
        (world->area != NULL && world->area == HUB_ADATA && Hub_PanelBusyFn != NULL && Hub_PanelBusyFn() != 0)) {
        available = 0;
    }
    if (ChallengeMode != CHALLENGE_OFF || ((Mission_Active_fn)Mission_Active)(NULL) != NULL) {
        available = 0;
    }

    for (hint = (*(HINTSYSTcs *)&g_unk0105867c).hints; hint->id != -1; ++hint) {
        if ((*(HINTSYSTcs *)&g_unk0105867c).active_hint != hint && hint->cooldown > 0.0f) {
            hint->cooldown -= elapsed;
        }
        if (!available || (*(HINTSYSTcs *)&g_unk0105867c).active_hint != NULL || hint->completed != 0 || hint->update_fn == NULL) {
            continue;
        }
        if (hint->update_fn(hint) == 0 || hint->cooldown > 0.0f || hint->completed == 1) {
            continue;
        }
        ((Hint_SetHint_fn)((Hint_SetHint_fn_7a8df0)Hint_SetHint))(hint, 0, 0);
    }
    target = Hint_AlphaTargetFn != NULL ? Hint_AlphaTargetFn() : 1.0f;
    step = FRAMETIME * 3.0;
    (*(HINTSYSTcs *)&g_unk0105867c).alpha = SeekLinearF((*(HINTSYSTcs *)&g_unk0105867c).alpha, target, step);
    hint = (*(HINTSYSTcs *)&g_unk0105867c).active_hint;
    if (hint != NULL) {
        (*(HINTSYSTcs *)&g_unk0105867c).display_elapsed += elapsed;
        if (hint->display_duration > 0.0f && (*(HINTSYSTcs *)&g_unk0105867c).display_elapsed >= hint->display_duration) {
            (*(HINTSYSTcs *)&g_unk0105867c).active_hint = NULL;
        }
    }
}

void Hint_SetComplete(i32 id) {
    if (id != -1) {
        Unk005f8400View *h = (Unk005f8400View *)Hint_FindHint(id);
        if (h != NULL && h->f16 == 0 && ((((u8 *)h)[0xe] & 1) == 0 || h->f14 != 0)) {
            h->f16 = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
}
