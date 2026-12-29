// from lb1 nu2api/nu3d/nutexanm_gen.cpp

#include "nu3d_types.h"
#include <string.h>

struct NuParse {
    unsigned char pad0[0x910];
    char *token;
    unsigned char pad1[0x91c - 0x914];
    int line;
};

void pftaScriptname(NuParse *p);

struct nufpar_s;
i32 NuFParGetWord(nufpar_s *parser);

int NuStrICmp(const char *a, const char *b);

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

extern NuTexAnmProg *g_texAnmProg;

void pftaScriptname(NuParse *p) {
    char *dst;
    NuFParGetWord((nufpar_s *)p);
    dst = g_texAnmProg->name;
    p->token[0x20] = 0;
    strcpy(dst, p->token);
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

// from saga-pc nu2api/nu3d_includes.cpp
TEXTURE_ANIMATION *NuTexAnimFind(TEXTURE_ANIMATION *animation, const char *name) {
    while (animation != NULL) {
        if (NuStrICmp(animation->name, name) == 0) {
            return animation;
        }
        animation = animation->next;
    }
    return NULL;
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
