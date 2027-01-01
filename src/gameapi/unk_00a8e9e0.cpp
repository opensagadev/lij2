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
typedef void (*SAVE_VOID_FN)(void);

extern i32 MenuA;
extern f32 MenuTextScale;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
typedef i32 (*SAVE_HASH_FN)(void);

#undef IS_BUTTON

void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

extern f32 MENUDY;
extern char MenuHeader[];
void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);

void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha);

extern i32 header_b;

extern i32 header_g;

extern i32 header_r;

void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue);

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

void Unk_00a1b070(void);

extern i32 Menu_Overwriteflag;
void Unk_006c7300(void);

extern u8 MENUHEADERB;

extern u8 MENUHEADERG;

extern u8 MENUHEADERR;

extern char MenuHeader[];
extern char MenuHeader[64];

extern u16 *g_txt_GEN_SAVEGAME;
extern u16 *apitxt_LOADGAME;
extern u16 *g_txt_GEN_CANCEL;
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

extern u16 *apitxt_RETRY;
extern f32 MENUBOTY;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void DrawMenuEntry(MENU *menu, char *text) {
    _DrawMenuEntryEx(menu, text, MenuA);
}

extern u16 *g_txt_GEN_OK;

void DrawMenuEntryCancel(MENU *menu) {
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawNoMemoryCard(MENU *menu) {
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_RETRY, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

void MenuDrawWarningCancel(MENU *menu) {
    Unk_00a1b070();
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

extern u16 *apitxt_NO;
extern u16 *apitxt_YES;
extern u16 *apitxt_CONFIRMDELETE;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawDeleteConfirm(MENU *menu) {
    MenuSmartTextEx((char *)apitxt_CONFIRMDELETE, 0.0f, 0.0f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern u16 *g_txt_GEN_OVERWRITEWARNING;
extern u16 *g_txt_GEN_CONFIRMSAVE;
extern u16 *g_txt_GEN_CONFIRMOVERWRITE;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawSaveConfirm(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (Menu_Overwriteflag != 0) {
        MenuDrawTextColoured((char *)g_txt_GEN_OVERWRITEWARNING, MENUNORMALR, MENUNORMALG, MENUNORMALB);
        MenuSmartTextEx((char *)g_txt_GEN_CONFIRMOVERWRITE, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                        MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    } else {
        MenuSmartTextEx((char *)g_txt_GEN_CONFIRMSAVE, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                        MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    }
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

void MenuDrawWarningOk(MENU *menu) {
    Unk_006c7300();
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
}

extern i32 MenuASCancelFinished;

void MenuDrawAutoSaveCancel(MENU *menu) {
    if (!MenuASCancelFinished) {
        menu->draw_y = MENUBOTY;
        _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
    }
}

void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);

extern u16 *apitxt_CONFIRMLOAD;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawLoadConfirm(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuText3DShadow((char *)apitxt_CONFIRMLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                     MENUNORMALG, MENUNORMALB, (u8)MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern u16 *g_txt_GEN_DOYOUWANTTOABORTLOAD;

// from lij1 gameapi/saveload_unk.cpp
#include <string.h>
#include <xmmintrin.h>
i32 NuStrCpy(char *dst, const char *src);
extern i32 MenuA;
extern f32 MenuTextScale;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;

typedef struct menu_sLb1 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x76];
    i32 draw_item; // 0x8c
    u8 pad90[0x8];
    f32 draw_y; // 0x98
    u8 pad9c[0x44];
} MENULb1;

extern f32 MENUDY;
extern char MenuHeader[];
void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
void _DrawMenuEntryEx(struct menu_s *, char *, unsigned char);
typedef void (*_DrawMenuEntryEx_fn)(MENULb1 *menu, char *text, u8 alpha);

void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha);

extern u8 MENUHEADERB;
extern i32 header_b;
extern u8 MENUHEADERG;
extern i32 header_g;
extern u8 MENUHEADERR;
extern i32 header_r;
extern char MenuHeader[64];
extern u16 *g_txt_GEN_SAVEGAME;
extern f32 MENUBOTY;
extern u16 *apitxt_NO;
extern u16 *apitxt_YES;
extern char *apitxt_DOYOUWANTTOABORT;

// from lij1 gameapi/saveload_unk.cpp
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <d3d9types.h>
i32 NuStrCpy(char *dst, const char *src);
extern i32 MenuA;
extern f32 MenuTextScale;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;

typedef struct menu_sLb1_a8f040 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x76];
    i32 draw_item; // 0x8c
    u8 pad90[0x8];
    f32 draw_y; // 0x98
    u8 pad9c[0x44];
} MENULb1_a8f040;

extern f32 MENUDY;
extern char MenuHeader[];
void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
void _DrawMenuEntryEx(struct menu_s *, char *, unsigned char);
typedef void (*_DrawMenuEntryEx_fn_a8f040)(MENULb1_a8f040 *menu, char *text, u8 alpha);

void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha);

extern u8 MENUHEADERB;
extern i32 header_b;
extern u8 MENUHEADERG;
extern i32 header_g;
extern u8 MENUHEADERR;
extern i32 header_r;
extern char MenuHeader[64];
extern u16 *g_txt_GEN_SAVEGAME;
extern f32 MENUBOTY;
extern u16 *apitxt_NO;
extern u16 *apitxt_YES;
extern char *g_unk00ed4720;

void MenuDrawSaveCancel(struct menu_s *menu_) {
    MENULb1_a8f040 *menu = (MENULb1_a8f040 *)menu_;
    NuStrCpy(MenuHeader, (*(char **)&g_txt_GEN_SAVEGAME));
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuSmartTextEx(g_unk00ed4720, 0.0f, 0.15f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB,
                    1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    ((_DrawMenuEntryEx_fn_a8f040)_DrawMenuEntryEx)(menu, (*(char **)&apitxt_YES), (u8)MenuA);
    ((_DrawMenuEntryEx_fn_a8f040)_DrawMenuEntryEx)(menu, (*(char **)&apitxt_NO), (u8)MenuA);
}

void FUN_00a8f130(struct menu_s *menu_) {
    MENULb1 *menu = (MENULb1 *)menu_;
    NuStrCpy(MenuHeader, (*(char **)&g_txt_GEN_SAVEGAME));
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuSmartTextEx(apitxt_DOYOUWANTTOABORT, 0.0f, 0.15f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                    MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    ((_DrawMenuEntryEx_fn)_DrawMenuEntryEx)(menu, (*(char **)&apitxt_YES), (u8)MenuA);
    ((_DrawMenuEntryEx_fn)_DrawMenuEntryEx)(menu, (*(char **)&apitxt_NO), (u8)MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawLoadCancel(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuSmartTextEx((char *)g_txt_GEN_DOYOUWANTTOABORTLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern u16 *apitxt_DOYOUWANTTOABORTFORMAT;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawFormatCancel(MENU *menu) {
    MenuSmartTextEx((char *)apitxt_DOYOUWANTTOABORTFORMAT, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern u16 *apitxt_YES;
extern u16 *apitxt_NO;
extern u16 *g_txt_GEN_OK;
extern u16 *g_txt_GEN_CANCEL;
extern u16 *apitxt_RETRY;
extern u16 *g_txt_GEN_SAVEGAME;
extern u16 *apitxt_LOADGAME;
extern u16 *apitxt_CONFIRMLOAD;
extern u16 *g_txt_GEN_CONFIRMSAVE;
extern u16 *g_txt_GEN_CONFIRMOVERWRITE;
extern u16 *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern u16 *apitxt_DOYOUWANTTOABORTFORMAT;
extern u16 *apitxt_CONFIRMDELETE;
extern u16 *g_txt_GEN_OVERWRITEWARNING;

extern i32 menu_flash;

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

void DrawMenuEntryOk(MENU *menu) {
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
}

extern const char *g_pcStringTable[40];

extern i32 g_pcStringsInit;

void PCInitStrings(void);

static inline const char *MenuSettingsString(i32 index) {
    if (!g_pcStringsInit) {
        PCInitStrings();
    }
    return g_pcStringTable[index];
}

struct DisplayMode00a97160 {
    i32 width;
    i32 height;
    i32 refresh_rate;
    i32 fc;
};

struct NUDISPLAYMODE;

extern f32 MenuAlpha;

// from lij1 gameapi/cutscene/unk_006a7730.cpp
struct GCutscene;
struct TfAnim;
struct instnugcutscene_s;
struct GCutscene;
struct TfAnim;
struct instnugcutscene_s;
i32 StateAnimEvaluate(void *animation, u8 *index, u8 *out, f32 frame);
void FUN_00a8bf10(void *inst_p, f32 frame, i32 paused);
struct CutUpdateInst_s;
extern i32 g_unk00ed33a4;
extern i32 g_unk00ed33a8;
extern i32 g_unk00ed33ac;
void FUN_009db6e0(instnugcutscene_s *instance, f32 frame);
void GCutsceneFireItemCallback2(GCutscene *cs, float t, void *user);
static void CutSceneTriggerSysUpdate(CutUpdateInst_s *instance, f32 frame);

struct CutDrawScene_s {
    u8 pad00[0x8];
    f32 duration; // 0x8
};

struct CutDrawInst_s {
    u8 pad00[0x58];
    CutDrawScene_s *scene; // 0x58
    u8 pad5c[0x2c];
    u32 flags_88;      // 0x88
    u32 flags_8c;      // 0x8c
    f32 current_frame; // 0x90
    u8 pad94[0x4];
    f32 render_frame; // 0x98
    u8 pad9c[0xc];
    void *camera_instance;    // 0xa8
    void *rigid_instance;     // 0xac
    void *character_instance; // 0xb0
    void *locator_instance;   // 0xb4
    void *trigger_instance;   // 0xb8
};

void FUN_00a94fe0(CutDrawInst_s *instance) {
    instance->render_frame = instance->current_frame;
    CutDrawScene_s *scene = instance->scene;
    if (instance->flags_88 & 0x40000) {
        if (g_unk00ed33a4 != 0 && instance->camera_instance != NULL) {
            FUN_009db6e0((instnugcutscene_s *)instance, scene->duration - instance->current_frame);
        }
        if (g_unk00ed33ac != 0 && instance->character_instance != NULL) {
            GCutsceneFireItemCallback2((GCutscene *)instance, scene->duration - instance->render_frame, (void *)1);
        }
        if (instance->trigger_instance != NULL) {
            CutSceneTriggerSysUpdate((CutUpdateInst_s *)instance, scene->duration - instance->render_frame);
        }
        if (g_unk00ed33a8 != 0 && instance->rigid_instance != NULL) {
            FUN_00a8bf10(instance, scene->duration - instance->render_frame, 1);
        }
    } else {
        if (g_unk00ed33a4 != 0 && instance->camera_instance != NULL) {
            FUN_009db6e0((instnugcutscene_s *)instance, instance->current_frame);
        }
        if (g_unk00ed33ac != 0 && instance->character_instance != NULL) {
            GCutsceneFireItemCallback2((GCutscene *)instance, instance->render_frame, (void *)1);
        }
        if (instance->trigger_instance != NULL) {
            CutSceneTriggerSysUpdate((CutUpdateInst_s *)instance, instance->render_frame);
        }
        if (g_unk00ed33a8 != 0 && instance->rigid_instance != NULL) {
            FUN_00a8bf10(instance, instance->render_frame, 1);
        }
    }
}

struct CutTrigEvent_s {
    i16 index; // 0x0
    u8 pad02[0x6];
    void *state_animation; // 0x8
};

struct CutTrigSystem_s {
    i32 count;              // 0x0
    CutTrigEvent_s *events; // 0x4
};

struct CutTrigState_s {
    u8 state_index;
};

struct CutTrigFlag_s {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03;
};

struct CutTrigOwner_s {
    u8 pad00[0xc];
    CutTrigFlag_s *trigger_states; // 0xc
};

struct CutTrigInst_s {
    CutTrigState_s *states; // 0x0
    CutTrigOwner_s *owner;  // 0x4
};

struct CutUpdateScene_s {
    i32 version; // 0x0
    u8 pad04[0x4];
    f32 duration; // 0x8
    u8 pad0c[0x18];
    CutTrigSystem_s *trigger_system; // 0x24
    u8 pad28[0x4];
    char *filename; // 0x2c
    u8 pad30[0x8];
    u32 flags; // 0x38
    u8 pad3c[0x4];
    u8 last_stream; // 0x40
    u8 pad41[0x3];
};

struct CutUpdateInst_s {
    u8 pad00[0x8];
    f32 current_frame; // 0x8
    u8 pad0c[0xc];
    f32 matrix[16];                // 0x18
    CutUpdateScene_s *scene;       // 0x58
    CutUpdateScene_s *saved_scene; // 0x5c
    f32 center[3];                 // 0x60
    f32 bounds_min[3];             // 0x6c
    f32 bounds_max[3];             // 0x78
    f32 radius_squared;            // 0x84

    union {
        u32 flags_88; // CutInstFlag_e

        struct {
            u32 advancing : 1;        // 0x1
            u32 playing : 1;          // 0x2
            u32 paused_flag : 1;      // 0x4
            u32 loop : 1;             // 0x8
            u32 ping_pong : 1;        // 0x10
            u32 hold_first_frame : 1; // 0x20
            u32 auto_start : 1;       // 0x40
            u32 flags_88_bits_7_9 : 3;
            u32 visible : 1;              // 0x400
            u32 suspended : 1;            // 0x800
            u32 ended : 1;                // 0x1000
            i32 repeat_count : 5;         // 0x88:13
            u32 reverse : 1;              // 0x40000
            u32 synchro : 8;              // 0x88:19
            u32 next_stream_ready : 1;    // 0x8000000
            i32 active_stream_buffer : 1; // 0x88:28
            u32 streamed : 1;             // 0x20000000
            u32 skipping : 1;             // 0x40000000
            u32 flags_88_bit_31 : 1;
        };
    };

    union {
        u32 flags_8c; // CutPlayFlag_e

        struct {
            i32 skip_frames : 4;
            u32 skippable : 1;       // 0x10
            u32 sfx_fixup : 1;       // 0x20
            u32 hold_last_frame : 1; // 0x40
            u32 stream_loading : 1;  // 0x80
            u32 flags_8c_bit_8 : 1;
            u32 lock_player : 1; // 0x200
            u32 stream_skip : 1; // 0x400
            u32 flags_8c_bit_11 : 1;
            u32 camera_changed : 1; // 0x1000
        };
    };

    u8 pad90[0x8];
    f32 render_frame; // 0x98
    f32 rate;         // 0x9c
    u8 pada0[0x8];
    void *camera_instance;                   // 0xa8
    void *rigid_instance;                    // 0xac
    void *character_instance;                // 0xb0
    void *locator_instance;                  // 0xb4
    CutTrigInst_s *trigger_instance;         // 0xb8
    CutUpdateInst_s *chained_instance;       // 0xbc
    void (*end_callback)(CutUpdateInst_s *); // 0xc0
    u8 padc4[0x4];
    void *stream_buffers[2]; // 0xc8
    u8 padd0[0x14];
    u16 skip_countdown; // 0xe4
    u8 pade6[0x5];
    u8 stream_index;          // 0xeb
    f32 accumulated_duration; // 0xec
    f32 elapsed;              // 0xf0
    u8 padf4[0x4];
    void *volatile pending_stream; // 0xf8
    u8 padfc[0x4];
    CutUpdateInst_s *queued_stream_instance; // 0x100
};

i32 StateAnimEvaluate(TfAnim *a, u8 *idx, u8 *value, f32 t);

static void CutSceneTriggerSysUpdate(CutUpdateInst_s *instance, f32 frame) {
    CutTrigInst_s *states = instance->trigger_instance;
    CutTrigSystem_s *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        CutTrigEvent_s *event = &system->events[i];
        u8 value;
        if (event->state_animation != NULL) {
            CutTrigState_s *state = &states->states[i];
            if (StateAnimEvaluate((TfAnim *)event->state_animation, &state->state_index, &value, frame) != 0) {
                if (value != 0) {
                    states->owner->trigger_states[event->index].flags |= 1;
                } else {
                    states->owner->trigger_states[event->index].flags &= ~1;
                }
            }
        }
    }
}

// from lij1 gameapi/cutscene/unk_006a7730.cpp
struct CutLocType_s;

struct CutLocSys_s {
    char *locators;      // 0x0
    CutLocType_s *types; // 0x4
    u8 count;            // 0x8
    u8 pad09[0x3];
};

struct CutLocScene_s {
    u8 pad00[0x1c];
    CutLocSys_s *locator_system; // 0x1c
};

struct CutLocStates_s {
    char *locators;
};

struct INSTNUGCUTSCENE_V {
    u8 pad00[0x18 - 0x0];
    char matrix[0x40];
    // 0x18
    CutLocScene_s *scene;
    u8 pad5c[0x88 - 0x5c];
    u32 flags_88;
    u8 pad8c[0xb4 - 0x8c];
    CutLocStates_s *locator_instance; // 0xa8
};

void FUN_00a8bde0(void *inst, void *sys, void *state, void *loc, f32 frame, void *matrix, i32 paused);

// from lb1 gameapi/cutscene/gcutscn.cpp
#include <float.h>
struct EndCharInstSys;
struct GCutscene;
typedef struct cut_load_focus_target_s CUT_LOAD_FOCUS_TARGET;

typedef struct cut_load_locator_s {
    // size 0x64
    NUMTX matrix;
    u8 pad40[0x18];
    u8 flags;      // 0x58
    u8 type_index; // 0x59
    u8 pad5a[0xa];
} CUT_LOAD_LOCATOR;

extern u8 CutSceneCameraCTRL;

typedef struct cut_load_locator_type_s {
    u8 pad00[0x4];
    u8 flags; // 0x4
    u8 pad05[0x7];
} CUT_LOAD_LOCATOR_TYPE;

typedef struct cut_load_locator_system_s {
    // size 0xc
    CUT_LOAD_LOCATOR *locators;
    CUT_LOAD_LOCATOR_TYPE *types; // 0x4
    u8 count;                     // 0x8
    u8 pad09[0x3];
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_load_sound_state_s {
    u32 unknown_00[4];
} CUT_LOAD_SOUND_STATE;

typedef struct cut_load_locator_instance_s {
    // size 0x8
    f32 frame;

    union { // size 0x4
        i32 index;
        CUT_LOAD_FOCUS_TARGET *focus;
        CUT_LOAD_SOUND_STATE *sound;
    } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;

typedef struct cut_load_locator_instance_system_s {
    CUT_LOAD_LOCATOR_INSTANCE *locators;
} CUT_LOAD_LOCATOR_INSTANCE_SYSTEM;

extern i32 ReleaseLocatorVfxFn;

struct Unk006c93b0CutScene {
    u8 pad00[0x90];
    f32 f90; // 0x90
    f32 f94; // 0x94
    u8 pad98[0x1c];
    void *end_callback; // 0xb4
};

void instNuGCutSceneEndButNotSystems(Unk006c93b0CutScene *cs);

struct cut_load_locator_instance_system_s;
struct cut_load_locator_instance_s;

#define CUTLOC_PERSISTENT                                                                                                                  \
    0x20 /* its debris effect is one instance that follows the locator                                                                     \
            (AddDebrisEffect) */

#define CUTLOCATOR_DEBRIS 0x1 /* a debris effect by name (LookupDebrisEffectPage) */

#define CUTLOCATOR_LOOK_AT 0x8 /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10    /* a visual effect (LookupLocatorVfxFn) */

typedef struct cut_sound_voice_lifecycle_s {
    u8 pad00[0x80];
    f32 first;  // 0x80
    f32 second; // 0x84
} CUT_SOUND_VOICE_LIFECYCLE;

typedef struct cut_sound_owner_lifecycle_s {
    u8 pad00[0xc];
    CUT_SOUND_VOICE_LIFECYCLE **voices; // 0xc
} CUT_SOUND_OWNER_LIFECYCLE;

typedef struct cut_sound_handle_lifecycle_s {
    // size 0x14
    CUT_SOUND_OWNER_LIFECYCLE *owner;
    u8 pad04[0x4];
    i16 active;      // 0x8
    u16 third_voice; // 0xa
    u8 pad0c[0x2];
    u16 first_voice;  // 0xe
    u16 second_voice; // 0x10
    u8 pad12[0x2];
} CUT_SOUND_HANDLE_LIFECYCLE;

void DebFreeInstantly(i32 *p);

static void CutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance, CUT_LOAD_LOCATOR_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_LOCATOR_INSTANCE *state = &instance->locators[i];
        CUT_LOAD_LOCATOR *locator;
        CUT_LOAD_LOCATOR_TYPE *type;
        state->frame = 0.0f;
        locator = &system->locators[i];
        type = &system->types[locator->type_index];
        if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
            CUT_SOUND_HANDLE_LIFECYCLE *sound = (CUT_SOUND_HANDLE_LIFECYCLE *)state->effect.sound;
            CUT_SOUND_OWNER_LIFECYCLE *owner;
            if (sound->active != 0 && (owner = sound->owner) != NULL) {
                CUT_SOUND_VOICE_LIFECYCLE *voice;
                if (sound->first_voice != 0) {
                    voice = owner->voices[sound->first_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->second_voice != 0) {
                    voice = owner->voices[sound->second_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->third_voice != 0) {
                    voice = owner->voices[sound->third_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
            }
        } else if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
            if ((locator->flags & CUTLOC_PERSISTENT) != 0 && state->effect.index > -1) {
                DebFreeInstantly(&state->effect.index);
            }
        } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
            if ((*(void (*(*))(i32)) & ReleaseLocatorVfxFn) != NULL) {
                (*(void (*(*))(i32)) & ReleaseLocatorVfxFn)(state->effect.index);
            }
            state->effect.index = -1;
            state->frame = 0.0f;
        }
    }
}

void DebFreeInstantly(i32 *handle);

struct EndCharScene {
    u8 pad00[0x1c];
};

struct EndCharInstance {
    u8 pad00[0x58];
    EndCharScene *scene; // 0x58
    u8 pad5c[0x48];
    EndCharInstSys *character_instance; // 0xa4
};

void CutSceneEndCharactersPC(EndCharInstance *owner, f32 frame);
void FUN_0098e4b0(void *inst_p, f32 frame, i32 paused);

struct CutEndScene_s {
    u8 pad00[0x8];
    f32 f8; // 0x8
    u8 pad0c[0x8];
    i32 i14; // 0x14
    u8 pad18[0x4];
    void *i1c; // 0x1c
};

struct CutEndInst_s {
    u8 pad00[0x58];
    CutEndScene_s *scene; // 0x58
    u8 pad5c[0x2c];
    u32 flags_88; // 0x88
    u32 flags_8c; // 0x8c
    f32 f90;      // 0x90
    u8 pad94[0x4];
    f32 f94; // 0x98
    u8 pad9c[0xc];
    u8 *p9c; // 0xa8
    u8 padac[0x4];
    i32 ia4;   // 0xb0
    void *ia8; // 0xb4
};

void CutSceneEndCharactersPC(struct EndCharInstance *owner, f32 frame);
extern u8 ForcePlayEndFrame;
void instNuGCutSceneEndButNotSystems(struct Unk006c93b0CutScene *cs);

void FUN_00a95170(CutEndInst_s *inst) {
    CutEndScene_s *scene = inst->scene;
    instNuGCutSceneEndButNotSystems((struct Unk006c93b0CutScene *)inst);
    inst->f90 = scene->f8;
    inst->flags_8c &= 0xffff7fbf;
    inst->flags_88 = (inst->flags_88 & 0xfffffffd) | 0x1000;
    ForcePlayEndFrame = 1;
    if (inst->flags_88 & 0x40000) {
        if (scene->i14 != 0) {
            FUN_0098e4b0(inst, (f32)(inst->scene->f8 - inst->f90), 0);
        }
        if (inst->ia4 != 0) {
            CutSceneEndCharactersPC((struct EndCharInstance *)inst, inst->scene->f8 - inst->f90);
        }
    } else {
        if (scene->i14 != 0) {
            FUN_0098e4b0(inst, inst->f90, 0);
        }
        if (inst->ia4 != 0) {
            CutSceneEndCharactersPC((struct EndCharInstance *)inst, inst->f90);
        }
    }
    void *ia8 = inst->ia8;
    if (ia8 != NULL) {
        CutSceneEndLocatorsPC((CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)ia8, (CUT_LOAD_LOCATOR_SYSTEM *)scene->i1c);
    }
    ForcePlayEndFrame = 0;
    {
        u8 *q = inst->p9c;
        if (q != NULL && (i8)q[9] >= 0) {
            CutSceneCameraCTRL = 0;
        }
    }
}

// from lb1 gameapi/cutscene/gcutscn.cpp
struct EndCharInstSys;
struct GCutscene;

extern u8 CutSceneCameraCTRL;
extern i32 ReleaseLocatorVfxFn;
struct cut_load_locator_instance_system_s;
struct cut_load_locator_instance_s;
void DebFreeInstantly(i32 *p);
void DebFreeInstantly(i32 *handle);
void CutSceneEndCharactersPC(EndCharInstance *owner, f32 frame);
void FUN_0098e4b0(void *inst_p, f32 frame, i32 paused);
void CutSceneEndCharactersPC(struct EndCharInstance *owner, f32 frame);

void FUN_00a95290(CutEndInst_s *inst) {
    inst->f90 = 1.0f;
    inst->flags_88 &= 0xffffeffd;
    inst->f94 = 1.0f;
    inst->flags_8c &= 0xffff7fbf;
    CutEndScene_s *scene = inst->scene;
    if (inst->flags_88 & 0x40000) {
        if (scene->i14 != 0) {
            FUN_0098e4b0(inst, (f32)(scene->f8 - 1.0), 0);
        }
        if (inst->ia4 != 0) {
            CutSceneEndCharactersPC((struct EndCharInstance *)inst, inst->scene->f8 - inst->f90);
        }
    } else {
        if (scene->i14 != 0) {
            FUN_0098e4b0(inst, 1.0f, 0);
        }
        if (inst->ia4 != 0) {
            CutSceneEndCharactersPC((struct EndCharInstance *)inst, inst->f90);
        }
    }
    if (inst->ia8 != NULL) {
        CutSceneEndLocatorsPC((CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)inst->ia8, (CUT_LOAD_LOCATOR_SYSTEM *)scene->i1c);
    }
    u8 *q = inst->p9c;
    if (q != NULL && (i8)q[9] >= 0) {
        CutSceneCameraCTRL = 0;
    }
}

// from lb1 gameapi/cutscene/gcutscn.cpp
struct GCutscene;

extern u8 CutSceneCameraCTRL;
extern i32 ReleaseLocatorVfxFn;
struct cut_load_locator_instance_system_s;
struct cut_load_locator_instance_s;
void DebFreeInstantly(i32 *p);
void DebFreeInstantly(i32 *handle);
void FUN_0098e4b0(void *inst_p, f32 frame, i32 paused);
extern u8 ForcePlayEndFrame;

void FUN_00a95390(CutEndInst_s *inst, u16 flag) {
    u32 flags = (inst->flags_88 & 0xfffffffd) | ((flag & 1) << 1) | 0x1000 | 1;
    CutEndScene_s *scene = inst->scene;
    inst->f90 = scene->f8;
    inst->flags_88 = flags;
    inst->flags_8c = (inst->flags_8c & 0xffff7fbf) | ((flag & 1) << 6);
    ForcePlayEndFrame = 1;
    if (inst->flags_88 & 0x40000) {
        if (scene->i14 != 0) {
            FUN_0098e4b0(inst, (f32)(inst->scene->f8 - inst->f90), 0);
        }
    } else {
        if (scene->i14 != 0) {
            FUN_0098e4b0(inst, inst->f90, 0);
        }
    }
    if (inst->ia8 != NULL) {
        CutSceneEndLocatorsPC((CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)inst->ia8, (CUT_LOAD_LOCATOR_SYSTEM *)scene->i1c);
    }
    ForcePlayEndFrame = 0;
    u8 *q = inst->p9c;
    if (q != NULL && (i8)q[9] >= 0) {
        CutSceneCameraCTRL = 0;
    }
}

void CutSceneLocatorSysUpdate(INSTNUGCUTSCENE_V *instance, f32 frame, i32 paused) {
    CutLocSys_s *system = instance->scene->locator_system;
    CutLocStates_s *states = instance->locator_instance;
    u32 i;
    for (i = 0; i < system->count; ++i) {
        char *locator = system->locators + i * 0x64;
        if ((*(u8 *)(locator + 0x58) & 3) == 0) {
            if ((instance->flags_88 & 0x80) != 0) {
                FUN_00a8bde0(instance, system, states->locators + i * 8, locator, frame, instance->matrix, paused);
            } else {
                FUN_00a8bde0(instance, system, states->locators + i * 8, locator, frame, NULL, paused);
            }
        }
    }
}

extern "C" void MenuPCVideoSettingsDraw(MENU *menu) {
    char text[256];
    DisplayMode00a97160 *mode = &((DisplayMode00a97160 *)((NUDISPLAYMODE *)g_d3dCoreGrab.modes))[g_d3dCoreGrab.next_mode];
    NuSPrintf(text, "%s: %d x %d", MenuSettingsString(19), mode->width, mode->height);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    NuSPrintf(text, "%s: %dHz", MenuSettingsString(20), mode->refresh_rate);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    const char *value;
    if (g_d3dCoreGrab.next_vsync) {
        value = MenuSettingsString(15);
    } else {
        value = MenuSettingsString(16);
    }
    NuSPrintf(text, "%s: %s", MenuSettingsString(21), value);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    switch (g_unk00ad7294.f0) {
        case 0:
            NuSPrintf(text, "%s: 4:3", MenuSettingsString(22));
            break;
        case 1:
            NuSPrintf(text, "%s: 16:9", MenuSettingsString(22));
            break;
        case 2:
            NuSPrintf(text, "%s: 16:10", MenuSettingsString(22));
            break;
        case 3: {
            const char *automatic = MenuSettingsString(24);
            NuSPrintf(text, "%s: %s", MenuSettingsString(22), automatic);
            break;
        }
        default:
            NuSPrintf(text, "%s: ERROR", MenuSettingsString(22));
            break;
    }
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    if (g_unk00ad7294.f1c) {
        value = MenuSettingsString(6);
    } else {
        value = MenuSettingsString(4);
    }
    NuSPrintf(text, "%s: %s", MenuSettingsString(26), value);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    if (g_unk00ad7294.f18) {
        value = MenuSettingsString(15);
    } else {
        value = MenuSettingsString(16);
    }
    NuSPrintf(text, "%s: %s", MenuSettingsString(23), value);
    _DrawMenuEntryEx(menu, text, (u8)((g_PCSettings.f47d ? 255 : 64) * MenuAlpha));
    if (!(char)(*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).HaveVideoChangesPending() && !g_unk00ad7294.Differs()) {
        NuSPrintf(text, "%s", MenuSettingsString(10));
        _DrawMenuEntryEx(menu, text, (u8)MenuA);
    } else {
        NuSPrintf(text, "%s", MenuSettingsString(8));
        _DrawMenuEntryEx(menu, text, (u8)((menu_flash ? 255 : 0) * MenuAlpha));
    }
    NuSPrintf(text, "%s", MenuSettingsString(17));
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
}

extern f32 MenuVideoConfirmDuration;

// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuPCConfirmSettingsDraw(MENU *menu) {
    char text[256];
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(25), (u8)MenuA);
    NuSPrintf(text, "%s (%ds)", MenuSettingsString(27), (i32)(MenuVideoConfirmDuration - menu->menu_time) + 1);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
}
