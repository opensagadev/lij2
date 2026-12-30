// gameapi/, file unknown: the items a character carries, and aiming a throw.

#include "itemobj_unk.h"

#include <string.h>

#define OBJ(o) ((ItemObjIndy *)(o))

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
void FUN_00623370(numtx_s *out, nuvec_s *rotation);
void NuMtxMulR(numtx_s *out, numtx_s *a, numtx_s *b);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void FUN_007f88a0(void *special, nuvec_s *position);
void FUN_007f8920(nuvec_s *position);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);
i32 AddFiniteShotPART(i32 part, nuvec_s *position, i32 count);

i32 FUN_00799bb0(ItemIndy *item) {
    if (item == NULL) {
        return 0;
    }
    return item->type->kinds | item->kinds;
}

struct ItemHolderIndy { // size 0x110
    ItemLinkIndy links[6];
    NULISTHDR free; // 0xc0
    u8 padc8[0x110 - 0xc8];
};

void FUN_00799be0(ItemHolderIndy *holder) {
    if (holder == NULL) {
        return;
    }
    memset(holder, 0, sizeof(*holder));
    for (i32 i = 0; i < 6; i++) {
        NuListAppend(&holder->free, &holder->links[i].link);
    }
}

ItemLinkIndy *FUN_00799c20(GameObject_s *object) {
    if (object != NULL && OBJ(object)->current != NULL) {
        return OBJ(object)->current;
    }
    return NULL;
}

// The item in the hand is a gun with something left in it.
i32 FUN_00799c40(GameObject_s *object) {
    if (object != NULL && OBJ(object)->current != NULL) {
        ItemIndy *item = OBJ(object)->current->item;
        if (item->type != NULL && (item->type->flags & 1) != 0) {
            return item->ammo > 0;
        }
    }
    return 0;
}

i32 FUN_00799cc0(GameObject_s *object, ItemTypeIndy *type) {
    if ((type->flags & 0x40000000000) != 0 && OBJ(object)->player != 0xff) {
        return 1;
    }
    if ((type->flags & 0x10001) != 0) {
        return 0;
    }
    if ((OBJ(object)->carried_flags & type->flags) == type->flags) {
        NULISTHDR *items = &OBJ(object)->items;
        for (NULISTLNK *link = NuListGetHead(items); link != NULL; link = NuListGetNext(items, link)) {
            if (((ItemLinkIndy *)link)->item->type == type) {
                return 1;
            }
        }
    }
    return 0;
}

void FUN_00799d60(void *holder, ItemIndy *item) {
    if (item != NULL) {
        item->held = holder != NULL ? 1 : 0;
        item->holder = holder;
    }
}

u16 FUN_00799da0(GameObject_s *object) {
    if (object != NULL) {
        return OBJ(object)->carried_kinds;
    }
    return 0;
}

u16 FUN_00799dc0(GameObject_s *object) {
    if (object != NULL) {
        return OBJ(object)->carried_throwable;
    }
    return 0;
}

// The first place on the body that is free for this item.
i32 FUN_00799de0(GameObject_s *object, ItemLinkIndy *item) {
    if (object != NULL && item != NULL) {
        for (i32 i = 0; i < item->item->type->slot_count; i++) {
            NULISTHDR *items = &OBJ(object)->items;
            NULISTLNK *link;
            for (link = NuListGetHead(items); link != NULL; link = NuListGetNext(items, link)) {
                ItemLinkIndy *other = (ItemLinkIndy *)link;
                if (item != other && (other->state == 0 || other->state == 1) && other->place != NULL &&
                    (other->place->mask & item->item->type->slots[i].mask) != 0) {
                    break;
                }
            }
            if (link == NULL) {
                return i;
            }
        }
    }
    return -1;
}

// from lb1 gameapi/playeritems_unk.cpp
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
extern i32 g_unk00aca8f8;

struct Unk5edb40Type {
    u8 pad00[0x40];
    u64 flags; // 0x40
};

struct Unk5edb40Item {
    u8 pad00[0xa8];
    Unk5edb40Type *type; // 0xa8
    u8 padac[0x19];
    u8 f25; // 0xc5
    u8 padc6[0x2];
};

__declspec(noinline) i32 FUN_00799e90(Unk5edb40Item *item) {
    if (g_unk00aca8f8 != 0 && ((item->f25 & 1) != 0 || (item->type->flags & 0x3001) != 0)) {
        return 1;
    }
    return 0;
}

ItemLinkIndy *FUN_0079a040(GameObject_s *object, ItemTypeIndy *type) {
    if (object != NULL && type != NULL) {
        NULISTHDR *items = &OBJ(object)->items;
        for (NULISTLNK *link = NuListGetHead(items); link != NULL; link = NuListGetNext(items, link)) {
            if (((ItemLinkIndy *)link)->item->type == type) {
                return (ItemLinkIndy *)link;
            }
        }
    }
    return NULL;
}

ItemLinkIndy *FUN_0079a090(GameObject_s *object, ItemIndy *item) {
    if (object != NULL && item != NULL) {
        NULISTHDR *items = &OBJ(object)->items;
        for (NULISTLNK *link = NuListGetHead(items); link != NULL; link = NuListGetNext(items, link)) {
            if (((ItemLinkIndy *)link)->item == item) {
                return (ItemLinkIndy *)link;
            }
        }
    }
    return NULL;
}

void FUN_0079a0d0(GameObject_s *object_, ItemLinkIndy *link, numtx_s *out) {
    ItemObjIndy *object = OBJ(object_);
    if (object == NULL || link == NULL || out == NULL) {
        return;
    }
    i32 joint;
    if (link->place != NULL) {
        joint = object->character_data->config->joints[link->place->joint];
    } else {
        joint = object->character_data->config->item_joint;
    }
    if ((u8)FUN_007adb60(object->model, joint)) {
        *out = object->joints[joint];
        if (link->place != NULL && link->place->has_rotation) {
            numtx_s rotation;
            FUN_00623370(&rotation, &link->place->rotation);
            nuvec_s position = *(nuvec_s *)&out->m30;
            NuMtxMulR(out, &rotation, out);
            *(nuvec_s *)&out->m30 = position;
        }
        if (link->place != NULL && link->place->has_offset) {
            NuMtxTranslate(out, &link->place->offset);
        }
    } else {
        *out = object->item_matrix;
    }
}

extern i32 (*g_unk0105862c)(GameObject_s *object);

// What the item in the hand shoots.
i32 FUN_0079a1c0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (object != NULL && object->current != NULL && object->current->item->type->bolt_type != -1) {
        if ((object->carried_flags & 0x800000000000) != 0) {
            i32 type;
            if ((object->flags4c & 0x100) != 0 && g_unk0105862c != NULL) {
                type = g_unk0105862c(object_);
            } else if (object->bolt_type != 0) {
                type = object->bolt_type;
            } else if ((object->flags1cf8 & 2) != 0) {
                type = object->character_data->config->bolt_type;
            } else {
                type = -1;
            }
            if (type >= 0) {
                return type;
            }
        }
        return object->current->item->type->bolt_type;
    }
    return -1;
}

u64 FUN_0079a270(GameObject_s *object) {
    return object != NULL ? OBJ(object)->current_flags : 0;
}

u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object) {
    return object != NULL ? OBJ(object)->carried_flags : 0;
}

u64 FUN_0079a2b0(GameObject_s *object) {
    if (object != NULL && OBJ(object)->current != NULL && OBJ(object)->current->item->type != NULL) {
        return OBJ(object)->current->item->type->flags;
    }
    return 0;
}

i32 FUN_0079a2e0(GameObject_s *object) {
    NULISTHDR *items = &OBJ(object)->items;
    for (NULISTLNK *link = NuListGetHead(items); link != NULL; link = NuListGetNext(items, link)) {
        if (((ItemLinkIndy *)link)->state == 3) {
            return 1;
        }
    }
    return 0;
}

ItemLinkIndy *FUN_0079a320(GameObject_s *object, u64 flags) {
    NULISTHDR *items = &OBJ(object)->items;
    for (NULISTLNK *link = NuListGetHead(items); link != NULL; link = NuListGetNext(items, link)) {
        if (((ItemLinkIndy *)link)->state == 3 && (((ItemLinkIndy *)link)->item->type->flags & flags) == flags) {
            return (ItemLinkIndy *)link;
        }
    }
    return NULL;
}

struct ItemTakerTypeIndy {
    u8 pad00[0x1c];
    f32 radius; // 0x1c
    u8 pad20[0x38 - 0x20];
    u64 flags; // 0x38
};

struct ItemTakerIndy {
    u8 pad00[0x88];
    ItemTakerTypeIndy *type; // 0x88
    u8 pad8c[0x90 - 0x8c];
    nuvec_s position; // 0x90
};

extern i32 (*g_unk01058624)(ItemTakerIndy *taker, ItemIndy *item, i32 how);

i32 FUN_0079a380(ItemTakerIndy *taker, ItemIndy *item, i32 how) {
    if (taker == NULL || item == NULL) {
        return 0;
    }
    if ((how & 1) != 0) {
        if ((taker->type->flags & 0x800) == 0) {
            return 0;
        }
    } else if ((how & 2) != 0) {
        if ((taker->type->flags & 0x840) == 0 || (taker->type->flags & 0x200000) != 0) {
            return 0;
        }
    }
    if (g_unk01058624 != NULL) {
        g_unk01058624(taker, item, how);
    }
    if ((taker->type->flags & 0x100) != 0 && (item->type->flags & 0x200000000) == 0) {
        return 0;
    }
    if ((taker->type->flags & 0x100000) != 0 && (item->type->flags & 0x400000000000000) == 0) {
        return 0;
    }
    return 1;
}

i32 FUN_0079a470(ItemTakerIndy *taker, ItemIndy *item) {
    if (taker != NULL && item != NULL) {
        f32 radius = item->radius + (f64)0.4f;
        if (item->position.x + radius > taker->position.x - taker->type->radius &&
            item->position.x - radius < taker->position.x + taker->type->radius &&
            item->position.z + radius > taker->position.z - taker->type->radius &&
            item->position.z - radius < taker->position.z + taker->type->radius &&
            item->position.y + radius > taker->position.y - taker->type->radius &&
            item->position.y - radius < taker->position.y + taker->type->radius) {
            return 1;
        }
    }
    return 0;
}

// from lb1 gameapi/playeritems_unk.cpp
typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

extern i32 g_unk00ec6524;

struct Unk005f25e0Opts {
    u8 pad00[0xc];
    u8 flag; // 0xc
};

struct Unk005f25e0Msg {
    u8 pad00[0x100];
    u8 r, g, b, a; // 0x100
};

struct OPTIONSSAVE_s;
extern "C" OPTIONSSAVE_s *Game_OptionsSave;
extern char *g_unk01056bd4;
extern char *g_unk01056bd8;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

void FUN_0079ab00(Unk005f25e0Msg *message, nuvec_sLb1 *position, f32 scale) {
    f32 size = (Unk005f25e0Opts *)Game_OptionsSave != 0 && ((Unk005f25e0Opts *)Game_OptionsSave)->flag != 0 ? 0.85f : 1.0f;
    size *= 0.15f;
    if (g_unk00ec6524 != 0) {
        Text3DEx((char *)g_unk01056bd8, position->x, position->y + scale * 0.18f, position->z, scale, scale, scale, 0, message->r,
                 message->g, message->b, message->a);
        Text3DEx((char *)g_unk01056bd4, position->x, position->y - scale * 0.18f, position->z, scale, scale, scale, 0, message->r,
                 message->g, message->b, message->a);
    }
    Text3DEx(">", position->x - size * scale, position->y, position->z, scale, scale, scale, 0, message->r, message->g, message->b,
             message->a);
    Text3DEx("<", position->x + size * scale, position->y, position->z, scale, scale, scale, 0, message->r, message->g, message->b,
             message->a);
}

void FUN_0079acf0(ItemIndy *item, ItemTypeIndy *type, nuvec_s *position) {
    if (item != NULL) {
        type = item->type;
    }
    if (type == NULL || position == NULL) {
        return;
    }
    if (item != NULL && item->thing != NULL) {
        FUN_007f88a0(item->thing->special, position);
        return;
    }
    if (type->debris[0] == -1 && type->parts[0] == -1) {
        FUN_007f8920(position);
        return;
    }
    for (i32 i = 0; i < 3; i++) {
        i32 handle = -1;
        if (type->debris[i] != -1) {
            AddFiniteShotDebrisEffect(&handle, type->debris[i], position, 1);
        }
        if (type->parts[i] != -1) {
            AddFiniteShotPART(type->parts[i], position, 1);
        }
    }
}

i32 FUN_007a2aa0(GameObject_s *object, ItemLinkIndy *link, i32 unk, nuvec_s *velocity);

// from lij1 gameapi/playeritems_unk.cpp
#include <xmmintrin.h>
#include <stdlib.h>
#include <stddef.h>

struct GameObject_s {
    u8 pad00[0x1fc];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1; // 0x480 bit 18
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1; // Action_SetSide clears it on a side change
        };
    };

    u8 pad484[0x560];

    union {
        u32 flags9e4; // 0x9e4

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9e4 bit 7, ObjOpponentStillThere
        };
    };

    u8 pad9e8[0x1b0];

    struct {
        f32 m[16];
    } locator_mtx[21]; // 0xb98

    u8 pad10d8[0x334];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 26;
            u32 portal_enabled : 1;     // 0x140c bit 26, PortalGameObject
            u32 portal_update_room : 1; // 0x140c bit 27, PortalGameObject
        };

        struct {
            u32 flags140c_lo : 24;
            u32 respawnable : 1;       // 0x140c bit 24
            u32 respawn_at_origin : 1; // 0x140c bit 25
        };

        struct {
            u32 : 21;
            u32 predictive_aim : 1; // 0x140c bit 21, EngageBlowup "predictive"
        };

        struct {
            u32 : 29;
            u32 catch_up_forbidden : 1; // 0x140c bit 29
        };

        struct {
            u32 : 30;
            u32 cannot_drop_in : 1; // 0x140c bit 30
        };

        struct {
            u32 : 8;
            u32 keep_weapon_out : 1; // 0x140c bit 8
        };

        struct {
            u32 : 13;
            u32 can_attack : 1; // 0x140c bit 13
        };
    };

    union {
        u32 flags1410; // 0x1410

        struct {
            u32 flags1410_lo : 15;
            u32 doomed_take_damage : 1; // 0x1410 bit 15
            u32 flags1410_hi : 16;
        };

        struct {
            u32 : 9;
            u32 dont_set_stopped : 1; // 0x1410 bit 9
        };

        struct {
            u32 : 28;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 : 25;
            u32 b1410_25 : 1; // 0x1410 bit 25, ResetPlayerAI clears it
        };

        struct {
            u32 : 8;
            u32 dont_move : 1; // 0x1410 bit 8
        };

        struct {
            u32 : 16;
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 9;
            u32 invulnerable : 1; // 0x1410 bit 26
        };
    };

    union {
        u32 flags1414; // 0x1414

        struct {
            u32 flags1414_lo : 25;
            u32 item_ignore_los : 1; // 0x1414 bit 25
        };

        struct {
            u32 : 15;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
        };

        struct {
            u32 : 13;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
        };

        struct {
            u32 : 10;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
        };

        struct {
            u32 : 27;
            u32 no_idle_speed : 1; // 0x1414 bit 27
        };

        struct {
            u32 : 8;
            u32 no_time_based_update : 1; // 0x1414 bit 8
        };

        struct {
            u32 : 4;
            u32 can_be_carried : 1; // 0x1414 bit 4
        };

        struct {
            u32 : 26;
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
        };

        struct {
            u32 : 16;
            u32 use_one_at_once : 1; // 0x1414 bit 16
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 flags1418_lo : 13;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
        };

        struct {
            u32 : 22;
            u32 whip_disabled : 1; // 0x1418 bit 22
        };

        struct {
            u32 : 8;
            u32 ignore_phobia : 1; // 0x1418 bit 8
        };

        struct {
            u32 : 7;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
        };

        struct {
            u32 : 10;
            u32 deflect_bolts : 1; // 0x1418 bit 10
        };

        struct {
            u32 : 3;
            u32 process_when_deactivated : 1; // 0x1418 bit 3
        };

        struct {
            u32 : 17;
            u32 woozy : 1; // 0x1418 bit 17
        };

        struct {
            u32 : 9;
            u32 can_be_targetted_by_cable : 1; // 0x1418 bit 9
        };
    };

    u8 pad141c[0x22c];
};

typedef struct numtx_sLij1 {
    u8 pad00[0x40];
} NUMTXLij1;

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" float NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuMtxSetTranslation(struct numtx_s *, struct nuvec_s *);
typedef void (*NuMtxSetTranslation_fn)(numtx_sLij1 *m, nuvec_s *v);
extern "C" i32 FUN_0079a870(f32 dx, f32 dy);
struct numtx_sLij1;
typedef struct numtx_sLij1 NUMTXLij1;

typedef struct nulistlnk_sLij1 {
    struct nulistlnk_sLij1 *next; // 0x0
    u8 pad04[0x4];
} NULISTLNKLij1;

struct PLAYERITEMTYPE_s;
struct nuvec_s;

struct PLAYERITEM_s {
    NULISTLNKLij1 link;     // 0x0
    PLAYERITEMTYPE_s *type; // 0x8
    nuvec_s pos;            // 0xc
    u8 pad18[0xf];
    u8 flags; // 0x27
};

static f32 FUN_0079a9b0(i32 angle);

struct PLAYERITEMTYPE_s {
    u8 pad00[0x30];
    u64 flags; // 0x30
    u8 pad38[0xc8];
};

extern "C" i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c, u32 mask);
struct PLAYERITEM_s;

struct Unk5f3720Anim {
    i16 id;
};

struct Unklb1x_5f3_720Sub24 {
    u8 pad00[0x1dc];
    i8 f1dc[0x2c]; // 0x1dc
    u8 pad208[0x104];
    i8 f208; // 0x30c
};

struct Unklb1x_5f3_720Sub54 {
    u8 pad00[0x2c];
    Unklb1x_5f3_720Sub24 *f24; // 0x2c
};

struct Unklb1x_5f3_720Sub50 {
    u8 pad00[0x14];
    i32 f14[1]; // 0x14
};

struct Unklb1x_5f3_720Type {
    u8 pad00[0x30];
    u64 flags; // 0x30
};

struct Unklb1x_5f3_720Id {
    u8 pad00[0x1e];
    u32 a; // 0x1e
    u32 b; // 0x22
    u8 pad26[0x2];
};

struct Unklb1x_5f3_720Item {
    u8 pad00[0x8];
    Unklb1x_5f3_720Type *type; // 0x8
    Unklb1x_5f3_720Id id;      // 0xc
    Unk5f3720Anim *anim;       // 0x14
    u8 pad18[0x8];
    f32 f20; // 0x20
    u8 pad24[0x4];
};

struct Unklb1x_5f3_720Obj {
    u8 pad00[0x24];
    f32 f17c; // 0x24
    u8 pad28[0x28];
    Unklb1x_5f3_720Sub50 *f50; // 0x50
    Unklb1x_5f3_720Sub54 *f54; // 0x54
    u8 pad58[0x2];
    u16 ang; // 0x5a
    u8 pad5c[0xc];
    f32 f68; // 0x68
    u8 pad6c[0x4];
    f32 f70; // 0x70
    u8 pad74[0x1f7c];
    nuvec_s pos; // 0x1ff0
    u8 pad1ffc[0xfc];
    f32 f188; // 0x20f8
    u8 pad20fc[0xa0c];
    numtx_sLij1 mtx[1]; // 0x2b08
};

struct Unklb1x_5f3_720Mtx {
    nuvec_s r0; // 0x0
    u8 pad0c[0x74];
    nuvec_s r1; // 0x80
    u8 pad8c[0x4];
    nuvec_s r2; // 0x90
    u8 pad9c[0x4];
    nuvec_s t; // 0xa0
    u8 padac[0x4];
};

extern u32 g_unk00ecb728;
struct Unklb1x_5f3_520Res;
Unklb1x_5f3_520Res *FUN_007a2290(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f, i32 g, void *h, f32 i);
int FUN_007adb60(struct CHARACTERMODEL_s *, int);
typedef void (*FUN_007adb60_fn)(GameObject_s *obj, PLAYERITEM_s *item, i32 drop);

struct Unklb1x_5f3_520Res {
    u8 pad00[0x24c];
};

int FUN_007a2aa0(struct GameObject_s *, struct ItemLinkIndy *, int, struct nuvec_s *);
typedef int (*FUN_007a2aa0_fn)(GameObject_s *obj, PLAYERITEM_s *item, int drop, nuvec_s *vec);

// from lb1 gameapi/playeritems_unk.cpp
struct PLAYERITEMTYPE_s;

typedef struct nuvec_sLb1_79f7e0 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_79f7e0;

struct GameObject_sLb1_79f7e0;

typedef struct nulistlnk_sLb1_79f7e0 {
    struct nulistlnk_sLb1_79f7e0 *next; // 0x0
    u8 pad04[0x4];
} NULISTLNKLb1_79f7e0;

struct GameObject_sLb1_79f7e0 {
    u8 pad00[0x1f8];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad484[0x560];

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    u8 pad9e8[0x924];

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1314[0xf8];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    u8 pad141c[0x1e4];
    i16 bolt_type; // 0x1600
    u8 pad1602[0x46];
};

struct nuvec_sLb1_79f7e0;
typedef struct nuvec_sLb1_79f7e0 NUVECLb1_79f7e0;

struct PLAYERITEM_sLb1_79f7e0 {
    NULISTLNKLb1_79f7e0 link; // 0x0
    PLAYERITEMTYPE_s *type;   // 0x8
    nuvec_sLb1_79f7e0 pos;    // 0xc
    u8 pad18[0xf];
    u8 flags; // 0x27
};

extern f32 lb1_var_962148;

struct Unk5f0f60Item {
    u8 pad00[0xc];
};

int FUN_00799de0(struct GameObject_s *, struct ItemLinkIndy *);
typedef i32 (*FUN_00799de0_fn)(u8 *obj, Unk5f0f60Item *item);
void FUN_00799220(u8 *obj);
struct PLAYERITEM_sLb1_79f7e0;
int FUN_007a2aa0(struct GameObject_s *, struct ItemLinkIndy *, int, struct nuvec_s *);
typedef int (*FUN_007a2aa0_fn_79f7e0)(GameObject_sLb1_79f7e0 *, PLAYERITEM_sLb1_79f7e0 *, int, nuvec_sLb1_79f7e0 *);

i32 FUN_0079f7e0(u8 *obj, u8 *item, i32 a) {
    if (lb1_var_962148 > 0.0f && ((*(u64 *)(*(u8 **)(item + 8) + 0x30)) & 1) != 0 && (item[0x25] & 1) == 0 && item[0x24] == 0) {
        if (((FUN_007a2aa0_fn_79f7e0)FUN_007a2aa0)((GameObject_sLb1_79f7e0 *)obj, (PLAYERITEM_sLb1_79f7e0 *)item, 0, 0) != 0) {
            return 1;
        }
    }
    if ((*(u8 **)(item + 8))[0xfd] != 0) {
        i32 idx = ((FUN_00799de0_fn)FUN_00799de0)(obj, (Unk5f0f60Item *)item);
        if (idx == -1) {
            if (a != 0) {
                if ((item[0x25] & 1) == 0) {
                    if (((FUN_007a2aa0_fn_79f7e0)FUN_007a2aa0)((GameObject_sLb1_79f7e0 *)obj, (PLAYERITEM_sLb1_79f7e0 *)item, 1, 0) == 0) {
                        return 0;
                    }
                } else {
                    return 0;
                }
            }
        } else {
            u8 *slot;
            if (obj != 0) {
                item[0x1c] = 0;
                FUN_00799220(obj);
            }
            slot = *(u8 **)(item + 8) + idx * 0x24 + 0x1ff0;
            *(u8 **)(item + 0x14) = slot;
            *(f32 *)(item + 0x1c) = *(f32 *)(slot + 0x1c);
        }
    } else {
        if (obj != 0) {
            item[0x1c] = 0;
            FUN_00799220(obj);
        }
        *(u8 **)(item + 0x14) = 0;
    }
    if (*(u8 **)(obj + 0x988) == item) {
        *(u8 **)(obj + 0x988) = 0;
    }
    return 1;
}

int FUN_007a2aa0(GameObject_s *obj, struct ItemLinkIndy *item_, int drop, nuvec_s *vec) {
    PLAYERITEM_s *item = (PLAYERITEM_s *)item_;
    i32 hit = 0;
    Unklb1x_5f3_720Obj *o = (Unklb1x_5f3_720Obj *)obj;
    Unklb1x_5f3_720Item *it = (Unklb1x_5f3_720Item *)item;
    if (obj == 0 || item == 0) {
        return 0;
    }
    f32 f = it->f20;
    Unklb1x_5f3_720Id id = it->id;
    Unklb1x_5f3_720Type *type = it->type;
    i32 idx;
    if (it->anim != 0) {
        idx = o->f54->f24->f1dc[it->anim->id];
    } else {
        idx = o->f54->f24->f208;
    }
    ((FUN_007adb60_fn)FUN_007adb60)(obj, item, 0);
    Unklb1x_5f3_720Mtx m;
    nuvec_s v;
    nuvec_s dir;
    nuvec_s u;
    if (idx != -1 && o->f50->f14[idx] != 0) {
        *(numtx_sLij1 *)&m = o->mtx[idx];
        NuVecNorm(&m.r0, &m.r0);
        NuVecNorm(&m.r1, &m.r1);
        NuVecNorm(&m.r2, &m.r2);
        v.x = o->pos.x;
        v.y = (o->f188 - o->f17c) * 0.75 + o->f17c;
        v.z = o->pos.z;
        NuVecSub(&dir, &m.t, &v);
        if (NewRayCastScaleYMask(&v, &dir, 0.0f, 1.0f, 0, g_unk00ecb728 | 0x1f) != 0) {
            hit = 1;
        }
    } else {
        ((NuMtxSetTranslation_fn)NuMtxSetTranslation)((numtx_sLij1 *)&m, &o->pos);
    }
    if (vec != 0) {
        u = *vec;
    } else {
        i32 ang = o->ang;
        u.x = FUN_0079a9b0(ang) * 0.5 + o->f68;
        u.z = FUN_0079a9b0(ang + 0x4000) * 0.5 + o->f70;
        u.y = 0.5f;
    }
    if (hit != 0) {
        i32 a = FUN_0079a870(o->pos.x - m.t.x, o->pos.z - m.t.z);
        u.x = FUN_0079a9b0(a) * 0.5;
        u.z = FUN_0079a9b0(a + 0x4000) * 0.5;
        m.t.x = o->pos.x;
        m.t.z = o->pos.z;
    }
    i32 mode = 0;
    if ((type->flags & 0x8000) != 0) {
        mode = 2;
    } else if (drop != 0) {
        mode = 1;
    }
    return (i32)FUN_007a2290(0, &m, &u, type, &id, mode, 0, 0, f);
}

struct GameObject_s;

static f32 FUN_0079a9b0(i32 angle) {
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

i32 PlayerItems_DropCurrentItem(GameObject_s *object, i32 unk, nuvec_s *velocity) {
    if (object != NULL) {
        return FUN_007a2aa0(object, OBJ(object)->current, unk, velocity);
    }
    return 0;
}

ItemLinkIndy *FUN_007a3290(GameObject_s *object, ItemLinkIndy *link, i32 a, i32 b, i32 c);

// Gets out the best item that has these flags.
ItemLinkIndy *FUN_007a3500(GameObject_s *object_, u64 flags, u64 without, i32 a, i32 b) {
    ItemObjIndy *object = OBJ(object_);
    if (object != NULL && object->context != g_unk00960500) {
        i32 priority = -1;
        ItemLinkIndy *best = NULL;
        if ((object->carried_flags & flags) == flags) {
            ItemLinkIndy *link = (ItemLinkIndy *)NuListGetHead(&object->items);
            while (link != NULL) {
                ItemLinkIndy *next = (ItemLinkIndy *)NuListGetNext(&object->items, &link->link);
                if (link->state != 4) {
                    ItemIndy *item = link->item;
                    ItemTypeIndy *type = item->type;
                    if ((type->flags & flags) == flags && (without == 0 || (type->flags & without) != without) &&
                        !(object->used_categories != 0 && item->used && type->category < 64 &&
                          (object->used_categories & ((u64)1 << type->category)) != 0) &&
                        type->id != -1) {
                        if (best == NULL ||
                            (!(item->used && !best->item->used) &&
                             ((!item->used && best->item->used) || type->priority > priority || link->state == 3 || link->state == 2))) {
                            priority = type->priority;
                            best = link;
                        }
                    }
                }
                link = next;
            }
            if (best != NULL) {
                return FUN_007a3290(object_, best, a, b, 1);
            }
        }
    }
    return NULL;
}
