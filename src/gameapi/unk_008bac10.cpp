// from lb1 gameapi/playeritems_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct WORLDINFO_s;
struct GameObject_s;
i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

struct nuhspecial_s;

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0xb - 4];
    signed char gizmo_type_id;  // 0x0b
    signed char alternate_type; // 0x0c
    u8 padd;
    signed char other_type; // 0x0e
};

struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

extern GIZMOPICKUPSYS_s *GizmoPickupSys;
struct GameObject_s;

void ResetCoinPacket(COINPACKET_s *packet) {
    if (packet != 0) {
        *(f32 *)((u8 *)packet + 8) = 1.0f;
        packet->double_score_timer = 0.0f;
        packet->active = 1;
    }
}

extern i32 SuperStory;
extern f32 g_unk00acd9c4[2];
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

extern i32 ChallengeMode;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

i32 Arcade_GetMode(u32 *flags);

struct Unk00636060Msg {
    u8 unk_00[0x88];
    f32 x;
    // 0x88
    u8 unk_8c[0x101 - 0x8c];
    u8 pad101[0x10d - 0x101];
    i8 index; // 0x101
};

// from lij1 gameapi/unk_00617bb0.cpp
#include <xmmintrin.h>
extern f32 FRAMETIME;
extern "C" i32 DoubleScore;
f32 SeekLinearF(f32, f32, f32);

typedef struct player_coin_packet_s {
    // size 0x10
    u32 coins;
    u8 pad04[0x4];
    f32 scale; // 0x8
    u8 pad0c[0x2];
    u8 multiplier; // 0xe
    u8 pad0f;
    f32 multiplier_time; // 0x10
} PLAYER_COIN_PACKET;

void UpdateCoinPacket(PLAYER_COIN_PACKET *packet, i32 active, i32 player_index) {
    u32 decrement;
    if (packet == NULL) {
        return;
    }
    if (active != 0) {
        packet->scale = SeekLinearF(packet->scale, 1.0f, FRAMETIME * 3.0);
        if ((DoubleScore & (1 << player_index)) != 0) {
            if (packet->multiplier_time > 0.0f) {
                packet->multiplier_time -= FRAMETIME;
                if (packet->multiplier_time <= 0.0f) {
                    packet->multiplier = 1;
                }
            }
        } else {
            packet->multiplier_time = 0.0f;
            packet->multiplier = 1;
        }
    } else {
        packet->multiplier = 1;
        packet->scale = 1.0f;
        packet->multiplier_time = 0.0f;
        if (BonusArea != 0) {
            if (packet->coins < 10) {
                packet->coins = 0;
                return;
            }
            decrement = (u32)((f64)FRAMETIME * 20000.0);
            decrement = (decrement / 10) * 10;
            if (decrement < 10) {
                decrement = 10;
            }
            if (decrement > packet->coins) {
                packet->coins = 0;
            } else {
                packet->coins -= decrement;
            }
        }
    }
}

// name is a pairing hint (Mac order): verify
void GameMsg_DrawAdjustNewPos_CoinToTotal(Unk00636060Msg *msg) {
    msg->x = g_unk00acd9c4[msg->index];
}

struct ArcadeIndy {
    i32 FUN_0089d250();
};

extern ArcadeIndy g_unk0105d798;

i32 CanDrawCoins(u32 arg) {
    void *p = *(void **)(arg + 0x134);
    if ((p == 0 || (*(u32 *)((u8 *)p + 0xc0) & 0x140) == 0) && SuperStory == 0 && ChallengeMode == 0 && Mission_Active(0) == 0 &&
        g_unk0105d798.FUN_0089d250() != 0 && g_unk0105d798.FUN_0089d250() != 7) {
        return 0;
    }
    return 1;
}

struct PlatEnt3c {
    char pad0[0x18];
    char name2[0x20];
    char name[0x20];
    void *g30; // 0x58
    void *g34; // 0x5c
    u32 f38;   // 0x60
};

struct PlatSys3c {
    PlatEnt3c *items;
    i32 count;
};

struct PlatWorld {
    u8 pad00[0x354 - 0x0];
    void *gizmo_sys;
    u8 pad358[0x3d90 - 0x358];
    PlatSys3c *sys;
    u8 pad3d94[0x51cc - 0x3d94];
};

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);

extern i32 pickup_gizmotype_id;

struct MiniKitScene {
    u8 pad00[0x5c - 0x0];
    void **anim_data;
};

struct MiniKitSpecial {
    MiniKitScene *scene;
    i32 pad4;
    i32 pad8;
};

struct MiniKitInstAnim {
    char pad0[0x5c];
    u16 anim_index;
};

struct MiniKit {
    MiniKitSpecial special;
    MiniKitInstAnim *inst_anim;
    void *anim_data;
    f32 end_frame;
    char special_name[0x20]; // 0x18
    char pickup_name[0x20];  // 0x38
    void *at_gizmo;
    void *pickup;
    u32 flags;
};

struct MiniKitSys {
    MiniKit *items;
    i32 count;
};

struct MiniKitWorld {
    u8 pad00[0x104 - 0x0];
    u32 buf;
    u8 pad108[0x184 - 0x108];
    void *scn140;
    u8 pad188[0x3d90 - 0x188];
    MiniKitSys *minikits;
    u8 pad3d94[0x51cc - 0x3d94];
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

extern "C" float NuAnimEndFrameOld(void *animation_data);

void SpecialMiniKits_Configure(MiniKitWorld *world, char *config) {
    MiniKit *cursor;
    MiniKitSys temporary;
    NUFPAR *parser;
    world->minikits = NULL;
    if (world->scn140 == NULL) {
        return;
    }
    parser = NuFParCreateMem("specialminikits", config, 0xffff);
    if (parser == NULL) {
        return;
    }
    world->buf = (world->buf + 3U) & ~3U;
    memset(&temporary, 0, sizeof(temporary));
    temporary.items = (MiniKit *)world->buf;
    cursor = temporary.items;
    while (NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "specialminikit") != 0) {
            continue;
        }
        memset(cursor, 0, sizeof(*cursor));
        cursor->flags |= 1;
        while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "pickup") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < (i32)sizeof(cursor->pickup_name)) {
                    NuStrCpy(cursor->pickup_name, parser->word_buf);
                }
            } else if (NuStrICmp(parser->word_buf, "at_object") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    NuSpecialFind((nugscn_s *)world->scn140, (nuhspecial_s *)&cursor->special, parser->word_buf, 1);
                    cursor->flags &= ~0x20;
                }
            } else if (NuStrICmp(parser->word_buf, "at_gizmo") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < (i32)sizeof(cursor->special_name)) {
                    NuStrCpy(cursor->special_name, parser->word_buf);
                    cursor->flags |= 0x20;
                }
            } else if (NuStrICmp(parser->word_buf, "draw_at_start") == 0) {
                cursor->flags = (cursor->flags & ~1U) | 2;
            } else if (NuStrICmp(parser->word_buf, "draw_while_animating") == 0) {
                cursor->flags = (cursor->flags & ~1U) | 4;
            } else if (NuStrICmp(parser->word_buf, "draw_at_end") == 0) {
                cursor->flags = (cursor->flags & ~1U) | 8;
            } else if (NuStrICmp(parser->word_buf, "orientate") == 0) {
                cursor->flags |= 0x10;
            }
        }
        if (cursor->pickup_name[0] == '\0') {
            continue;
        }
        if ((cursor->flags & 0x20) == 0 && NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
        } else if ((cursor->flags & 0x20) == 0 || cursor->special_name[0] == '\0') {
            continue;
        }
        if (NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
            cursor->inst_anim = (MiniKitInstAnim *)NuSpecialGetInstAnim((nuhspecial_s *)&cursor->special);
            if (cursor->inst_anim != NULL) {
                cursor->anim_data = cursor->special.scene->anim_data[cursor->inst_anim->anim_index];
                cursor->end_frame = NuAnimEndFrameOld(cursor->anim_data);
            }
        }
        ++temporary.count;
        ++cursor;
    }
    NuFParDestroy(parser);
    if (temporary.count <= 0) {
        return;
    }
    world->buf = (u32)cursor;
    world->minikits = (MiniKitSys *)world->buf;
    *world->minikits = temporary;
    world->buf = (world->buf + sizeof(MiniKitSys) + 3U) & ~3U;
}

void FUN_008bb130(PlatWorld *world) {
    if (world->sys != NULL && ((u8 *)GizmoPickupSys)[0xb] != 0xff) {
        PlatEnt3c *e = world->sys->items;
        for (i32 i = 0; i < world->sys->count; i++, e++) {
            e->g34 = GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys, pickup_gizmotype_id, e->name);
            if (e->f38 & 0x20) {
                e->g30 = GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys, -1, e->name2);
            }
        }
    }
}

struct MISSIONSYS_s;
typedef struct MISSIONSYS_s MISSIONSYS;

struct GIZMOSYS_s;
struct GIZMO_s;
