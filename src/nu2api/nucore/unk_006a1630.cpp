// from lij1 nu2api/nucore/nupad_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>
#include <string.h>
int NuStrFixExt(char *dst, char *src, char *ext, int dst_size);
int FUN_006938f0(char *dst, char *src, char *ext, int dst_size, char *platform_string);

int NuStrFixExt(char *dst, char *src, char *ext, int dst_size) {
    return FUN_006938f0(dst, src, ext, dst_size, NULL);
}
