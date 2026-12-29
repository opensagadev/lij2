// from lb1 batman/gameai_unk.cpp

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
static i32 AtOnce_maxAttackers = 1;

static i32 AtOnce_attackersPerRow = 32;

f32 g_unk0093af80 = 0.75f;

f32 g_unk0093af84 = 0.75f;

extern GameObject_s *Player[8];

struct UnkPlayerSlotView {
    u8 pad00[0x1cfc - 0x0];
    u32 flags1414;
    u8 pad1d00[0x1ee8 - 0x1d00];
    u8 player_index; // 0x15c8
};

struct UnkTargetView {
    u8 pad0[0x6c];
    u8 b24c; // 0x6c
};

struct Unk448a10Obj;

struct Unk448a10Api {
    Unk448a10Obj *owner; // 0x0
};

struct Unk448a10Obj {
    u8 pad00[0x4c - 0x0];
    u32 flags_1fc;
    u8 pad50[0x194 - 0x50];
    Unk448a10Api *opponent;
    u8 pad198[0x1416 - 0x198];
    u8 flags_1416;
    u8 pad1417[0x1ee8 - 0x1417];
    u8 slot;
    u8 pad1ee9[0x1ff0 - 0x1ee9];
    nuvec_s collision_position;
    u8 pad_1ffc[0x2d4];
};

struct Unk448a10Inner {
    u8 pad00[0x6c - 0x0];
    i8 group;
    u8 pad6d[0x24d - 0x6d];
};

struct Unk448a10Owner {
    u8 pad00[0x194 - 0x0];
    Unk448a10Inner *inner;
    u8 pad198[0x378 - 0x198];
};

struct Unk448a10Ent {
    Unk448a10Obj *obj;
    f32 distance;
};

struct Unk448a10Row {
    Unk448a10Ent ents[17];
};

Unk448a10Row g_unk009c5b68[8];

i32 oneAtOnce_CanAttack(GameObject_s *obj_, GameObject_s *target_) {
    UnkPlayerSlotView *obj = (UnkPlayerSlotView *)obj_;
    UnkTargetView *target = (UnkTargetView *)target_;
    if (obj == NULL) {
        return 0;
    }
    if ((obj->flags1414 & 0x80000) == 0) {
        return 1;
    }
    if (target != NULL && target->b24c == 0xff) {
        return 1;
    }
    if (obj->player_index == 0xff) {
        return 0;
    }
    return (void *)Player[obj->player_index] == (void *)target;
}

f32 oneAtOnce_GetHoldRange(GameObject_s *owner_) {
    Unk448a10Owner *owner = (Unk448a10Owner *)owner_;
    i32 n = 0;
    i32 row = 0;
    i32 group = owner->inner->group;
    if ((u32)group <= 32) {
        i32 j = 0;
        Unk448a10Obj *o = g_unk009c5b68[group].ents[0].obj;
        while (o != 0 && j < 17) {
            if ((void *)o == (void *)owner) {
                return (f32)row * g_unk0093af80 + g_unk0093af84;
            }
            if (o->slot == 0xff) {
                n++;
            }
            if (n >= AtOnce_attackersPerRow) {
                row++;
                n = 0;
            }
            j++;
            o = g_unk009c5b68[group].ents[j].obj;
        }
        return g_unk0093af84;
    }
    return 0.75f;
}

// from saga-pc legogame/gameai.cpp
void oneAtOnce_SetNumAttackers(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    if (attackers > 4) {
        attackers = 4;
    }
    AtOnce_maxAttackers = attackers;
}

// from saga-pc legogame/gameai.cpp
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    AtOnce_attackersPerRow = attackers;
}

void UnkSetClampedF32(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0093af80 = x;
}

void UnkSetClampedF32B(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    g_unk0093af84 = x;
}

void oneAtOnce_MaintainArray(void) {
    Unk448a10Obj *previous_attackers[32][4];
    i32 attacker_count[32] = {0, 0, 0, 0};
    i32 previous_count[32] = {0, 0, 0, 0};
    Unk448a10Obj *object;
    i32 index;
    i32 player_index;
    i32 slot;
    i32 previous;
    i32 sort_slot;
    u8 old_player;
    f32 distance;

    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        object = &((Unk448a10Obj *)Obj)[index];
        if (object == NULL || (object->flags_1fc & 1) == 0 || (object->flags_1fc & 0x2000) == 0 || object->opponent == NULL ||
            (object->flags_1416 & 1) == 0) {
            continue;
        }
        old_player = object->slot;
        if (old_player != 0xff) {
            previous_attackers[old_player][previous_count[old_player]++] = object;
        }
        object->slot = 0xff;
        for (player_index = 0; player_index < 32; ++player_index) {
            if (Player[player_index] != NULL && object->opponent->owner == (Unk448a10Obj *)Player[player_index]) {
                slot = attacker_count[player_index];
                g_unk009c5b68[player_index].ents[slot].obj = object;
                g_unk009c5b68[player_index].ents[slot].distance =
                    NuVecDistSqr(&((Unk448a10Obj *)Player[player_index])->collision_position, &object->collision_position, NULL);
                ++attacker_count[player_index];
                break;
            }
        }
    }
    for (player_index = 0; player_index < 32; ++player_index) {
        g_unk009c5b68[player_index].ents[attacker_count[player_index]].obj = NULL;
        g_unk009c5b68[player_index].ents[attacker_count[player_index]].distance = 1e9f;
    }
    for (player_index = 0; player_index < 32; ++player_index) {
        if (Player[player_index] == NULL) {
            continue;
        }
        for (slot = 0; g_unk009c5b68[player_index].ents[slot].obj != NULL; ++slot) {
            for (previous = 0; previous < 4; ++previous) {
                if (previous_attackers[player_index][previous] == g_unk009c5b68[player_index].ents[slot].obj) {
                    g_unk009c5b68[player_index].ents[slot].distance = (f32)((f64)g_unk009c5b68[player_index].ents[slot].distance * 0.75);
                }
            }
            for (sort_slot = 0; sort_slot < attacker_count[player_index] - slot; ++sort_slot) {
                if (g_unk009c5b68[player_index].ents[sort_slot].distance > g_unk009c5b68[player_index].ents[sort_slot + 1].distance) {
                    distance = g_unk009c5b68[player_index].ents[sort_slot].distance;
                    object = g_unk009c5b68[player_index].ents[sort_slot].obj;
                    g_unk009c5b68[player_index].ents[sort_slot].obj = g_unk009c5b68[player_index].ents[sort_slot + 1].obj;
                    g_unk009c5b68[player_index].ents[sort_slot].distance = g_unk009c5b68[player_index].ents[sort_slot + 1].distance;
                    g_unk009c5b68[player_index].ents[sort_slot + 1].obj = object;
                    g_unk009c5b68[player_index].ents[sort_slot + 1].distance = distance;
                }
            }
        }
        for (slot = 0; slot < AtOnce_maxAttackers && g_unk009c5b68[player_index].ents[slot].obj != NULL; ++slot) {
            g_unk009c5b68[player_index].ents[slot].obj->slot = (u8)player_index;
        }
    }
}
