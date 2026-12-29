// from lb1 gameapi/unk_005d4570.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
i32 Text_ExpandButtonString(char *input, char *output);

// from saga-pc legoapi/text.cpp
void Text_ExpandAllButtonStrings(char *input, char *output) {
    char token[256];
    char expanded[64];

    *output = '\0';
    while (*input != '\0') {
        i32 token_length;
        if (*input == '[') {
            token[0] = *input;
            token_length = 1;
            while (input[token_length] != '\0' && input[token_length] != ']') {
                token[token_length] = input[token_length];
                ++token_length;
            }
            if (input[token_length] != '\0') {
                token[token_length++] = ']';
                token[token_length] = '\0';
                token_length = NuStrLen(token);
                if (token_length > 0 && Text_ExpandButtonString(token, expanded) != 0) {
                    char *character = expanded;
                    while (*character != '\0') {
                        *output = *character;
                        output[1] = '\0';
                        ++character;
                        ++output;
                    }
                    NuStrCat(output, expanded);
                    input += token_length;
                    continue;
                }
            }
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        } else {
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        }
    }
    *output = '\0';
}

extern void *g_unk00ac6f00;

// from lij1 gameapi/unk_005f7e50.cpp
#include <xmmintrin.h>

typedef struct HINTLij1 {
    u8 pad00[0xc - 0x0];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    };

    u8 pad18[0x1d - 0x18];
    u8 unknown_15[3];
    f32 cooldown;
    u8 pad24[0x2c - 0x24]; // 0x28
} HINTLij1;

typedef struct HINTSYSLij1 {
    u8 pad00[0x4];
    HINTLij1 *hints;       // 0x4
    HINTLij1 *active_hint; // 0x8
    u8 pad0c[0x4];
    u32 *save_bits; // 0x10
    u8 pad14[0x4];
    f32 display_elapsed; // 0x18
    u8 pad1c[0x4];
} HINTSYSLij1;

extern struct HINTSYS g_unk0105867c;

void Hint_CancelCurrent(void) {
    HINTLij1 *hint = (*(HINTSYSLij1 *)&g_unk0105867c).active_hint;
    if (hint != NULL) {
        if (hint->display_duration != 0.0f && (f64)hint->display_duration - 0.5 > (*(HINTSYSLij1 *)&g_unk0105867c).display_elapsed) {
            (*(HINTSYSLij1 *)&g_unk0105867c).display_elapsed = (f32)((f64)hint->display_duration - 0.5);
        }
        hint->cooldown = 0.0f;
    }
}

// from saga-pc legoapi/hint.cpp
extern "C" void Hint_SaveBits(i32 index, i32 set) {
    i32 word = index / 32;
    if (word < hintsys.save_word_count) {
        if (set == 1) {
            hintsys.save_bits[word] |= 1 << (index & 31);
        } else {
            hintsys.save_bits[word] &= ~(1 << (index & 31));
        }
    }
}

// from saga-pc legoapi/hint.cpp
void Hint_Draw(i32 viewport) {
    if (hintsys.active_hint != NULL && g_unk00ac6f00 != NULL) {
        ((void (*)(HINT *, i32))g_unk00ac6f00)(hintsys.active_hint, viewport);
    }
}
