// from lij1 legogame/players_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct GIZMOSYS_s;

typedef struct GIZMO_s {
    void *object;
    // 0xc
    u8 type_id;
    u8 pad09[0xc - 0x9];
    i16 user_index;
    u8 pad0e[0x10 - 0xe];
} GIZMO;

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
typedef char *(*GIZMOGETGIZMONAMEFN)(GIZMO *gizmo);
typedef i32 (*GIZMOGETOUTPUTFN)(GIZMO *gizmo, i32 output, i32 mode);
typedef char *(*GIZMOGETOUTPUTNAMEFN)(GIZMO *gizmo, i32 output);
typedef void (*GIZMOACTIVATEFN)(GIZMO *gizmo, i32 active);
typedef i32 (*GIZMOACTIVATEREVFN)(GIZMO *gizmo, i32 reverse, i32 query);
typedef void (*GIZMOSETVISIBILITYFN)(GIZMO *gizmo, i32 visible);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct GIZMOFNS_s {
    u8 pad00[0x18];
    GIZMOGETGIZMONAMEFN get_gizmo_name_fn; // 0x18
    u8 pad1c[0xc];
    GIZMOACTIVATEFN activate_fn; // 0x28
    u8 pad2c[0x4];
    GIZMOSETVISIBILITYFN set_visibility_fn; // 0x30
    u8 pad34[0x28];
} GIZMOFNS;

typedef struct GIZMOTYPE_s {
    u8 pad00[0xc - 0x0];
    char name[0x20];
    // 0xc
    char prefix[8];
    u8 pad34[0x70 - 0x34];
    GIZMOFNS fns;
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
    i32 count; // 0x0
    u8 pad04[0x4];
    GIZMOTYPE *types; // 0x8
} GIZMOTYPES;

typedef struct GIZMOSET_s {
    struct GIZMOTYPE_s *type;
    // 0x0
    i32 count;
    // 0x4
    i32 max_count;
    GIZMO *gizmos;
    u8 pad10[0x20 - 0x10];
} GIZMOSET;

typedef struct GIZMOSYS_s {
    GIZMOSET *sets;  // 0x0
    char *error_log; // 0x4
    u16 flags;       // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

struct GIZMO_s;
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);

i32 FUN_007dd7d0(char *name) {
    i32 name_length = EdFileReadChar();
    if (name_length != 0) {
        EdFileRead(name, name_length);
        return 1;
    }
    if (name != NULL) {
        name[0] = '\0';
    }
    return 0;
}

extern GIZMOTYPES *gizmotypes;
extern i32 gizmoerrorlogsize;
extern "C" i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);

// from saga-pc gameapi/supportall.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
typedef union variptr_uTcs VARIPTRTcs;

typedef struct memorymanager_s { // size 0x248
    u32 buffer_start;            // 0x000
    u32 buffer_end;              // 0x004
    u32 *start_anchor;           // 0x008
    u32 *end_anchor;             // 0x00c
    u32 last_end;                // 0x010
    u32 allocated_bytes;         // 0x014
    u32 size;                    // 0x018
    void *free_lists[139];       // 0x01c
    memorymanager_s();
    void *AllocPool(u32 size, i32 clear);
    void FreePool(void *memory, u32 size);
    void *AllocLinear(u32 bytes, u32 alignment, i32 clear);
    void Init(VARIPTRTcs *buffer, VARIPTRTcs *end, u32 bytes);

    void ClearFreeLists() {
        memset(free_lists, 0, sizeof(free_lists));
    }
} MEMORYMANAGER;

struct FRAME_PAD;
struct eduiitem_s;
struct eduimenu_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

inline memorymanager_s::memorymanager_s() : start_anchor(NULL), end_anchor(NULL), allocated_bytes(0), size(0) {
}

struct ThingProcessData;
struct ThingRenderData;
struct ThingResetData;

struct ThingProcessData {
    u8 pad00[0x10];
};

typedef struct FRAME_PAD {
    u8 pad00[0xc];
    i32 id; // 0xc
    u8 pad10[0x70];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad84[0x20];
} FRAME_PAD;

typedef struct eduiitem_s eduiitem_s;
typedef struct eduimenu_s eduimenu_s;

struct eduiitem_s {
    u8 pad00[0xc];

    union { // size 0x4
        u32 data;
        void *data_ptr;
        u8 unknown_0c[4];
    }; // 0x0c

    u8 pad10;

    union { // size 0x1
        u8 flags;

        struct {                  // size 0x1
            u8 highlighted : 1;   // 0x11:0
            u8 disabled : 1;      // 0x11:1
            u8 unknown_flags : 6; // 0x11:2
        };
    }; // 0x11

    u8 pad12[0x36];
};

struct eduimenu_s {
    u8 pad00[0x38];

    union { // size 0x4

        struct {                    // size 0x4
            u32 flags : 3;          // 0x38:0
            u32 unknown_flags : 29; // 0x38:3
        };

        struct {                // size 0x4
            u32 : 1;            // 0x38:0
            i32 horizontal : 1; // 0x38:1
            i32 pinned : 1;     // 0x38:2
            u32 : 29;           // 0x38:3
        };
    }; // 0x38

    u8 pad3c[0x4];
    struct eduimenu_s *parent; // 0x40
};

extern "C" MEMORYMANAGER theMemoryManager;
struct ThingLevelData;
struct ThingRemoveData;

class BaseThing {
  public:
    BaseThing();
    virtual ~BaseThing();
    virtual char const *GetName() = 0;

    virtual i32 RemoveDependancies(ThingRemoveData *) {
        return 1;
    }

    virtual void EnterLevel(ThingLevelData *) {
    }

    virtual void ExitLevel(ThingLevelData *) {
    }

    virtual void Reset(ThingResetData *) {
    }

    virtual void Process(struct ThingProcessData *) {
    }

    virtual void ProcessEvenWhenPaused(struct ThingProcessData *);

    virtual void ProcessOnlyWhenPaused(struct ThingProcessData *) {
    }

    virtual void Render(ThingRenderData *) {
    }

    virtual void Display(ThingRenderData *);

    virtual void Effects(ThingRenderData *) {
    }

    /* A set flag bit switches the action off. */
    i32 IsActionEnabled(i32 action) {
        return (flags & (1 << action)) == 0;
    }

    i32 IsProfiling() {
        return profiling;
    }

    u32 id;
    u32 flags;
    i32 profiling;
};

class ThingManager { // size 0x24
  public:
    ThingManager(i32 max_things);

    virtual ~ThingManager() {
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(ThingManager));
    }

    virtual BaseThing *AddThing(BaseThing *thing);
    virtual BaseThing *AddThingAfterThis(BaseThing *thing);
    virtual void RemoveTemporaryThings();
    virtual i32 RemoveDependanciesThings(ThingRemoveData *data);
    virtual void ResetThings(ThingResetData *data);
    virtual void EnterLevelThings(ThingLevelData *data);
    virtual void ExitLevelThings(ThingLevelData *data);
    virtual void ProcessThings(struct ThingProcessData *data);
    virtual void RenderThings(ThingRenderData *data);
    virtual void DisplayThings(ThingRenderData *data);
    virtual void EffectsThings(ThingRenderData *data);
    void EnableActions(u32 id, u32 flags, i32 clear);
    static void cbEdTrackCancel(struct eduimenu_s *menu, struct eduimenu_s *parent);
    static void cbEdTimingSelect(struct eduimenu_s *menu, struct eduiitem_s *item, u32 value);
    static void edTimingInit();
    static void edTimingEnter();
    static i32 edTimingProc(f32 delta_time, struct FRAME_PAD *pad);
    static void edTimingRender();

    i32 GetThingCount() {
        return count;
    }

    BaseThing **things;  // 0x04
    i32 max_things;      // 0x08
    i32 count;           // 0x0c
    i32 permanent_count; // 0x10
    i32 pending;         // 0x14
    i32 timebar;         // 0x18
    i32 timing_thing;    // 0x1c
    i32 timing_state;    // 0x20
};

enum {
    THING_SKIP_REMOVE_DEPENDANCIES = 0,
    THING_SKIP_ENTER_LEVEL = 1,
    THING_SKIP_EXIT_LEVEL = 2,
    THING_SKIP_RESET = 3,
    THING_SKIP_PROCESS = 4,
    THING_SKIP_PROCESS_EVEN_WHEN_PAUSED = 5,
    THING_SKIP_PROCESS_ONLY_WHEN_PAUSED = 6,
    THING_SKIP_RENDER = 7,
    THING_SKIP_DISPLAY = 8,
    THING_SKIP_EFFECTS = 9
};

void ThingManager::EnterLevelThings(ThingLevelData *data) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != NULL && things[i]->IsActionEnabled(THING_SKIP_ENTER_LEVEL)) {
            things[i]->EnterLevel(data);
        }
    }
}

i32 ResetGizmoType(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
    if (type_id == -1 && name != NULL) {
        type_id = GizmoGetTypeIDByName(gizmo_sys, name);
    }
    if (type_id != -1) {
        GIZMOSET *set = &gizmo_sys->sets[type_id];
        set->count = 0;
        memset(set->gizmos, 0, set->max_count * sizeof(GIZMO));
        return 1;
    }
    return 0;
}

struct GIZMOIndy2 { // size 0xc
    u8 pad00[0x8];
    u8 type_id; // 0x8
};

// from saga-pc legoapi/gizmo.cpp
struct AISYS;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZMOPICKUP;
struct GIZSPECIAL_s;
struct GIZSPINNER_s;
struct GIZTURRET_s;
struct LEDGE_s;
struct NUPORTAL;
struct SHARD_s;
struct SIGNAL_s;
struct TUBE;
struct gizforce_s;
struct nuhspecial_s;
struct pushblock_s;
struct techno_s;
struct zipup_s;
struct gizmo_s;

typedef struct gizmo_s {
    // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s *bomb_generator;
        struct LEDGE_s *ledge;
        struct zipup_s *zipup;
        struct TIGHTROPE_s *tightrope;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct gizforce_s *force;
        struct gizobstacle_s *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_s *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_s *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    i16 user_index; // 0x4
    u8 type_id;     // 0x6
    u8 pad07;
} GIZMOTcs;

typedef struct gizmofns_s {
    u8 pad00[0x28];
    void *get_num_outputs_fn; // 0x28
    u8 pad2c[0x44];
} GIZMOFNSTcs;

typedef struct gizmotype_s {
    // size 0x9c
    char name[32];
    u8 pad20[0x8];
    GIZMOFNSTcs fns; // 0x28
    u8 pad98[0x34];
} GIZMOTYPETcs;

typedef struct gizmotypes_s {
    // size 0xc
    i32 count;
    u8 pad04[0x4];
    GIZMOTYPETcs *types; // 0x8
} GIZMOTYPESTcs;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct level_script_process_s {
    // size 0xdc
    char name[16];
    u8 pad10[0xcc];
} LEVEL_SCRIPT_PROCESS;

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
struct gizobstacle_s;

typedef struct gizobstacle_s {
    // size 0xa0
    char name[16];
    u8 pad10[0x90];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 GizmoGetNumOutputs(void *system, GIZMOTcs *gizmo) {
    GIZMOTYPESTcs *types = (*(GIZMOTYPESTcs **)&(*(struct GIZMOTYPES_s **)&gizmotypes));
    i32 (*get_count)(GIZMOTcs *);
    if (types == NULL || system == NULL || gizmo == NULL) {
        return 0;
    }
    if (gizmo->type_id < types->count) {
        get_count = (i32(*)(GIZMOTcs *))types->types[gizmo->type_id].fns.get_num_outputs_fn;
        if (get_count != NULL) {
            return get_count(gizmo);
        }
    }
    return 1;
}

char *GizmoGetName(GIZMO *gizmo) {
    GIZMOTYPES *types = gizmotypes;
    if (types != NULL && gizmo != NULL && ((GIZMOIndy2 *)gizmo)->type_id < types->count) {
        GIZMOGETGIZMONAMEFN get_name = types->types[((GIZMOIndy2 *)gizmo)->type_id].fns.get_gizmo_name_fn;
        if (get_name != NULL) {
            return get_name(gizmo);
        }
    }
    // NOLINTNEXTLINE(clang-diagnostic-return-type)
}

unsigned char NuToUpper(unsigned char c);

i32 GizmoNameUsesPrefix(char *name, char *prefix) {
    if (name == NULL || prefix == NULL) {
        return 0;
    }
    while (*name != '\0') {
        if (NuToUpper(*name) != NuToUpper(*prefix)) {
            return 0;
        }
        ++prefix;
        ++name;
    }
    return 1;
}

void FUN_007defd0(GIZMOSYS_s *gizmo_sys) {
    if (gizmo_sys != NULL && gizmo_sys->error_log != NULL) {
        memset(gizmo_sys->error_log, 0, gizmoerrorlogsize);
    }
    gizmo_sys->flags &= ~3;
}
