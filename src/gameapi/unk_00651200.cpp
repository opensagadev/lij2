// from lb1 gameapi/unk_00651200.cpp

#include <xmmintrin.h>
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

// from saga-pc legoapi/credits.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
typedef void *(*GameBufferAlloc_fn_8f2d70)(union variptr_u *, union variptr_u *, int);
typedef void *(*GameBufferAlloc_fn)(VARIPTR *buf, VARIPTR *end, u32 size);
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
typedef i32 (*NuStrLen_fn_8f2d70)(const char *text);
i32 NuStrCpy(char *dst, const char *src);

char *CreditsCopyString(char *text, VARIPTR *buffer, VARIPTR *end) {
    char *copy = NULL;
    i32 length = ((NuStrLen_fn_8f2d70)NuStrLen)(text);
    if (length != 0) {
        copy = (char *)((GameBufferAlloc_fn)((GameBufferAlloc_fn_8f2d70)GameBufferAlloc))(buffer, end, length + 1);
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
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
typedef struct STATUSCOLLECT_s STATUSCOLLECT_s;

struct STATUSCOLLECT_s {
    // size 0x4
    u16 completion_points;
    u8 pad02[0x2];
};

struct STATUSCOLLECT_s;
extern i32 COMPLETIONPOINTS;
extern struct STATUSCOLLECT_s *Game_CompletionSave;
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
void FUN_00791410(struct TextResetView *);
typedef void (*FUN_00791410_fn)(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
typedef struct credit_record_s CREDIT_RECORD;
extern i32 CreditsFlag;
extern f32 CreditsAlpha;

struct credit_record_s {
    // size 0x18
    char *text;
    f32 x;        // 0x4
    f32 y;        // 0x8
    f32 scale;    // 0xc
    u8 colour[4]; // 0x10
    u8 alignment; // 0x14
    i8 type;      // 0x15
    u8 pad16[0x2];
};

typedef struct credit_type_s {
    u8 pad00[0x4];
    f32 scale; // 0x4
    f32 width; // 0x8
    u8 pad0c[0x4];
    u8 colour[4]; // 0x10
    u8 pad14[0x3];
    i8 type; // 0x17
} CREDIT_TYPE;

extern f32 Credits_Duration;
extern f32 CreditsSize;
extern CREDIT_TYPE CreditType[5];

void CreditsDrawList(CREDIT_RECORD *credit, f32 time) {
    char percentage[32];
    f32 x;
    i32 alpha;
    i32 points;
    if (CreditsFlag == 0) {
        f32 offset = time / Credits_Duration * CreditsSize;
        while (credit->text != NULL) {
            if (offset >= credit->y && offset <= credit->y + (f64)2.2f) {
                alpha = (i32)(credit->colour[3] * CreditsAlpha);
                ((FUN_00791410_fn)FUN_00791410)(credit->text, credit->x, (f32)(-1.0 - (credit->y - offset)), 1.0f, credit->scale,
                                                credit->scale, credit->scale, credit->alignment, credit->colour[0], credit->colour[1],
                                                credit->colour[2], CreditType[credit->type].width, 1, NULL, 0, (u32)alpha);
            }
            ++credit;
        }
    } else {
        STATUSCOLLECT_s *completion = Game_CompletionSave;
        points = completion != NULL ? completion->completion_points : 0;
        sprintf(percentage, "%.1f%%", (f64)(points * 100) / COMPLETIONPOINTS);
        x = 0.0f;
        if (CreditsFlag == 1) {
            x = (f32)((f64)0.1f + (x - (f64)0.1f) * CreditsAlpha);
        } else if (CreditsFlag == 3) {
            x = (f32)(x - (1.0 - CreditsAlpha) * (f64)0.1f);
        }
        alpha = (i32)((i32)(CreditsAlpha * 128.0) * 0.25);
        ((FUN_00791410_fn)FUN_00791410)(percentage, x, 0.0f, 1.0f, 1.75f, 1.75f, 1.75f, 0, 255, 191, 0, 1.7f, 1, NULL, 0, (u32)alpha);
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

extern i32 CreditsThreeColumns;

extern CreditsEntry *g_unk00ad1a58;

extern i32 g_unk00ad1a5c;

NUFPAR *NuFParCreate(char *filename);

i32 NuFParGetLine(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

char *Text_GetLanguagePath(i32 language);

void Unk_006511f0(char *line);

extern i32 Text_Language; // language

static f32 CreditsFabs(f32 f) {
    f32 rv;
    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// 0: not a condition, 1: the condition holds, 2: it does not.
static __forceinline i32 CreditsCheckCondition(NUFPAR *parser) {
    if (NuStrICmp(parser->word_buf, "360_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "pc_only") == 0) {
        return 1;
    }
    if (NuStrICmp(parser->word_buf, "ps2_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "ps3_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "psp_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "wii_only") == 0) {
        return 2;
    }
    if (NuStrICmp(parser->word_buf, "english_only") == 0) {
        return Text_Language == 2 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "american_only") == 0) {
        return Text_Language == 3 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "french_only") == 0) {
        return Text_Language == 5 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "german_only") == 0) {
        return Text_Language == 4 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "italian_only") == 0) {
        return Text_Language == 7 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "spanish_only") == 0) {
        return Text_Language == 6 ? 1 : 2;
    }
    if (NuStrICmp(parser->word_buf, "danish_only") == 0) {
        return Text_Language == 10 ? 1 : 2;
    }
    return 0;
}

void Credits_Load(WORLDINFO_s *world, variptr_u *buffer, variptr_u *end) {
    char filename[256];
    CreditsEntry *credit;
    CreditsEntry *previous;
    NUFPAR *parser;
    CreditsType *type;
    f32 y;
    i32 column;
    i32 i;
    CreditsSize = 0.0f;
    Credits_Duration = 120.0f;
    for (i = 0; i < 6; ++i) {
        CreditsTypes[i].type = (u8)i;
        CreditsTypes[i].colour[0] = CreditsTypes[i].default_colour[0];
        CreditsTypes[i].colour[1] = CreditsTypes[i].default_colour[1];
        CreditsTypes[i].colour[2] = CreditsTypes[i].default_colour[2];
        CreditsTypes[i].colour[3] = CreditsTypes[i].default_colour[3];
    }
    NuStrCpy(filename, "stuff\\text\\");
    NuStrCat(filename, Text_GetLanguagePath(Text_Language));
    NuStrCat(filename, "_credits.txt");
    g_unk00ad1a58 = (CreditsEntry *)GameBufferAlloc(buffer, end, 24000);
    credit = g_unk00ad1a58;
    g_unk00ad1a5c = 0;
    previous = NULL;
    if (credit == NULL) {
        return;
    }
    parser = NuFParCreate(filename);
    if (parser == NULL) {
        return;
    }
    y = 0.0f;
    column = 0;
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
            i32 condition = CreditsCheckCondition(parser);
            if (condition == 1 && NuFParGetWord(parser) == 0) {
                condition = 2;
            }
            if (condition == 2) {
                Unk_006511f0(parser->line_buf);
            } else if (NuStrICmp(parser->word_buf, "duration") == 0) {
                if (NuFParGetWord(parser) && Credits_Duration == 120.0) {
                    f32 duration = NuAToF(parser->word_buf);
                    if (duration > 0.0f) {
                        Credits_Duration = duration;
                    }
                }
            } else {
                type = CreditsFindType(parser->word_buf);
                if (type != NULL && NuFParGetWord(parser)) {
                    if (NuStrICmp(parser->word_buf, "colour") == 0) {
                        FUN_008f2cc0(parser, &type->colour[0], 255);
                        FUN_008f2cc0(parser, &type->colour[1], 255);
                        FUN_008f2cc0(parser, &type->colour[2], 255);
                        FUN_008f2cc0(parser, &type->colour[3], 128);
                    } else if (NuStrICmp(parser->word_buf, "scale") == 0) {
                        type->scale = CreditsFabs(NuFParGetFloat(parser));
                    } else if (g_unk00ad1a5c < 1000) {
                        credit->type = type->type;
                        if (previous != NULL && previous->type == 5 && (column >= 3 || credit->type != 5)) {
                            column = 0;
                            y = (f32)(y + CreditsTypes[5].scale / CreditsTypes[1].scale * (f64)0.2f);
                        }
                        switch (credit->type) {
                            case 0:
                                if (previous == NULL || previous->type != 1) {
                                    y = (f32)(y + CreditsTypes[0].scale / CreditsTypes[1].scale * (f64)0.2f);
                                }
                                FUN_008f2db0(credit, parser->word_buf, 0.0f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 1, buffer, end);
                                y = (f32)(y + CreditsTypes[0].scale / CreditsTypes[1].scale * (f64)0.2f);
                                y = (f32)(y + (f64)0.1f);
                                break;
                            case 1:
                                if (previous != NULL && previous->type != 0 && previous->type != 1) {
                                    y = (f32)(y + CreditsTypes[1].scale / CreditsTypes[1].scale * (f64)0.2f);
                                }
                                FUN_008f2db0(credit, parser->word_buf, 0.0f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 1, buffer, end);
                                y = (f32)(y + CreditsTypes[1].scale / CreditsTypes[1].scale * (f64)0.2f);
                                credit->flags |= 1;
                                break;
                            case 2:
                                FUN_008f2db0(credit, parser->word_buf, -0.015f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 9, buffer, end);
                                break;
                            case 3:
                                FUN_008f2db0(credit, parser->word_buf, 0.015f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 3, buffer, end);
                                y = (f32)(y + CreditsTypes[3].scale / CreditsTypes[1].scale * (f64)0.2f);
                                break;
                            case 4:
                                FUN_008f2db0(credit, parser->word_buf, 0.0f, y, type->scale, type->colour[0], type->colour[1],
                                             type->colour[2], type->colour[3], 1, buffer, end);
                                y = (f32)(y + CreditsTypes[4].scale / CreditsTypes[1].scale * (f64)0.2f);
                                break;
                            case 5: {
                                f32 x;
                                i32 alignment;
                                if (column == 0) {
                                    if (CreditsThreeColumns != 0) {
                                        x = -0.6f;
                                        alignment = 1;
                                    } else {
                                        x = -0.85f;
                                        alignment = 3;
                                    }
                                } else if (column == 1) {
                                    x = 0.0f;
                                    alignment = 1;
                                } else if (CreditsThreeColumns != 0) {
                                    x = 0.6f;
                                    alignment = 1;
                                } else {
                                    x = 0.85f;
                                    alignment = 9;
                                }
                                FUN_008f2db0(credit, parser->word_buf, x, y, type->scale, type->colour[0], type->colour[1], type->colour[2],
                                             type->colour[3], alignment, buffer, end);
                                ++column;
                                break;
                            }
                        }
                        previous = credit;
                        ++credit;
                        ++g_unk00ad1a5c;
                    }
                }
            }
        }
        CreditsSize = (f32)(y + (f64)2.2f);
    }
    NuFParDestroy(parser);
}
