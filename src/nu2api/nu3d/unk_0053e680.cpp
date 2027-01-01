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

extern NuTexAnmProg *g_unk00f0eba0;
extern int TextureAnimationLabelOffsetsPrivate[0x40];
int LabTabFind(char *name);

void pftaLabel(NuParse *p) {
    int name;
    ((NuFParGetWord_fn)NuFParGetWord)(p);
    name = LabTabFind(p->token);
    TextureAnimationLabelOffsetsPrivate[name] = g_unk00f0eba0->numOps;
}
