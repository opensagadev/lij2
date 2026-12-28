// from lb1 gameapi/unk_00651200.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "sfx_unk.h"
#include <stddef.h>
#include <stdio.h>

struct CreditsType { // size 0x18
    const char *name;
    f32 scale;            // 0x04
    f32 width;            // 0x08
    u8 default_colour[4]; // 0x0c
    u8 colour[4];         // 0x10
    u8 pad14[3];
    u8 type; // 0x17
};

struct CreditsEntry {
    char *name;
    f32 x, y, z;
    u8 b10, b11, b12, b13, b14;
    signed char type; // 0x15
    u16 flags;
};

static CreditsType CreditsTypes[6] = {
    {"heading", 0.4f, 1.65f, {255, 255, 255, 128}}, {"company", 0.6f, 1.65f, {255, 255, 255, 128}},
    {"title", 0.45f, 0.825f, {255, 255, 255, 128}}, {"name", 0.45f, 0.825f, {255, 255, 255, 128}},
    {"credit", 0.45f, 1.65f, {255, 255, 255, 128}}, {"thanks", 0.3f, 0.5f, {255, 255, 255, 128}},
};

CreditsType *CreditsFindType(const char *name) {
    for (i32 i = 0; i < 6; i++) {
        if (NuStrICmp(CreditsTypes[i].name, name) == 0) {
            return &CreditsTypes[i];
        }
    }
    return NULL;
}

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

i32 NuFParGetWord(NUFPAR *parser);

static void FUN_008f2cc0(NUFPAR *parser, u8 *out, i32 value) {
    if (NuFParGetWord(parser) != 0) {
        f32 scale = NuAToF(parser->word_buf);
        if (scale > 1.0f) {
            scale = 1.0f;
        } else if (scale < 0.0f) {
            scale = 0.0f;
        }
        if (value > 0xff) {
            value = 0xff;
        } else if (value < 0) {
            value = 0;
        }
        *out = (u8)(i32)((f32)value * scale);
    }
}

static char *CreditsCopyString(char *text, variptr_u *buf, variptr_u *buf_end) {
    char *copy = NULL;
    i32 length = NuStrLen(text);
    if (length != 0) {
        copy = (char *)GameBufferAlloc(buf, buf_end, length + 1);
        NuStrCpy(copy, text);
    }
    return copy;
}

static void FUN_008f2db0(CreditsEntry *e, const char *name, f32 x, f32 y, f32 z, u8 b0, u8 b1, u8 b2, u8 b3, u8 b4, variptr_u *buf,
                         variptr_u *buf_end) {
    char *s = NULL;
    i32 len = NuStrLen(name);
    if (len != 0) {
        s = (char *)GameBufferAlloc(buf, buf_end, len + 1);
        NuStrCpy(s, name);
    }
    e->x = x;
    e->y = y;
    e->z = z;
    e->flags &= ~1;
    e->name = s;
    e->b10 = b0;
    e->b11 = b1;
    e->b12 = b2;
    e->b13 = b3;
    e->b14 = b4;
}

extern f32 Credits_Duration;

extern f32 CreditsSize;

extern i32 CreditsFlag;

extern f32 CreditsAlpha;

struct WORLDINFO_s;

struct TextFontView;

struct TextResetView;

i32 Text_SelectFont(TextFontView *t);

void TextResetState_0059ef00(TextResetView *view);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

extern WORLDINFO_s *WORLD;

struct STATUSCOLLECT_s;

extern STATUSCOLLECT_s *Game_CompletionSave;

extern i32 COMPLETIONPOINTS;

static void FUN_008f2e70(CreditsEntry *credit, f32 time) {
    char percentage[32];
    f32 x;
    if (CreditsFlag == 0) {
        x = time / Credits_Duration * CreditsSize;
        while (credit->name != NULL) {
            if (x >= credit->y && x <= credit->y + (f64)2.2f) {
                f32 y = (f32)(-1.0 - (credit->y - x));
                i32 alpha = (i32)(credit->b13 * CreditsAlpha);
                i32 red;
                i32 green;
                i32 blue;
                if (credit->flags & 1) {
                    Text_SelectFont((TextFontView *)WORLD);
                    red = green = blue = 255;
                } else {
                    red = credit->b10;
                    green = credit->b11;
                    blue = credit->b12;
                }
                SmartTextEx(credit->name, credit->x, y, 1.0f, credit->z, credit->z, credit->z, credit->b14, red, green, blue,
                            CreditsTypes[credit->type].width, 1, NULL, 0, alpha);
                if (credit->flags & 1) {
                    TextResetState_0059ef00((TextResetView *)WORLD);
                }
            }
            credit++;
        }
    } else {
        i32 points = Game_CompletionSave != NULL ? *(u16 *)Game_CompletionSave : 0;
        sprintf(percentage, "%.1f%%", (f64)(points * 100) / COMPLETIONPOINTS);
        x = 0.0f;
        if (CreditsFlag == 1) {
            x = (f32)((f64)0.1f + (x - (f64)0.1f) * CreditsAlpha);
        } else if (CreditsFlag == 3) {
            x = (f32)(x - (1.0 - CreditsAlpha) * (f64)0.1f);
        }
        i32 alpha = (i32)(CreditsAlpha * 128.0);
        Text_SelectFont((TextFontView *)WORLD);
        alpha = (i32)(alpha * 0.25);
        SmartTextEx(percentage, x, 0.0f, 1.0f, 1.75f, 1.75f, 1.75f, 0, 255, 191, 0, 1.7f, 1, NULL, 0, alpha);
        TextResetState_0059ef00((TextResetView *)WORLD);
    }
}

// from saga-pc legoapi/credits.cpp
void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha) {
    if (duration != NULL) {
        *duration = Credits_Duration;
    }
    if (flag != NULL) {
        *flag = CreditsFlag;
    }
    if (alpha != NULL) {
        *alpha = CreditsAlpha;
    }
}
