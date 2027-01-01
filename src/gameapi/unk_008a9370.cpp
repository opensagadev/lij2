// from lij1 gameapi/charconfig_unk.cpp

#include "../nu2api/nucore/common.h"

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

typedef struct CHARCONFIG_RUNTIME_s {
    u8 pad00[0xc0];
    i16 weapon_model; // 0xc0
    u8 padc2[0x10a];
} CHARCONFIG_RUNTIME_s;

typedef struct CHARCONFIG_s {
    CHARCONFIG_RUNTIME_s *runtime; // 0x0
    u8 pad04[0x10];
} CHARCONFIG_s;

i32 NuFParGetWord(NUFPAR *parser);
extern struct BoltTypeKw_s *g_unk0105f2d8;

int ActionFromName(char const *);
typedef i32 (*ActionFromName_fn)(char *name);

void FUN_008a9370(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        (*(CHARCONFIG_s *)&g_unk0105f2d8).runtime->weapon_model = ((ActionFromName_fn)ActionFromName)(parser->word_buf);
    }
}
