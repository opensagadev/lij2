// from lb1 batman/unk_005e4dd0.cpp

#include "../gameapi/anim_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/headtarget.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct Unk005e7ab0Entry {
    short a;
    unsigned short b;
};

Unk005e7ab0Entry *g_unk01059d0c = 0;

int g_unk01059d10 = 0;

i32 PickRandomExcluding_007f0c70(i16 *list, i32 count, i32 exclude) {
    i32 v;
    if (list == 0 || count < 1) {
        return -1;
    }
    if (count == 1) {
        return list[0];
    }
    do {
        v = list[qrand() / (0xffff / count + 1)];
    } while (exclude != -1 && v == exclude);
    return v;
}

struct Unk5e7980Fpar {
    char pad0[0x910];
    char *word;
};

struct nufpar_s *NuFParCreate(char *filename);
int NuFParGetLine(struct nufpar_s *parser);

int NuFParGetWord(struct nufpar_s *parser);

void NuFParDestroy(struct nufpar_s *p_);

extern i32 ActionFromName(const char *name);

void Unk_LoadActionIndex(char *filename, char **arena) {
    *arena = (char *)(((u32)*arena + 3) & ~3);
    g_unk01059d0c = (Unk005e7ab0Entry *)*arena;
    g_unk01059d10 = 0;
    if (filename) {
        Unk5e7980Fpar *parser = (Unk5e7980Fpar *)NuFParCreate(filename);
        if (parser) {
            while (NuFParGetLine((struct nufpar_s *)parser)) {
                if (NuFParGetWord((struct nufpar_s *)parser) && NuStrICmp(parser->word, "index") == 0 &&
                    NuFParGetWord((struct nufpar_s *)parser)) {
                    int index = NuAToI(parser->word);
                    if (index > 0) {
                        g_unk01059d0c[g_unk01059d10].b = (u16)index;
                        if (NuFParGetWord((struct nufpar_s *)parser)) {
                            int action = ActionFromName(parser->word);
                            g_unk01059d0c[g_unk01059d10].a = action;
                            if ((short)action != -1) {
                                g_unk01059d10++;
                            }
                        }
                    }
                }
            }
            NuFParDestroy((struct nufpar_s *)parser);
            if (g_unk01059d10 > 0) {
                *arena = (char *)(g_unk01059d0c + g_unk01059d10);
                return;
            }
            g_unk01059d0c = 0;
        }
    }
}

int FUN_007f0e70(int key) {
    int i;
    if (g_unk01059d0c) {
        for (i = 0; i < g_unk01059d10; i++) {
            if (g_unk01059d0c[i].b == key) {
                return g_unk01059d0c[i].a;
            }
        }
    }
    return -1;
}
