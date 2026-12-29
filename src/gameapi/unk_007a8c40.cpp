// from lij1 gameapi/unk_005f7e50.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
int qrand(void);

typedef struct HINT {
    u8 pad00[0xc];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    f32 repeat_delay; // 0x18
    u8 pad1c[0x4];
    u8 completed; // 0x20
    u8 pad21[0x3];
    f32 cooldown; // 0x24
} HINT;

typedef struct HINTSYS {
    u8 pad00[0x8];
    HINT *active_hint; // 0x8
    u8 pad0c[0x14];
} HINTSYS;

extern HINTSYS g_unk0105867c;
HINT *Hint_FindHint(i32 id);
extern HINT *g_unk01058684;
extern "C" char **TTab;
extern u8 g_unk01058689;
extern f32 g_unk01058694;
void Hint_SaveGameState(HINT *hint);
void Hint_SetHint(HINT *, i32, i32);
extern float g_unk01058698;

struct Unk5f82b0Hint {
    u8 pad00[0xe - 0x0];
    u8 flags;
    u8 pad0f[0x18 - 0xf];
    f32 repeat_delay;
    // 0x18
    u16 count;
    // 0x1c
    u8 completed;
    u8 pad1f[0x20 - 0x1f];
    f32 cooldown; // 0x20
};

void Hint_SetHint(Unk5f82b0Hint *h, i32 force, i32 arg3) {
    if (g_unk01058684 != NULL && (Unk5f82b0Hint *)g_unk01058684 == h) {
        return;
    }
    if (h != NULL) {
        if (force == 0) {
            if (h->completed != 0 && arg3 == 0) {
                return;
            }
            if (h->cooldown > 0.0f) {
                return;
            }
        }
        g_unk01058698 = g_unk01058694 = 0.0f;
    } else {
        g_unk01058684 = NULL;
        return;
    }
    g_unk01058684 = (HINT *)h;
    if (force == 0) {
        h->count += 1;
        if (h->flags & 1) {
            h->completed = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
    i32 r;
    do {
        r = qrand() / 0x4000;
    } while (r == g_unk01058689);
    g_unk01058689 = (u8)r;
    g_unk01058698 = 0.0f;
    h->cooldown = h->repeat_delay;
}

void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
    HINT *hint;
    if (g_unk0105867c.active_hint != NULL && g_unk0105867c.active_hint->id == hint_id) {
        return;
    }
    if (hint_id < 0) {
        g_unk0105867c.active_hint = NULL;
        return;
    }
    hint = Hint_FindHint(hint_id);
    if (hint != NULL) {
        Hint_SetHint(hint, force, allow_completed);
    }
}

struct Unk005f8400View {
    u8 pad00[0x1c];
    u16 f14; // 0x1c
    u8 f16;  // 0x1e
    u8 pad1f;
};

void Hint_SetComplete(i32 id) {
    if (id != -1) {
        Unk005f8400View *h = (Unk005f8400View *)Hint_FindHint(id);
        if (h != NULL && h->f16 == 0 && ((((u8 *)h)[0xe] & 1) == 0 || h->f14 != 0)) {
            h->f16 = 1;
            Hint_SaveGameState((HINT *)h);
        }
    }
}
