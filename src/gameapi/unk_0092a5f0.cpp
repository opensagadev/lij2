// from lb1 gameapi/unk_006754a0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
i32 NuStrICmp(const char *a, const char *b);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    u8 pad_z[0x10];
    f32 z;
} NUVEC;

NUFPAR *NuFParCreate(char *file);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 CharIDFromName(char *name);
i32 ActionFromName(const char *name);

typedef struct CHARPIVOT_s {
    i16 action;       // 0x0
    i16 locator;      // 0x2
    f32 start_frame;  // 0x4
    f32 end_frame;    // 0x8
    i16 character_id; // 0xc
    u8 pad0e[0x2];
} CHARPIVOT;

extern CHARPIVOT *CharPivot;

void CharPivot_Init(char *file, VARIPTR *buf) {
    i32 count = 0;
    CharPivot = 0;
    if (file == 0) {
        return;
    }
    NUFPAR *parser = NuFParCreate(file);
    if (parser == 0) {
        return;
    }
    buf->addr = (buf->addr + 3) & ~3;
    CharPivot = (CHARPIVOT *)buf->addr;
    while (NuFParGetLine(parser)) {
        CharPivot[count].start_frame = 0.0f;
        CharPivot[count].end_frame = 0.0f;
        CharPivot[count].character_id = -1;
        CharPivot[count].action = -1;
        CharPivot[count].locator = -1;
        while (NuFParGetWord(parser)) {
            if (NuStrICmp(parser->word_buf, "character") == 0) {
                if (NuFParGetWord(parser)) {
                    CharPivot[count].character_id = CharIDFromName(parser->word_buf);
                }
            } else if (NuStrICmp(parser->word_buf, "action") == 0) {
                if (NuFParGetWord(parser)) {
                    CharPivot[count].action = ActionFromName(parser->word_buf);
                }
            } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
                i32 locator = NuFParGetInt(parser);
                if (locator >= 0 && locator < 20) {
                    CharPivot[count].locator = locator;
                }
            } else if (NuStrICmp(parser->word_buf, "start_frame") == 0) {
                CharPivot[count].start_frame = NuFParGetFloat(parser);
            } else if (NuStrICmp(parser->word_buf, "end_frame") == 0) {
                CharPivot[count].end_frame = NuFParGetFloat(parser);
            }
        }
        if (CharPivot[count].character_id != -1 && CharPivot[count].action != -1) {
            count++;
        }
    }
    NuFParDestroy(parser);
    if (count > 0) {
        CharPivot[count].character_id = -1;
        buf->addr += (count + 1) * sizeof(CHARPIVOT);
    } else {
        CharPivot = 0;
    }
}

i32 RotDiff(u16 current, u16 target);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);

void NuVecSub(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecSub_fn)(NUVEC *v, NUVEC *v0, i32 a);

void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
extern f32 FRAMETIME;

void FUN_0092a800(char *obj, NUVEC *in, NUVEC *out) {
    NUVEC a;
    NUVEC b;
    NUVEC c;
    i32 d = RotDiff(*(u16 *)(obj + 0x1ec2), *(u16 *)(obj + 0x64));
    a = *in;
    NuVecRotateY(&b, &a, (NUVEC *)(obj + 0x14));
    ((NuVecSub_fn)NuVecSub)(&c, &b, -d);
    NuVecAdd(&c, &c, (NUVEC *)(obj + 0x1ffc));
    NuVecRotateY(&b, &a, &c);
    NuVecScale(&b, &b, 1.0f / FRAMETIME);
    out->x -= b.x;
    out->z -= b.z;
}
