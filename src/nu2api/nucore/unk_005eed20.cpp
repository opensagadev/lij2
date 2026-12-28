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

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
    float x;
    float y;
};

extern NuPadCurvePoint g_nuPadCurve[1];
extern NUAPI nuapi;

float NuPadApplyCurve(float x) {
    if (!(x < 1.0f)) {
        x = 1.0f;
    }
    int i = 0;
    while (g_nuPadCurve[i].x < x) {
        i++;
    }
    return g_nuPadCurve[i].y;
}

int NuLanguageGet(void) {
    return nuapi.language;
}

void NuVideoSetResolution(int width, int height) {
    nuapi.screen_width = width;
    nuapi.screen_height = height;
}

// Multi-character token list (double-NUL terminated), set by
// NuRDPSetMultiCharTokens.
extern char *rdp_multichar_tokens;

// Default list (0x00b038c8) of the multi-character tokens.
extern char rdp_default_multichar_tokens[1];

void NuRDPSetMultiCharTokens(char *tokens) {
    rdp_multichar_tokens = rdp_default_multichar_tokens;
    if (tokens != NULL) {
        rdp_multichar_tokens = tokens;
    }
}

static int ishexnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return 1;
        default:
            return 0;
    }
}

static int hexcodetoint(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return c - 0x30;
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return c - 0x57;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return c - 0x37;
        default:
            return 0;
    }
}

extern char *rdp_multichar_tokens;
extern char *rdp_multichar_tokens;
extern NuPadCurvePoint g_nuPadCurve[1];
extern char rdp_default_multichar_tokens[1];
extern char *rdp_multichar_tokens;
extern NuPadCurvePoint g_nuPadCurve[1];
extern char rdp_default_multichar_tokens[1];
