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

typedef struct CHARACTERDATA {
    u8 pad00[0x8 - 0x0];
    // 0x04
    char *dir;
    u8 pad0c[0x10 - 0xc];
    u32 model_flags;
    u8 pad14[0x16 - 0x14];
    i16 level_index;
    // 0x08
    char *file;
    // 0x18
    void *animate_fn;
    // 0x1c
    void *draw_fn;
    // 0x16
    void *move_fn;
    u8 pad28[0x48 - 0x28];
} CHARACTERDATA;

struct GAMECHARACTERDATA_s;

struct HOSEMTL_s {
    u8 pad0[0x40];
    u32 attrib_lo : 4; // 0x40
    u32 attrib_4 : 8;
    u32 alpha_mode : 2; // 0x40 bits 12-13
    u32 attrib_14 : 2;  // 0x40 bits 14-15
    u32 attrib_hi : 16;
    u8 pad44[0x54 - 0x44];
    f32 r; // 0x54
    f32 g; // 0x58
    f32 b; // 0x5c
    u8 pad60[0x70 - 0x60];
    f32 alpha; // 0x70
    u16 tid;   // 0x74
};

extern f32 g_unk00963fb0;

extern HOSEMTL_s *g_hoseMtl;

extern CHARACTERDATA *CDataList;

extern GAMECHARACTERDATA_s *GCDataList;

typedef struct CHARLAYER_s {
    char name[0x18];
    i16 mask_bit;        // 0x18
    i16 hierarchy_layer; // 0x1a
} CHARLAYER;

typedef struct GCDATA_s {
    u8 pad00[0x4 - 0x0];
    CHARLAYER *layers;
    // 0x04
    char *layer_lookup;
    u8 pad0c[0x14 - 0xc];
    u32 icon_special[3];
    u8 pad20[0x204 - 0x20];
    u32 flags13c;
    // 0x13c
    u32 abilities;
    u8 pad20c[0x210 - 0x20c];
    // 0x140
    u32 flags144;
    u8 pad214[0x23c - 0x214];
    u8 layer_count;
    u8 pad23d[0x332 - 0x23d];
    i8 movement_type;
    u8 pad_end[0x64];
} GCDATA;

i32 CharIDFromName(char *name) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (NuStrICmp(CDataList[i].file, name) == 0) {
            return i;
        }
    }

    return -1;
}

extern "C" NUGSCN *NuGScnRead(VARIPTR *buf, VARIPTR buf_end, char *path);

i32 NuSpecialFind(NUGSCN *scene, NUHSPECIAL *out, char *name, i32 flags);

// Static here (scene in ecx); the Mac name.
static void CharScene_Load(i32 id, CHARSCENE *scene, VARIPTR *buf, VARIPTR buf_end) {
    char path[128];
    NUGSCN *gscn;

    NuSPrintf(path, "chars\\%s\\%s.gsc", CDataList[id].dir, CDataList[id].file);
    gscn = NuGScnRead(buf, buf_end, path);
    scene->scene = gscn;
    if (gscn != NULL) {
        NuSpecialFind(gscn, &scene->special, CDataList[id].file, 1);
    }
}

typedef struct CUTSCENESYS_s {
    u8 pad0[8];
    u32 *character_flags; // 0x08, bit per character
} CUTSCENESYS;

typedef struct CSWORLD_s {
    u8 pad00[0x104 - 0x0];
    VARIPTR giz_buffer;
    // 0x104
    VARIPTR giz_buffer_end;
    u8 pad10c[0x208 - 0x10c];
    CHARSCENE *character_scenes;
    u8 pad20c[0x338 - 0x20c];
    CUTSCENESYS *cutscene_sys;
    u8 pad33c[0x2af4 - 0x33c]; // 0x2af0
} CSWORLD;

// Batman's form of saga legoapi/characters/core/characters.cpp
void CharScenes_LevelLoad(CSWORLD *world) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        world->character_scenes[i].scene = NULL;
        if ((CharScene_Area == NULL || CharScene_Area[i].scene == NULL) && (((GCDATA *)GCDataList)[i].flags144 & 0x400) &&
            world->cutscene_sys != NULL && (world->cutscene_sys->character_flags[i / 32] & (1 << (i & 31)))) {
            CharScene_Load(i, &world->character_scenes[i], &world->giz_buffer, world->giz_buffer_end);
        }
    }
}

i32 NuSpecialExistsFn(NUHSPECIAL *sp);

i32 NuSpecialDrawAt(NUHSPECIAL *sp, struct numtx_s *mtx);

void NuGScnRemove(nugscn_s *obj_);

struct CharSysView {
    char pad0[0x10];
    i32 count;
    char pad14[4];
    char *chars;
};

struct APICHARSYS_s;

extern APICHARSYS_s *apicharsys;

i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);

void CharScenes_AreaLoad(u8 *list, VARIPTR *buf, VARIPTR buf_end) {
    if (CharScene_Area == NULL) {
        return;
    }
    for (i32 i = 0; i < ((CharSysView *)apicharsys)->count; i++) {
        i32 id = *(i16 *)(((CharSysView *)apicharsys)->chars + i * 0x6c);
        if (CharScene_Area[id].scene == NULL && (((GCDATA *)GCDataList)[id].flags144 & 0x400)) {
            if (InModelList((APICHARACTERMODELLIST_s *)list, id, &i) != 0 && list[i * 4 + 2] != 0) {
                CharScene_Load(id, &CharScene_Area[id], buf, buf_end);
            }
        }
    }
}

// from saga legoapi/characters/core/characters.cpp
NUHSPECIAL *CharScene_FindHSpecial(struct WORLDINFO_s *world_, i32 id) {
    CSWORLD *world = (CSWORLD *)world_;
    NUHSPECIAL *special;
    if (CharScene_Area != NULL && CharScene_Area[id].scene != NULL) {
        special = &CharScene_Area[id].special;
    } else if (world->character_scenes[id].scene != NULL) {
        special = &world->character_scenes[id].special;
    } else {
        special = NULL;
    }
    if (special != NULL && NuSpecialExistsFn(special) == 0) {
        special = NULL;
    }
    return special;
}

// from saga legoapi/characters/core/characters.cpp
void CharScene_Draw(CSWORLD *world, i32 id, struct numtx_s *mtx, struct numtx_s *reflection_mtx) {
    NUHSPECIAL *special = CharScene_FindHSpecial((struct WORLDINFO_s *)world, id);
    if (special != NULL) {
        if (mtx != NULL) {
            NuSpecialDrawAt(special, mtx);
        }
        if (reflection_mtx != NULL) {
            NuSpecialDrawAt(special, reflection_mtx);
        }
    }
}

void CharScenes_LevelDump(CSWORLD *world) {
    if (world->character_scenes != NULL) {
        for (i32 i = 0; i < CHARCOUNT; i++) {
            if (world->character_scenes[i].scene != NULL) {
                NuGScnRemove(world->character_scenes[i].scene);
            }
            world->character_scenes[i].scene = NULL;
        }
    }
}

// from saga legoapi/characters/core/characters.cpp
void CharScenes_AreaDump() {
    CHARSCENE *area = CharScene_Area;
    if (area == NULL) {
        return;
    }
    for (i32 i = 0; i < CHARCOUNT; ++i) {
        if (area[i].scene != NULL) {
            NuGScnRemove(area[i].scene);
            area = CharScene_Area;
        }
        area[i].scene = NULL;
    }
}

struct WORLDINFO_s;

// Batman's form of saga legoapi/characters/motion/move.cpp: one loop, every
// test optional.
void SetMoveAndAnimateFunctions(u32 model_flag_mask, u32 model_flag_value, u32 game_flag_mask, u32 game_flag_value, i32 movement_type,
                                void *move_function, void *animate_function, void *draw_function) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if ((model_flag_mask == 0 || (CDataList[i].model_flags & model_flag_mask) == model_flag_value) &&
            (game_flag_mask == 0 || (((GCDATA *)GCDataList)[i].flags13c & game_flag_mask) == game_flag_value) &&
            (movement_type == -1 || ((GCDATA *)GCDataList)[i].movement_type == movement_type)) {
            if (move_function != 0) {
                CDataList[i].move_fn = move_function;
            }
            if (animate_function != 0) {
                CDataList[i].animate_fn = animate_function;
            }
            if (draw_function != 0) {
                CDataList[i].draw_fn = draw_function;
            }
        }
    }
}

i32 Collection_Got(i32 id);

i32 Ability_InModelList(APICHARACTERMODELLIST_s *list, u32 ability, i32 *index) {
    if (list != NULL) {
        i32 i = 0;
        for (; list->model_id != -1; list++, i++) {
            if ((((GCDATA *)GCDataList)[list->model_id].abilities & ability) == ability && Collection_Got(list->model_id)) {
                if (index != NULL) {
                    *index = i;
                }
                return 1;
            }
        }
    }
    return 0;
}

// Inlined into ExtraModels_MakeList, emitted all the same.
static i32 IdInList(i32 id, i16 *list, i32 count) {
    for (i32 i = 0; i < count; i++) {
        if (list[i] == id) {
            return 1;
        }
    }
    return 0;
}

struct numtx_s;

struct HOSECHARDATA_s {
    u8 pad00[0x308 - 0x0];
    u8 hose_locator; // 0x204, 0xff = none
};

extern "C" void NuRndrCurve(f32 *points, i32 count, i32 a, f32 b, f32 c, HOSEMTL_s *material, u32 colour, f32 d);

void DrawHoseEx(HOSECHARDATA_s *data, numtx_s *mtx, HOSEMTL_s *mtl, f32 width) {
    nuvec_s in[4];
    __declspec(align(16)) f32 out[4][4];
    i8 *loc;
    i32 n;
    i32 i;
    if (data != 0 && mtx != 0 && !(width < 1.0f)) {
        if (mtl == 0) {
            mtl = g_hoseMtl;
        }
        loc = (i8 *)&data->hose_locator;
        if (loc[0] != -1) {
            n = 0;
            for (i = 0; i < 4; i++) {
                i32 ix = loc[i];
                if (ix != -1) {
                    in[n] = *(nuvec_s *)((u8 *)mtx + ix * 0x40 + 0x30);
                    n++;
                }
            }
            if (n >= 3) {
                for (i = 0; i < n; i++) {
                    nuvec_s *p = &in[i];
                    f32 *o = out[i];
                    o[0] = p->x;
                    o[1] = p->y;
                    o[2] = p->z;
                    o[3] = 1.0f;
                }
                NuRndrCurve(out[0], n, 3, 10.0f, g_unk00963fb0, mtl, -1, 0.0f);
            }
        }
    }
}
