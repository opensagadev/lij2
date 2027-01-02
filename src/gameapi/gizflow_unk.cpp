// from lb1 gameapi/gizflow_unk.cpp
#include "emptystring_unk.h"
#include <string.h>
// gameapi/gizflow_unk.cpp: gizmo flow box script parsers (saga
// legoapi/gizmo/base/gizflow.cpp); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "gizmo_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

struct GIZMOSYS_s;
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);

struct GIZFLOW_s {
    GIZMOSYS_s *gizmo_sys;
};

struct FLOWBOX_s {
    u8 pad00[0xd - 0x0];
    u8 type;
    // 0x3
    u8 runtime_id;
    u8 pad0f[0x14 - 0xf];

    union {
        void *data;                      // 0xc
        u8 *condition_data;              // 0xc
        struct FLOWBOXACTION_s *actions; // 0xc
    };

    union {
        u16 state_flags; // 0xa

        struct {
            u16 enabled : 1;           // 0x0a:0
            u16 finished : 1;          // 0x0a:1
            u16 start_invisible : 1;   // 0x0a:2
            u16 end_invisible : 1;     // 0x0a:3
            u16 end_deactivated : 1;   // 0x0a:4
            u16 latched : 1;           // 0x0a:5
            u16 reverse : 1;           // 0x0a:6
            u16 reverse_invisible : 1; // 0x0a:7
            u16 triggered : 1;         // 0x0a:8
            u16 monitor_inputs : 1;    // 0x0a:9
            u16 output_state : 1;      // 0x0a:10
            u16 unk0b : 1;             // 0x0a:11
            u16 output_only : 1;       // 0x0a:12
            u16 story_mode : 1;        // 0x0a:13
            u16 freeplay : 1;          // 0x0a:14
        };
    };

    u8 pad1a[0x20 - 0x1a];
};

struct FLOWCONDITIONTYPE {
    i32 type;
    char *name;
    void (*load)(NUFPAR *parser);
};

struct FLOWREMAP {
    i16 parents[16];       // 0x00
    i16 children[32];      // 0x20
    u8 parent_outputs[16]; // 0x60
};

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef void (*GIZACTIONFN)(struct GIZFLOW *, struct FLOWBOX *, char **, i32);

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef struct GIZACTIONDEF { // size 0x8
    const char *name;         // 0x0
    GIZACTIONFN action_fn;    // 0x4
} GIZACTIONDEF;

#include "timer_unk.h"

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

struct GIZACTIONDEFN_s {
    char *name; // 0x0
    u8 pad4[4];
    void (*load)(GIZFLOW_s *gizflow, FLOWBOX_s *flowbox, char **parameters,
                 i32 parameter_count); // 0x8
};

struct FLOWBOXACTION_s {
    FLOWBOXACTION_s *next;       // 0x0
    char **parameters;           // 0x4
    i32 parameter_count;         // 0x8
    GIZACTIONDEFN_s *definition; // 0xc
};

void GizFlowConfigSumBox(NUFPAR *parser);
void xFlowBoxCount(nufpar_s *parser);
void GizFlowConfigCollapse(NUFPAR *parser);
void GizFlowConfigFlowBox(NUFPAR *parser);
void xAIAssistID(NUFPAR *parser);
void xAction(NUFPAR *parser);
void xChild(NUFPAR *parser);
void xCondition(NUFPAR *parser);
void xGizmo(NUFPAR *parser);
void xName(NUFPAR *parser);
void xNumGizmos(NUFPAR *parser);
void xParent(NUFPAR *parser);
void xChild_Col(NUFPAR *parser);
void xParent_Col(NUFPAR *parser);
void xEndDeact(NUFPAR *parser);
void xEndInvis(NUFPAR *parser);
void xGizRandomTime(NUFPAR *parser);
void xGizTimer(NUFPAR *parser);
void xGizmoName(NUFPAR *parser);
void xGizmoType(NUFPAR *parser);
void xNotFreeplay(NUFPAR *parser);
void xNotStoryMode(NUFPAR *parser);
void xOutputOnly(NUFPAR *parser);
void xRand_NumOutputs(NUFPAR *parser);
void xRand_OutputChance(NUFPAR *parser);
void xReverse(NUFPAR *parser);
void xReverseInvis(NUFPAR *parser);
void xStartInvis(NUFPAR *parser);
void xConditionType(NUFPAR *parser);
void xMonitorInputs(NUFPAR *parser);

FLOWCONDITIONTYPE ConditionTypes[7] = {
    {0, "All"}, {1, "Any"}, {2, "None"}, {3, "Sum", GizFlowConfigSumBox}, {4, "loop"}, {5, "exactly", GizFlowConfigSumBox}, {-1}};
NUFPCOMJMP cfgtab_gitcount[2] = {{"FlowBox", xFlowBoxCount}, {0, 0}};
NUFPCOMJMP cfgtab_git[3] = {{"FlowBox", GizFlowConfigFlowBox}, {"Collapse", GizFlowConfigCollapse}, {0, 0}};
NUFPCOMJMP cfgtab_flowbox[9] = {{"Parent", xParent},        {"Child", xChild},           {"Gizmo", xGizmo},
                                {"Condition", xCondition},  {"Action", xAction},         {"Name", xName},
                                {"Num_Gizmos", xNumGizmos}, {"AIAssistId", xAIAssistID}, {0, 0}};
NUFPCOMJMP cfgtab_collapse[3] = {{"Parent", xParent_Col}, {"Child", xChild_Col}, {0, 0}};
NUFPCOMJMP cfgtab_Gizmo[15] = {{"Type", xGizmoType},
                               {"Name", xGizmoName},
                               {"StartInvisible", xStartInvis},
                               {"FinishedInvisible", xEndInvis},
                               {"FinishedDeactive", xEndDeact},
                               {"Reverse", xReverse},
                               {"RevInvis", xReverseInvis},
                               {"NotStoryMode", xNotStoryMode},
                               {"NotFreeplay", xNotFreeplay},
                               {"OutputOnly", xOutputOnly},
                               {"Timer", xGizTimer},
                               {"RandomTime", xGizRandomTime},
                               {"NumRandomOutputs", xRand_NumOutputs},
                               {"RandomOutputChance", xRand_OutputChance},
                               {0, 0}};
NUFPCOMJMP cfgtab_Condition[3] = {{"Type", xConditionType}, {"MonitorInputs", xMonitorInputs}, {0, 0}};
// Checksum of the current loop-input walk; 0 is skipped on wrap.
u8 g_unk00967060 = 1;
static i8 load_conditionParam = 0;
static i8 load_t_randomTime = 0;
static i32 load_r_noutputs = 0;
static char load_gizmoname[32] = {0};
static u8 load_parent_output_ix[16] = {0};
static FLOWREMAP *remap = 0;
static i16 load_g_flags = 0;
static i32 load_r_outputChance[8] = {0};
static char load_name[32] = {0};
static i32 load_numgizmos = 0;
static i32 load_conditiontype = 0;
static f32 load_t_time = 0.0f;
static f32 load_t_time2 = 0.0f;
static i32 numRemaps = 0;
static i32 load_children[32] = {0};
static i32 load_parents[16] = {0};
static i32 load_gizmotype = 0;
extern "C" GIZACTIONDEFN_s *gizactiondefs = 0;
static GIZFLOW_s *load_gizflow = 0;
static i32 load_nflowboxes = 0;
static FLOWBOX_s *load_flowbox = 0;
static i32 load_nparents = 0;
static i32 load_nchildren = 0;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXACTION {
    // size 0x10
    void *unk0;
    struct FLOWBOXACTION *next;
    char **parameters;
    // 0x4
    i32 parameter_count;
    // 0x8
    struct GIZACTIONDEF *definition; // 0xc
} FLOWBOXACTION;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
struct FLOWBOX {
    // size 0x20
    u8 parent_count;
    // 0x00
    u8 loop_parent_count;
    // 0x01
    u8 child_count;
    u8 pad03[0x4 - 0x3];

    // 0x03

    union { // size 0x4
        i32 runtime_id;

        struct {                            // size 0x4
            u8 ai_trigger_group;            // 0x04
            u8 unknown_05_trigger_group[3]; // 0x05
        };
    };

    // 0x04

    u8 last_process_frame;
    // 0x08
    u8 loop_checksum;

    // 0x09

    u8 pad0a[0xd - 0xa];
    u8 type;
    u8 pad0e[0x12 - 0xe];

    union { // size 0x2
        u16 state_flags;

        struct {                       // size 0x2
            u16 enabled : 1;           // 0x0a:0
            u16 finished : 1;          // 0x0a:1
            u16 start_invisible : 1;   // 0x0a:2
            u16 end_invisible : 1;     // 0x0a:3
            u16 end_deactivated : 1;   // 0x0a:4
            u16 latched : 1;           // 0x0a:5
            u16 reverse : 1;           // 0x0a:6
            u16 reverse_invisible : 1; // 0x0a:7
            u16 triggered : 1;         // 0x0a:8
            u16 monitor_inputs : 1;    // 0x0a:9
            u16 output_state : 1;      // 0x0a:10
        };
    };

    void *data; // 0x14
    FLOWBOX **parents;
    // 0x14
    u8 *output_indices;
    // 0x18
    char *name;
    // 0x10
    FLOWBOX **children; // 0x1c
};

// TCS layout, from saga-pc legoapi/gizmo/base/gizactions.h
typedef struct GIZFLOW {       // size 0x10
    void *gizmo_sys;           // 0x0
    i32 flowbox_count;         // 0x4
    struct FLOWBOX *flowboxes; // 0x8
    u8 frame;                  // 0xc
    u8 pointers_need_reset;    // 0xd
} GIZFLOW;

struct FLOWBOXGIZMO {
    void *gizmo;
    char *name;
};

struct FLOWBOXGIZMODATA {
    i32 gizmo_count;
    i32 capacity;
    FLOWBOXGIZMO **gizmos;
};

void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);

extern i32 FreePlay;

typedef struct FLOWBOX_CALLBACKS {
    void (*reset)(struct GIZFLOW *, FLOWBOX *);
    i32 (*process)(struct GIZFLOW *, FLOWBOX *, u8);
    i32 (*check_output)(struct GIZFLOW *, FLOWBOX *, u8);
} FLOWBOX_CALLBACKS;

extern const FLOWBOX_CALLBACKS flowbox_callbacks[3];

extern GIZMOTYPES *gizmotypes;

void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 visible, i32 b);

void ResetGizmoFlowBox(GIZFLOW *system, FLOWBOX *box);

i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, struct GIZMO_s *gizmo, i32 a, i32 b);

i32 CheckOutputGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output);

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXCONDITION { // size 0x2
    u8 operation;                 // 0x0
    u8 threshold;                 // 0x1
} FLOWBOXCONDITION;

i32 ProcessConditionFlowBox(GIZFLOW *flow, FLOWBOX *box, u8 frame);

i32 CheckOutputConditionFlowBox(GIZFLOW *flow, FLOWBOX *box, u8 output);

void GizmoActivateReverse(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 reverse, i32 visibility, i32 c);

i32 CheckOutputActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output);

static __forceinline void MarkParentsReversed(FLOWBOX *box) {
    i32 i;
    box->state_flags |= 0x120;
    for (i = 0; i < box->parent_count; ++i) {
        if (box->parents[i]->type == 1) {
            box->parents[i]->state_flags |= 0x200;
        }
        if (box->parents[i]->type == 0 && box->parents[i]->reverse) {
            box->parents[i]->state_flags |= 0x100;
            box->parents[i]->state_flags |= 0x20;
        }
    }
}

void ProcessFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame);

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
void NuFParPopCom(NUFPAR *parser);

// from saga-pc legoapi/gizflow.cpp
void GizFlowConfigCollapse(NUFPAR *parser) {
    load_nparents = 0;
    load_nchildren = 0;
    NuFParPushCom(parser, cfgtab_collapse);
    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    remap[numRemaps].parents[load_nparents] = -1 - numRemaps;
    remap[numRemaps].children[load_nchildren] = -1 - numRemaps;
    ++numRemaps;
}

void xParent_Col(NUFPAR *parser) {
    if (load_nparents < 16) {
        remap[numRemaps].parents[load_nparents] = NuFParGetInt(parser);
        remap[numRemaps].parent_outputs[load_nparents++] = NuFParGetInt(parser);
    }
}

void xChild_Col(NUFPAR *parser) {
    if (load_nchildren < 32) {
        remap[numRemaps].children[load_nchildren++] = NuFParGetInt(parser);
    }
}

static void remapParent(i32 id) {
    i32 slot = -1 - id;
    for (i32 i = 0; load_nparents < 16; ++i) {
        i16 parent = remap[slot].parents[i];
        if (parent == id) {
            break;
        }
        if (parent < 0) {
            remapParent(parent);
        } else {
            load_parents[load_nparents] = parent;
            load_parent_output_ix[load_nparents] = remap[slot].parent_outputs[i];
            ++load_nparents;
        }
    }
}

static void remapChildren(i32 id) {
    i32 slot = -1 - id;
    for (i32 i = 0; load_nchildren < 32; ++i) {
        i16 child = remap[slot].children[i];
        if (child == id) {
            break;
        }
        if (child < 0) {
            remapChildren(child);
        } else {
            load_children[load_nchildren++] = child;
        }
    }
}

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *end, i32 size);

static VARIPTR *load_buff;
static VARIPTR *load_endbuff;

void xFlowBoxCount(nufpar_s *parser);

void GizFlowConfigFlowBox(NUFPAR *parser);

void xParent(NUFPAR *parser) {
    if (load_nparents < 16) {
        i32 parent = NuFParGetInt(parser);
        if (parent < 0) {
            NuFParGetInt(parser);
            remapParent(parent);
        } else {
            load_parents[load_nparents] = parent;
            load_parent_output_ix[load_nparents] = NuFParGetInt(parser);
            ++load_nparents;
        }
    }
}

void xChild(NUFPAR *parser) {
    if (load_nchildren < 32) {
        i32 child = NuFParGetInt(parser);
        if (child < 0) {
            remapChildren(child);
        } else {
            load_children[load_nchildren++] = child;
        }
    }
}

typedef struct GIZMO_s GIZMO;
GIZMO *createGizTimer(void *unused, f32 time, i32 random_time, char *name);
GIZMO *createGizRandom(void *unused, i32 output_count, i32 *output_weights, char *name);
GIZMO_s *createGizSpecial(void *unused, char *name);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
void Unk_00653450(void);
int NuStrNCat(char *dst, const char *src, int n);

extern i32 gizspecial_gizmotype_id;
extern i32 gizrandom_gizmotype_id;
extern i32 giztimer_gizmotype_id;

void xGizmo(NUFPAR *parser);

void xGizmoType(NUFPAR *parser);

void xGizmoName(NUFPAR *parser) {
    NuFParGetWord(parser);
    if (parser->word_buf != 0) {
        NuStrNCpy(load_gizmoname, parser->word_buf, 32);
    }
}

void xStartInvis(NUFPAR *parser) {
    load_g_flags |= 1;
}

void xEndDeact(NUFPAR *parser) {
    load_g_flags |= 8;
}

void xEndInvis(NUFPAR *parser) {
    load_g_flags |= 2;
}

void xReverse(NUFPAR *parser) {
    load_g_flags |= 4;
}

void xReverseInvis(NUFPAR *parser) {
    load_g_flags |= 0x80;
}

void xNotFreeplay(NUFPAR *parser) {
    load_g_flags |= 0x40;
}

void xNotStoryMode(NUFPAR *parser) {
    load_g_flags |= 0x20;
}

void xOutputOnly(NUFPAR *parser) {
    load_g_flags = 0x10;
}

void xGizTimer(NUFPAR *parser);

void xGizRandomTime(NUFPAR *parser) {
    load_t_randomTime = 1;
}

void xRand_NumOutputs(NUFPAR *parser) {
    load_r_noutputs = NuFParGetInt(parser);
}

void xRand_OutputChance(NUFPAR *parser) {
    i32 index = NuFParGetInt(parser);
    load_r_outputChance[index] = NuFParGetInt(parser);
}

void xName(NUFPAR *parser) {
    NuFParGetWord(parser);
    if (parser->word_buf != 0) {
        NuStrNCpy(load_name, parser->word_buf, 32);
    }
}

void xNumGizmos(NUFPAR *parser) {
    load_numgizmos = NuFParGetInt(parser);
}

void xAIAssistID(NUFPAR *parser);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/gizflow.cpp
void GizFlowConfigSumBox(NUFPAR *parser) {
    load_conditionParam = (i8)NuFParGetInt(parser);
}

void xCondition(NUFPAR *parser);

void xConditionType(NUFPAR *parser) {
    i32 index = 0;
    NuFParGetWord(parser);
    for (FLOWCONDITIONTYPE *type = ConditionTypes; type->type != -1; type++, index++) {
        if (load_conditiontype != -1) {
            break;
        }
        if (NuStrICmp(type->name, parser->word_buf) == 0) {
            void (*load)(NUFPAR *) = type->load;
            load_conditiontype = index;
            if (load != 0) {
                load(parser);
            }
        }
    }
}

void xMonitorInputs(NUFPAR *parser);

struct FLOWBOXACTION_s;

extern "C" {}

// from saga-pc legoapi/gizflow.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
struct nufpar_sTcs;

typedef struct nufpar_sTcs {
    u8 pad00[0x910];

    union { // size 0x4
        char *word_buffer_ptr;
        u16 *word_buffer_wide; // the word of a UTF-16 file
    }; // 0x510
} NUFPARTcs;

typedef i32 (*NuFParGetWord_fn)(NUFPARTcs *parser);

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct GIZFLOW_CONDITION_TYPE GIZFLOW_CONDITION_TYPE;

struct GIZFLOW_CONDITION_TYPE {
    // size 0xc
    i32 type;
    char *name;                // 0x4
    void (*load)(NUFPARTcs *); // 0x8
};

void GizFlowConfigConditionType(NUFPARTcs *parser);
void GizFlowConfigMonitorInputs(NUFPARTcs *parser);

void GizFlowConfigConditionType(NUFPARTcs *parser) {
    i32 index;
    GIZFLOW_CONDITION_TYPE *type;

    index = 0;
    ((NuFParGetWord_fn)NuFParGetWord)(parser);
    for (type = ((GIZFLOW_CONDITION_TYPE *)&ConditionTypes); type->type != -1 && load_conditiontype == -1; ++index, ++type) {
        if (NuStrICmp(type->name, parser->word_buffer_ptr) == 0) {
            load_conditiontype = index;
            if (type->load != NULL) {
                type->load(parser);
            }
        }
    }
}

void GizFlowConfigMonitorInputs(NUFPARTcs *parser) {
    load_flowbox->state_flags |= 0x200;
}

static GIZACTIONDEFN_s *GizFlowFindActionDef(char *name) {
    GIZACTIONDEFN_s *definition = gizactiondefs;
    if (definition == NULL) {
        return NULL;
    }
    while (definition->name != NULL) {
        if (NuStrICmp(name, definition->name) == 0) {
            return definition;
        }
        ++definition;
    }
    return NULL;
}

void xAction(NUFPAR *parser);

void ProcessFlowBox(struct GIZFLOW *system, FLOWBOX *box, u8 frame);

struct GIZVIEW {
    u8 pad0[6];
    u8 type_id;
};

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);

typedef void nufpcomfn(NUFPAR *parser);
nufpcomfn *NuFParSetInterpreterErrorHandler(nufpcomfn *fn);
i32 NuFileOpen(char *path, i32 mode);
void NuFileClose(i32 file);
NUFPAR *NuFParOpen(i32 file_handle);
void NuFParClose(NUFPAR *parser);
void Unk_00653440(char *path);

extern i32 FreePlay;

struct FLOWPROGRESS {
    i32 valid;            // 0x000
    u32 enabled[20];      // 0x004
    u32 triggered[20];    // 0x054
    u32 finished[20];     // 0x0a4
    u32 latched[20];      // 0x0f4
    u32 output_state[20]; // 0x144
};

extern i32 FreePlay;
i32 ProcessGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame);

i32 ProcessActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame);

extern const FLOWBOX_CALLBACKS flowbox_callbacks[3];

#define LOG_INFO_IF(...)

i32 CheckOutputConditionFlowBox(GIZFLOW *flow, FLOWBOX *box, u8 output) {
    i32 result = 0;
    if (box->monitor_inputs) {
        u16 old = box->output_state;
        box->output_state = 1;
        result = flowbox_callbacks[box->type].process(flow, box, 0) != 0;
        box->output_state = old;
    } else if (box->finished) {
        result = 1;
    }
    if (output == 0) {
        return result;
    }
    if (output == 1) {
        return !result;
    }
    return 0;
}

// from saga-pc legoapi/gizflow.cpp
void PerformActionFlowBox(GIZFLOW *system, FLOWBOX *box) {
    FLOWBOXACTION *action;
    if (box == NULL || box->type != 2) {
        return;
    }
    for (action = (FLOWBOXACTION *)box->data; action != NULL; action = action->next) {
        if (action->definition != NULL && action->definition->action_fn != NULL) {
            LOG_INFO_IF(GameTimer.update_count < 2, "Giz action before: definition=%p function=%p", action->definition,
                        (void *)action->definition->action_fn);
            action->definition->action_fn(system, box, action->parameters, action->parameter_count);
            LOG_INFO_IF(GameTimer.update_count < 2, "Giz action after: system=%p box=%p", system, box);
        }
    }
}

void xFlowBoxCount(nufpar_s *parser) {
    ++load_nflowboxes;
}

// from saga-pc legoapi/gizflow.cpp
void xGizmo(NUFPAR *parser) {
    FLOWBOXGIZMODATA *data;
    i32 name_size;

    if (load_flowbox == NULL) {
        return;
    }
    data = (FLOWBOXGIZMODATA *)load_flowbox->data;
    load_flowbox->type = 0;
    load_gizmotype = -1;
    load_g_flags = 0;
    load_t_randomTime = 0;
    if (data == NULL) {
        load_flowbox->data = GizmoBufferAlloc(load_buff, load_endbuff, sizeof(FLOWBOXGIZMODATA));
        data = (FLOWBOXGIZMODATA *)load_flowbox->data;
        data->capacity = load_numgizmos;
        data->gizmos = (FLOWBOXGIZMO **)GizmoBufferAlloc(load_buff, load_endbuff, load_numgizmos * sizeof(FLOWBOXGIZMO *));
        data->gizmo_count = 0;
    }
    NuStrCpy(load_gizmoname, "");
    NuFParPushCom(parser, cfgtab_Gizmo);
    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    if (load_gizmotype < 0 || NuStrLen(load_gizmoname) == 0) {
        return;
    }
    name_size = NuStrLen(load_gizmoname);
    name_size += NuStrLen(gizmotypes->types[load_gizmotype].prefix);
    data->gizmos[data->gizmo_count] = (FLOWBOXGIZMO *)GizmoBufferAlloc(load_buff, load_endbuff, sizeof(FLOWBOXGIZMO));
    data->gizmos[data->gizmo_count]->name = (char *)GizmoBufferAlloc(load_buff, load_endbuff, name_size + 1);
    NuStrCpy(data->gizmos[data->gizmo_count]->name, load_gizmoname);
    if (load_gizmotype == giztimer_gizmotype_id) {
        data->gizmos[data->gizmo_count]->gizmo = createGizTimer(NULL, load_t_time, load_t_randomTime, load_gizmoname);
    } else if (load_gizmotype == gizrandom_gizmotype_id) {
        data->gizmos[data->gizmo_count]->gizmo = createGizRandom(NULL, load_r_noutputs, load_r_outputChance, load_gizmoname);
    } else if (load_gizmotype == gizspecial_gizmotype_id) {
        data->gizmos[data->gizmo_count]->gizmo = createGizSpecial(NULL, load_gizmoname);
        if (data->gizmos[data->gizmo_count]->gizmo != NULL) {
            NuStrCpy(data->gizmos[data->gizmo_count]->name, gizmotypes->types[load_gizmotype].prefix);
            NuStrNCat(data->gizmos[data->gizmo_count]->name, load_gizmoname, 32 - NuStrLen(gizmotypes->types[load_gizmotype].prefix));
        }
    } else {
        data->gizmos[data->gizmo_count]->gizmo = GizmoFindByName(load_gizflow->gizmo_sys, load_gizmotype, load_gizmoname);
        if (data->gizmos[data->gizmo_count]->gizmo == NULL) {
            // empty in the exe: a stripped "missing gizmo" report
            ((void (*)(char *, i32))Unk_00653450)(load_gizmoname, load_gizmotype);
        }
    }
    ++data->gizmo_count;
    load_flowbox->start_invisible = (load_g_flags & 1) != 0;
    load_flowbox->end_invisible = (load_g_flags & 2) != 0;
    load_flowbox->end_deactivated = (load_g_flags & 8) != 0;
    load_flowbox->reverse = (load_g_flags & 4) != 0;
    load_flowbox->reverse_invisible = (load_g_flags & 0x80) != 0;
    load_flowbox->output_only = (load_g_flags & 0x10) != 0;
    load_flowbox->story_mode = (load_g_flags & 0x40) == 0;
    load_flowbox->freeplay = (load_g_flags & 0x20) == 0;
}

void xGizTimer(NUFPAR *parser) {
    load_t_time = NuFParGetFloat(parser);
    load_t_time2 = NuFParGetFloat(parser);
}

void xAIAssistID(NUFPAR *parser) {
    load_flowbox->runtime_id = NuFParGetInt(parser);
}

void xCondition(NUFPAR *parser) {
    if (load_flowbox == 0) {
        return;
    }
    load_flowbox->type = 1;
    load_conditiontype = -1;
    load_conditionParam = -1;
    NuStrCpy(load_gizmoname, "");
    NuFParPushCom(parser, cfgtab_Condition);
    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    if (load_conditiontype >= 0) {
        u8 *condition = (u8 *)GizmoBufferAlloc(load_buff, load_endbuff, 0);
        if (condition != 0) {
            condition[0] = load_conditiontype;
            condition[1] = load_conditionParam;
        }
        load_flowbox->condition_data = condition;
    }
}

// A copy of text in the level buffer, NULL for an empty string.
static char *GizFlowCopyString(char *text, VARIPTR *buffer, VARIPTR *end) {
    char *copy = NULL;
    if (text != NULL) {
        i32 length = NuStrLen(text);
        if (length != 0) {
            copy = (char *)GizmoBufferAlloc(buffer, end, length + 1);
            NuStrCpy(copy, text);
        }
    }
    return copy;
}

// keyword "Action" in table 0x00966ec8
void xAction(NUFPAR *parser) {
    i32 i;
    FLOWBOXACTION_s *previous = NULL;
    char parameters[16][64];
    GIZACTIONDEFN_s *definition;
    FLOWBOXACTION_s *action;
    i32 count;

    if (load_flowbox == NULL) {
        return;
    }
    load_flowbox->type = 2;

    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        definition = GizFlowFindActionDef(parser->word_buf);
        if (definition == NULL) {
            continue;
        }
        action = (FLOWBOXACTION_s *)GizmoBufferAlloc(load_buff, load_endbuff, sizeof(FLOWBOXACTION_s));
        if (action == NULL) {
            continue;
        }
        memset(action, 0, sizeof(*action));
        if (previous != NULL) {
            previous->next = action;
        } else {
            load_flowbox->actions = action;
        }
        previous = action;
        action->definition = definition;
        count = 0;
        while (NuFParGetWord(parser)) {
            if (NuStrCmp(parser->word_buf, "\\") == 0) {
                NuFParGetLine(parser);
            } else {
                NuStrCpy(parameters[count++], parser->word_buf);
            }
        }
        if (count != 0) {
            action->parameters = (char **)GizmoBufferAlloc(load_buff, load_endbuff, count * sizeof(char *));
            if (action->parameters != NULL) {
                action->parameter_count = count;
                for (i = 0; i < count; ++i) {
                    action->parameters[i] = GizFlowCopyString(parameters[i], load_buff, load_endbuff);
                }
            }
            if (definition->load != NULL) {
                definition->load(load_gizflow, load_flowbox, action->parameters, action->parameter_count);
            }
        }
    }
}

// from saga-pc legoapi/gizflow.cpp
FLOWBOX *FlowBoxFindByName(GIZFLOW *system, char *name) {
    i32 i;
    if (system == NULL || name == NULL) {
        return NULL;
    }
    for (i = 0; i < system->flowbox_count; ++i) {
        if (NuStrICmp(system->flowboxes[i].name, name) == 0) {
            return &system->flowboxes[i];
        }
    }
    return NULL;
}
