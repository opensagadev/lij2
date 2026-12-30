// from lb1 batman/charconfig_batman_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
i32 NuStrICmp(const char *a, const char *b);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

typedef struct nufpar_s NUFPAR;
i32 NuFParGetWord(NUFPAR *parser);
i32 CharVariant_Find(char *name);
i32 FUN_008a9710(char *name);

struct CHARCONFIG_RUNTIME_s {
    u8 pad00[0x332];
    i8 variant; // 0x332
    u8 pad333[0x8];
    u8 security_access; // 0x33b
};

struct CCState00628a70 {
    u8 pad00[0x4];
    CHARCONFIG_RUNTIME_s *runtime; // 0x4
};

extern CCState00628a70 CCS;

void CC_variant(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            CCS.runtime->variant = -1;
        } else {
            CCS.runtime->variant = CharVariant_Find(parser->word_buf);
        }
    }
}

void CC_security_access(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->security_access = FUN_008a9710(parser->word_buf);
        if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
            CCS.runtime->security_access = 0xff;
        }
    }
}
