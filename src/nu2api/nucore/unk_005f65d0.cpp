// from lb1 nu2api/nucore/nupad_gen.cpp

#include "../nu3d/shader_alloc_unk.h"
#include "../nufile/nufpar.h"
#include "../nufile/nupsfile.h"
#include "../numath/nufloat.h"
#include "nuapi_unk.h"
#include "nufile.h"
#include "numem.h"
#include "nupad.h"
#include "nustring.h"
#include "nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
extern unsigned short bad_equiv[][2];
extern unsigned short *bad_fluff;

static int NuStringCharEquiv(unsigned short a, unsigned short b) {
    int i = 0;
    if (a == b) {
        return 1;
    } else {
        while (bad_equiv[i][0] != 0) {
            if (bad_equiv[i][1] == a && bad_equiv[i][0] == b) {
                return 1;
            }
            if (bad_equiv[i][1] == b && bad_equiv[i][0] == a) {
                return 1;
            }
            i++;
        }
    }
    return 0;
}

static int NuStringIsFluff(unsigned short character) {
    int i = 0;
    while (bad_fluff[i] != 0) {
        if (bad_fluff[i] == character) {
            return 1;
        }
        i++;
    }
    return 0;
}

static unsigned short *NuStringBadSubString(const unsigned short *text, const unsigned short *word, int *length, int whole_word) {
    const unsigned short *cursor;
    const unsigned short *match;
    int boundary = 1;
    while (*text != 0) {
        cursor = text;
        match = word;
        if (boundary || !whole_word) {
            while (*match != 0) {
                if (*cursor == 0) {
                    break;
                }
                if (NuStringCharEquiv(*cursor, *match) == 0) {
                    break;
                }
                cursor++;
                while (*cursor != 0) {
                    if (!NuStringIsFluff(*cursor) && *cursor != *match) {
                        break;
                    }
                    cursor++;
                }
                match++;
            }
            if (*match == 0) {
                if (!whole_word || cursor[1] == 0 || NuStringIsFluff(cursor[1])) {
                    *length = cursor - text;
                    return (unsigned short *)text;
                }
            }
        }
        if (NuStringIsFluff(*text)) {
            boundary = 1;
        } else {
            boundary = 0;
        }
        text++;
    }
    return NULL;
}

extern unsigned short *bad_fluff;
extern unsigned short *bad_fluff;
