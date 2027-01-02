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

extern i32 memcard_autosaveneeded;
extern i32 saveload_autosave;
extern i32 MenuSaveOccurred;
typedef i32 (*SAVE_HASH_FN)(void);

extern i32 memcard_autosave;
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

// from saga-pc gameapi/gamemenuall.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <float.h>
#include <stdlib.h>
extern i32 MenuLoadOccurred;
extern i32 MenuSaveOccurred;
extern i32 memcard_autosavedisabled;
extern "C" f32 memcard_autosavecanceldelay;
extern i32 memcard_slot;
extern i32 memcard_loadneeded;
extern i32 memcard_loadstarted;
extern i32 memcard_loadfailed;
extern i32 memcard_loadcorrupt;
extern i32 memcard_saveneeded;
extern i32 memcard_savestarted;
extern i32 memcard_savefailed;
extern i32 memcard_deleteneeded;
extern i32 memcard_deletestarted;
extern i32 memcard_deletefailed;
extern i32 memcard_formatme;
extern i32 memcard_formatting;
extern i32 memcard_formatfailed;
extern "C" i32 memcard_justformatted;
extern f32 memcard_loadmessage_delay;
extern f32 memcard_savemessage_delay;
extern f32 memcard_formatmessage_delay;
extern "C" f32 memcard_createmessage_delay;
extern f32 memcard_deletemessage_delay;
extern f32 memcard_loadresult_delay;
extern f32 memcard_saveresult_delay;
extern f32 memcard_formatresult_delay;
extern "C" f32 memcard_createresult_delay;
extern f32 memcard_deleteresult_delay;
extern "C" f32 memcard_message_delay;
extern "C" f32 memcard_result_delay;
extern SAVE_HASH_FN memcard_hashfn;
extern "C" SAVE_VOID_FN savesuccessfn;
extern "C" i32 saveload_autosavedisabled;
void UpdateSaveSlots(void);
extern i32 memcard_autosavestarted;
extern f32 memcard_autosavepredelay;
extern f32 memcard_autosavepostdelay;
extern i32 saveload_autosave;
extern i32 saveload_status;
extern i32 saveload_cardtype;
extern i32 saveload_cardformatted;
extern i32 memcard_autosaveneeded;
extern i32 memcard_autosaveinprogress;
extern "C" void *g_unk0109b23c;
extern void *memcard_savedatabuffer;
extern i32 memcard_savedatasize;
extern "C" i32 saveload_error;
typedef i32 (*ChecksumSaveData_fn_9ab250)(void *, i32);
i32 ChecksumSaveData(void *buffer, i32 size);
void saveloadASLoad(i32 slot, void *buffer, i32 size);
extern "C" void saveloadASDelete(i32 slot);
extern "C" void saveloadASFormat(void);
void saveloadASSave(int, void *, int, unsigned int, int);
typedef void (*saveloadASSave_fn)(i32 slot, void *buffer, i32 size, u32 hash);
extern "C" f32 NuTimeGetFrameTime(void);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 MenuLoadOccurred;
extern i32 MenuSaveOccurred;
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
extern void *memcard_savedatabuffer;
extern i32 memcard_savedatasize;
extern SAVE_HASH_FN memcard_hashfn;
extern SAVE_VOID_FN savesuccessfn;
i32 ChecksumSaveData(void *buffer, i32 size);

void UpdateSaveSlots(void) {
    const f32 elapsed = NuTimeGetFrameTime();
    if (memcard_autosavecanceldelay > 0.0f) {
        memcard_autosavecanceldelay -= elapsed;
    }
    if (memcard_loadmessage_delay > 0.0f) {
        memcard_loadmessage_delay -= elapsed;
    } else if (memcard_loadresult_delay > 0.0f) {
        memcard_loadresult_delay -= elapsed;
    }
    if (memcard_savemessage_delay > 0.0f) {
        memcard_savemessage_delay -= elapsed;
    } else if (memcard_saveresult_delay > 0.0f) {
        memcard_saveresult_delay -= elapsed;
    }
    if (memcard_autosavepredelay > 0.0f) {
        memcard_autosavepredelay -= elapsed;
    } else if (memcard_autosavepostdelay > 0.0f) {
        memcard_autosavepostdelay -= elapsed;
        if (memcard_autosavepostdelay <= 0.0f) {
            memcard_autosaveinprogress = 0;
        }
    }
    if (memcard_formatmessage_delay > 0.0f) {
        memcard_formatmessage_delay -= elapsed;
    } else if (memcard_formatresult_delay > 0.0f) {
        memcard_formatresult_delay -= elapsed;
    }
    if (memcard_createmessage_delay > 0.0f) {
        memcard_createmessage_delay -= elapsed;
    } else if (memcard_createresult_delay > 0.0f) {
        memcard_createresult_delay -= elapsed;
    }
    if (memcard_deletemessage_delay > 0.0f) {
        memcard_deletemessage_delay -= elapsed;
    } else if (memcard_deleteresult_delay > 0.0f) {
        memcard_deleteresult_delay -= elapsed;
    }
    if (memcard_message_delay > 0.0f) {
        memcard_message_delay -= elapsed;
    } else if (memcard_result_delay > 0.0f) {
        memcard_result_delay -= elapsed;
    }

    if (saveload_cardtype != 2) {
        memcard_justformatted = 0;
    }
    if (saveload_autosavedisabled != 0) {
        if (memcard_autosavestarted != 0) {
            memcard_savefailed = 1;
            memcard_saveresult_delay = 1.5f;
        }
        memcard_autosavestarted = 0;
        memcard_autosavepredelay = 0.0f;
        memcard_autosaveinprogress = 0;
        memcard_autosaveneeded = 0;
        memcard_autosavepostdelay = 0.0f;
        memcard_autosavedisabled = 1;
        saveload_autosavedisabled = 0;
    }

    if (memcard_loadneeded != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2 && saveload_cardformatted != 0) {
            memcard_loadmessage_delay = 1.5f;
            if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
                memcard_loadneeded = 0;
                memcard_loadstarted = 0;
                memcard_loadfailed = 1;
                return;
            }
            saveloadASLoad(memcard_slot, memcard_savedatabuffer, memcard_savedatasize + 4);
            memcard_loadneeded = 0;
            memcard_loadcorrupt = 0;
            if (saveload_status != 1) {
                memcard_loadstarted = 1;
                memcard_loadfailed = 0;
            } else {
                memcard_loadstarted = 0;
                memcard_loadfailed = 1;
            }
        }
    } else if (memcard_loadstarted != 0 && saveload_status == 1) {
        memcard_loadstarted = 0;
        if (saveload_error == 0) {
            if (((ChecksumSaveData_fn_9ab250)ChecksumSaveData)(memcard_savedatabuffer, memcard_savedatasize) !=
                *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize)) {
                memcard_loadcorrupt = 1;
                saveload_autosave = -1;
            } else {
                memcpy(g_unk0109b23c, memcard_savedatabuffer, memcard_savedatasize);
                MenuLoadOccurred = 1;
            }
        } else {
            memcard_loadfailed = 1;
            saveload_autosave = -1;
        }
    }

    if (memcard_autosaveneeded != 0) {
        memcard_autosaveneeded = 0;
        if (saveload_autosave != -1) {
            memcard_autosavepredelay = 1.0f;
            memcard_autosavestarted = 1;
            memcard_autosaveinprogress = 1;
        }
    } else if (memcard_autosavestarted != 0 && memcard_saveneeded == 0 && memcard_savestarted == 0 && memcard_autosavepredelay <= 0.0f) {
        memcard_slot = saveload_autosave;
        memcard_saveneeded = 1;
    }

    if (memcard_saveneeded != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2 && saveload_cardformatted != 0) {
            i32 save_hash;
            memcard_savemessage_delay = 1.5f;
            if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
                memcard_saveneeded = 0;
                memcard_savestarted = 0;
                memcard_savefailed = 1;
                return;
            }
            save_hash = memcard_hashfn != NULL ? memcard_hashfn() : -1;
            if (memcard_slot != -1) {
                memcpy(memcard_savedatabuffer, g_unk0109b23c, memcard_savedatasize);
                *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize) =
                    ((ChecksumSaveData_fn_9ab250)ChecksumSaveData)(memcard_savedatabuffer, memcard_savedatasize);
                ((saveloadASSave_fn)saveloadASSave)(memcard_slot, memcard_savedatabuffer, memcard_savedatasize + 4, (u32)save_hash);
            }
            memcard_saveneeded = 0;
            memcard_savestarted = 1;
            memcard_savefailed = 0;
            memcard_justformatted = 0;
        }
    } else if (memcard_savestarted != 0 && saveload_status == 1) {
        memcard_savestarted = 0;
        if (saveload_error == 0) {
            MenuSaveOccurred = 1;
            if (savesuccessfn != NULL) {
                savesuccessfn();
            }
        } else {
            memcard_savefailed = 1;
            if (saveload_autosave != -1) {
                saveload_autosavedisabled = 1;
                memcard_saveresult_delay = 1.5f;
                saveload_autosave = -1;
                memcard_autosavedisabled = 1;
            }
            memcard_autosavestarted = 0;
            memcard_autosaveinprogress = 0;
        }
        if (memcard_autosavestarted != 0) {
            memcard_autosavestarted = 0;
            memcard_autosavepostdelay = 1.0f;
        }
    }

    if (memcard_deleteneeded != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2 && saveload_cardformatted != 0) {
            saveloadASDelete(memcard_slot);
            memcard_deleteneeded = 0;
            memcard_deletemessage_delay = 1.5f;
            memcard_deletestarted = 1;
            memcard_deletefailed = 0;
        }
    } else if (memcard_deletestarted != 0 && saveload_status == 1) {
        memcard_deletestarted = 0;
        memcard_deletefailed = 0;
        if (saveload_error != 0) {
            memcard_deletefailed = 1;
        }
    }
    if (memcard_formatme != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2) {
            saveloadASFormat();
            memcard_formatme = 0;
            memcard_formatmessage_delay = 1.5f;
            memcard_formatting = 1;
            memcard_formatfailed = 0;
            memcard_justformatted = 0;
        }
    } else if (memcard_formatting != 0 && saveload_status == 3) {
        memcard_formatting = 0;
        if (saveload_error == 0) {
            memcard_justformatted = 1;
        } else {
            memcard_formatfailed = 1;
        }
    }
}

extern f32 memcard_autosavecanceldelay;

// from saga-pc gameapi/gamemenuall.cpp
i32 TriggerAutoSave(void) {
    if (memcard_autosave_blocked == 0 && memcard_autosave != 0 && memcard_autosaveenabled != 0 && saveload_autosave != -1) {
        memcard_autosaveneeded = 1;
        MenuSaveOccurred = 0;
        return 1;
    }
    return 0;
}

typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(u16 *dst, unsigned char *src);

void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font) {
    u16 *dst2 = destination;
    u16 character;
    if (*source != '\0') {
        do {
            source = NuUnicodeCharFromUTF8(&character, source);
            if (character == 0xac) {
                character = ' ';
            } else if (character == '~') {
                if (*source == '\0') {
                    break;
                }
                source = NuUnicodeCharFromUTF8(&character, source);
                continue;
            }
            *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
            if (*destination == 0xffff) {
                NuUnicodeCharFromUTF8(&character, (unsigned char *)((char *)("\xe2\x96\xa1")));
                *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
                if (*destination == 0xffff) {
                    *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
                }
            }
            ++destination;
        } while (*source != '\0');
        *destination = 0;
        return;
    }
    *destination = 0;
}

extern VUFNT *SmartTextFont;
extern struct vufnt_s *QFont2D;

void Text3DStringEncode(char *source, u16 *destination) {
    void *font = SmartTextFont;
    if (font == 0) {
        font = (*(void **)&QFont2D);
    }
    Text3DStringEncodeEx((u8 *)source, destination, font);
}

extern VUFNT *SmartTextFont;
void NuQFntSet(VUFNT *font);

void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font);

extern VUFNT *SmartTextFont;
extern VUFNT *SmartTextFont;
void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14);

#undef IS_BUTTON

// from lij1 gameapi/saveload_unk.cpp
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
i32 NuStrCpy(char *dst, const char *src);

extern "C" const char *TextInputAxisGlyphs[4] = {
    "\xd4\xbc",
    "\xd4\xba",
    "\xd4\xb9",
    "\xd4\xbb",
};

extern "C" const char *TextInputButtonGlyphs[12] = {
    "\xd4\xb1", "\xd4\xb2", "\xd4\xb3", "\xd4\xb4", "\xd4\xb5", "\xd4\xb6", "\xd4\xbd", "\xd4\xbe", "", "", "\xd4\xb8", "\xd4\xb7",
};

void TextInputGlyphName(i32 code, char *destination) {
    if ((u32)code <= 11U) {
        NuStrCpy(destination, (char *)TextInputButtonGlyphs[code]);
    } else if ((u32)code - 128U <= 3U) {
        NuStrCpy(destination, (char *)TextInputAxisGlyphs[(u32)code - 128U]);
    } else {
        *destination = 0;
    }
}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
    Text3DExLimit(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha, -1, 0);
}

void Text3DEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
    if (QFont2DLower != NULL) {
        VUFNT *saved_font = SmartTextFont;
        SmartTextFont = QFont2DLower;
        Text3DEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha);
        SmartTextFont = saved_font;
    }
}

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

extern MSGMTL_s *MessageMtl;

extern i32 MessageMtlInit;
i32 NuLanguageGet(void);

#define NULANGUAGE_JAPANESE 0

i32 NuStrLen(const char *text);

// from saga gameapi/gamemenuall.cpp
i32 FindNearestBreak(u8 *text, i32 index) {
    i32 japanese = 0;
    i32 ascii_start;
    i32 length;
    i32 forward;
    i32 backward;
    i32 count;
    if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
        japanese = 1;
    }
    while (text[index] >= 0x80 && text[index] <= 0xbf) {
        --index;
    }
    if (text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' && text[index + 1] != ';' && text[index + 1] != ':') {
        return index;
    }
    if (text[index] == '.' && text[index + 1] != '.') {
        return index;
    }
    if (text[index] == '-') {
        return index;
    }
    if (text[index] == ',') {
        return index;
    }
    backward = forward = index;
    count = 0;
    ascii_start = text[index] <= 0x7f;
    length = NuStrLen((char *)text);
    for (;;) {
        ++count;
        if ((japanese && count > 10 && !ascii_start) || count > 30) {
            break;
        }
        if (forward < length - 1) {
            ++forward;
        }
        while (text[forward] >= 0x80 && text[forward] <= 0xbf) {
            ++forward;
        }
        if (backward > 0) {
            --backward;
        }
        while (text[backward] >= 0x80 && text[backward] <= 0xbf) {
            --backward;
        }
        if (text[forward] == ' ' && text[forward + 1] != '!' && text[forward + 1] != '?' && text[forward + 1] != ';' &&
            text[forward + 1] != ':') {
            return forward;
        }
        if (text[forward] == '.' && text[forward + 1] != '.') {
            return forward;
        }
        if (text[forward] == '-') {
            return forward;
        }
        if (text[forward] == ',') {
            return forward;
        }
        if (japanese && ((text[forward] <= 0x7f && !ascii_start) || (text[forward] >= 0x80 && ascii_start))) {
            if (text[forward] == '~') {
                if (forward > 0 && text[forward - 1] == '~') {
                    --forward;
                }
            } else if (forward > 0 && text[forward - 1] == '~' && forward > 1 && text[forward - 2] != '~') {
                --forward;
            }
            return forward;
        }
        if (((text[backward] == ' ' && text[backward + 1] != '!' && text[backward + 1] != '?' && text[backward + 1] != ';' &&
              text[backward + 1] != ':') ||
             (text[backward] == '.' && text[backward + 1] != '.') || text[backward] == '-' || text[backward] == ',')) {
            return backward;
        }
        if (japanese && ((text[backward] <= 0x7f && !ascii_start) || (text[backward] >= 0x80 && ascii_start))) {
            ++backward;
            if (text[backward] == '~') {
                if (backward > 0 && text[backward - 1] == '~') {
                    --backward;
                }
            } else if (backward > 0 && text[backward - 1] == '~' && backward > 1 && text[backward - 2] != '~') {
                --backward;
            }
            return backward;
        }
    }
    if (text[index] == '~') {
        if (index > 0 && text[index - 1] == '~') {
            --index;
        }
    } else if (index > 0 && text[index - 1] == '~' && index > 1 && text[index - 2] != '~') {
        --index;
    }
    return index;
}

void MessageBoxInitMtl(void);

extern f64 g_unk00851018;
i32 NuRndrBeginScene(i32 flags);

void NuRndrEndScene(void);

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 *colours, numtl_s *material);

#define DRAW_MESSAGE_EDGE(x, y, w, h, u0, v0, u1, v1, c0, c1, c2, c3)                                                                      \
    do {                                                                                                                                   \
        u32 colours[4];                                                                                                                    \
        colours[0] = c0;                                                                                                                   \
        colours[1] = c1;                                                                                                                   \
        colours[2] = c2;                                                                                                                   \
        colours[3] = c3;                                                                                                                   \
        NuRndrGradRectUV2di(x, y, w, h, u0, v0, u1, v1, colours, (numtl_s *)MessageMtl);                                                   \
    } while (0)

void DrawMessageBox(i32 unused, f32 x, f32 y, f32 width, f32 height) {
    i32 box_width;
    i32 box_height;
    i32 screen_x;
    i32 screen_y;
    if (MessageMtlInit == 0) {
        MessageBoxInitMtl();
    }
    if (!NuRndrBeginScene(1)) {
        return;
    }
    box_width = width * 10240.0 * g_unk00851018;
    box_height = height * 3584.0 * g_unk00851018;
    screen_x = -(box_width / 2) - (i32)((x + 1.0f) * g_unk00851018 * -10240.0);
    screen_y = -(box_height / 2) - (i32)((y + 1.0f) * g_unk00851018 * -3584.0);
    NuRndrRect2di(screen_x, screen_y, box_width, box_height, 0x80808080, MessageMtl);
    DRAW_MESSAGE_EDGE(screen_x - 30, screen_y, 60, box_height, 0.0f, 0.0f, 0.0f, 1.0f, 0x808080, 0x80808080, 0x808080, 0x80808080);
    DRAW_MESSAGE_EDGE(screen_x + box_width, screen_y, 60, box_height, 1.0f, 0.0f, 1.0f, 1.0f, 0x80808080, 0x808080, 0x80808080, 0x808080);
    DRAW_MESSAGE_EDGE(screen_x, screen_y - 7, box_width, 30, 0.0f, 0.0f, 1.0f, 0.0f, 0x808080, 0x808080, 0x80808080, 0x80808080);
    DRAW_MESSAGE_EDGE(screen_x, screen_y + box_height - 15, box_width, 30, 0.0f, 1.0f, 1.0f, 1.0f, 0x80808080, 0x80808080, 0x808080,
                      0x808080);
    NuRndrEndScene();
}

extern struct vufnt_s *QFont3DZ;
VUFNT *NuQFntLoadPtr(char *, char *, i32, i32, VARIPTR *, VARIPTR *);

extern i32 create_qfont2dlower;
VUFNT *NuQFntDuplicate(VUFNT *, i32, i32, VARIPTR *, VARIPTR *);

extern i32 create_qfont2dz;
extern i32 create_qfont3d;
extern i32 create_qfont3dz;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
VUFNT *LoadGameFont(char *path, char *texture_path, VARIPTR *buffer, VARIPTR *end, i32 plane) {
    QFont2D = NuQFntLoadPtr(path, texture_path, 4, plane, buffer, end);
    if (QFont2D != NULL) {
        if (create_qfont2dlower != 0) {
            QFont2DLower = NuQFntDuplicate(QFont2D, 4, plane - 1, buffer, end);
        }
        if (create_qfont2dz != 0) {
            QFont2DZ = NuQFntDuplicate(QFont2D, 4, 0x40000, buffer, end);
        }
        if (create_qfont3d != 0) {
            QFont3D = NuQFntDuplicate(QFont2D, 0x18, plane, buffer, end);
        }
        if (create_qfont3dz != 0) {
            QFont3DZ = NuQFntDuplicate(QFont2D, 0x4c, plane, buffer, end);
        }
    }
    return QFont2D;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void UnloadGameFont(i32 unused) {
    if (QFont2DLower != NULL) {
        NuQFntDestroy(QFont2DLower);
        QFont2DLower = NULL;
    }
    if (QFont2DZ != NULL) {
        NuQFntDestroy(QFont2DZ);
        QFont2DZ = NULL;
    }
    if (QFont3D != NULL) {
        NuQFntDestroy(QFont3D);
        QFont3D = NULL;
    }
    if (QFont3DZ != NULL) {
        NuQFntDestroy(QFont3DZ);
        QFont3DZ = NULL;
    }
    NuQFntDestroy(QFont2D);
}

i32 NuQFntSetCoordinateSystem(i32 mode);

void NuQFntSet(VUFNT *font);

void NuQFntSetSpaceWidth(VUFNT *font, f32 width);

void SetQFont2D() {
    NuQFntSetCoordinateSystem(3);
    NuQFntSet(QFont2D);
    NuQFntSetSpaceWidth(QFont2D, 12.0f);
}

// from saga-pc gameapi/gamemenuall.cpp
i32 SplitTextFindNextWS(u8 *text, i32 position) {
    u8 character = text[position];
check_character:
    if (character == ' ') {
        const u8 next = text[position + 1];
        if (next == '!' || next == '?' || next == ';' || next == ':') {
            goto next_character;
        }
        return position;
    }
    if (character == '\0') {
        return position;
    }
    if (character == '\\' && text[position + 1] == 'n') {
        return position;
    }
next_character:
    ++position;
    character = text[position];
    while (character >= 0x80 && character <= 0xbf) {
        ++position;
        character = text[position];
    }
    goto check_character;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(u16 *dst, unsigned char *src);

// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MatrixTextStringEncode(void *font, unsigned char *source, u16 *destination) {
    u16 character;
    while (*source != '\0') {
        source = NuUnicodeCharFromUTF8(&character, source);
        if (character == '~') {
            if (*source == '\0') {
                break;
            }
            source = NuUnicodeCharFromUTF8(&character, source);
            continue;
        }

        *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
        if (*destination == 0xffff) {
            NuUnicodeCharFromUTF8(&character, (unsigned char *)((char *)("\xe2\x96\xa1")));
            *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
            if (*destination == 0xffff) {
                *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
            }
        }
        ++destination;
    }
    *destination = 0;
}

void NuQFntSet(VUFNT *font);

extern VUFNT *SmartTextFont;
extern i32 memcard_autosaveneeded;
extern i32 memcard_autosaveenabled;
extern i32 memcard_autosave;
extern struct vufnt_s *QFont2D;
extern struct vufnt_s *QFont2DLower;
extern struct vufnt_s *QFont2DZ;
extern struct vufnt_s *QFont3D;
extern struct vufnt_s *QFont3DZ;
extern VUFNT *SmartTextFont;
extern i32 create_qfont2dlower;
extern i32 create_qfont2dz;
extern i32 create_qfont3d;
extern i32 create_qfont3dz;
extern i32 MessageMtlInit;
extern i32 memcard_autosaveneeded;
extern i32 memcard_autosaveenabled;
extern i32 memcard_autosave;
extern struct vufnt_s *QFont2D;
extern struct vufnt_s *QFont2DLower;
extern struct vufnt_s *QFont2DZ;
extern struct vufnt_s *QFont3D;
extern struct vufnt_s *QFont3DZ;
extern VUFNT *SmartTextFont;
extern i32 create_qfont2dlower;
extern i32 create_qfont2dz;
extern i32 create_qfont3d;
extern i32 create_qfont3dz;
extern i32 MessageMtlInit;

// from saga-pc gameapi/gamemenuall.cpp
i32 ChecksumSaveData(void *buffer, i32 size) {
    u32 sum;
    i32 i;
    sum = 0x5c0999;
    for (i = 0; i < size / 4; i++) {
        sum += ((u32 *)buffer)[i];
    }
    return (i32)sum;
}

void TextDecodeCodeword(char *source, char *destination);

extern i32 g_unk00ad7470;

extern void *g_unk0109b380;

extern f32 g_unk00ed59a8;

extern f32 QFONTSCALEY;

extern f32 QFONTSCALEX;

struct Fnt009abdf0 {
    char pad0[0x14];
    f32 f14;
};

void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

void NuQFntSetColour(VUFNT *font, u32 colour);

void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntPrintW(VUFNT *font, u16 *text);

f32 NuQFntPrintLenW(VUFNT *font_, u16 *str);

// from saga gameapi/gamemenuall.cpp
void TextDecode(char *text, u8 *destination) {
    u8 *source = (u8 *)text;
    i32 input = 0;
    i32 output = 0;
    char codeword[512];
    char decoded[512];
    if (source[0] != 0) {
        do {
            if (source[input] == '[' && source[input + 1] == '[') {
                i32 length = 0;
                i32 index;
                input += 1;
                while (source[input] != 0 && source[input] != ']') {
                    codeword[length++] = source[input++];
                }
                while (source[input] == ']') {
                    ++input;
                }
                codeword[length] = 0;
                TextDecodeCodeword(codeword, decoded);
                for (index = 0; decoded[index] != 0; ++index) {
                    destination[output++] = decoded[index];
                }
            } else if (source[input] == 0xe3 && source[input + 1] == 0x80 && source[input + 2] == 0x80) {
                destination[output++] = ' ';
                input += 3;
            } else if (source[input] == 0xe3 && source[input + 1] == 0x80 && source[input + 2] == 0x81) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else if (source[input] == 0xe3 && source[input + 1] == 0x80 && source[input + 2] == 0x82) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else if (source[input] == 0xef && source[input + 1] == 0xbc && source[input + 2] == 0x81) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else if (source[input] == 0xef && source[input + 1] == 0xbc && source[input + 2] == 0x9f) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else {
                destination[output++] = source[input++];
                while (source[input] >= 0x80 && source[input] <= 0xbf) {
                    destination[output++] = source[input++];
                }
            }
        } while (output < 480 && source[input] != 0);
    }
    destination[output] = 0;
}

f32 FUN_009abdf0(void *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, u32 colour, i32 flag) {
    void *base = SmartTextFont ? SmartTextFont : (*(void **)&QFont2D);
    void *font;
    f32 relative_scale;
    u16 encoded[512];
    f32 width;
    if (flag != 0 && g_unk0109b380 != NULL) {
        relative_scale = ((Fnt009abdf0 *)base)->f14 / ((Fnt009abdf0 *)g_unk0109b380)->f14 * g_unk00ed59a8;
        font = g_unk0109b380;
    } else {
        font = SmartTextFont ? SmartTextFont : (*(void **)&QFont2D);
        relative_scale = 1.0f;
    }
    NuQFntSet((VUFNT *)font);
    NuQFntSetScale((VUFNT *)font, sx * QFONTSCALEX * relative_scale, sy * QFONTSCALEY * relative_scale);
    Text3DStringEncodeEx((u8 *)text, encoded, font);
    width = NuQFntPrintLenW((VUFNT *)font, encoded);
    NuQFntSetColour((VUFNT *)font, colour);
    NuQFntMove((VUFNT *)font, x, y, z);
    NuQFntPrintW((VUFNT *)font, encoded);
    return width;
}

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
                   u8 alpha, i32 limit, u8 a14) {
    u8 alpha_byte = alpha;
    i32 chars;
    f32 width;
    f32 height;
    f32 baseline_y;
    f32 button_scale;
    f32 button_width;
    f32 normal_width;
    f32 ratio;
    f32 scaled_width;
    f64 half_height;
    u8 decoded[512];
    u8 normal[512];
    u8 buttons[512];
    u8 fragment[512];
    u16 encoded[512];
    u16 button_encoded[512];
    u16 normal_encoded[512];
    i32 button_count;
    i32 normal_count;
    i32 count;
    i32 button_font;
    i32 preset;
    i32 i;
    u32 colour;

    if (limit == 0) {
        return;
    }
    text3d_width = 0.0f;
    text3d_height = 0.0f;
    if ((SmartTextFont != NULL ? SmartTextFont : QFont2D) == NULL || text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
        return;
    }
    x_scale = TextScaleX * x_scale;
    y_scale = TextScaleY * y_scale;
    if (x < -2.0f || x > 2.0f || y < -2.0f || y > 2.0f) {
        return;
    }
    if (TextPrintMode != 0) {
        NuQFntPushPrintMode(3);
    } else {
        NuQFntPushPrintMode(2);
    }

    TextDecode((char *)text, decoded);
    if (followon_line == 0) {
        NuQFntSet((SmartTextFont != NULL ? SmartTextFont : QFont2D));
    }

    Text3DStringEncode((char *)decoded, encoded);
    NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D), QFONTSCALEX * x_scale, QFONTSCALEY * y_scale);
    text3d_width = NuQFntPrintLenW((VUFNT *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
    width = text3d_width;
    text3d_height = NuQFntHeight((SmartTextFont != NULL ? SmartTextFont : QFont2D));
    height = text3d_height;
    baseline_y = NuQFntBaseline((SmartTextFont != NULL ? SmartTextFont : QFont2D)) + y;
    half_height = (f64)height * 0.5;
    y = baseline_y - half_height;
    if (Unk0099f070 != -1) {
        red = Unk0099f070;
    }
    if (g_unk0099f074 != -1) {
        green = g_unk0099f074;
    }
    if (Unk0099f078 != -1) {
        blue = Unk0099f078;
    }
    if (x_scale != y_scale) {
        i = 0;
        button_width = 0.0f;
        normal_width = 0.0f;
        button_count = 0;
        normal_count = 0;
        switch (g_unk00ad7470) {
            case 1:
                button_scale = x_scale;
                break;
            case 2:
                button_scale = y_scale;
                break;
            default:
                button_scale = (y_scale + x_scale) * 0.5;
                break;
        }

        for (; decoded[i] != 0;) {
            if (IS_BUTTON(decoded, i)) {
                buttons[button_count++] = decoded[i++];
                while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
                    buttons[button_count++] = decoded[i++];
                }
            } else {
                normal[normal_count++] = decoded[i++];
                while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
                    normal[normal_count++] = decoded[i++];
                }
            }
        }
        buttons[button_count] = 0;
        normal[normal_count] = 0;

        if (button_count != 0) {
            Text3DStringEncode((char *)buttons, button_encoded);
            NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D), QFONTSCALEX * button_scale, QFONTSCALEY * button_scale);
            button_width = NuQFntPrintLenW((VUFNT *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), button_encoded);
        }
        if (normal_count != 0) {
            Text3DStringEncode((char *)normal, normal_encoded);
            NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D), QFONTSCALEX * x_scale, QFONTSCALEY * y_scale);
            normal_width = NuQFntPrintLenW((VUFNT *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), normal_encoded);
        }
        if (normal_width != 0.0f) {
            ratio = (width - button_width) / normal_width;
            x_scale = ratio * x_scale;
        } else {
            switch (g_unk00ad7470) {
                case 2:
                    button_scale = y_scale;
                    scaled_width = y_scale * width;
                    width = scaled_width / x_scale;
                    break;
                default:
                    button_scale = x_scale;
                    break;
            }
        }
    } else {
        button_scale = x_scale;
    }
    if ((alignment & TEXT_ALIGN_BOTTOM) != 0) {
        y = (f32)((f64)y - g_unk00ed59a8 * half_height);
    } else if ((alignment & TEXT_ALIGN_TOP) != 0) {
        y = (f32)((f64)y + g_unk00ed59a8 * half_height);
    }
    if ((alignment & 2) == 0) {
        if ((alignment & 8) != 0) {
            x -= width;
        } else {
            x -= width * 0.5;
        }
    }
    count = 0;
    i = 0;
    button_font = 0;
    if (followon_line == 0) {
        if (Unk0099f024 != 0) {
            Unk0099f020 = ((u32)alpha_byte << 24) | ((u32)(blue >> 1) << 16) | ((u32)(green >> 1) << 8) | (red >> 1);
        } else {
            Unk0099f020 = ((u32)alpha_byte << 24) | ((u32)blue << 16) | ((u32)green << 8) | red;
        }
    }

    chars = 0;
    if (decoded[0] != 0) {
        do {
            if (limit != -1 && chars >= limit) {
                break;
            }
            if (decoded[i] == '~') {
                ++i;
                if (decoded[i] == '~') {
                    if (Unk0099f024 != 0) {
                        colour = ((u32)alpha_byte << 24) | ((u32)(blue >> 1) << 16) | ((u32)(green >> 1) << 8) | (red >> 1);
                    } else {
                        colour = ((u32)alpha_byte << 24) | ((u32)blue << 16) | ((u32)green << 8) | red;
                    }
                } else {
                    preset = decoded[i] - '0';
                    if (red == 0 && green == 0 && blue == 0) {
                        colour = (u32)alpha_byte << 24;
                    } else if (Unk0099f024 != 0) {
                        colour = ((u32)alpha_byte << 24) | ((u32)text_preset_b[preset] << 16) | ((u32)text_preset_g[preset] << 8) |
                                 text_preset_r[preset];
                    } else {
                        colour = ((2 * text_preset_r[preset]) & 255) | (((2 * text_preset_b[preset]) & 255) << 16) |
                                 (((2 * text_preset_g[preset]) & 255) << 8) | ((u32)alpha_byte << 24);
                    }
                }
                ++i;
                if (count > 0 && colour != Unk0099f020) {
                    fragment[count] = 0;
                    if (button_font != 0) {
                        x += FUN_009abdf0(fragment, x, y, z, button_scale, button_scale, Unk0099f020, button_font);
                    } else {
                        x += FUN_009abdf0(fragment, x, y, z, x_scale, y_scale, Unk0099f020, button_font);
                    }
                    count = 0;
                }
                Unk0099f020 = colour;
            } else if (IS_BUTTON(decoded, i)) {
                if (count > 0 && button_font == 0) {
                    fragment[count] = 0;
                    x += FUN_009abdf0(fragment, x, y, z, x_scale, y_scale, Unk0099f020, button_font);
                    count = 0;
                }
                button_font = 1;
                fragment[count++] = decoded[i++];
                while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
                    fragment[count++] = decoded[i++];
                }
            } else {
                if (count > 0 && button_font != 0) {
                    fragment[count] = 0;
                    x += FUN_009abdf0(fragment, x, y, z, button_scale, button_scale, Unk0099f020, button_font);
                    count = 0;
                }
                fragment[count++] = decoded[i++];
                button_font = 0;
                while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
                    fragment[count++] = decoded[i++];
                }
            }
            if (count > 508) {
                break;
            }
            ++chars;
        } while (decoded[i] != 0);
        if (count > 0) {
            if (limit != -1 && a14 != 0 && chars == limit) {
                fragment[count++] = a14;
            }
            fragment[count] = 0;
            if (button_font != 0) {
                FUN_009abdf0(fragment, x, y, z, button_scale, button_scale, Unk0099f020, button_font);
            } else {
                FUN_009abdf0(fragment, x, y, z, x_scale, y_scale, Unk0099f020, button_font);
            }
        }
    }
    NuQFntPopPrintMode();
}

// from saga gameapi/gamemenuall.cpp
i32 FindNextBreak(u8 *text, i32 index) {
    i32 japanese = 0;
    i32 ascii_start;
    i32 length;
    i32 count;
    if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
        japanese = 1;
    }
    count = 0;
    length = NuStrLen((char *)text);
    while (text[index] >= 0x80 && text[index] <= 0xbf) {
        --index;
    }
    if (((text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' && text[index + 1] != ';' && text[index + 1] != ':') ||
         (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' || text[index] == ',')) {
        return index;
    }
    ascii_start = text[index] <= 0x7f;
    for (;;) {
        ++count;
        if ((japanese && count > 10 && !ascii_start) || count > 20) {
            break;
        }
        if (++index >= length) {
            return length;
        }
        while (text[index] >= 0x80 && text[index] <= 0xbf) {
            ++index;
        }
        if (((text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' && text[index + 1] != ';' && text[index + 1] != ':') ||
             (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' || text[index] == ',' || text[index] == '_')) {
            return index;
        }
        if (japanese && ((text[index] <= 0x7f && !ascii_start) || (text[index] >= 0x80 && ascii_start))) {
            break;
        }
    }
    if (text[index] == '~') {
        if (index > 0 && text[index - 1] == '~') {
            --index;
        }
    } else if (index > 0 && text[index - 1] == '~' && index > 1 && text[index - 2] != '~') {
        --index;
    }
    return index;
}

extern f32 STCOORDSCALE;

void FUN_009ad3a0(f32 *x, f32 *y) {
    if (x != 0) {
        *x = QFONTSCALEX;
    }
    if (y != 0) {
        *y = STCOORDSCALE;
    }
}

void TextDecode(char *text, u8 *destination);

// from saga gameapi/gamemenuall.cpp
extern "C" i32 PcControlWrapText(char *string, f32 max_width) {
    u8 *text = (u8 *)string;
    i32 line_start = 0;
    i32 line_count = 1;
    i32 position = 0;
    i32 previous_break = 0;
    u8 substring[512];
    u8 decoded[512];
    u16 encoded[512];
    f32 width;
    if (max_width <= 0.0f) {
        return -1;
    }
    for (;;) {
        i32 stop = 0;
        width = 0.0f;
        while (width < max_width && !stop) {
            previous_break = position;
            position = SplitTextFindNextWS(text, position);
            i32 length = position - line_start;
            if (length > 511) {
                length = 511;
            }
            memcpy(substring, text + line_start, length);
            substring[length] = 0;
            TextDecode((char *)substring, decoded);
            Text3DStringEncodeEx((u8 *)decoded, encoded, SmartTextFont ? SmartTextFont : QFont2D);
            width = NuQFntPrintLenW((VUFNT *)QFont2D, encoded);
            while (text[position] == ' ') {
                ++position;
            }
            if (!text[position]) {
                stop = 1;
            }
            if (text[position] == '\\' && text[position + 1] == 'n') {
                stop = 1;
            }
        }
        if (!text[position]) {
            break;
        }
        if (text[position] == '\\' && text[position + 1] == 'n') {
            text[position + 1] = ' ';
            previous_break = position + 1;
        }
        if (previous_break == line_start) {
            previous_break = position;
        }
        ++line_count;
        text[previous_break - 1] = '\n';
        line_start = previous_break;
    }
    if (width >= max_width) {
        ++line_count;
        text[previous_break - 1] = '\n';
    }
    return line_count;
}

struct FntEnt009ad8d0 {
    u16 id;
    u16 idx;
};

struct FntGlyph009ad8d0 {
    char pad0[8];
    f32 f8;
};

struct Fnt009ad8d0 {
    char pad0[0xc];
    i32 count;
    char pad10[4];
    f32 f14;
    char pad18[0x34 - 0x18];
    FntGlyph009ad8d0 *tab34;
    FntEnt009ad8d0 *list38;
};

extern void *g_unk0109b380;

extern f32 g_unk00ed59a8;

void NuQFntPushPrintMode(u32 mode);

void NuQFntPopPrintMode(void);

void NuQFntPushCoordinateSystem(i32 mode);

void NuQFntPopCoordinateSystem(void);

void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

f32 NuQFntHeight(VUFNT *font);

void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);

void NuQFntSetColour(VUFNT *font, u32 colour);

void NuQFntSetICGap(VUFNT *font, f32 gap);

void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntPrintW(VUFNT *font, u16 *text);

numtx_s *NuCameraGetMtx(void);

extern f32 g_unk0099eff8;

extern "C" void MatrixText(void *font, unsigned char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, u32 alignment, u32 colour,
                           numtx_s *matrix, i32 camera_relative) {
    u16 encoded[512];
    f32 width;
    f32 height;
    numtx_s draw_matrix;
    if (text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
        return;
    }
    if (font == NULL) {
        font = (*(void **)&QFont3DZ);
    }
    if (font == NULL) {
        return;
    }
    NuQFntPushPrintMode(4);
    NuQFntPushCoordinateSystem(4);
    NuQFntSet((VUFNT *)font);
    MatrixTextStringEncode(font, text, encoded);
    NuQFntSetScale((VUFNT *)font, x_scale * g_unk0099eff8, y_scale * g_unk0099eff8);
    width = NuQFntPrintLenW((VUFNT *)font, encoded);
    height = NuQFntHeight((VUFNT *)font);
    y -= height * 0.5;
    if ((alignment & 4) != 0) {
        y -= height * 0.5;
    } else if ((alignment & 1) != 0) {
        y += height * 0.5;
    }
    if ((alignment & 2) == 0) {
        if ((alignment & 8) != 0) {
            x -= width;
        } else {
            x -= width * 0.5;
        }
    }
    if (camera_relative != 0) {
        NuMtxMul((struct numtx_s *)&draw_matrix, (struct numtx_s *)matrix, (struct numtx_s *)NuCameraGetMtx());
    } else {
        draw_matrix = *matrix;
    }
    NuQFntSetMtx((VUFNT *)font, (struct numtx_s *)&draw_matrix);
    NuQFntSetColour((VUFNT *)font, colour);
    NuQFntSetICGap((VUFNT *)font, 2.0f);
    NuQFntMove((VUFNT *)font, x, y, z);
    NuQFntPrintW((VUFNT *)font, encoded);
    NuQFntPopCoordinateSystem();
    NuQFntPopPrintMode();
}

void FUN_009ad8d0(Fnt009ad8d0 *dst, Fnt009ad8d0 *src) {
    Fnt009ad8d0 *game = dst;
    Fnt009ad8d0 *btn = src;
    if (game == NULL) {
        game = (Fnt009ad8d0 *)(*(void **)&QFont2D);
    }
    if (btn == NULL) {
        btn = (Fnt009ad8d0 *)g_unk0109b380;
    }
    dst = game;
    src = btn;
    if (dst != NULL && src != NULL) {
        f32 ratio = dst->f14 / src->f14 * g_unk00ed59a8;
        for (i32 i = 0; i < src->count; i++) {
            for (i32 j = 0; j < dst->count; j++) {
                if (dst->list38[j].id == src->list38[i].id) {
                    if (src->list38[i].id >= 0x531 && src->list38[i].id <= 0x540) {
                        f32 v = src->tab34[src->list38[i].idx].f8 * ratio;
                        dst->tab34[dst->list38[j].idx].f8 = v;
                    }
                    break;
                }
            }
        }
    }
}

extern f32 g_unk00ed59a8;

extern f32 TextScaleX;

extern f32 TextScaleY;

extern f32 QFONTSCALEX;

extern f32 QFONTSCALEY;

extern f32 g_unk0099eff8;

extern u8 text_preset_r[12];

extern u8 text_preset_g[12];

extern u8 text_preset_b[12];

extern u32 Unk0099f020;

extern i32 Unk0099f024;

extern f32 STCOORDSCALE;

extern f32 g_unk00ed59a8;

extern i32 Unk0099f070;

extern i32 g_unk0099f074;

extern i32 Unk0099f078;

extern void *g_unk0109b380;

extern i32 followon_line;

extern i32 TextPrintMode;

extern i32 g_unk00ad7470;

extern f32 TextScaleX;

extern f32 TextScaleY;

extern f32 QFONTSCALEX;

extern f32 QFONTSCALEY;

extern f32 g_unk0099eff8;

extern u8 text_preset_r[12];

extern u8 text_preset_g[12];

extern u8 text_preset_b[12];

extern u32 Unk0099f020;

extern i32 Unk0099f024;

extern f32 STCOORDSCALE;

extern f32 g_unk00ed59a8;

extern i32 Unk0099f070;

extern i32 g_unk0099f074;

extern i32 Unk0099f078;

extern void *g_unk0109b380;

extern i32 followon_line;

extern i32 TextPrintMode;

extern i32 g_unk00ad7470;

extern int NuStrLenU(u8 *str);

int TextTrueCharLength(void *src) {
    u8 buf[0x200];
    TextDecode((char *)src, buf);
    return NuStrLenU(buf);
}
