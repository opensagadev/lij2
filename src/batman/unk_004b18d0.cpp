// from lb1 batman/unk_004b18d0.cpp

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/menu_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "pcsettings_unk.h"
#include "tempoptions_unk.h"
#include "windowoptions_unk.h"
void FUN_0056fbd0(MENU *menu);

void MenuEnterNewGame(MENU *menu);

// from saga-pc legogame/menu.cpp
f32 MenuSaveSlotsWidth = 0.5f;

f32 MenuSaveSlotsStepY = 0.0f;

i32 startnewgame_initiated = 0;

i32 startnewgame = 0;

extern i32 MenuLoadOccurred;
extern "C" {
    extern i16 g_unk009cd850;
}

extern "C" {
    extern i16 g_unk009cd854;
}

extern "C" {
    extern i16 g_unk009cda8c;
}

extern "C" {
    extern i16 g_unk009cda90;
}

// The original passes the colours as bytes (no zero extension).
typedef void (*Unk004b1d00TextFn)(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);

void FUN_004b1d00(f32 x, f32 y, i32 highlight, i32 slot);

void FUN_004b1d00(f32 x, f32 y, i32 highlight, i32 slot);

static void DrawSaveSlotsImpl(MENU *menu, f32 y) {
    f32 width = MenuSaveSlotsWidth;
    f32 step_y = MenuSaveSlotsStepY;
    f32 x = (f32)(0.0f - (MenuSaveSlotsWidth + MenuSaveSlotsWidth) * 0.5);
    y = (f32)(y + (f64)0.3f);
    for (i32 slot = 0; slot < 6; ++slot) {
        if (slot == 3) {
            x = (f32)(0.0f - (width + width) * 0.5);
            y = (f32)(y - (f64)0.35f);
        }
        FUN_004b1d00(x, y, menu->selected_row == menu->first_row && menu->selected_column == slot, slot);
        x += width;
        y += step_y;
    }
}

void DrawSaveSlots(MENU *menu, f32 y) {
    DrawSaveSlotsImpl(menu, y);
}

struct OPTIONSSAVE_s {
    i32 field_0;
    u8 sfx_volume;    // 0x4
    u8 music_volume;  // 0x5
    u8 master_volume; // 0x6
    u8 music_enabled; // 0x7
    i32 field_8;
    i32 field_c;
};

void legoSetMusicVolume(float v);

f32 GameGetMusicVolume(OPTIONSSAVE_s *options);

static __forceinline f32 OptionsMusicVolume(OPTIONSSAVE_s *options) {
    if (options->music_enabled == 0) {
        return 0.0f;
    }
    return GameGetMusicVolume((OPTIONSSAVE_s *)((char *)&TempOptions));
}

static f32 FUN_0056f850(OPTIONSSAVE_s *options) {
    f32 volume = OptionsMusicVolume(options);
    legoSetMusicVolume(volume);
    return volume;
}

void BackupMenu(void);

struct OPTIONSSAVE_s;
f32 GameGetMusicVolume(OPTIONSSAVE_s *options);

void legoSetMusicVolume(float v);

void BackupMenu(void);

// from lb1 batman/unk_004b18d0.cpp
#include <xmmintrin.h>

struct OPTIONSSAVE_sLb1 {
    u8 pad00[0x6];
    u8 master_volume; // 0x6
    u8 music_enabled; // 0x7
    u8 pad08[0x10];
};

struct Save4_00434120Lb1 {
    // size 0x10
    i32 a;
    u8 pad04[0x2];
    u8 master_volume; // 0x6
    u8 music_enabled; // 0x7
    i32 c;            // 0x8
    u8 pad0c[0x4];
};

extern struct Save4_00434120 TempOptions;
void legoSetMusicVolume(float v);
float GameGetMusicVolume(struct OPTIONSSAVE_s *);
typedef f32 (*GameGetMusicVolume_fn)(OPTIONSSAVE_sLb1 *options);

#define OPTIONSMUSICVOLUME004B2250(options)                                                                                                \
    ((options)->music_enabled == 0                                                                                                         \
         ? 0.0f                                                                                                                            \
         : ((GameGetMusicVolume_fn)GameGetMusicVolume)((OPTIONSSAVE_sLb1 *)((char *)&(*(Save4_00434120Lb1 *)&TempOptions))))

f32 FUN_0056f850(OPTIONSSAVE_sLb1 *options) {
    f32 volume = OPTIONSMUSICVOLUME004B2250(options);
    legoSetMusicVolume(volume);
    return volume;
}

struct OPTIONSSAVE_sLb1;

struct menu_sLb1_56f8f0;

typedef struct menu_sLb1_56f8f0 {
    u8 pad00[0xa];
    i16 selected_row; // 0xa
    u8 pad0c[0x8];
    i16 menu; // 0x14
    u8 pad16[0x76];
    i32 draw_item;  // 0x8c
    f32 item_scale; // 0x90
    u8 pad94[0x4c];
} MENULb1_56f8f0;

i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);

struct Save4_00434120Lb1_56f8f0 {
    // size 0x10
    i32 a;
    u8 pad04[0x2];
    u8 master_volume; // 0x6
    u8 music_enabled; // 0x7
    i32 c;            // 0x8
    u8 pad0c[0x4];
};

extern struct Save4_00434120 TempOptions;
void MenuDrawOptions(MENULb1_56f8f0 *menu);
void lb1_fn_PCInitStrings(void);
extern i32 g_pcStringsInit;
extern const char *g_pcStringTable[40];
extern char **TTab;
extern i32 menu_flash;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern "C" int memcmp(const void *a, const void *b, unsigned int n);
extern "C" void GameDrawMenuEntry(MENULb1_56f8f0 *menu, char *text);
extern "C" f32 dme_sy;
extern i16 tAUDIOVOLUME;
extern i16 tMUSIC;
extern i16 tON;
extern i16 tOFF;
extern i16 tACCEPT;
extern i16 tBACK;
extern i16 tOPT_EXTRA;

void MenuDrawOptions(MENULb1_56f8f0 *menu) {
    char text[256];
    i32 changed;
    menu->item_scale = 1.0f;

    NuSPrintf(text, "%s: %i/%i", TTab[tAUDIOVOLUME], (*(Save4_00434120Lb1_56f8f0 *)&TempOptions).master_volume, 10);
    dme_sy = menu->item_scale;
    GameDrawMenuEntry(menu, text);

    NuStrCpy(text, TTab[tMUSIC]);
    NuStrCat(text, ": ");
    NuStrCat(text, (*(Save4_00434120Lb1_56f8f0 *)&TempOptions).music_enabled != 0 ? TTab[tON] : TTab[tOFF]);
    dme_sy = menu->item_scale;
    GameDrawMenuEntry(menu, text);

    GameDrawMenuEntry(menu, TTab[tOPT_EXTRA]);
    if (g_pcStringsInit == 0) {
        lb1_fn_PCInitStrings();
    }
    GameDrawMenuEntry(menu, (char *)g_pcStringTable[18]);
    if (g_pcStringsInit == 0) {
        lb1_fn_PCInitStrings();
    }
    GameDrawMenuEntry(menu, (char *)g_pcStringTable[29]);

    changed = memcmp(((char *)&(*(Save4_00434120Lb1_56f8f0 *)&TempOptions)), (char *)Game_ + 4, 16) != 0;
    if (menu->selected_row != menu->draw_item && changed && menu_flash != 0) {
        text[0] = '\0';
    } else if (changed) {
        NuStrCpy(text, TTab[tACCEPT]);
    } else {
        NuStrCpy(text, TTab[tBACK]);
    }
    dme_sy = menu->item_scale;
    GameDrawMenuEntry(menu, text);
}

// from saga-pc legogame/menu.cpp
void MenuEnterNewGame(MENU *menu) {
    if (MenuLoadOccurred == 0 && startnewgame_initiated == 0 && startnewgame == 0) {
        saveload_autosave = -1;
    }
}

extern "C" {
    extern i16 g_unk009cd858;
}

extern "C" {
    extern i16 g_unk009cd938;
}

extern "C" {
    extern i16 g_unk009cda98;
}

extern "C" {}

void BackupMenu(void);

typedef struct LANGUAGEDATA_s {
    i32 language;
    char *name;
} LANGUAGEDATA;

extern LANGUAGEDATA *Text_LanguageList;
void Text_SetLanguage(i32 language, i32 unused);

void BackupMenu(void);

// from saga-pc legogame/menu.cpp
void FUN_0056fbd0(MENU *menu) {
    if (menu->confirm_pressed || menu->time_04 >= 10.0f) {
        Text_SetLanguage(Text_LanguageList[menu->selected_item].language, 1);
        BackupMenu();
    }
}

extern "C" {}
extern "C" {
    extern i16 g_unk009cd894;
}

extern "C" {
    extern i16 g_unk009cd8d0;
}

extern "C" {
    extern i16 g_unk009cd928;
}

extern "C" {
    extern i16 g_unk009cd86c;
}

extern "C" i16 g_unk009cd884;
struct LEVELDATA_s;
struct LEVELDATA_s;
typedef void (*LoadLevelFn004b4480)(LEVELDATA_s *, i32, i32, i32);

extern "C" {
    extern i16 g_unk009cd878;
}

extern "C" {
    extern i16 g_unk009cd850;
}

extern "C" {
    extern i16 g_unk009cd854;
}

extern "C" {
    extern i16 g_unk009cda8c;
}

extern "C" {
    extern i16 g_unk009cda90;
}

extern "C" {
    extern i16 g_unk009cd858;
}

extern "C" {
    extern i16 g_unk009cd938;
}

extern "C" {
    extern i16 g_unk009cda98;
}

extern "C" {
    extern "C" i16 g_unk009cd884;
}

extern "C" {
    extern i16 g_unk009cd894;
}

extern "C" {
    extern i16 g_unk009cd8d0;
}

extern "C" {
    extern i16 g_unk009cd928;
}

extern "C" {
    extern i16 g_unk009cd86c;
}

extern "C" {
    extern i16 g_unk009cd878;
}

extern "C" {
    extern i16 g_unk009cd850;
}

extern "C" {
    extern i16 g_unk009cd854;
}

extern "C" {
    extern i16 g_unk009cda8c;
}

extern "C" {
    extern i16 g_unk009cda90;
}

extern "C" {
    extern i16 g_unk009cd858;
}

extern "C" {
    extern i16 g_unk009cd938;
}

extern "C" {
    extern i16 g_unk009cda98;
}

extern "C" {
    extern "C" i16 g_unk009cd884;
}

extern "C" {
    extern i16 g_unk009cd894;
}

extern "C" {
    extern i16 g_unk009cd8d0;
}

extern "C" {
    extern i16 g_unk009cd928;
}

extern "C" {
    extern i16 g_unk009cd86c;
}

extern "C" {
    extern i16 g_unk009cd878;
}
