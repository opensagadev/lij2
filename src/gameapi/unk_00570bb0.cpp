// from lij1 legogame/menu.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
typedef struct nuvec_s NUVEC;
struct eduiitem_s;
struct eduimenu_s;
struct WORLDINFO_s;
struct menu_s;
void CompleteLevel(struct WORLDINFO_s *world);
extern i32 BonusWinFlag;
void PlaySfx(char *, NUVEC *);

typedef struct menu_s {
    // size 0xe0
    f32 menu_time;
    u8 pad04[0x10];
    i16 menu; // 0x14
    u8 pad16[0xca];
} MENU;

#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void MenuUpdateBonusComplete(MENU *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_s {
    u8 pad00[0x5330];
} WORLDINFO;

extern WORLDINFO *WORLD;
typedef void (*EdUiMenuCallback)(struct eduimenu_s *menu, struct eduimenu_s *parent);
typedef void (*EdUiItemCallback)(struct eduimenu_s *menu, struct eduiitem_s *item, u32 value);
typedef i32 (*NURDPGETVARFN)(char *name, f32 *value, i32 *found);

extern "C" void MenuUpdateBonusComplete(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        CompleteLevel(WORLD);
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", NULL);
        BonusWinFlag = 1;
    }
}
