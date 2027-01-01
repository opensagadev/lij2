// from lb1 gameapi/unk_00648950.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <string.h>
struct EDATA_s;
EDATA_s *EDataList = 0;

i32 EPISODECOUNT = 0;

static i32 g_unk00ad11cc = 0; // episode picked in the goto menu

static i32 g_unk00ad11d0 = 0; // area picked in the goto menu

struct EpNufpar {
    char pad0[0x910];
    char *word;
};

struct EpArea {
    char pad0[0x7c];
    u32 flags;
};

struct EpisodeRec {
    i16 name_id;
    i16 text_id;
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    u8 index;
    u8 flags;
    EpArea *intro_area;
};

extern "C++" {
    struct nufpar_s;
    nufpar_s *NuFParCreate(char *filename);
    struct nufpar_s;
    i32 NuFParGetLine(nufpar_s *parser);
    i32 NuFParGetWord(nufpar_s *parser);
    i32 NuFParGetInt(nufpar_s *parser);
    void NuFParDestroy(nufpar_s *parser);
    struct AREADATA_s;
    AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
}

// Stand-in for the empty report function at 0x00648940 (arcade_unk.cpp): the
// callers keep ecx across it, so it is visible and variadic here.
static void Unk_00648940(...) {
}

EpisodeRec *Episodes_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end, i32 max_count, i32 *count_out) {
    EpNufpar *parser = (EpNufpar *)NuFParCreate(path);
    EpisodeRec *episode_base;
    EpisodeRec *episode;
    i32 episode_count;
    i32 in_episode;

    if (parser == 0) {
        Unk_00648940(path);
        if (count_out != 0) {
            *count_out = 0;
        }
        return 0;
    }

    buffer->addr = (buffer->addr + 3) & ~3u;
    episode_base = (EpisodeRec *)buffer->void_ptr;
    episode = episode_base;
    episode_count = 0;
    in_episode = 0;

    while (NuFParGetLine((nufpar_s *)parser) != 0) {
        NuFParGetWord((nufpar_s *)parser);
        if (parser->word[0] == '\0') {
            continue;
        }

        if (in_episode) {
            if (NuStrICmp(parser->word, "episode_end") == 0) {
                in_episode = 0;
                if (episode->area_count > 0) {
                    episode_count++;
                    episode++;
                }
            } else if (NuStrICmp(parser->word, "area") == 0) {
                if (episode->area_count < 10 && NuFParGetWord((nufpar_s *)parser) != 0) {
                    EpArea *area;
                    i32 area_index;
                    i32 i;
                    i32 j;
                    i32 found;

                    area = (EpArea *)Area_FindByName(parser->word, &area_index);
                    if (area_index != -1) {
                        for (i = 0; i < episode->area_count; i++) {
                            if (episode->area_ids[i] == area_index) {
                                break;
                            }
                        }

                        if (i == episode->area_count) {
                            found = 0;
                            for (i = 0; found == 0 && i < episode_count; i++) {
                                for (j = 0; found == 0 && j < episode_base[i].area_count; j++) {
                                    if (episode_base[i].area_ids[j] == area_index) {
                                        found = 1;
                                        break;
                                    }
                                }
                            }

                            if (found == 0) {
                                episode->area_ids[episode->area_count] = (i16)area_index;
                                episode->area_count++;
                                if ((area->flags & 6) == 0) {
                                    episode->regular_areas++;
                                }
                            }
                        }
                    }
                }
            } else if (NuStrICmp(parser->word, "name_id") == 0) {
                episode->name_id = (i16)NuFParGetInt((nufpar_s *)parser);
            } else if (NuStrICmp(parser->word, "text_id") == 0) {
                episode->text_id = (i16)NuFParGetInt((nufpar_s *)parser);
            } else if (NuStrICmp(parser->word, "hero_episode") == 0 || NuStrICmp(parser->word, "hero") == 0) {
                episode->flags |= 1;
            } else if (NuStrICmp(parser->word, "villain_episode") == 0 || NuStrICmp(parser->word, "villain") == 0) {
                episode->flags |= 2;
            } else if (NuStrICmp(parser->word, "intro_area") == 0) {
                if (NuFParGetWord((nufpar_s *)parser) != 0) {
                    episode->intro_area = (EpArea *)Area_FindByName(parser->word, 0);
                }
            }
        } else if (NuStrICmp(parser->word, "episode_start") == 0 && episode_count < max_count) {
            in_episode = 1;
            memset(episode, 0, 0x70);
            episode->area_count = 0;
            episode->regular_areas = 0;
            episode->name_id = -1;
            episode->text_id = -1;
            episode->index = (u8)episode_count;
            episode->flags = 0;
            episode->intro_area = 0;
        }
    }

    NuFParDestroy((nufpar_s *)parser);
    if (episode_count > 0) {
        buffer->void_ptr = episode;
        if (count_out != 0) {
            *count_out = episode_count;
        }
        return episode_base;
    }
    Unk_00648940(path);
    return 0;
}

struct Unk00648d80Area {
    u8 pad00[0x40 - 0x0];
    char name[0x20];
    i16 levels[14];
    u8 pad7c[0x8c - 0x7c];
    u16 time_trial_time;
    u8 pad8e[0xc0 - 0x8e];
    u32 flags;
    u8 padc4[0xc8 - 0xc4];
    u8 index;
    u8 level_count;
    u8 padca[0x828 - 0xca];
};

struct Unk00648d80Obj {
    u8 pad00[0xc];
    i16 ids[10];
    u8 count;
};

extern AREADATA_s *ADataList;

struct EpLevelEntry {
    i16 name_id;
    i16 text_id;
    u8 pad_levels[0x8];
    i16 levels[10];
    u8 level_count;
    char pad19[0x1b - 0x19];
    u8 flags;
    char pad1c[0x20 - 0x1c];
    u8 pad_end[0x48];
};

i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out) {
    for (i32 i = 0; i < EPISODECOUNT; i++) {
        EpLevelEntry *e = &((EpLevelEntry *)EDataList)[i];
        for (i32 j = 0; j < e->level_count; j++) {
            if (e->levels[j] == level) {
                if (level_index_out != 0) {
                    *level_index_out = j;
                }
                return i;
            }
        }
    }
    if (level_index_out != 0) {
        *level_index_out = -1;
    }
    return -1;
}

i32 FUN_008f7860(Unk00648d80Obj *o, u32 mask, u32 value) {
    i32 i;
    for (i = 0; i < o->count; i++) {
        Unk00648d80Area *a = &((Unk00648d80Area *)ADataList)[o->ids[i]];
        if ((a->flags & mask) == value) {
            return a->index;
        }
    }
    return -1;
}

i32 FUN_008f7a10(i32 level) {
    for (i32 episode = 0; episode < EPISODECOUNT; ++episode) {
        for (i32 i = 0; i < ((EpLevelEntry *)EDataList)[episode].level_count; ++i) {
            if (((EpLevelEntry *)EDataList)[episode].levels[i] == level) {
                return episode;
            }
        }
    }
    return -1;
}

struct MENU_s;

struct MENU_s {
    char pad0[0xa];
    i16 selected_row; // 0x0a
    char pad0c[2];
    i16 first_row; // 0x0e
    char pad10[2];
    i16 last_row; // 0x12
    char pad14[0x64 - 0x14];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
};

struct Unk00649250World {
    u8 pad00[0x120 - 0x0];
    i32 level;
    u8 pad124[0x128 - 0x124];
    // 0x120
    i32 area; // 0x124
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
typedef struct MISSIONSYS_s MISSIONSYS;

struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS *ms);

void Mission_Clear(MISSIONSYS *ms);

extern MISSIONSYS *MissionSys;
extern i32 g_unk009629c4;
extern i32 ChallengeMode;
extern i32 g_unk009630ac;
struct menu_s;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

void BackupMenu(void);

struct Unk006496c0Level {
    char pad0[0x40];
    char name[0xd8 - 0x40];
    i8 sd8;
    char padd9[0x150 - 0xd9];
    u8 pad_end[0x3c0];
};

struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;
typedef struct LEVELDATA_s LEVELDATA;

void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);

void Unk_008f7d90(MENU_s *menu) {
    if (menu->confirm != 0) {
        if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
            g_unk009629c4 = -1;
            Mission_Clear((MISSIONSYS *)MissionSys);
        }
        g_unk00ad11cc = menu->selected_row - menu->first_row;
        i32 level_index;
        if (FindEpisodeOfLevel(((Unk00649250World *)WORLD)->area, &level_index) != g_unk00ad11cc) {
            level_index = -1;
        }
        NewMenuBatte(g_unk009630ac, level_index, -1);
    } else if (menu->cancel != 0) {
        BackupMenu();
    }
}

// from lij1 gameapi/unk_00620160.cpp

typedef struct AREADATA_s {
    u8 pad00[0x60];
    i16 levels[0xe]; // 0x60
    u8 pad7c[0x5];
    u8 level_count; // 0x81
    u8 pad82[0x36];
} AREADATA;

struct MENU_sLb1;

struct MENU_sLb1 {
    u8 pad00[0xa];
    i16 selected_row; // 0xa
    u8 pad0c[0x2];
    i16 first_row; // 0xe
    u8 pad10[0x2];
    i16 last_row; // 0x12
    u8 pad14[0x50];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
};

struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
void Mission_Clear(MISSIONSYS *ms);
extern struct MISSIONSYS_s *MissionSys;
extern i32 g_unk009629c4;
void BackupMenu(void);
struct LEVELDATA_s;

struct Unk00648d80AreaLb1 {
    u8 pad00[0x60];
    i16 levels[14]; // 0x60
    u8 pad7c[0x5];
    u8 level_count; // 0x81
    u8 pad82[0x2a];
};

extern struct EDATA_s *EDataList;
struct menu_s *NewMenuBatte(int, int, int);
typedef void (*NewMenuBatte_fn)(LEVELDATA *cur, i32 b, i32 c, i32 d);

struct Unk006496c0LevelLb1 {
    u8 pad00[0x148];
};

// from lij1 gameapi/unk_00620160.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <d3d9types.h>

struct EpLevelEntryLb1_8f7f40 {
    u8 pad00[0x4];
    i16 levels[10]; // 0x4
    u8 level_count; // 0x18
    u8 pad19[0x3];
};

extern struct EDATA_s *EDataList;
struct MENU_sLb1_8f7f40;

struct MENU_sLb1_8f7f40 {
    u8 pad00[0xa];
    i16 selected_row; // 0xa
    u8 pad0c[0x2];
    i16 first_row; // 0xe
    u8 pad10[0x2];
    i16 last_row; // 0x12
    u8 pad14[0x50];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
void Mission_Clear(MISSIONSYS *ms);
extern struct MISSIONSYS_s *MissionSys;
extern i32 g_unk009629c4;
struct menu_s;
void BackupMenu(void);
struct LEVELDATA_s;
extern i32 lij1_var_00ad1da8;

struct Unk00649250WorldLb1_8f7f40 {
    u8 pad00[0x124];
    i32 level; // 0x124
    i32 area;  // 0x128
};

struct Unk006496c0LevelLb1_8f7f40 {
    u8 pad00[0xd8];
    i8 sd8; // 0xd8
    u8 padd9[0x437];
};

extern LEVELDATA_s *LDataList;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
extern i32 g_unk00ecbd54;

void FUN_008f7f40(struct MENU_sLb1 *menu_) {
    MENU_sLb1_8f7f40 *menu = (MENU_sLb1_8f7f40 *)menu_;
    if (menu->confirm != 0) {
        i32 count = ((EpLevelEntryLb1_8f7f40 *)(*(EpLevelEntryLb1_8f7f40 **)&EDataList))[g_unk00ad11cc].level_count;
        i32 row = menu->selected_row - menu->first_row;
        menu->last_row = (i16)(menu->first_row + count - 1);
        if (row > count - 1) {
            row = count - 1;
        } else if (row < 0) {
            row = 0;
        }
        if (Mission_Active((MISSIONSYS *)(*(u8 **)&MissionSys)) != 0) {
            g_unk009629c4 = -1;
            Mission_Clear((MISSIONSYS *)(*(u8 **)&MissionSys));
        }
        i32 y;
        i32 area = ((EpLevelEntryLb1_8f7f40 *)(*(EpLevelEntryLb1_8f7f40 **)&EDataList))[g_unk00ad11cc].levels[row];
        lij1_var_00ad1da8 = area;
        if (area == ((Unk00649250WorldLb1_8f7f40 *)WORLD)->area) {
            y = ((Unk006496c0LevelLb1_8f7f40 *)LDataList)[((Unk00649250WorldLb1_8f7f40 *)WORLD)->level].sd8;
        } else {
            y = -1;
        }
        NewMenuBatte(g_unk00ecbd54, y, -1);
    } else if (menu->cancel != 0) {
        BackupMenu();
    }
}

void Unk_008f8140(MENU_s *menu) {
    if (menu->confirm != 0) {
        i32 count = ((Unk00648d80Area *)ADataList)[g_unk00ad11d0].level_count;
        i32 row = menu->selected_row - menu->first_row;
        menu->last_row = (i16)(menu->first_row + count - 1);
        if (row > count - 1) {
            row = count - 1;
        } else if (row < 0) {
            row = 0;
        }
        if (Mission_Active((MISSIONSYS *)MissionSys) != 0) {
            g_unk009629c4 = -1;
            Mission_Clear((MISSIONSYS *)MissionSys);
        }
        ChallengeMode = 0;
        FUN_0060f100((LEVELDATA *)&((Unk006496c0Level *)LDataList)[((Unk00648d80Area *)ADataList)[g_unk00ad11d0].levels[row]], -1, -1, 1);
    } else if (menu->cancel != 0) {
        BackupMenu();
    }
}
