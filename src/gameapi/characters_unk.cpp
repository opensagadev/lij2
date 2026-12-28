// from lb1 gameapi/characters_unk.cpp

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nufile/nufpar.h"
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

// Indy 2's memory manager, through which the operator deletes here go.
struct MemoryManager {
    void Free(void *block, i32 size, i32 unk);
};

extern MemoryManager *g_unk00f125e4;

// A loaded icon scene, kept so that two characters can share it.
struct IconSceneNode {
    IconSceneNode *next; // 0x00
    u8 pad4[0xc - 4];
    NUGSCN *scene; // 0x0c

    ~IconSceneNode();
    static void operator delete(void *block);
};

struct IconSceneList {
    IconSceneNode *head; // 0x00
    IconSceneNode *tail; // 0x04
    i32 count;           // 0x08

    IconSceneNode *Find(char *path);
    IconSceneNode *Add(char *path, NUGSCN *scene);
    void Clear();
};

extern IconSceneList g_unk0105b650;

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

struct GameObject_s;

struct PanelObject {
    u8 pad0[0x1ec8];
    i16 model_id; // 0x1ec8
};

// A character that is drawn on the panel as a model instead of an icon.
struct PanelCharacter {
    u8 pad0[4];
    PanelObject *object; // 0x04
    u8 pad8[0x20 - 8];

    i32 GetModelId() {
        return object != NULL ? object->model_id : -1;
    }

    void Draw(f32 x, f32 y, f32 scale_x, f32 scale_y, f32 alpha);
};

void CharacterBitsClear() {
    memset(g_unk0105b634, 0, 0x40);
}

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
    u8 pad00[0x4 - 0x0];
    i16 id; // 0x04
    u8 pad06[0x10 - 0x6];
    u32 model_flags;
    // 0x04
    char *dir;
    // 0x08
    char *file;
    u8 pad1c[0x1e - 0x1c];
    i16 level_index; // 0x1e
    // 0x16
    void *move_fn;
    // 0x18
    void *animate_fn;
    // 0x1c
    void *draw_fn;
    u8 pad2c[0x48 - 0x2c];
} CHARACTERDATA;

struct GAMECHARACTERDATA_s;

struct HOSEMTL_s {
    u8 pad0[0x494];
    u8 pad494[2];
    u8 attrib_16 : 4; // 0x496
    u8 attrib_20 : 4;
    u8 attrib_24 : 4; // 0x497
    u8 alpha_mode : 2;
    u8 attrib_30 : 2;
    u8 pad498[0x4a8 - 0x498];
    f32 r; // 0x4a8
    f32 g; // 0x4ac
    f32 b; // 0x4b0
    u8 pad4b4[0x4c4 - 0x4b4];
    f32 alpha; // 0x4c4
    i32 tid;   // 0x4c8
};

struct numtl_s;

numtl_s *NuMtlCreate(i32 count);

void NuMtlUpdate(numtl_s *mtl);

extern f32 g_unk00963fb0;

extern HOSEMTL_s *g_hoseMtl;

extern HOSEMTL_s *g_hoseMtlTextured;

extern i32 g_hoseUseCharTexture;

extern CHARACTERDATA *CDataList;

extern GAMECHARACTERDATA_s *GCDataList;

typedef struct CHARLAYER_s {
    char name[0x18];
    i16 mask_bit;        // 0x18
    i16 hierarchy_layer; // 0x1a
} CHARLAYER;

struct GCEXTRA_s {
    u8 pad0[0x2cc];
    i16 model_id; // 0x2cc
};

typedef struct GCDATA_s {
    u8 pad00[0x4 - 0x0];
    CHARLAYER *layers;
    // 0x04
    char *layer_lookup;
    u32 icon_special[3]; // 0x0c
    u8 pad18[0x204 - 0x18];
    u32 flags13c;
    // 0x13c
    u32 abilities;
    u8 pad20c[0x210 - 0x20c];
    // 0x140
    u32 flags144;
    u32 flags214;
    u8 pad218[0x21c - 0x218];
    u32 flags21c;
    u8 pad220[0x23c - 0x220];
    u8 layer_count;
    u8 pad23d[0x27c - 0x23d];
    i16 extra_model; // 0x27c
    u8 pad27e[0x332 - 0x27e];
    i8 movement_type;
    u8 pad333[0x368 - 0x333];
    i16 extra_model_368; // 0x368
    u8 pad36a[0x370 - 0x36a];
    GCEXTRA_s *extra; // 0x370
    u8 pad374[0x398 - 0x374];
} GCDATA;

struct CharSysEntry {
    i16 model_id; // 0x00
    u8 pad2[8 - 2];
};

struct CharSysView {
    u8 pad0[0xc];
    i32 count;           // 0x0c
    CharSysEntry *chars; // 0x10
    u8 pad14[0x18 - 0x14];
    CHARACTERDATA *characters; // 0x18
};

struct APICHARSYS_s;

extern APICHARSYS_s *apicharsys;

i32 CharIDFromName(char *name) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (NuStrICmp(CDataList[i].file, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Indy 2 takes the character system to look in; NULL is the game's own.
CHARACTERDATA *CDataFromName(CharSysView *sys, char *name) {
    if (sys == NULL) {
        sys = (CharSysView *)apicharsys;
    }
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (NuStrICmp(sys->characters[i].file, name) == 0) {
            return &sys->characters[i];
        }
    }
    return NULL;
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

i32 NuSpecialDrawAt(NUHSPECIAL *sp, struct numtx_s *mtx, i32 unk);

void NuGScnRemove(nugscn_s *obj_);

i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);

// A named span of time for the profiler.
void FUN_005f08d0(char *name);

void FUN_005f08e0();

void CharScenes_AreaLoad(u8 *list, VARIPTR *buf, VARIPTR buf_end) {
    if (CharScene_Area == NULL) {
        return;
    }
    FUN_005f08d0("CharScenes_AreaLoad");
    for (i32 i = 0; i < ((CharSysView *)apicharsys)->count; i++) {
        i32 id = ((CharSysView *)apicharsys)->chars[i].model_id;
        if (CharScene_Area[id].scene == NULL && (((GCDATA *)GCDataList)[id].flags144 & 0x400)) {
            if (InModelList((APICHARACTERMODELLIST_s *)list, id, &i) != 0 && list[i * 4 + 2] != 0) {
                CharScene_Load(id, &CharScene_Area[id], buf, buf_end);
            }
        }
    }
    FUN_005f08e0();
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
            NuSpecialDrawAt(special, mtx, 0);
        }
        if (reflection_mtx != NULL) {
            NuSpecialDrawAt(special, reflection_mtx, 0);
        }
    }
}

void CharScenes_LevelDump(CSWORLD *world) {
    if (world->character_scenes != NULL) {
        for (i32 i = 0; i < CHARCOUNT; i++) {
            NUGSCN *scene = world->character_scenes[i].scene;
            if (scene != NULL) {
                NuGScnRemove(scene);
                world->character_scenes[i].scene = NULL;
            }
        }
    }
}

// from saga legoapi/characters/core/characters.cpp
void CharScenes_AreaDump() {
    if (CharScene_Area != NULL) {
        for (i32 i = 0; i < CHARCOUNT; i++) {
            if (CharScene_Area[i].scene != NULL) {
                NuGScnRemove(CharScene_Area[i].scene);
                CharScene_Area[i].scene = NULL;
            }
        }
    }
}

struct WORLDINFO_s;

// Batman's form of saga legoapi/characters/motion/move.cpp: one loop, every
// test optional.
typedef struct ICONLISTENT_s {
    i16 id;
    u8 enabled; // 0x02
    u8 pad3;
} ICONLISTENT;

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 plane);

char *LevelObject_FindNameFromIndex(i32 index);

void IconScenes_Load(ICONLISTENT *list, i32 unused, VARIPTR *buf, VARIPTR *buf_end) {
    char name[0x60];
    char hat[0x40];
    char path[0x100];

    if (list == NULL || IconScene == NULL) {
        return;
    }
    i32 plane = NuMtlSetCurrentRenderPlane(0);
    i32 id = list->id;
    while (id != -1) {
        i32 object;
        if (IconScene[id] == NULL && list->enabled != 0 && (object = CDataList[id].level_index) != -1) {
            memset(((GCDATA *)GCDataList)[id].icon_special, 0, 12);
            NuStrCpy(name, LevelObject_FindNameFromIndex(object));
            NuStrCpy(path, IconPath);
            NuStrCat(path, name);
            NuStrCat(path, ".gsc");
            IconSceneNode *node = g_unk0105b650.Find(path);
            if (node == NULL) {
                NUGSCN *scene = NuGScnRead(buf, *buf_end, path);
                if (scene != NULL) {
                    node = g_unk0105b650.Add(path, scene);
                }
            }
            if (node != NULL) {
                IconScene[id] = node->scene;
            }
            if (IconScene[id] != NULL) {
                char *base = NuStrIStr(name, "icon_") == name ? name + 5 : name;
                NuStrCpy(hat, "hat_");
                NuStrCat(hat, base);
                NuSpecialFind(IconScene[id], (NUHSPECIAL *)((GCDATA *)GCDataList)[id].icon_special, hat, 1);
            }
        }
        list++;
        id = list->id;
    }
    NuMtlSetCurrentRenderPlane(plane);
}

struct LEVELOBJECTTAB_s {
    u32 kind;
    char *name; // 0x04
};

struct LEVELOBJECT;

extern LEVELOBJECT *ObjTabList;

extern i32 LEVELOBJECTCOUNT;

// The names of the character's level object, and of the one after it.
i32 FUN_00810010(i32 id, char **object, char **next) {
    if (object != NULL) {
        *object = NULL;
    }
    if (next != NULL) {
        *next = NULL;
    }
    if (id < 0 || id >= CHARCOUNT || ObjTabList == NULL) {
        return 0;
    }
    i32 index = CDataList[id].level_index;
    if (index >= 0 && index < LEVELOBJECTCOUNT) {
        *object = ((LEVELOBJECTTAB_s *)ObjTabList)[index].name;
        if (next != NULL) {
            index++;
            if (index < LEVELOBJECTCOUNT) {
                *next = ((LEVELOBJECTTAB_s *)ObjTabList)[index].name;
            }
        }
    }
    return 1;
}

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

i32 Collection_Got(i32 id, i32 unk);

i32 Ability_InModelList(APICHARACTERMODELLIST_s *list, u32 ability, i32 *index) {
    if (list != NULL) {
        i32 i = 0;
        for (; list->model_id != -1; list++, i++) {
            if ((((GCDATA *)GCDataList)[list->model_id].abilities & ability) == ability && Collection_Got(list->model_id, -1)) {
                if (index != NULL) {
                    *index = i;
                }
                return 1;
            }
        }
    }
    return 0;
}

// The first collected character of the system that has all of these abilities.
CharSysEntry *FUN_008101d0(u32 abilities) {
    for (i32 i = 0; i < ((CharSysView *)apicharsys)->count; i++) {
        i32 id = ((CharSysView *)apicharsys)->chars[i].model_id;
        if (Collection_Got(id, -1) && (((GCDATA *)GCDataList)[id].abilities & abilities) == abilities) {
            return &((CharSysView *)apicharsys)->chars[i];
        }
    }
    return NULL;
}

i32 qrand();

// A random collected character with these abilities that is not in the list.
i32 FUN_00810240(u32 abilities, APICHARACTERMODELLIST_s *list, i32 only_new) {
    i16 ids[500];
    i32 count = 0;
    GCDATA *data = (GCDATA *)GCDataList;
    for (i32 i = 0; i < CHARCOUNT; i++, data++) {
        if (list != NULL && InModelList(list, i, NULL) != 0) {
            continue;
        }
        if (only_new != 0 && FUN_008101d0(abilities) != NULL) {
            continue;
        }
        if ((data->abilities & abilities) != abilities) {
            continue;
        }
        if (Collection_Got(i, -1) == 0) {
            continue;
        }
        if (count < 500) {
            ids[count++] = i;
        }
    }
    if (count > 0) {
        if (count > 1) {
            return ids[qrand() / (0xffff / count + 1)];
        }
        return ids[0];
    }
    return -1;
}

// The wanted character if it is collected and has these abilities, else the first that does.
i32 FUN_00810330(u32 abilities, i32 wanted) {
    i16 ids[500];
    i32 count = 0;
    GCDATA *data = (GCDATA *)GCDataList;
    for (i32 i = 0; i < CHARCOUNT; i++, data++) {
        if ((abilities & data->abilities) == abilities && Collection_Got(i, -1) != 0 && count < 500) {
            ids[count++] = i;
        }
    }
    if (count > 0) {
        if (count > 1) {
            for (i32 i = 0; i < CHARCOUNT; i++) {
                if (wanted == ids[i]) {
                    return ids[i];
                }
            }
        }
        return ids[0];
    }
    return -1;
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

void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count, EXTRAMODEL *extra, i16 *out, i32 max) {
    i32 n;
    i32 i;
    i16 id;

    if (models == NULL || count < 1 || extra == NULL || out == NULL || max < 2) {
        return;
    }
    n = 0;
    while (n < max - 1) {
        if (extra->required == NULL && extra->type == -1) {
            break;
        }
        if (extra->list != NULL && (id = *extra->list) != -1 && !IdInList(id, out, n)) {
            if (extra->required != NULL) {
                if (*extra->required != -1) {
                    for (i = 0; i < count; i++) {
                        if (models[i].model_id == *extra->required) {
                            out[n++] = id;
                            break;
                        }
                    }
                }
            } else {
                for (i = 0; i < count; i++) {
                    if (((GCDATA *)GCDataList)[models[i].model_id].movement_type == extra->type) {
                        out[n++] = id;
                        break;
                    }
                }
            }
        }
        extra++;
    }
    out[n] = -1;
}

extern EXTRAMODEL *g_unk00ec8bcc;

extern i16 *g_unk0105b62c;

// Copies the table and adds what each character's own settings ask for.
void FUN_008105b0(EXTRAMODEL *table, VARIPTR *buf) {
    i32 n = 0;
    g_unk00ec8bcc = (EXTRAMODEL *)((buf->addr + 3) & ~3);
    while (table->required != NULL || table->type != -1) {
        EXTRAMODEL *out = &g_unk00ec8bcc[n++];
        *out = *table++;
    }
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (((GCDATA *)GCDataList)[i].extra != NULL && ((GCDATA *)GCDataList)[i].extra->model_id != -1) {
            g_unk00ec8bcc[n].required = &CDataList[i].id;
            g_unk00ec8bcc[n].type = -1;
            g_unk00ec8bcc[n].list = &((GCDATA *)GCDataList)[i].extra->model_id;
            n++;
        }
        if (((GCDATA *)GCDataList)[i].extra_model != 0 && ((GCDATA *)GCDataList)[i].extra_model != -1) {
            g_unk00ec8bcc[n].required = &CDataList[i].id;
            g_unk00ec8bcc[n].type = -1;
            g_unk00ec8bcc[n].list = &((GCDATA *)GCDataList)[i].extra_model;
            n++;
        }
        if ((((GCDATA *)GCDataList)[i].flags214 & 0x200) && ((GCDATA *)GCDataList)[i].extra_model_368 != -1) {
            g_unk00ec8bcc[n].required = &CDataList[i].id;
            g_unk00ec8bcc[n].type = -1;
            g_unk00ec8bcc[n].list = &((GCDATA *)GCDataList)[i].extra_model_368;
            n++;
        }
        if ((((GCDATA *)GCDataList)[i].flags21c & 0x4000000) && g_unk0105b62c != NULL && *g_unk0105b62c != -1) {
            g_unk00ec8bcc[n].required = &CDataList[i].id;
            g_unk00ec8bcc[n].type = -1;
            g_unk00ec8bcc[n].list = g_unk0105b62c;
            n++;
        }
    }
    g_unk00ec8bcc[n].required = NULL;
    g_unk00ec8bcc[n].type = -1;
    g_unk00ec8bcc[n].list = NULL;
    buf->addr = (u32)&g_unk00ec8bcc[n + 1];
}

struct numtx_s;

struct HOSECHARDATA_s {
    u8 pad00[0x308 - 0x0];
    u8 hose_locator; // 0x204, 0xff = none
};

extern "C" void NuRndrCurve(f32 *points, i32 count, i32 a, f32 b, f32 c, f32 d, HOSEMTL_s *material, u32 colour, f32 e, f32 f, f32 g);

void initHose() {
    g_hoseMtl = (HOSEMTL_s *)NuMtlCreate(1);
    g_hoseMtl->r = 1.0f;
    g_hoseMtl->g = 1.0f;
    g_hoseMtl->b = 1.0f;
    g_hoseMtl->alpha_mode = 2;
    g_hoseMtl->attrib_30 = 0;
    g_hoseMtl->alpha = 1.0f;
    g_hoseMtl->attrib_16 = 0;
    NuMtlUpdate((numtl_s *)g_hoseMtl);
    g_hoseMtlTextured = (HOSEMTL_s *)NuMtlCreate(1);
}

// Moves the bosses to the front.
void FUN_00810870(APICHARACTERMODELLIST_s *list, i32 count) {
    APICHARACTERMODELLIST_s copy[80];
    i32 i;
    i32 n;
    memcpy(copy, list, count * sizeof(APICHARACTERMODELLIST_s));
    n = 0;
    for (i = 0; i < count; i++) {
        if (copy[i].flags & 0x10) {
            list[n++] = copy[i];
        }
    }
    for (i = 0; i < count; i++) {
        if (!(copy[i].flags & 0x10)) {
            list[n++] = copy[i];
        }
    }
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

// Reads which characters a level needs: the players, the ones that live there, and the ones of its cutscenes and replay.
void FUN_008108f0(char *name, char *text, i32 size, VARIPTR *buf, VARIPTR *buf_end, APICHARACTERMODELLIST_s **players,
                  APICHARACTERMODELLIST_s **residents, APICHARACTERMODELLIST_s **cutscene, APICHARACTERMODELLIST_s **replay) {
    APICHARACTERMODELLIST_s player_list[32];
    APICHARACTERMODELLIST_s resident_list[64];
    APICHARACTERMODELLIST_s cutscene_list[64];
    APICHARACTERMODELLIST_s replay_list[64];
    i32 player_count;
    i32 resident_count;
    i32 cutscene_count;
    i32 replay_count;
    i32 id;

    NUFPAR *parser = NuFParCreateMem(name, text, size);
    if (parser == NULL) {
        return;
    }
    player_list[0].model_id = -1;
    player_count = 0;
    resident_list[0].model_id = -1;
    resident_count = 0;
    cutscene_list[0].model_id = -1;
    cutscene_count = 0;
    replay_list[0].model_id = -1;
    replay_count = 0;
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0) {
            continue;
        }
        if (NuStrICmp(parser->word_buf, "character") == 0) {
            if (NuFParGetWord(parser) != 0 && (id = CharIDFromName(parser->word_buf)) != -1 && NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "player") == 0) {
                    player_list[player_count].model_id = id;
                    player_list[player_count].load = 1;
                    player_list[player_count].flags = 4;
                    player_count++;
                } else if (NuStrICmp(parser->word_buf, "resident") == 0) {
                    resident_list[resident_count].model_id = id;
                    resident_list[resident_count].load = 1;
                    resident_list[resident_count].flags = 0;
                    while (NuFParGetWord(parser) != 0) {
                        if (NuStrICmp(parser->word_buf, "expendable") == 0) {
                            resident_list[resident_count].flags |= 1;
                        } else if (NuStrICmp(parser->word_buf, "boss") == 0) {
                            resident_list[resident_count].flags |= 0x10;
                        }
                    }
                    resident_count++;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "cutscene_character") == 0) {
            if (NuFParGetWord(parser) != 0 && (id = CharIDFromName(parser->word_buf)) != -1) {
                cutscene_list[cutscene_count].model_id = id;
                cutscene_list[cutscene_count].load = 0;
                cutscene_list[cutscene_count].flags = 0;
                cutscene_count++;
            }
        } else if (NuStrICmp(parser->word_buf, "replay_character") == 0) {
            if (replay_count < 64 && NuFParGetWord(parser) != 0 && (id = CharIDFromName(parser->word_buf)) != -1 &&
                InModelList(replay_list, id, NULL) == 0 && NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "player") == 0) {
                    replay_list[replay_count].load = 1;
                    replay_list[replay_count].flags = 4;
                    replay_list[replay_count].model_id = id;
                    replay_count++;
                    replay_list[replay_count].model_id = -1;
                } else if (NuStrICmp(parser->word_buf, "resident") == 0) {
                    replay_list[replay_count].load = 1;
                    replay_list[replay_count].flags = 0;
                    replay_list[replay_count].model_id = id;
                    replay_count++;
                    replay_list[replay_count].model_id = -1;
                } else if (NuStrICmp(parser->word_buf, "cutscene") == 0) {
                    replay_list[replay_count].load = 0;
                    replay_list[replay_count].flags = 0x40;
                    replay_list[replay_count].model_id = id;
                    replay_count++;
                    replay_list[replay_count].model_id = -1;
                }
            }
        }
    }
    NuFParDestroy(parser);
    if (*players == NULL && player_count > 0) {
        *players = (APICHARACTERMODELLIST_s *)buf->addr;
        memcpy(*players, player_list, player_count * sizeof(APICHARACTERMODELLIST_s));
        (*players)[player_count].model_id = -1;
        buf->addr = (u32) & (*players)[player_count + 1];
    }
    if (*residents == NULL && resident_count > 0) {
        *residents = (APICHARACTERMODELLIST_s *)buf->addr;
        memcpy(*residents, resident_list, resident_count * sizeof(APICHARACTERMODELLIST_s));
        FUN_00810870(*residents, resident_count);
        (*residents)[resident_count].model_id = -1;
        buf->addr = (u32) & (*residents)[resident_count + 1];
    }
    if (*cutscene == NULL && cutscene_count > 0) {
        *cutscene = (APICHARACTERMODELLIST_s *)buf->addr;
        memcpy(*cutscene, cutscene_list, cutscene_count * sizeof(APICHARACTERMODELLIST_s));
        (*cutscene)[cutscene_count].model_id = -1;
        buf->addr = (u32) & (*cutscene)[cutscene_count + 1];
    }
    if (replay != NULL && *replay == NULL && replay_count > 0) {
        *replay = (APICHARACTERMODELLIST_s *)buf->addr;
        memcpy(*replay, replay_list, replay_count * sizeof(APICHARACTERMODELLIST_s));
        (*replay)[replay_count].model_id = -1;
        buf->addr = (u32) & (*replay)[replay_count + 1];
    }
}

struct IconDrawName {
    u8 pad0[0xc];
    char *text; // 0x0c
};

struct IconWorldSpecial {
    NUHSPECIAL special; // 0x00
    u8 exists;          // 0x0c
    u8 pad0d[0x14 - 0xd];
};

struct IconDrawWorld {
    u8 pad0[0x34c];
    IconWorldSpecial *specials; // 0x34c
};

struct WORLDINFO_s;

extern WORLDINFO_s *WORLD;

extern nugscn_s *things_scene;

extern i32 g_unk0105b638; // take the icons from their own scenes
extern i32 g_unk0105b63c; // draw the object behind the icon
extern i32 g_unk0105b640; // draw the second icon
extern i32 drawcharicon_i_panel;
extern i32 g_unk00ec8368;
extern i32 g_unk00ec837c;
extern i32 g_unk00ec8380;
extern void (*g_unk0105b630)();
extern u8 g_unk01062038;
extern PanelCharacter g_unk01062040[];
extern u32 g_unk00d16c90;

i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      NUHSPECIAL *special, i32 unk, f32 alpha);

void FUN_00810df0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special, i32 no_model) {
    NUHSPECIAL local;
    char path[96];
    i32 index;
    NUGSCN *scene;
    IconDrawWorld *world = (IconDrawWorld *)WORLD;
    i32 own_scene = g_unk0105b638;
    i32 behind = g_unk0105b63c;
    i32 second = g_unk0105b640;

    g_unk0105b638 = 0;
    drawcharicon_i_panel = -1;
    g_unk0105b63c = 0;
    g_unk0105b640 = 0;
    if (ObjTabList == NULL || world == NULL) {
        return;
    }
    if (special_index != -1) {
        if (own_scene != 0) {
            NuSpecialFind(things_scene, &local, ((LEVELOBJECTTAB_s *)ObjTabList)[special_index].name, 1);
        } else {
            local = world->specials[special_index].special;
        }
        if (NuSpecialExistsFn(&local) != 0) {
            DrawPanel3DObject(x, y, z + 1.0, scale, scale, scale, 0, 0, 0, &local, 0, alpha_b);
        }
    }
    if (behind != 0 && g_unk00ec8368 != -1 && world->specials[g_unk00ec8368].exists != 0) {
        DrawPanel3DObject(x, y, z + 1.0, scale, scale, scale, 0, 0, 0, &world->specials[g_unk00ec8368].special, 0, alpha_b);
    }
    if (draw_icon == 0) {
        return;
    }
    if (g_unk0105b630 != NULL) {
        g_unk0105b630();
    }
    if (special != NULL && NuSpecialExistsFn(special) != 0) {
        DrawPanel3DObject(x, y, z + 1.0, scale, scale, scale, 0, 0, 0, special, 0, alpha_a);
        return;
    }
    if (id == -1) {
        index = g_unk00ec837c;
    } else {
        index = CDataList[id].level_index;
        if (index == -1) {
            return;
        }
        if (second != 0 || (((GCDATA *)GCDataList)[id].movement_type == 0 && index != g_unk00ec8380)) {
            index++;
        }
    }
    if (index == -1) {
        return;
    }
    if (g_unk01062038 != 0 && no_model == 0) {
        for (u32 i = 0; i < g_unk00d16c90 && id > -1; i++) {
            PanelCharacter *character = &g_unk01062040[i];
            if (character->GetModelId() == id) {
                character->Draw(x, y, scale, scale, alpha_a);
                return;
            }
        }
    }
    if (name != NULL && name->text != NULL && (scene = IconScene_FindById(id)) != NULL) {
        NuStrCpy(path, ((LEVELOBJECTTAB_s *)ObjTabList)[index].name);
        NuStrCat(path, name->text);
        NuSpecialFind(scene, &local, path, 1);
    } else if (own_scene != 0) {
        if (id != -1 && (scene = IconScene_FindById(id)) != NULL) {
            NuSpecialFind(scene, &local, ((LEVELOBJECTTAB_s *)ObjTabList)[index].name, 1);
        } else {
            NuSpecialFind(things_scene, &local, ((LEVELOBJECTTAB_s *)ObjTabList)[index].name, 1);
        }
    } else {
        local = world->specials[index].special;
    }
    if (NuSpecialExistsFn(&local) != 0) {
        DrawPanel3DObject(x, y, z + 1.0, scale, scale, scale, 0, 0, 0, &local, 0, alpha_a);
    }
}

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
                NuRndrCurve(out[0], n, 3, 10.0f, 10.0f, g_unk00963fb0, mtl, -1, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}

void IconSceneNode::operator delete(void *block) {
    g_unk00f125e4->Free(block, 0x10, 0);
}

void CharacterBitsAlloc(u32 *cursor) {
    *cursor = (*cursor + 3) & ~3;
    g_unk0105b634 = (u32 *)*cursor;
    *cursor += 0x40;
    memset(g_unk0105b634, 0, 0x40);
}

struct HOSEPART_s {
    u8 pad0[0x284];
    i32 tid; // 0x284
    u8 pad288[0x4d1 - 0x288];
    u8 type; // 0x4d1, 5 = hose texture
};

struct HOSEPARTS_s {
    u8 pad0[0x10];
    HOSEPART_s **parts; // 0x10
    i32 count;          // 0x14
};

struct HOSEOBJ_s {
    u8 pad0[0xa14];
    u8 locator_mtx[0x17f8 - 0xa14]; // 0xa14
    f32 hose_width;                 // 0x17f8
    u8 pad17fc[0x1fcc - 0x17fc];
    struct CHARMODELB_s *model; // 0x1fcc

    struct {
        u8 pad0[0x2c];
        HOSECHARDATA_s *data; // 0x2c
    } *p1fd0;                 // 0x1fd0
};

HOSEPARTS_s *FUN_007ad340(struct CHARMODELB_s *model);

struct GameObject_s;

void DrawHose(GameObject_s *object) {
    HOSEOBJ_s *obj = (HOSEOBJ_s *)object;
    HOSEMTL_s *mtl = g_hoseMtl;
    if (obj != 0 && obj->p1fd0->data->hose_locator != 0xff) {
        for (i32 i = 0; g_hoseUseCharTexture != 0 && i < FUN_007ad340(obj->model)->count; i++) {
            if (FUN_007ad340(obj->model)->parts[i]->type == 5) {
                HOSEPART_s *part = FUN_007ad340(obj->model)->parts[i];
                g_hoseMtlTextured->tid = part->tid;
                NuMtlUpdate((numtl_s *)g_hoseMtlTextured);
                mtl = g_hoseMtlTextured;
            }
        }
        DrawHoseEx(obj->p1fd0->data, (numtx_s *)obj->locator_mtx, mtl, obj->hose_width);
    }
}

void IconSceneList::Clear() {
    IconSceneNode *next = head;
    while (next != NULL) {
        IconSceneNode *node = next;
        next = node->next;
        delete node;
    }
    count = 0;
    head = NULL;
    tail = NULL;
}

void IconScenes_Dump() {
    if (IconScene == NULL) {
        return;
    }
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (IconScene[i] != NULL) {
            IconScene[i] = NULL;
            memset(((GCDATA *)GCDataList)[i].icon_special, 0, 12);
        }
    }
    for (IconSceneNode *node = g_unk0105b650.head; node != NULL; node = node->next) {
        NuGScnRemove(node->scene);
        node->scene = NULL;
    }
    g_unk0105b650.Clear();
}
