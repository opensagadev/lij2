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

struct LEVELSFXENTRY_s {
    nuvec_s position; // 0x00
    i16 id;           // 0x0c
    u8 references;    // 0x0e
    u8 pad0f;
};

typedef struct WORLDINFO_s {
    u8 pad0[0x100];
    variptr_u buffer_start; // 0x100
    variptr_u buffer_ptr;   // 0x104
    variptr_u buffer_end;   // 0x108
    u8 pad10c[0x12c - 0x10c];
    LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x29cc - 0x130];
    struct SOCKSYS_s *sock_sys; // 0x29cc
    u8 pad29d0[0x4824 - 0x29d0];
    LEVELSFXENTRY_s level_sfx[64]; // 0x4824
    i32 level_sfx_count;           // 0x4c24
    u8 pad4c28[0x51ec - 0x4c28];
    struct TECHNO_s *technos; // 0x51ec
    i32 ntechnos;             // 0x51f0
    u8 pad51f4[0x53c8 - 0x51f4];
} WORLDINFO;

struct GAMEAUDIO;

extern GAMEAUDIO *GameAudio;

void PlaySfxById(i32 sfx_id, nuvec_s *position);

struct GruntCharacterData_s;

typedef struct GameObject_s {
    u8 pad00[0x4c - 0x0];
    u32 flags140c;
    u8 pad50[0x19c - 0x50];
    nuvec_s lower_position;
    u8 pad1a8[0x1fc - 0x1a8];
    u8 flags_low;
    u8 pad1fd[0x252 - 0x1fd];
    u8 is_underwater;
    // 0x252
    u8 intersects_water;
    u8 pad254[0x257 - 0x254];
    u8 b257;
    u8 pad258[0x871 - 0x258];
    char sock_id;
    u8 pad872[0x896 - 0x872];
    u16 yrot;
    u8 pad898[0x9db - 0x898];
    char b9db;
    u8 pad9dc[0x1cfc - 0x9dc];
    u32 flags1414;
    u8 pad1d00[0x1fd0 - 0x1d00];
    GruntCharacterData_s *character;
    u8 pad1fd4[0x218b - 0x1fd4];
    // 0x253
    u8 b254;
    u8 pad218c[0x221c - 0x218c];
    nuvec_s pos80; // 0x1414
} GameObject_s;

void PlaySfxById(i32 sfx_id, nuvec_s *position);

struct GAMEAUDIO {
    i32 (*override_footstep_fn)(GameObject_s *, i32);
    i32 (*check_reverb_fn)(void);
    u8 pad08[0xc - 0x8];
    i16 sfx_ids[201];
};

extern GAMEAUDIO *GameAudio;

extern nuvec_s APIObjectZeroMomentumPC;

void AddLevSfx(WORLDINFO_s *world, nuvec_s *position, char *name, i32 sfx) {
    if (sfx == -1) {
        if (name == 0) {
            return;
        }
        sfx = g_unk01096610->GetSfxId(name);
        if (sfx == -1) {
            return;
        }
    }
    i32 index;
    for (index = 0; index < world->level_sfx_count; index++) {
        if (world->level_sfx[index].id == sfx) {
            break;
        }
    }
    if (index < world->level_sfx_count) {
        if (world->level_sfx[index].references < 0xff) {
            world->level_sfx[index].references++;
        }
        return;
    }
    if (world->level_sfx_count < 64) {
        if (position != 0) {
            world->level_sfx[world->level_sfx_count].position = *position;
        } else {
            world->level_sfx[world->level_sfx_count].position = APIObjectZeroMomentumPC;
        }
        world->level_sfx[world->level_sfx_count].id = (i16)sfx;
        world->level_sfx[world->level_sfx_count].references = 1;
        world->level_sfx_count++;
    }
}

struct GruntGameCharacter_s {
    u8 pad00[0x1a0 - 0x0];
    i16 sfx_die;
    u8 pad1a2[0x1a4 - 0x1a2];
    // 0x1a2
    i16 sfx_doomed;
    // 0x1a4
    i16 sfx_grunt;
    u8 pad1a8[0x1ba - 0x1a8];
    i16 s1ba;
    // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
    i16 s1bc;
    // 0x1bc
    i16 s1be;
    // 0x1be
    i16 s1c0;
    u8 pad1c4[0x204 - 0x1c4];
    u32 flags13c;
    u8 pad208[0x218 - 0x208];
    u32 flags14c;
    u8 pad21c[0x28c - 0x21c];
    // 0x1a0
    i16 sfx_hurt; // 0x1c0
};

struct GruntCharacterData_s {
    u8 pad00[0x10 - 0x0];
    u32 model_flags;
    u8 pad14[0x2c - 0x14];
    GruntGameCharacter_s *game_character; // 0x24
};

extern void (*ExtraHurtSfxFn)(GameObject_s *object);

void PlayHurtSfx(GameObject_s *object) {
    if ((object->flags_low & 0x80) || (object->flags140c & 0x100) || object->b254) {
        GruntCharacterData_s *character = object->character;
        GruntGameCharacter_s *game_character = character->game_character;
        i16 configured_sfx = game_character->sfx_hurt;
        i32 sfx;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x20000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x20000))) {
            sfx = configured_sfx;
        } else if (character->model_flags & 0x40000000) {
            sfx = GameAudio->sfx_ids[0x22];
        } else {
            if ((character->model_flags & 0x4002010) || (game_character->flags14c & 0x400)) {
                goto extra;
            }
            if (object->flags1414 & 0x20000) {
                sfx = GameAudio->sfx_ids[0x23];
            } else {
                sfx = GameAudio->sfx_ids[0x24];
            }
        }
        if (sfx != -1) {
            PlaySfxById(sfx, &object->pos80);
        }
    extra:
        if (ExtraHurtSfxFn != 0) {
            ExtraHurtSfxFn(object);
        }
    }
}

void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx_count) {
    if (sfx_ids != 0 && sfx_count != 0 && *sfx_count < max_sfx_count) {
        i32 sfx_id = g_unk01096610->GetSfxId(sfx_name);
        if (sfx_id != -1) {
            for (i32 i = 0; i < *sfx_count; i++) {
                if (sfx_ids[i] == sfx_id) {
                    return;
                }
            }
            sfx_ids[*sfx_count] = sfx_id;
            ++*sfx_count;
        }
    }
}

typedef struct TECHNO_s {
    u8 pad0[0x83];
    u8 target_mode; // 0x83
    u8 pad84[0xb8 - 0x84];
    GameObject_s *controlled_object; // 0xb8
    u8 padbc[0xcc - 0xbc];
} TECHNO;

extern GAMEAUDIO *GameAudio;

extern GAMEAUDIO *GameAudio;

extern GAMEAUDIO *GameAudio;
