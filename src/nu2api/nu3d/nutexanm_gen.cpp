// from lb1 nu2api/nu3d/nutexanm_gen.cpp

#include "../../batman/pcsettings_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../nufile/nufpar.h"
#include "../numath/nufloat.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/nutrig.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nurndrlibscene.h"
#include "nurndrstat.h"
#include "nuspecial.h"
#include <string.h>
#include "../numath/nuvec4.h"
#include "nucamera.h"
#include "nuhgobj_unk.h"

struct NuParse {
    unsigned char pad0[0x910];
    char *token;
    unsigned char pad1[0x91c - 0x914];
    int line;
};

void pftaOff(NuParse *p);

void pftaOn(NuParse *p);

void pftaRate(NuParse *p);

void pftaRepeat(NuParse *p);

void pftaScriptMask(NuParse *p);

void pftaTex(NuParse *p);

void pftaTexAdj(NuParse *p);

void pftaTexAdjR(NuParse *p);

void pftaTexR(NuParse *p);

void pftaUntiltex(NuParse *p);

void pftaWait(NuParse *p);

struct nufpar_s;
i32 NuFParGetWord(nufpar_s *parser);

i32 NuFParGetInt(NUFPAR *parser);

// An empty inline function in TT.s build (0x006fceb0 is a lone `ret`): the
// compiler knows it clobbers nothing, so callers keep values in ecx across it.
static void NuErrorUnk006fceb0(...) {
}

struct NuTexAnmProg {
    int f0;
    int f4;
    char name[0x20];       // 0x08
    int onSignal[0x20];    // 0x28
    int offSignal[0x20];   // 0xa8
    unsigned int onMask;   // 0x128
    unsigned int offMask;  // 0x12c
    short labelName[0x20]; // 0x130
    short labelOp[0x20];
    int numLabels;
    short numOps;
    short pad1;
    unsigned short mask; // 0x1b8
    short ops[1];
};

NuTexAnmProg *g_texAnmProg;

// 0 '=', 1 '<', 2 '>', 3 '<=', 4 '>=', 5 '!=' or '<>'.
static int ParGetCC(NuParse *p) {
    char *t;
    NuFParGetWord((nufpar_s *)p);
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
            NuErrorUnk006fceb0(t, p->line);
            return 0;
    }
}

void pftaScriptMask(NuParse *p) {
    g_texAnmProg->mask = (unsigned short)NuFParGetInt((nufpar_s *)p);
}

void pftaTex(NuParse *p) {
    int a = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0;
    prog->ops[prog->numOps++] = (short)a;
}

void pftaTexR(NuParse *p) {
    int a = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 1;
    prog->ops[prog->numOps++] = (short)a;
}

void pftaTexAdj(NuParse *p) {
    int a = NuFParGetInt((nufpar_s *)p);
    int b = NuFParGetInt((nufpar_s *)p);
    int c = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 2;
    prog->ops[prog->numOps++] = (short)a;
    prog->ops[prog->numOps++] = (short)b;
    prog->ops[prog->numOps++] = (short)c;
}

void pftaTexAdjR(NuParse *p) {
    int a = NuFParGetInt((nufpar_s *)p);
    int b = NuFParGetInt((nufpar_s *)p);
    int c = NuFParGetInt((nufpar_s *)p);
    int d = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 3;
    prog->ops[prog->numOps++] = (short)a;
    prog->ops[prog->numOps++] = (short)b;
    prog->ops[prog->numOps++] = (short)c;
    prog->ops[prog->numOps++] = (short)d;
}

void pftaWait(NuParse *p) {
    int a = NuFParGetInt((nufpar_s *)p);
    int b = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 4;
    prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
    prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

void pftaRate(NuParse *p) {
    int a = NuFParGetInt((nufpar_s *)p);
    int b = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 7;
    prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
    prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

void pftaOn(NuParse *p) {
    int signal = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->onSignal[signal] = prog->numOps;
    prog->onMask |= 1 << signal;
}

void pftaOff(NuParse *p) {
    int signal = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->offSignal[signal] = prog->numOps;
    prog->offMask |= 1 << signal;
}

void pftaRepeat(NuParse *p) {
    int count = NuFParGetInt((nufpar_s *)p);
    if (count == 0) {
        count = 0x7fffffff;
    }
    int b = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xd;
    prog->ops[prog->numOps++] = (short)count;
    prog->ops[prog->numOps++] = (short)b;
}

void pftaUntiltex(NuParse *p) {
    int op = ParGetCC(p);
    int value = NuFParGetInt((nufpar_s *)p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xf;
    prog->ops[prog->numOps++] = (short)op;
    prog->ops[prog->numOps++] = (short)value;
}

i32 NuFParGetWord(nufpar_s *parser);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CHUNK { // size 0xc
    i32 node_count;                  // 0x0
    u32 unknown_04;                  // 0x4
    NUANIM_LEGACY_SET **curve_sets;  // 0x8
} NUANIM_LEGACY_CHUNK;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {    // size 0x10
    f32 duration;                        // 0x0
    u32 unknown_04;                      // 0x4
    i32 chunk_count;                     // 0x8
    struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

struct DwaAnimHeader {
    u32 magic;
    u16 node_count;
};

void (*Unk_CalcTimeUser_00713250(void))(NUANIM_LEGACY_HEADER *, f32, NUANIM_TIME2 *);

f32 (*Unk_CurveEvalUser_00713250(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);

// Stand-in for 0x005df160 (lives in nuanim_gen.cpp): lets the blend
// evaluators keep values in edx across the call. Unnamed namespace, not static:
// static would pass the argument in eax.
namespace {
    __declspec(noinline) int NuAnimNumNodes(void *animation) {
        DwaAnimHeader *header = (DwaAnimHeader *)animation;
        if ((header->magic & 0xffffff00) == 0x414e4900) {
            return header->node_count;
        }
        return *(short *)((unsigned char *)animation + 4);
    }
} // namespace

struct Unk714f20Col {
    u32 r, g, b;
    f32 a;
};

struct Unk714f20Light {
    i32 type;
    u8 active;
    char pad5[0x1b];
    Unk714f20Col col;
    char pad30[0x10];
    f32 nearDist;
    f32 farDist;
    char pad48[0x9c - 0x48];
    f32 pos[3];
    f32 spot;
    char padac[0xe4 - 0xac];
    numtx_s mtx;
};

struct NuPostFilterGen;
extern NuPostFilterGen *g_unk029f3e08;

// stand-ins for the two in numainfilter_gen_unk.cpp: VC8 keeps ecx across them
static __declspec(noinline) i32 Unk_006ff520(void) {
    if (g_unk029f3e08 != 0) {
        return *(i32 *)((char *)g_unk029f3e08 + 0x50);
    }
    return 0;
}

static __declspec(noinline) Unk714f20Light **Unk_006ff530(void) {
    if (g_unk029f3e08 != 0) {
        return *(Unk714f20Light ***)((char *)g_unk029f3e08 + 0x4c);
    }
    return 0;
}

void pftaBtex(NuParse *p);

int LabTabFind(char *name);

void pftaBtex(NuParse *p) {
    int op = ParGetCC(p);
    int value = NuFParGetInt((nufpar_s *)p);
    int name;
    NuFParGetWord((nufpar_s *)p);
    name = LabTabFind(p->token);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xb;
    prog->ops[prog->numOps++] = (short)op;
    prog->ops[prog->numOps++] = (short)value;
    prog->ops[prog->numOps++] = (short)name;
}
