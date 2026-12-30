// from lb1 batman/unk_004782f0.cpp

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../gameapi/statuspacket_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <string.h>
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;

struct Unk4785a0Special {
    i32 a;
    i32 b;
    i32 c;
};

struct Unk4785a0Ent {
    void *draw;                // 0x00
    void *update;              // 0x04
    void *reset;               // 0x08
    i32 id;                    // 0x0c
    i32 f10;                   // 0x10
    char *name;                // 0x14
    Unk4785a0Special *special; // 0x18
    u8 pad1c[0x2c - 0x1c];
};

struct Unk47e300State;
struct Unk47be50Packet;
struct StatusPacket64;
struct STATUS_STAGE_s;
struct STATUSPACKET_s;
struct Unk47c860Player;
struct Unk0047a600Stage;
struct Unk0047c3c0Obj;
struct Unk47e300Player;
struct Unk47d990Packet;
struct Unk47d2a0Packet;
struct Unk47e030Packet;
struct Unk4818e0State;
struct Unk4818e0Player;
void FUN_0047be50(Unk47e300State *stage, Unk47be50Packet *packet, i32 current);

void FUN_004ec340(Unk47e300State *stage, void *packet, f32 elapsed);

void FUN_0047bad0(i32 unused, StatusPacket64 *packet);

void FUN_0047ea60(STATUS_STAGE_s *stage, i32 unused, i32 draw);

void FUN_004ecd70(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);

void FUN_0047e790(i32 unused, i32 a);

void FUN_0047f9b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);

void FUN_004ed0a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt);

void FUN_004ed030(STATUS_STAGE_s *stage, STATUSPACKET_s *packet);

void FUN_0047c860(Unk47e300State *stage, Unk47c860Player *packet, i32 current);

void FUN_0047c410(Unk0047a600Stage *stage, StatusPacket64 *packet, f32 dt);

void FUN_0047c3c0(i32 unused, Unk0047c3c0Obj *obj);

void TrueHero_Draw(Unk47e300State *stage, void *pkt, i32 current);

void TrueHero_Update(Unk47e300State *stage, void *pkt, f32 dt);

void FUN_00478f30(i32 unused, StatusPacket64 *packet);

void FUN_0047ae20(Unk47e300State *ctx, Unk47e300Player *player, f32 x);

void MiniKit_Update(Unk47e300State *stage, void *pkt, f32 dt);

void FUN_004eba10(Unk0047a600Stage *stage, StatusPacket64 *packet);

void FUN_0047b790(Unk47e300State *stage, void *packet, i32 current);

void FUN_004ec200(Unk47e300State *stage, void *packet, f32 elapsed);

void FUN_004ec1e0(i32 unused, StatusPacket64 *packet);

void FUN_0047d990(Unk47e300State *stage, Unk47d990Packet *packet, i32 current);

void FUN_0047d2a0(Unk47e300State *stage, Unk47d2a0Packet *packet, f32 elapsed);

void FUN_004ec720(i32 unused, StatusPacket64 *packet);

void FUN_00480420(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);

void FUN_004ed350(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);

void FUN_0047ff80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet);

void FUN_004ed990(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);

void FUN_004ed840(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);

void Unk_00480db0(void *stage, STATUSPACKET_s *packet);

void BonusWin_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);

void BonusWin_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);

void Unk_004812f0(void);

void FUN_004811a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);

void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt);

void Unk_00481060(void);

void FUN_0047e300(Unk47e300State *ctx, Unk47e300Player *player, i32 active);

void FUN_0047e030(Unk47e300State *ctx, Unk47e030Packet *packet, f32 elapsed);

void FUN_004ee110(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);

void FUN_004ee190(Unk4818e0State *s, Unk4818e0Player *p, f32 dt);

struct FadeSystemIndy {
    void FUN_009baa90(f32 fade);
};

extern FadeSystemIndy *g_unk0105b7ec;

void FUN_004ee320(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);

extern Unk4785a0Ent g_unk00e04998[23];
static f32 g_unk00c85c50 = 0.5f;
extern f32 g_unk0093d774;
extern f32 g_unk0093d778;
extern f32 g_unk009c61ec;
extern f32 g_unk009c61f0;
struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

i32 NuSpecialExistsFn(nuhspecial_s *sp);

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

extern "C" void NuSpecialGetBounds(Unk4785a0Special *special, f32 *min, f32 *max);

void FUN_004eadc0(char *obj) {
    i32 count = 0;
    if (obj != 0) {
        if (*(Unk4785a0Special **)(obj + 0x3ec0) == 0) {
            u32 p = (*(u32 *)(obj + 0x104) + 3) & ~3u;
            *(u32 *)(obj + 0x104) = p;
            if (p + 0x6c <= *(u32 *)(obj + 0x108)) {
                *(u32 *)(obj + 0x3ec0) = p;
                *(u32 *)(obj + 0x104) = p + 0x6c;
            }
        }
        Unk4785a0Special found;
        Unk4785a0Special *specials = *(Unk4785a0Special **)(obj + 0x3ec0);
        for (i32 k = 0; g_unk00e04998[k].id != -1; k++) {
            memset(&found, 0, sizeof found);
            if (NuSpecialFind((nugscn_s *)(*(void **)(obj + 0x184)), (nuhspecial_s *)&found, g_unk00e04998[k].name, 0)) {
                i32 j = 0;
                do {
                    if (NuSpecialExistsFn((nuhspecial_s *)&specials[j])) {
                        if (NuSpecialCompare((nuhspecial_s *)&specials[j], (nuhspecial_s *)&found) != 0) {
                            g_unk00e04998[k].special = &specials[j];
                            break;
                        }
                    } else {
                        count++;
                        specials[j] = found;
                        g_unk00e04998[k].special = &specials[j];
                        break;
                    }
                    j++;
                } while (j <= count);
                nuvec_s mx;
                nuvec_s mn;
                NuSpecialGetBounds(specials, &mn.x, &mx.x);
                g_unk0093d774 = mx.x - mn.x;
                g_unk0093d778 = mx.z - mn.z;
                g_unk009c61ec = -g_unk0093d774;
                g_unk009c61f0 = -g_unk0093d778;
            }
        }
    }
}

struct Unk478770Info {
    i32 pad0[3];
    i32 kind; // 0xc
};

struct Unk478770Obj {
    u8 pad00[0x164 - 0x0];
    Unk478770Info *info; // 0x138
};

f32 FUN_004eaf90(Unk478770Obj *obj) {
    Unk478770Info *p = obj->info;
    if (p->kind != 0xc && p->kind != 0xb && p->kind != 0xa && obj->info != 0) {
        return 1.0f;
    }
    return 0.0f;
}

struct Unk47c410Kind {
    u8 pad0[0xc];
    i32 type;
};

struct StatusPacket64 {
    u8 pad00[0x20 - 0x0];
    u8 *area;
    u8 pad24[0x28 - 0x24];
    u32 *score;
    u8 pad2c[0x90 - 0x2c];
    u32 remaining[2];
    // 0x90
    u32 collected[2];
    u8 pada0[0xb2 - 0xa0];
    u8 challenge;
    // 0xb2
    u8 mission;
    u8 padb4[0xe8 - 0xb4];
    u32 flags;
    u8 padec[0xed - 0xec];
    u8 count_c1;
    u8 padee[0x164 - 0xee];
    Unk47c410Kind *kind; // 0x138
};

void NextStatusStage(StatusPacket64 *packet);

void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);

int AllMiniKitsDone(char *p, u32 mask);

struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;

struct Unk47e300Char {
    u32 pad0[0x21];
    u8 index; // 0x84
};

struct Unk47e300Player {
    u32 pad0[8];
    Unk47e300Char *chr; // 0x20
    u32 pad24;
    u32 *total; // 0x28
    u32 pad2c[(0xa0 - 0x2c) / 4];
    i32 fa0; // 0xa0
    u32 pada4[(0xb0 - 0xa4) / 4];
    u8 prompt0; // 0xb0
    u8 prompt1; // 0xb1
};

struct Unk47e300State {
    u32 pad0[8];
    i32 state;    // 0x20
    f32 time;     // 0x24
    f32 duration; // 0x28
};

extern f32 g_unk01060c14;
extern i32 g_unk01060c30;
extern i32 g_unk00ad1a08;
extern i32 g_unk00966b58;
extern i32 g_unk00966b5c;
extern f32 STATSPOSY;
extern f32 g_unk00ed1104;
extern f32 g_unk00966b50;
extern f32 CoinTotalScale;
static u16 g_unk009c61fc;

extern char **TTab;

struct Unk478f40Type {
    u32 pad0[3];
    i32 type; // 0xc
};

extern f32 g_unk01060c04;
static f32 g_unk0093d790 = 5.0f;

extern i32 g_unk00ad15ac;
extern f32 g_unk00ed1108;
struct Unk0047c3c0Obj;
void NextStatusStage(StatusPacket64 *obj);

char *SetDrawGoldBrick(struct STATUSPACKET_s *packet, i32 unused);

void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

void PlaySfx(char *name, nuvec_s *pos);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type);

void FUN_00478f30(i32 unused, StatusPacket64 *packet);

#define KIND(r) ((*(Unk478f40Type **)((r) + 0x138))->type)

// from lb1 batman/unk_004782f0.cpp
#include <xmmintrin.h>

extern i32 g_unk00ecdaf8[];
extern i32 g_unk00ecdafc;
extern f32 g_unk009c61ec;
extern f32 g_unk009c61f0;
extern f32 g_unk00f09884;
extern f32 g_unk0093d774;
extern f32 g_unk0093d778;

extern const f32 g_unk00c85c98;

i32 FUN_004787b0(void) {
    g_unk009c61ec = -g_unk0093d774;
    g_unk00ecdaf8[0] = g_unk00ecdafc = 0xb9;
    g_unk009c61f0 = -g_unk0093d778;
    g_unk00f09884 = g_unk00c85c98;
    return 0;
}

i32 FUN_004787b0(void);

void TrueHero_Update(Unk47e300State *stage, void *pkt, f32 dt) {
    u8 *raw = (u8 *)pkt;
    f32 now;
    f32 *percent = (f32 *)(raw + 0x64);
    if (g_unk01060c04 > 0.0f) {
        g_unk01060c04 -= dt;
    } else {
        g_unk01060c04 = 0.0f;
    }
    switch (stage->state) {
        case -2:
            return;
        case 0:
            stage->state = 1;
            stage->time = 0.0f;
            g_unk009c61fc = 0;
            stage->duration = 0.5f;
            *percent = 0.0f;
            break;
        case 1:
            stage->time += dt;
            g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 2;
                stage->duration = 0.5f;
            }
            break;
        case 2:
            stage->time += dt;
            g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->time = 0.0f;
                stage->state = 3;
                stage->duration = 0.5f;
                *(f32 *)(raw + 0x64) = 0.0f;
                g_unk0093d790 = 5.0f;
                if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
                    GameAudio_PlaySfx(0x45, 0, 0, 0);
                } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
                    GameAudio_PlaySfx(0x45, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x3e, 0, 0, 0);
                }
            }
            break;
        case 3:
            g_unk009c61fc = 0;
            stage->time += dt;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 4;
                stage->duration = 0.5f;
            }
            break;
        case 4:
            stage->time += dt;
            g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->time = 0.0f;
                stage->state = 3;
                stage->duration = 3.0f;
                if (KIND(raw) == 0x1a && raw[0xb2] == 3) {
                    GameAudio_PlaySfx(0x45, 0, 0, 0);
                } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
                    GameAudio_PlaySfx(0x45, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x3e, 0, 0, 0);
                }
            }
            break;
        case 5:
            SetDrawGoldBrick((struct STATUSPACKET_s *)pkt, 3);
            if ((*(u32 *)(raw + 0xbc) & 4) == 0) {
                now = *(f32 *)(raw + 0x5c) * 100.0 / *(f32 *)(raw + 0x60);
                if (now > 99.0f) {
                    now = 99.0f;
                }
            } else {
                now = 100.0f;
            }
            stage->time = stage->time + dt;
            *percent = 100.0 / stage->duration * dt + *percent;
            if (now < *percent) {
                *percent = now;
            } else if (*percent >= g_unk0093d790) {
                PlaySfx("Status_GoldBarDec", 0);
                g_unk0093d790 += 10.0;
            }
            if (stage->time > stage->duration) {
                stage->time = 0.0f;
                stage->duration = 1.0f;
                if (KIND(raw) == 2) {
                    stage->state = 7;
                    PlaySfx("TrueJedi_NOT", 0);
                } else {
                    stage->state = 6;
                    GameAudio_PlaySfx(0x3f, 0, 0, 0);
                }
            }
            break;
        case 6:
            if (stage->time == 0.0f) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
        case 7:
            g_unk009c61fc = 0;
            stage->time += dt;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 20;
                stage->duration = 1.0f;
            }
            break;
        case 20:
            stage->time += dt;
            g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                if (KIND(raw) == 2) {
                    NextStatusStage((StatusPacket64 *)pkt);
                    return;
                }
                stage->time = 0.0f;
                stage->state = 9;
                stage->duration = 0.0f;
                g_unk00ad15ac = raw[0xc2];
                g_unk009c61fc = 0;
            }
            break;
        case 9:
            stage->time += dt;
            if (stage->time >= 0.0f && stage->time < 1.0f && stage->duration == 1.0f) {
                g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
                g_unk01060c14 = 1.0f;
            } else if (stage->duration == 2.0f) {
                g_unk009c61fc = 0;
                if (stage->duration < stage->time) {
                    char text[20];
                    i32 n = raw[0xc2] + *(i32 *)(raw + 0xa4);
                    g_unk01060c04 = 0.5f;
                    g_unk00ad15ac = n;
                    g_unk01060c14 = 0.0f;
                    NuSPrintf(text, "%i/%i", n, raw[0xc4]);
                    AddFancyMessage(text, 0.0f, g_unk00966b50, g_unk00966b50, 0.5f, 0, 0);
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    GameAudio_PlaySfx(0x39, 0, 0, 0);
                } else if (stage->time > stage->duration - g_unk00ed1104 - g_unk00ed1108 &&
                           stage->time <= stage->duration - g_unk00ed1104) {
                    g_unk01060c14 = (stage->duration - stage->time - g_unk00ed1104) / g_unk00ed1108;
                }
            } else if (stage->duration == 3.0f) {
                g_unk009c61fc = 0;
            } else if (stage->duration == 4.0f) {
                NextStatusStage((StatusPacket64 *)pkt);
            }
            if (stage->time >= stage->duration) {
                if (stage->duration == 1.0f) {
                    if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
                        GameAudio_PlaySfx(0x45, 0, 0, 0);
                    } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
                        GameAudio_PlaySfx(0x45, 0, 0, 0);
                    } else {
                        GameAudio_PlaySfx(0x3e, 0, 0, 0);
                    }
                }
                stage->duration = stage->duration + 1.0;
                if (stage->duration == 1.0f) {
                    stage->time = 0.0f;
                }
                g_unk009c61fc = 0;
            }
            break;
    }
}

void TrueHero_Draw(Unk47e300State *stage, void *pkt, i32 current);

struct Unk0047a600Stage {
    u8 pad0[0x20];
    i32 step; // 0x20
    f32 f24;
    f32 f28;
};

void FUN_004eba10(Unk0047a600Stage *stage, StatusPacket64 *packet) {
    g_unk01060c30 = packet->count_c1;
    if (packet->flags & 0x10) {
        if ((stage->step != 5 || !(stage->f24 >= stage->f28)) && stage->step != -1) {
            i32 done = AllMiniKitsDone((char *)Game_AreaSave, *(u32 *)(packet->area + 0xc0) & 0xc000);
            unsigned __int64 amount;
            if (done) {
                amount = 1000000;
            } else {
                amount = 50000;
            }
            IncreaseScore(packet->score, amount, 0);
            stage->f24 = stage->f28;
            stage->step = 5;
            NextStatusStage(packet);
        }
    } else {
        NextStatusStage(packet);
    }
}

void MiniKit_Update(Unk47e300State *stage, void *pkt, f32 dt);

void FUN_0047ae20(Unk47e300State *ctx, Unk47e300Player *player, f32 x);

i32 AddToCollection(i32 id, i32 unk, i32 unk2);

void FUN_004ec1e0(i32 unused, StatusPacket64 *packet) {
    AddToCollection(-1, -1, 0);
    NextStatusStage(packet);
}

void FUN_004ec200(Unk47e300State *stage, void *packet, f32 elapsed) {
    switch (stage->state) {
        case 0:
            stage->state = 1;
            stage->time = 0.0f;
            stage->duration = 6.5f;
            break;
        case 1: {
            f32 previous = stage->time;
            stage->time = stage->time + elapsed;
            if (stage->time >= stage->duration) {
                NextStatusStage((StatusPacket64 *)packet);
            } else if (previous < g_unk00c85c50 && stage->time >= g_unk00c85c50) {
                GameAudio_PlaySfx(0x40, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            } else if (previous < 4.0f && stage->time >= 4.0f) {
                PlaySfx("Char_Icon_App", 0);
            }
            break;
        }
    }
}

#include "../nu2api/nu3d/nuhspecial.h"
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

void FUN_0047b790(Unk47e300State *stage, void *packet, i32 current);

void FUN_0047bad0(i32 unused, StatusPacket64 *packet);

void FUN_004ec340(Unk47e300State *stage, void *packet, f32 elapsed) {
    if (stage->state >= 0) {
        stage->time = elapsed + stage->time;
    }
    switch (stage->state) {
        case 0:
            g_unk009c61fc = 0;
            stage->time = 0.0f;
            stage->state = 1;
            stage->duration = g_unk00c85c50;
            break;
        case 1:
            g_unk009c61fc = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 2;
                stage->duration = g_unk00c85c50;
            }
            break;
        case 2:
            g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                GameAudio_PlaySfx(0x41, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->time = 0.0f;
                stage->duration = g_unk00c85c50;
                stage->state = 3;
            }
            break;
        case 3:
            g_unk009c61fc = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 4;
                stage->duration = g_unk00c85c50;
            }
            break;
        case 4:
            g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                GameAudio_PlaySfx(0x41, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                stage->time = 0.0f;
                stage->duration = g_unk00c85c50;
                stage->state = 5;
            }
            break;
        case 5:
            g_unk009c61fc = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 6;
                stage->duration = g_unk00c85c50;
            }
            break;
        case 6:
            g_unk009c61fc = 0;
            if (stage->time >= stage->duration) {
                stage->time = 0.0f;
                stage->state = 7;
                stage->duration = g_unk00c85c50;
            }
            break;
        case 7:
            g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
            if (stage->time >= stage->duration) {
                NextStatusStage((StatusPacket64 *)packet);
            }
            break;
    }
}

struct nuhspecial_s;

struct Unk47be50Area {
    u8 pad0[0x86];
    i8 cheat; // 0x86
};

struct Unk47be50Packet {
    u8 pad0[0x20];
    Unk47be50Area *area; // 0x20
};

float NuFmod(float a, float b);

void FUN_0047be50(Unk47e300State *stage, Unk47be50Packet *packet, i32 current);

struct Unk0047c3c0Obj {
    char pad0[0x28];
    u32 *total;
    char pad2c[0x90 - 0x2c];
    u32 f90;
    u32 f94;
};

void NextStatusStage(struct StatusPacket64 *packet);

void FUN_0047c3c0(i32 unused, Unk0047c3c0Obj *obj);

extern i32 g_unk00ad1270;
void FUN_0047c410(Unk0047a600Stage *stage, StatusPacket64 *packet, f32 dt);

struct Unk47c860Player {
    u32 pad0[10];
    u32 *total; // 0x28
    u32 pad2c[(0x90 - 0x2c) / 4];
    u32 score[2]; // 0x90
    u32 pad98[(0xb0 - 0x98) / 4];
    u8 flag[2]; // 0xb0
};

void FUN_0047c860(Unk47e300State *stage, Unk47c860Player *packet, i32 current);

void FUN_004ec720(i32 unused, StatusPacket64 *packet) {
    if (((u8 *)Game_)[0x20fd2] <= 0x3c) {
        NextStatusStage(packet);
    }
}

struct Unk47d2a0Packet {
    u8 pad0[0x28];
    u32 *total; // 0x28
    u8 pad2c[0xbc - 0x2c];
    u8 flags; // 0xbc
    u8 padbd[0xcc - 0xbd];
    u8 displayed; // 0xcc
    u8 padcd[0x140 - 0xcd];
    i16 messages[1]; // 0x140
};

void FUN_0047d2a0(Unk47e300State *stage, Unk47d2a0Packet *packet, f32 elapsed);

struct Unk47d990Packet {
    u8 pad0[0x28];
    i32 *total; // 0x28
    u8 pad2c[0xa0];
    u8 displayed; // 0xcc
};

void FUN_0047d990(Unk47e300State *stage, Unk47d990Packet *packet, i32 current);

#include "../gameapi/gamepads_unk.h"

struct Unk47e030Area {
    u8 pad0[0x7c];
    u8 flags; // 0x7c
};

struct Unk47e030Packet {
    u8 pad0[0x20];
    Unk47e030Area *area; // 0x20
    u8 pad24[0xb0 - 0x24];
    u8 active[2]; // 0xb0
    u8 challenge; // 0xb2
    u8 mission;   // 0xb3
    u8 padb4[0xbc - 0xb4];
    u32 flags; // 0xbc
    u8 padc0[0xc8 - 0xc0];
    u8 choice; // 0xc8
    u8 padc9[0x12a - 0xc9];
    i16 next_area; // 0x12a
};

void FUN_0047e030(Unk47e300State *ctx, Unk47e030Packet *packet, f32 elapsed);

void FUN_0047e300(Unk47e300State *ctx, Unk47e300Player *player, i32 active);

struct STATUS_STAGE_s {
    u8 pad0[0xc];
    i32 type; // 0x0c
    u8 pad10[0x1c - 0x10];
    u8 shown; // 0x1c
    u8 pad1d[0x20 - 0x1d];
    i32 state;    // 0x20
    f32 timer;    // 0x24
    f32 duration; // 0x28
};

struct STATUSPACKET_s {
    u8 pad00[0x20 - 0x0];
    AREADATA *area;
    u8 pad24[0x28 - 0x24];
    i32 *score;
    // 0x28
    struct STATUSMISSION_s *mission;
    u8 pad30[0x6c - 0x30];
    f32 f6c;
    // 0x6c
    f32 elapsed_time;
    u8 pad74[0x80 - 0x74];
    u32 original_score;
    u8 pad84[0x90 - 0x84];
    // 0x80
    i32 reward_score;
    STATUS_STAGE_s *stage;
    u8 pad98[0xd0 - 0x98];
    u32 fa8;
    u8 padd4[0xda - 0xd4];
    u8 mission_state;
    // 0xb2
    u8 challenge_state;
    u8 paddc[0xe8 - 0xdc];
    u32 fbc;
    u8 padec[0xf1 - 0xec];
    u8 bc5;
    // 0xc5
    char bc6;
    u8 padf3[0xf4 - 0xf3];
    u8 bc8;
    // 0xc8
    u8 bc9;
    u8 padf6[0x128 - 0xf6];
    i16 area_id;
    u8 pad12a[0x13c - 0x12a]; // 0x138
};

struct STATUSMISSION_s {
    u8 pad0[0x10];
    u16 time; // 0x10
};

char *SetDrawGoldBrick(struct STATUSPACKET_s *packet, i32 unused);

void NextStatusStage(struct StatusPacket64 *packet);

void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

void FUN_00650410(i32 choice);

void FUN_0047e790(i32 unused, i32 a);

struct nuhspecial_s;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

static i32 g_unk009c6210;

static u32 g_unk009c61f8;

extern i32 g_unk009c6214;
extern u32 g_itemMask;

void FUN_004ecd70(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    f32 previous = stage->timer;
    if (stage->state >= 0) {
        stage->timer = elapsed + stage->timer;
    }
    switch (stage->state) {
        case -1:
            return;
        case 0:
            g_unk009c6210 = 0;
            g_unk009c61f8 = packet->fa8;
            stage->duration = 0.15f;
            stage->state = 1;
            break;
        case 1:
            if (stage->timer >= stage->duration) {
                g_unk009c6210++;
                stage->timer = 0.0f;
            }
            if (g_unk009c6210 < 10) {
                break;
            }
            stage->timer = 0.0f;
            stage->duration = 3.0f;
            stage->state = 2;
            g_unk009c6210 = 0;
            do {
                if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 && (g_itemMask & (1 << g_unk009c6210)) != 0) {
                    stage->timer = 0.0f;
                    PlaySfx("LegoClicks", 0);
                    g_unk009c6214 = 0;
                    break;
                }
                g_unk009c6210++;
            } while (g_unk009c6210 < 10);
            if (g_unk009c6210 == 10) {
                stage->duration = 1.0f;
                stage->state = 3;
                stage->timer = 0.0f;
            }
            break;
        case 2:
            if (previous < 2.5f && stage->timer >= 2.5f) {
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            } else if (stage->timer > stage->duration) {
                g_unk009c61f8 |= 1 << g_unk009c6210;
                for (g_unk009c6210++; g_unk009c6210 < 10; g_unk009c6210++) {
                    if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 && (g_itemMask & (1 << g_unk009c6210)) != 0) {
                        stage->timer = 0.0f;
                        PlaySfx("LegoClicks", 0);
                        g_unk009c6214 = 0;
                        break;
                    }
                }
            }
            if (g_unk009c6210 == 10) {
                stage->duration = 1.0f;
                stage->state = 3;
                stage->timer = 0.0f;
            }
            break;
        case 3:
            if (stage->timer > stage->duration) {
                NextStatusStage((struct StatusPacket64 *)((i32)packet));
            }
            break;
    }
}

void FUN_0047ea60(STATUS_STAGE_s *stage, i32 unused, i32 draw);

extern i16 g_unk00ad1260[];
i32 AddToCollection(i32 id, i32 unk, i32 unk2);

void FUN_004ed030(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    if (stage->state <= 0) {
        stage->state = 1;
    }
    while (g_unk00ad1260[stage->state - 1] != -1) {
        AddToCollection(g_unk00ad1260[stage->state - 1], -1, 0);
        stage->state++;
    }
    NextStatusStage((struct StatusPacket64 *)((i32)packet));
}

void FUN_004ed0a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
    switch (stage->state) {
        case -1:
            break;
        case 0:
            stage->duration = 1.0f;
            stage->timer += dt;
            if (stage->timer >= stage->duration) {
                stage->state = 1;
                if (g_unk00ad1260[0] == -1) {
                    GameAudio_PlaySfx(0x47, 0, 0, 0);
                    NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                    NextStatusStage((struct StatusPacket64 *)packet);
                } else {
                    stage->timer = 0.0f;
                    stage->duration = 3.0f;
                }
            }
            break;
        case 100:
            stage->state = 101;
            stage->timer = 0.0f;
            stage->duration = 1.0f;
            break;
        case 101:
            stage->timer += dt;
            if (stage->timer >= stage->duration) {
                NextStatusStage((struct StatusPacket64 *)packet);
            }
            break;
        default:
            stage->timer += dt;
            if (stage->timer >= stage->duration) {
                AddToCollection(g_unk00ad1260[stage->state - 1], -1, 0);
                PlaySfx("LegoClicks", 0);
                stage->state++;
                stage->timer = 0.0f;
                stage->duration = 3.0f;
                if (g_unk00ad1260[stage->state - 1] == -1) {
                    stage->state = 100;
                }
            }
            break;
    }
}

void FUN_0047f9b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);

void FUN_0047ff80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet);

void FUN_004ed350(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->state) {
        case 0:
            stage->state = 1;
            stage->timer = 0.0f;
            g_unk009c61fc = 0;
            stage->duration = 4.5f;
            break;
        case 1: {
            SetDrawGoldBrick(packet, 1);
            f32 previous = stage->timer;
            stage->timer += elapsed;
            if (stage->timer < 0.5f) {
                g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
            } else if (stage->timer < 1.0f) {
                g_unk009c61fc = 0;
            } else if (stage->timer < 1.5f) {
                g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
            } else if (stage->timer > stage->duration - 0.5) {
                g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
            } else {
                g_unk009c61fc = 0;
            }
            if (stage->timer >= stage->duration) {
                if (packet->stage->type == 0x1a && packet->challenge_state == 2) {
                    *packet->score = packet->reward_score;
                }
                if (packet->stage->type == 0x17 && packet->mission_state == 2) {
                    *packet->score = packet->reward_score;
                }
                NextStatusStage((struct StatusPacket64 *)((i32)packet));
                return;
            }
            if (previous < 0.5f && stage->timer >= 0.5f) {
                if (packet->stage->type == 0x17 && packet->mission_state == 3) {
                    GameAudio_PlaySfx(0x47, 0, 0, 0);
                } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
                    GameAudio_PlaySfx(0x47, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x40, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                return;
            }
            if (previous < 1.5f && stage->timer >= 1.5f) {
                if (packet->stage->type == 0x17 && packet->mission_state == 3) {
                    GameAudio_PlaySfx(0x47, 0, 0, 0);
                } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
                    GameAudio_PlaySfx(0x47, 0, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x40, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                return;
            }
            if ((packet->stage->type == 0x1a && packet->challenge_state == 2) || (stage->type == 0x17 && packet->mission_state == 2)) {
                f32 reward_end = stage->duration - 0.75;
                if (previous < reward_end && stage->timer >= reward_end) {
                    CoinTotalScale = 1.5f;
                    NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
                    PlaySfx("Shop_BuyCheat", 0);
                } else if (stage->timer >= 0.75f && stage->timer < reward_end) {
                    PlaySfx("PickupCoin", 0);
                }
            }
            break;
        }
    }
}

extern i16 g_unk009cd74c;
extern f32 g_unk0093dc50;
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);

void FUN_00480420(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);

void Unk_00480db0(void *stage, STATUSPACKET_s *packet);

void FUN_004ed840(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->state) {
        case 0:
            stage->timer = 0.0f;
            stage->state = 1;
            stage->duration = packet->bc9 != 0 ? 4.0f : g_unk00c85c50;
            g_unk00ad1270 = 1;
            break;
        case 1: {
            f32 previous = stage->timer;
            f32 now = stage->timer + elapsed;
            stage->timer = now;
            if (stage->duration <= now) {
                NextStatusStage((struct StatusPacket64 *)((i32)packet));
            } else if (packet->bc9 != 0 && g_unk00c85c50 > previous && now >= g_unk00c85c50) {
                GameAudio_PlaySfx(0x40, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
            break;
        }
    }
}

void FUN_004ed990(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    if (current == 0) {
        return;
    }
    if (stage->state > 0 && packet->bc9 != 0) {
        f32 alpha;
        if (stage->timer < 0.5f) {
            alpha = (f64)stage->timer * 2.0;
        } else if (stage->timer < 3.5) {
            alpha = 1.0f;
        } else {
            alpha = 1.0 - ((f64)stage->timer - 3.5) * 2.0;
        }
        if (alpha > 0.0f) {
            i32 opacity = (i32)((f64)alpha * 128.0);
            SmartTextEx(TTab[g_unk009cd74c], 0.0f, 0.5f, 1.0f, g_unk0093dc50, g_unk0093dc50, g_unk0093dc50, 0, g_unk00966b58, g_unk00966b5c,
                        g_unk00ad1a08, 1.7f, 1, 0, 0, opacity);
        }
    }
}

void Unk_00481060(void);

void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
    f32 prev;
    f32 now;
    switch (stage->state) {
        case 0:
            stage->state = 1;
            stage->timer = 0.0f;
            stage->duration = 4.0f;
            break;
        case 1:
            SetDrawGoldBrick(packet, packet->bc6);
            prev = stage->timer;
            now = stage->timer + dt;
            stage->timer = now;
            if (stage->duration <= now) {
                NextStatusStage((struct StatusPacket64 *)packet);
                return;
            }
            if (g_unk00c85c50 > prev && now >= g_unk00c85c50) {
                if (packet->f6c != 0.0f) {
                    PlaySfx("StatusAward", 0);
                } else {
                    GameAudio_PlaySfx(0x47, 0, 0, 0);
                }
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            }
            break;
    }
}

struct Unk4818e0Player {
    u8 pad00[0xda - 0x0];
    char b2;
    char b3;
    u8 paddc[0xe8 - 0xdc];
    u32 flags;
    u8 padec[0xf4 - 0xec];
    char c8;
};

struct Unk4818e0State {
    char pad0[0x20];
    i32 state;
    f32 t;
    f32 limit;
};

i32 MenuAutosaveBusyCheck(void);

i32 TriggerAutoSave(void);

void Text_FillInExtendedSaveInfo(void);

struct menu_s;
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
struct StatusPacket64;
void FUN_004811a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);

void Unk_004812f0(void);

void FUN_004de370(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);

extern i32 g_unk00ab0878[];
extern f32 g_unk00ad12a4;
extern i16 g_unk009cd788;
void BonusWin_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);

static inline f32 StatusFinishedAlpha(STATUSPACKET_s *packet) {
    if (packet->stage->type == 12 || packet->stage->type == 11 || packet->stage->type == 10 || packet->stage == 0) {
        return 0.0f;
    }
    return 1.0f;
}

// from lb1 batman/unk_004782f0.cpp
#include <stdio.h>
#include <stdlib.h>
struct GAMEMESSAGE_s;
struct nuvec_sLb1_4edc20;
typedef struct nuvec_sLb1_4edc20 NUVECLb1_4edc20;

typedef struct nuvec_sLb1_4edc20 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_4edc20;

extern f32 g_unk00c85c38;

typedef struct ADDGAMEMSG_sLb1_4edc20 {
    char *text;                         // 0x0
    nuvec_sLb1_4edc20 *position;        // 0x4
    nuvec_sLb1_4edc20 *target_position; // 0x8
    f32 scale;                          // 0xc
    f32 target_scale;                   // 0x10
    u8 pad14[0x4];
    u32 flags;    // 0x18
    f32 duration; // 0x1c
    u8 pad20[0x2f];
    u8 b4f; // 0x4f
} ADDGAMEMSGLb1_4edc20;

void PlaySfx(char *, struct nuvec_s *);
typedef void (*PlaySfx_fn)(char *name, nuvec_sLb1_4edc20 *pos);
float NuFmod(float a, float b);

struct StatusPacket64Lb1_4edc20;
struct STATUS_STAGE_sLb1_4edc20;
struct STATUSPACKET_sLb1_4edc20;

void BonusWin_Update(STATUS_STAGE_sLb1_4edc20 *stage, STATUSPACKET_sLb1_4edc20 *packet, f32 elapsed);

struct StatusPacket64Lb1_4edc20 {
    u8 pad00[0xbc];
    u32 flags; // 0xbc
    u8 padc0[0x7c];
};

void NextStatusStage(struct StatusPacket64 *);
typedef void (*NextStatusStage_fn)(StatusPacket64Lb1_4edc20 *packet);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

struct STATUS_STAGE_sLb1_4edc20 {
    u8 pad00[0xc];
    i32 type; // 0xc
    u8 pad10[0x10];
    i32 state;    // 0x20
    f32 timer;    // 0x24
    f32 duration; // 0x28
};

struct STATUSPACKET_sLb1_4edc20 {
    u8 pad00[0xe8];
    u32 fbc; // 0xe8
    u8 padec[0x78];
    STATUS_STAGE_sLb1_4edc20 *stage; // 0x164
};

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSGLb1_4edc20 *message);
extern struct AimMessageIndy g_unk00ecf930;
extern i32 g_unk01059b78[];

void BonusWin_Update(STATUS_STAGE_sLb1_4edc20 *stage, STATUSPACKET_sLb1_4edc20 *packet, f32 elapsed) {
    switch (stage->state) {
        case 0:
            stage->state = 1;
            stage->timer = 0.0f;
            stage->duration = 4.0f;
            break;
        case 1: {
            f32 previous = stage->timer;
            f32 accumulated = stage->timer + elapsed;
            stage->timer = accumulated;
            if (stage->duration <= accumulated) {
                ((NextStatusStage_fn)NextStatusStage)((StatusPacket64Lb1_4edc20 *)((i32)packet));
            } else if (previous < 2.0f && accumulated >= 2.0f) {
                ADDGAMEMSGLb1_4edc20 message = (*(ADDGAMEMSGLb1_4edc20 *)&g_unk00ecf930);
                char text[256];
                nuvec_sLb1_4edc20 position;
                ((PlaySfx_fn)PlaySfx)("TrueJedi_100pc", 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
                g_unk01059b78[(packet->fbc >> 5) & 1]++;
                sprintf(text, "%i", g_unk01059b78[(packet->fbc >> 5) & 1]);
                if ((packet->fbc & 0x20) == 0) {
                    position.x = -0.015f;
                    message.b4f = 8;
                } else {
                    position.x = 0.015f;
                    message.b4f = 2;
                }
                position.y = g_unk00c85c38;
                position.z = 1.0f;
                message.text = text;
                message.position = &position;
                message.target_position = &position;
                message.scale = 0.7f;
                message.target_scale = 2.1f;
                message.flags = 0x4028;
                message.duration = 1.0f;
                ((FUN_008dd1d0_fn)FUN_008dd1d0)(&message);
            } else if (accumulated < 2.0f && (f64)NuFmod(previous, 0.2f) < (f64)0.1f && (f64)NuFmod(stage->timer, 0.2f) >= (f64)0.1f) {
                ((PlaySfx_fn)PlaySfx)("PickupHeart", 0);
            }
            break;
        }
    }
}

void BonusWin_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    if (current != 0) {
        if (stage->state == 0) {
            g_unk00ad12a4 = 0.0f;
            return;
        }
        if (stage->timer >= 0.5f) {
            g_unk00ad12a4 = 1.0f;
        } else {
            g_unk00ad12a4 = (f64)stage->timer + (f64)stage->timer;
        }
        if (stage->timer < 2.0f && (f64)NuFmod(stage->timer, 0.2f) >= (f64)0.1f) {
            i32 second = (packet->fbc >> 5) & 1;
            f32 winner_x = second == 0 ? -0.675f : 0.675f;
            i32 opacity = (i32)((f64)g_unk00ad12a4 * 128.0);
            SmartTextEx(TTab[g_unk009cd788], winner_x, STATSPOSY, 1.0f, 0.7f, 0.7f, 0.7f, second != 0 ? 8 : 2, 0, 255, 0, 0.35f, 1, 0, 0,
                        opacity);
        }
        FUN_004de370(STATSPOSY, g_unk01060d60.player_active[0], g_unk01060d60.player_active[1], g_unk00ad12a4, g_unk00ab0878);
    } else if (stage->shown != 0) {
        f32 alpha = StatusFinishedAlpha(packet);
        if (packet->stage->type != 0x19) {
            FUN_004de370(STATSPOSY, g_unk01060d60.player_active[0], g_unk01060d60.player_active[1], alpha, g_unk00ab0878);
        }
    }
}

void FUN_004ee110(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    if (stage->state >= 0) {
        stage->timer = (f64)elapsed + (f64)stage->timer;
    }
    if (stage->timer >= stage->duration) {
        NextStatusStage((StatusPacket64 *)((i32)packet));
        if (packet->bc6 < packet->bc5 - 1) {
            stage->duration = 0.1f;
        } else {
            FUN_00650410(packet->bc8);
        }
    }
}

void FUN_004ee190(Unk4818e0State *s, Unk4818e0Player *p, f32 dt) {
    f32 x;
    switch (s->state) {
        case 0:
            s->state = 1;
            s->t = 0.0f;
            s->limit = g_unk00c85c50;
            return;
        case 1:
            x = dt + s->t;
            s->t = x;
            if (s->limit < x) {
                if (MenuAutosaveBusyCheck() == 0) {
                    s->state = 2;
                    Text_FillInExtendedSaveInfo();
                    if (TriggerAutoSave() == 0) {
                        s->state = 3;
                        NewMenuBatte(1000, -1, -1);
                    }
                }
            }
            return;
        case 2:
        case 3:
            if (MenuAutosaveBusyCheck() == 0) {
                s->state = 4;
                s->t = 0.0f;
                s->limit = 1.0f;
            }
            return;
        case 4:
            x = dt + s->t;
            s->t = x;
            if (s->limit <= x) {
                u32 f = p->flags;
                if (!(f & 0x400) && p->c8 == 0 && !(f & 0x40) && p->b3 == 0 && p->b2 == 0) {
                    p->flags = f | 0x1000;
                }
                NextStatusStage((StatusPacket64 *)((i32)p));
            }
            return;
    }
}

#include "../gameapi/fadesys_unk.h"

void FUN_004ee320(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->state) {
        case 0:
            stage->state = 1;
            stage->timer = 0.0f;
            stage->duration = 0.6f;
            break;
        case 1: {
            f32 now = stage->timer;
            now += elapsed;
            stage->timer = now;
            if (stage->timer >= stage->duration) {
                FUN_00650410(packet->bc8);
                g_unk0105b7ec->FUN_009baa90(1.0f);
            }
            break;
        }
    }
}

extern f32 g_unk0093d774;
extern f32 g_unk0093d778;
extern Unk4785a0Ent g_unk00e04998[23];
extern f32 g_unk0093dc50;
extern f32 g_unk009c61ec;
extern f32 g_unk009c61f0;
extern i32 g_unk009c6214;
f32 g_unk0093d774 = 2.3f;

f32 g_unk0093d778 = 2.3f;

extern Unk4785a0Ent g_unk00e04998[23];

f32 g_unk0093dc50 = 1.0f;

f32 g_unk009c61ec = 0.0f;

f32 g_unk009c61f0 = 0.0f;

i32 g_unk009c6214 = 0;
