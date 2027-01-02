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

void pftaEnd(NuParse *p);

void pftaRepend(NuParse *p);

void pftaRet(NuParse *p);

struct NuTexAnmProg {
    int f0;
    int f4;
    char name[0x20];      // 0x08
    int onSignal[0x20];   // 0x28
    int offSignal[0x20];  // 0xa8
    unsigned int onMask;  // 0x128
    unsigned int offMask; // 0x12c
    i16 labelName[0x20];  // 0x130
    i16 labelOp[0x20];
    int numLabels;
    i16 numOps;
    i16 pad1;
    u16 mask; // 0x1b8
    i16 ops[1];
};

extern NuTexAnmProg *g_texAnmProg;

// The condition is the operator index ParGetCC returns.
static i32 EvalVars(i32 condition, i32 texture, i32 value) {
    switch (condition) {
        case 0:
            if (texture == value) {
                return 1;
            }
            break;
        case 1:
            if (texture < value) {
                return 1;
            }
            break;
        case 2:
            if (texture > value) {
                return 1;
            }
            break;
        case 3:
            if (texture <= value) {
                return 1;
            }
            break;
        case 4:
            if (texture >= value) {
                return 1;
            }
            break;
        case 5:
            if (texture != value) {
                return 1;
            }
            break;
    }
    return 0;
}

// from saga-pc nu2api/nu3d_includes.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <float.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#define TEXANIM_CMP_EQ 0
#define TEXANIM_CMP_LT 1
#define TEXANIM_CMP_GT 2
#define TEXANIM_CMP_LE 3
#define TEXANIM_CMP_GE 4
#define TEXANIM_CMP_NE 5
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

i32 TextureAnimationConditionPrivate(i32 condition, i32 texture, i32 value) {
    switch (condition) {
        case TEXANIM_CMP_EQ:
            if (texture == value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_LT:
            if (texture < value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_GT:
            if (texture > value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_LE:
            if (texture <= value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_GE:
            if (texture >= value) {
                return 1;
            }
            break;
        case TEXANIM_CMP_NE:
            if (texture != value) {
                return 1;
            }
            break;
    }
    return 0;
}

void pftaRet(NuParse *p) {
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xc;
}

void pftaRepend(NuParse *p) {
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xe;
}

void pftaEnd(NuParse *p) {
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0x10;
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
typedef struct PC_TEXTURE_ANIM_ENV { // size 0xec
    void *program;                   // 0x00
    i32 instruction_index;           // 0x04
    i32 loop_counts[16];             // 0x08
    i32 loop_starts[16];             // 0x48
    i32 loop_depth;                  // 0x88
    i32 return_stack[16];            // 0x8c
    i32 call_depth;                  // 0xcc
    i32 wait_base;                   // 0xd0
    i32 wait_random;                 // 0xd4
    i32 wait_remaining;              // 0xd8
    struct numtl_s *material;        // 0xdc
    u16 *texture_ids;                // 0xe0
    i32 texture_index;               // 0xe4
    u32 flags;                       // 0xe8
} PC_TEXTURE_ANIM_ENV;

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIMATION {            // size 0x20
    TEXTURE_ANIMATION *next;          // 0x00
    TEXTURE_ANIMATION *previous;      // 0x04
    u16 *texture_ids;                 // 0x08
    i16 texture_count;                // 0x0c
    u8 flags;                         // 0x0e
    u8 reserved_0f;                   // 0x0f
    struct numtl_s *material;         // 0x10
    PC_TEXTURE_ANIM_ENV *environment; // 0x14
    char *name;                       // 0x18
    char *program_name;               // 0x1c
};

extern "C" u32 nta_sig_off;
extern "C" u32 nta_sig_on;
extern "C" u32 nta_sig_old;

struct TexAnmDataB712620 {
    char pad0[0x130];
    i16 ids[0x20];
    i16 vals[0x20];
    i32 count;
};

struct TexAnmObj712620 {
    TexAnmDataB712620 *data;
    i32 f4;
    char pad8[0x80];
    i32 f88;
    char pad8c[0x40];
    i32 fcc;
    char padd0[8];
    i32 fd8;
};

struct TexAnmNode712620 {
    TexAnmNode712620 *next;
    char pad4[0x10];
    TexAnmObj712620 *obj;
};

struct TexAnmList712620 {
    TexAnmNode712620 *head;
    TexAnmList712620 *next;
};

struct PC_TEXTURE_ANIM_LIST;

void TexAnmResetByID_712620(i32 id, TexAnmObj712620 *skip) {
    for (TexAnmList712620 *l = (TexAnmList712620 *)ntal_first; l; l = l->next) {
        for (TexAnmNode712620 *n = l->head; n; n = n->next) {
            TexAnmObj712620 *o = n->obj;
            if (o && o != skip) {
                TexAnmDataB712620 *d = o->data;
                if (d && d->count > 0) {
                    for (i32 i = 0; i < d->count; i++) {
                        if (d->ids[i] == id) {
                            o->f4 = d->vals[i];
                            o->fd8 = 0;
                            o->fcc = 0;
                            o->f88 = 0;
                            break;
                        }
                    }
                }
            }
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuTexAnimSetSignals(u32 signals) {
    u32 changed = nta_sig_old ^ signals;
    nta_sig_on = changed & signals;
    nta_sig_off = changed & ~signals;
    nta_sig_old = signals;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuTexAnimResetList(TEXTURE_ANIMATION *animation) {
    while (animation != NULL) {
        PC_TEXTURE_ANIM_ENV *environment = animation->environment;
        if (environment != NULL) {
            environment->instruction_index = 0;
            environment->loop_depth = 0;
            environment->call_depth = 0;
            environment->wait_base = 0;
            environment->wait_random = 0;
            environment->wait_remaining = 0;
            environment->texture_index = 0;
        }
        animation = animation->next;
    }
}

struct PC_TEXTURE_ANIM_LIST;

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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuTexAnimRestart(void) {
    PC_TEXTURE_ANIM_LIST *list;
    for (list = ntal_first; list != NULL; list = list->next) {
        NuTexAnimResetList((TEXTURE_ANIMATION *)list->first);
    }
}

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
        return *(i16 *)((unsigned char *)animation + 4);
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

struct NuTexAnm {
    int f0;
    int f4;
    unsigned char pad0[0x88 - 8];
    int f88;
    unsigned char pad1[0xcc - 0x8c];
    int fcc;
    int fd0;
    int fd4;
    int fd8;
    int fdc;
    int fe0;
    int fe4;
    int flags;
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuTexAnimEnvReset(NuTexAnm *anm) {
    if (anm != NULL) {
        anm->f4 = 0;
        anm->f88 = 0;
        anm->fcc = 0;
        anm->fd0 = 0;
        anm->fd4 = 0;
        anm->fd8 = 0;
        anm->fe4 = 0;
    }
}
