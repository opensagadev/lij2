// from lb1 gameapi/ai/aisys/AIBugPit.cpp

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nu3d/nuspecial.h"
#include <xmmintrin.h>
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

void xRefScript(struct nufpar_s *parser);

void xConditions(struct nufpar_s *parser);

void *Condition_InLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_LevelNodeRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_PlayerInLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

i32 Action_BlockPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                     f32 elapsed);

i32 Action_PathConnectionMaxLength(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                   i32 first_time, f32 elapsed);

extern i32 Unk_99e278;

extern f32 ai_moveradius;

extern f32 AIPathConnectionMargin;

extern f32 AIMovementInstructionPositiveThreshold;

extern f32 AIMovementInstructionNegativeThreshold;

extern i32 new_retreat;

extern NULISTHDR global_aiscripts;

extern NULISTHDR *g_unk010940e8;

extern NULISTHDR *load_conditionshdr;

extern i32 condition_has_no_goto;

extern i32 ai_onlyusepackfile;

extern i32 g_unk0109657c;

static i16 NuASin(f32 sin);

static f32 NuCosApprox(i32 angle);

static void AIDebugUnk006a10b0(...) {
}

AISTATE *AIStateFind(char *name, AISCRIPT *script);

static void *AIScriptBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
    void *ret = 0;
    if (buf != 0 && buf_end != 0) {
        if (buf->addr + size < buf_end->addr) {
            ret = (void *)((buf->addr + 15) & ~15);
            buf->addr = ((buf->addr + 15) & ~15) + size;
            memset(ret, 0, size);
        } else {
            AIDebugUnk006a10a0();
        }
    } else {
        AIDebugUnk006a10a0();
    }
    return ret;
}

static char *AIScriptCopyString(char *str, VARIPTR *buf, VARIPTR *buf_end) {
    char *dst = 0;
    if (str != 0) {
        u32 len = NuStrLen(str);
        if (len != 0) {
            dst = (char *)AIScriptBufferAlloc(buf, buf_end, len + 1);
            NuStrCpy(dst, str);
        }
    }
    return dst;
}

i32 NuFilePakGetItem(void *pak, char *name);

i32 NuFilePakGetItemInfo(void *pak, i32 item, void **addr, i32 *size);

i32 NuMemFileOpen(void *buf, i32 size, i32 mode);

NUFPAR *NuFParOpen(i32 file);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetLine(NUFPAR *parser);

AISTATE *AIStateFind(char *name, AISCRIPT *script);

i32 AIScriptBuildDerivedScript(AISCRIPT *script_, VARIPTR *buffer, VARIPTR *end_buffer, AISYS_s *sys);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

int NuFileOpen(char *path, int mode);

void NuFParClose(NUFPAR *parser);

void NuFileClose(int file);

struct nuvec_s;

// LB1 packet: saga-pc's AIPACKET with every AIPATHINFO 4 bytes larger, so the
// fields after 0x158 sit +4 and after 0x1cc +8.
#define AIPACKET_NO_ROUTE 0xff

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, float s);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

i32 NuAngSub(i32 a, i32 b);

void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);

f32 AIPathNodeDistanceToPathNode(AIPATH_s *path, i32 start_node, i32 destination_node, i32 route_index, u32 excluded_route_mask);

AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name) {
    if (sys != NULL) {
        for (i32 i = 0; i < sys->locator_count; ++i) {
            if (NuStrICmp(sys->locators[i].name, name) == 0) {
                return &sys->locators[i];
            }
        }
    }
    return NULL;
}

AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name) {
    if (system != NULL) {
        for (i32 index = 0; index < system->locator_set_count; ++index) {
            if (NuStrICmp(system->locator_sets[index].name, name) == 0) {
                return &system->locator_sets[index];
            }
        }
    }
    return NULL;
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

i32 NuAngSub(i32 a, i32 b);

struct AIRoutePathView {
    char pad0[0x14];
    u8 route_count;
};

struct AIRoutePacketView {
    char pad0[0x13a];
    u16 available_routes;
    u8 current_route;
    u8 next_route;
    char pad13e[0x158 - 0x13e];

    struct {
        AIRoutePathView *path;
        AIPATHCNX_s *connection;
    } path_info;
};

f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

void AIPathNodeUpdatePos(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node);

f32 NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta);

void AISysFindRoute(AIRoutePacketView *packet);

void AISysCharacterSetPathCnx(AIPACKET_s *packet, NUVEC *position, AIPATHCNX_s *connection, i32 direction);

f32 AIPathNodeDistanceToPathNode(AIPATH_s *path, i32 start_node, i32 destination_node, i32 route_index, u32 excluded_route_mask);

i32 WithinConnection(void *context, NUVEC *position, AIPATH_s *path, AIPATHCNX_s *connection, i32 reserved_check,
                     AIPATHCNX_s *previous_connection, i32 route_index, i32 reserved_ground, AIPATHINFO *path_info, f32 radius,
                     i32 update_once);

static AIPATHCNX_s *GetNextConnection(const AIPACKET_s *packet, i32 *direction) {
    i32 node_index;
    AIPATHNODE_s *node;
    u32 destination;
    AIPATHCNX_s *connection = NULL;
    i32 connection_index;
    u8 route_index;
    AIPATHROUTE_s *route;
    i32 next_node = 0;
    f32 nearest;
    i32 index;
    f32 first;
    f32 second;
    f32 distance;

    if (packet->goal_path_node == NULL) {
        return NULL;
    }
    if (packet->path_info.connection == NULL) {
        return NULL;
    }
    node_index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
    node = &packet->path_info.path->nodes[node_index];
    destination = packet->goal_path_node - packet->path_info.path->nodes;
    if (destination > 0xff) {
        return NULL;
    }
    connection_index = packet->path_info.path->route_matrix[node_index][destination];
    if (connection_index < node->connection_count) {
        connection = node->connections[connection_index];
        *direction = connection->node_indices[0] != node_index;
    }
    route_index = packet->current_route;
    if (route_index != AIPACKET_NO_ROUTE) {
        if ((((u64)1 << route_index) & node->route_membership_mask) == 0) {
            return NULL;
        }
        if ((((u64)1 << route_index) & node->route_boundary_mask) == 0 ||
            (connection != NULL && (((u64)1 << route_index) & connection->route_mask) != 0)) {
            route = &packet->path_info.path->routes[packet->current_route];
            connection = NULL;
            if ((((u64)1 << packet->current_route) & packet->path_info.path->nodes[destination].route_membership_mask) != 0) {
                connection_index = route->route_nodes[route->node_routes[node_index]][route->node_routes[destination]];
            } else {
                nearest = FLT_MAX;
                for (index = 0; index < route->exit_node_count; ++index) {
                    first = AIPathNodeDistanceToPathNode(packet->path_info.path, node_index, route->exit_nodes[index],
                                                         packet->current_route, 0);
                    second = AIPathNodeDistanceToPathNode(packet->path_info.path, route->exit_nodes[index], destination, AIPACKET_NO_ROUTE,
                                                          (u32)((u64)(1) << packet->current_route));
                    if (first != FLT_MAX && second != FLT_MAX) {
                        distance = first + second;
                    } else {
                        distance = FLT_MAX;
                    }
                    if (distance < nearest) {
                        nearest = distance;
                        next_node = route->exit_nodes[index];
                    }
                }
                if (nearest != FLT_MAX) {
                    connection_index = route->route_nodes[route->node_routes[node_index]][route->node_routes[next_node]];
                } else {
                    return NULL;
                }
            }
            if (connection_index < node->connection_count) {
                connection = node->connections[connection_index];
                *direction = connection->node_indices[0] != node_index;
            }
        }
    }
    return connection;
}

u32 CalculateIntersection(void *system, AIPACKET_s *packet, APIOBJECT_s *object, AIPATHCNX_s *current_connection,
                          AIPATHCNX_s *target_connection);

u32 NuRandInt(void);

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);

void AIPathNodeUpdatePos(AISYS_s *system, AIPATH_s *path, AIPATHNODE_s *node);

void FUN_009d4550(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

static void AIRetreatFromDestinationPath(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

void AISysCharacterSetPathCnx(AIPACKET_s *packet, nuvec_s *position, AIPATHCNX_s *connection, i32 direction);

f32 AIPathNodeDistanceToPathNode(AIPATH_s *path, i32 from, i32 to, i32 route, u32 route_mask);

i32 WithinConnection(void *system, nuvec_s *position, AIPATH_s *path, AIPATHCNX_s *connection, i32 direction, AIPATHCNX_s *exclude,
                     i32 route, i32 object_id, AIPATHINFO *info, f32 margin, i32 flag);

u32 CalculateIntersection(void *system, AIPACKET_s *packet, APIOBJECT_s *object, AIPATHCNX_s *current_connection,
                          AIPATHCNX_s *target_connection);

u32 NuRandInt(void);

static f32 AIPathFabs(f32 f) {
    f32 rv;
    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

static f32 AIPathSafeDivide(f32 numerator, f32 denominator) {
    if (numerator == 0.0f || denominator == 0.0f) {
        return 0.0f;
    }
    return numerator / denominator;
}

struct nuvec_s;

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct AIRouteLink_c1a0 {
    u8 node_index;
    u8 pad1[3];
};

struct AIRouteNode_c1a0 {
    u8 pad0[4];
    u8 position[0x5c - 4];
};

struct AIRoutePath_c1a0 {
    u8 pad0[0x7a];
    u8 special_route_count;
    u8 pad7b;
    AIRouteNode_c1a0 *nodes;
    u8 pad80[0x8c - 0x80];
    AIRouteLink_c1a0 *special_routes;
};

static i32 AIMoveFindNearestSpecialRouteNode(AIRoutePath_c1a0 *path, nuvec_s *destination, i32 *nearest_node, f32 *distance) {
    AIRouteLink_c1a0 *routes = path->special_routes;
    f32 nearest = FLT_MAX;
    i32 node = -1;
    i32 index;
    f32 candidate;

    for (index = 0; index < path->special_route_count; ++index) {
        candidate = NuVecDistSqr((nuvec_s *)&path->nodes[routes[index].node_index].position, destination, 0);
        if (candidate < nearest) {
            nearest = candidate;
            node = routes[index].node_index;
        }
    }
    if (node >= 0) {
        *nearest_node = node;
        *distance = nearest;
        return 1;
    }
    return 0;
}

struct Unk6ac4a0Ptr {
    char pad0[0x10];
    u8 b10;
};

struct Unk6ac4a0Entry {
    char pad0[4];
    i32 i4, i8, ic;
    f32 f10;
    char pad14[0x28 - 0x14];
    u8 count;
    char pad29[0x34 - 0x29];
    Unk6ac4a0Ptr **ptrs;
    char pad38[0x5c - 0x38];
};

struct Unk6ac4a0Ctx {
    char pad0[0x7c];
    Unk6ac4a0Entry *entries;
};

struct Unk6ac4a0 {
    char pad0[0x143];
    u8 b143;
    char pad144[0x158 - 0x144];
    Unk6ac4a0Ctx *ctx;
    char pad15c[0x1b8 - 0x15c];
    i32 i1b8, i1bc, i1c0;
    f32 f1c4, f1c8;
    char pad1cc[4];
    i32 i1d0;
    Unk6ac4a0Ptr *p1d4;
    u8 b1d8;
    char pad1d9[3];
    i32 i1dc;
    f32 f1e0;
    i32 i1e4, i1e8;
    i32 Init();
};

struct nuvec_s;

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk6ac2b0Node {
    char pad0[0x10];
    u8 b10;
    char pad11[0x7a - 0x11];
    u8 b7a;
    char pad7b;
    u8 *p7c;
    char pad80[0x8c - 0x80];
    u8 (*p8c)[4];
};

struct Unk6ac2b0Obj {
    char pad0[0x142];
    u8 b142;
    u8 b143;
    char pad144[0x1f4 - 0x144];
    u32 f1f4;
};

static void AIBugNearestNode(Unk6ac2b0Obj *o, Unk6ac2b0Node *n, nuvec_s *pos) {
    f32 best = 3.402823466e+38f;
    f32 d;
    i32 count = 4;
    if (n->b7a > 0 && (o->f1f4 & 4)) {
        u8(*links)[4] = n->p8c;
        if (o->b143 >= n->b10) {
            o->b143 = 0xff;
        }
        if (o->b142 >= n->b7a) {
            o->b142 = 0;
        }
        if (o->b143 < n->b10) {
            best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
        }
        i32 start = o->b142;
        do {
            if (o->b143 != o->b142) {
                d = NuVecDistSqr((nuvec_s *)(n->p7c + links[o->b142][0] * 0x5c + 4), pos, 0);
                if (d < best) {
                    best = d;
                    o->b143 = links[o->b142][0];
                }
            }
            o->b142++;
            if (o->b142 > n->b7a) {
                o->b142 = 0;
            }
            if (--count <= 0) {
                break;
            }
        } while (o->b142 != start);
    } else {
        if (o->b143 >= n->b10) {
            o->b143 = 0xff;
        }
        if (o->b142 >= n->b10) {
            o->b142 = 0;
        }
        if (o->b143 < n->b10) {
            best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
        }
        do {
            d = NuVecDistSqr((nuvec_s *)(n->p7c + o->b142 * 0x5c + 4), pos, 0);
            if (d < best) {
                best = d;
                o->b143 = o->b142;
            }
            o->b142++;
            if (o->b142 > n->b10) {
                o->b142 = 0;
            }
            count--;
        } while (count > 0);
    }
}

struct Unk6ac700Ctx {
    char pad0[0x10];
    u8 b10;
};

struct Unk6ac700 {
    char pad0[0x143];
    u8 b143;
    char pad144[0x158 - 0x144];
    Unk6ac700Ctx *ctx;
    char pad15c[0x1b8 - 0x15c];
    i32 i1b8;
    char pad1bc[0x1d0 - 0x1bc];
    Unk6ac700Ctx *i1d0;
    i32 i1d4;
    char pad1d8[0x1e8 - 0x1d8];
};

struct BugRouteNode6ac580 {
    char pad0[4];
    nuvec_s position;
    char pad10[4];
    f32 radius_squared;
    char pad18[0x30 - 0x18];
    u8 special_route_index;
    char pad31[0x5c - 0x31];
};

struct BugRouteLink6ac580 {
    u8 path_count;
    char pad1[3];
    i32 **paths;
};

struct BugRouteMap6ac580 {
    char pad0[0xc];
    BugRouteLink6ac580 *links;
};

struct BugRouteCtx6ac580 {
    char pad0[0x21c];
    BugRouteMap6ac580 *map;
};

struct BugRouteGraph6ac580 {
    char pad0[0x7a];
    u8 special_route_count;
    char pad7b[0x7c - 0x7b];
    BugRouteNode6ac580 *nodes;
    char pad80[0x8c - 0x80];

    struct {
        u8 node_index;
        u8 pad1;
        i16 special_route_index;
    } *special_routes;
};

struct BugRoutePair6ac580 {
    char pad0[0x10];
    u8 node_indices[2];
};

struct BugRouteObj6ac580 {
    char pad0[0xd0];

    struct {
        char pad0[0x5c];
        nuvec_s pos;
    } *inner;

    char padd4[0x158 - 0xd4];
    BugRouteGraph6ac580 *graph;
    BugRoutePair6ac580 *pair;
    char pad160[0x1b8 - 0x160];
    char b1b8[0x18];
    i32 *i1d0;
};

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);

static i32 AIMoveChooseExitNodePath(BugRouteCtx6ac580 *system, BugRouteObj6ac580 *packet) {
    BugRouteNode6ac580 *first;
    BugRouteNode6ac580 *second;
    f32 first_distance;
    f32 second_distance;
    BugRouteNode6ac580 *node;
    BugRouteLink6ac580 *route;
    i32 index;
    f32 nearest;
    i32 *selected = 0;
    i32 nearest_node;

    first = &packet->graph->nodes[packet->pair->node_indices[0]];
    second = &packet->graph->nodes[packet->pair->node_indices[1]];
    first_distance = NuVecDistSqr(&packet->inner->pos, &first->position, 0) - first->radius_squared;
    second_distance = NuVecDistSqr(&packet->inner->pos, &second->position, 0) - second->radius_squared;
    node = first_distance < second_distance ? first : second;

    if (node->special_route_index >= packet->graph->special_route_count) {
        return 0;
    }
    route = &system->map->links[packet->graph->special_routes[node->special_route_index].special_route_index];
    for (index = 0; index < route->path_count; ++index) {
        if (route->paths[index] == packet->i1d0) {
            AISysCharacterSetPath((AIPACKET_s *)packet, (AIPATH_s *)packet->i1d0);
            return 1;
        }
    }
    nearest = FLT_MAX;
    for (index = 0; index < route->path_count; ++index) {
        AIMoveFindNearestSpecialRouteNode((AIRoutePath_c1a0 *)route->paths[index], (nuvec_s *)packet->b1b8, &nearest_node, &first_distance);
        if (first_distance < nearest) {
            nearest = first_distance;
            selected = route->paths[index];
        }
    }
    if (selected != 0) {
        AISysCharacterSetPath((AIPACKET_s *)packet, (AIPATH_s *)selected);
        return 1;
    }
    return 0;
}

static i32 FUN_0097dea0(Unk6ac700 *o) {
    if (o->ctx == o->i1d0 && o->i1d4 != 0) {
        return 0;
    }
    AIBugNearestNode((Unk6ac2b0Obj *)o, (Unk6ac2b0Node *)o->ctx, (nuvec_s *)&o->i1b8);
    if (o->b143 < o->ctx->b10 && ((Unk6ac4a0 *)o)->Init()) {
        return 1;
    }
    return -1;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

i32 NuAngSub(i32 a, i32 b);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

static void AIRetreatFromDestinationPath(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks) {
    nuvec_s difference;
    AIPATHCNX_s *connection;
    AIPATH_s *path;
    AIPATHCNX_s *destination_connection;
    f32 distance;
    f32 destination_a;
    f32 destination_b;
    AIPATHNODE_s *node;
    f32 best_distance;
    i32 direction;
    f32 partial_distance;
    f32 partial_distance_2;
    i32 end_node;
    AIPATHNODE_s *node_2;
    i32 start;
    i32 index;
    AIPATHCNX_s *target;
    u8 old_direction;
    i32 angle;
    i32 node_index;
    i32 angle_2;

    connection = packet->path_info.connection;
    if (connection == 0 || packet->fallback_path_info.connection == 0 || packet->path_info.path != packet->fallback_path_info.path) {
        return;
    }
    path = packet->path_info.path;
    destination_connection = packet->fallback_path_info.connection;
    if (connection == destination_connection) {
        AISysCharacterSetPathCnx(packet, &object->position, connection, packet->path_info.distance < packet->fallback_path_info.distance);
    } else {
        best_distance = 0.0f;
        direction = 0;
        distance = packet->path_info.distance;
        if (distance > 1.0f) {
            distance = 1.0f;
        } else if (distance < 0.0f) {
            distance = 0.0f;
        }
        partial_distance = AIPathFabs(distance * connection->distance);
        partial_distance_2 = AIPathFabs((1.0f - distance) * connection->distance);
        destination_a = AIPathFabs(destination_connection->distance * packet->fallback_path_info.distance);
        destination_b = AIPathFabs((1.0f - packet->fallback_path_info.distance) * destination_connection->distance);
        if (packet->current_route != 0xff && (((u64)1 << packet->current_route) & (destination_connection->route_mask)) == 0) {
            node = &path->nodes[destination_connection->node_indices[0]];
            if (((u64)1 << packet->current_route) & (node->route_membership_mask & ~node->route_boundary_mask)) {
                destination_a = FLT_MAX;
            }
            node = &path->nodes[destination_connection->node_indices[1]];
            if (((u64)1 << packet->current_route) & (node->route_membership_mask & ~node->route_boundary_mask)) {
                destination_b = FLT_MAX;
            }
        }

        if ((packet->path_info.connection->traversal_flags[1] & 0x40000000) == 0) {
            distance = AIPathNodeDistanceToPathNode(path, packet->path_info.connection->node_indices[0],
                                                    destination_connection->node_indices[0], packet->current_route, 0) +
                       partial_distance + destination_a;
            if (distance > best_distance) {
                best_distance = distance;
                direction = 1;
            }
            distance = AIPathNodeDistanceToPathNode(packet->path_info.path, packet->path_info.connection->node_indices[0],
                                                    packet->fallback_path_info.connection->node_indices[1], packet->current_route, 0) +
                       partial_distance + destination_b;
            if (distance > best_distance) {
                best_distance = distance;
                direction = 1;
            }
        }
        if ((packet->path_info.connection->traversal_flags[0] & 0x40000000) == 0) {
            distance = AIPathNodeDistanceToPathNode(packet->path_info.path, packet->path_info.connection->node_indices[1],
                                                    packet->fallback_path_info.connection->node_indices[0], packet->current_route, 0) +
                       partial_distance_2 + destination_a;
            if (distance > best_distance) {
                best_distance = distance;
                direction = 0;
            }
            distance = AIPathNodeDistanceToPathNode(packet->path_info.path, packet->path_info.connection->node_indices[1],
                                                    packet->fallback_path_info.connection->node_indices[1], packet->current_route, 0) +
                       partial_distance_2 + destination_b;
            if (distance > best_distance) {
                direction = 0;
            }
        }
        AISysCharacterSetPathCnx(packet, &object->position, packet->path_info.connection, direction);
    }

    end_node = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
    packet->goal_path_node = &path->nodes[end_node];
    if (packet->movement_target != 0) {
        node_index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
        if (packet->movement_target->node_indices[0] != node_index && packet->movement_target->node_indices[1] != node_index) {
            packet->movement_target = 0;
        }
    }
    if (packet->movement_target == 0) {
        node_index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
        node_2 = &packet->path_info.path->nodes[node_index];
        start = NuRandInt() % node_2->connection_count;
        for (index = 0; index < node_2->connection_count; ++index) {
            packet->movement_target = node_2->connections[(index + start) % node_2->connection_count];
            target = packet->movement_target;
            if (target != packet->path_info.connection &&
                (packet->current_route == 0xff || (((u64)1 << packet->current_route) & (target->route_mask)) != 0 ||
                 (((u64)1 << packet->current_route) & (node_2->route_boundary_mask)) != 0)) {
                if (target->node_indices[0] == node_index) {
                    direction = 0;
                } else {
                    direction = 1;
                }
                if (target->traversal_flags[direction] == 0) {
                    break;
                }
            }
            packet->movement_target = 0;
        }
        if (packet->movement_target == 0) {
            old_direction = packet->path_info.direction;
            connection = packet->path_info.connection;
            start = connection->node_indices[old_direction];
            node_2 = &path->nodes[start];
            for (index = 0; index < node_2->connection_count; ++index) {
                packet->movement_target = node_2->connections[index];
                target = packet->movement_target;
                if (target != connection) {
                    if (target->node_indices[0] == start) {
                        direction = 0;
                    } else {
                        direction = 1;
                    }
                    if (target->traversal_flags[direction] == 0) {
                        AISysCharacterSetPathCnx(packet, &object->position, connection, old_direction == 0);
                        connection = packet->path_info.connection;
                        end_node = connection->node_indices[packet->path_info.direction == 0];
                        packet->goal_path_node = &path->nodes[end_node];
                        break;
                    }
                }
                packet->movement_target = 0;
            }
        }
    }
    if (packet->movement_target != 0) {
        if (WithinConnection(system, &packet->terrain_origin, packet->path_info.path, packet->movement_target, checks,
                             packet->path_info.connection, packet->current_route, object->object_id, 0, object->collision_radius, 0) != 0) {
            if (packet->movement_target->node_indices[0] == end_node) {
                AISysCharacterSetPathCnx(packet, &object->position, packet->movement_target, 0);
            } else {
                AISysCharacterSetPathCnx(packet, &object->position, packet->movement_target, 1);
            }
            packet->goal_path_node = &path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
            packet->movement_destination = packet->goal_path_node->position;
            packet->movement_target = 0;
            packet->movement_stopping_distance = 0.0f;
            return;
        }

        packet->movement_destination =
            packet->path_info.path->nodes[packet->movement_target->node_indices[packet->movement_target_direction == 0]].position;
        packet->movement_stopping_distance = 0.0f;
        if (CalculateIntersection(system, packet, object, packet->path_info.connection, packet->movement_target) == 0) {
            return;
        }
        if ((packet->flags & 0x40) != 0) {
            NuVecSub(&difference, &packet->left_diversion, &object->position);
            angle = NuAtan2D(difference.x, difference.z);
            NuVecSub(&difference, &packet->movement_destination, &object->position);
            angle_2 = NuAtan2D(difference.x, difference.z);
            if (NuAngSub(angle_2, angle) < 0) {
                packet->movement_destination = packet->left_diversion;
                return;
            }
        }
        if ((packet->flags & 0x20) != 0) {
            NuVecSub(&difference, &packet->right_diversion, &object->position);
            angle = NuAtan2D(difference.x, difference.z);
            NuVecSub(&difference, &packet->movement_destination, &object->position);
            angle_2 = NuAtan2D(difference.x, difference.z);
            if (NuAngSub(angle_2, angle) > 0) {
                packet->movement_destination = packet->right_diversion;
            }
        }
    } else {
        packet->movement_destination = packet->goal_path_node->position;
        packet->movement_stopping_distance = 0.0f;
    }
}

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

static AIPATHCNX_s *GetNextConnection(const AIPACKET_s *packet, i32 *direction);

extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern "C++" unsigned int NuRandInt(void);

// `inline`: FUN_009d5af0 only matches if VC8 does not rely on the registers
// this one leaves alone.
inline int AIBugPitGrid48::IndexOf(int ix, int iz) {
    if (clamp) {
        int cx;
        int cz;
        if (ix < 0) {
            cx = 0;
        } else if (ix > width - 1) {
            cx = width - 1;
        } else {
            cx = ix;
        }
        if (iz < 0) {
            cz = 0;
        } else if (iz > height - 1) {
            cz = height - 1;
        } else {
            cz = iz;
        }
        return width * cz + cx;
    }
    if (ix >= 0 && ix < width && iz >= 0 && iz < height) {
        return width * iz + ix;
    }
    return cellCount - 1;
}

struct Unk006b24a0Grid : AIBugPitGridBase {
    void CellAt(f32 x, f32 z, int *ix, int *iz);
};

struct Unk006b2550Grid : AIBugPitGridBase {
    void CellOf(int index, int *ix, int *iz);
};

i32 FUN_009ce600(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);

i32 NuFParGetLine(struct nufpar_s *parser);

i32 FUN_009ce600(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

void xConditions(struct nufpar_s *parser);

struct LAPNode {
    char pad0[0xc];
    short f0c;
    char pad0e[0x32];
    u32 flags;
};

struct LAPSys {
    char pad0[0x2b0];
    char scripts[1];
};

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

i32 NuMemFileOpen(void *buf, i32 size, i32 mode);

i32 NuFilePakGetItem(void *pak, char *name);

i32 NuFilePakGetItemInfo(void *pak, i32 item, void **addr, i32 *size);

static char *AIScriptLoadPakFile(void *pak, char *path, void *a1, void *a2, void *a3);

i32 AIScriptBuildDerivedScript(AISCRIPT_s *script, variptr_u *buffer, variptr_u *end, AISYS_s *sys);

struct XRefScript {
    char pad0[8];
    char *name;
    char pad0c[4];
    char *return_state_name;
    char pad14[4];
    u32 flags;
    char conditions[8];
};

void xRefScript(struct nufpar_s *parser) {
    XRefScript *reference;
    VARIPTR saved_buffer;
    i32 done;

    if (g_unk010940e8 == 0) {
        return;
    }
    saved_buffer = *load_buff;
    reference = (XRefScript *)AIScriptBufferAlloc(load_buff, load_endbuff, 0x24);
    if (reference == 0) {
        return;
    }
    memset(reference, 0, 0x24);
    done = 0;
    while (!done && NuFParGetLine(parser) != 0) {
        while (!done && NuFParGetWord(parser) != 0) {
            char *cursor;
            if (NuStrICmp(parser->word_buf, "}") == 0) {
                done = 1;
            } else if ((cursor = NuStrIStr(parser->word_buf, "Script")) != 0) {
                cursor += 7;
                reference->name = AIScriptCopyString(cursor, load_buff, load_endbuff);
            } else if ((cursor = NuStrIStr(parser->word_buf, "ReturnState")) != 0) {
                cursor += 12;
                reference->return_state_name = AIScriptCopyString(cursor, load_buff, load_endbuff);
            } else if (NuStrICmp(parser->word_buf, "CONDITIONS") == 0) {
                load_conditionshdr = (NULISTHDR *)reference->conditions;
                condition_has_no_goto = 1;
                xConditions(parser);
                load_conditionshdr = 0;
                condition_has_no_goto = 0;
            } else if (NuStrIStr(parser->word_buf, "Source") != 0) {
                if (NuStrIStr(parser->word_buf, "Global") != 0) {
                    reference->flags |= 1;
                } else if (NuStrIStr(parser->word_buf, "Level") != 0) {
                    reference->flags |= 2;
                }
            }
        }
    }
    if (reference->name != 0) {
        if ((reference->flags & 3) == 0) {
            reference->flags |= 3;
        }
        NuListAppend(g_unk010940e8, (NULISTLNK *)reference);
    } else {
        AIDebugUnk006a10b0();
        *load_buff = saved_buffer;
    }
}

struct BPInner {
    char pad0[0x20];
    char *name;
    void *state;
};

static char *AIScriptLoadPakFile(void *pak, char *path, void *a1, void *a2, void *a3) {
    char *script = 0;
    load_path = path;
    load_pakfile = pak;
    AIScriptOpenPakFileParse((AISCRIPT_s **)&script, pak, (char *)a1, path, (VARIPTR *)a2, (VARIPTR *)a3);
    load_path = 0;
    load_pakfile = 0;
    if (script != 0) {
        NULISTLNK *outer = NuListGetHead((NULISTHDR *)(script + 0x14));
        while (outer != 0) {
            char *o = (char *)outer;
            BPInner *in = (BPInner *)NuListGetHead((NULISTHDR *)(o + 8));
            while (in != 0) {
                in->state = (AISTATE *)AIStateFind(in->name, (AISCRIPT_s *)script);
                if (in->name != 0 && in->state == 0) {
                    if (g_unk01094104 == 1) {
                        AIDebugUnk006a10b0(in->name, *(void **)(script + 8), *(void **)(o + 0x18));
                    } else {
                        AIDebugUnk006a10a0(in->name, *(void **)(script + 8), *(void **)(o + 0x18));
                    }
                }
                in = (BPInner *)NuListGetNext((NULISTHDR *)(o + 8), (NULISTLNK *)in);
            }
            NULISTLNK *other = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
            while (other != 0) {
                if (NuStrICmp(*(char **)(o + 0x18), *(char **)((char *)other + 0x18)) == 0) {
                    if (g_unk01094104 == 1) {
                        AIDebugUnk006a10b0(*(void **)(o + 0x18), *(void **)(script + 8));
                    } else {
                        AIDebugUnk006a10a0(*(void **)(o + 0x18), *(void **)(script + 8));
                    }
                }
                other = NuListGetNext((NULISTHDR *)(script + 0x14), other);
            }
            outer = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
        }
    }
    return script;
}

void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buffer, VARIPTR *end_buffer, AISYS_s *sys_) {
    LAPSys *sys = (LAPSys *)sys_;
    char *scripts;
    NUFPAR *parser;
    i32 file;
    void *memfile;
    i32 memfile_size;
    i32 item_index;
    i32 file_count;
    i32 i;
    i32 done;
    char filepath[0x80];
    char script_files[0x80][0x18];
    LAPNode *script;

    file_count = 0;
    scripts = (sys != NULL) ? sys->scripts : (char *)&global_aiscripts;
    file = 0;
    if (pak != NULL) {
        item_index = NuFilePakGetItem(pak, "script.txt");
        if (item_index != 0) {
            NuFilePakGetItemInfo(pak, item_index, &memfile, &memfile_size);
            file = NuMemFileOpen(memfile, memfile_size, 0);
            if (file == 0) {
                AIDebugUnk006a10c0();
            }
        } else if (g_unk01094104 == 1) {
            AIDebugUnk006a10c0();
        } else {
            AIDebugUnk006a10a0();
        }
        if (file == 0 && ai_onlyusepackfile == 1) {
            if (g_unk01094104 == 1) {
                AIDebugUnk006a10b0();
            } else {
                AIDebugUnk006a10a0();
            }
        }
    }

    if (file == 0) {
        sprintf(filepath, "%s\\script.txt", path);
        file = NuFileOpen(filepath, 0);
    }

    if (file != 0) {
        parser = NuFParOpen(file);
        if (parser != NULL) {
            while (NuFParGetLine(parser) != 0) {
                NuFParGetWord(parser);
                if (NuStrLen(parser->word_buf) > 15u) {
                    AIDebugUnk006a10a0(parser->word_buf);
                }
                NuStrCpy(script_files[file_count], parser->word_buf);
                NuStrCat(script_files[file_count], ".scp");
                file_count++;
            }
            NuFParClose(parser);
        }
        NuFileClose(file);
    }

    for (i = 0; i < file_count; i++) {
        script = (LAPNode *)AIScriptLoadPakFile(pak, path, script_files[i], buffer, end_buffer);
        if (script != NULL) {
            NuListAppend((NULISTHDR *)scripts, (NULISTLNK *)script);
            script->f0c = 0;
            if (sys != NULL) {
                script->flags |= 1u;
            }
        }
    }

    if (sys != NULL) {
        done = 0;
        while (!done) {
            done = 1;
            script = (LAPNode *)NuListGetHead((NULISTHDR *)sys->scripts);
            while (script != NULL) {
                if (AIScriptBuildDerivedScript((AISCRIPT *)script, buffer, end_buffer, (AISYS_s *)sys) == 0) {
                    done = 0;
                }
                script = (LAPNode *)NuListGetNext((NULISTHDR *)sys->scripts, (NULISTLNK *)script);
            }
        }
    }
}

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);

void FUN_009cf8a0(void *list, void *packet, void *proc);

static void FUN_009cf8a0(NULISTHDR *conditions, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICONDITION *condition, i32 stack_index) {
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

static AICONDITION *FUN_009cf920(i32 stack_index, AISYS_s *system, NULISTHDR *conditions, AIPACKET_s *packet,
                                 AISCRIPTPROCESS_s *processor) {
    AICONDITION *condition;

    if (processor != NULL && conditions != NULL) {
        for (condition = (AICONDITION *)NuListGetHead(conditions); condition != NULL;
             condition = (AICONDITION *)NuListGetNext(conditions, &condition->list_node)) {
            if (condition->definition != NULL && FUN_009ce600((AISYS_s *)system, (AISCRIPTPROCESS_s *)processor, (AIPACKET_s *)packet,
                                                              (AICONDITION_s *)condition, stack_index) != 0) {
                if ((condition->flags & 1) == 0) {
                    FUN_009cf8a0(conditions, packet, processor, condition, stack_index);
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
        FUN_009cf8a0(conditions, packet, processor, condition, stack_index);
        processor->param_stack[stack_index].is_first_time_state = 0;
    }
    return NULL;
}

struct AIPathSysInit_s {
    u8 path_count; // 0x00
    u8 pad1[8 - 1];
    void *active_path; // 0x08
};

void *Condition_InLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    // 0x21c: the path system.
    AIPathSysInit_s *path_sys;
    if (sys != NULL && (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x224)) != NULL && path_sys->path_count != 0) {
        return AIPathFindNode(sys, (AIPATH_s *)path_sys->active_path, arg);
    }
    return NULL;
}

void *Condition_PlayerInLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    // 0x21c: the path system.
    AIPathSysInit_s *path_sys;
    if (sys != NULL && (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x224)) != NULL && path_sys->path_count != 0) {
        return AIPathFindNode(sys, (AIPATH_s *)path_sys->active_path, arg);
    }
    return NULL;
}

void *Condition_LevelNodeRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    // 0x21c: the path system.
    AIPathSysInit_s *path_sys;
    if (sys != NULL && (path_sys = *(AIPathSysInit_s **)((u8 *)sys + 0x224)) != NULL && path_sys->path_count != 0) {
        return AIPathFindNode(sys, (AIPATH_s *)path_sys->active_path, arg);
    }
    return NULL;
}

// AISYS_s +0x21c
struct AIBLOCKPATHSYS_s {
    u8 path_count; // 0x00
    u8 pad1[8 - 1];
    void *active_path; // 0x08
};

#define BP_PATHSYS(sys) (*(AIBLOCKPATHSYS_s **)((u8 *)(sys) + 0x224))

i32 Action_BlockPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                     f32 elapsed) {
    char *from = NULL;
    char *to = NULL;
    i32 blocked = 1;
    i32 both_ways = 0;
    if (sys != NULL && BP_PATHSYS(sys) != NULL && BP_PATHSYS(sys)->path_count != 0 && first_time != 0) {
        for (i32 index = 0; index < param_count; ++index) {
            char *value = NuStrIStr(params[index], "from");
            if (value != NULL) {
                from = value + 5;
                continue;
            }
            value = NuStrIStr(params[index], "to");
            if (value != NULL) {
                to = value + 3;
            } else if (NuStrICmp(params[index], "bothways") == 0) {
                both_ways = 1;
            } else if (NuStrICmp(params[index], "FALSE") == 0) {
                blocked = 0;
            }
        }
        if (from != NULL && to != NULL) {
            AIPathCnxSetTemporaryBlock(BP_PATHSYS(sys)->active_path, from, to, blocked);
            if (both_ways) {
                AIPathCnxSetTemporaryBlock(BP_PATHSYS(sys)->active_path, to, from, blocked);
            }
        }
    }
    return 1;
}

// active path +0x7c: nodes, radius at +0x10
#define BPPATH_RADIUS0(sys) (*(f32 *)(*(u8 **)((u8 *)BP_PATHSYS(sys)->active_path + 0x7c) + 0x10))

// AIPATHCNX_s: lengths
struct AIPATHCNXLEN_s {
    u32 traversal_flags[2]; // 0x00
    u8 pad8[0x1c - 8];
    f32 horizontal_distance;     // 0x1c
    f32 max_horizontal_distance; // 0x20
};

i32 Action_PathConnectionMaxLength(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                   i32 first_time, f32 elapsed) {
    f32 length = 0.0f;
    char *to = NULL;
    char *from = NULL;
    if (sys != NULL && first_time != 0) {
        for (i32 i = 0; i < param_count; i++) {
            char *value = NuStrIStr(params[i], "from");
            if (value != NULL) {
                from = value + 5;
            } else if ((value = NuStrIStr(params[i], "to")) != NULL) {
                to = value + 3;
            } else if ((value = NuStrIStr(params[i], "length")) != NULL) {
                length = AIParamToFloatEx(packet, processor, value + 7);
            }
        }
        if (from != NULL && to != NULL) {
            i32 direction;
            AIPATHCNXLEN_s *connection =
                (AIPATHCNXLEN_s *)AIPAthFindPathCnx(sys, (AIPATH_s *)(BP_PATHSYS(sys)->active_path), from, to, &direction);
            if (connection != NULL) {
                connection->max_horizontal_distance = length;
                if (length == 0.0f) {
                    connection->traversal_flags[0] &= ~0x08000000;
                    connection->traversal_flags[1] &= ~0x08000000;
                } else if (connection->horizontal_distance > length + BPPATH_RADIUS0(sys) + BPPATH_RADIUS0(sys)) {
                    connection->traversal_flags[0] |= 0x08000000;
                    connection->traversal_flags[1] |= 0x08000000;
                } else {
                    connection->traversal_flags[0] &= ~0x08000000;
                    connection->traversal_flags[1] &= ~0x08000000;
                }
            }
        }
    }
    return 1;
}

void AIMoveToDestination(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

void AIPathNodeUpdatePos(AISYS_s *, AIPATH_s *, AIPATHNODE_s *);

static u32 CharacterTestPathCnx(AIPACKET_s *packet, AISYS_s *system, APIOBJECT_s *object, AIPATHCNX_s *connection, i32 direction,
                                f32 *nearest_distance) {
    AIPATH_s *path;
    u32 flags;
    AIPATHCNX_s *current;
    AIPATHNODE_s *shared;
    AIPATHNODE_s *first;
    AIPATHNODE_s *second;
    f32 first_radius;
    i32 narrow;
    f32 second_radius;
    NUVEC delta;
    NUVEC local;
    NUVEC radial;
    f32 height_distance;
    f32 distance;
    f32 clearance;
    i32 node_index;
    i32 angle;
    NUVEC wall;
    f32 length;
    f32 denominator;
    f32 numerator;
    f32 fraction;
    f32 height;
    f32 minimum;
    f32 maximum;

    path = packet->path_info.path;
    if (connection->last_search_checksum == path->search_checksum) {
        return 0;
    }
    if (path->nodes == NULL) {
        return 0;
    }
    connection->last_search_checksum = path->search_checksum;
    if (*(void **)((u8 *)object + 0x54) != NULL) {
        if ((connection->traversal_flags[0] | connection->traversal_flags[1]) != 0) {
            flags = connection->traversal_flags[0] | connection->traversal_flags[1];
            if (direction == -1) {
                if ((*(u32 *)((u8 *)packet + 0x1fc) & flags) == 0 || (flags & (0x08000000 | 0x10000000 | 0x80000000)) != 0) {
                    return 0;
                }
            } else {
                flags = connection->traversal_flags[direction];
                if (flags != 0 &&
                    ((*(u32 *)((u8 *)packet + 0x1fc) & flags) == 0 || (flags & (0x08000000 | 0x10000000 | 0x80000000)) != 0)) {
                    return 0;
                }
            }
        }
    }
    if (!object->player_controlled && packet->current_route != 0xff &&
        ((u64)connection->route_mask & ((u64)1 << packet->current_route)) == 0) {
        current = packet->path_info.connection;
        if (current == NULL || current == connection) {
            return 0;
        }
        shared = NULL;
        if (current->node_indices[0] == connection->node_indices[0]) {
            shared = &path->nodes[current->node_indices[0]];
        } else if (current->node_indices[0] == connection->node_indices[1]) {
            shared = &path->nodes[current->node_indices[0]];
        } else if (current->node_indices[1] == connection->node_indices[0]) {
            shared = &path->nodes[current->node_indices[1]];
        } else if (current->node_indices[1] == connection->node_indices[1]) {
            shared = &path->nodes[current->node_indices[1]];
        }
        if (shared == NULL || ((u64)shared->route_boundary_mask & ((u64)1 << packet->current_route)) == 0) {
            return 0;
        }
    }
    if (direction == -1) {
        direction = 0;
    }
    first = &path->nodes[connection->node_indices[0]];
    second = &path->nodes[connection->node_indices[1]];
    narrow = 0;
    if (first->radius > AIPathConnectionMargin + object->collision_radius) {
        first_radius = first->radius - object->collision_radius;
    } else {
        first_radius = first->radius;
        narrow = 1;
    }
    if (second->radius > AIPathConnectionMargin + object->collision_radius) {
        second_radius = second->radius - object->collision_radius;
    } else {
        second_radius = second->radius;
        narrow = 1;
    }
    if (first->has_special != 0 &&
        (path->updated_node_bits[connection->node_indices[0] / 8] & (1 << (connection->node_indices[0] % 8))) == 0) {
        AIPathNodeUpdatePos(system, path, first);
    }
    if (second->has_special != 0 &&
        (path->updated_node_bits[connection->node_indices[1] / 8] & (1 << (connection->node_indices[1] % 8))) == 0) {
        AIPathNodeUpdatePos(system, path, second);
    }

    delta.x = object->position.x - first->position.x;
    delta.z = object->position.z - first->position.z;

    NuVecRotateY(&local, &delta, -connection->rotation);

    if (connection->horizontal_distance < AIPathFabs(second_radius - first_radius)) {
        if (second_radius > first_radius) {
            first_radius = second_radius;
            first = second;
        }
        height_distance = AIPathFabs(first->position.y - packet->terrain_origin.y);
        distance = NuVecXZDist(&object->position, &first->position, &radial);

        if (packet->terrain_origin.y < first->min_height || packet->terrain_origin.y > first->max_height) {
            clearance = distance - first_radius;
            clearance = height_distance > clearance ? height_distance : clearance;
        } else if (distance <= first_radius) {
            packet->path_info.narrow_path = narrow;
            packet->path_info.on_path = 1;
            AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
            packet->path_info.distance = local.z / connection->horizontal_distance;
            packet->path_info.width = local.x;
            packet->last_path_position = object->position;
            node_index = first - path->nodes;
            path->inside_node_bits[node_index / 8] |= 1 << (node_index % 8);
            packet->inside_path_node = node_index;
            if (NuVecXZDistSqr(&object->position, &second->position, &radial) <= second_radius * second_radius) {
                node_index = second - path->nodes;
                path->inside_node_bits[node_index / 8] |= 1 << (node_index % 8);
                packet->inside_path_node = node_index;
            }
            return 1;
        } else {
            clearance = distance - first_radius;
        }
        if (clearance < *nearest_distance) {
            *nearest_distance = clearance;
            AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
            packet->path_info.distance = local.z / connection->horizontal_distance;
            packet->path_info.width = local.x;
            if (distance <= first_radius) {
                packet->last_path_position.x = object->position.x;
                packet->last_path_position.z = object->position.z;
            } else {
                packet->last_path_position.x = radial.x * first_radius / distance;
                packet->last_path_position.x += first->position.x;
                packet->last_path_position.z = radial.z * first_radius / distance;
                packet->last_path_position.z += first->position.z;
            }
            packet->last_path_position.y = first->position.y;
            packet->inside_path_node = -1;
        }
        return 0;
    }

    angle = NuASin((second_radius - first_radius) / connection->horizontal_distance);
    wall = local;
    if (wall.x < 0.0f) {
        wall.x = -wall.x;
    }
    NuVecRotateY(&wall, &wall, -angle);
    length = NuCosApprox(angle) * connection->horizontal_distance;
    if (wall.z < 0.0f) {
        height_distance = AIPathFabs(first->position.y - packet->terrain_origin.y);
        distance = NuVecXZDist(&object->position, &first->position, &radial);

        if (packet->terrain_origin.y < first->min_height || packet->terrain_origin.y > first->max_height) {
            clearance = distance - first_radius;
            clearance = height_distance > clearance ? height_distance : clearance;
        } else if (distance <= first_radius) {
            packet->path_info.narrow_path = narrow;
            packet->path_info.on_path = 1;
            AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
            packet->path_info.distance = local.z / connection->horizontal_distance;
            packet->path_info.width = local.x;
            packet->last_path_position = object->position;
            path->inside_node_bits[connection->node_indices[0] / 8] |= 1 << (connection->node_indices[0] % 8);
            packet->inside_path_node = connection->node_indices[0];
            return 1;
        } else {
            clearance = distance - first_radius;
        }
        if (clearance < *nearest_distance) {
            *nearest_distance = clearance;
            AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
            packet->path_info.distance = local.z / connection->horizontal_distance;
            packet->path_info.width = local.x;
            if (distance <= first_radius) {
                packet->last_path_position.x = object->position.x;
                packet->last_path_position.z = object->position.z;
            } else {
                packet->last_path_position.x = radial.x * first_radius / distance;
                packet->last_path_position.x += first->position.x;
                packet->last_path_position.z = radial.z * first_radius / distance;
                packet->last_path_position.z += first->position.z;
            }
            packet->last_path_position.y = first->position.y;
            packet->inside_path_node = -1;
        }
        if (!(wall.z > length)) {
            return 0;
        }
    }
    if (wall.z > length) {
        height_distance = AIPathFabs(second->position.y - packet->terrain_origin.y);
        distance = NuVecXZDist(&object->position, &second->position, &radial);

        if (packet->terrain_origin.y < second->min_height || packet->terrain_origin.y > second->max_height) {
            clearance = distance - second_radius;
            clearance = height_distance > clearance ? height_distance : clearance;
        } else if (distance <= second_radius) {
            packet->path_info.narrow_path = narrow;
            packet->path_info.on_path = 1;
            AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
            packet->path_info.distance = local.z / connection->horizontal_distance;
            packet->path_info.width = local.x;
            packet->last_path_position = object->position;
            path->inside_node_bits[connection->node_indices[1] / 8] |= 1 << (connection->node_indices[1] % 8);
            packet->inside_path_node = connection->node_indices[1];
            return 1;
        } else {
            clearance = distance - second_radius;
        }
        if (clearance < *nearest_distance) {
            *nearest_distance = clearance;
            AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
            packet->path_info.distance = local.z / connection->horizontal_distance;
            packet->path_info.width = local.x;
            if (distance <= second_radius) {
                packet->last_path_position.x = object->position.x;
                packet->last_path_position.z = object->position.z;
            } else {
                packet->last_path_position.x = radial.x * second_radius / distance;
                packet->last_path_position.x += second->position.x;
                packet->last_path_position.z = radial.z * second_radius / distance;
                packet->last_path_position.z += second->position.z;
            }
            packet->last_path_position.y = second->position.y;
            packet->inside_path_node = -1;
        }
        return 0;
    }
    if (first_radius > local.z) {
        height = first->position.y;
        minimum = first->min_height;
        maximum = first->max_height;
        if (local.z > connection->horizontal_distance - second_radius) {
            minimum = second->min_height < minimum ? second->min_height : minimum;
            maximum = second->max_height > maximum ? second->max_height : maximum;
        }
    } else if (local.z > connection->horizontal_distance - second_radius) {
        height = second->position.y;
        minimum = second->min_height;
        maximum = second->max_height;
    } else {
        denominator = connection->horizontal_distance - (first_radius + second_radius);
        numerator = local.z - first_radius;
        fraction = AIPathSafeDivide(numerator, denominator);
        height = second->position.y * fraction + first->position.y * (1.0f - fraction);
        minimum = second->min_height * fraction + first->min_height * (1.0f - fraction);
        maximum = second->max_height * fraction + first->max_height * (1.0f - fraction);
    }
    height_distance = AIPathFabs(height - packet->terrain_origin.y);

    if (height_distance > 0.0f && (packet->terrain_origin.y < minimum || packet->terrain_origin.y > maximum)) {
        clearance = wall.x - first_radius;
        clearance = height_distance > clearance ? height_distance : clearance;
    } else if (first_radius > wall.x) {
        packet->path_info.narrow_path = narrow;
        packet->path_info.on_path = 1;
        AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        packet->last_path_position = object->position;
        packet->inside_path_node = -1;
        if (first_radius > local.z) {
            if (NuVecXZDistSqr(&object->position, &first->position, &radial) <= first_radius * first_radius) {
                path->inside_node_bits[connection->node_indices[0] / 8] |= 1 << (connection->node_indices[0] % 8);
                packet->inside_path_node = connection->node_indices[0];
            }
        } else if (local.z > length - second_radius) {
            if (NuVecXZDistSqr(&object->position, &second->position, &radial) <= second_radius * second_radius) {
                path->inside_node_bits[connection->node_indices[1] / 8] |= 1 << (connection->node_indices[1] % 8);
                packet->inside_path_node = connection->node_indices[1];
            }
        }
        return 1;
    } else {
        clearance = wall.x - first_radius;
    }
    if (clearance < *nearest_distance) {
        *nearest_distance = clearance;
        AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
        packet->path_info.distance = local.z / connection->horizontal_distance;
        packet->path_info.width = local.x;
        if (wall.x < first_radius) {
            packet->last_path_position.x = object->position.x;
            packet->last_path_position.z = object->position.z;
        } else {
            wall.x = first_radius;
            NuVecRotateY(&wall, &wall, angle);
            if (local.x < 0.0f) {
                wall.x = -wall.x;
            }
            NuVecRotateY(&wall, &wall, connection->rotation);
            packet->last_path_position.x = wall.x + first->position.x;
            packet->last_path_position.z = first->position.z + wall.z;
        }
        packet->last_path_position.y = first->position.y;
        packet->inside_path_node = -1;
    }
    return 0;
}

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);

void FUN_006b7360(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

// from lb1 gameapi/ai/aisys/AIBugPit.cpp
struct AIPATHCNX_s;
struct AIPATH_s;
struct GameObject_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

typedef struct AIPATHINFO_sLb1 {
    AIPATH_s *path;          // 0x0
    AIPATHCNX_s *connection; // 0x4
    u8 direction;            // 0x8
    u8 path_index;           // 0x9
    u8 pad0a[0x2];
    u16 next_check; // 0xc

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

    f32 distance; // 0x10
    f32 width;    // 0x14
    u8 pad18[0x4];
} AIPATHINFOLb1;

struct Unk_AIPacketObjLb1;
typedef Unk_AIPacketObjLb1 APIOBJECT_sLb1;
struct AIPACKET_sLb1;

struct Unk_AIPacketObjLb1 {
    u8 pad00[0x10];
    f32 collision_radius; // 0x10
    u8 pad14[0x38];

    union {
        u32 flags; // 0x1fc, bit 0: in use

        struct {
            u32 : 7;
            u32 player_controlled : 1; // 0x80
        };
    };

    u8 pad50[0x42];
    nuvec_sLb1 position; // 0x92
    u8 pad9e[0x1ee6];
    // size 0x270
    GameObject_s *obj;
};

struct AIROW_sLb1 {
    // size 0x38
    AIPATHINFOLb1 path_info;
    nuvec_sLb1 position; // 0x1c
    i32 rotation;        // 0x28
    u8 pad2c[0x5];
    u8 is_alive; // 0x31
    u8 pad32[0x2];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    };
};

struct AIGROUP_sLb1 {
    // size 0x144
    APIOBJECT_sLb1 *leader;
    u8 pad04[0x2];
    u8 row_count; // 0x6
    u8 pad07;
    u8 count_across; // 0x8
    u8 pad09[0x47];

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    };

    AIROW_sLb1 rows[4]; // 0x54
    f32 radius;         // 0x134
    f32 x_spacing;      // 0x138
    u8 pad13c[0x8];
};

struct AIPACKET_sLb1 {
    u8 pad00[0xd0];
    APIOBJECT_sLb1 *owner; // 0xd0
    u8 padd4[0x50];
    i16 inside_path_node; // 0x124
    u8 pad126[0x13];
    u8 path_update_flag; // 0x139
    u8 pad13a[0x2];
    u8 current_route; // 0x13c
    u8 next_route;    // 0x13d
    u8 pad13e[0x6];
    AIGROUP_sLb1 *groupLb1; // 0x144
    u8 pad148;
    u8 group_column; // 0x149
    u8 group_row;    // 0x14a
    u8 pad14b;
    nuvec_sLb1 terrain_origin;     // 0x14c
    AIPATHINFOLb1 path_info;       // 0x158
    nuvec_sLb1 last_path_position; // 0x174
    u8 pad180[0x8];
    void *path_target; // 0x188
    u8 pad18c[0x3c];
    f32 movement_parameter; // 0x1c8
    u8 pad1cc[0x20];
    nuvec_sLb1 *movement_look_target; // 0x1ec
    u8 pad1f0[0x14];

    union {
        u32 flags; // 0x1f0

        struct {
            u32 movement_mode : 3; // bits 0-2, AIMoveInstruction
            u32 : 6;
            u32 circle_clockwise : 1; // bit 9, Action_CircleLocator
            u32 : 1;
            u32 opponent_is_a_threat : 1; // bit 11
            u32 : 3;
            u32 antinode_clockwise : 1; // bit 15
        };
    };

    u32 navigation_flags; // 0x208
    u8 pad20c[0xa4];
};

extern "C" void AIMoveInstruction(AIPACKET_sLb1 *packet, nuvec_sLb1 *destination, f32 stopping_distance, AIPATHINFOLb1 *path_info, i32 mode,
                                  f32 movement_parameter);

int RowMoveWander(struct AIGROUP_s *, struct AIROW_s *, struct AIROW_s *, struct Unk_AIPacketObj *);
typedef i32 (*RowMoveWander_fn)(AIGROUP_sLb1 *groupLb1, AIROW_sLb1 *rowLb1, AIROW_sLb1 *previousLb1, APIOBJECT_sLb1 *leader);
int RowMoveTowards(struct AIGROUP_s *, struct AIROW_s *, struct AIROW_s *, struct Unk_AIPacketObj *);
typedef i32 (*RowMoveTowards_fn)(AIGROUP_sLb1 *groupLb1, AIROW_sLb1 *rowLb1, AIROW_sLb1 *previousLb1, APIOBJECT_sLb1 *leader);

typedef i32 (*AIROWMOVEFNLb1)(AIGROUP_sLb1 *groupLb1, AIROW_sLb1 *rowLb1, AIROW_sLb1 *previousLb1, APIOBJECT_sLb1 *leader);

void AIFormationFollow(AIPACKET_sLb1 *packet);
static void FormationMove(AIGROUP_sLb1 *groupLb1, AIROWMOVEFNLb1 move);

extern "C" void AIMoveInstruction(AIPACKET_sLb1 *packet, nuvec_sLb1 *destination, f32 stopping_distance, AIPATHINFOLb1 *path_info, i32 mode,
                                  f32 movement_parameter) {
    AIGROUP_sLb1 *groupLb1 = packet->groupLb1;
    if (groupLb1 != NULL && groupLb1->is_in_formation) {
        switch (mode) {
            case 1:
                if (groupLb1->leader == packet->owner) {
                    FormationMove(groupLb1, ((RowMoveTowards_fn)RowMoveTowards));
                }
                AIFormationFollow(packet);
                return;
            case 4:
                if (groupLb1->leader == packet->owner) {
                    FormationMove(groupLb1, ((RowMoveWander_fn)RowMoveWander));
                }
                AIFormationFollow(packet);
                return;
            case 5:
                mode = 1;
                break;
        }
    }
    if (destination != NULL) {
        *(nuvec_sLb1 *)((u8 *)packet + 0x1c4) = *destination;
    }
    if (path_info != NULL) {
        *(AIPATHINFOLb1 *)((u8 *)packet + 0x1e0) = *path_info;
    }
    *(f32 *)((u8 *)packet + 0x1d8) = stopping_distance;
    packet->movement_mode = mode;
    *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

static void FormationMove(AIGROUP_sLb1 *groupLb1, AIROWMOVEFNLb1 move) {
    AIROW_sLb1 *previousLb1 = NULL;
    i32 turning = 0;
    if (move != NULL && groupLb1->is_in_formation) {
        if (groupLb1->is_reversed) {
            for (i32 i = groupLb1->row_count - 1; i >= 0; --i) {
                AIROW_sLb1 *rowLb1 = &groupLb1->rows[i];
                if (rowLb1->is_alive) {
                    if (move(groupLb1, rowLb1, previousLb1, groupLb1->leader) != 0) {
                        break;
                    }
                    if (rowLb1->is_turning) {
                        turning = 1;
                    }
                    previousLb1 = rowLb1;
                }
            }
        } else {
            for (i32 i = 0; i < groupLb1->row_count; ++i) {
                AIROW_sLb1 *rowLb1 = &groupLb1->rows[i];
                if (rowLb1->is_alive) {
                    if (move(groupLb1, rowLb1, previousLb1, groupLb1->leader) != 0) {
                        break;
                    }
                    if (rowLb1->is_turning) {
                        turning = 1;
                    }
                    previousLb1 = rowLb1;
                }
            }
        }
    }
    groupLb1->is_row_turning = turning;
}

void AIMoveToDestination(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks) {
    if (Unk_99e278 > 1) {
        FUN_006b7360(system, packet, object, checks);
    } else {
        AIPATHCNX_s *previous;
        i32 direction;
        nuvec_s saved_destination;
        f32 saved_stopping_distance;
        f32 saved_parameter;
        AIPATHINFO saved_path_info;
        AIPATH_s *path;
        i32 diverted;
        AIPATHCNX_s *connection;
        AIPATHCNX_s *destination_connection;
        nuvec_s difference;
        f32 distance_squared;
        AIPATHCNX_s *target;
        AIPATHCNX_s *current;
        i32 goal_index;
        f32 endpoint_distances[2];
        f32 best_distance;
        u32 attempted_routes;
        f32 destination_a;
        f32 destination_b;
        AIPATHNODE_s *node;
        f32 candidate;
        AIPATHCNX_s *next;
        i32 flags;
        u32 next_flags;
        AIPATHNODE_s *shared;
        nuvec_s target_2;
        nuvec_s delta;
        i32 use_left;
        i32 angle;
        i32 angle_2;
        nuvec_s *position;

        direction = 0;
        attempted_routes = 0;
        saved_destination = packet->fallback_destination;
        saved_stopping_distance = packet->fallback_stopping_distance;
        saved_parameter = packet->movement_parameter;
        saved_path_info = packet->fallback_path_info;
        path = packet->path_info.path;
        diverted = FUN_0097dea0((Unk6ac700 *)packet);
        if (diverted < 0) {
            position = &packet->owner->position;
            packet->movement_destination = *position;
            packet->movement_stopping_distance = 0.0f;
            return;
        }
        path = packet->path_info.path;
        connection = packet->path_info.connection;
        destination_connection = packet->fallback_path_info.connection;

        distance_squared = NuVecDistSqr(&packet->fallback_destination, &object->position, &difference);
        if ((object->supporting_platform_id == -1 ||
             (path->nodes[connection->node_indices[0]].has_special != 0 && path->nodes[connection->node_indices[1]].has_special != 0)) &&
            packet->movement_parameter != 0.0f && difference.y < AIMovementInstructionPositiveThreshold &&
            difference.y > AIMovementInstructionNegativeThreshold &&
            distance_squared < packet->movement_parameter * packet->movement_parameter) {
            if (diverted == 0) {
                position = &object->position;
                packet->movement_destination = *position;
                packet->movement_stopping_distance = 0.0f;
                return;
            }
            if ((packet->navigation_flags & 4) != 0) {
                packet->fallback_destination = saved_destination;
                packet->fallback_stopping_distance = saved_stopping_distance;
                packet->movement_parameter = saved_parameter;
                packet->fallback_path_info = saved_path_info;
                AIMoveChooseExitNodePath((BugRouteCtx6ac580 *)system, (BugRouteObj6ac580 *)packet);
                FUN_0097dea0((Unk6ac700 *)packet);
                path = packet->path_info.path;
                connection = packet->path_info.connection;
                destination_connection = packet->fallback_path_info.connection;
            }
        }
        if (path == NULL || connection == NULL || destination_connection == NULL) {
            position = &packet->owner->position;
            packet->movement_destination = *position;
            packet->movement_stopping_distance = 0.0f;
            return;
        }
        if (packet->path_info.connection != packet->fallback_path_info.connection) {
            if (WithinConnection(system, &packet->terrain_origin, packet->path_info.path, packet->fallback_path_info.connection, checks,
                                 packet->path_info.connection, packet->current_route, object->object_id, NULL, object->collision_radius,
                                 0) != 0) {
                target = packet->fallback_path_info.connection;
                current = packet->path_info.connection;
                direction = target->node_indices[0] != current->node_indices[0] && target->node_indices[0] != current->node_indices[1];
                AISysCharacterSetPathCnx(packet, &object->position, target, direction);
            }
            if (packet->path_info.connection != packet->fallback_path_info.connection) {
                best_distance = FLT_MAX;
                direction = packet->path_info.direction;
                goal_index = destination_connection->node_indices[0];
                candidate = packet->path_info.distance;
                if (candidate > 1.0f) {
                    candidate = 1.0f;
                } else if (candidate < 0.0f) {
                    candidate = 0.0f;
                }
                endpoint_distances[0] = AIPathFabs(candidate * connection->distance);
                endpoint_distances[1] = AIPathFabs((1.0f - candidate) * connection->distance);
                destination_a = AIPathFabs(packet->fallback_path_info.distance * destination_connection->distance);
                destination_b = AIPathFabs((1.0f - packet->fallback_path_info.distance) * destination_connection->distance);
                if (packet->current_route != 0xff) {
                    packet->flags |= 0x100000;
                }
                for (;;) {
                    if (packet->current_route != 0xff && (((u64)1 << packet->current_route) & (destination_connection->route_mask)) == 0) {
                        node = &path->nodes[destination_connection->node_indices[0]];
                        if ((((u64)1 << packet->current_route) & (node->route_membership_mask & ~node->route_boundary_mask)) != 0) {
                            destination_a = FLT_MAX;
                        }
                        node = &path->nodes[destination_connection->node_indices[1]];
                        if ((((u64)1 << packet->current_route) & (node->route_membership_mask & ~node->route_boundary_mask)) != 0) {
                            destination_b = FLT_MAX;
                        }
                    }
                    if ((connection->traversal_flags[packet->path_info.direction] & 0x40000000) == 0) {
                        if (destination_a != FLT_MAX && endpoint_distances[packet->path_info.direction == 0] != FLT_MAX) {
                            candidate = AIPathNodeDistanceToPathNode(packet->path_info.path,
                                                                     connection->node_indices[packet->path_info.direction == 0],
                                                                     destination_connection->node_indices[0], packet->current_route, 0);
                            if (candidate != FLT_MAX) {
                                candidate += endpoint_distances[packet->path_info.direction == 0] + destination_a;
                            }
                        } else {
                            candidate = FLT_MAX;
                        }
                        if (candidate < best_distance) {
                            best_distance = candidate;
                            goal_index = destination_connection->node_indices[0];
                            direction = packet->path_info.direction;
                            packet->flags &= ~0x100000;
                        }
                        if (destination_b != FLT_MAX && endpoint_distances[packet->path_info.direction == 0] != FLT_MAX) {
                            candidate = AIPathNodeDistanceToPathNode(packet->path_info.path,
                                                                     connection->node_indices[packet->path_info.direction == 0],
                                                                     destination_connection->node_indices[1], packet->current_route, 0);
                            if (candidate != FLT_MAX) {
                                candidate += endpoint_distances[packet->path_info.direction == 0] + destination_b;
                            }
                        } else {
                            candidate = FLT_MAX;
                        }
                        if (candidate < best_distance) {
                            best_distance = candidate;
                            goal_index = destination_connection->node_indices[1];
                            direction = packet->path_info.direction;
                            packet->flags &= ~0x100000;
                        }
                    }
                    if ((connection->traversal_flags[0 == packet->path_info.direction] & 0x40000000) == 0) {
                        if (destination_a != FLT_MAX && endpoint_distances[packet->path_info.direction] != FLT_MAX) {
                            candidate =
                                AIPathNodeDistanceToPathNode(packet->path_info.path, connection->node_indices[packet->path_info.direction],
                                                             destination_connection->node_indices[0], packet->current_route, 0);
                            if (candidate != FLT_MAX) {
                                candidate += destination_a + endpoint_distances[packet->path_info.direction];
                            }
                        } else {
                            candidate = FLT_MAX;
                        }
                        if (candidate < best_distance) {
                            best_distance = candidate;
                            goal_index = destination_connection->node_indices[0];
                            direction = packet->path_info.direction == 0;
                            packet->flags &= ~0x100000;
                        }
                        if (destination_b != FLT_MAX && endpoint_distances[packet->path_info.direction] != FLT_MAX) {
                            candidate =
                                AIPathNodeDistanceToPathNode(packet->path_info.path, connection->node_indices[packet->path_info.direction],
                                                             destination_connection->node_indices[1], packet->current_route, 0);
                            if (candidate != FLT_MAX) {
                                candidate = candidate + (destination_b + endpoint_distances[packet->path_info.direction]);
                            }
                        } else {
                            candidate = FLT_MAX;
                        }
                        if (candidate < best_distance) {
                            best_distance = candidate;
                            goal_index = destination_connection->node_indices[1];
                            direction = packet->path_info.direction == 0;
                            packet->flags &= ~0x100000;
                        }
                    }
                    if ((packet->flags & 0x100000) == 0) {
                        break;
                    }
                    if (packet->current_route != 0xff) {
                        attempted_routes |= 1u << packet->current_route;
                    }
                    AISysFindRoute((AIRoutePacketView *)packet);
                    if ((attempted_routes & (1u << packet->current_route)) != 0) {
                        return;
                    }
                    destination_a = AIPathFabs(packet->fallback_path_info.distance * destination_connection->distance);
                    destination_b = AIPathFabs((1.0f - packet->fallback_path_info.distance) * destination_connection->distance);
                }
                packet->goal_path_node = &path->nodes[goal_index];
                AISysCharacterSetPathCnx(packet, &object->position, connection, direction);
                previous = NULL;
                next = GetNextConnection(packet, &direction);
                if (next != NULL) {
                    do {
                        if (next == previous ||
                            WithinConnection(system, &packet->terrain_origin, packet->path_info.path, next, checks,
                                             packet->path_info.connection, packet->current_route, object->object_id, NULL,
                                             object->collision_radius, 0) == 0 ||
                            connection == destination_connection) {
                            break;
                        }
                        connection = next;
                        previous = next;
                        AISysCharacterSetPathCnx(packet, &object->position, next, direction);
                        if (packet->path_info.connection != next || packet->path_info.direction != direction) {
                            break;
                        }
                        next = GetNextConnection(packet, &direction);
                    } while (next != NULL);
                } else {
                    // The signed flags are widened to 64 bits (cdq) for this test.
                    flags = (destination_connection->traversal_flags[0] | destination_connection->traversal_flags[1]) & ~0x20000000;
                    if (((u64)flags & 0xd8000000) == 0 && (flags == 0 || (packet->capabilities & flags) != 0) &&
                        WithinConnection(system, &packet->terrain_origin, packet->path_info.path, destination_connection, checks,
                                         packet->path_info.connection, packet->current_route, object->object_id, NULL,
                                         object->collision_radius, 0) != 0) {
                        AISysCharacterSetPathCnx(packet, &object->position, destination_connection, 0);
                    }
                }
            }
        }
        if (g_unk0109657c != 0) {
            if (connection != destination_connection) {
                packet->flags |= 0x20000000;
            }
            if (((i32(*)(AIPACKET_s *, APIOBJECT_s *, i32))g_unk0109657c)(packet, object, checks) != 0) {
                packet->flags |= 0x80000;
                packet->flags |= 0x40000000;
                return;
            }
        }
        connection = packet->path_info.connection;
        flags = connection->traversal_flags[packet->path_info.direction];
        if ((flags & 0xd8000000) != 0) {
            packet->movement_destination = path->nodes[connection->node_indices[packet->path_info.direction]].position;
            packet->flags |= 0x400000;
            packet->movement_stopping_distance = 0.0f;
            packet->frame_state = connection->traversal_flags[packet->path_info.direction];
            return;
        }
        if (connection == destination_connection &&
            (packet->current_route == 0xff || (((u64)1 << packet->current_route) & (destination_connection->route_mask)) != 0)) {
            if (!packet->path_info.on_path || packet->movement_parameter == 0.0f) {
                packet->movement_stopping_distance = packet->fallback_stopping_distance;
                packet->movement_destination = packet->fallback_destination;
                return;
            }
            if (distance_squared < packet->movement_parameter * packet->movement_parameter) {
                if (diverted == 0) {
                    position = &object->position;
                    packet->movement_destination = *position;
                    packet->movement_stopping_distance = 0.0f;
                    return;
                }
                if ((packet->navigation_flags & 4) != 0) {
                    packet->fallback_destination = saved_destination;
                    packet->fallback_stopping_distance = saved_stopping_distance;
                    packet->movement_parameter = saved_parameter;
                    packet->fallback_path_info = saved_path_info;
                    AIMoveChooseExitNodePath((BugRouteCtx6ac580 *)system, (BugRouteObj6ac580 *)packet);
                    FUN_0097dea0((Unk6ac700 *)packet);
                }
            }
            distance_squared = NuFsqrt(distance_squared);
            NuVecScale(&difference, &difference, packet->movement_parameter / distance_squared);
            packet->movement_destination.x = packet->fallback_destination.x - difference.x;
            packet->movement_destination.y = packet->fallback_destination.y;
            packet->movement_destination.z = packet->fallback_destination.z - difference.z;
            if (packet->movement_parameter > packet->fallback_stopping_distance) {
                packet->movement_stopping_distance = 0.0f;
            } else {
                packet->movement_stopping_distance = packet->fallback_stopping_distance;
            }
            return;
        }
        shared = NULL;
        if (connection->node_indices[0] == destination_connection->node_indices[0]) {
            shared = &path->nodes[connection->node_indices[0]];
            direction = 0;
        } else if (connection->node_indices[0] == destination_connection->node_indices[1]) {
            shared = &path->nodes[connection->node_indices[0]];
            direction = 1;
        } else if (connection->node_indices[1] == destination_connection->node_indices[0]) {
            shared = &path->nodes[connection->node_indices[1]];
            direction = 0;
        } else if (connection->node_indices[1] == destination_connection->node_indices[1]) {
            shared = &path->nodes[connection->node_indices[1]];
            direction = 1;
        }

        if (shared != NULL &&
            (packet->current_route == 0xff || (((u64)1 << packet->current_route) & (destination_connection->route_mask)) != 0 ||
             (((u64)1 << packet->current_route) & (shared->route_boundary_mask)) != 0)) {
            next = destination_connection;
        } else {
            next = GetNextConnection(packet, &direction);
        }
        if (next != NULL) {
            next_flags = next->traversal_flags[direction];
            if ((next_flags & ~(u64)0x20000000) != 0) {
                if ((next_flags & 0xd8000000) != 0) {
                    packet->movement_destination = object->position;
                    packet->flags |= 0x400000;
                    packet->movement_stopping_distance = 0.0f;
                    packet->frame_state = next->traversal_flags[direction];
                    return;
                }
                if ((packet->capabilities & next_flags) == 0) {
                    packet->flags |= 0x00600000u;
                    packet->frame_state = next->traversal_flags[direction];
                    next = NULL;
                } else {
                    packet->navigation_flags |= 1;
                }
            }
            if (next != NULL) {
                if (next == destination_connection) {
                    target_2 = packet->fallback_destination;
                } else {
                    target_2 = path->nodes[next->node_indices[direction]].position;
                    packet->flags |= 0x80000;
                }
                if (WithinConnection(system, &target_2, packet->path_info.path, connection, checks, packet->path_info.connection,
                                     packet->current_route, object->object_id, NULL, object->collision_radius, 0) != 0) {
                    packet->movement_destination = target_2;
                    packet->movement_stopping_distance = 0.0f;
                    return;
                }
                if (CalculateIntersection(system, packet, object, connection, next) != 0) {
                    use_left = 0;

                    if ((packet->flags & 0x40) != 0) {
                        NuVecSub(&delta, &packet->left_diversion, &object->position);
                        angle = NuAtan2D(delta.x, delta.z);
                        NuVecSub(&delta, &target_2, &object->position);
                        angle_2 = NuAtan2D(delta.x, delta.z);
                        if (NuAngSub(angle_2, angle) < 0) {
                            target_2 = packet->left_diversion;
                            packet->flags |= 0x80000;
                            use_left = 1;
                        }
                    }
                    if (!use_left && (packet->flags & 0x20) != 0) {
                        NuVecSub(&delta, &packet->right_diversion, &object->position);
                        angle = NuAtan2D(delta.x, delta.z);
                        NuVecSub(&delta, &target_2, &object->position);
                        angle_2 = NuAtan2D(delta.x, delta.z);
                        if (NuAngSub(angle_2, angle) > 0) {
                            target_2 = packet->right_diversion;
                            packet->flags |= 0x80000;
                        }
                    }
                } else {
                    target_2 = path->nodes[next->node_indices[direction]].position;
                }
                packet->movement_stopping_distance = 0.0f;
                packet->movement_destination = target_2;
                return;
            }
        }
        packet->movement_destination = path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]].position;
        packet->movement_stopping_distance = 0.0f;

        if (NuVecDistSqr(&packet->movement_destination, &object->position, &delta) < 1.0f) {
            packet->movement_destination = object->position;
        }
        packet->flags |= 0x400000;
    }
}

void FUN_009d4500(void *a, char *self, int c, int d) {
    int f1b8 = *(int *)(self + 0x1c4);
    int f1bc = *(int *)(self + 0x1c8);
    int f1c0 = *(int *)(self + 0x1cc);
    int *temp3;
    AIMoveToDestination((AISYS_s *)a, (AIPACKET_s *)self, (APIOBJECT_s *)c, d);
    *(int *)(self + 0x1c4) = f1b8;
    temp3 = (int *)(self + 0x1c8);
    *temp3 = f1bc;
    *(int *)(self + 0x1cc) = f1c0;
}

void FUN_009d4730(AISYS_s *a, AIPACKET_s *self, APIOBJECT_s *tgt, i32 d);

void FUN_009d4550(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks) {
    nuvec_s difference;
    f32 distance;
    nuvec_s position;
    nuvec_s path_position;
    AIPATHINFO path_info;

    distance = NuVecXZDist(&object->position, &packet->fallback_destination, &difference);
    if (distance == 0.0f) {
        difference.x = packet->movement_parameter;
        difference.y = 0.0f;
        difference.z = 0.0f;
    } else {
        NuVecScale(&difference, &difference, packet->movement_parameter / distance);
    }
    NuVecAdd(&packet->movement_destination, &packet->fallback_destination, &difference);
    packet->movement_stopping_distance = 0.0f;
    distance = NuVecXZDist(&packet->movement_destination, &object->position, &difference);
    if (distance > ai_moveradius) {
        NuVecScale(&difference, &difference, ai_moveradius / distance);
        NuVecAdd(&packet->movement_destination, &object->position, &difference);
    }

    path_info = packet->path_info;
    position = object->position;
    path_position = packet->last_path_position;
    object->position = packet->movement_destination;
    AISysGetCharacterPathPos(system, (GameObject_s *)object, packet, 0, 1);
    packet->movement_destination = packet->last_path_position;
    packet->path_info = path_info;
    object->position = position;
    packet->last_path_position = path_position;
}

void FUN_009d4730(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks) {
    nuvec_s difference;
    f32 distance;

    if (new_retreat != 0) {
        FUN_009d4550(system, packet, object, checks);
        return;
    }
    if ((packet->path_info.flags & 1) != 0) {
        distance = NuVecXZDist(&object->position, &packet->fallback_destination, &difference);
        if (distance == 0.0f) {
            difference.x = packet->movement_parameter;
            difference.y = 0.0f;
            difference.z = 0.0f;
        } else {
            NuVecScale(&difference, &difference, packet->movement_parameter / distance);
        }
        NuVecAdd(&packet->movement_destination, &object->position, &difference);
        packet->movement_stopping_distance = 0.0f;
    } else {
        AIRetreatFromDestinationPath(system, packet, object, checks);
    }
}

struct BugPitCallee : AIBugPitGrid48 {
    void FUN_006b8ed0(int a, float b, float c);
};

static __forceinline float BugPitDistSqr(float x, float y, float z) {
    return x * x + y * y + z * z;
}

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct AIRoutePacketView;

void AISysFindRoute(AIRoutePacketView *packet);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

NULISTLNK *FUN_009808a0(char *self, const char *name, int unused);

void FUN_009d48d0(char *self, const char *name, f32 value, int item) {
    NULISTLNK *n = FUN_009808a0(self, name, item);
    if (n != 0) {
        *(f32 *)((char *)n + 0x2c) = value;
    }
}

f32 FUN_009d4900(char *self, const char *name, int item) {
    NULISTLNK *n = FUN_009808a0(self, name, item);
    if (n != 0) {
        return *(f32 *)((char *)n + 0x2c);
    }
    return 0.0f;
}
