// from saga-pc nu2api/nucore_includes.c

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
#pragma pack(push, 4)
#pragma pack(pop)

typedef struct NUSTRING { // size 0x8
    char *id;             // 0x0

    union { // size 0x4
        u16 *str_utf16;
        char *str_utf8;
    }; // 0x4
} NUSTRING;

typedef struct NUSTRINGBANK { // size 0xc
    NUSTRING *strings;        // 0x0
    i32 string_count;         // 0x4
    i32 max_strings;          // 0x8
} NUSTRINGBANK;

extern "C" i32 NuStringTableGetIdByName(char *);
i32 NuStrICmp(const char *a, const char *b);
extern "C" NUSTRINGBANK StringBank[3];

extern "C" i32 NuStringTableGetIdByName(char *name) {
    i32 i;
    i32 j;

    for (i = 0; i < 3; ++i) {
        for (j = 0; j < StringBank[i].string_count; ++j) {
            NUSTRING *string = &StringBank[i].strings[j];
            if (string->id != NULL && string->str_utf16 != NULL && NuStrICmp(string->id, name) == 0) {
                return j + (i << 24);
            }
        }
    }
    return -1;
}
