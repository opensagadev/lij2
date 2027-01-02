// from lsw2 nu2api/gamelib/pc/saveload.c

#include "../../../nu2api/nucore/common.h"
#include <stdio.h>
extern int saveload_savepresent;
extern int saveload_slotused[6];
extern "C" unsigned int saveload_slotcode[6];

char *fullslotname(int, int);
typedef char *(*fullslotname_fn)(int index);

extern "C" int saveload_getinfo(void) {
    int i;
    int count;
    char *path;
    FILE *fp;
    unsigned int code;
    char unused[256];

    count = 0;
    saveload_savepresent = 0;
    for (i = 0; i < 6; i++) {
        saveload_slotused[i] = 0;
        saveload_slotcode[i] = 0;
        path = ((fullslotname_fn)fullslotname)(i);
        fp = fopen(path, "rb");
        if (fp != NULL) {
            fread(&code, 4, 1, fp);
            count++;
            saveload_slotused[i] = 1;
            saveload_slotcode[i] = code;
            saveload_savepresent = 1;
            fclose(fp);
        }
    }
    return count;
}
