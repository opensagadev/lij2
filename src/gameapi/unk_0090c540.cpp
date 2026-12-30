// from lb1 gameapi/supercounter_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *str);
i32 NuStrCpy(char *dst, const char *src);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

typedef struct SUPERCOUNTER_PICKUP {
    u8 pad00[0x14];
    char name[8];   // 0x14
    char gizmo[16]; // 0x1c
    i16 level;      // 0x2c
    i16 character;  // 0x2e
    u8 at_object;   // 0x30
    i8 area;        // 0x31
    u8 pad32[0x2];
} SUPERCOUNTER_PICKUP;

typedef struct SUPERCOUNTER {
    u8 pad00[0x28];
    SUPERCOUNTER_PICKUP pickups[25]; // 0x28
    u8 pad53c[0x3c0];
    u16 count; // 0x8fc
    u8 pad8fe[0x2];
    u8 field_518; // 0x900
    u8 field_519; // 0x901
    u8 field_51a; // 0x902
    u8 pad51b;    // 0x903
    u8 pad904[0x4];
} SUPERCOUNTER;

void SuperCounterConfig_Reset(SUPERCOUNTER *counter) {
    memset(counter, 0, sizeof(SUPERCOUNTER));
    counter->field_518 = 0xff;
    counter->field_519 = 0xff;
    counter->field_51a = 0xff;
    *(i16 *)((u8 *)counter + 0x904) = -1;
}

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
struct LEVELDATA_s;
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
i32 CharIDFromName(char *name);

i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser) {
    i32 index;
    if (NuStrICmp(parser->word_buf, "supercounter_end") == 0) {
        return (counter->count > 0) + 1;
    }
    if (NuStrICmp(parser->word_buf, "pickup") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 8) {
            NuStrCpy(counter->pickups[counter->count].name, parser->word_buf);
            counter->pickups[counter->count].area = -1;
            counter->pickups[counter->count].level = -1;
            counter->pickups[counter->count].character = -1;
            counter->pickups[counter->count].gizmo[0] = 0;
            counter->pickups[counter->count].at_object = 1;
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "in_level") == 0) {
                    if (NuFParGetWord(parser) != 0 && Level_FindByName(parser->word_buf, &index) != 0) {
                        counter->pickups[counter->count].level = index;
                    }
                } else if (NuStrICmp(parser->word_buf, "in_area") == 0) {
                    if (NuFParGetWord(parser) != 0 && Area_FindByName(parser->word_buf, &index) != 0) {
                        counter->pickups[counter->count].area = index;
                    }
                } else if (NuStrICmp(parser->word_buf, "draw_at_gizmo") == 0) {
                    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
                        NuStrCpy(counter->pickups[counter->count].gizmo, parser->word_buf);
                        counter->pickups[counter->count].at_object = 0;
                    }
                } else if (NuStrICmp(parser->word_buf, "draw_at_obj") == 0) {
                    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
                        NuStrCpy(counter->pickups[counter->count].gizmo, parser->word_buf);
                        counter->pickups[counter->count].at_object = 1;
                    }
                } else if (NuStrICmp(parser->word_buf, "character") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        counter->pickups[counter->count].character = CharIDFromName(parser->word_buf);
                    }
                }
            }
            if (counter->pickups[counter->count].level == -1 && counter->pickups[counter->count].area == -1) {
                return 0;
            }
            counter->count++;
        }
    } else if (NuStrICmp(parser->word_buf, "colour") == 0) {
        counter->field_518 = NuFParGetInt(parser);
        counter->field_519 = NuFParGetInt(parser);
        counter->field_51a = NuFParGetInt(parser);
    } else if (NuStrICmp(parser->word_buf, "all_together") == 0) {
        counter->pad51b |= 1;
    }
    return 0;
}
