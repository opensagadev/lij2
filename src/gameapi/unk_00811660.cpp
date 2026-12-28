#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "gameapi_types.h"
#include <stddef.h>

struct CCStringTable {
    char *Get(i32 index);
    i32 Has(char *string);
};

extern CCStringTable g_unk00ec52e8;

void FUN_005f6220(char *group);
char *FUN_00653cb0(char *string, i32 unk);

// The names of the builder parts that a menu shows, and which of them are new.
struct BuilderNames {
    u8 pad0[0x20c];
    char *name[2][4]; // 0x20c
    u8 is_new[2][4];  // 0x22c

    void FUN_00811660(i32 a, f32 b, i32 c);
    void SetName(i32 row, i32 column, char *text);
    void ClearName(i32 row, i32 column);
    void SetNew(i32 row, i32 column);
    void ClearNew(i32 row, i32 column);
    i32 IsNew(i32 row, i32 column);
    void FUN_00841e50(i32 a, i32 b, f32 c, i32 d);
};

void BuilderNames::FUN_00811660(i32 a, f32 b, i32 c) {
    FUN_00841e50(a, 0, b, c);
}

// The text itself, or the one it stands for among the builder's strings.
char *FUN_00811680(char *text) {
    FUN_005f6220("builder");
    char *string = FUN_00653cb0(text, 0);
    FUN_005f6220(NULL);
    if (g_unk00ec52e8.Has(string) == 0) {
        text = string;
    }
    return text;
}

void BuilderNames::SetName(i32 row, i32 column, char *text) {
    FUN_005f6220("builder");
    char *string = FUN_00653cb0(text, 0);
    FUN_005f6220(NULL);
    name[row][column] = g_unk00ec52e8.Has(string) != 0 ? text : string;
}

void BuilderNames::ClearName(i32 row, i32 column) {
    name[row][column] = NULL;
}

void BuilderNames::SetNew(i32 row, i32 column) {
    is_new[row][column] = 1;
}

void BuilderNames::ClearNew(i32 row, i32 column) {
    is_new[row][column] = 0;
}

i32 BuilderNames::IsNew(i32 row, i32 column) {
    return is_new[row][column];
}

struct ButtonBit {
    i32 id;
    u32 mask; // 0x04
};

extern ButtonBit g_unk00ec8bf8[];

struct ButtonPad {
    u8 pad0[4];
    u32 pressed; // 0x04
    u32 held;    // 0x08
};

struct ButtonObject {
    u8 pad0[0x1730];
    ButtonPad *pad; // 0x1730
};

struct ButtonReader {
    u32 Held(ButtonObject *object, i32 button);
    u32 Pressed(ButtonObject *object, i32 button);
};

u32 ButtonReader::Held(ButtonObject *object, i32 button) {
    return object->pad->held & g_unk00ec8bf8[button].mask;
}

u32 ButtonReader::Pressed(ButtonObject *object, i32 button) {
    return object->pad->pressed & g_unk00ec8bf8[button].mask;
}

extern u8 *g_unk0105b6f0; // a bit for each of 511 numbers

void FUN_008117e0(i32 bit) {
    if (g_unk0105b6f0 != NULL && bit > 0 && bit < 0x200) {
        g_unk0105b6f0[bit / 8] |= 1 << (bit & 7);
    }
}

void FUN_00811820(i32 bit) {
    if (g_unk0105b6f0 != NULL && bit > 0 && bit < 0x200) {
        g_unk0105b6f0[bit / 8] &= ~(1 << (bit & 7));
    }
}

i32 FUN_00811860(i32 bit) {
    if (g_unk0105b6f0 != NULL && bit > 0 && bit < 0x200 && (g_unk0105b6f0[bit / 8] & (1 << (bit & 7))) == 0) {
        return 0;
    }
    return 1;
}

i32 FUN_008118b0() {
    return 0;
}

struct EpisodeAreas {
    char *second; // 0x00
    char *first;  // 0x04
};

extern EpisodeAreas g_unk00ec8d30[8];

// The entry with either name; NULL for one that does not matter.
i32 FUN_008118c0(char *first, char *second) {
    for (i32 i = 0; i < 8; i++) {
        if (first != NULL && g_unk00ec8d30[i].first != NULL && NuStrICmp(first, g_unk00ec8d30[i].first) == 0) {
            return i;
        }
        if (second != NULL && g_unk00ec8d30[i].second != NULL && NuStrICmp(second, g_unk00ec8d30[i].second) == 0) {
            return i;
        }
    }
    return -1;
}

struct AREADATA_s *Area_FindByName(char *name, i32 *index);

void FUN_00811920(i32 entry, struct AREADATA_s **second, struct AREADATA_s **first) {
    if (second != NULL) {
        *second = NULL;
    }
    if (first != NULL) {
        *first = NULL;
    }
    if (entry > 0 && entry < 8) {
        if (second != NULL) {
            *second = Area_FindByName(g_unk00ec8d30[entry].second, NULL);
        }
        if (first != NULL) {
            *first = Area_FindByName(g_unk00ec8d30[entry].first, NULL);
        }
    }
}

struct BuilderItem {
    char *c; // 0x00
    char *a; // 0x04
    char *b; // 0x08
    i32 fc;
    i32 f10;
};

extern BuilderItem g_unk00ec9430[150];

struct BuilderItems {
    i32 Find(char *a, char *b, char *c);
};

i32 BuilderItems::Find(char *a, char *b, char *c) {
    for (i32 i = 0; i < 150; i++) {
        if (a != NULL && NuStrICmp(g_unk00ec9430[i].a, a) == 0) {
            return i;
        }
        if (b != NULL && NuStrICmp(g_unk00ec9430[i].b, b) == 0) {
            return i;
        }
        if (c != NULL && NuStrICmp(g_unk00ec9430[i].c, c) == 0) {
            return i;
        }
    }
    return -1;
}

struct BuilderEntry {
    u8 pad0[12];
};

struct BuilderEntries {
    u8 pad0[0x3f84];
    BuilderEntry *entries; // 0x3f84
};

extern i16 g_unk00eca3b8[6];

extern i16 g_unk00eca3c4[];

BuilderEntry *FUN_00811b60(BuilderEntries *owner, i32 index) {
    return &owner->entries[g_unk00eca3b8[index]];
}

BuilderEntry *FUN_00811b80(BuilderEntries *owner, i32 index) {
    return &owner->entries[g_unk00eca3c4[index]];
}

struct PoolNode {
    i32 a;
    PoolNode *next; // 0x04
    i32 b;          // 0x08
};

struct Pool5000 {
    u8 pad0[0x894];
    PoolNode nodes[5000]; // 0x894
    i32 used;             // 0xf2f4
    PoolNode *free;       // 0xf2f8
    i32 count;            // 0xf2fc

    void Reset();
};

void Pool5000::Reset() {
    for (i32 i = 0; i < 5000; i++) {
        nodes[i].a = 0;
        nodes[i].b = 0;
        if (i + 1 < 5000) {
            nodes[i].next = &nodes[i + 1];
        } else {
            nodes[i].next = NULL;
        }
    }
    used = 0;
    count = 0;
    free = nodes;
}

extern char *g_unk00ec8cf4[8];

extern char *g_unk00ec8fd0[14];

struct BuilderStrings {
    char *Get8(u8 index);
    char *Get14(u8 index);
};

char *BuilderStrings::Get8(u8 index) {
    if (index < 8) {
        return g_unk00ec8cf4[index];
    }
    return NULL;
}

char *BuilderStrings::Get14(u8 index) {
    if (index < 14) {
        return g_unk00ec8fd0[index];
    }
    return NULL;
}
