// from lb1 batman/sockpar_unk.cpp

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
typedef struct nufpar_s NUFPAR;

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

static void SockParBATMAN_one_player_only(NUFPAR *parser, void *ctx);

static void SockParBATMAN_two_player_only(NUFPAR *parser, void *ctx);

extern NUFPCOMJMP g_unk00ec8024[];

static void SockParBATMAN_one_player_only(NUFPAR *parser, void *ctx) {
    if (ctx != 0) {
        ((SOCK_s *)ctx)->player_flags |= 1;
    }
}

static void SockParBATMAN_two_player_only(NUFPAR *parser, void *ctx) {
    if (ctx != 0) {
        ((SOCK_s *)ctx)->player_flags |= 2;
    }
}

i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParPushComCTX(NUFPAR *parser, void *commands);

i32 NuFParInterpretWordCTX(NUFPAR *parser, void *ctx);

void NuFParPopCom(NUFPAR *parser);

void FUN_007f3b90(NUFPAR *parser, void *ctx) {
    if (ctx != 0) {
        if (NuFParGetWord(parser)) {
            NuFParPushComCTX(parser, g_unk00ec8024);
            NuFParInterpretWordCTX(parser, ctx);
            NuFParPopCom(parser);
        }
    }
}

struct SockSlotView {
    unsigned short flags;
    unsigned short bits;
    char pad4[0x184 - 4];
    u8 pad_end[0x24];
};

struct SockOwnerView {
    u8 pad00[0x214 - 0x0];
    SockSlotView **slots;
    u8 pad218[0x29d0 - 0x218];
};

struct GameObject_s;
extern GameObject_s *player2;

static void SockSlotApply(SockSlotView *e) {
    if (e->bits & 1) {
        if (player2) {
            e->flags |= 0x100;
        } else {
            e->flags &= 0xfeff;
        }
    }
    if (e->bits & 2) {
        if (player2) {
            e->flags &= 0xfeff;
        } else {
            e->flags |= 0x100;
        }
    }
}

void SockSlotsFixup(SockOwnerView *owner) {
    if (owner == 0 || owner->slots == 0) {
        return;
    }
    SockSlotView *e = (SockSlotView *)((char *)*owner->slots + 0x68);
    for (i32 i = 32; i != 0; i--) {
        SockSlotApply(&e[0]);
        SockSlotApply(&e[1]);
        SockSlotApply(&e[2]);
        SockSlotApply(&e[3]);
        e += 4;
    }
}
