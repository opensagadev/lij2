// from lb1 gameapi/bolts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *str);
i32 NuStrCpy(char *dst, const char *src);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

struct BoltTypeKw_s {
    char name[16]; // 0x0
    u8 pad10[0x68];
    unsigned __int64 flags; // 0x78
    u8 pad80[0x50];
};

typedef struct nufpar_s NUFPAR;

struct BoltFlagName_s {
    char *name; // 0x0
    u8 pad04[0x4];
    unsigned __int64 flag; // 0x8
};

void FUN_008a8ed0(NUFPAR *parser);
void FUN_008a9270(NUFPAR *parser);
extern BoltFlagName_s g_unk00ecd240[32];
extern BoltTypeKw_s *g_unk0105f2d8;
struct BoltTypeKw_s;
i32 NuFParGetWord(NUFPAR *parser);

void FUN_008a8ed0(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) <= 15) {
        NuStrCpy(g_unk0105f2d8->name, parser->word_buf);
    }
}

void FUN_008a9270(NUFPAR *parser) {
    while (NuFParGetWord(parser) != 0) {
        for (BoltFlagName_s *f = g_unk00ecd240; f->name != 0; f++) {
            if (NuStrICmp(parser->word_buf, f->name) == 0) {
                BoltTypeKw_s *bolt_type = g_unk0105f2d8;
                bolt_type->flags |= f->flag;
                break;
            }
        }
    }
}
