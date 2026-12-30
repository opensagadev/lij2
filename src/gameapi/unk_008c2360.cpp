// from lb1 gameapi/unk_0063feb0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *str);
i32 NuStrCpy(char *dst, const char *src);
void NuStrUpr(char *dst, const char *src);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

extern i32 g_unk00ad0bf0;

struct CollectEntry_s {
    i16 id; // 0x0
    u8 pad02[0x1a];
};

extern "C" CollectEntry_s *g_unk00ad0bf4;
extern i32 g_unk0105f894;

struct GCDataView_s {
    u8 pad_pad00[0x2];
    u8 pad00[0x13c];
    u32 f13c; // 0x13c
    u8 pad140[0x86];
    i16 s1c8; // 0x1c8
    u8 pad1ca[0x76];
};

struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;

i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count) {
    if (id == -1) {
        return -1;
    }
    if (list && list != g_unk00ad0bf4) {
        for (i32 i = 0; i < count; i++) {
            if (list[i].id == id) {
                return i;
            }
        }
        return -1;
    }
    if (!g_unk00ad0bf4) {
        return -1;
    }
    return *(i16 *)((u8 *)GCDataList + id * 0x398 + 0x2be);
}

struct CollectCfg_s {
    i16 id;        // 0x0
    u8 type;       // 0x2
    u8 area_index; // 0x3
    i32 price;     // 0x4
    u8 flags;      // 0x8
    u8 pad09;
    u16 gold_bricks;     // 0xa
    char cheat_code[16]; // 0xc
};

extern "C" int abs(int);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 CharIDFromName(char *name);
struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
void CollectionConfigDiagnostic(void);

void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end) {
    NUFPAR *parser = NuFParCreate(file);
    CollectCfg_s *entry;
    i32 area;
    if (parser == 0) {
        ((void (*)(char *, ...))CollectionConfigDiagnostic)(file);
        return;
    }

    entry = (CollectCfg_s *)((buffer->addr + 3) & ~3u);
    buffer->void_ptr = entry;
    g_unk00ad0bf4 = (CollectEntry_s *)entry;
    g_unk00ad0bf0 = 0;
    g_unk0105f894 = 0;

    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "collect") != 0 || NuFParGetWord(parser) == 0) {
            continue;
        }
        entry->id = (i16)CharIDFromName(parser->word_buf);
        if (entry->id == -1) {
            continue;
        }
        if (InCollectList_Index(entry->id, g_unk00ad0bf4, g_unk00ad0bf0) != -1) {
            ((void (*)(char *, ...))CollectionConfigDiagnostic)(file, parser->word_buf);
            continue;
        }

        entry->flags &= 0xf2;
        entry->price = 0;
        entry->gold_bricks = 0;
        entry->type = 0;
        entry->area_index = 0xff;
        entry->cheat_code[0] = '\0';

        while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "story") == 0) {
                entry->type = 1;
            } else if (NuStrICmp(parser->word_buf, "area_complete") == 0) {
                if (NuFParGetWord(parser) != 0 && Area_FindByName(parser->word_buf, &area) != 0) {
                    entry->type = 2;
                    entry->area_index = (u8)area;
                }
            } else if (NuStrICmp(parser->word_buf, "supercounter_complete") == 0) {
                entry->type = 0xc;
                entry->area_index = (u8)NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buf, "all_episodes_complete") == 0) {
                entry->type = 3;
            } else if (NuStrICmp(parser->word_buf, "all_hero_episodes_complete") == 0) {
                entry->type = 4;
            } else if (NuStrICmp(parser->word_buf, "any_hero_episode_complete") == 0) {
                entry->type = 5;
            } else if (NuStrICmp(parser->word_buf, "all_villain_episodes_complete") == 0) {
                entry->type = 6;
            } else if (NuStrICmp(parser->word_buf, "any_villain_episode_complete") == 0) {
                entry->type = 7;
            } else if (NuStrICmp(parser->word_buf, "100_percent") == 0) {
                entry->type = 0xb;
            } else if (NuStrICmp(parser->word_buf, "gold_bricks") == 0) {
                entry->type = 0xa;
                entry->gold_bricks = (u16)abs(NuFParGetInt(parser));
            } else if (NuStrICmp(parser->word_buf, "all_minikits_complete") == 0) {
                entry->type = 8;
            } else if (NuStrICmp(parser->word_buf, "minikit") == 0) {
                entry->type = 9;
            } else if (NuStrICmp(parser->word_buf, "buy_in_shop") == 0) {
                entry->flags |= 2;
                entry->price = NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buf, "cheat_code") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) == 6) {
                    NuStrCpy(entry->cheat_code, parser->word_buf);
                    NuStrUpr(entry->cheat_code, entry->cheat_code);
                }
            } else if (NuStrICmp(parser->word_buf, "debug") == 0 || NuStrICmp(parser->word_buf, "debug_only") == 0) {
                entry->flags |= 1;
            }
        }
        if ((entry->type != 0 || (entry->flags & 2) != 0) && entry->type != 0xb) {
            entry->flags |= 4;
            ++g_unk0105f894;
        }
        if ((entry->flags & 1) == 0) {
            ++entry;
            ++g_unk00ad0bf0;
        }
    }
    NuFParDestroy(parser);
    if (g_unk00ad0bf0 > 0) {
        buffer->void_ptr = entry;
    } else {
        g_unk00ad0bf4 = 0;
        ((void (*)(char *, ...))CollectionConfigDiagnostic)(file);
    }
}

struct Unk640420View {
    CollectEntry_s *list; // 0x0
    u16 count_x;          // 0x4
    u16 count_y;          // 0x6
    void *p8;             // 0x8
    void *pc;             // 0xc
    f32 f10;              // 0x10
    u16 w14;              // 0x14
    u8 b16;               // 0x16
    u8 pad17;
};

void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f) {
    i32 i;
    i32 n;
    c->f10 = f;
    c->list = g_unk00ad0bf4;
    c->b16 &= ~1;
    c->count_x = count;
    c->pc = a;
    n = g_unk00ad0bf0;
    c->p8 = b;
    c->count_y = n;
    c->w14 = n;
    for (i = 0; i < c->count_y; i++) {
        ((GCDataView_s *)GCDataList)[c->list[i].id].s1c8 = (u16)i;
    }
}
