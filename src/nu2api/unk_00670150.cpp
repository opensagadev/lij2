// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stdarg.h>

static void NuError(const char *format, ...) {
}

typedef struct nufpar_s {
    u8 pad00[0x510];

    union { // size 0x4
        char *word_buffer_ptr;
        u16 *word_buffer_wide; // the word of a UTF-16 file
    }; // 0x510

    u8 pad514[0x70];
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
struct nufpar_s;
typedef struct TEXTURE_ANIM_PROGRAM TEXTURE_ANIM_PROGRAM;

struct TEXTURE_ANIM_PROGRAM {
    u8 pad00[0x8];
    char name[32]; // 0x8
    u8 pad28[0x18c];
    i16 instruction_count; // 0x1b4
    u8 pad1b6[0x4];
    i16 instructions[1]; // 0x1ba
};

#define TEXANIM_OP_GOTO 9
#define TEXANIM_OP_GOSUB 10
#define TEXANIM_OP_XREF 17
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 NuStrICmp(const char *a, const char *b);
extern "C" i32 NuStrCpy(char *dst, const char *src);
void TextureAnimationExternalReferencePrivate(NUFPAR *parser);
void TextureAnimationGosubPrivate(NUFPAR *parser);
void TextureAnimationGotoPrivate(NUFPAR *parser);
extern char TextureAnimationExternalLabelsPrivate[256][21];
extern i32 xdeflabtabcnt;
extern i32 TextureAnimationLabelCountPrivate;
extern struct NuTexAnmProg *g_texAnmProg;
extern char TextureAnimationLabelsPrivate[64][21];

static i32 TextureAnimationLabelIndexPrivate(char *name) {
    i32 i;
    if (strlen(name) >= 21) {
        name[20] = 0;
    }
    for (i = 0; i < TextureAnimationLabelCountPrivate; ++i) {
        if (NuStrICmp(TextureAnimationLabelsPrivate[i], name) == 0) {
            return i;
        }
    }
    if (TextureAnimationLabelCountPrivate >= 64) {
        NuError(__FUNCTION__);
    }
    NuStrCpy(TextureAnimationLabelsPrivate[TextureAnimationLabelCountPrivate++], name);
    return TextureAnimationLabelCountPrivate - 1;
}

static i32 XDefLabTabFind(char *name) {
    i32 i;
    if (strlen(name) >= 21) {
        name[20] = 0;
    }
    for (i = 0; i < xdeflabtabcnt; ++i) {
        if (NuStrICmp(TextureAnimationExternalLabelsPrivate[i], name) == 0) {
            return i;
        }
    }
    if (xdeflabtabcnt >= 256) {
        NuError(__FUNCTION__);
    }
    NuStrCpy(TextureAnimationExternalLabelsPrivate[xdeflabtabcnt++], name);
    return xdeflabtabcnt - 1;
}

void TextureAnimationGotoPrivate(NUFPAR *parser) {
    i32 label;
    TEXTURE_ANIM_PROGRAM *p;
    NuFParGetWord(parser);
    label = TextureAnimationLabelIndexPrivate(parser->word_buffer_ptr);
    p = (*(TEXTURE_ANIM_PROGRAM **)&g_texAnmProg);
    p->instructions[p->instruction_count++] = TEXANIM_OP_GOTO;
    p->instructions[p->instruction_count++] = (i16)label;
}

void TextureAnimationExternalReferencePrivate(NUFPAR *parser) {
    i32 label;
    TEXTURE_ANIM_PROGRAM *p;
    NuFParGetWord(parser);
    label = XDefLabTabFind(parser->word_buffer_ptr);
    p = (*(TEXTURE_ANIM_PROGRAM **)&g_texAnmProg);
    p->instructions[p->instruction_count++] = TEXANIM_OP_XREF;
    p->instructions[p->instruction_count++] = (i16)label;
}

void TextureAnimationGosubPrivate(NUFPAR *parser) {
    i32 label;
    TEXTURE_ANIM_PROGRAM *p;
    NuFParGetWord(parser);
    label = TextureAnimationLabelIndexPrivate(parser->word_buffer_ptr);
    p = (*(TEXTURE_ANIM_PROGRAM **)&g_texAnmProg);
    p->instructions[p->instruction_count++] = TEXANIM_OP_GOSUB;
    p->instructions[p->instruction_count++] = (i16)label;
}
