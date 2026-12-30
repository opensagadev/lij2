// from lb1 gameapi/saveload_unk.cpp

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include "menu_unk.h"
#include <stddef.h>
#include <stdio.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

i32 SAVESLOTS = 6;
typedef void (*SAVE_VOID_FN)(void);
extern f32 memcard_autosavecanceldelay;
extern f32 memcard_loadmessage_delay;
extern f32 memcard_loadresult_delay;
extern f32 memcard_savemessage_delay;
extern f32 memcard_saveresult_delay;
extern f32 memcard_autosavepredelay;
extern f32 memcard_autosavepostdelay;
extern i32 memcard_autosaveinprogress;
extern f32 memcard_formatmessage_delay;
extern f32 memcard_formatresult_delay;
extern f32 memcard_createmessage_delay;
extern f32 memcard_createresult_delay;
extern f32 memcard_deletemessage_delay;
extern f32 memcard_deleteresult_delay;
extern f32 memcard_message_delay;
extern f32 memcard_result_delay;
extern i32 saveload_cardtype;
extern i32 memcard_justformatted;
extern i32 saveload_autosavedisabled;
extern i32 memcard_autosavestarted;
extern i32 memcard_savefailed;
extern i32 memcard_autosaveneeded;
extern i32 memcard_autosavedisabled;
extern i32 memcard_loadneeded;
extern i32 saveload_cardformatted;
extern i32 memcard_slot;
extern i32 memcard_loadcorrupt;
extern i32 memcard_loadstarted;
extern i32 memcard_loadfailed;
extern i32 saveload_error;
extern i32 saveload_autosave;
extern i32 MenuLoadOccurred;
extern i32 memcard_saveneeded;
extern i32 memcard_savestarted;
extern i32 memcard_deleteneeded;
extern i32 memcard_deletestarted;
extern i32 memcard_deletefailed;
extern i32 memcard_formatme;
extern i32 memcard_formatting;
extern i32 memcard_formatfailed;
extern i32 MenuSaveOccurred;
extern SAVE_VOID_FN savesuccessfn;

i32 menu_flash;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern unsigned short *g_txt_GEN_NEWSAVE;
extern i32 MenuA;
f32 MenuTextScale = 0.5f;
i32 memcard_slotsused;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern unsigned short *g_txt_GEN_SLOT;
extern unsigned short *g_txt_GEN_PRESENT;
extern i32 saveload_freespace;
extern i32 SAVESIZE_ADDITIONAL;
extern unsigned short *g_txt_GEN_EMPTY;
extern unsigned short *g_txt_GEN_NOSPACE;
extern u8 MENUWARNB;
extern u8 MENUWARNG;
extern u8 MENUWARNR;
extern void (*drawslotinfofn)(f32, f32, i32, i32);

typedef i32 (*SAVE_HASH_FN)(void);
extern SAVE_HASH_FN memcard_hashfn;
extern void *memcard_savedata;
extern i32 memcard_savedatasize;
extern void *memcard_savedatabuffer;
extern i32 memcard_autosave;
extern i32 g_saveUnk00ad741c;

extern void *memcard_headerdata;
extern i32 memcard_headerdatasize;
extern void *memcard_headerdatabuffer;

void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14);

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

extern struct vufnt_s *QFont3D;

extern struct vufnt_s *QFont2DZ;

void NuQFntDestroy(VUFNT *);

extern struct vufnt_s *QFont2DLower;

extern i32 memcard_autosave;

extern i32 memcard_autosaveenabled;

extern i32 memcard_autosave_blocked;

f32 NuTimeGetFrameTime(void);

void saveloadASLoad(i32 slot, void *buffer, i32 size);

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash);

void SaveGame_SetSlotName(i32 slot);

void Unk_0067b6c0(void);

void UpdateSaveSlots(void);

extern i32 buttonmapfn;
int PcInput_GetCtrlStringPlayer();
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out);

typedef struct vufnt_s VUFNT;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font);

extern VUFNT *SmartTextFont;
extern struct vufnt_s *QFont2D;

extern char *TextInputButtonGlyphs[12];
extern char *TextInputAxisGlyphs[4];

extern i32 g_unk00ad7470;

extern VUFNT *SmartTextFont;

extern void *g_unk0109b380;
extern f32 g_unk00ed59a8;
extern f32 QFONTSCALEY;
extern f32 QFONTSCALEX;

struct Fnt006c2370 {
    char pad0[0x14];
    f32 f14;
};

void NuQFntSet(VUFNT *font);
void NuQFntSetScale(VUFNT *font, f32 x, f32 y);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font);
f32 NuQFntPrintLenW(vufnt_s *font_, u16 *str);

void TextDecode(char *text, u8 *destination);

extern VUFNT *SmartTextFont;

extern VUFNT *SmartTextFont;
extern f32 TextScaleX;
extern f32 TextScaleY;

enum { TEXT_ALIGN_TOP = 1, TEXT_ALIGN_BOTTOM = 4 };

extern f32 text3d_width;
extern f32 text3d_height;
extern i32 TextPrintMode;
extern i32 followon_line;
extern i32 Unk0099f024;
extern u32 Unk0099f020;
extern i32 Unk0099f070;
extern i32 g_unk0099f074;
extern i32 Unk0099f078;
extern u8 text_preset_r[12];
extern u8 text_preset_g[12];
extern u8 text_preset_b[12];
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
f32 NuQFntHeight(VUFNT *font);
f32 NuQFntBaseline(VUFNT *font);

#define IS_BUTTON(d, i) (((d)[i] == 0xd4 && (d)[(i) + 1] >= 0xb1 && (d)[(i) + 1] <= 0xbf) || ((d)[i] == 0xd5 && (d)[(i) + 1] == 0x80))

void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14);

#undef IS_BUTTON

struct MSGMTL_s {
    u8 pad0[0x40];
    u32 b0 : 4;
    u32 b4 : 2;
    u32 b6 : 2;
    u32 b8 : 2;
    u32 b10 : 2;
    u32 b12 : 2;
    u32 b14 : 2;
    u32 b16 : 2;
    u32 b18 : 1;
};

numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(struct numtl_s *mtl);
MSGMTL_s *MessageMtl;
extern i32 MessageMtlInit;

i32 NuLanguageGet(void);

i32 NuStrLen(const char *text);

extern f64 g_unk00851018;

i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 *colours, numtl_s *material);

extern struct vufnt_s *QFont3DZ;

VUFNT *NuQFntLoadPtr(char *, char *, i32, i32, VARIPTR *, VARIPTR *);

extern i32 create_qfont2dlower;

VUFNT *NuQFntDuplicate(VUFNT *, i32, i32, VARIPTR *, VARIPTR *);

extern i32 create_qfont2dz;

extern i32 create_qfont3d;

extern i32 create_qfont3dz;

i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSet(VUFNT *font);
void NuQFntSetSpaceWidth(VUFNT *font, f32 width);

extern f32 STCOORDSCALE;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

void TextDecode(char *text, u8 *destination);
extern int NuStrLenU(u8 *str);

// write it here

struct FntEnt006c3f10 {
    u16 id;
    u16 idx;
};

struct FntGlyph006c3f10 {
    char pad0[8];
    f32 f8;
};

struct Fnt006c3f10 {
    char pad0[0xc];
    i32 count;
    char pad10[4];
    f32 f14;
    char pad18[0x34 - 0x18];
    FntGlyph006c3f10 *tab34;
    FntEnt006c3f10 *list38;
};

extern void *g_unk0109b380;
extern f32 g_unk00ed59a8;

void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
void NuQFntPushCoordinateSystem(i32 mode);
void NuQFntPopCoordinateSystem(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

f32 NuQFntHeight(VUFNT *font);
void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntSetICGap(VUFNT *font, f32 gap);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
numtx_s *NuCameraGetMtx(void);

extern f32 g_unk0099eff8;

extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4);
int NuPadGetPort(int i);
extern char g_getbutton_buf[80];

extern "C" void *memset(void *, int, unsigned);

extern const char g_str00851479[];

void DrawMenuButtonPromptsEx(i32, i32, i32, i32, u8, u8, u8, u8);

extern i32 MenuDrawDropShadows;

extern i32 MenuSFX;
extern i32 MENUSFX_MENUBACK;

void BackupMenu(void);
extern "C" void PcQuitToWindows(void);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

extern i32 MenuVideoConfirmWait;
extern f32 MenuVideoConfirmDuration;

struct CD3DCore {
    i32 HaveVideoChangesPending();
    void FUN_0052a890();
    void FUN_0052a9a0();
    void FUN_0052aab0();
    void FUN_0052ab20();
    void FUN_0052ab90();
    void SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth);
    void BuildDeviceFromResolution(i32 reposition);
};

struct CD3DCoreRes : CD3DCore {
    void FUN_0052e230();
};

struct PC_DEVICE_BACKEND : CD3DCoreRes {
    bool SupportsMultisample(i32 type);
};
struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;

// The video options being edited by the menu.
struct Unk6befa0 {
    i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void Fill();
    bool Differs();
    void Apply();
};

extern Unk6befa0 g_unk00ad7294;

extern i32 MENUSFX_MENUMOVE;
extern i32 MENUSFX_MENUNOENTRY;

i32 MenuCanChangeMultisample(void);
i32 MenuCanChangeShadows(void);
extern i32 g_unk00ed460c;

static inline void MenuCancelVideo(void) {
    (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).FUN_0052ab90();
    g_unk00ad7294.Fill();
    MenuSFX = MENUSFX_MENUBACK;
    BackupMenu();
}

void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

extern unsigned short *g_txt_GEN_SELECT;
extern unsigned short *g_txt_GEN_BACK;
extern f32 MENUDY;
extern f32 g_unk00ed59a8;
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
extern "C" i32 PcInput_PortIsUC(i32 port);
extern "C" i32 PcInput_GetValue_006310c0();

void DrawMenuButtonPromptsEx(i32 confirm, i32 cancel, i32 flags, i32 enabled, u8 red, u8 green, u8 blue, u8 alpha);

void saveloadASCallEachFrame(void);
void UpdateSaveSlots(void);
extern i32 saveload_cardchanged;
extern i32 saveload_slotused[];

static i32 slideleft = 0;

static i32 slideright = 0;

static i32 lastslot = 0;

extern char MenuHeader[];
extern MENUFNINFO MenuInfo[0x64];
struct GAMEMENU_s;
extern GAMEMENU_s GameMenu[10];
extern i32 g_unk00ed45fc;
extern i32 MenuValidated;
extern void (*predrawfn)(MENU *menu);
extern void (*headerdrawfn)(void);
extern i32 g_enableButtonPrompts;
extern f32 g_menuPromptAlphaMin;

void APIMenuDrawMemCardSlots(MENU *menu, f32 y);

extern i32 memcard_cardchanged;

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                 u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha, i32 limit, u8 a18);

extern f32 SmartTextDefaultWidth;
extern f32 SmartTextLongestWidth;

i32 NuStrFindPosU(u8 *, i32);

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                 u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha, i32 limit, u8 a18);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha, i32 unk);

void SmartTextEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                  i32 max_lines, void *box, i32 suppress, u32 alpha);

void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);

extern unsigned short *apitxt_NOTENOUGHSPACE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha) {
    if (MenuDrawDropShadows != 0) {
        f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
        f32 shadow_y = y - sy * 0.015f;
        SmartTextEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0, max_width, max_lines, box, suppress, alpha >> 2);
    }
    SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width, max_lines, box, suppress, alpha, 0);
}

extern f32 MenuTopY;

i32 header_b = 0;

i32 header_g = 0;

i32 header_r = 0;

extern i32 MenuDisableHeaders;

void DrawMenuHeader(void) {
    if (MenuDisableHeaders == 0) {
        MenuSmartTextEx(MenuHeader, 0, MenuTopY, 1, MenuTextScale, MenuTextScale, MenuTextScale, 0, (u8)header_r, (u8)header_g,
                        (u8)header_b, 1.2f, 1, NULL, 0, MenuA);
    }
}

void Unk_00a1abc0(char *text, i32 red, i32 green, i32 blue) {
    MenuSmartTextEx(text, 0.0f, MenuTopY, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 1, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue) {
    MenuSmartTextEx(text, 0.0f, 0.15f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

void Unk_00a1ac80(char *text, i32 red, i32 green, i32 blue) {
    MenuSmartTextEx(text, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

extern f32 dme_sx;
extern f32 dme_sy;
extern f32 g_unk0099e3e4;
extern i32 dme_align;

extern i32 dme_rgb;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern u8 dme_b;
extern u8 dme_r;
extern u8 dme_g;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

void APIMenuDrawGameState(f32 x, f32 y, i32 highlight, i32 slot);

void Unk_00a1afe0(void) {
}

void MenuDrawNotEnoughSpaceMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)apitxt_NOTENOUGHSPACE, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                    NULL, 0, MenuA);
}

void SmartTextEx2(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, u32);

extern VUFNT *SmartTextFont;

extern i32 MenuDrawDropShadows;

extern unsigned short *g_txt_PC_GAMESAVING;

extern unsigned short *g_txt_PC_NODATAAVAILABLE;

extern unsigned short *g_txt_GAMENAME;

// from saga-pc gameapi/gamemenuall.cpp
void Unk_00a1b070(void) {
    char message[1024];
    f32 scale = MenuTextScale;
    sprintf(message, (char *)g_txt_PC_NODATAAVAILABLE, g_txt_GAMENAME);
    MenuSmartTextEx(message, 0.0f, -0.4f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.7f, 4, NULL, 0, MenuA);
}

static void MenuDrawSavingMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_PC_GAMESAVING, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                    NULL, 0, MenuA);
}

extern unsigned short *g_txt_GEN_GAMESAVED;

static void MenuDrawSavedMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_GEN_GAMESAVED, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                    NULL, 0, MenuA);
}

extern unsigned short *g_txt_PC_FAILEDTOSAVE;

extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;

extern i32 Menu_Overwriteflag;

// from saga-pc gameapi/gamemenuall.cpp
static void MenuDrawSaveFailedMessage(void) {
    f32 scale = MenuTextScale;
    if (Menu_Overwriteflag != 0) {
        MenuSmartTextEx((char *)g_txt_PC_FAILEDTOOVERWRITE, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB,
                        1.6f, 3, NULL, 0, MenuA);
    } else {
        MenuSmartTextEx((char *)g_txt_PC_FAILEDTOSAVE, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB,
                        1.6f, 3, NULL, 0, MenuA);
    }
}

extern unsigned short *g_txt_PC_GAMELOADING;

void Unk_00a1b2f0(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_PC_GAMELOADING, 0.0f, -0.4f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                    NULL, 0, MenuA);
}

extern unsigned short *g_txt_GEN_GAMELOADED;

void Unk_00a1b370(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_GEN_GAMELOADED, 0.0f, -0.4f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                    NULL, 0, MenuA);
}

extern unsigned short *g_txt_PC_FAILEDTOLOAD;
extern char *g_unk00ed474c;
extern i32 g_unk0109b268;

void Unk_00a1b3f0(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_PC_FAILEDTOLOAD, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3,
                    NULL, 0, MenuA);
    if (saveload_cardtype != 2) {
        g_unk0109b268 = 1;
    }
    if (g_unk0109b268 != 0) {
        MenuSmartTextEx(g_unk00ed474c, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3, NULL, 0,
                        MenuA);
    }
}

extern unsigned short *g_txt_GEN_CORRUPTLOAD;

void Unk_00a1b4f0(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_GEN_CORRUPTLOAD, 0.0f, 0.0f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                    NULL, 0, MenuA);
}

extern unsigned short *g_txt_GEN_FORMATTING;

static void MenuDrawFormattingMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_GEN_FORMATTING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                    NULL, 0, MenuA);
}

extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;

static void MenuDrawFormattedMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_PC_FORMATTINGCOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB,
                    1.5f, 3, NULL, 0, MenuA);
}

extern unsigned short *g_txt_GEN_DELETING;

static void MenuDrawDeletingMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_GEN_DELETING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                    NULL, 0, MenuA);
}

extern unsigned short *g_txt_PC_DELETECOMPLETE;

// from saga-pc gameapi/gamemenuall.cpp
static void MenuDrawDeletedMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx((char *)g_txt_PC_DELETECOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f,
                    3, NULL, 0, MenuA);
}

extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;

static i32 MenuFormattingResultShown = 0;

// from lb1 gameapi/saveload_unk.cpp
#include <xmmintrin.h>
extern i32 g_unk0109b350;
extern i32 MenuA;
extern f32 MenuTextScale;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;

void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);

void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha);

extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;

void Unk_006c7300(void) {
    char message[1024];
    f32 scale = MenuTextScale;
    sprintf(message, (char *)g_txt_PC_AUTOSAVE_ENABLED, g_unk0109b350 + 1);
    MenuSmartTextEx(message, 0.0f, 0.45f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0, MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuDrawFormatting(MENU *menu) {
    if (memcard_formatting != 0 || memcard_formatme != 0 || memcard_formatmessage_delay > 0.0f) {
        MenuFormattingResultShown = 0;
        MenuDrawFormattingMessage();
        return;
    }
    if (memcard_formatfailed != 0) {
        if (MenuFormattingResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuFormattingResultShown = 1;
        }
        return;
    }
    if (MenuFormattingResultShown == 0) {
        MenuAlpha = 0.0f;
        MenuA = 0;
        MenuFormattingResultShown = 1;
    }
    MenuDrawFormattedMessage();
}

static i32 MenuDeleteResultShown = 0;

u8 MENUHEADERB = 0xff;

u8 MENUHEADERG = 0x7f;

u8 MENUHEADERR = 0;
extern char MenuHeader[];

extern unsigned short *apitxt_DELETEGAME;

char MenuHeader[64];

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawDeleting(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)apitxt_DELETEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (memcard_deleteneeded != 0 || memcard_deletestarted != 0 || memcard_deletemessage_delay > 0.0f) {
        MenuDeleteResultShown = 0;
        MenuDrawDeletingMessage();
    } else if (memcard_deletefailed != 0) {
        if (MenuDeleteResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuDeleteResultShown = 1;
        }
    } else {
        if (MenuDeleteResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuDeleteResultShown = 1;
        }
        MenuDrawDeletedMessage();
    }
}

void MenuDrawFileCorrupt(MENU *menu) {
    char message[1024];
    sprintf(message, (char *)g_txt_GEN_CORRUPTLOAD);
    MenuSmartTextEx(message, 0.0f, 0.0f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.7f,
                    4, NULL, 0, MenuA);
}

static i32 MenuSaveResultShown = 0;

extern unsigned short *g_txt_GEN_SAVEGAME;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawSaving(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (memcard_saveneeded != 0 || memcard_savestarted != 0 || memcard_savemessage_delay > 0.0f) {
        MenuSaveResultShown = 0;
        MenuDrawSavingMessage();
    } else if (memcard_savefailed != 0) {
        if (MenuSaveResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuSaveResultShown = 1;
        }
        MenuDrawSaveFailedMessage();
    } else {
        if (MenuSaveResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuSaveResultShown = 1;
        }
        MenuDrawSavedMessage();
    }
}

static i32 MenuLoadResultShown = 0;
extern unsigned short *apitxt_LOADGAME;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawLoading(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (memcard_loadneeded != 0 || memcard_loadstarted != 0 || memcard_loadmessage_delay > 0.0f) {
        g_unk0109b268 = 0;
        MenuLoadResultShown = 0;
        Unk_00a1b2f0();
    } else if (memcard_loadfailed != 0) {
        if (MenuLoadResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuLoadResultShown = 1;
        }
        Unk_00a1b3f0();
    } else if (memcard_loadcorrupt != 0) {
        if (MenuLoadResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuLoadResultShown = 1;
        }
        Unk_00a1b4f0();
    } else {
        if (MenuLoadResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuLoadResultShown = 1;
        }
        Unk_00a1b370();
    }
}

extern unsigned short *g_txt_GEN_CANCEL;

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

extern unsigned short *apitxt_RETRY;

extern f32 MENUBOTY;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center) {
    SmartTextEx(text, x, y, z, sx, sy, sz, align, red, green, blue, max_width, center, NULL, 0, 128, 0);
}

extern unsigned short *g_txt_GEN_OK;

void (*drawslotsfn)(MENU *, f32) = APIMenuDrawMemCardSlots;
extern i32 Menu_DisableCancel;

extern unsigned short *apitxt_NO;

extern unsigned short *apitxt_YES;

extern unsigned short *apitxt_CONFIRMDELETE;

extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;

extern i32 MenuASCancelFinished;

void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);

extern unsigned short *apitxt_CONFIRMLOAD;

extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;

extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;

extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;

extern const char *g_pcStringTable[40];
extern i32 g_pcStringsInit;
void PCInitStrings(void);

static inline const char *MenuSettingsString(i32 index) {
    if (!g_pcStringsInit) {
        PCInitStrings();
    }
    return g_pcStringTable[index];
}

struct DisplayMode006c80d0 {
    i32 width;
    i32 height;
    i32 refresh_rate;
    i32 fc;
};
struct NUDISPLAYMODE;
extern f32 MenuAlpha;

static inline bool MenuShadowsChangeable(void) {
    return g_d3dCoreGrab.next_multisample == 0 || g_PCSettings.f45c == 1;
}

void (*headerdrawfn)(void) = DrawMenuHeader;

extern unsigned short *apitxt_YES;
extern unsigned short *apitxt_NO;
extern unsigned short *g_txt_GEN_OK;
extern unsigned short *g_txt_GEN_CANCEL;
extern unsigned short *apitxt_RETRY;
extern unsigned short *g_txt_GEN_SLOT;
extern unsigned short *g_txt_GEN_PRESENT;
extern unsigned short *g_txt_GEN_EMPTY;
extern unsigned short *g_txt_GEN_NOSPACE;
unsigned short *g_txt_GEN_SAVEGAME = (unsigned short *)"Save Game";
extern unsigned short *apitxt_LOADGAME;
extern unsigned short *apitxt_DELETEGAME;
extern unsigned short *g_txt_GEN_GAMESAVED;
extern unsigned short *g_txt_GEN_GAMELOADED;
extern unsigned short *g_txt_GEN_DELETING;
extern unsigned short *g_txt_GEN_FORMATTING;
extern unsigned short *g_txt_GEN_CORRUPTLOAD;
extern unsigned short *apitxt_CONFIRMLOAD;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;
unsigned short *g_txt_GEN_NEWSAVE = (unsigned short *)"New Save";
extern unsigned short *g_txt_GEN_SELECT;
extern unsigned short *g_txt_GEN_BACK;
extern unsigned short *apitxt_CONFIRMDELETE;
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
extern unsigned short *g_txt_PC_GAMESAVING;
extern unsigned short *g_txt_PC_GAMELOADING;
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
extern unsigned short *g_txt_PC_FAILEDTOSAVE;
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;
extern unsigned short *g_txt_PC_NODATAAVAILABLE;
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;
extern unsigned short *g_txt_PC_DELETECOMPLETE;
extern unsigned short *apitxt_NOTENOUGHSPACE;
extern unsigned short *g_txt_GAMENAME;
extern char *TextInputButtonGlyphs[12];
extern char *TextInputAxisGlyphs[4];

extern char *g_unk00ed474c;
extern f32 memcard_autosavecanceldelay;
extern f32 TextScaleX;
extern f32 TextScaleY;
extern f32 QFONTSCALEX;
extern f32 QFONTSCALEY;
extern f32 SmartTextDefaultWidth;
extern f32 g_unk0099eff8;
extern u8 text_preset_r[12];
extern u8 text_preset_g[12];
extern u8 text_preset_b[12];
extern u32 Unk0099f020;
extern i32 Unk0099f024;
extern f32 STCOORDSCALE;
extern f32 g_unk00ed59a8;
extern char *TextInputButtonGlyphs[12];
extern char *TextInputAxisGlyphs[4];
extern i32 Unk0099f070;
extern i32 g_unk0099f074;
extern i32 Unk0099f078;
extern char g_getbutton_buf[80];
extern i32 dme_rgb;
extern i32 dme_align;
extern i32 memcard_slot;
extern i32 memcard_loadneeded;
extern i32 memcard_loadstarted;
extern i32 memcard_loadfailed;
extern i32 memcard_loadcorrupt;
extern i32 memcard_saveneeded;
extern i32 memcard_savestarted;
extern i32 memcard_savefailed;
extern i32 memcard_autosaveneeded;
extern i32 memcard_autosavestarted;
extern f32 memcard_autosavepredelay;
extern f32 memcard_autosavepostdelay;
extern i32 memcard_autosaveinprogress;
extern i32 memcard_autosavedisabled;
extern i32 memcard_deleteneeded;
extern i32 memcard_deletestarted;
extern i32 memcard_deletefailed;
extern i32 memcard_formatme;
extern i32 memcard_formatting;
extern i32 memcard_formatfailed;
extern i32 memcard_justformatted;
extern f32 memcard_loadmessage_delay;
extern f32 memcard_savemessage_delay;
extern f32 memcard_formatmessage_delay;
extern f32 memcard_createmessage_delay;
extern f32 memcard_deletemessage_delay;
extern f32 memcard_loadresult_delay;
extern f32 memcard_saveresult_delay;
extern f32 memcard_formatresult_delay;
extern f32 memcard_createresult_delay;
extern f32 memcard_deleteresult_delay;
extern f32 memcard_message_delay;
extern f32 memcard_result_delay;
extern i32 memcard_autosaveenabled;
extern i32 memcard_cardchanged;
extern void *memcard_savedata;
extern void *memcard_savedatabuffer;
extern i32 memcard_savedatasize;
extern i32 memcard_autosave;
extern SAVE_HASH_FN memcard_hashfn;
extern i32 g_saveUnk00ad741c;
extern void *memcard_headerdata;
extern void *memcard_headerdatabuffer;
extern i32 memcard_headerdatasize;
extern SAVE_VOID_FN savesuccessfn;
extern struct vufnt_s *QFont2D;
extern struct vufnt_s *QFont2DLower;
extern struct vufnt_s *QFont2DZ;
extern struct vufnt_s *QFont3D;
extern struct vufnt_s *QFont3DZ;
extern VUFNT *SmartTextFont;
extern void *g_unk0109b380;
extern i32 create_qfont2dlower;
extern i32 create_qfont2dz;
extern i32 create_qfont3d;
extern i32 create_qfont3dz;
extern f32 TextCrawlTime;
extern i32 followon_line;
extern i32 TextPrintMode;
extern i32 buttonmapfn;
extern i32 g_unk00ad7470;
extern i32 MessageMtlInit;
extern i32 MenuMemCardFade;

char *g_unk00ed474c = " ";
f32 memcard_autosavecanceldelay = 1.5f;
f32 TextScaleX = 1.0f;
f32 TextScaleY = 1.0f;
f32 QFONTSCALEX = 1.0f;
f32 QFONTSCALEY = 1.0f;
f32 SmartTextDefaultWidth = 1.5f;
f32 g_unk0099eff8 = 0.004f;
u8 text_preset_r[12] = {128, 128, 0, 0, 0, 128, 128, 128, 0, 0, 0, 0};
u8 text_preset_g[12] = {128, 0, 128, 0, 128, 0, 128, 96, 0, 0, 0, 0};
u8 text_preset_b[12] = {128, 0, 0, 128, 128, 128, 0, 0, 0, 0, 0, 0};
u32 Unk0099f020 = 0x80808080;
i32 Unk0099f024 = 1;
f32 STCOORDSCALE = 1.0f;
f32 g_unk00ed59a8 = 1.0f;
char *TextInputButtonGlyphs[12] = {"\xd4\xb1", "\xd4\xb2", "\xd4\xb3", "\xd4\xb4", "\xd4\xb5", "\xd4\xb6",
                                   "\xd4\xbd", "\xd4\xbe", "",         "",         "\xd4\xb8", "\xd4\xb7"};
char *TextInputAxisGlyphs[4] = {"\xd4\xbc", "\xd4\xba", "\xd4\xb9", "\xd4\xbb"};
i32 Unk0099f070 = -1;
i32 g_unk0099f074 = -1;
i32 Unk0099f078 = -1;
char g_getbutton_buf[80] = "\?\?\?";
i32 dme_rgb = 0;
i32 dme_align = 0;
i32 memcard_slot = 0;
i32 memcard_loadneeded = 0;
i32 memcard_loadstarted = 0;
i32 memcard_loadfailed = 0;
i32 memcard_loadcorrupt = 0;
i32 memcard_saveneeded = 0;
i32 memcard_savestarted = 0;
i32 memcard_savefailed = 0;
i32 memcard_autosaveneeded = 0;
i32 memcard_autosavestarted = 0;
f32 memcard_autosavepredelay = 0.0f;
f32 memcard_autosavepostdelay = 0.0f;
i32 memcard_autosaveinprogress = 0;
i32 memcard_autosavedisabled = 0;
i32 memcard_deleteneeded = 0;
i32 memcard_deletestarted = 0;
i32 memcard_deletefailed = 0;
i32 memcard_formatme = 0;
i32 memcard_formatting = 0;
i32 memcard_formatfailed = 0;
i32 memcard_justformatted = 0;
f32 memcard_loadmessage_delay = 0.0f;
f32 memcard_savemessage_delay = 0.0f;
f32 memcard_formatmessage_delay = 0.0f;
f32 memcard_createmessage_delay = 0.0f;
f32 memcard_deletemessage_delay = 0.0f;
f32 memcard_loadresult_delay = 0.0f;
f32 memcard_saveresult_delay = 0.0f;
f32 memcard_formatresult_delay = 0.0f;
f32 memcard_createresult_delay = 0.0f;
f32 memcard_deleteresult_delay = 0.0f;
f32 memcard_message_delay = 0.0f;
f32 memcard_result_delay = 0.0f;
i32 memcard_autosaveenabled = 0;
i32 memcard_cardchanged = 0;
void *memcard_savedata = 0;
void *memcard_savedatabuffer = 0;
i32 memcard_savedatasize = 0;
i32 memcard_autosave = 0;
SAVE_HASH_FN memcard_hashfn = {0};
i32 g_saveUnk00ad741c = 0;
void *memcard_headerdata = 0;
void *memcard_headerdatabuffer = 0;
i32 memcard_headerdatasize = 0;
SAVE_VOID_FN savesuccessfn = {0};
struct vufnt_s *QFont2D = 0;
struct vufnt_s *QFont2DLower = 0;
struct vufnt_s *QFont2DZ = 0;
struct vufnt_s *QFont3D = 0;
struct vufnt_s *QFont3DZ = 0;
VUFNT *SmartTextFont = 0;
void *g_unk0109b380 = 0;
i32 create_qfont2dlower = 0;
i32 create_qfont2dz = 0;
i32 create_qfont3d = 0;
i32 create_qfont3dz = 0;
f32 TextCrawlTime = 0.0f;
i32 followon_line = 0;
i32 TextPrintMode = 0;
i32 buttonmapfn = 0;
i32 g_unk00ad7470 = 0;
i32 MessageMtlInit = 0;
i32 MenuMemCardFade = 0;

// from saga gameapi/gamemenuall.cpp
void APIMenuDrawGameState(f32 x, f32 y, i32 highlight, i32 slot) {
    char label[32];
    i32 red;
    i32 green;
    i32 blue;
    if (highlight != 0) {
        if (menu_flash != 0) {
            red = MENUFLASH0R;
            green = MENUFLASH0G;
            blue = MENUFLASH0B;
        } else {
            red = MENUFLASH1R;
            green = MENUFLASH1G;
            blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
            red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
            green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
            blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
        }
    } else {
        red = MENUFLASH1R;
        green = MENUFLASH1G;
        blue = MENUFLASH1B;
    }
    sprintf(label, "%s %i", (char *)g_txt_GEN_SLOT, slot + 1);
    MenuText3DShadow(label, x, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue, (u8)MenuA);
    if (saveload_slotused[slot] != 0) {
        MenuSmartTextEx((char *)g_txt_GEN_PRESENT, x, (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0,
                        MENUNORMALR, MENUNORMALG, MENUNORMALB, 0.4f, 2, NULL, 0, MenuA);
    } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
        MenuSmartTextEx((char *)g_txt_GEN_EMPTY, x, (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0,
                        MENUNORMALR, MENUNORMALG, MENUNORMALB, 0.4f, 2, NULL, 0, MenuA);
    } else {
        MenuSmartTextEx((char *)g_txt_GEN_NOSPACE, x, (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0,
                        MENUWARNR, MENUWARNG, MENUWARNB, 0.4f, 2, NULL, 0, MenuA);
    }
}
