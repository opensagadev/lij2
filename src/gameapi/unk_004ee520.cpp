// from lb1 batman/unk_004782f0.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <string.h>
struct APICHARACTERMODELLIST_s;
struct CollectEntry_s;
struct TextFontView;
struct TextResetView;
struct Unk00640b80Collection;
struct CollectEntry_s;
struct TextFontView;
struct TextResetView;
struct Unk00640b80Collection;

typedef struct AREADATA_s {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
    u8 padc4[0x4];
    u8 index; // 0xc8
    u8 padc9[0x7];
    u16 challenge_trial_time; // 0xd0
    u8 padd2[0x2];
} AREADATA;

struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct CHEATENTRY_s;

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x0
    u8 pad04[0xc];
    u64 flags; // 0x10
} CHEATSYSTEM_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct numtx_s NUMTX;

struct COLLECTID {
    // size 0x1c
    i16 id;
    u8 type; // 0x2
    u8 pad03[0x19];
};

extern f32 g_unk00c85c38;
extern struct TIMER_s g_unk00a95ff0;

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_s NUHSPECIAL;

struct nuspecial_s {
    u8 pad00[0x30];
    struct nuvec_s pos; // 0x30
    u8 pad3c[0x8];
    char *name;         // 0x44
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

void PlaySfx(char *name, nuvec_s *pos);

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
i32 NuStrCpy(char *dst, const char *src);
float NuFmod(float a, float b);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_004ee400(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static f32 FUN_004ee450(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return FUN_004ee450(angle + 0x4000);
}

void NuMtxSetIdentity(NUMTX *m);
void NuMtxSetRotationX(NUMTX *m, i32 a);
void NuMtxTranslate(NUMTX *m, NUVEC *v);

struct Unk4a6580Cdata {
    u32 f0;    // 0x0
    u32 flags; // 0x4
    u8 pad08[0x40];
};

struct COLLECTID;

struct COLLECTION_s {
    struct COLLECTID *list; // 0x0
    u8 pad04[0x2];
    u16 count_y; // 0x6
    u8 pad08[0x8];
    f32 unknown_10; // 0x10
    u8 pad14[0x4];
};

static f32 NuFabs(f32 f);
static f32 FUN_004ee400(f32 a, f32 b);
static f32 FUN_004ee450(i32 angle);
static f32 NuCosApprox(i32 angle);
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
struct WORLDINFO_s;

struct Unk4785a0Special {
    i32 a; // 0x0
    i32 b; // 0x4
    i32 c; // 0x8
};

struct Unk4785a0Ent {
    void *draw; // 0x0
    u8 pad04[0x8];
    i32 id; // 0xc
    u8 pad10[0x4];
    char *name;                // 0x14
    Unk4785a0Special *special; // 0x18
    u8 pad1c[0x10];
};

struct Unk47e300State;
struct Unk47be50Packet;
struct StatusPacket64;
struct STATUS_STAGE_s;
struct STATUSPACKET_s;
struct Unk47c860Player;
struct Unk47e300Player;
struct Unk47d990Packet;
void FUN_004f0280(Unk47e300State *stage, Unk47be50Packet *packet, i32 current);
void FUN_004f2340(STATUS_STAGE_s *stage, i32 unused, i32 draw);
void FUN_004f2f10(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);
void FUN_004f0cc0(Unk47e300State *stage, Unk47c860Player *packet, i32 current);
void TrueHero_Draw(Unk47e300State *stage, void *pkt, i32 current);
void FUN_004ef7b0(Unk47e300State *ctx, Unk47e300Player *player, f32 x);
void FUN_004eff50(Unk47e300State *stage, void *packet, i32 current);
void FUN_004f16c0(Unk47e300State *stage, Unk47d990Packet *packet, i32 current);
void FUN_004f34c0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);
void FUN_004f3e60(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);
extern i32 lb1_var_00965318[];
extern i32 lb1_var_0096531c;
struct nuhspecial_s;
extern f32 g_unk009c61ec;
extern f32 g_unk009c61f0;
extern f32 g_unk00f09884;
extern "C" u32 g_unk009c61f8;
extern "C" u16 g_unk009c61fc;
extern f32 g_unk00f09890;
extern f32 lb1_var_009c620c;
extern "C" i32 g_unk009c6210;
extern i32 g_unk009c6214;
extern i32 g_unk00f098a4;
extern f32 g_unk0093d774;
extern f32 g_unk0093d778;
extern f32 g_unk00e04964;
extern i32 g_unk00e04968;
extern f32 g_unk00e0496c;
extern f32 g_unk00e04970;
extern f32 g_unk00e04980;
extern f32 g_unk00e04984;
extern f32 g_unk00e04988;
extern f32 g_unk00e0498c;
extern f32 g_unk00e04990;
extern Unk4785a0Ent g_unk00e04998[23];
extern f32 g_unk00e04d8c;
extern f32 g_unk00e04e78;

struct Unk478900Sel {
    u8 pad00[0xc];
    i32 id;  // 0xc
    i16 s10; // 0x10
    u8 pad12[0xe];
    i32 i20; // 0x20
    f32 f24; // 0x24
};

struct Unk478900Obj {
    u8 pad00[0xe8];
    u8 flagsbc; // 0xe8
    u8 pade9[0x73];
    Unk478900Sel *p130; // 0x15c
    Unk478900Sel *p134; // 0x160
    Unk478900Sel *p138; // 0x164
};

extern f32 FRAMETIME;
extern nuvec_s v000;

int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn)(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

f32 SeekLinearF(f32 current, f32 target, f32 step);

struct StatusPacket64 {
    u8 pad00[0x20];
    u8 *area; // 0x20
    u8 pad24[0x4];
    u32 *score; // 0x28
    u8 pad2c[0x86];
    u8 challenge; // 0xb2
    u8 mission;   // 0xb3
    u8 padb4[0x8];
    u32 flags; // 0xbc
    u8 padc0[0x7c];
};

void IncreaseScore(u32 *total, u64 amount, i32 apply_multiplier);

void FUN_00478900(Unk478900Obj *obj) {
    i32 i = 0;
    i32 slot = -1;
    i32 hit = 0;
    nuvec_s v = v000;
    f32 w;
    f32 z = 0.0f;
    if (g_unk00f09884 < z) {
        f32 t = (f32)((g_unk00f09884 - -3.0) / 3.0);
        w = NuCosApprox((i32)(t * 16384.0 + 49152.0));
    } else {
        f32 t = (f32)(1.0 - (g_unk00f09884 - z) / (0.5 - z));
        w = (f32)(NuCosApprox((i32)(t * 16384.0 + 49152.0)) * 0.75 + 0.25);
    }
    for (; g_unk00e04998[i].id != -1; i++) {
        i32 s = i % 9;
        Unk478900Sel *a = obj->p138;
        if (a->s10 == -1 && obj->p134 != 0) {
            Unk478900Sel *b = obj->p134;
            if (b->s10 == -1 && obj->p130 != 0) {
                if (g_unk00e04998[i].id == obj->p130->id) {
                    hit = 1;
                    slot = s;
                }
            } else if (g_unk00e04998[i].id == b->id) {
                hit = 1;
                slot = s;
            }
        } else if (g_unk00e04998[i].id == a->id) {
            slot = s;
        }
        if (i < 9) {
            numtx_s m;
            i32 row = s % g_unk00e04968;
            i32 col = -(s / g_unk00e04968);
            NuMtxSetIdentity(&m);
            NuMtxSetRotationX(&m, -0x4000);
            v.x = row * g_unk0093d774 + g_unk009c61ec;
            v.y = col * g_unk0093d778 - g_unk009c61f0;
            v.z = (f32)(0.88f - g_unk00f09884);
            NuMtxTranslate(&m, &v);
            ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)((nuhspecial_s *)g_unk00e04998[i].special, &m, w);
        }
    }
    if (obj->p138->i20 == -1) {
        f32 q;
        Unk478900Sel *a = obj->p138;
        f32 lim = 3.1f;
        if (hit != 0 && a->f24 < lim) {
            a->f24 = lim;
        }
        obj->p138->f24 = obj->p138->f24 + FRAMETIME;
        a = obj->p138;
        if (a->f24 < 1.0f) {
            q = (f32)(1.0 - (FUN_004ee450(0x4000 - (i32)(a->f24 * -32768.0)) + 1.0) * 0.5);
            q = (f32)(q * 0.25);
            g_unk00f09884 = SeekLinearF(g_unk00f09884, 0.0f, q);
        } else if (a->f24 < 2.0f) {
            q = (f32)(a->f24 - 1.0);
            q = (f32)(NuCosApprox((i32)(q * 16384.0 + 32768.0)) + 1.0);
            g_unk009c61ec = g_unk009c61ec + ((f32)(-slot % g_unk00e04968) * g_unk0093d774 - g_unk009c61ec) * q;
            g_unk009c61f0 = g_unk009c61f0 + ((f32) - (slot / g_unk00e04968) * g_unk0093d778 - g_unk009c61f0) * q;
        } else if (a->f24 < 2.1f && !(obj->flagsbc & 2)) {
            q = (f32)(a->f24 - 2.0);
            q = (f32)(1.0 - q / 0.1f);
            q = NuCosApprox((i32)(q * 16384.0 + 49152.0));
            g_unk009c61ec = g_unk009c61ec + ((f32)(-slot % g_unk00e04968) * g_unk0093d774 - g_unk009c61ec) * q;
            g_unk009c61f0 = g_unk009c61f0 + ((f32) - (slot / g_unk00e04968) * g_unk0093d778 - g_unk009c61f0) * q;
        } else if (a->f24 < lim && !(obj->flagsbc & 2)) {
            q = (f32)(a->f24 - 2.1f);
            if (g_unk00e04964 == 1.1f) {
                a->f24 = lim;
                return;
            }
            q = (f32)(1.0 - (FUN_004ee450(0x4000 - (i32)(q * -32768.0)) + 1.0) * 0.5);
            q = (f32)(q * 0.25);
            g_unk00f09884 = SeekLinearF(g_unk00f09884, 0.5f, q);
        } else {
            a->f24 = 0.0f;
            obj->p138->i20 = 0;
            obj->p130 = 0;
        }
    }
}

struct Unk47e300Char {
    u8 pad00[0x84];
    u8 index; // 0x84
    u8 pad85[0x3];
};

struct Unk47e300Player {
    u8 pad00[0x20];
    Unk47e300Char *chr; // 0x20
    u8 pad24[0x4];
    u32 *total; // 0x28
    u8 pad2c[0x74];
    i32 fa0; // 0xa0
    u8 pada4[0x10];
};

struct Unk47e300State {
    u8 pad00[0x20];
    i32 state;    // 0x20
    f32 time;     // 0x24
    f32 duration; // 0x28
};

extern i32 g_unk01060c30;
extern i32 lb1_var_00ad12b4;
extern i32 g_unk01060ef0;
extern i32 g_unk00ed1114;
extern i32 g_unk00ed1118;
extern f32 g_unk00c85c3c;
extern f32 g_unk00ed1104;
extern f32 g_unk00ed110c;
extern f32 CoinTotalScale;
extern i16 lb1_var_009cd904;
extern char **TTab;

void FUN_008f0fd0(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale, i32 max_pieces, StatusPacket64 *packet, f32 phase);

void FUN_008f2200(f32 a, f32 b, f32 c, f32 d, f32 e, i32 index, Unk47e300Player *player, f32 f, i32 g);

void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red, i32 green, i32 blue);

void FUN_008f0690(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour, i32 mode);

struct Unk479990Flags {
    u8 pad00[0x1fec];
    u32 flags; // 0x1fec
};

struct Unk479990World {
    u8 pad00[0x130];
    Unk479990Flags *p130; // 0x130
};

extern i16 lb1_var_009cd6ec;
extern i16 lb1_var_009cd6f0;
extern i16 lb1_var_009cd8d8;
extern i16 lb1_var_009cd8dc;
extern i16 lb1_var_009cd908;
extern i16 lb1_var_009cd90c;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void FUN_004e5f60(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);

#define PACK_COLOUR(a, r, g, b) ((((((((u32)(a)) << 8) | ((r) & 0xff)) << 8) | ((g) & 0xff)) << 8) | ((b) & 0xff))

#define PANEL_COLOUR(a) PACK_COLOUR(a, g_unk01060ef0, g_unk00ed1118, g_unk00ed1114)

static const f32 kPanelZ = 1.0f;

void TrueHero_Draw(Unk47e300State *stage, void *pkt, i32 current) {
    u8 *raw = (u8 *)pkt;
    char text[32];
    f32 full_fade = 1.0f;
    f32 scale_in = 1.0f;
    f32 scale_out = 1.0f;
    f32 title_alpha;
    f32 bar_alpha;
    f32 percent_alpha;
    f32 percent_scale;
    f32 mode_scale;
    f32 title_scale;
    f32 extra;
    u16 title_angle;
    u16 mode_angle;
    u32 percent_angle;
    Unk479990World *world;
    i32 step;
    u32 colour;
    world = (Unk479990World *)WorldInfo_CurrentlyActive();
    extra = 0.0f;
    if (current == 0) {
        return;
    }
    title_alpha = 0.0f;
    bar_alpha = 0.0f;
    percent_alpha = 0.0f;
    percent_scale = 0.0f;
    mode_scale = 0.0f;
    title_scale = 0.0f;
    mode_angle = 0;
    title_angle = 0;
    percent_angle = 0;
    step = stage->state;
    switch (step) {
        case -1:
            return;
        case 0:
            percent_angle = 0;
            mode_angle = 0;
            g_unk00e0496c = 0.33f;
            title_angle = 0;
            g_unk00e04970 = -0.7f;
            title_scale = 0.0f;
            mode_scale = 0.0f;
            bar_alpha = 0.0f;
            title_alpha = 0.0f;
            break;
        case 1:
            bar_alpha = (f32)(1.0 - (FUN_004ee450(0x4000 - (i32)(FUN_004ee400(stage->time, stage->duration) * -32768.0)) + 1.0) * 0.5);
            percent_angle = g_unk009c61fc;
            mode_angle = 0;
            title_angle = 0;
            title_alpha = bar_alpha;
            percent_scale = bar_alpha;
            title_scale = 0.0f;
            mode_scale = 0.0f;
            break;
        case 2:
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            title_scale = (f32)(FUN_004ee450((i32)(stage->time / stage->duration * 16384.0 + 32768.0) + 0x4000) + 1.0);
            title_angle = g_unk009c61fc;
            mode_angle = 0;
            percent_angle = 0;
            mode_scale = 0.0f;
            break;
        case 3:
            mode_angle = 0;
            title_angle = 0;
            bar_alpha = 1.0f;
            percent_angle = 0;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            title_scale = 1.0f;
            mode_scale = 0.0f;
            break;
        case 4:
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            title_scale = 1.0f;
            mode_scale = (f32)(FUN_004ee450((i32)(stage->time / stage->duration * 16384.0 + 32768.0) + 0x4000) + 1.0);
            percent_angle = 0;
            title_angle = 0;
            mode_angle = (u16)-g_unk009c61fc;
            break;
        case 5:
            percent_angle = 0;
            mode_angle = 0;
            title_angle = 0;
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            mode_scale = 1.0f;
            title_scale = 1.0f;
            full_fade = stage->time;
            if (full_fade > 1.0f) {
                full_fade = 1.0f;
            }
            full_fade = (f32)(1.0 - (FUN_004ee450(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
            break;
        case 6:
            percent_angle = 0;
            mode_angle = 0;
            title_angle = 0;
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_scale = 1.0f;
            mode_scale = 1.0f;
            title_scale = 1.0f;
            if (stage->time < 1.0f) {
                full_fade = stage->time;
            } else {
                full_fade = stage->time < stage->duration ? 1.0f : 1.0f;
            }
            full_fade = (f32)(1.0 - (FUN_004ee450(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
            if (full_fade < 1.0f) {
                scale_in = (f32)(1.0 + full_fade * 0.5);
                scale_out = (f32)(1.0 - full_fade * 0.5);
            }
            break;
        case 7:
            percent_angle = 0;
            mode_angle = 0;
            title_angle = 0;
            percent_scale = 1.0f;
            mode_scale = 1.0f;
            title_scale = 1.0f;
            bar_alpha = 1.0f;
            title_alpha = 1.0f;
            percent_alpha = (f32)(1.0 - (1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5));
            break;
        case 8:
            if (stage->time < 1.0f) {
                full_fade = 1.0f - stage->time;
            } else {
                full_fade = 0.0f;
            }
            percent_angle = g_unk009c61fc;
            title_angle = g_unk009c61fc;
            mode_angle = (u16)-g_unk009c61fc;
            full_fade = NuCosApprox((i32)(full_fade * 16384.0 + 49152.0));
            bar_alpha = full_fade;
            title_alpha = full_fade;
            percent_scale = full_fade;
            mode_scale = full_fade;
            title_scale = full_fade;
            break;
        case 9:
            percent_scale = 1.0f;
            mode_scale = 1.0f;
            title_scale = 1.0f;
            if (stage->duration > 1.0f && stage->time > stage->duration - g_unk00ed1104) {
                extra = (stage->time - (stage->duration - g_unk00ed1104)) / g_unk00ed1104;
            } else {
                extra = 0.0f;
            }
            if (stage->time < 1.0f) {
                full_fade = stage->time;
            } else if (stage->time >= stage->duration) {
                full_fade = 1.0f;
                g_unk00e04980 = 1.0f;
            } else {
                full_fade = 1.0f;
            }
            break;
    }
    if (step <= 0) {
        return;
    }
    if (world->p130->flags & 0x4000) {
        NuStrCpy(text, (char *)TTab[lb1_var_009cd6ec]);
    } else {
        NuStrCpy(text, (char *)TTab[lb1_var_009cd6f0]);
    }
    colour = PANEL_COLOUR((u8)(title_alpha * 255.0));
    FUN_008f0690(text, title_angle, title_scale * g_unk00f09890, g_unk00ed110c * title_scale, title_scale, colour, 0);
    NuStrCpy(text, (char *)TTab[(*(u32 *)(raw + 0xbc) & 0x40) ? lb1_var_009cd8dc : lb1_var_009cd8d8]);
    FUN_008f0690(text, mode_angle, mode_scale * g_unk00f09890, -g_unk00ed110c * mode_scale, mode_scale,
                 PANEL_COLOUR((u8)(title_alpha * 255.0)), 0);
    if (stage->state == 6) {
        FUN_008f0690((void *)"100%%", 0, 0.0f, -0.2f, scale_in, PANEL_COLOUR((u8)((1.0f - full_fade) * 64.0)), 0);
        FUN_008f0690((void *)"100%%", 0, 0.0f, -0.2f, scale_out, PANEL_COLOUR((u8)((1.0f - full_fade) * 64.0)), 0);
    } else if (stage->state == 7) {
        sprintf(text, "%i%%", (i32) * (f32 *)(raw + 0x64));
        FUN_008f0690(text, percent_angle, 0.0f, -0.2f, percent_scale, PANEL_COLOUR((u8)(percent_alpha * 255.0)), 0);
    } else if (stage->state < 6) {
        sprintf(text, "%i%%", (i32) * (f32 *)(raw + 0x64));
        FUN_008f0690(text, percent_angle, 0.0f, -0.2f, percent_scale, PANEL_COLOUR((u8)(title_alpha * 255.0)), 0);
    } else if (stage->state == 9) {
        percent_alpha = stage->time;
        if (stage->time >= 0.0f && stage->time < 1.0f && stage->duration < 2.0f) {
            percent_alpha = (f32)(1.0 - (FUN_004ee450(0x4000 - (i32)(percent_alpha * -32768.0)) + 1.0) * 0.5);
        } else {
            if (stage->time >= 0.0f && stage->time < 1.0f && stage->duration >= 3.0f) {
                percent_alpha = (f32)(1.0 - (1.0 - (FUN_004ee450(0x4000 - (i32)(percent_alpha * -32768.0)) + 1.0) * 0.5));
            } else {
                percent_alpha = 1.0f;
            }
        }
        if (stage->duration < 5.0f) {
            f32 t = (f32)(percent_alpha * 0.333f);
            FUN_008f2200(0.0f, 0.0f, kPanelZ, t, t, raw[0xc2] + *(i32 *)(raw + 0xa4), (Unk47e300Player *)raw, extra, lb1_var_00ad12b4);
            FUN_008f0690(TTab[((*(Unk479990Flags **)(raw + 0x20))->flags & 0x4000) ? (i32)lb1_var_009cd908 : (i32)lb1_var_009cd90c],
                         (u16)(percent_alpha * 196608.0), 0.0f, -g_unk00ed110c, percent_alpha, PANEL_COLOUR(-1), 0);
        }
    }
    if (stage->state != 9) {
        FUN_004e5f60(0.0f, percent_scale * -0.0, (i32) * (f32 *)(raw + 0x64), 100, 1.0f, (f32)(percent_scale * 1.5), bar_alpha,
                     percent_angle);
    }
}

void FUN_004ef7b0(Unk47e300State *ctx, Unk47e300Player *player, f32 x) {
    f32 b = 1.0f;
    f32 a = 1.0f;
    f32 c = 0.0f;
    f32 d = 0.0f;
    i32 idx = 0;
    if (*(i32 *)&x == 0) {
        return;
    }
    switch (ctx->state) {
        case -1:
            return;
        case 0:
            b = 0.0f;
            lb1_var_009c620c = 0.0f;
            g_unk00e04988 = 0.7f;
            g_unk00e0498c = g_unk00e04984;
            break;
        case 1:
            a = ctx->time / ctx->duration;
            b = a;
            a = (f32)(1.0 - (FUN_004ee450(0x4000 - (i32)(a * -32768.0)) + 1.0) * 0.5);
            c = a;
            {
                f32 s = FUN_004ee450(0x4000 - (i32)(FUN_004ee400(ctx->time, ctx->duration) * -32768.0));
                g_unk00e0498c = (f32)(1.0 + (1.0 - (1.0 - (s + 1.0) * 0.5)) * g_unk00e04984);
            }
            if (player->fa0 <= 0) {
                idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
            } else {
                idx = g_unk01060c30;
            }
            if (idx < 0) {
                idx = 0;
            }
            break;
        case 2:
            a = 1.0f;
            b = 1.0f;
            c = 1.0f;
            {
                if (ctx->time < ctx->duration - 0.25) {
                    g_unk00e0498c = (f32)(FUN_004ee450((i32)(FUN_004ee400(ctx->time, ctx->duration - 0.25) * 16384.0 + 49152.0) + 0x4000) *
                                          (f64)0.333f);
                } else {
                    g_unk00e0498c = 0.333f;
                }
            }
            if (player->fa0 <= 0) {
                idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
            } else {
                idx = g_unk01060c30;
            }
            if (idx < 0) {
                idx = 0;
            }
            break;
        case 3:
            c = 1.0f;
            a = 1.0f;
            b = 1.0f;
            {
                if (ctx->time > ctx->duration - g_unk00ed1104) {
                    d = (ctx->time - (ctx->duration - g_unk00ed1104)) / g_unk00ed1104;
                } else {
                    d = 0.0f;
                }
                g_unk00e0498c = 1.0f;
            }
            if (player->fa0 <= 0) {
                idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
            } else {
                idx = g_unk01060c30;
            }
            idx = idx + 1;
            if (idx < 0) {
                idx = 0;
            }
            {
                f32 s = FUN_004ee450(0x4000 - (i32)(d * -32768.0));
                s = NuFabs(s);
                d = (f32)(1.0 + (f32)(1.0 - s) * 0.25);
            }
            break;
        case 4: {
            i32 t = g_unk01060c30;
            b = 1.0f;
            f32 q = (f32)(ctx->time / (ctx->duration * 0.5)) - 1.0;
            a = NuFabs(q);
            c = 1.0f;
            if (player->fa0 <= 0) {
                idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
            } else {
                idx = t;
            }
            if (t == 0) {
                g_unk00e0498c = 1.0f;
            } else {
                f32 s = FUN_004ee450(0x4000 - (i32)(FUN_004ee400(ctx->time, ctx->duration) * -32768.0));
                g_unk00e0498c = (f32)(1.0 - (s + 1.0) * 0.5);
            }
            break;
        }
        case 5:
            a = 1.0f;
            c = 1.0f;
            {
                f64 r = ctx->time / ctx->duration;
                b = (f32)(1.0f - r);
                g_unk00e0498c = 1.0f;
                if (player->fa0 <= 0) {
                    idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
                } else {
                    idx = g_unk01060c30;
                }
                if (ctx->time < ctx->duration) {
                    f32 y = g_unk00c85c3c + (g_unk00c85c38 - g_unk00c85c3c) * FUN_004ee450((i32)(r * 16384.0));
                    CoinTotal_Draw(*player->total, y, CoinTotalScale, 1, 1.0f, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0);
                } else {
                    f32 y = (g_unk00c85c38 - g_unk00c85c3c) + g_unk00c85c3c;
                    CoinTotal_Draw(*player->total, y, CoinTotalScale, 1, 1.0f, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0);
                }
            }
            break;
        default:
            break;
    }
    if (ctx->state <= 0) {
        return;
    }
    if (ctx->state < 5 || ctx->time < ctx->duration) {
        u32 colour = ((u32)(u8)(i32)(b * 255.0) << 24) | ((u32)(u8)g_unk01060ef0 << 16) | ((u32)(u8)g_unk00ed1118 << 8) | (u8)g_unk00ed1114;
        FUN_008f0690(TTab[lb1_var_009cd904], g_unk009c61fc, 0.0f, c * g_unk00ed110c, c, colour, 0);
    }
    if (idx == 0) {
        u32 colour = ((u32)(u8)(i32)(a * 255.0) << 24) | ((u32)(u8)g_unk01060ef0 << 16) | ((u32)(u8)g_unk00ed1118 << 8) | (u8)g_unk00ed1114;
        FUN_008f0690((void *)"?", idx, 0.0f, 0.0f, (f32)(c * (f64)1.2f), colour, idx);
        return;
    }
    if (ctx->state < 5 || ctx->time < ctx->duration) {
        FUN_008f0fd0(0.0f, 0.0f, 1.1f, 0.333f, (f32)(g_unk00e0498c * (f64)0.333f), idx, (StatusPacket64 *)player, d);
    }
}

struct Unk_GameObject1144;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
extern i16 lb1_var_009cd764;

void FUN_00810df0(int, struct IconDrawName *, float, float, float, float, int, float, float, int, struct nuhspecial_s *, int);
typedef void (*FUN_00810df0_fn)(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a,
                                f32 alpha_b, i32 draw_icon, NUHSPECIAL *special);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

void FUN_004eff50(Unk47e300State *stage, void *packet, i32 current) {
    f32 icon_alpha = 0.0f;
    f32 title_alpha;
    i32 sliding;
    if (current == 0 || stage->state <= 0) {
        return;
    }
    sliding = 1;
    if (stage->time < 0.5f) {
        title_alpha = stage->time * 2.0f;
    } else if (stage->time < 3.5) {
        title_alpha = 1.0f;
    } else if (stage->time < 4.0f) {
        icon_alpha = (stage->time - 3.5) * 2.0;
        title_alpha = 1.0f - icon_alpha;
    } else {
        title_alpha = 0.0f;
        if (stage->time < 6.0f) {
            icon_alpha = 1.0f;
        } else if (stage->time < 6.5) {
            icon_alpha = 1.0f - (stage->time - 6.0) * 2.0;
            sliding = 0;
        } else {
            return;
        }
    }
    if (icon_alpha > 0.0f) {
        ((FUN_00810df0_fn)FUN_00810df0)(-1, NULL, 0.0f,
                                        (sliding ? (1.0f - FUN_004ee450((i32)(icon_alpha * 16384.0f))) * -0.5f : 0.0f) + 0.225f, 0.0f, 0.4f,
                                        0x9c, icon_alpha, icon_alpha, 1, NULL);
        SmartTextEx((char *)TTab[*(i32 *)((char *)CDataList - 0x40)], 0.0f, -0.1f, 1.0f, 0.5f, 0.5f, 0.5f, 0, (u8)g_unk00ed1114,
                    (u8)g_unk00ed1118, (u8)g_unk01060ef0, 1.7f, 1, NULL, 0, (i32)(icon_alpha * 128.0f));
    }
    if (title_alpha > 0.0f) {
        FUN_008f0690(
            TTab[lb1_var_009cd764], g_unk009c61fc, 0.0f, 0.225f, g_unk00e04990,
            ((u32)(title_alpha * 255.0) << 24) | ((u32)(u8)g_unk01060ef0 << 16) | ((u32)(u8)g_unk00ed1118 << 8) | (u8)g_unk00ed1114, 0);
    }
}

struct Unk47c860Panel {
    u8 pad00[0xe];
    u8 on; // 0xe
    u8 pad0f;
};

struct Unk47c860World {
    u8 pad00[0x34c];
    Unk47c860Panel *panels; // 0x34c
    u8 pad350[0x27b8];
};

struct Unk47be50Text {
    u8 pad00[0x4];
    i16 *id; // 0x4
};

struct CHEATENTRY_s {
    Unk47be50Text *text; // 0x0
    u8 pad04[0x18];
};

struct Unk47be50Area {
    u8 pad00[0x86];
    i8 cheat; // 0x86
};

struct Unk47be50Packet {
    u8 pad00[0x20];
    Unk47be50Area *area; // 0x20
};

extern WORLDINFO_s *WORLD;
extern CHEATSYSTEM_s *CheatSystem;
extern TIMER g_unk00a95ff0;
extern i16 lb1_var_009cd76c;

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

void FUN_004f0280(Unk47e300State *stage, Unk47be50Packet *packet, i32 current) {
    if (current == 0 || stage->state <= 0) {
        return;
    }
    f32 title_scale = 0.0f;
    f32 cheat_scale = 0.0f;
    f32 title_alpha = 0.0f;
    f32 cheat_alpha = 0.0f;
    f32 brick_scale = 1.0f;
    i32 title_angle = 0;
    i32 cheat_angle = 0;
    switch (stage->state) {
        case 1:
            brick_scale = 1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5;
            title_angle = 0;
            cheat_angle = 0;
            cheat_alpha = 0.0f;
            cheat_scale = 0.0f;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            break;
        case 2:
            cheat_alpha = 1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5;
            cheat_angle = g_unk009c61fc;
            title_angle = 0;
            cheat_scale = cheat_alpha;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            break;
        case 3:
            cheat_alpha = 1.0f;
            title_angle = 0;
            cheat_scale = 1.0f;
            cheat_angle = 0;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            break;
        case 4:
            cheat_alpha = 1.0f;
            cheat_scale = 1.0f;
            title_alpha = 1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5;
            cheat_angle = 0;
            title_angle = (u16)-g_unk009c61fc;
            title_scale = title_alpha;
            break;
        case 5:
            cheat_alpha = 1.0f;
            title_angle = 0;
            cheat_scale = 1.0f;
            cheat_angle = 0;
            title_alpha = 1.0f;
            title_scale = 1.0f;
            break;
        case 6:
            title_alpha = 1.0f;
            title_angle = 0;
            title_scale = 1.0f;
            cheat_angle = 0;
            cheat_alpha = 1.0f;
            cheat_scale = 1.0f;
            brick_scale = FUN_004ee450((i32)(stage->time / stage->duration * 32768.0)) * 0.25 + 1.0;
            break;
        case 7:
            title_alpha = 1.0 - (1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5);
            cheat_angle = g_unk009c61fc;
            title_angle = (u16)-g_unk009c61fc;
            cheat_alpha = title_alpha;
            title_scale = title_alpha;
            cheat_scale = title_alpha;
            brick_scale = title_alpha;
            break;
    }
    FUN_008f0690(TTab[*CheatSystem->cheats[packet->area->cheat].text->id], cheat_angle, 0.0f, cheat_scale * g_unk00ed110c, cheat_scale,
                 ((u32)(cheat_alpha * 255.0) << 24) | ((u32)(u8)g_unk01060ef0 << 16) | ((u32)(u8)g_unk00ed1118 << 8) | (u8)g_unk00ed1114,
                 0);
    u16 rotation = (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0);
    DrawPanel3DObjectNoAlpha(0.0f, 0.0f, kPanelZ, brick_scale, brick_scale, brick_scale, (u16)(FUN_004ee450(rotation * 2) * 1820.0),
                             rotation, 0, (nuhspecial_s *)(((Unk47c860World *)WORLD)->panels + 180), 2);
    FUN_008f0690(TTab[lb1_var_009cd76c], title_angle, 0.0f, title_scale * -g_unk00ed110c, title_scale,
                 ((u32)(title_alpha * 255.0) << 24) | ((u32)(u8)g_unk01060ef0 << 16) | ((u32)(u8)g_unk00ed1118 << 8) | (u8)g_unk00ed1114,
                 0);
}

struct Unk47c860Player {
    u8 pad00[0x28];
    u32 *total; // 0x28
    u8 pad2c[0x64];
    u32 score[2]; // 0x90
    u8 pad98[0x18];
    u8 flag[2]; // 0xb0
    u8 padb2[0x2];
};

extern f32 PANEL_COINX;
extern f32 PANEL_COINY;
extern f32 HudScoreX;
extern f32 PANEL_COINSCALE_END;
extern f32 HudScoreScale;
extern f32 CoinTotalTargetOffsetY;
extern f32 g_unk00ecdaec;
extern f32 g_unk00ecdaf0;
extern f32 text3d_width;
extern i16 lb1_var_009cd910;

i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

extern "C" void Text_MakeScore(u32 score, char *text);

void FUN_004f0cc0(Unk47e300State *stage, Unk47c860Player *packet, i32 current) {
    f32 players_scale = 0.0f;
    f32 total_scale = 0.0f;
    f32 total_ratio = 0.0f;
    f32 title_alpha = 1.0f;
    f32 y_offset = g_unk00c85c3c;
    u16 title_angle = 0;
    f32 players_y;
    f32 blend;
    i32 player;
    char text[8];
    if (current == 0) {
        return;
    }
    switch (stage->state) {
        case 0:
            title_alpha = 0.0f;
            break;
        case 1:
            if (stage->time < 0.5f) {
                total_scale = 1.0 - (FUN_004ee450(0x4000 - (i32)((stage->time + stage->time) * -32768.0)) + 1.0) * 0.5;
                title_angle = g_unk009c61fc;
                players_scale = 0.0f;
            } else if (stage->time < 1.0f) {
                total_scale = 1.0f;
                players_scale = 1.0 - (FUN_004ee450(0x4000 - (i32)(((stage->time - 0.5) * 2.0) * -32768.0)) + 1.0) * 0.5;
                title_angle = 0;
            } else {
                total_scale = 1.0f;
                players_scale = 1.0f;
                title_angle = 0;
            }
            title_alpha = stage->time;
            blend = stage->time / stage->duration;
            blend = 1.0 - (FUN_004ee450(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
            y_offset = (g_unk00c85c38 - g_unk00c85c3c) * blend + g_unk00c85c3c + PANEL_COINY;
            break;
        case 2:
            title_angle = 0;
            y_offset = (g_unk00c85c38 - g_unk00c85c3c) + g_unk00c85c3c + PANEL_COINY;
            players_scale = 1.0f;
            total_scale = 1.0f;
            break;
        case 3:
            title_angle = 0;
            y_offset = (g_unk00c85c38 - g_unk00c85c3c) + g_unk00c85c3c + PANEL_COINY;
            players_scale = 1.0f;
            total_scale = 1.0f;
            total_ratio = stage->time / stage->duration;
            break;
        case 4:
            title_angle = g_unk009c61fc;
            title_alpha = 1.0f - stage->time;
            players_scale = 1.0 - (FUN_004ee450(0x4000 - (i32)((1.0f - stage->time / stage->duration) * -32768.0)) + 1.0) * 0.5;
            total_scale = players_scale;
            blend = stage->time / stage->duration;
            blend = 1.0 - (FUN_004ee450(0x4000 - (i32)((1.0f - blend) * -32768.0)) + 1.0) * 0.5;
            y_offset = (g_unk00c85c38 - g_unk00c85c3c) * blend + g_unk00c85c3c + PANEL_COINY;
            break;
    }
    if (stage->state <= 0) {
        return;
    }
    players_y = y_offset - (f64)0.01f;
    for (player = 0; player < 2; player++) {
        f32 alpha;
        f32 coin_x;
        f32 text_x;
        u32 coins;
        i32 object_index;
        if (packet->flag[player] != 0) {
            alpha = 1.0f;
        } else {
            alpha = title_alpha * 0.25;
        }
        coins = packet->score[player];
        object_index = coins >= 10000 ? 0xbc : coins >= 1000 ? 0xa2 : coins >= 100 ? 0x9a : 0x92;
        if (player == 0) {
            coin_x = -PANEL_COINX;
            text_x = -HudScoreX;
        } else {
            coin_x = PANEL_COINX;
            text_x = HudScoreX;
        }
        if (((Unk47c860World *)WORLD)->panels[object_index].on != 0) {
            DrawPanel3DObject(coin_x, y_offset - (f64)0.04f, 1.0f, PANEL_COINSCALE_END, PANEL_COINSCALE_END, PANEL_COINSCALE_END, 0, 0, 0,
                              (nuhspecial_s *)&((Unk47c860World *)WORLD)->panels[object_index], 0, alpha);
        }
        Text_MakeScore(packet->score[player], text);
        FUN_008f0690(text, 0, (player != 0 ? 0.12f : -0.12f) + text_x, players_y, HudScoreScale + (f64)0.13f,
                     PACK_COLOUR((u8)(alpha * 255.0), (u8)g_unk01060ef0, (u8)g_unk00ed1118, (u8)g_unk00ed1114), player != 0 ? 8 : 2);
    }
    if (stage->state == 3) {
        char total[32];
        f64 size;
        f32 grow;
        f32 shrink;
        f32 coin_scale;
        f32 coin_size;
        Text_MakeScore(*packet->total, total);
        size = CoinTotalTargetOffsetY * players_scale * total_scale * 1.5;
        grow = 1.0f + total_ratio * 0.5;
        grow = grow * size;
        shrink = 1.0f - total_ratio * 0.5;
        shrink = shrink * size;
        Text3DEx(total, 0.0f, 0.0f, 1.0f, shrink, shrink, shrink, 0, (u8)g_unk00ed1114, (u8)g_unk00ed1118, (u8)g_unk01060ef0,
                 (u8)(i32)((1.0f - total_ratio) * 128.0));
        Text3DEx(total, 0.0f, 0.0f, 1.0f, grow, grow, grow, 0, (u8)g_unk00ed1114, (u8)g_unk00ed1118, (u8)g_unk01060ef0,
                 (u8)(i32)((1.0f - total_ratio) * 128.0));
        coin_scale = total_scale * 1.5;
        coin_size = g_unk00ecdaec * coin_scale * FUN_004ee450((i32)(title_alpha * 16384.0));
        if (((Unk47c860World *)WORLD)->panels[lb1_var_00965318[0]].on != 0) {
            DrawPanel3DObject(-(text3d_width * 0.5) - coin_scale * g_unk00ecdaf0, 0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                              (nuhspecial_s *)&((Unk47c860World *)WORLD)->panels[lb1_var_00965318[0]], 0, 1.0f);
        }
        if (((Unk47c860World *)WORLD)->panels[lb1_var_0096531c].on != 0) {
            DrawPanel3DObject(coin_scale * g_unk00ecdaf0 + text3d_width * 0.5, 0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                              (nuhspecial_s *)&((Unk47c860World *)WORLD)->panels[lb1_var_0096531c], 0, 1.0f);
        }
    } else {
        CoinTotal_Draw(*packet->total, 0.0f, total_scale * 1.5, 1, title_alpha, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0);
    }
    if (title_alpha < 0.0f) {
        title_alpha = 0.0f;
    } else if (title_alpha > 1.0f) {
        title_alpha = 1.0f;
    }
    FUN_008f0690(TTab[lb1_var_009cd910], title_angle, 0.0f, total_scale * g_unk00ed110c, total_scale,
                 PACK_COLOUR((u32)(title_alpha * 255.0), (u8)g_unk01060ef0, (u8)g_unk00ed1118, (u8)g_unk00ed1114), 0);
}

struct Unk47d990Packet {
    u8 pad00[0x1fd0];
    i32 *total; // 0x1fd0
    u8 pad1fd4[0x90];
    u8 displayed; // 0x2064
    u8 pad2065[0x3];
};

extern i16 lb1_var_009cd7a4;
extern i16 lb1_var_009cd7a8;
extern i32 GOLDBRICKPOINTS;

void FUN_008f08f0(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale, u32 colour, f32 animation, f32 animation_duration);

void FUN_004f16c0(Unk47e300State *stage, Unk47d990Packet *packet, i32 current) {
    if (current == 0 || stage->state <= 0) {
        return;
    }
    f32 brick_scale = 0.0f;
    f32 count_scale = 0.0f;
    f32 title_scale = 0.0f;
    f32 count_alpha = 0.0f;
    f32 title_alpha = 0.0f;
    i32 count_angle = 0;
    i32 title_angle = 0;
    switch (stage->state) {
        case 1:
            brick_scale = 1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5;
            count_angle = 0;
            title_angle = 0;
            title_alpha = 0.0f;
            title_scale = 0.0f;
            count_alpha = 0.0f;
            count_scale = 0.0f;
            break;
        case 2:
            brick_scale = 1.0f;
            title_alpha = 1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5;
            title_angle = g_unk009c61fc;
            count_angle = 0;
            title_scale = title_alpha;
            count_alpha = 0.0f;
            count_scale = 0.0f;
            break;
        case 3:
            brick_scale = 1.0f;
            count_angle = 0;
            title_alpha = 1.0f;
            title_angle = 0;
            title_scale = 1.0f;
            count_alpha = 0.0f;
            count_scale = 0.0f;
            break;
        case 4:
            brick_scale = 1.0f;
            title_alpha = 1.0f;
            title_scale = 1.0f;
            count_alpha = 1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5;
            title_angle = 0;
            count_angle = (u16)-g_unk009c61fc;
            count_scale = count_alpha;
            break;
        case 5:
            brick_scale = 1.0f;
            count_angle = 0;
            title_alpha = 1.0f;
            title_angle = 0;
            title_scale = 1.0f;
            count_alpha = 1.0f;
            count_scale = 1.0f;
            break;
        case 6:
        case 7:
            title_alpha = 1.0f;
            count_angle = 0;
            title_scale = 1.0f;
            title_angle = 0;
            count_alpha = 1.0f;
            count_scale = 1.0f;
            if (stage->time < 0.5f) {
                brick_scale = FUN_004ee450((i32)(stage->time / 0.5f * 32768.0)) * 0.25 + 1.0;
            } else {
                brick_scale = 1.0f;
            }
            break;
        case 8:
            count_alpha = 1.0 - (1.0 - (FUN_004ee450(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) + 1.0) * 0.5);
            title_angle = g_unk009c61fc;
            count_angle = (u16)-g_unk009c61fc;
            title_alpha = count_alpha;
            count_scale = count_alpha;
            title_scale = count_alpha;
            brick_scale = count_alpha;
            break;
    }
    i32 displayed = packet->displayed;
    if (displayed > 1) {
        FUN_008f0690(TTab[lb1_var_009cd7a8], title_angle, 0.0f, title_scale * g_unk00ed110c, title_scale,
                     ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
    } else {
        FUN_008f0690(TTab[lb1_var_009cd7a4], title_angle, 0.0f, title_scale * g_unk00ed110c, title_scale,
                     ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
    }
    u16 rotation = (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0);
    DrawPanel3DObjectNoAlpha(0.0f, 0.0f, 1.0f, brick_scale, brick_scale, brick_scale, (u16)(FUN_004ee450(rotation * 2) * 1820.0), rotation,
                             0, (nuhspecial_s *)(((Unk47c860World *)WORLD)->panels + 181), 2);
    if (stage->state == 6 && stage->time < 1.0f) {
        FUN_008f08f0(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00ed110c * count_scale, count_angle, count_scale, 0xbf00c8ff, stage->time,
                     1.0f);
    } else {
        FUN_008f08f0(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00ed110c * count_scale, count_angle, count_scale,
                     ((u32)(count_alpha * 255.0) << 24) | 0xc8ff, 0.0f, 0.0f);
    }
    if (((u8 *)Game_)[0x7bd6] > 0x3c) {
        static const f32 phase = 1.0f;
        CoinTotal_Draw(*packet->total, (g_unk00c85c38 - g_unk00c85c3c) * title_alpha + g_unk00c85c3c, CoinTotalScale, 1, phase, 0xff, 0xbf,
                       0);
    }
}

struct STATUS_STAGE_s {
    u8 pad00[0xc];
    i32 type; // 0xc
    u8 pad10[0xc];
    u8 shown; // 0x1c
    u8 pad1d[0x3];
    i32 state;    // 0x20
    f32 timer;    // 0x24
    f32 duration; // 0x28
};

struct STATUSPACKET_s {
    u8 pad00[0x20];
    AREADATA *area; // 0x20
    u8 pad24[0x4];
    i32 *score;                      // 0x28
    struct STATUSMISSION_s *mission; // 0x2c
    u8 pad30[0x40];
    f32 elapsed_time; // 0x70
    u8 pad74[0xc];
    u32 original_score; // 0x80
    i32 reward_score;   // 0x84
    u8 pad88[0x2a];
    u8 mission_state;   // 0xb2
    u8 challenge_state; // 0xb3
    u8 padb4[0x8];
    u32 fbc; // 0xbc
    u8 padc0[0x68];
    i16 area_id; // 0x128
    u8 pad12a[0x3a];
    STATUS_STAGE_s *stage; // 0x138
};

struct STATUSMISSION_s {
    u8 pad00[0x10];
    u16 time; // 0x10
};

#define FUN_0073c990(e) ((i32)(e))

struct Unk47ea60Name {
    i16 text;
};

struct Unk_GameObject1144 {
    u8 pad00[0x14];
    Unk47ea60Name *name; // 0x14
    u8 pad18[0x4];
    u8 type; // 0x1c
    u8 pad1d[0x3];
};

struct Unk47ea60Table {
    Unk_GameObject1144 *items;
};

struct SuitRouteList;
extern SuitRouteList *g_itemTable;
extern i16 id_BATMAN;
extern i16 id_ROBIN;

// from saga-pc legogame/gamestatus.cpp
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct gameobject_s;
void GameAudio_PlaySfx(i32, NUVEC *, i32, i32);

typedef struct AREA_SAVE_PICKUP {
    u8 pad00[0x1f7c];

    // size 0xc

    union { // size 0xc

        struct {                    // size 0xc
            u8 unknown_0[5];        // 0x0
            u8 minikit_count;       // 0x5
            u8 red_brick_collected; // 0x6
            u8 unknown_07[5];       // 0x7
        };

        struct {              // size 0xc
            u8 complete;      // 0x0
            u8 area_complete; // 0x1

            union { // size 0x5
                u8 newgame_reserved_02[5];

                struct {                              // size 0x5
                    u8 true_hero_complete[2];         // 0x2
                    u8 minikit_complete;              // 0x4
                    u8 preserved_minikit_count;       // 0x5
                    u8 preserved_red_brick_collected; // 0x6
                };
            }; // 0x2

            u8 challenge_unlocked;    // 0x7
            f32 challenge_trial_time; // 0x8
        };
    }; // 0x0
} AREA_SAVE_PICKUP;

#define MISSION_STATE_NONE 0
struct area_data_s;

typedef struct gamesave_s {
    u8 pad00[0x782c];
    AREA_SAVE_PICKUP area_save[72]; // 0x782c
    u8 pad7b8c[0x2c0];
} GAMESAVE;

extern "C" GAMESAVE Game;
#define CHALLENGE_OFF 0
typedef struct STATUSPACKET_sTcs STATUSPACKET_sTcs;
typedef struct STATUS_STAGE_sTcs STATUS_STAGE_sTcs;
#define PROMPT_STEP_CHOOSE 0
#define PROMPT_STEP_CHOSEN 1

struct STATUSPACKET_sTcs {
    u8 pad00[0x20];
    struct area_data_s *area; // 0x20
    u8 pad24[0xba];

    union { // size 0x2
        u8 player_active[2];

        struct {               // size 0x2
            u8 player0_active; // 0x0a4
            u8 player1_active; // 0x0a5
        };
    }; // 0x0a4

    u8 challenge_state; // 0xe0
    u8 mission_state;   // 0xe1
    u8 pade2[0x8];

    union { // size 0x4
        u32 flags_word;

        struct { // size 0x4

            union { // size 0x1
                u8 result_flags;

                struct {                         // size 0x1
                    u8 : 2;                      // 0x0b0:0
                    u8 true_hero_complete : 1;   // 0x0b0:2
                    u8 next_area_unlocked : 1;   // 0x0b0:3
                    u8 new_minikit_complete : 1; // 0x0b0:4
                    u8 bonus_winner : 1;         // 0x0b0:5
                    u8 free_play : 1;            // 0x0b0:6
                    u8 vehicle_area : 1;         // 0x0b0:7
                };
            }; // 0x0b0

            union { // size 0x1
                u8 mode_flags;

                struct {                     // size 0x1
                    u8 bonus_mode : 1;       // 0x0b1:0
                    u8 super_bonus_mode : 1; // 0x0b1:1
                    u8 super_story_mode : 1; // 0x0b1:2
                    u8 saved_and_exited : 1; // 0x0b1:3
                    u8 continue_story : 1;   // 0x0b1:4
                    u8 : 3;                  // 0x0b1:5
                };
            }; // 0x0b1

            u8 reserved_flags_b2[2]; // 0x0b2
        };
    }; // 0x0b0

    u8 padee[0x6];
    u8 prompt_choice; // 0xf4
    u8 padf5[0x5d];
    i16 next_area; // 0x152
    u8 pad154[0xa];
    struct STATUS_STAGE_sTcs *stage; // 0x15e
    u8 pad162[0x2];
};

#define STATUSPACKET_NEXT_AREA_UNLOCKED 0x8
#define STATUSPACKET_FREE_PLAY 0x40
#define STATUSPACKET_BONUS_MODE 0x100

struct STATUS_STAGE_sTcs {
    u8 pad00[0x14];
    i32 step;          // 0x14
    f32 step_time;     // 0x18
    f32 step_duration; // 0x1c
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x5e0];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x1a4];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x6c4];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0x28c];
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

enum AREA_FLAGS {
    AREAFLAG_VEHICLE_AREA = 0x1,                                            /* vehicle_area */
    AREAFLAG_ENDING_AREA = 0x2,                                             /* ending_area */
    AREAFLAG_BONUS_AREA = 0x4,                                              /* bonus_area */
    AREAFLAG_SINGLE_BUFFER = 0x8,                                           /* single_buffer */
    AREAFLAG_MINIKIT = 0x10,                                                /* minikit */
    AREAFLAG_TEST_AREA = 0x20,                                              /* test_area */
    AREAFLAG_HUB_AREA = 0x40,                                               /* hub_area */
    AREAFLAG_NO_CHARACTER_COLLISION = 0x80,                                 /* nocharactercollision(s), no_character_collision(s) */
    AREAFLAG_SUPER_BONUS = 0x100,                                           /* the bit super_bonus_area adds to AREAFLAG_BONUS_AREA */
    AREAFLAG_SUPER_BONUS_AREA = AREAFLAG_SUPER_BONUS | AREAFLAG_BONUS_AREA, /* super_bonus_area */
    AREAFLAG_NOPICKUPGRAVITY = 0x200,                                       /* nopickupgravity */
    AREAFLAG_OVERRIDE_THINGS_SCENE = 0x400,                                 /* override_things_scene */
    AREAFLAG_NO_GOLD_BRICK = 0x800,                                         /* no_gold_brick */
    AREAFLAG_NO_FREEPLAY = 0x1000,                                          /* no_freeplay */
    AREAFLAG_NO_COMPLETION_POINTS = 0x2000                                  /* no_completion_points */
};

typedef struct area_data_s {
    u8 pad00[0x7a];
    u16 flags; // 0x7a
    u8 pad7c[0x20];
} AREA_DATA;

struct STATUSPACKET_sTcs;
struct STATUS_STAGE_sTcs;
void NextStatusStage(struct StatusPacket64 *);
typedef void (*NextStatusStage_fn)(struct STATUSPACKET_sTcs *);
struct PLAYERPACKET;

typedef struct GAMEPAD {
    u8 pad00[0x8];
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x4];
    u32 left_pressed; // 0x10
    u8 pad14[0x4c];
} GAMEPAD;

extern "C" GAMEPAD GamePadStorage[64];
extern u32 g_unk00ec63d8;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_MENUSELECT;
extern "C" i32 status_prompt;
extern "C" GAMEOBJECT *player;

extern "C" void Prompt_LSW_Update(STATUS_STAGE_sTcs *stage, STATUSPACKET_sTcs *packet, f32 elapsed) {
    i32 selected = 0;
    i32 moved_up = 0;
    i32 moved_down = 0;
    if (stage->step == PROMPT_STEP_CHOOSE) {
        f32 accumulated = (f64)elapsed + (f64)stage->step_time;
        stage->step_time = accumulated;
        if (stage->step_time >= 0.5f) {
            i32 player;
            for (player = 0; player < 2 && selected == 0 && moved_up == 0 && moved_down == 0; ++player) {
                GAMEPAD *pad = &GamePadStorage[player];
                if (packet->player_active[player] != 0) {
                    if ((pad->buttons_pressed & GAMEPAD_MENUSELECT) != 0) {
                        selected = 1;
                    } else if (((packet->flags_word & STATUSPACKET_FREE_PLAY) == 0 &&
                                (packet->flags_word & STATUSPACKET_NEXT_AREA_UNLOCKED) != 0 &&
                                (packet->next_area == -1 || (packet->area->flags & AREAFLAG_ENDING_AREA) != 0 ||
                                 Game.area_save[packet->next_area].complete != 0)) ||
                               (packet->flags_word & STATUSPACKET_BONUS_MODE) != 0 || packet->challenge_state != CHALLENGE_OFF ||
                               packet->mission_state != MISSION_STATE_NONE) {
                        if (status_prompt > 0 &&
                            ((pad->left_pressed & g_unk00ec63d8) != 0 || (pad->buttons_pressed & g_unk00ec63d8) != 0)) {
                            GameAudio_PlaySfx(0x44, NULL, 0, 0);
                            status_prompt--;
                            moved_up = 1;
                        } else if (status_prompt < 1 &&
                                   ((pad->left_pressed & GAMEPAD_DDOWN) != 0 || (pad->buttons_pressed & GAMEPAD_DDOWN) != 0)) {
                            GameAudio_PlaySfx(0x44, NULL, 0, 0);
                            status_prompt++;
                            moved_down = 1;
                        }
                    }
                }
            }
            if (selected != 0) {
                if ((packet->flags_word & STATUSPACKET_NEXT_AREA_UNLOCKED) != 0 && packet->next_area != -1 &&
                    (packet->area->flags & AREAFLAG_ENDING_AREA) == 0 && Game.area_save[packet->next_area].complete == 0) {
                    packet->prompt_choice = 1;
                } else {
                    packet->prompt_choice = (u8)status_prompt;
                }
                GameAudio_PlaySfx(0x30, NULL, 0, 0);
                stage->step_time = 0.0f;
                stage->step = PROMPT_STEP_CHOSEN;
                stage->step_duration = 0.5f;
            }
        }
    } else if (stage->step == PROMPT_STEP_CHOSEN) {
        f32 accumulated = (f64)elapsed + (f64)stage->step_time;
        stage->step_time = accumulated;
        if (stage->step_time > stage->step_duration) {
            ((NextStatusStage_fn)NextStatusStage)(packet);
        }
    }
}

void FUN_004f2340(STATUS_STAGE_s *stage, i32 unused, i32 draw) {
    f32 x;
    f32 y;
    f32 alpha;
    f32 radius;
    f64 turn;
    i32 i;

    if (!draw) {
        return;
    }
    switch (stage->state) {
        case -1:
        case 0:
            return;
        case 1:
            for (i = 0; i <= g_unk009c6210; i++) {
                i32 found = (1 << i) & g_unk009c61f8;
                i32 id;
                if (found) {
                    if (((Unk47ea60Table *)g_itemTable)->items[i].type == 0x62) {
                        id = id_BATMAN;
                    } else {
                        id = id_ROBIN;
                    }
                } else {
                    id = -1;
                }
                if (i == g_unk009c6210) {
                    alpha = stage->timer / stage->duration;
                    radius = (1.0 - (FUN_004ee450(0x4000 - (i32)((f32)(stage->timer / stage->duration) * -32768.0)) + 1.0) * 0.5) *
                             g_unk00e04e78;
                    turn = i / 10.0;
                    x = FUN_004ee450((i32)(turn * 65536.0)) * radius;
                    y = FUN_004ee450(0x4000 - (i32)(turn * -65536.0)) * radius;
                    ((FUN_00810df0_fn)FUN_00810df0)(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0, x, y, 0.0f, alpha * 0.2f,
                                                    0x9c, alpha, alpha, 1, 0);
                } else {
                    turn = i / 10.0;
                    x = FUN_004ee450((i32)(turn * 65536.0)) * g_unk00e04e78;
                    y = FUN_004ee450(0x4000 - (i32)(turn * -65536.0)) * g_unk00e04e78;
                    ((FUN_00810df0_fn)FUN_00810df0)(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0, x, y, 0.0f, 0.2f, 0x9c,
                                                    1.0f, 1.0f, 1, 0);
                }
            }
            break;
        case 2: {
            radius = g_unk00e04e78;
            for (i = 0; i < 10; i++) {
                i32 found = (1 << i) & g_unk009c61f8;
                i32 id;
                if (found) {
                    if (((Unk47ea60Table *)g_itemTable)->items[i].type == 0x62) {
                        id = id_BATMAN;
                    } else {
                        id = id_ROBIN;
                    }
                } else {
                    id = -1;
                }
                turn = i / 10.0;
                x = FUN_004ee450((i32)(turn * 65536.0)) * radius;
                y = FUN_004ee450(0x4000 - (i32)(turn * -65536.0)) * radius;
                if (i != g_unk009c6210 || stage->timer < 2.5f) {
                    ((FUN_00810df0_fn)FUN_00810df0)(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0, x, y, 0.0f, 0.2f, 0x9c,
                                                    1.0f, 1.0f, 1, 0);
                }
            }
            i32 id;
            Unk_GameObject1144 *item = &((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210];
            if (((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210].type == 0x62) {
                id = id_BATMAN;
            } else {
                id = id_ROBIN;
            }
            if (stage->timer < 1.0f) {
                f32 scale;
                scale = alpha = stage->timer;
                alpha = NuCosApprox((i32)(alpha * 16384.0 + 32768.0)) + 1.0;
                ((FUN_00810df0_fn)FUN_00810df0)(id, item, 0.0f, 0.0f, 0.0f, scale * 0.2f, 0x9c, alpha, alpha, 1, 0);
                SmartTextEx(TTab[((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210].name->text], 0.0f, -0.25f, kPanelZ, 0.5f, 0.5f, 0.5f,
                            0, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0, 1.7f, 1, 0, 0, (u16)(alpha * 128.0));
            } else if (stage->timer < 2.0f) {
                ((FUN_00810df0_fn)FUN_00810df0)(id, item, 0.0f, 0.0f, 0.0f, 0.2f, 0x9c, 1.0f, 1.0f, 1, 0);
                SmartTextEx(TTab[((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210].name->text], 0.0f, -0.25f, kPanelZ, 0.5f, 0.5f, 0.5f,
                            0, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0, 1.7f, 1, 0, 0, 0x80);
            } else if (stage->timer < 2.5f) {
                f32 time = stage->timer - 2.0;
                f32 slide = time * 2.0;
                radius = (NuCosApprox((i32)(slide * 16384.0 + 32768.0)) + 1.0) * g_unk00e04e78;
                ((FUN_00810df0_fn)FUN_00810df0)(id, item, FUN_004ee450((i32)((g_unk009c6210 / 10.0) * 65536.0)) * radius,
                                                FUN_004ee450(0x4000 - (i32)((g_unk009c6210 / 10.0) * -65536.0)) * radius, 0.0f, 0.2f, 0x9c,
                                                1.0f, 1.0f, 1, 0);
                time = time / 0.375;
                if (time < 0.0f) {
                    time = 0.0f;
                } else if (time > 1.0f) {
                    time = 1.0f;
                }
                time = NuCosApprox((i32)((1.0f - time) * 16384.0 + 32768.0)) + 1.0;
                SmartTextEx(TTab[((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210].name->text], 0.0f, -0.25f, kPanelZ, 0.5f, 0.5f, 0.5f,
                            0, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0, 1.7f, 1, 0, 0, (u16)(time * 128.0));
                if (!g_unk00f098a4) {
                    PlaySfx("Char_Icon_Slide", 0);
                    g_unk00f098a4 = 1;
                }
            } else {
                x = FUN_004ee450((i32)((g_unk009c6210 / 10.0) * 65536.0)) * g_unk00e04e78;
                y = FUN_004ee450(0x4000 - (i32)((g_unk009c6210 / 10.0) * -65536.0)) * g_unk00e04e78;
                f32 scale = stage->timer - 2.5;
                scale *= 2.0f;
                scale = 1.0 - NuCosApprox((i32)(scale * 16384.0 + 49152.0));
                scale = scale * 0.1f + 0.2f;
                if (!g_unk009c6214) {
                    PlaySfx("Char_Icon_App", 0);
                    g_unk009c6214 = 1;
                }
                ((FUN_00810df0_fn)FUN_00810df0)(id, &((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210], x, y, 0.0f, scale, 0x9c, 1.0f,
                                                1.0f, 1, 0);
            }
            break;
        }
        case 3:
            for (i = 0; i < 10; i++) {
                i32 found = (1 << i) & g_unk009c61f8;
                i32 id;
                if (found) {
                    if (((Unk47ea60Table *)g_itemTable)->items[i].type == 0x62) {
                        id = id_BATMAN;
                    } else {
                        id = id_ROBIN;
                    }
                } else {
                    id = -1;
                }
                alpha = 1.0f - stage->timer / stage->duration;
                turn = i / 10.0;
                x = FUN_004ee450((i32)(turn * 65536.0)) * g_unk00e04e78;
                y = FUN_004ee450(0x4000 - (i32)(turn * -65536.0)) * g_unk00e04e78;
                ((FUN_00810df0_fn)FUN_00810df0)(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0, x, y, 0.0f, 0.2f, 0x9c, alpha,
                                                alpha, 1, 0);
            }
            break;
    }
}

extern i16 lb1_var_00ad1260[];
COLLECTION_s *VehicleArea_GetCollection(AREADATA *area);

void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale, APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected);

i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y);
i32 Text_SelectFont(TextFontView *t);
void FUN_00791410(TextResetView *view);
extern COLLECTION_s g_unk00f07fb0;
extern f32 g_unk00ecdb98;
extern f32 MissionPlayerIconSize;
struct OPTIONSSAVE_s;
extern "C" OPTIONSSAVE_s *Game_OptionsSave;

void FUN_004f2f10(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw) {
    COLLECTION_s *collection = (packet->fbc & 0x80) ? VehicleArea_GetCollection(packet->area) : &g_unk00f07fb0;
    if (!draw) {
        return;
    }
    switch (stage->state) {
        case -1:
            break;
        case 0: {
            f32 start = -((1.0f - NuFabs(g_unk00ecdb98)) + 1.0f);
            f32 pos = (g_unk00ecdb98 - start) * FUN_004ee450(FUN_0073c990(FUN_004ee400(stage->timer, stage->duration) * 16384.0)) + start;
            Collection_Draw((Unk00640b80Collection *)collection, 0.0f, pos, collection->unknown_10, 0, 1.0f, 0);
            break;
        }
        case 100:
        case 101: {
            f32 fade;
            if (stage->state <= 100) {
                fade = 1.0f;
            } else {
                fade = 1.0f - FUN_004ee400(stage->timer, stage->duration);
            }
            Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00ecdb98, collection->unknown_10, 0, fade, 0);
            break;
        }
        default: {
            i32 id = lb1_var_00ad1260[stage->state - 1];
            if (id == -1) {
                break;
            }
            Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00ecdb98, collection->unknown_10, 0, 1.0f, 0);
            f32 x = 0.0f;
            f32 y = 0.5f;
            f32 size = 0.4f;
            f32 alpha;
            f32 fade;
            f32 px;
            f32 py;
            f32 t;
            if (stage->timer < 0.5f) {
                if (stage->timer > 0.25f && g_unk009c6214 == 0) {
                    PlaySfx("Char_Icon_App", 0);
                    g_unk009c6214 = 1;
                }
                px = 0.0f;
                t = stage->timer * 2.0f;
                alpha = t;
                fade = FUN_004ee450(FUN_0073c990(t * 16384.0));
            } else if (stage->timer < 2.0f) {
                fade = 1.0f;
                alpha = 1.0f;
                g_unk009c6214 = 0;
                g_unk00f098a4 = 0;
            } else {
                t = (f32)(stage->timer - 2.0);
                alpha = 1.0f;
                fade = 1.0f - FUN_004ee450(FUN_0073c990(t * 16384.0));
                if (g_unk00f098a4 == 0) {
                    PlaySfx("Char_Icon_Slide", 0);
                    g_unk00f098a4 = 1;
                }
                t = (f32)(1.0 - (FUN_004ee450(0x4000 - FUN_0073c990(t * -32768.0)) + 1.0f) * 0.5);
                if (InCollectList_Index(id, (CollectEntry_s *)collection->list, collection->count_y) != -1) {
                    Collection_GetPos(collection, id, &px, &py);
                    f32 target = collection->unknown_10 * MissionPlayerIconSize;
                    if ((u8 *)Game_OptionsSave != 0 && ((u8 *)Game_OptionsSave)[0xc] != 0) {
                        target = (f32)(target * 0.875);
                    }
                    x = x + (px - x) * t;
                    y = y + (py - y) * t;
                    size = size + (target - size) * t;
                }
            }
            ((FUN_00810df0_fn)FUN_00810df0)(id, 0, x, y, 0.0f, size, 0x9c, alpha, alpha, 1, 0);
            Text_SelectFont((TextFontView *)WORLD);
            SmartTextEx(TTab[((Unk4a6580Cdata *)CDataList)[id].f0], 0.0f, 0.06f, 1.0f, 0.5f, 0.5f, 0.5f, 0, g_unk00ed1114, g_unk00ed1118,
                        g_unk01060ef0, 1.7f, 1, 0, 0, FUN_0073c990(fade * 128.0));
            FUN_00791410((TextResetView *)WORLD);
            break;
        }
    }
}

extern i16 lb1_var_009cd74c;
extern i16 lb1_var_009cd750;
extern i16 lb1_var_009cda78;
extern i16 lb1_var_009cda7c;
extern i16 lb1_var_009cd898;
extern i16 lb1_var_009cd6f4;
extern i16 lb1_var_009cd70c;
extern AREADATA *ADataList;

void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions, f32 icon_phase, i32 red, i32 green, i32 blue);

extern "C" void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

#define STATUS_RGBA(r, g, b, a) (((((((b) & 0xff) | ((a) << 8)) << 8) | ((g) & 0xff)) << 8) | ((r) & 0xff))

void FUN_004f34c0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    char text[256];
    if (current == 0) {
        return;
    }
    if (stage->state > 0) {
        f32 alpha1;
        f32 scale1;
        f32 alpha2;
        f32 scale2;
        u16 angle1;
        u16 angle2;
        if (stage->timer < 0.5f) {
            scale1 = alpha1 = stage->timer / 0.5f;
            angle1 = g_unk009c61fc;
            angle2 = 0;
            alpha2 = 0.0f;
            scale2 = 0.0f;
        } else if (stage->timer < 1.0f) {
            angle1 = 0;
            angle2 = 0;
            alpha1 = 1.0f;
            scale1 = 1.0f;
            alpha2 = 0.0f;
            scale2 = 0.0f;
        } else if (stage->timer < 1.5f) {
            alpha1 = 1.0f;
            angle1 = 0;
            scale1 = 1.0f;
            angle2 = (u16)-g_unk009c61fc;
            scale2 = alpha2 = (stage->timer - 1.0) / 0.5f;
        } else if (stage->timer > stage->duration - 0.5) {
            alpha2 = stage->duration - stage->timer;
            angle1 = g_unk009c61fc;
            angle2 = (u16)-g_unk009c61fc;
            alpha2 = alpha2 / 0.5f;
            scale2 = alpha2;
            alpha1 = alpha2;
            scale1 = alpha2;
        } else {
            angle2 = 0;
            angle1 = 0;
            alpha2 = 1.0f;
            scale2 = 1.0f;
            alpha1 = 1.0f;
            scale1 = 1.0f;
        }
        if (alpha1 > 0.0f) {
            i32 a1 = alpha1 * 255.0;
            i32 a2 = alpha2 * 255.0;
            if (stage->type == 0xd) {
                FUN_008f0690(TTab[lb1_var_009cd74c], angle1, 0.0f, scale1 * g_unk00ed110c, scale1,
                             STATUS_RGBA(g_unk00ed1114, g_unk00ed1118, g_unk01060ef0, a1), 0);
                FUN_008f0690(TTab[lb1_var_009cd750], angle2, 0.0f, -g_unk00ed110c * scale2, scale2,
                             STATUS_RGBA(g_unk00ed1114, g_unk00ed1118, g_unk01060ef0, a2), 0);
            } else if (stage->type == 8) {
                FUN_008f0690(TTab[lb1_var_009cda78], angle1, 0.0f, scale1 * g_unk00ed110c, scale1,
                             STATUS_RGBA(g_unk00ed1114, g_unk00ed1118, g_unk01060ef0, a1), 0);
                FUN_008f0690(TTab[lb1_var_009cda7c], angle2, 0.0f, -g_unk00ed110c * scale2, scale2,
                             STATUS_RGBA(g_unk00ed1114, g_unk00ed1118, g_unk01060ef0, a2), 0);
            } else if (stage->type == 0x17) {
                i32 red;
                i32 green;
                i32 blue;
                if (packet->mission_state == 2) {
                    red = green = blue = 0xff;
                } else {
                    red = g_unk00ed1114;
                    green = g_unk00ed1118;
                    blue = g_unk01060ef0;
                }
                FUN_008f0690(TTab[lb1_var_009cd898], angle2, 0.0f, scale2 * g_unk00ed110c, scale2, STATUS_RGBA(red, green, blue, a2), 0);
            } else if (stage->type == 0x1a) {
                i32 red;
                i32 green;
                i32 blue;
                i32 id;
                if (packet->challenge_state == 2) {
                    id = lb1_var_009cd6f4;
                    red = green = blue = 0xff;
                } else {
                    red = g_unk00ed1114;
                    green = g_unk00ed1118;
                    blue = g_unk01060ef0;
                    id = lb1_var_009cd70c;
                }
                FUN_008f0690(TTab[id], angle2, 0.0f, 0.0f, g_unk00e04d8c, STATUS_RGBA(red, green, blue, a2), 0);
            }
        }
    }
    if (stage->type == 0x17 || stage->type == 0x1a) {
        if ((stage->type == 0x1a && packet->challenge_state == 2) || (stage->type == 0x17 && packet->mission_state == 2)) {
            f32 progress;
            f32 slide;
            f32 coin_slide;
            u32 score;
            f32 time;
            if (stage->timer < 0.75f) {
                slide = stage->timer / 0.7f;
                progress = 0.0f;
            } else {
                time = stage->duration - 0.75;
                if (stage->timer < time) {
                    slide = 1.0f;
                    progress = (stage->timer - 0.75f) / (time - 0.75f);
                } else {
                    slide = 1.0f - (stage->timer - time) / 0.75f;
                    progress = 1.0f;
                }
            }
            coin_slide = slide;
            if (stage->timer >= 0.75f) {
                coin_slide = 1.0f;
            }
            score = packet->original_score;
            IncreaseScore(&score, (i64)((u32)(packet->reward_score - packet->original_score) * progress), 0);
            CoinTotal_Draw(score, (g_unk00c85c38 - g_unk00c85c3c) * FUN_004ee450((i32)(coin_slide * 16384.0)) + g_unk00c85c3c,
                           CoinTotalScale, 1, 1.0f, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0);
            if (stage->type == 0x1a) {
                time = packet->mission->time - packet->elapsed_time;
                if (time < 0.0f) {
                    time = 0.0f;
                }
                Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
                Text3D(text, 0.0f, -((g_unk00c85c38 - g_unk00c85c3c) * FUN_004ee450((i32)(slide * 16384.0)) + g_unk00c85c3c), kPanelZ, 0.6f,
                       0.6f, 0.6f, 0, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0);
            }
            if (stage->type == 0x17) {
                time = ADataList[packet->area_id].challenge_trial_time - packet->elapsed_time;
                if (time < 0.0f) {
                    time = 0.0f;
                }
                Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
                Text3D(text, 0.0f, -((g_unk00c85c38 - g_unk00c85c3c) * FUN_004ee450((i32)(slide * 16384.0)) + g_unk00c85c3c), kPanelZ, 0.6f,
                       0.6f, 0.6f, 0, g_unk00ed1114, g_unk00ed1118, g_unk01060ef0);
            }
        }
    }
}

void FUN_008efe30(StatusPacket64 *packet, f32 position, i32 alpha);

void FUN_004f3e60(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    if (current != 0) {
        if (stage->state > 0) {
            f32 time = 0.0f;
            if (stage->timer < 0.5f) {
                alpha = (f64)stage->timer + (f64)stage->timer;
            } else {
                alpha = 1.0f;
                if (stage->timer < 3.0f) {
                    time = 0.0f;
                } else {
                    time = (f64)stage->timer - 3.0;
                }
            }
            {
                i32 opacity = (i32)((f64)alpha * 128.0);
                i32 angle = (i32)((f64)time * -32768.0);
                f32 position = 1.0 - ((f64)FUN_004ee450(0x4000 - angle) + 1.0) * 0.5;
                FUN_008efe30((StatusPacket64 *)packet, position, opacity);
            }
        }
    } else if (stage->shown != 0) {
        alpha = (packet->stage->type == 12 || packet->stage->type == 11 || packet->stage->type == 10)
                    ? 0.0f
                    : ((packet->stage == 0) ? 0.0f : 1.0f);
        i32 opacity = (i32)((f64)alpha * 128.0);
        FUN_008efe30((StatusPacket64 *)packet, 1.0f, opacity);
    }
}

struct Unk478900Obj;
void FUN_00478900(Unk478900Obj *obj);
