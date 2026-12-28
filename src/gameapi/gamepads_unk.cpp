// from lb1 gameapi/gamepads_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nusound/nusound_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <string.h>
#include "../batman/leveldata_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
i32 GameAudio_GetSfxId(i32 sfx);

void AddSfxIdUnique007846e0(i32 sfx, i32 *list, i32 *count, i32 max) {
    i32 id;
    i32 i;
    if (sfx > -1 && list != 0 && count != 0 && *count < max) {
        id = GameAudio_GetSfxId(sfx);
        if (id != -1) {
            for (i = 0; i < *count; i++) {
                if (list[i] == id) {
                    return;
                }
            }
            list[*count] = id;
            (*count)++;
        }
    }
}

typedef struct OPTIONSSAVE_s {
    u8 pad0[4];
    u8 b4; // 0x04
    u8 b5; // 0x05
    u8 b6; // 0x06
    u8 b7; // 0x07
} OPTIONSSAVE_s;

f32 GameGetMusicVolume(OPTIONSSAVE_s *options) {
    f32 volume = (f32)options->b5 / 10.0f;
    return volume * ((f32)options->b6 / 10.0f);
}

extern f32 chattersfxwait;
void PlaySfx(char *name, nuvec_s *position);

void LevChatterSfx(char *name, nuvec_s *position) {
    if (chattersfxwait <= 0.0f && qrand() < 0x400) {
        PlaySfx(name, position);
        i32 random = qrand();
        chattersfxwait = (f32)random * (1.0f / 65535.0f) * 2.0f + 3.0f;
    }
}

void PlaySfx(char *name, nuvec_s *pos);

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    if (sfx_id != -1 && sfx_ids != 0 && sfx_count != 0 && *sfx_count < max_sfx) {
        for (i32 index = 0; index < *sfx_count; ++index) {
            if (sfx_ids[index] == sfx_id) {
                return;
            }
        }
        sfx_ids[*sfx_count] = sfx_id;
        ++*sfx_count;
    }
}

#include "../nu2api/numath/nuvec4.h"
#include "fadesys_unk.h"
