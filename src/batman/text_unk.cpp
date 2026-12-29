// from lb1 batman/text_unk.cpp

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamefog_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/nusound/nusound_types.h"
#include "batman_types.h"
#include "framecounters_unk.h"
#include "pcsettings_unk.h"
#include "windowoptions_unk.h"
#include <stdio.h>
#include <string.h>
i32 INTROTEXT_ID = -1;

char **TTab = 0;

void Text_InsertCommasIntoNumber(char *number, char *text, i32 length);

void Text_InsertCommasIntoNumber(char *number, char *text, i32 length) {
    char separator = ',';
    if (Text_Language == 5 || (Text_Language != 2 && Text_Language != 3)) {
        separator = '.';
    }

    i32 count = length < 0 ? NuStrLen(number) : length;

    i32 output = 0;
    for (i32 digit = 0; digit < count; ++digit) {
        text[output++] = number[digit];
        const i32 remaining = count - digit - 1;
        if (remaining != 0 && remaining % 3 == 0) {
            text[output++] = separator;
        }
    }
    text[output] = '\0';
}

// from saga-pc legoapi/text.cpp
void IntroText_SetTextID(i32 id) {
    if (id > 0 && TTab[id] != NULL) {
        INTROTEXT_ID = id;
    }
}

// from saga-pc legoapi/text.cpp
i32 Text_StripComments(char *text, char *dest, i32 separators) {
    i32 count = 0;
    char *end = text + NuStrLen(text);

    while (text <= end) {
        char character = *text;
        if (character == ';' || character == '#' || (character == '/' && *++text == '/')) {
            ++text;
            while ((character = *text) != '\r' && character != '\n' && character != '\0') {
                ++text;
            }
        }
        character = *text++;
        if (separators != 0 && (character == '=' || character == ',' || character == '"')) {
            character = ' ';
        }
        *dest++ = character;
        ++count;
    }
    *dest = '\0';
    return count;
}

typedef struct vufnt_s VUFNT;

extern f32 INTROTEXT_SCALE;

extern f32 INTROTEXT_Y;

f32 NuQFntPrintJustifiedW(VUFNT *, u16 *, f32, f32, f32, f32, f32, f32, f32, u32, struct numtx_s *);

void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);

void Text3DStringEncode(char *source, u16 *destination);

void NuQFntSetSpaceWidth(VUFNT *, f32);

void SetQFont2D(void);

// from saga-pc legoapi/text.cpp
void IntroText_Draw(f32 alpha) {
    u16 encoded[128];
    u32 colour;
    if (INTROTEXT_ID == -1) {
        return;
    }
    SetQFont2D();
    NuQFntSetSpaceWidth(QFont2D, 8.0f);
    Text3DStringEncode(TTab[INTROTEXT_ID], encoded);
    NuQFntSetJustifiedTolerances(1.0f, 1.0f);
    colour = ((u32)((f64)alpha * 128.0) << 24) | 0x7f5f00;
    NuQFntPrintJustifiedW(QFont2D, encoded, -0.85f, INTROTEXT_Y, 1.0f, INTROTEXT_SCALE, INTROTEXT_SCALE, 1.7f, 1.0f, colour, NULL);
}

extern struct vufnt_s *QFont2D;
