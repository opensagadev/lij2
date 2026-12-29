// from lij1 nu2api/nucore/nupad_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);
int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size, char *platform_string);

int NuStrLen(const char *s);
char *NuStrRChr(char *s, char c);
int NuStrNICmp(const char *a, const char *b, int n);

int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size, char *platform_string) {
    char platform_ext[64];
    char *end;
    char *period;
    char *sep;
    char *win_sep;
    int len;
    int ext_len;

    if (dst == NULL || src == NULL || ext == NULL || *src == '\0' || dst_size == 0) {
        return 0;
    }
    len = NuStrLen(src);
    end = src + len;
    if (end[-1] == '\\' || end[-1] == '/') {
        return 0;
    }
    NuStrCpy(platform_ext, "PC");
    NuStrCat(platform_ext, ".");
    NuStrCat(platform_ext, ext);
    ext_len = NuStrLen(platform_ext);
    if (len > ext_len && NuStrNICmp(end - ext_len, platform_ext, ext_len) == 0) {
        NuStrCpy(dst, src);
        return 1;
    }
    NuStrCpy(dst, src);
    period = NuStrRChr(dst, '.');
    sep = NuStrRChr(dst, '/');
    win_sep = NuStrRChr(dst, '\\');
    if (win_sep > sep) {
        sep = win_sep;
    }
    if (sep >= period) {
        NuStrCat(dst, "_");
        if (platform_string != NULL) {
            NuStrCat(dst, platform_string);
        } else {
            NuStrCat(dst, "PC");
        }
        NuStrCat(dst, ".");
        NuStrCat(dst, ext);
    } else {
        *period = '\0';
        NuStrCat(period, "_");
        if (platform_string != NULL) {
            NuStrCat(period, platform_string);
        } else {
            NuStrCat(period, "PC");
        }
        NuStrCat(period, ".");
        NuStrCat(period, ext);
    }
    return 1;
}
