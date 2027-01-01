// from lij1 legogame/levels_unk.cpp

#include "../nu2api/nucore/common.h"
struct nufpar_s;

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

typedef struct LEVELDATA_s {
    u8 pad00[0xc2];
    i16 sfx_ambient; // 0xc2
    u8 padc4[0x84];
} LEVELDATA;

i32 NuFParGetWord(NUFPAR *parser);
extern struct BoltTypeKw_s *g_unk0105f2d8;

int ActionFromName(char const *);
typedef i32 (*ActionFromName_fn)(char *name);

void FUN_008a93a0(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        (*(LEVELDATA **)&g_unk0105f2d8)->sfx_ambient = ((ActionFromName_fn)ActionFromName)(parser->word_buf);
    }
}
