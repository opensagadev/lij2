// from lij1 nu2api/nu3d/nutexanm_gen.cpp

#include "../../nu2api/nucore/common.h"

int NuFParGetWord(struct nufpar_s *);
typedef int (*NuFParGetWord_fn)(struct NuParse *p);

struct NuParse {
    u8 pad00[0x910];
    char *token; // 0x910
    u8 pad914[0xc];
};

struct NuTexAnmProg {
    u8 pad00[0x8];
    char name[0x20]; // 0x8
    u8 pad28[0x18c];
    i16 numOps; // 0x1b4
    u8 pad1b6[0x6];
};

extern NuTexAnmProg *g_unk0109b5d8;
extern int TextureAnimationLabelOffsetsPrivate[0x40];
int FUN_009c3020(char *name);

void FUN_009f3190(NuParse *p) {
    int name;
    ((NuFParGetWord_fn)NuFParGetWord)(p);
    name = FUN_009c3020(p->token);
    TextureAnimationLabelOffsetsPrivate[name] = g_unk0109b5d8->numOps;
}
