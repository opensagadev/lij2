// from lij1 nu2api/nucore/unk_006b62f0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct nufpar_s {
    u8 pad00[0x4];
    int file_handle;       // 0x4
    char file_name[0x100]; // 0x8
    u8 pad108[0x87c];
} NUFPAR;

i32 NuStrCpy(char *dst, const char *src);
void NuFileClose(int);
struct NUDATHDR;
extern NUDATHDR *curr_dat;
int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

static int NuFileOpen(char *path, int mode) {
    return NuFileOpenDF(path, mode, curr_dat, 0);
}

struct NUDATHDR {
    u8 pad00[0xb2];
    short mode; // 0xb2
    u8 padb4[0xc];
};

typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);
extern "C" int FUN_006bc160(char *name);
NUFPAR *NuFParOpen(int file_handle);

NUFPAR *NuFParCreate(char *filename) {
    int file_handle;

    if (FUN_006bc160(filename)) {
        file_handle = NuFileOpen(filename, 0);
        if (file_handle != 0) {
            NUFPAR *parser = NuFParOpen(file_handle);
            if (parser != 0) {
                NuStrCpy(parser->file_name, filename);
                return parser;
            }
            NuFileClose(file_handle);
        }
    }
    return 0;
}
