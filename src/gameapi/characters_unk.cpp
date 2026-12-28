// from lb1 gameapi/characters_unk.cpp

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "anim_unk.h"
#include "apiobject_load.h"
#include "area_unk.h"
#include "customiser_settings_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
#include <string.h>
typedef struct nugscn_s NUGSCN;

typedef struct CHARSCENE_s {
    NUGSCN *scene;      // 0x00
    NUHSPECIAL special; // 0x04
} CHARSCENE;

char IconPath[64] = "stuff\\icons\\";

static NUGSCN **IconScene = 0;

i32 CHARCOUNT = 0;

static CHARSCENE *CharScene_Area = 0;

u32 *g_unk0105b634 = 0;

CHARVARIANT *CharVariants = 0;

i32 CharVariantCount = 0;

void Unk_0080f900(i32 idx) {
    if (idx >= 0 && idx < CHARCOUNT) {
        g_unk0105b634[idx / 32] |= idx & 0x1f;
    }
}

i32 Unk_0080f930(i32 idx) {
    if (idx >= 0 && idx < CHARCOUNT) {
        if ((g_unk0105b634[idx / 32] & idx) & 0x1f) {
            return 1;
        }
    }
    return 0;
}

// from saga legoapi/characters/core/characters.cpp
void CharScenes_Init(VARIPTR *buf, VARIPTR *buf_end) {
    i32 size = CHARCOUNT * sizeof(CHARSCENE);
    CHARSCENE *area = (CHARSCENE *)((buf->addr + 3) & ~3);
    CharScene_Area = area;
    buf->addr = (u32)area + size;
    memset(area, 0, size);
}

// from saga legoapi/menus/screens/gamemenuall.cpp
void IconScenes_Init(char *path, VARIPTR *buf, VARIPTR *buf_end) {
    i32 size = CHARCOUNT * sizeof(NUGSCN *);
    NUGSCN **table = (NUGSCN **)((buf->addr + 3) & ~3);
    IconScene = table;
    buf->addr = (u32)table + size;
    memset(table, 0, size);

    if (path != NULL && NuStrLen(path) < 0x40) {
        NuStrCpy(IconPath, path);
    }
}

// from saga legoapi/menus/screens/gamemenuall.cpp
NUGSCN *IconScene_FindById(i32 id) {
    if (id < 0 || id >= CHARCOUNT) {
        return NULL;
    }
    return IconScene[id];
}

void CharVariants_Init(CHARVARIANT *variants, i32 count) {
    if (variants != NULL && count > 0) {
        CharVariants = variants;
        CharVariantCount = count;
    }
}

i32 CharVariant_Find(char *name) {
    if (CharVariants != NULL) {
        for (i32 i = 0; i < CharVariantCount; i++) {
            if (NuStrICmp(CharVariants[i].name, name) == 0) {
                return i;
            }
        }
    }
    return -1;
}
