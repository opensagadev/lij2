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

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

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

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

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
