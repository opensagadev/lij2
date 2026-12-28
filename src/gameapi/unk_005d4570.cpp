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
