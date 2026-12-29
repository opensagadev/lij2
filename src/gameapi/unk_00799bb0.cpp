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
