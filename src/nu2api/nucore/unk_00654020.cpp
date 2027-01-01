// from lij1 nu2api/nucore/nupad_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>
#include <string.h>
int FUN_00654020(char *dst, char *src, char *ext, int dst_size);
int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size, char *platform_string);

int FUN_00654020(char *dst, char *src, char *ext, int dst_size) {
    return NuStrFixExtPlatform(dst, src, ext, dst_size, NULL);
}
