// from lij1 gameapi/unk_006020b0.cpp

#include "../nu2api/nucore/common.h"
i32 NuStrICmp(const char *a, const char *b);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);

i32 CC_ReadOnOff(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        return 0;
    }
    return 1;
}
