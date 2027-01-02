// from saga-pc nu2api/nucore_includes.c

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
#pragma pack(push, 4)
#pragma pack(pop)
extern "C" void FUN_008eb730(char *, char *, char *, i32);

void AddFiniteShotDebrisEffect2(int *, int, struct nuvec_s *, struct nuvec_s *, struct nuvec_s *, int);
typedef void (*AddFiniteShotDebrisEffect2_fn)(char *dst, char *src, char *ext, i32 dst_size, char *platform_string);

extern "C" void FUN_008eb730(char *dst, char *src, char *ext, i32 dst_size) {
    if (src == NULL || ext == NULL || dst == NULL) {
        return;
    }
    ((AddFiniteShotDebrisEffect2_fn)AddFiniteShotDebrisEffect2)(dst, src, ext, dst_size, NULL);
}
