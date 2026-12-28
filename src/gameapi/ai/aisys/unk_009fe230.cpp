// from lb1 gameapi/ai/aisys/AIBugPit.cpp

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nu3d/nuspecial.h"
#include "../../../nu2api/nucore/common.h"
#include "../../../nu2api/nucore/nufile.h"
#include "../../../nu2api/nucore/nulist.h"
#include "../../../nu2api/nucore/numem.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../../../nu2api/nucore/nuthread.h"
#include "../../../nu2api/nufile/nufpar.h"
#include "../../../nu2api/numath/nufloat.h"
#include "../../../nu2api/numath/nuinline_unk.h"
#include "../../../nu2api/numath/numtx_inline_unk.h"
#include "../../../nu2api/numath/nuplane.h"
#include "../../../nu2api/numath/nurand.h"
#include "../../../nu2api/numath/nutrig.h"
#include "../../../nu2api/numath/nutrig_unk.h"
#include "../../emptystring_unk.h"
#include "../../gameapi_types.h"
#include "../ai_types.h"
#include "../aisys_alloc.h"
#include "../aisys_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

AISTATE *AIStateFind(char *name, AISCRIPT *script);

struct AICREATURE_s;

typedef struct AICONDITION_s {
    NULISTLNK list_node;      // 0x00
    f32 param_value;          // 0x08
    i8 comparison;            // 0x0c
    i8 param_index;           // 0x0d
    u16 flags;                // 0x0e
    char *complex_expression; // 0x10

    union {
        char *arg; // 0x14
        i32 argument;
    };

    i32 initialized_argument;                  // 0x18
    void *definition;                          // 0x1c
    char *next_state_name;                     // 0x20
    struct AISTATE_s *next_state;              // 0x24
    struct AICONDITION_s *parameter_condition; // 0x28
} AICONDITION;

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
AISTATE *AIStateFind(char *name, AISCRIPT *script);

f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS *processor, char *param);

struct AISYS_s;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
#undef BE0L

#undef BE0N

#undef BE0HEAD

#undef BEND

#undef BEEO

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

struct AISYS_s;
struct AISCRIPT_s;
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

void FUN_006b3b20(void *list, void *packet, void *proc);

static void FUN_006b3b20(NULISTHDR *conditions, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICONDITION *condition, i32 stack_index) {
    AICONDITION *remaining;

    if (processor->param_stack[stack_index].force_complex_eval != 0) {
        if (processor->param_stack[stack_index].is_first_time_state != 0) {
            remaining = (AICONDITION *)NuListGetNext(conditions, (NULISTLNK *)condition);
            while (remaining != NULL) {
                if ((remaining->flags & 8) != 0) {
                    processor->param_stack[stack_index].complex_params[remaining->param_index] =
                        AIParamToFloatEx(packet, processor, remaining->complex_expression);
                }
                remaining = (AICONDITION *)NuListGetNext(conditions, &remaining->list_node);
            }
        }
        processor->param_stack[stack_index].force_complex_eval = 0;
    }
}

static AICONDITION *FUN_006b3ba0(i32 stack_index, AISYS_s *system, NULISTHDR *conditions, AIPACKET_s *packet,
                                 AISCRIPTPROCESS_s *processor) {
    AICONDITION *condition;

    if (processor != NULL && conditions != NULL) {
        for (condition = (AICONDITION *)NuListGetHead(conditions); condition != NULL;
             condition = (AICONDITION *)NuListGetNext(conditions, &condition->list_node)) {
            if (condition->definition != NULL && FUN_006b2650((AISYS_s *)system, (AISCRIPTPROCESS_s *)processor, (AIPACKET_s *)packet,
                                                              (AICONDITION_s *)condition, stack_index) != 0) {
                if ((condition->flags & 1) == 0) {
                    FUN_006b3b20(conditions, packet, processor, condition, stack_index);
                    processor->param_stack[stack_index].is_first_time_state = 0;
                    return condition;
                }
            } else {
                while (condition != NULL && (condition->flags & 1) != 0) {
                    condition = (AICONDITION *)NuListGetNext(conditions, &condition->list_node);
                    if (condition == NULL) {
                        break;
                    }
                    if (processor->param_stack[stack_index].is_first_time_state != 0 && (condition->flags & 8) != 0) {
                        processor->param_stack[stack_index].complex_params[condition->param_index] =
                            AIParamToFloatEx(packet, processor, condition->complex_expression);
                        condition->param_value = processor->param_stack[stack_index].complex_params[condition->param_index];
                    }
                }
                if (condition == NULL) {
                    break;
                }
            }
        }
        FUN_006b3b20(conditions, packet, processor, condition, stack_index);
        processor->param_stack[stack_index].is_first_time_state = 0;
    }
    return NULL;
}

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);

struct BugPitScriptOwner {
    u8 pad0[8];
    char *list_owner;
    NULISTLNK *cur;
    u32 f10;
    u8 pad14[0x38 - 0x14];
    u8 f38;
    u8 pad39[0x50 - 0x39];
    u32 flags50;
    u8 pad54[0xb5 - 0x54];
    u8 flagsb5;
    u16 fb6;
};

void FUN_006b9720(BugPitScriptOwner *self, char *owner);

i32 AIScriptSetStateByName(AISCRIPTPROCESS_s *processor, char *name) {
    AISTATE *state;

    if (name != NULL && processor != NULL && processor->script != NULL) {
        state = (AISTATE *)AIStateFind(name, (AISCRIPT_s *)processor->script);
        if (state != NULL) {
            FUN_006b9720((BugPitScriptOwner *)processor, (char *)state);
            return 1;
        }
    }
    return 0;
}

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);

static i32 FUN_009fe400(AISCRIPTPROCESS_s *processor, AISYS_s *system, AIPACKET_s *packet) {
    AIREFSCRIPT *reference;
    AISTATE *state_ref_owner;
    AICONDITION *entry_condition;

    if (system != NULL && processor != NULL && processor->script != NULL && processor->active_ref_count < 4) {
        for (reference = (AIREFSCRIPT *)NuListGetHead(&processor->script->ref_scripts); reference != NULL;
             reference = (AIREFSCRIPT *)NuListGetNext(&processor->script->ref_scripts, &reference->list_node)) {
            processor->param_stack[1].is_first_time_state = 1;
            processor->param_stack[1].force_complex_eval = 1;
            if ((NuListGetHead(&reference->conditions) == NULL ||
                 FUN_006b3ba0(1, system, &reference->conditions, packet, processor) != NULL) &&
                reference->script != NULL) {
                processor->param_stack[0].is_first_time_state = 1;
                processor->param_stack[0].force_complex_eval = 1;
                entry_condition = FUN_006b3ba0(0, system, &reference->script->base_state->conditions, packet, processor);
                if (entry_condition != NULL && entry_condition->next_state != reference->script->base_state) {
                    processor->active_refs[processor->active_ref_count] = reference;
                    processor->active_ref_count++;
                    AIScriptProcessorInit((AISYS_s *)system, (AIPACKET_s *)packet, (AISCRIPTPROCESS_s *)processor, NULL, NULL, NULL, 0,
                                          (AISCRIPT_s *)reference->script, (AISTATE_s *)entry_condition->next_state);
                    return 1;
                }
            }
        }
        if (processor->state != NULL) {
            state_ref_owner = processor->state;
            for (reference = (AIREFSCRIPT *)NuListGetHead(&state_ref_owner->ref_scripts); reference != NULL;
                 reference = (AIREFSCRIPT *)NuListGetNext(&state_ref_owner->ref_scripts, &reference->list_node)) {
                processor->param_stack[1].is_first_time_state = 1;
                processor->param_stack[1].force_complex_eval = 1;
                if ((NuListGetHead(&reference->conditions) == NULL ||
                     FUN_006b3ba0(1, system, &reference->conditions, packet, processor) != NULL) &&
                    reference->script != NULL) {
                    processor->param_stack[0].is_first_time_state = 1;
                    processor->param_stack[0].force_complex_eval = 1;
                    entry_condition = FUN_006b3ba0(0, system, &reference->script->base_state->conditions, packet, processor);
                    if (entry_condition != NULL && entry_condition->next_state != reference->script->base_state) {
                        processor->active_refs[processor->active_ref_count] = reference;
                        processor->active_ref_count++;
                        AIScriptProcessorInit((AISYS_s *)system, (AIPACKET_s *)packet, (AISCRIPTPROCESS_s *)processor, NULL, NULL, NULL, 0,
                                              (AISCRIPT_s *)reference->script, (AISTATE_s *)entry_condition->next_state);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);

void FUN_006b9720(BugPitScriptOwner *self, char *owner);
