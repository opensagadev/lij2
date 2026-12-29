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

typedef struct AIACTIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    u8 pad8;       // 0x8
    u8 registered; // 0x9
    u16 id;        // 0xa
} AIACTIONENTRY;

typedef struct AICONDITIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    void *init_fn; // 0x8
} AICONDITIONENTRY;

struct AISCRIPTCONST_s {
    char name[0x20]; // 0x00
    f32 default_val; // 0x20
};

typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

void xConditionMacro(struct nufpar_s *parser);

void xActionMacro(struct nufpar_s *parser);

void xActions(struct nufpar_s *parser);

void xConditions(struct nufpar_s *parser);

extern i32 g_unk00ad99dcb4;
extern AICONDITIONENTRY ai_builtin_conditions[52];
extern AIACTIONENTRY ai_builtin_actions[61];
extern AISCRIPTCONST_s aiscript_const[8];
extern AISCRIPT *load_aiscript;
extern AISTATE *g_unk00ad44fc;
extern AICONDITIONENTRY *ai_script_conditions;
extern AIACTIONENTRY *g_unk010940e4;
extern NULISTHDR *load_conditionshdr;
extern NULISTHDR *load_actionshdr;
extern i32 condition_has_no_goto;
extern i32 aiscript_const_curr;
extern i32 g_unk01094104;
extern i32 g_unk01094110;
extern f32 g_unk00ad4538;
// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);

// Lone `ret`s in the shipped build (debug reports compiled out; bodies in
// unk_0069e110.cpp). Static and empty: calls vanish until one passes a pointer
// (xConst), then stay.
static void AIDebugUnk006a10a0(...) {
}

static void AIDebugUnk006a10b0(...) {
}

static void AIDebugUnk006a10c0(...) {
}

static void *FUN_006a17f0(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
    void *ret = NULL;
    if (buf != NULL && buf_end != NULL) {
        if (buf->addr + size < buf_end->addr) {
            ret = (void *)((buf->addr + 15) & ~15u);
            buf->addr = ((buf->addr + 15) & ~15u) + size;
            memset(ret, 0, size);
        }
    }
    return ret;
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

static AIACTIONENTRY *AIActionFind(char *name) {
    AIACTIONENTRY *a;

    a = g_unk010940e4;
    if (a != NULL) {
        char *n;
        while ((n = a->name) != NULL) {
            if (NuStrICmp(name, n) == 0) {
                return a;
            }
            a++;
        }
    }
    for (a = ai_builtin_actions; a->name != NULL; a++) {
        if (NuStrICmp(name, a->name) == 0) {
            return a;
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

i32 NuFParGetWord(NUFPAR *parser);

extern VARIPTR *load_buff;
extern VARIPTR *load_endbuff;
typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);

typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);

f32 AiParseExpression(char *expr);

struct Unk6a1c90Parser {
    u8 pad0[0x90c];
    i32 f90c;
    char *word_buf;
};

struct Unk6a1c90Cond {
    char pad0[0xe];
    u16 flags;
    char pad10[0x10];
    char *arg;
};

struct Unk6a1c90Script {
    char pad0[8];
    i32 f8;
};

void Unk_006a10a0(...);

void Unk_006a10b0(...);

static void FUN_006a1c90(Unk6a1c90Cond *cond, Unk6a1c90Parser *parser) {
    NuFParGetWord((NUFPAR *)parser);
    if (NuStrICmp(parser->word_buf, "goto") == 0) {
        cond->flags &= ~2;
        NuFParGetWord((NUFPAR *)parser);
        cond->arg = AIScriptCopyString(parser->word_buf, load_buff, load_endbuff);
        NuFParGetWord((NUFPAR *)parser);
        if (NuStrICmp(parser->word_buf, "KeepBlockedMessages") == 0) {
            cond->flags |= 2;
        }
    } else if (NuStrICmp(parser->word_buf, "and") == 0) {
        cond->flags |= 1;
    } else if (condition_has_no_goto == 0) {
        if (g_unk01094104 == 1) {
            Unk_006a10b0(((Unk6a1c90Script *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?", parser->f90c);
        } else {
            Unk_006a10a0(((Unk6a1c90Script *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?", parser->f90c);
        }
    }
}

struct AIParseCondition {
    NULISTLNK list_node;
    f32 value;                    // 0x08
    u8 comparison;                // 0x0c
    i8 param_index;               // 0x0d
    u16 flags;                    // 0x0e
    char *expression;             // 0x10
    char *argument;               // 0x14
    i32 initialized_argument;     // 0x18
    AICONDITIONENTRY *definition; // 0x1c
    u8 pad20[8];
    void *parameter_condition; // 0x28
};

static void FUN_006a1d90(NUFPAR *parser_, i32 *complex_idx) {
    Unk6a1c90Parser *parser = (Unk6a1c90Parser *)parser_;
    AICONDITIONENTRY *definition;
    AIParseCondition *cond;
    char *param;
    i32 i;

    NuFParGetWord(parser_);

    definition = AIConditionFind(parser->word_buf);
    if (definition != NULL) {
        cond = (AIParseCondition *)AIScriptBufferAlloc(load_buff, load_endbuff, sizeof(AIParseCondition));
        if (cond == NULL) {
            return;
        }

        memset(cond, 0, sizeof(AIParseCondition));

        NuListAppend(load_conditionshdr, &cond->list_node);

        cond->definition = definition;

        NuFParGetWord(parser_);

        if (NuStrICmp(parser->word_buf, "=") == 0 || NuStrICmp(parser->word_buf, "==") == 0) {
            cond->comparison = 0;
        } else if (NuStrICmp(parser->word_buf, "<") == 0) {
            cond->comparison = 1;
        } else if (NuStrICmp(parser->word_buf, ">") == 0) {
            cond->comparison = 2;
        } else if (NuStrICmp(parser->word_buf, "<=") == 0) {
            cond->comparison = 3;
        } else if (NuStrICmp(parser->word_buf, ">=") == 0) {
            cond->comparison = 4;
        } else if (NuStrICmp(parser->word_buf, "!=") == 0) {
            cond->comparison = 5;
        } else {
            cond->argument = AIScriptCopyString(parser->word_buf, load_buff, load_endbuff);

            NuFParGetWord(parser_);

            if (NuStrICmp(parser->word_buf, "=") == 0 || NuStrICmp(parser->word_buf, "==") == 0) {
                cond->comparison = 0;
            } else if (NuStrICmp(parser->word_buf, "<") == 0) {
                cond->comparison = 1;
            } else if (NuStrICmp(parser->word_buf, ">") == 0) {
                cond->comparison = 2;
            } else if (NuStrICmp(parser->word_buf, "<=") == 0) {
                cond->comparison = 3;
            } else if (NuStrICmp(parser->word_buf, ">=") == 0) {
                cond->comparison = 4;
            } else if (NuStrICmp(parser->word_buf, "!=") == 0) {
                cond->comparison = 5;
            }
        }

        NuFParGetWord(parser_);

        if (cond->parameter_condition == NULL) {
            param = NuStrIStr(parser->word_buf, "param");
            if (param != NULL) {
                cond->param_index = NuAToI(param);

                if (cond->param_index >= 0 && cond->param_index < 4) {
                    cond->flags |= 4;
                }
            } else {
                for (i = 0; i < 4; i++) {
                    char *param_name = load_aiscript->params[i].name;

                    if (param_name != NULL && NuStrICmp(param_name, parser->word_buf) == 0) {
                        cond->param_index = i;
                        cond->flags |= 4;
                        break;
                    }
                }
            }

            if (!(cond->flags & 4)) {
                for (i = 0; i < aiscript_const_curr; i++) {
                    char *const_name = aiscript_const[i].name;

                    if (const_name != NULL && NuStrICmp(const_name, parser->word_buf) == 0) {
                        cond->value = aiscript_const[i].default_val;
                        break;
                    }
                }

                if (i == aiscript_const_curr) {
                    cond->value = AiParseExpression(parser->word_buf);

                    if (g_unk01094110 != 0) {
                        cond->flags |= 8;
                        VARIPTR *buf = load_buff;
                        cond->param_index = (*complex_idx)++;
                        cond->expression = AIScriptCopyString(parser->word_buf, buf, load_endbuff);
                    }
                }
            }
        }

        FUN_006a1c90((Unk6a1c90Cond *)cond, parser);
    } else if (g_unk01094104 == 1) {
        AIDebugUnk006a10c0(parser->word_buf, load_aiscript->name, g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?");
    } else {
        AIDebugUnk006a10a0(parser->word_buf, load_aiscript->name, g_unk00ad44fc ? g_unk00ad44fc->name : (char *)"?");
    }
}

i32 NuFParGetLine(NUFPAR *parser);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
i32 NuFParGetLine(NUFPAR *parser);

static void AIScriptCopyConditions(NULISTHDR *src, NULISTHDR *dst, VARIPTR *buf, VARIPTR *buf_end) {
    AICONDITION *src_cond;
    src_cond = (AICONDITION *)NuListGetHead(src);
    while (src_cond != 0) {
        AICONDITION *dst_cond = (AICONDITION *)AIScriptBufferAlloc(buf, buf_end, sizeof(AICONDITION));
        if (dst_cond != 0) {
            memset(dst_cond, 0, sizeof(AICONDITION));
            NuMemCpy((unsigned char *)dst_cond, (unsigned char *)src_cond, sizeof(AICONDITION));
            memset(&dst_cond->list_node, 0, sizeof(NULISTLNK));
            dst_cond->arg = AIScriptCopyString(src_cond->arg, buf, buf_end);
            dst_cond->next_state_name = AIScriptCopyString(src_cond->next_state_name, buf, buf_end);
            NuListAppend(dst, &dst_cond->list_node);
        }
        src_cond = (AICONDITION *)NuListGetNext(src, &src_cond->list_node);
    }
}

struct AIActionCopyView {
    NULISTLNK list_node;
    char **params;    // 0x08
    i32 param_count;  // 0x0c
    void *definition; // 0x10
};

static void FUN_00975a90(NULISTHDR *src, NULISTHDR *dst, VARIPTR *buf, VARIPTR *buf_end) {
    AIActionCopyView *src_action;
    i32 i;

    src_action = (AIActionCopyView *)NuListGetHead(src);
    while (src_action != NULL) {
        AIActionCopyView *dst_action;

        dst_action = (AIActionCopyView *)AIScriptBufferAlloc(buf, buf_end, sizeof(AIActionCopyView));
        if (dst_action != NULL) {
            dst_action->params = (char **)AIScriptBufferAlloc(buf, buf_end, src_action->param_count * sizeof(char *));
            dst_action->param_count = src_action->param_count;

            for (i = 0; i < dst_action->param_count; i++) {
                dst_action->params[i] = AIScriptCopyString(src_action->params[i], buf, buf_end);
            }

            dst_action->definition = src_action->definition;

            NuListAppend(dst, &dst_action->list_node);
        }

        src_action = (AIActionCopyView *)NuListGetNext(src, &src_action->list_node);
    }
}

void Unk_006a10b0(...);

typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);

f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS *processor, char *param);

void Unk_006a10a0(...); // empty; called here with the message buffer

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
extern "C" i32 AiSysIsCurrentPlatform(char *name);

struct AICONDITIONDEF {
    char pad0[4];
    f32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, i32,
                   i32); // 0x04
};

i32 FUN_009ce600(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index) {
    f32 comparison_value;
    f32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, i32, i32);
    AICONDITION *pc;

    eval_fn = ((AICONDITIONDEF *)condition->definition)->eval_fn;
    if (eval_fn != NULL) {
        g_unk00ad4538 = eval_fn(system, processor, packet, condition->argument, condition->initialized_argument);
    }
    pc = condition->parameter_condition;
    if (pc != NULL && pc->definition != NULL) {
        eval_fn = ((AICONDITIONDEF *)pc->definition)->eval_fn;
        if (eval_fn != NULL) {
            comparison_value = eval_fn(system, processor, packet, condition->argument, condition->initialized_argument);
        } else {
            comparison_value = g_unk00ad4538;
        }
    } else if ((condition->flags & 16) != 0) {
        if (processor->param_stack[stack_index].is_first_time_state != 0) {
            processor->param_stack[stack_index].complex_params[condition->param_index] =
                AIParamToFloatEx(packet, processor, condition->complex_expression);
        }
        comparison_value = processor->param_stack[stack_index].complex_params[condition->param_index];
    } else if ((condition->flags & 8) != 1) {
        comparison_value = processor->params[condition->param_index];
    } else {
        comparison_value = condition->param_value;
    }
    switch (condition->comparison) {
        case 0:
            if (NuFabs(g_unk00ad4538 - comparison_value) <= 1e-05f) {
                return 1;
            }
            break;
        case 1:
            if (g_unk00ad4538 < comparison_value) {
                return 1;
            }
            break;
        case 2:
            if (g_unk00ad4538 > comparison_value) {
                return 1;
            }
            break;
        case 3:
            if (g_unk00ad4538 <= comparison_value + (f64)0.00001f) {
                return 1;
            }
            break;
        case 8:
            if (g_unk00ad4538 >= comparison_value - (f64)0.00001f) {
                return 1;
            }
            break;
        case 5:
            if (NuFabs(g_unk00ad4538 - comparison_value) > 1e-05f) {
                return 1;
            }
            break;
    }
    return 0;
}

struct AISYS_s;
i32 NuFParGetWord(struct nufpar_s *parser);

struct XCondNode {
    char pad0[8];
    char *name;
    char list[1];
};

struct XCondScript {
    char pad0[8];
    i32 f8;
    char pad0c[0x40];
    char macros[1];
};

i32 NuFParGetLine(struct nufpar_s *parser);

void AIScriptCopyConditions(nulisthdr_s *src, nulisthdr_s *dst, variptr_u *buf, variptr_u *buf_end);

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

i32 FUN_009ce600(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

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
    return FUN_009ce600((AISYS_s *)sys, (AISCRIPTPROCESS_s *)process, (AIPACKET_s *)packet, (AICONDITION_s *)&rec, index);
}

void xConditions(struct nufpar_s *parser) {
    i32 complex_idx = 0;

    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            return;
        }
        if (NuStrICmp(parser->word_buf, "SetPlatform") == 0) {
            NuFParGetWord(parser);
            g_unk00ad99dcb4 = AiSysIsCurrentPlatform(parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "EndPlatform") == 0) {
            g_unk00ad99dcb4 = 1;
        } else if (g_unk00ad99dcb4 != 0) {
            if (NuStrICmp(parser->word_buf, "IF") == 0) {
                FUN_006a1d90(parser, &complex_idx);
            } else if (NuStrICmp(parser->word_buf, "OnMacro") == 0) {
                XCondNode *macro;
                NuFParGetWord(parser);
                macro = (XCondNode *)NuListGetHead((NULISTHDR *)((XCondScript *)load_aiscript)->macros);
                while (macro != 0) {
                    if (NuStrICmp(macro->name, parser->word_buf) == 0) {
                        AIScriptCopyConditions((NULISTHDR *)macro->list, load_conditionshdr, load_buff, load_endbuff);
                        FUN_006a1c90((Unk6a1c90Cond *)NuListGetTail(load_conditionshdr), (Unk6a1c90Parser *)parser);
                        break;
                    }
                    macro = (XCondNode *)NuListGetNext((NULISTHDR *)((XCondScript *)load_aiscript)->macros, (NULISTLNK *)macro);
                }
                if (macro == 0) {
                    if (g_unk01094104 == 1) {
                        AIDebugUnk006a10b0(parser->word_buf, ((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                    } else {
                        AIDebugUnk006a10a0(parser->word_buf, ((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                    }
                }
            } else if (NuStrChr(parser->word_buf, '{') == 0) {
                if (g_unk01094104 == 1) {
                    AIDebugUnk006a10c0(((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                } else {
                    AIDebugUnk006a10a0(((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                }
            }
        }
    }
}

struct XActMacro {
    char pad0[8];
    char *name;
    char actions[1];
};

struct XActAction {
    char pad0[8];
    char **params;
    i32 param_count;
    void *definition;
};

void xActions(struct nufpar_s *parser) {
    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            return;
        }
        if (NuStrICmp(parser->word_buf, "SetPlatform") == 0) {
            NuFParGetWord(parser);
            g_unk00ad99dcb4 = AiSysIsCurrentPlatform(parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "EndPlatform") == 0) {
            g_unk00ad99dcb4 = 1;
        } else if (g_unk00ad99dcb4 != 0) {
            if (NuStrICmp(parser->word_buf, "DoMacro") == 0) {
                XActMacro *macro;
                NuFParGetWord(parser);
                macro = (XActMacro *)NuListGetHead((NULISTHDR *)((char *)load_aiscript + 0x54));
                while (macro != 0) {
                    if (NuStrICmp(macro->name, parser->word_buf) == 0) {
                        FUN_00975a90((NULISTHDR *)macro->actions, (NULISTHDR *)load_actionshdr, load_buff, load_endbuff);
                        break;
                    }
                    macro = (XActMacro *)NuListGetNext((NULISTHDR *)((char *)load_aiscript + 0x54), (NULISTLNK *)macro);
                }
                if (macro == 0) {
                    if (g_unk01094104 == 1) {
                        AIDebugUnk006a10b0(parser->word_buf, ((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                    } else {
                        AIDebugUnk006a10a0(parser->word_buf, ((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                    }
                }
            } else {
                char params[24][0x100];
                void *definition = AIActionFind(parser->word_buf);
                if (definition != 0) {
                    i32 param_count;
                    i32 i;
                    XActAction *action = (XActAction *)FUN_006a17f0(load_buff, load_endbuff, sizeof(XActAction));
                    if (action == 0) {
                        continue;
                    }
                    memset(action, 0, sizeof(XActAction));
                    NuListAppend((NULISTHDR *)load_actionshdr, (NULISTLNK *)action);
                    action->definition = definition;
                    param_count = 0;
                    while (NuFParGetWord(parser) != 0) {
                        if (NuStrCmp(parser->word_buf, "\\") == 0) {
                            NuFParGetLine(parser);
                        } else {
                            NuStrCpy(params[param_count++], parser->word_buf);
                        }
                    }
                    if (param_count != 0) {
                        action->params = (char **)FUN_006a17f0(load_buff, load_endbuff, param_count * sizeof(char *));
                        if (action->params != 0) {
                            action->param_count = param_count;
                            for (i = 0; i < param_count; i++) {
                                action->params[i] = AIScriptCopyString(params[i], load_buff, load_endbuff);
                            }
                        }
                    }
                } else if (NuStrChr(parser->word_buf, '{') == 0) {
                    if (g_unk01094104 == 1) {
                        AIDebugUnk006a10b0(parser->word_buf, ((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                    } else {
                        AIDebugUnk006a10a0(parser->word_buf, ((XCondScript *)load_aiscript)->f8, g_unk00ad44fc ? g_unk00ad44fc->name : "?");
                    }
                }
            }
        }
    }
}

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

struct XMacro {
    NULISTLNK list_node;
    char *name;
    NULISTHDR nodes; // conditions or actions
};

// keyword "CONDITIONMACRO" in table 0x00ed2628
void xConditionMacro(struct nufpar_s *parser) {
    XMacro *macro;

    if (NuFParGetWord(parser) == 0) {
        return;
    }
    VARIPTR *buf = load_buff;
    VARIPTR *buf_end = load_endbuff;
    macro = (XMacro *)AIScriptBufferAlloc(buf, buf_end, sizeof(XMacro));
    if (macro == 0) {
        return;
    }
    memset(macro, 0, sizeof(XMacro));
    macro->name = AIScriptCopyString(parser->word_buf, buf, buf_end);
    NuListAppend((NULISTHDR *)((char *)load_aiscript + 0x4c), &macro->list_node);
    load_conditionshdr = &macro->nodes;
    condition_has_no_goto = 1;
    xConditions(parser);
    load_conditionshdr = 0;
    condition_has_no_goto = 0;
}

// keyword "ACTIONMACRO" in table 0x00ed2628
void xActionMacro(struct nufpar_s *parser) {
    XMacro *macro;

    if (NuFParGetWord(parser) == 0) {
        return;
    }
    VARIPTR *buf = load_buff;
    VARIPTR *buf_end = load_endbuff;
    macro = (XMacro *)AIScriptBufferAlloc(buf, buf_end, sizeof(XMacro));
    if (macro == 0) {
        return;
    }
    memset(macro, 0, sizeof(XMacro));
    macro->name = AIScriptCopyString(parser->word_buf, buf, buf_end);
    NuListAppend((NULISTHDR *)((char *)load_aiscript + 0x54), &macro->list_node);
    load_actionshdr = &macro->nodes;
    xActions(parser);
    load_actionshdr = 0;
}

i32 NuStrCmp(const char *a, const char *b);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);
