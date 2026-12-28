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

extern "C" i32 GroupBuffer_MakeGroup(i32 sfx_id);

typedef struct SoundGroup {
    i16 first_sample;
    i16 sample_count;
    i16 field_0x4;
    i16 field_0x6;
} SoundGroup;

struct SFX_GROUP { // size 0x8
    i16 first_sample;
    i16 sample_count;
    i16 cursor;
    i16 unknown_0006;
};

extern "C" {
    extern SFX_GROUP NuSound3Groups[240];
}

extern "C" i16 NuSound3GroupSampleIds[1200];
extern "C" i32 g_lenGroupBuffer;
extern "C" {
    extern char plathitid[8];
}

extern "C" {
    extern i32 g_sfxFileCount;
}

// keyword "Group" in table 0x0095da20
void fnAudioGroup(NUFPAR *fpar) {
    i32 first = 1;
    i32 group_id = -1;

    while (NuFParGetWord(fpar) != 0) {
        i32 sfx_id = g_unk01096610->GetSfxId(fpar->word_buf);
        if (first) {
            if (sfx_id == -1) {
                return;
            }
            group_id = GroupBuffer_MakeGroup(sfx_id);
            first = 0;
        } else {
            sfx_id = g_unk01096610->GetSfxId(fpar->word_buf);
            if (sfx_id != -1 && g_lenGroupBuffer != 1200) {
                NuSound3GroupSampleIds[g_lenGroupBuffer++] = sfx_id;
                ((SoundGroup *)NuSound3Groups)[group_id].sample_count++;
                ((SoundGroup *)NuSound3Groups)[group_id].field_0x4 = 0;
            }
        }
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
extern "C" {
    extern i32 g_numGroups;
}
