// from lb1 nu2api/numusic/sfx_unk.cpp

#include "../gamelib/crc_unk.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nufloat.h"
#include "../nusound/nusound_api.h"
#include "numusic_types.h"
#include "sfx_id.h"
#include <string.h>
#include "../nufile/nufpar.h"
#include "../numath/nuvec.h"
i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParPushCom(NUFPAR *parser, void *commands);

struct SFX_GROUP { // size 0x8
    i16 first_sample;
    i16 sample_count;
    i16 cursor;
    i16 unknown_0006;
};

extern "C" {
    extern SFX_GROUP NuSound3Groups[240];
}

extern "C" {
    extern char plathitid[8];
}

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

extern NUFPCOMJMP audioCom[];
extern "C" {
    extern i32 g_sfxFileCount;
}

void fnIfPlatform(NUFPAR *fpar) {
    i32 match = 0;
    NuFParGetWord(fpar);
    while (fpar->word_buf[0] != '\0' && fpar->word_buf[0] != ';') {
        if (NuStrICmp(fpar->word_buf, "WINPC") == 0) {
            match = 1;
        }
        NuFParGetWord(fpar);
    }
    if (!match) {
        NuFParPushCom(fpar, audioCom);
    }
}

extern "C" {
    extern u16 SfxBits[100];
}

extern "C" {
    extern u16 g_globalSfxBits[100];
}

#include <stddef.h>
#include <stdlib.h>
#include "debris_types.h"
#include "../numath/numtx.h"
#include "../numath/numtx_inline_unk.h"
extern NUFPCOMJMP audioCom[2];
extern "C" {
    extern i32 g_numGroups;
}

extern NUFPCOMJMP audioCom[2];
extern NUFPCOMJMP audioCom[2];
