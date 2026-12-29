// from lij1 nu2api/nucore/unk_006b5850.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
__int64 NuFilePos(int file);
int NuMemFileRead(int file, void *buf, int size);

typedef struct nureport_s {
    i32 code;
} NUREPORT;

NUREPORT NuFileError(const char *format, i32 value0, i32 value1);

typedef struct pc_nufile_readblock_s {
    // size 0x10
    i32 tag;
    i32 size;     // 0x4
    i64 position; // 0x8
} PC_NUFILE_READBLOCK;

extern struct NuFileReadBlock nufile_blkinfo[];
extern i32 blkcnt;
typedef i32 NUFILE;
NUREPORT NuFileError();

i32 NuFileBeginBlkRead(NUFILE file, i32 expected_tag) {
    i32 index = blkcnt++;
    i64 position = NuFilePos(file);

    if (index > 1 && position >= ((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index - 1].position +
                                     ((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index - 1].size) {
        --blkcnt;
        return 0;
    }
    ((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index].position = NuFilePos(file);
    NuMemFileRead(file, &((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index], 8);
    if (((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index].size < 0) {
        ((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index].size = -((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index].size;
    }
    if (expected_tag != 0 && expected_tag != ((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index].tag) {
        NuFileError();
    }
    return ((PC_NUFILE_READBLOCK *)&nufile_blkinfo)[index].tag;
}
