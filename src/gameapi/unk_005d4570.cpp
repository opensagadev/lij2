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

typedef struct HINTLb1 {
    u8 pad00[0x8];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    u8 pad14[0x9];
    u8 unknown_15[3]; // 0x1d
    f32 cooldown;     // 0x20
} HINTLb1;

typedef struct HINTSYSLb1 {
    // size 0x1c
    HINTLb1 *hints;
    HINTLb1 *active_hint; // 0x4
    u8 pad08[0x4];
    u32 *save_bits;      // 0xc
    i32 save_word_count; // 0x10
    u8 pad14[0x8];
} HINTSYSLb1;

extern struct HINTSYS hintsys;
HINTLb1 *FUN_007a7a30(i32 id);
extern char **TTab;

i32 Hint_isAvailable(i32 id) {
    HINTLb1 *h;
    if ((*(HINTSYSLb1 *)&hintsys).active_hint == NULL || (*(HINTSYSLb1 *)&hintsys).active_hint->id != id) {
        if (id >= 0 && TTab[id] != NULL) {
            h = FUN_007a7a30(id);
            if (h != NULL && h->unknown_15[1] == 0 && !(h->cooldown > 0.0f)) {
                return 1;
            }
        }
    }
    return 0;
}

typedef struct HINTLb1_7a7b20 {
    u8 pad00[0x8];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    u8 pad14[0x9];
    u8 unknown_15[3]; // 0x1d
    f32 cooldown;     // 0x20
} HINTLb1_7a7b20;

typedef struct HINTSYSLb1_7a7b20 {
    // size 0x1c
    HINTLb1_7a7b20 *hints;
    HINTLb1_7a7b20 *active_hint; // 0x4
    u8 pad08[0x4];
    u32 *save_bits;      // 0xc
    i32 save_word_count; // 0x10
    u8 pad14[0x8];
} HINTSYSLb1_7a7b20;

extern struct HINTSYS hintsys;
struct HINT *Hint_FindHint(int);
typedef HINTLb1_7a7b20 *(*Hint_FindHint_fn)(i32 id);

u32 FUN_007a7b20(i32 id) {
    if ((*(HINTSYSLb1_7a7b20 *)&hintsys).hints != NULL) {
        HINTLb1_7a7b20 *h = ((Hint_FindHint_fn)Hint_FindHint)(id);
        if (h != NULL) {
            return ((u8 *)h)[0x1e];
        }
    }
    return 0;
}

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

typedef struct HINTLb1_7a8380 {
    u8 pad00[0x8];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    u8 pad14[0x9];
    u8 unknown_15[3]; // 0x1d
    f32 cooldown;     // 0x20
} HINTLb1_7a8380;

typedef struct HINTSYSLb1_7a8380 {
    // size 0x1c
    HINTLb1_7a8380 *hints;
    HINTLb1_7a8380 *active_hint; // 0x4
    u8 pad08[0x4];
    u32 *save_bits;      // 0xc
    i32 save_word_count; // 0x10
    u8 pad14[0x8];
} HINTSYSLb1_7a8380;

extern struct HINTSYS hintsys;

struct HintEnt005d4ee0 {
    u8 pad00[0x1f84];
    i16 id; // 0x1f84
    u8 pad1f86[0x14];
    u8 f16; // 0x1f9a
    u8 pad1f9b;
};

void FUN_007a8380() {
    HintEnt005d4ee0 *e = (HintEnt005d4ee0 *)(*(HINTSYSLb1_7a8380 *)&hintsys).hints;
    if (e != 0 && (*(HINTSYSLb1_7a8380 *)&hintsys).save_bits != 0) {
        i32 i = 0;
        while (e->id != -1) {
            i32 word = i / 32;
            if (word >= (*(HINTSYSLb1_7a8380 *)&hintsys).save_word_count) {
                break;
            }
            e->f16 = ((*(HINTSYSLb1_7a8380 *)&hintsys).save_bits[word] & (1 << (i % 32))) != 0;
            e++;
            i++;
        }
    }
}

// from saga-pc legoapi/hint.cpp
void Hint_Draw(i32 viewport) {
    if (hintsys.active_hint != NULL && g_unk00ac6f00 != NULL) {
        ((void (*)(HINT *, i32))g_unk00ac6f00)(hintsys.active_hint, viewport);
    }
}
