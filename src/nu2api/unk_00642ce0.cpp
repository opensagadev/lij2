// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
typedef struct vufnt_s VUFNT;

struct vufnt_s {
    u8 pad00[0x4c];
};

extern "C" VUFNT *system_qfont;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct vufnt_s;
#pragma pack(push, 1)
#pragma pack(pop)
u8 *NuUnicodeCharFromUTF8(u16 *out, u8 *text);
extern "C" VUFNT *system_qfont;

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font == NULL) {
        return;
    }
    while (*text != '\0') {
        u16 character;
        text = (char *)NuUnicodeCharFromUTF8(&character, (u8 *)text);
        *encoded = NuQFntEncodeUnicodeChar(font, character);
        if (*encoded == 0xffff) {
            *encoded = NuQFntEncodeUnicodeChar(font, '?');
        }
        ++encoded;
    }
    *encoded = 0;
}
