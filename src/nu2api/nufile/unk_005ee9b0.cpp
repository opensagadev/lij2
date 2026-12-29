// from lij1 nu2api/nufile/nufpar_com_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

typedef struct nufpar_s {
    char *file_buf; // 0x0
    u8 pad04[0x984];
} NUFPAR;

extern NUFPAR _fpars[4];
extern char _fparbuffers[4 * 0x1000];
extern NUFPAR *fpars;
extern char *fparbuffers;

NUFPAR *NuAllocFPar() {
    NUFPAR *list = fpars;
    if (list == NULL) {
        list = _fpars;
        fpars = list;
        memset(list, 0, 4 * sizeof(NUFPAR));
        fparbuffers = _fparbuffers;
    }

    for (i32 i = 0; i < 4; i++) {
        if (list[i].file_buf == NULL) {
            list += i;
            memset(list, 0, sizeof(NUFPAR));
            list->file_buf = &fparbuffers[i * 0x1000];
            memset(list->file_buf, 0, 0x1000);
            return list;
        }
    }
    return NULL;
}
