// from lij1 legogame/unk_004ff200.cpp

#include "../nu2api/nucore/common.h"
i32 NuStrCpy(char *dst, const char *src);
i32 NuStrICmp(const char *a, const char *b);

void Text_DecodeButtons(char *in, char *out) {
    if (!NuStrICmp(in, "wibble")) {
        NuStrCpy(out, "cross");
    }
}
