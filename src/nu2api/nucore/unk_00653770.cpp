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
int NuStrLen(const char *s);

int NuStrCmp(const char *a, const char *b);

unsigned char NuToUpper(unsigned char c);

int NuStrNICmp(const char *a, const char *b, int n);

// Same range tests as NuToUpper above (ASCII plus the Latin-1 letters).
#define NU_IS_LOWER(c) ((unsigned char)((c) - 'a') <= 'z' - 'a' || (unsigned char)(c) >= 0xe0)

#define NU_IS_UPPER(c) ((unsigned char)((c) - 'A') <= 'Z' - 'A' || (unsigned char)((c) + 0x40) <= 0x1f)

// from lij1 nu2api/nucore/nupad_gen.cpp
int NuStrLen(const char *s);

static unsigned char NuToUpper(unsigned char c) {
    if ((unsigned char)(c - 'a') <= 'z' - 'a' || c >= 0xe0) {
        c -= 0x20;
    }
    return c;
}

int NuStrICmpWC(char *pattern, char *text, char *wildcard) {
    int index;
    char a;
    char b;
    int suffix_length;
    int text_length;
    int wildcard_length;
    if (pattern == NULL) {
        return -1;
    }
    if (text == NULL) {
        return 1;
    }
    while (*pattern != '\0' && *pattern != '*') {
        a = NuToUpper((unsigned char)*pattern);
        b = NuToUpper((unsigned char)*text);
        if (a > b) {
            return 1;
        }
        if (a < b) {
            return -1;
        }
        ++pattern;
        ++text;
    }
    if (*pattern == '*') {
        ++pattern;
        suffix_length = NuStrLen(pattern);
        text_length = NuStrLen(text);
        wildcard_length = text_length - suffix_length;
        if (wildcard_length < 0) {
            return 1;
        }
        if (wildcard != NULL) {
            for (index = 0; index < wildcard_length; ++index) {
                wildcard[index] = text[index];
            }
            wildcard[index] = '\0';
        }
        text += text_length - suffix_length;
    } else if (wildcard != NULL) {
        *wildcard = '\0';
    }
    while (*pattern) {
        a = *pattern;
        if ((unsigned char)a >= 'a' && (unsigned char)a <= 'z') {
            a -= 0x20;
        } else if ((unsigned char)a >= 0xe0) {
            a -= 0x20;
        }
        b = *text;
        if ((unsigned char)b >= 'a' && (unsigned char)b <= 'z') {
            b -= 0x20;
        } else if ((unsigned char)b >= 0xe0) {
            b -= 0x20;
        }
        if (a > b) {
            return 1;
        }
        if (a < b) {
            return -1;
        }
        ++pattern;
        ++text;
    }
    return 0;
}

// from saga-pc src/nu2api/nucore_includes.c
char *NuStrIStr(char *text, char *substring) {
    char *start;
    char *candidate;
    char *pattern;
    u8 text_upper;
    u8 pattern_upper;

    while (*text != '\0') {
        start = text;
        candidate = text;
        pattern = substring;
        while (*pattern != '\0') {
            if (*candidate == '\0') {
                break;
            }
            text_upper = (u8)*candidate;
            if (text_upper >= 'a' && text_upper <= 'z') {
                text_upper -= 0x20;
            } else if (text_upper >= 0xe0) {
                text_upper -= 0x20;
            }
            pattern_upper = (u8)*pattern;
            if (pattern_upper >= 'a' && pattern_upper <= 'z') {
                pattern_upper -= 0x20;
            } else if (pattern_upper >= 0xe0) {
                pattern_upper -= 0x20;
            }
            if (text_upper != pattern_upper) {
                break;
            }
            candidate++;
            pattern++;
        }
        if (*pattern == '\0') {
            return start;
        }
        text++;
    }
    return NULL;
}

extern int g_nuStrUnk0b038fc;

// Debug counter of exact string matches (name unknown, no callers).
void NuStrUnk00653920(const char *a, const char *b) {
    if (NuStrCmp(a, b) == 0) {
        g_nuStrUnk0b038fc++;
    }
}

inline int NuStrICmp(const char *a, const char *b) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    do {
        ca = *a;
        if (NU_IS_LOWER(ca)) {
            ca -= 0x20;
        }
        cb = *b;
        if (NU_IS_LOWER(cb)) {
            cb -= 0x20;
        }
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca && cb);
    return 0;
}

int NuStrNICmp(const char *a, const char *b, int n) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    if (n) {
        if (n == -1) {
            n = NuStrLen(a);
        } else if (n == -2) {
            n = NuStrLen(b);
        }
        do {
            ca = *a;
            if (NU_IS_LOWER(ca)) {
                ca -= 0x20;
            }
            cb = *b;
            if (NU_IS_LOWER(cb)) {
                cb -= 0x20;
            }
            if (ca > cb) {
                return 1;
            }
            if (ca < cb) {
                return -1;
            }
            a++;
            b++;
            n--;
        } while (ca && cb && n);
    }
    return 0;
}

int NuHexStringToI(char *string) {
    int value = 0;
    for (; *string != 0; string++) {
        value <<= 4;
        char c = *string;
        if (NU_IS_LOWER(c)) {
            c -= 0x20;
        }
        int upper = (unsigned char)c;
        if (upper <= '9' && upper >= '0') {
            value |= upper - 0x30;
        } else if (upper <= 'F' && upper >= 'A') {
            value |= upper - 0x37;
        } else {
            return 0;
        }
    }
    return value;
}

int NuStringTok(char *str, ...) {
    char *token;
    int value;
    va_list args;
    va_start(args, str);
    do {
        token = va_arg(args, char *);
        value = va_arg(args, int);
        if (token != NULL) {
            if (NuStrICmp(str, token) == 0) {
                break;
            }
        }
    } while (token != NULL);
    va_end(args);
    return value;
}

void NuStrLwr(char *dst, const char *src) {
    char c;
    while ((c = *src) != 0) {
        if (NU_IS_UPPER(c)) {
            c += 0x20;
        }
        src++;
        *dst++ = c;
    }
    *dst = *src;
}

extern int g_nuStrUnk0b038fc;
extern int g_nuStrUnk0b038fc;

void NuStrUpr(char *dst, const char *src) {
    char c;
    while ((c = *src) != 0) {
        if (NU_IS_LOWER(c)) {
            c -= 0x20;
        }
        src++;
        *dst++ = c;
    }
    *dst = *src;
}

// TCS layout, from saga-pc nu2api/nucore/nustring.h
typedef u16 NUWCHAR;

typedef u16 NUWCHAR;

int NuAsciiToUnicode(u16 *dst, const char *src);

static int NuStrLenW(const u16 *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

int NuSPrintfW(NUWCHAR *dest, NUWCHAR *format, ...) {
    int length = 0;
    va_list args;
    char ascii_format[256];
    char text[256];
    NuUnicodeToAscii(ascii_format, format);
    va_start(args, format);
    vsprintf(text, ascii_format, args);
    va_end(args);
    NuAsciiToUnicode(dest, text);
    return NuStrLenW(dest);
}

int NuAsciiToUnicode(u16 *dst, const char *src);

void NuUnicodeToAscii(char *dst, const u16 *src);

static u8 NuToLower(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }

    return c;
}

void NuStrToLower(char *str) {
    char *cursor = str;
    while (*cursor != 0) {
        *cursor = NuToLower(*cursor);
        ++cursor;
    }
}

typedef u16 NUWCHAR;
