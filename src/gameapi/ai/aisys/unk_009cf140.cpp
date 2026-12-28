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

typedef struct AICONDITIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    void *init_fn; // 0x8
} AICONDITIONENTRY;

typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

void xInclude(struct nufpar_s *parser);

i32 Action_ClearInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                          f32 dt);

i32 Action_If(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_NotifyStateChange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_PathConnectionObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                  i32 first_time, f32 elapsed);

i32 Action_SetInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                        f32 dt);

extern AICONDITIONENTRY ai_builtin_conditions[52];
extern AISCRIPT *load_aiscript;
extern AICONDITIONENTRY *ai_script_conditions;
extern char *load_path;
extern void *load_pakfile;
extern i32 g_unk01094104;
extern i32 g_unk01094110;
extern struct AISCRIPTPROCESS_s *g_unk010964c0;
struct AIPATH_s;
struct AIPATHNODE_s;

// Lone `ret`s in the shipped build (debug reports compiled out; bodies in
// unk_0069e110.cpp). Static and empty: calls vanish until one passes a pointer
// (xConst), then stay.
static void AIDebugUnk006a10a0(...) {
}

static void AIDebugUnk006a10c0(...) {
}

static AICONDITIONENTRY *AIConditionFind(char *name) {
    AICONDITIONENTRY *c;

    c = ai_script_conditions;
    if (c != NULL && c->name != NULL) {
        do {
            if (NuStrICmp(name, c->name) == 0) {
                return c;
            }
            c++;
        } while (c->name != NULL);
    }
    for (c = ai_builtin_conditions; c->name != NULL; c++) {
        if (NuStrICmp(name, c->name) == 0) {
            return c;
        }
    }
    return NULL;
}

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
i32 NuFParGetWord(NUFPAR *parser);

extern VARIPTR *load_buff;
extern VARIPTR *load_endbuff;
typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);

typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);

f32 AiParseExpression(char *expr);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);

f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS *processor, char *param);

void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag, void *context, u32 flags);

struct AISYS_s;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
i32 AIScriptSetInterrupt(AISCRIPTPROCESS *processor, u8 priority, u8 id, char *state_name, f32 time);

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

struct AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path, char *from_name, char *to_name, i32 *direction);
void AISysGetPathPosEx(AISYS_s *system, NUVEC *position, AIPATHINFO *info, AIPATH_s *path, i32 checks, i32 search_all_paths,
                       f32 *nearest_distance_squared);

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
#undef BE0L

#undef BE0N

#undef BE0HEAD

#undef BEND

#undef BEEO

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

struct AISYS_s;
i32 NuFParGetWord(struct nufpar_s *parser);

void NuFParSuspend(struct nufpar_s *parser);

void NuFParResume(struct nufpar_s *parser);

struct AISCRIPT_s;
void AIScriptOpenPakFileParse(AISCRIPT_s **script, void *pak, char *name, char *path, VARIPTR *buf, VARIPTR *buf_end);

struct Unk6b2800Rec {
    i32 f0;
    i32 f4;
    f32 value;
    u8 op;
    u8 idx;
    u16 flags;
    char *expr;
    char *tok;
    i32 f18;
    void *cond;
    i32 f20;
    i32 f24;
    i32 f28;
};

struct Unk6b2800Src {
    char pad0[4];
    char *sub;
    char *tail;
};

i32 NuAToI(const char *s);

f32 AiParseExpression(char *expr);

i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

static __forceinline int Unk6b2800Op(const char *s, Unk6b2800Rec *r) {
    if (NuStrICmp(s, "=") == 0 || NuStrICmp(s, "==") == 0) {
        r->op = 0;
        return 1;
    }
    if (NuStrICmp(s, "<") == 0) {
        r->op = 1;
        return 1;
    }
    if (NuStrICmp(s, ">") == 0) {
        r->op = 2;
        return 1;
    }
    if (NuStrICmp(s, "<=") == 0) {
        r->op = 3;
        return 1;
    }
    if (NuStrICmp(s, ">=") == 0) {
        r->op = 4;
        return 1;
    }
    if (NuStrICmp(s, "!=") == 0) {
        r->op = 5;
        return 1;
    }
    return 0;
}

static __forceinline int Unk6b2800FirstOp(const char *s, Unk6b2800Rec *r) {
    if (NuStrICmp(s, "=") == 0) {
        r->op = 0;
        return 1;
    }
    if (NuStrICmp(s, "==") == 0) {
        r->op = 0;
        return 1;
    }
    if (NuStrICmp(s, "<") == 0) {
        r->op = 1;
        return 1;
    }
    if (NuStrICmp(s, ">") == 0) {
        r->op = 2;
        return 1;
    }
    if (NuStrICmp(s, "<=") == 0) {
        r->op = 3;
        return 1;
    }
    if (NuStrICmp(s, ">=") == 0) {
        r->op = 4;
        return 1;
    }
    if (NuStrICmp(s, "!=") == 0) {
        r->op = 5;
        return 1;
    }
    return 0;
}

static i32 ConditionsParseLineRunTime(AISYS_s *sys, AIPACKET_s *packet, AISCRIPTPROCESS_s *process, char **args, i32 index) {
    Unk6b2800Src *src = (Unk6b2800Src *)process;
    char *name = args[0];
    void *cond = AIConditionFind(name);
    Unk6b2800Rec rec;
    if (cond != 0) {
        memset(&rec, 0, sizeof(rec));
        rec.cond = cond;
        char *t = args[1];
        int idx = 2;
        if (!Unk6b2800FirstOp(t, &rec)) {
            rec.tok = t;
            t = args[2];
            idx = 3;
            Unk6b2800Op(t, &rec);
        }
        char *e = args[idx];
        if (rec.f28 == 0) {
            char *p = NuStrIStr(e, "param");
            if (p != 0) {
                rec.idx = (u8)NuAToI(p);
                if (rec.idx <= 3) {
                    rec.flags |= 4;
                }
            } else {
                int k = 0;
                do {
                    char *nm = *(char **)(src->sub + 0x1c + k * 8);
                    if (nm == 0) {
                        k++;
                        continue;
                    }
                    if (NuStrICmp(nm, e) == 0) {
                        rec.idx = (u8)k;
                        rec.flags |= 4;
                        break;
                    }
                    k++;
                } while (k < 4);
            }
            if ((rec.flags & 4) == 0) {
                rec.value = AiParseExpression(e);
                if (g_unk01094110 != 0) {
                    rec.flags |= 8;
                    rec.idx = 0;
                    rec.expr = e;
                }
            }
        }
    } else {
        if (g_unk01094104 == 1) {
            AIDebugUnk006a10c0(name, *(i32 *)(src->sub + 8), *(i32 *)(src->tail + 0x18));
        } else {
            AIDebugUnk006a10a0(name, *(i32 *)(src->sub + 8), *(i32 *)(src->tail + 0x18));
        }
    }
    return FUN_006b2650((AISYS_s *)sys, (AISCRIPTPROCESS_s *)process, (AIPACKET_s *)packet, (AICONDITION_s *)&rec, index);
}

void AIScriptOpenPakFileParse(AISCRIPT_s **script_ref, void *pak, char *filename, char *path, VARIPTR *buffer, VARIPTR *end);

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

// keyword "INCLUDE" in table 0x00ed2628
void xInclude(struct nufpar_s *parser) {
    VARIPTR *tmp_buf = load_buff;
    VARIPTR *tmp_buf_end = load_endbuff;
    AISCRIPT_s *tmp_script = load_aiscript;
    NuFParGetWord(parser);
    NuFParSuspend(parser);
    AIScriptOpenPakFileParse(&load_aiscript, load_pakfile, parser->word_buf, load_path, load_buff, load_endbuff);
    NuFParResume(parser);
    load_buff = tmp_buf;
    load_endbuff = tmp_buf_end;
    load_aiscript = tmp_script;
}

i32 AIScriptSetInterrupt(AISCRIPTPROCESS_s *processor, u8 priority, u8 id, char *state_name, f32 time);

void AIPathCnxSetTemporaryBlock(void *path, char *from, char *to, i32 blocked);

struct UnkCnxView {
    u32 traversal_flags[2];
    u8 pad[8];
    u8 node_indices[2];
};

struct UnkNodeView {
    u8 pad[0x28];
    u8 connection_count;
    u8 pad2[0xb];
    UnkCnxView **connections;
    u8 pad3[0x5c - 0x38];
};

struct UnkPathView {
    u8 pad[0x7c];
    UnkNodeView *nodes;
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

void AIPathCnxSetTemporaryBlock(void *p, char *from_name, char *to_name, i32 blocked) {
    UnkPathView *path = (UnkPathView *)p;
    UnkNodeView *from;
    UnkNodeView *to;
    UnkCnxView *connection;
    i32 to_index;
    i32 index;
    i32 direction;
    if (path == 0 || from_name == 0 || to_name == 0) {
        return;
    }
    from = (UnkNodeView *)AIPathFindNode(0, (AIPATH_s *)path, from_name);
    to = (UnkNodeView *)AIPathFindNode(0, (AIPATH_s *)path, to_name);
    if (from == 0 || to == 0) {
        return;
    }
    to_index = to - path->nodes;
    for (index = 0; index < from->connection_count; index++) {
        if (from->connections[index]->node_indices[0] == to_index) {
            direction = 1;
        } else if (from->connections[index]->node_indices[1] == to_index) {
            direction = 0;
        } else {
            continue;
        }
        connection = from->connections[index];
        if (connection != 0) {
            if (blocked != 0) {
                connection->traversal_flags[direction] |= 0x80000000;
            } else {
                connection->traversal_flags[direction] &= ~0x80000000;
            }
        }
        return;
    }
}

struct AIPATHCNXOBS_s {
    u32 traversal_flags; // 0x00
    u8 pad4[0x16 - 4];
    u8 open; // 0x16
};

struct AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path, char *from_name, char *to_name, i32 *direction);

i32 Action_PathConnectionObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                  i32 first_time, f32 elapsed) {
    char *from = NULL;
    char *to = NULL;
    i32 open = 0;
    if (sys != NULL && first_time != 0) {
        for (i32 i = 0; i < param_count; i++) {
            char *value = NuStrIStr(params[i], "from");
            if (value != NULL) {
                from = value + 5;
            } else if ((value = NuStrIStr(params[i], "to")) != NULL) {
                to = value + 3;
            } else if (NuStrICmp(params[i], "open") == 0) {
                open = 1;
            }
        }
        if (from != NULL && to != NULL) {
            i32 direction;
            AIPATHCNXOBS_s *connection = AIPAthFindPathCnx(sys, NULL, from, to, &direction);
            if (connection != NULL && (connection->traversal_flags & 0x20000000) != 0) {
                connection->open = open;
            }
        }
    }
    return 1;
}

i32 Action_SetInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                        f32 dt) {
    f32 time = 0.0f;
    u8 priority = 0;
    u8 id = 0;
    char *state_name = 0;
    char *value;
    if (is_first_time && processor != 0) {
        for (i32 i = 0; i < param_count; i++) {
            if ((value = NuStrIStr(params[i], "priority")) != 0) {
                priority = (u8)AIParamToFloatEx(packet, processor, value + 9);
            } else if ((value = NuStrIStr(params[i], "id")) != 0) {
                id = (u8)AIParamToFloatEx(packet, processor, value + 3);
            } else if ((value = NuStrIStr(params[i], "state")) != 0) {
                state_name = value + 6;
            } else if ((value = NuStrIStr(params[i], "time")) != 0) {
                time = AIParamToFloatEx(packet, processor, value + 5);
            }
        }
        if (state_name != 0) {
            AIScriptSetInterrupt(processor, priority, id, state_name, time);
        }
    }
    return 1;
}

void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag, void *context, u32 flags);

i32 NuStrCmp(const char *a, const char *b);

i32 Action_ClearInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                          f32 dt) {
    char *state_name = NULL;
    i32 i;
    char *value;

    if (is_first_time) {
        if (processor != NULL) {
            for (i = 0; i < param_count; i++) {
                value = NuStrIStr(params[i], "state");
                if (value != NULL) {
                    state_name = value + 6;
                }
            }
            if (state_name != NULL && processor->interrupt_state != NULL && NuStrCmp(state_name, processor->interrupt_state->name) == 0) {
                processor->interrupt_timer = 0.0f;
                processor->interrupt_priority = 0;
                processor->interrupt_id = 0;
                processor->interrupt_state = NULL;
            }
        }
    }
    return 1;
}

static void AiSysSetStateDebugee(AISCRIPTPROCESS_s *process);

i32 Action_NotifyStateChange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 enabled = 1;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            enabled = 0;
        }
    }
    if (enabled) {
        AiSysSetStateDebugee(process);
    } else {
        AiSysSetStateDebugee(NULL);
    }
    return 1;
}

// 0xb5 bits 0-1: if/else state of the process.
struct AIIfStateB_s {
    u8 state : 2;
};

#define IF_STATE(process) (((AIIfStateB_s *)((u8 *)(process) + 0xb5))->state)

i32 Action_If(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0) {
        IF_STATE(process) = 0;
    } else {
        IF_STATE(process) = 1;
    }
    return 1;
}

i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (IF_STATE(process) == 1) {
        if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0) {
            IF_STATE(process) = 0;
            return 1;
        }
        IF_STATE(process) = 1;
    }
    return 1;
}

i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (IF_STATE(process) == 0) {
        if (ConditionsParseLineRunTime(sys, packet, process, args, 0) != 0) {
            IF_STATE(process) = 0;
        } else {
            IF_STATE(process) = 1;
        }
    }
    return 1;
}

i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (IF_STATE(process) != 0 && IF_STATE(process) != 2) {
        return Action_If(sys, process, packet, args, argc, flags, time);
    }
    IF_STATE(process) = 2;
    return 1;
}

void AISysRegisterDefaultPathCnxTypes(void) {
    AISysRegisterPathCnxType("Permanent Block", "PermBlock", 0x40000000, 0, 0);
    AISysRegisterPathCnxType("Temporary Block", "Block", 0x80000000, 0, 0);
    AISysRegisterPathCnxType("Link Obstacle", "Obstacle", 0x20000000, 0, 1);
}

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);

void FUN_009d2db0(AISYS_s *system, NUVEC *position, AIPATHINFO *info, AIPATH_s *path, i32 checks) {
    AISysGetPathPosEx(system, position, info, path, checks, 0, 0);
}

struct AIPATHNODE_s *AIPathFindNode(AISYS_s *system, struct AIPATH_s *path, char *name);

void AISysGetPathPosEx(AISYS_s *system, NUVEC *position, AIPATHINFO *info, AIPATH_s *path, i32 checks, i32 search_all_paths,
                       f32 *nearest_distance_squared);

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

static void AiSysSetStateDebugee(AISCRIPTPROCESS_s *process) {
    g_unk010964c0 = process;
}
