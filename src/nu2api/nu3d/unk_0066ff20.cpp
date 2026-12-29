// from lij1 nu2api/nu3d/nutexanm_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

int NuFParGetWord(struct nufpar_s *);
typedef int (*NuFParGetWord_fn)(struct NuParse *p);

static void AnimationDiagnosticNoOp(...) {
}

struct NuParse {
    u8 pad00[0x910];
    char *token; // 0x910
    u8 pad914[0x8];
    int line; // 0x91c
};

struct NuTexAnmProg {
    u8 pad00[0x130];
    short labelName[0x20]; // 0x130
    short labelOp[0x20];   // 0x170
    int numLabels;         // 0x1b0
    short numOps;          // 0x1b4
    u8 pad1b6[0x6];
};

extern NuTexAnmProg *g_texAnmProg;

int ParGetCC(NuParse *p) {
    char *t;
    ((NuFParGetWord_fn)NuFParGetWord)(p);
    t = p->token;
    switch (t[0]) {
        case '<':
            switch (t[1]) {
                case '=':
                    return 3;
                case '>':
                    goto not_equal;
            }
            return 1;
        case '>':
            return t[1] == '=' ? 4 : 2;
        case '!':
        not_equal:
            return 5;
        case '=':
            return 0;
        default:
            AnimationDiagnosticNoOp(t, p->line);
            return 0;
    }
}

int XDefLabTabFind(char *name);

void pftaXDef(NuParse *p) {
    int var;
    NuTexAnmProg *prog;
    ((NuFParGetWord_fn)NuFParGetWord)(p);
    var = XDefLabTabFind(p->token);
    prog = g_texAnmProg;
    prog->labelName[prog->numLabels] = (short)var;
    prog->labelOp[prog->numLabels] = prog->numOps;
    prog->numLabels++;
}

void AnimationDiagnosticNoOp(...);
