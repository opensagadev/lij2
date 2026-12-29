// from lij1 nu2api/nucore/nupad_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x64];
    char is_utf16; // 0x978
    u8 pad979[0xb];
} NUFPAR;

void NuUnicodeToAscii(char *dst, const unsigned short *src);
int NuAToI(const char *str);
typedef u16 NUWCHAR16;
i32 NuFParGetWord(NUFPAR *parser);
int NuHexStringToI(char *string);
int NuFParGetWord(NUFPAR *parser);

i32 NuFParGetInt(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }

    if (buf[0] != '\0') {
        if (buf[0] == '$') {
            return NuHexStringToI(buf + 1);
        } else if (buf[0] == '0' && (buf[1] == 'x' || buf[1] == 'X')) {
            return NuHexStringToI(buf + 2);
        } else {
            return NuAToI(buf);
        }
    } else {
        return 0;
    }
}
