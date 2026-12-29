// from lij1 gameapi/unk_004e78c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
i32 NuStrICmp(const char *a, const char *b);

typedef struct SECURITYDOORTYPE_s {
    char *name; // 0x0
    u8 pad04[0xfc];
} SECURITYDOORTYPE;

extern SECURITYDOORTYPE *SecurityDoorTypes;

i32 FUN_008a9710(char *name) {
    SECURITYDOORTYPE *t = SecurityDoorTypes;
    if (t != 0) {
        i32 i = 0;
        if (t->name != 0) {
            do {
                if (NuStrICmp(name, t->name) == 0) {
                    return i;
                }
                t++;
                i++;
            } while (t->name != 0);
        }
    }
    return -1;
}
